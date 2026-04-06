//---------------------------------------------------------------------------
// JJangse 2018.07.13 : EFU Comunication
#include <vcl.h>
#pragma hdrstop

#include "uEFUComm.h"

#include <memory>
#include "uHWCommon.h"
//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsEFUComm *EFUCOMM;
//---------------------------------------------------------------------------

__fastcall TclsEFUComm::TclsEFUComm()
{
	ReadInfo();

	Make_CommData();

	COMM_USE = true;
}
//---------------------------------------------------------------------------

__fastcall TclsEFUComm::~TclsEFUComm()
{
	COMM_USE = false;
	EFUCOMM = NULL;
}
//---------------------------------------------------------------------------
//
//void __fastcall TclsEFUComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio)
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

void TclsEFUComm::ReadInfo()
{
	String sFileName = "EFU_PID.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\EFU\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	MAX_EFU_COUNT	= IniFile->ReadInteger("PID", "MAX_EFU_COUNT",0);
	CTRL->PortName  = IniFile->ReadString ("Controller" , "PortName"  		  , ""); // Controller 통신 Port Name
	CTRL->Name	  	= IniFile->ReadString ("Controller" , "Name"      		  , "");
	CTRL->Addr      = IniFile->ReadInteger("Controller" , "Address"   		  ,  0);
	CTRL->Chan      = IniFile->ReadInteger("Controller" , "Channel"   		  ,  0);
}
//---------------------------------------------------------------------------
//
//void TclsEFUComm::Make_CommData()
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

void _fastcall TclsEFUComm::AlwaysCommand()
{
	if( HWCommon->Simulation ) return;

	if( COMM_USE == true )
	{
//		EFUCOMM->Set_Value("PV","", pLow);
		Set_Value("PV","", pLow);
	}
}
//---------------------------------------------------------------------------
