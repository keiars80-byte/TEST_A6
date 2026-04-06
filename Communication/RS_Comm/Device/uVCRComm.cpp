//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uVCRComm.h"

#include <memory>

//---------------------------------------------------------------------------
#pragma package(smart_init)


TclsVCRComm *VCRCOMM[MAX_VCR];

__fastcall TclsVCRComm::TclsVCRComm(int DevNumber)
{
	Index = DevNumber;

	ReadInfo();
	Make_CommData();

}
__fastcall TclsVCRComm::~TclsVCRComm()
{
	VCRCOMM[Index-1] = NULL;
}
//---------------------------------------------------------------------------

void TclsVCRComm::ReadInfo()
{
	String sFileName = "VCR.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\VCR\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	CTRL->PortName  = IniFile->ReadString ("Controller" , "PortName"  		  , ""); // Controller 통신 Port Name
	CTRL->Name	  	= IniFile->ReadString ("Controller" , "Name"      		  , "");
	CTRL->Addr      = IniFile->ReadInteger("Controller" , "Address"   		  ,  0);
	CTRL->Chan      = IniFile->ReadInteger("Controller" , "Channel"   		  ,  0);
}
//---------------------------------------------------------------------------

void TclsVCRComm::Make_CommData()
{
	ComData_CTRL = new S_COMM_DATA;

	ComData_CTRL->DevName  = CTRL->Name;
	ComData_CTRL->CmdName  = "READ";
	ComData_CTRL->Address  = CTRL->Addr;
	ComData_CTRL->Channel  = CTRL->Chan;
	ComData_CTRL->Priority = pHigh;
	ComData_CTRL->TimeOut  = 0;     // Default Timeout( Ini파일에 설정된 시간으로 동작)
	ComData_CTRL->Delay    = 0;     // Default Delay( Ini파일에 설정된 시간으로 동작)
}
//---------------------------------------------------------------------------


