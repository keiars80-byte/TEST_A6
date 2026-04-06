//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmSpeedData.h"

#include "uCommon.h"
#include "uLogCommon.h"

#include "uXMLSpeedData.h"

#include <memory>
#include <IniFiles.hpp>

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmSpeedData *frmSpeedData;
//---------------------------------------------------------------------------
__fastcall TfrmSpeedData::TfrmSpeedData(TComponent* Owner)
	: TForm(Owner)
{
	SelectedHead   = NULL;
	SelectedLinear = NULL;
	SelectedStage  = NULL;

	if( UserData.Level == "0" )
	{
		chkIntkSpd->Visible = true;
	}
	else
	{
		chkIntkSpd->Visible = false;
		chkIntkSpd->Checked = true;
	}
}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::tbarHead2Change(TObject *Sender)
{
    TTrackBar *tBar = (TTrackBar *) Sender;

    float Mag = 100;
    if (SelectedHead == NULL)
    {
		return ;
    }
    SelectedHead->Text = (tBar->Max - tBar->Position) / Mag;
}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::edtProberLowEnter(TObject *Sender)
{
    SelectedHead = (TEdit *) Sender;
}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::btnCloseClick(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::tbarStage2Change(TObject *Sender)
{

    TTrackBar *tBar = (TTrackBar *) Sender;
    float Mag = 100;
    if (SelectedStage == NULL)
    {
        return ;
    }
    SelectedStage->Text = (tBar->Max - tBar->Position) / Mag;
}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::tbarLinear2Change(TObject *Sender)
{
    TTrackBar *tBar = (TTrackBar *) Sender;
    float Mag = 100;
    if (SelectedLinear == NULL)
    {
        return ;
    }
    SelectedLinear->Text = (tBar->Max - tBar->Position) / Mag;

}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::OnEnterLinear(TObject *Sender)
{
	//
	tbarLinear2->Enabled = true;
	SelectedLinear = (TEdit *) Sender;

}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::OnEnterStage(TObject *Sender)
{
    //
    SelectedStage = (TEdit *) Sender;
}
//---------------------------------------------------------------------------

void __fastcall TfrmSpeedData::FormDestroy(TObject *Sender)
{
	frmSpeedData = NULL;
}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::btnLoadDataClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to load?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( Ret != mrYes ) return;

	LoadHead();
    LoadStage();
	LoadLinear();
	LoadDoor();

	// Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
	//LoadDoorOpenSpeed();
}
//---------------------------------------------------------------------------

void TfrmSpeedData::LoadHead()
{
	edtProberLow    ->Text 	        = SpeedData->GetAttribute("DATASECTION|HEAD", "Prober Card Low", "Value");
	edtProberMiddle ->Text 	        = SpeedData->GetAttribute("DATASECTION|HEAD", "Prober Card Middle", "Value");
	edtProberHigh   ->Text 	        = SpeedData->GetAttribute("DATASECTION|HEAD", "Prober Card High", "Value");
	edtProberMove   ->Text 	        = SpeedData->GetAttribute("DATASECTION|HEAD", "Probe Card Move", "Value");
	edtProberContact->Text 	        = SpeedData->GetAttribute("DATASECTION|HEAD", "Probe Card Contact", "Value");
	edtCameraLow    ->Text 	        = SpeedData->GetAttribute("DATASECTION|HEAD", "Camera Low", "Value");
	edtCameraMiddle ->Text 	        = SpeedData->GetAttribute("DATASECTION|HEAD", "Camera Middle", "Value");
	edtCameraHigh   ->Text 	        = SpeedData->GetAttribute("DATASECTION|HEAD", "Camera High", "Value");
	edtCameraMove   ->Text 			= SpeedData->GetAttribute("DATASECTION|HEAD", "Camera Move", "Value");
	edtCameraFocus  ->Text 			= SpeedData->GetAttribute("DATASECTION|HEAD", "Camera Auto Focus", "Value");
	edtCameraFocusAccTime  ->Text   = SpeedData->GetAttribute("DATASECTION|HEAD", "Camera Focus Acc Time", "Value");
	edtCameraNormalAccTime ->Text   = SpeedData->GetAttribute("DATASECTION|HEAD", "Camera Normal Acc Time", "Value");
}

