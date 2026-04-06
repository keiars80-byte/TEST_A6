//---------------------------------------------------------------------------


#pragma hdrstop

#include "uTLComm.h"
#include "clsRS232_Manager.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsTLComm *TLCOMM[MAX_TL];

__fastcall TclsTLComm::TclsTLComm(int idx)
{
	Index = idx;

	ReadInfo();
	Make_CommData();
}
__fastcall TclsTLComm::~TclsTLComm()
{
	TLCOMM[Index-1] = NULL;
}

void __fastcall TclsTLComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio)
{
	CSection->Enter();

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

	CSection->Leave();
}
//---------------------------------------------------------------------------


void TclsTLComm::ReadInfo()
{
	String sFileName = "TL_PID_" + IntToStr(Index) + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile* IniFile = new TIniFile(Path);
	
	CTRL->PortName  = IniFile->ReadString ("Controller" , "PortName"  		  , ""); // Controller 통신 Port Name
	CTRL->Name	  	= IniFile->ReadString ("Controller" , "Name"      		  , "");
	CTRL->Addr      = IniFile->ReadInteger("Controller" , "Address"   		  ,  0);
	CTRL->Chan      = IniFile->ReadInteger("Controller" , "Channel"   		  ,  0);

	delete IniFile;
}

void TclsTLComm::Make_CommData()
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

void _fastcall TclsTLComm::AlwaysCommand()
{
	if( COMM_USE == true )
	{
		TLCOMM[Index-1]->Set_Value("GET_PV","", pLow);
		TLCOMM[Index-1]->Set_Value("GET_MODE","",pLow);
		TLCOMM[Index-1]->Set_Value("GET_SAFTY_BIT","",pLow);
	}
}
