//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uBLComm.h"

#include <memory>

//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsBLComm *BLCOMM[MAX_BL];

__fastcall TclsBLComm::TclsBLComm(int idx)
{
	Index = idx;

	switch( Index )
	{
		case 1 : HeadName = "FL"; break;
		case 2 : HeadName = "FR"; break;
		case 3 : HeadName = "RL"; break;
		case 4 : HeadName = "RR"; break;
	}

	ReadInfo();

	Make_CommData();

	COMM_USE = true;
}
__fastcall TclsBLComm::~TclsBLComm()
{
	BLCOMM[Index-1] = NULL;
//	Delete_CommData();
}

void __fastcall TclsBLComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio)
{
//	CSection->Enter();

	ComData_CTRL->CmdName  = CmdName;
	ComData_CTRL->Value	   = Value;
	ComData_CTRL->Priority = prio;

	if( CmdName == "SET_MODE" && Value == "3" )
	{
		ComData_CTRL->TimeOut = 180000;
	}
	else
	{
		ComData_CTRL->TimeOut = 0;
	}

	COMPORT->ADD_MSG[CTRL->PortName] = ComData_CTRL;

//	CSection->Leave();
}
//---------------------------------------------------------------------------

void TclsBLComm::ReadInfo()
{
	String sFileName = "BL_PID.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\BL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	String Section = "Controller_" + HeadName;
	
	CTRL->PortName  = IniFile->ReadString (Section , "PortName"  		  , ""); // Controller 통신 Port Name
	CTRL->Name	  	= IniFile->ReadString (Section , "Name"      		  , "");
	CTRL->Addr      = IniFile->ReadInteger(Section , "Address"   		  ,  0);
	CTRL->Chan      = IniFile->ReadInteger(Section , "Channel"   		  ,  0);
}
//---------------------------------------------------------------------------

void TclsBLComm::Make_CommData()
{
	ComData_CTRL = new S_COMM_DATA;

	ComData_CTRL->DevName  = CTRL->Name;
	ComData_CTRL->CmdName  = "PV";
	ComData_CTRL->Address  = CTRL->Addr;
	ComData_CTRL->Channel  = CTRL->Chan;
	ComData_CTRL->Priority = pHigh;
	ComData_CTRL->TimeOut  = 0;     // Default Timeout( Ini파일에 설정된 시간으로 동작)
	ComData_CTRL->Delay    = 0;     // Default Delay( Ini파일에 설정된 시간으로 동작)
}
//---------------------------------------------------------------------------

void TclsBLComm::Delete_CommData()
{
	if( ComData_CTRL ) delete ComData_CTRL;
}
//---------------------------------------------------------------------------

void _fastcall TclsBLComm::AlwaysCommand()
{
	if( COMM_USE == true )
	{
		BLCOMM[Index-1]->Set_Value("GET_PV","", pLow);
		BLCOMM[Index-1]->Set_Value("GET_MODE","",pLow);
		BLCOMM[Index-1]->Set_Value("GET_SAFTY_BIT","",pLow);
    }
}
//---------------------------------------------------------------------------
