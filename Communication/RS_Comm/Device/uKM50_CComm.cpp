//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uKM50_CComm.h"

#include <memory>

#include "uHWCommon.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TclsKM50_CComm* KM50_CComm[10];

__fastcall TclsKM50_CComm::TclsKM50_CComm(int idx)
{
	mIndex = idx;

	ReadInfo();
	Make_CommData();

	COMM_USE = true;
}

__fastcall TclsKM50_CComm::~TclsKM50_CComm()
{
	KM50_CComm[mIndex-1] = 0;
}
//---------------------------------------------------------------------------

void TclsKM50_CComm::ReadInfo()
{
	String sFileName = "_KM50_C_" + IntToStr(mIndex) + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\Utility\\" + sFileName;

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
		s_KM50_C[i].sName   	= IniFile->ReadString (sSEC, "Name"     , ""    );
		s_KM50_C[i].VariableType= IniFile->ReadString (sSEC, "VariableType"   , "C8");
		s_KM50_C[i].iChannel	= IniFile->ReadInteger(sSEC, "Channel"  , 0     );
		s_KM50_C[i].OutLimitH	= IniFile->ReadFloat  (sSEC, "OutLimitH", 1000  );
		s_KM50_C[i].OutLimitL	= IniFile->ReadFloat  (sSEC, "OutLimitL", -1000 );
		s_KM50_C[i].OutScaleH	= IniFile->ReadFloat  (sSEC, "OutScaleH",  10000);
		s_KM50_C[i].OutScaleL	= IniFile->ReadFloat  (sSEC, "OutScaleL", -10000);
		s_KM50_C[i].InScaleH 	= IniFile->ReadFloat  (sSEC, "InScaleH" , 5     );
		s_KM50_C[i].InScaleL 	= IniFile->ReadFloat  (sSEC, "InScaleL" , 0	    );
		s_KM50_C[i].sOutUnit 	= IniFile->ReadString (sSEC, "sOutUnit" , "V"   );
		s_KM50_C[i].bMass    	= IniFile->ReadBool	  (sSEC, "bMass"    , false );
		s_KM50_C[i].fData	 	= 0;
	}
}
//---------------------------------------------------------------------------

void __fastcall TclsKM50_CComm::AlwaysCommand()
{
	if( HWCommon->Simulation ) return;

	float frData[10]={0,};

	String sTmp = "0,10";
	Set_Value("READ", sTmp, pLow);

//	sTmp = "11,20";
//	Set_Value("READ", sTmp, pLow);

	sTmp = "51,2";
	Set_Value("READ", sTmp, pLow);

	for( int j = 0; j < iQty; j++)
	{
		ComData_CTRL->Channel = s_KM50_C[j].iChannel;
		frData[j] = StrToFloat(Get_Value("VALUE"));
		frData[j]=(frData[j]-s_KM50_C[j].InScaleL)*(s_KM50_C[j].OutScaleH-s_KM50_C[j].OutScaleL);
		s_KM50_C[j].fData=frData[j]/(s_KM50_C[j].InScaleH-s_KM50_C[j].InScaleL)+s_KM50_C[j].OutScaleL;

		if( s_KM50_C[j].fData >= 1000000 ) s_KM50_C[j].fData = s_KM50_C[j].fData / 1000.0;
	}
}
//---------------------------------------------------------------------------