void TfrmSpeedData::LoadStage()
{
    edtStageLow ->Text      = SpeedData->GetAttribute("DATASECTION|STAGE", "Stage Low", "Value");
    edtStageMiddle->Text    = SpeedData->GetAttribute("DATASECTION|STAGE", "Stage Middle", "Value");
    edtStageHigh->Text      = SpeedData->GetAttribute("DATASECTION|STAGE", "Stage High", "Value");
	edtStageVeryLow->Text   = SpeedData->GetAttribute("DATASECTION|STAGE", "Stage Very Low", "Value");
	edtStageMove->Text   	= SpeedData->GetAttribute("DATASECTION|STAGE", "Stage Move", "Value");

    edtThetaLow->Text       = SpeedData->GetAttribute("DATASECTION|STAGE", "Theta Low", "Value");
    edtThetaMiddle->Text    = SpeedData->GetAttribute("DATASECTION|STAGE", "Theta Middle", "Value");
    edtThetaHigh->Text      = SpeedData->GetAttribute("DATASECTION|STAGE", "Theta High", "Value");
    edtThetaMove->Text      = SpeedData->GetAttribute("DATASECTION|STAGE", "Theta Move", "Value");
    edtThetaVeryLow->Text   = SpeedData->GetAttribute("DATASECTION|STAGE", "Theta Very Low", "Value");

	edtLiftLow->Text       = SpeedData->GetAttribute("DATASECTION|STAGE", "Lift Low", "Value");
	edtLiftMiddle->Text    = SpeedData->GetAttribute("DATASECTION|STAGE", "Lift Middle", "Value");
	edtLiftHigh->Text      = SpeedData->GetAttribute("DATASECTION|STAGE", "Lift High", "Value");
	edtLiftMove->Text      = SpeedData->GetAttribute("DATASECTION|STAGE", "Lift Move", "Value");
	edtLiftVeryLow->Text   = SpeedData->GetAttribute("DATASECTION|STAGE", "Lift Very Low", "Value");
	edtLiftNormalAcc->Text = SpeedData->GetAttribute("DATASECTION|STAGE", "Lift NormalAcc", "Value");
	edtLiftLowAcc->Text    = SpeedData->GetAttribute("DATASECTION|STAGE", "Lift LowAcc", "Value");
}

void TfrmSpeedData::LoadLinear()
{
	edtLinearLow    ->Text          = SpeedData->GetAttribute("DATASECTION|LINEAR", "Linear Low", "Value");
	edtLinearMiddle ->Text          = SpeedData->GetAttribute("DATASECTION|LINEAR", "Linear Middle", "Value");
	edtLinearHigh   ->Text          = SpeedData->GetAttribute("DATASECTION|LINEAR", "Linear High", "Value");
	edtLinearMove   ->Text          = SpeedData->GetAttribute("DATASECTION|LINEAR", "Linear Move", "Value");
	edtLinearGantryMove->Text 		= SpeedData->GetAttribute("DATASECTION|LINEAR", "Linear Gantry Move", "Value");
	edtLinearVeryLow->Text 			= SpeedData->GetAttribute("DATASECTION|LINEAR", "Linear Very Low", "Value");

	edtLinearNormalAccTime->Text 	= SpeedData->GetAttribute("DATASECTION|LINEAR", "Normal AccTime", "Value");
	edtLinearSubSiteAccTime->Text	= SpeedData->GetAttribute("DATASECTION|LINEAR", "SubSite AccTime", "Value");
}

void TfrmSpeedData::LoadDoor()
{
	// TODO : HERE.
	String strSpeed	 = SpeedData->GetAttribute("DATASECTION|DOOR", "Interlock Speed", "Value");
	String strEnable = SpeedData->GetAttribute("DATASECTION|DOOR", "Interlock Enable", "Value");
	DoorOpenSpeed	 = StrToInt(strSpeed);
	bool bSave = false;

	// 180530 fixed by james
	if( UserData.Level == "0" )
	{
		chkIntkSpd->Checked = StrToInt(strEnable);
		chkIntkSpdClick(this->chkIntkSpd);
	}

	do
	{
		if( chkIntkSpd->Checked )
		{
			Panel39->Caption = "Interlock Speed(%) Range(1 ~ 30)%";
			if( DoorOpenSpeed > 30 )
			{
				DoorOpenSpeed = 30;
				SpeedData->SetAttribute("DATASECTION|DOOR", "Interlock Speed", "Value", IntToStr((int)DoorOpenSpeed));
				bSave = true;
				break;
			}
			else if( DoorOpenSpeed < 1 )
			{
				DoorOpenSpeed = 1;
				SpeedData->SetAttribute("DATASECTION|DOOR", "Interlock Speed", "Value", IntToStr((int)DoorOpenSpeed));
				bSave = true;
				break;
			}
		}
		else
		{
			Panel39->Caption = "Interlock Speed(%) Range(1 ~ 100)%";
		}
	}
	while(false);
	//

	if( bSave )
	{
		SpeedData->Save();
	}
	edtDoorOpenSpeed->Color = clWhite;
	edtDoorOpenSpeed->Text = FloatToStr(DoorOpenSpeed);
}

