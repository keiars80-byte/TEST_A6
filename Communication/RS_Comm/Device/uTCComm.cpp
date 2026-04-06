//---------------------------------------------------------------------------


#pragma hdrstop

#include "uTCComm.h"
#include "clsRS232_Manager.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TclsTCComm *TCCOMM[MAX_TC];

__fastcall TclsTCComm::TclsTCComm(int idx)
{
	Index = idx;

	ReadInfo();
	Make_CommData();
}
__fastcall TclsTCComm::~TclsTCComm()
{
	TCCOMM[Index-1] = NULL;
}
//---------------------------------------------------------------------------

void TclsTCComm::ReadInfo()
{
	String sFileName = "TC_PID_" + IntToStr(Index) + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TC\\" + sFileName;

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
//---------------------------------------------------------------------------

void TclsTCComm::Make_CommData()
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

void _fastcall TclsTCComm::AlwaysCommand()
{
	if( COMM_USE == true )
	{
	    TCCOMM[Index-1]->Set_Value("PV","", pLow);
		TCCOMM[Index-1]->Set_Value("RH_MV","",pLow);
		TCCOMM[Index-1]->Set_Value("RC_MV","",pLow);
		TCCOMM[Index-1]->Set_Value("ATE","",pHigh);
    }
}
//---------------------------------------------------------------------------

