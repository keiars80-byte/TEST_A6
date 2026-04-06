//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uTLMeacomm.h"
#include "clsRS232_Manager.h"

#pragma package(smart_init)

//---------------------------------------------------------------------------

TclsTLMeaComm *TL_MEACOMM[MAX_TL];
//---------------------------------------------------------------------------

__fastcall TclsTLMeaComm::TclsTLMeaComm(int idx)
{
	Index  = idx;
	ReadInfo();
	Make_CommData();

	COMM_USE = true;
}
//---------------------------------------------------------------------------

__fastcall TclsTLMeaComm::~TclsTLMeaComm()
{
	COMM_USE = false;	// JJangse 17.05.12 : Timer->Job
	TL_MEACOMM[Index-1] = NULL;
}
//---------------------------------------------------------------------------

void TclsTLMeaComm::ReadInfo()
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

	CTRL->PortName  = IniFile->ReadString ("Measuring_Instruement" , "PortName" , ""); // Controller 통신 Port Name
	CTRL->Name	  	= IniFile->ReadString ("Measuring_Instruement" , "Name"     , "");
	CTRL->Addr      = IniFile->ReadInteger("Measuring_Instruement" , "Address"  ,  0);
	CTRL->Chan      = IniFile->ReadInteger("Measuring_Instruement" , "Channel"  ,  0);

	delete IniFile;
}
//---------------------------------------------------------------------------

void TclsTLMeaComm::Make_CommData()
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

void _fastcall TclsTLMeaComm::AlwaysCommand()
{
	if( COMM_USE == true )
	{
		Set_Value("PV","", pLow);
	}
}
//---------------------------------------------------------------------------

