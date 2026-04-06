//---------------------------------------------------------------------------
// JJangse 2018.07.13 : EFU Comunication
#include <vcl.h>
#pragma hdrstop

#include "uESDComm.h"

#include <memory>
#include "uHWCommon.h"
//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsESDComm *ESDComm;
//---------------------------------------------------------------------------

__fastcall TclsESDComm::TclsESDComm()
{
	ReadInfo();

	Make_CommData();

	COMM_USE = true;
}
//---------------------------------------------------------------------------

__fastcall TclsESDComm::~TclsESDComm()
{
	COMM_USE = false;
	ESDComm = NULL;
}
//---------------------------------------------------------------------------
//
//void __fastcall TclsESDComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio)
//{
////	CSection->Enter();
//
//	ComData_CTRL->CmdName  = CmdName;
//	ComData_CTRL->Value	   = Value;
//	ComData_CTRL->Priority = prio;
//	ComData_CTRL->TimeOut  = 0;
//
//	COMPORT->ADD_MSG[CTRL->PortName] = ComData_CTRL;
//
////	CSection->Leave();
//}
//---------------------------------------------------------------------------

void TclsESDComm::ReadInfo()
{
	String sFileName = "ESD_PID.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\ESD\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	MAX_ESD_COUNT		= IniFile->ReadInteger("PID", "MAX_ESD_COUNT",0);
	CTRL->PortName  = IniFile->ReadString ("Controller" , "PortName"  		  , ""); // Controller 통신 Port Name
	CTRL->Name	  	= IniFile->ReadString ("Controller" , "Name"      		  , "");
	CTRL->Addr      = IniFile->ReadInteger("Controller" , "Address"   		  ,  0);
	CTRL->Chan      = IniFile->ReadInteger("Controller" , "Channel"   		  ,  0);
}
//---------------------------------------------------------------------------
//
//void TclsESDComm::Make_CommData()
//{
//	ComData_CTRL = new S_COMM_DATA;
//
//	ComData_CTRL->DevName  = CTRL->Name;
//	ComData_CTRL->CmdName  = "PV";
//	ComData_CTRL->Address  = CTRL->Addr;
//	ComData_CTRL->Channel  = CTRL->Chan;
//	ComData_CTRL->Priority = pHigh;
//	ComData_CTRL->TimeOut  = 0;     // Default Timeout( Ini파일에 설정된 시간으로 동작)
//	ComData_CTRL->Delay    = 0;     // Default Delay( Ini파일에 설정된 시간으로 동작)
//}

//---------------------------------------------------------------------------

void _fastcall TclsESDComm::AlwaysCommand()
{
	if( HWCommon->Simulation ) return;

	if( COMM_USE == true )
	{
		Set_Value("READ","", pLow);
	}
}
//---------------------------------------------------------------------------
