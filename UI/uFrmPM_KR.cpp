//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmPM_KR.h"
#include "uFrmLogIn.h"
#include <IniFiles.hpp>

#include <memory>
#include "uHWEngineObject.h"
#include "uHWCommon.h"
#include "clsEMSInterlock.h"
#include "uXMLEtcData.h"
#include "uXMLAlarmDataList.h"
#include "uDMCIMComm.h"

#include "uFrmIOControl.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmPM_KR *frmPM_KR;
//---------------------------------------------------------------------------
__fastcall TfrmPM_KR::TfrmPM_KR(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TfrmPM_KR::btnCloseClick(TObject *Sender)
{
	try
	{
		frmLogIn = new TfrmLogIn(NULL);
		frmLogIn->ShowModal();

		String Type = frmLogIn->Type;

		if (Type == "0")
		{
			//return ;
		}
		else if (Type == "1")
		{
			//delete frmLogIn;
			Close();
		}
		else
		{
			//return;
		}

		if( NULL != frmLogIn )
		{
			delete frmLogIn;
			frmLogIn = NULL;
		}

		if(AlarmList->AlarmExist() == true )	{CIM_STATE.e_Machine_Mode = mmFault;}
		else                                    {CIM_STATE.e_Machine_Mode = mmNormal;}
	}
	catch( ... )
	{

	}


	return;
}
//---------------------------------------------------------------------------
void __fastcall TfrmPM_KR::FormShow(TObject *Sender)
{
	Left=0;
	Top =0;

	String Path  = "";
	String Path1 = "";

	if(HWEngine->OnOff["AUTO_MODE"] == ioOff)
	{
        Path  =  ExtractFilePath(Application->ExeName) + "Image\\Maint.jpg";
		imgPM->Picture->LoadFromFile(Path);
	}
	else
	{
    	Path1 =  ExtractFilePath(Application->ExeName) + "Image\\Auto.jpg";
		imgPM->Picture->LoadFromFile(Path1);
    }

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	this->Left   =  iniF->ReadInteger ("MainForm" , "LEFT"   , 0	);
	this->Top    =  iniF->ReadInteger ("MainForm" , "TOP"    , 0	);
	this->Width  =  iniF->ReadInteger ("MainForm" , "WIDTH"  , 1920 );
	this->Height =  iniF->ReadInteger ("MainForm" , "HEIGHT" , 1050 );

	CIM_STATE.e_Machine_Mode = mmPM;
}
//---------------------------------------------------------------------------
void __fastcall TfrmPM_KR::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmPM_KR=NULL;
}
//---------------------------------------------------------------------------
void __fastcall TfrmPM_KR::btnMaintOnClick(TObject *Sender)
{
	HWEngine->OnOff["MAINT_KEY_LOCK"] = ioOn;
}
//---------------------------------------------------------------------------


void __fastcall TfrmPM_KR::btnClose_tmpClick(TObject *Sender)
{
	try
	{
		frmLogIn = new TfrmLogIn(NULL);
		frmLogIn->ShowModal();

		String Type = frmLogIn->Type;

		if (Type == "0")
		{
			//return ;
		}
		else if (Type == "1")
		{
			//delete frmLogIn;
			Close();
		}
		else
		{
			//return;
		}

		if( NULL != frmLogIn )
		{
			delete frmLogIn;
			frmLogIn = NULL;
		}

		if(AlarmList->AlarmExist() == true )	{CIM_STATE.e_Machine_Mode = mmFault;}
		else                                    {CIM_STATE.e_Machine_Mode = mmNormal;}
	}
	catch( ... )
	{

	}


	return;

}
//---------------------------------------------------------------------------

