//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uI7107Comm.h"

#include <memory>

#include "uHWCommon.h"
#include "uLogCommon.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TclsI7107Comm* I7107Comm[10];
//---------------------------------------------------------------------------

__fastcall TclsI7107Comm::TclsI7107Comm(int idx)
{
	mIndex = idx;

	m_nCnt = 0;

	m_fESDData = 0.0;
	m_fESDData_Old = 0.0;

	ReadInfo();
	Make_CommData();

	COMM_USE = true;
}
//---------------------------------------------------------------------------

__fastcall TclsI7107Comm::~TclsI7107Comm()
{
	I7107Comm[mIndex-1] = 0;
}
//---------------------------------------------------------------------------

void TclsI7107Comm::ReadInfo()
{
	String sFileName = "_I_7107_" + IntToStr(mIndex) + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\UTILITY\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	String Section = "Controller";

	CTRL->PortName  = IniFile->ReadString (Section , "PortName"  		  , ""); // Controller Ελ½Ε Port Name
	CTRL->Name	    = IniFile->ReadString (Section , "Name"      		  , "");
	CTRL->Addr      = IniFile->ReadInteger(Section , "Address"   		  ,  0);
	CTRL->Chan      = IniFile->ReadInteger(Section , "Channel"   		  ,  0);

	miQty           = IniFile->ReadInteger("General" , "iQty"   		  ,  0);

	String sSEC = "";
	for(int i=0;i<iQty;i++)
	{
		sSEC = "Channel_" + IntToStr(i);
		s_7107[i].sName   = IniFile->ReadString (sSEC, "Name"     , ""   );
		s_7107[i].iChannel= IniFile->ReadInteger(sSEC, "Channel"  , 0    );
		s_7107[i].OutLimitH=IniFile->ReadFloat  (sSEC, "OutLimitH",  1000);
		s_7107[i].OutLimitL=IniFile->ReadFloat  (sSEC, "OutLimitL", -1000);
		s_7107[i].OutScaleH=IniFile->ReadFloat  (sSEC, "OutScaleH", 10000);
		s_7107[i].OutScaleL=IniFile->ReadFloat  (sSEC, "OutScaleL",-10000);
		s_7107[i].InScaleH =IniFile->ReadFloat  (sSEC, "InScaleH" ,5     );
		s_7107[i].InScaleL =IniFile->ReadFloat  (sSEC, "InScaleL" ,0	 );
		s_7107[i].sOutUnit =IniFile->ReadString (sSEC, "sOutUnit" ,"V"   );
	}
}
//---------------------------------------------------------------------------

void __fastcall TclsI7107Comm::AlwaysCommand()
{
	if( HWCommon->Simulation ) return;

	float frData = 0;
	String sValue = "";
	for( int i = 0; i < iQty; i++ )
	{
		ComData_CTRL->Channel = i;
		sValue = Get_Value("VALUE");
		frData = StrToFloatDef(sValue, 0);

		frData = (frData - s_7107[i].InScaleL) * (s_7107[i].OutScaleH - s_7107[i].OutScaleL);
		s_7107[i].fData = frData / (s_7107[i].InScaleH - s_7107[i].InScaleL) + s_7107[i].OutScaleL;

	}

	if( COMM_USE == true ){
		Set_Value("READ", "", pLow);
	}
}
//---------------------------------------------------------------------------