void TfrmSpeedData::SaveHead()
{
	SpeedData->SetAttribute("DATASECTION|HEAD", "Prober Card Low"		, "Value"  , edtProberLow    ->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Prober Card Middle"	, "Value"  , edtProberMiddle ->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Prober Card High"		, "Value"  , edtProberHigh   ->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Probe Card Move"		, "Value"  , edtProberMove   ->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Probe Card Contact"	, "Value"  , edtProberContact->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Camera Low"			, "Value"  , edtCameraLow    ->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Camera Middle"			, "Value"  , edtCameraMiddle ->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Camera High"			, "Value"  , edtCameraHigh   ->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Camera Move"			, "Value"  , edtCameraMove   ->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Camera Auto Focus"		, "Value"  , edtCameraFocus  ->Text      )   ;

	SpeedData->SetAttribute("DATASECTION|HEAD", "Camera Focus Acc Time"	, "Value"  , edtCameraFocusAccTime   ->Text      )   ;
	SpeedData->SetAttribute("DATASECTION|HEAD", "Camera Normal Acc Time", "Value"  , edtCameraNormalAccTime  ->Text      )   ;
}

void TfrmSpeedData::SaveStage()
{
	SpeedData->SetAttribute("DATASECTION|STAGE", "Stage Low"			, "Value"   , edtStageLow ->Text         )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Stage Middle"			, "Value"   , edtStageMiddle->Text       )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Stage High"			, "Value"   , edtStageHigh->Text         )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Stage Very Low"		, "Value" 	, edtStageVeryLow->Text      )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Stage Move"			, "Value"   , edtStageMove ->Text        )      ;

	SpeedData->SetAttribute("DATASECTION|STAGE", "Theta Low"			, "Value"   , edtThetaLow->Text          )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Theta Middle"			, "Value"   , edtThetaMiddle->Text       )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Theta High"			, "Value"   , edtThetaHigh->Text         )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Theta Move"			, "Value"   , edtThetaMove->Text         )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Theta Very Low"		, "Value" 	, edtThetaVeryLow->Text      )      ;

	SpeedData->SetAttribute("DATASECTION|STAGE", "Lift Low"				, "Value"   , edtLiftLow ->Text          )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Lift Middle"			, "Value"   , edtLiftMiddle->Text        )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Lift High"			, "Value"   , edtLiftHigh->Text          )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Lift Very Low"		, "Value" 	, edtLiftVeryLow->Text       )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Lift Move"			, "Value"   , edtLiftMove ->Text         )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Lift NormalAcc"		, "Value"	, edtLiftNormalAcc ->Text    )      ;
	SpeedData->SetAttribute("DATASECTION|STAGE", "Lift LowAcc"			, "Value"   , edtLiftLowAcc ->Text       )      ;
}

void TfrmSpeedData::SaveLinear()
{
	SpeedData->SetAttribute("DATASECTION|LINEAR", "Linear Low", "Value"       ,  edtLinearLow    ->Text  );
	SpeedData->SetAttribute("DATASECTION|LINEAR", "Linear Middle", "Value"    ,  edtLinearMiddle ->Text  );
	SpeedData->SetAttribute("DATASECTION|LINEAR", "Linear High", "Value"      ,  edtLinearHigh   ->Text  );
	SpeedData->SetAttribute("DATASECTION|LINEAR", "Linear Move", "Value"      ,  edtLinearMove   ->Text  );
	SpeedData->SetAttribute("DATASECTION|LINEAR", "Linear Gantry Move", "Value"      ,  edtLinearGantryMove   ->Text  );
	SpeedData->SetAttribute("DATASECTION|LINEAR", "Linear Very Low", "Value"  ,  edtLinearVeryLow->Text  );
	SpeedData->SetAttribute("DATASECTION|LINEAR", "Normal AccTime", "Value"      ,  edtLinearNormalAccTime   ->Text  );
	SpeedData->SetAttribute("DATASECTION|LINEAR", "SubSite AccTime", "Value"  ,  edtLinearSubSiteAccTime->Text  );
}

