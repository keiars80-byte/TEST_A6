//---------------------------------------------------------------------------
// JJangse 2018.07.12 : TGW Add
#include <vcl.h>
#pragma hdrstop

#include "uTGW10Comm.h"

#include <memory>
#include "uHWCommon.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

//TclsTGW10Comm* TGW10Comm[MAX_TGW10];
TclsTGW10Comm* TGW10Comm[MAX_TGW10];

__fastcall TclsTGW10Comm::TclsTGW10Comm(int DevNumber)
{
	Index = DevNumber;

	ReadInfo();
	Make_CommData();

	COMM_USE = true;
}

__fastcall TclsTGW10Comm::~TclsTGW10Comm()
{
	TGW10Comm[Index-1] = NULL;
}
//---------------------------------------------------------------------------

void TclsTGW10Comm::ReadInfo()
{
	String sFileName = "TGW10_" + IntToStr(Index) + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\UTILITY\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	String Section = "Controller";

	CTRL->PortName  = IniFile->ReadString (Section , "PortName"  		  , ""); // Controller 통신 Port Name
	CTRL->Name	    = IniFile->ReadString (Section , "Name"      		  , "");
	CTRL->Addr      = IniFile->ReadInteger(Section , "Address"   		  ,  0);
	CTRL->Chan      = IniFile->ReadInteger(Section , "Channel"   		  ,  0);
}
//---------------------------------------------------------------------------

void __fastcall TclsTGW10Comm::AlwaysCommand()
{
	if( HWCommon->Simulation ) return;

	if( COMM_USE == true )
	{
		Set_Value("PV", "", pLow);
    }
}
//---------------------------------------------------------------------------

void TclsTGW10Comm::Make_CommData()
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

