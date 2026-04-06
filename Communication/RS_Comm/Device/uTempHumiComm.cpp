//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uTempHumiComm.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsTempHumiComm * TempHumiComm[4];

__fastcall TclsTempHumiComm::TclsTempHumiComm(int nNo)
{
	m_nNo = nNo;
	_NO		= IntToStr(nNo);

	ReadInfo();
	Make_CommData();
	COMM_USE = true;
}
//---------------------------------------------------------------------------

__fastcall TclsTempHumiComm::~TclsTempHumiComm()
{

}
//---------------------------------------------------------------------------

void TclsTempHumiComm::ReadInfo()
{
	String sFileName = "TempHumi_" + _NO + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TempHumi\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile* IniFile = new TIniFile(Path);

	CTRL->PortName  = IniFile->ReadString ("Controller" , "PortName"	, ""); // Controller 통신 Port Name
	CTRL->Name	  	= IniFile->ReadString ("Controller" , "Name"      	, "");
	CTRL->Addr      = IniFile->ReadInteger("Controller" , "Address"   	,  0);
	CTRL->Chan      = IniFile->ReadInteger("Controller" , "Channel"   	,  0);

	delete IniFile;
	IniFile = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TclsTempHumiComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio)
{

	if ( ComData_CTRL == NULL) return ;

	ComData_CTRL->CmdName  = CmdName;
	ComData_CTRL->Value	   = Value;
	ComData_CTRL->Priority = prio;
	ComData_CTRL->TimeOut = 500;

	COMPORT->ADD_MSG[CTRL->PortName] = ComData_CTRL;

}
//---------------------------------------------------------------------------

void TclsTempHumiComm::Make_CommData()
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

void _fastcall TclsTempHumiComm::AlwaysCommand()
{
	if( COMM_USE == true )
	{
		this->Set_Value("PV", "", pHigh);
	}
}
//---------------------------------------------------------------------------