void TfrmSpeedData::SaveDoor()
{
	// DOTO : HERE.
	// 180530 added by james
	int nMaxLmt = 100;
	String strMsg, strChk;
	if( chkIntkSpd->Checked == true )	{	nMaxLmt = 30;	}

	if( StrToFloatDef(edtDoorOpenSpeed->Text,10) > nMaxLmt )
	{
		strMsg = "Max Speed " + IntToStr(nMaxLmt) + "%";

		MessageDlg(strMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		edtDoorOpenSpeed->Color = clRed;
		return;
	}
	else if( StrToFloatDef(edtDoorOpenSpeed->Text,10) < 1 )
	{
		MessageDlg("Min Speed 1%", mtWarning, TMsgDlgButtons() << mbOK, 0);
		edtDoorOpenSpeed->Color = clRed;
		return;
	}
	//

	edtDoorOpenSpeed->Color = clWhite;
	DoorOpenSpeed = StrToFloatDef(edtDoorOpenSpeed->Text,10);
	SpeedData->SetAttribute("DATASECTION|DOOR", "Interlock Enable"	, "Value"	, IntToStr((int)chkIntkSpd->Checked) );
	SpeedData->SetAttribute("DATASECTION|DOOR", "Interlock Speed"	, "Value"  	, edtDoorOpenSpeed->Text        );
}

void __fastcall TfrmSpeedData::btnSaveDataClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( Ret != mrYes ) return;

	SaveHead();
    SaveStage();
	SaveLinear();
	SaveDoor();
	SpeedData->Save();

	// Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
	//SaveDoorOpenSpeed();
}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::FormShow(TObject *Sender)
{
    LoadHead();
    LoadStage();
	LoadLinear();
	LoadDoor();

	// Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
	//LoadDoorOpenSpeed();

    InitPageIndex(this);
}
//---------------------------------------------------------------------------
void __fastcall TfrmSpeedData::edtLinearNormalAccTimeExit(TObject *Sender)
{
	tbarLinear2->Enabled = false;
}
//---------------------------------------------------------------------------

// Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
void TfrmSpeedData::LoadDoorOpenSpeed()
{
	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	DoorOpenSpeed = iniF->ReadFloat ("Door Open" , "Speed"   , 30	);

	// 180530 fixed by james
	do
	{
    	if( chkIntkSpd->Checked )
		{
			Panel39->Caption = "Interlock Speed(%) Range(1 ~ 30)%";
			if( DoorOpenSpeed > 30 )
			{
				DoorOpenSpeed = 30;
				iniF->WriteFloat ("Door Open" , "Speed"   , DoorOpenSpeed );
				break;
			}
			else if( DoorOpenSpeed < 1 )
			{
				DoorOpenSpeed = 1;
				iniF->WriteFloat ("Door Open" , "Speed"   , DoorOpenSpeed );
				break;
			}
		}
		else
		{
			Panel39->Caption = "Interlock Speed(%) Range(1 ~ 100)%";
		}
	}
	while(false);
	//

	edtDoorOpenSpeed->Text = FloatToStr(DoorOpenSpeed);
}
//---------------------------------------------------------------------------

// Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
void TfrmSpeedData::SaveDoorOpenSpeed()
{
	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	// 180530 added by james
	int nMaxLmt = 0;
	String strMsg;
	if( chkIntkSpd->Checked == true )	{	nMaxLmt = 30;	}
	else                                {	nMaxLmt = 100;	}

	if( StrToFloatDef(edtDoorOpenSpeed->Text,10) > nMaxLmt )
	{
		strMsg = "Max Speed " + IntToStr(nMaxLmt) + "%";

		MessageDlg(strMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		LoadDoorOpenSpeed();
		return;
	}
	else if( StrToFloatDef(edtDoorOpenSpeed->Text,10) < 1 )
	{
		MessageDlg("Min Speed 1%", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	//

	DoorOpenSpeed = StrToFloatDef(edtDoorOpenSpeed->Text,10);

	iniF->WriteFloat ("Door Open" , "Speed"   , DoorOpenSpeed );
}
//---------------------------------------------------------------------------

// 180530 added by james
void __fastcall TfrmSpeedData::chkIntkSpdClick(TObject *Sender)
{
	if( chkIntkSpd->Checked == true )
	{
		Panel39->Caption = "Interlock Speed(%) Range(1 ~ 30)%";
		//LoadDoor();
	}
	else
	{
		Panel39->Caption = "Interlock Speed(%) Range(1 ~ 100)%";
	}
}
//
//---------------------------------------------------------------------------

