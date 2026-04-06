//---------------------------------------------------------------------------
#include <vcl.h>

#pragma hdrstop

#include "uIONComm.h"

#include <memory>
#include "uHWCommon.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

TclsIONComm* IONComm[MAX_ION];

__fastcall TclsIONComm::TclsIONComm(int idx)
{
	mIndex = idx;

	ReadInfo();
	Make_CommData();

	COMM_USE = true;
}

__fastcall TclsIONComm::~TclsIONComm()
{
	IONComm[mIndex-1] = 0;
}
//---------------------------------------------------------------------------

void TclsIONComm::ReadInfo()
{
	String sFileName = "Ionizer_" + IntToStr(mIndex) + ".ini";

	String Path = ExtractFilePath(ParamStr(0));
	Path = Path + "Ini\\Device\\IONIZER\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", TMsgDlgType::mtError, TMsgDlgButtons() << TMsgDlgBtn::mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	String Section = "Controller";

	CTRL->PortName  = IniFile->ReadString (Section , "PortName"  		  , ""); // Controller Ελ½Ε Port Name
	CTRL->Name	    = IniFile->ReadString (Section , "Name"      		  , "");
	CTRL->Addr      = IniFile->ReadInteger(Section , "Address"   		  ,  0);
	CTRL->Chan      = IniFile->ReadInteger(Section , "Channel"   		  ,  0);

	sFileName = "Ionizer_PID.ini";

	Path = ExtractFilePath(ParamStr(0));
	Path = Path + "Ini\\Device\\IONIZER\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", TMsgDlgType::mtError, TMsgDlgButtons() << TMsgDlgBtn::mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFileA(new TIniFile(Path));

	MAX_UNIT		= IniFileA->ReadInteger("PID", "MAX_UNIT",0);
}
//---------------------------------------------------------------------------

void __fastcall TclsIONComm::AlwaysCommand()
{
	if( HWCommon->Simulation ) return;

	if( COMM_USE == true )
	{
		Set_Value("READ","",pLow);
	}
}
//