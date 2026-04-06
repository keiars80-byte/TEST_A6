//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmTipCleaning2.h"

#include "uJobDataList.h"
#include "uLanguageConvertor.h" // Kevin add : Language convertor
#include "uHWEngineObject.h"
#include "uJobEndMessage.h"

#include "uXMLTipCleaning.h"
#include "uXMLTipCleaning.h"

#include "uAutoLinear.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmTipCleaning2 *frmTipCleaning2;
//---------------------------------------------------------------------------

__fastcall TfrmTipCleaning2::TfrmTipCleaning2(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearSetFLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtFLX->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	edtFLY->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_GANTRY"]);

}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearSetFRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtFRX->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_RIGHT_HEAD"]);
	edtFRY->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_GANTRY"]);

}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearSetRLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtRLX->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_LEFT_HEAD"]);
	edtRLY->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_GANTRY"]);

}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearMoveRRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	float x = StrToFloat(edtRRX->Text);
	float y = StrToFloat(edtRRY->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = FloatToStr(x);
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(y);
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearMoveFLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	float flx = StrToFloat(edtFLX->Text);
	float fly = StrToFloat(edtFLY->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(flx);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(fly);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearMoveFRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	float x = StrToFloat(edtFRX->Text);
    float y = StrToFloat(edtFRY->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(x);
	JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(y);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearMoveRLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	float x = StrToFloat(edtRLX->Text);
	float y = StrToFloat(edtRLY->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(x);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(y);
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearSetRRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtRRX->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_RIGHT_HEAD"]);
	edtRRY->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_GANTRY"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnCountResetClick(TObject *Sender)
{
	edtFLCount->Text = "0";
	edtFRCount->Text = "0";
	edtRLCount->Text = "0";
	edtRRCount->Text = "0";
}
//---------------------------------------------------------------------------

void TfrmTipCleaning2::LoadData()
{
    TipCleaningData->SetDefaultPath = "DATASECTION|TIPCLEANING";

    edtFLX     ->Text = TipCleaningData->Value["Front left head"]["X_Position"];
	edtFLY     ->Text = TipCleaningData->Value["Front left head"]["Y_Position"];
	edtCameraFL->Text = TipCleaningData->Value["Front left head"]["Camera"];
	edtFRX     ->Text = TipCleaningData->Value["Front right head"]["X_Position"];
	edtFRY     ->Text = TipCleaningData->Value["Front right head"]["Y_Position"];
	edtCameraFR->Text = TipCleaningData->Value["Front right head"]["Camera"];
	edtRLX     ->Text = TipCleaningData->Value["Rear left head"]["X_Position"];
	edtRLY     ->Text = TipCleaningData->Value["Rear left head"]["Y_Position"];
	edtCameraRL->Text = TipCleaningData->Value["Rear left head"]["Camera"];
	edtRRX     ->Text = TipCleaningData->Value["Rear right head"]["X_Position"];
	edtRRY     ->Text = TipCleaningData->Value["Rear right head"]["Y_Position"];
	edtCameraRR->Text = TipCleaningData->Value["Rear right head"]["Camera"];
	edtIndex   ->Text = TipCleaningData->Value["Stage"]["Index"];
	edtTheta   ->Text = TipCleaningData->Value["Stage"]["Theta"];

	edtContact ->Text = TipCleaningData->Value["Contact Count"]["Value"]    ;

	edtFLCount     ->Text = TipCleaningData->Value["Front left contact"]["Value"]   ;
	edtFRCount     ->Text = TipCleaningData->Value["Front right contact"]["Value"]  ;
	edtRLCount     ->Text = TipCleaningData->Value["Rear left contact"]["Value"]    ;
	edtRRCount     ->Text = TipCleaningData->Value["Rear right contact"]["Value"]   ;

	edt_Rcp_XRange->Text	= 	TipCleaningData->Value["RECIPE"]["XRANGE"];
	edt_Rcp_YRange->Text    =   TipCleaningData->Value["RECIPE"]["YRANGE"];
	edt_Rcp_XStep ->Text    =   TipCleaningData->Value["RECIPE"]["XSTEP"];
	edt_Rcp_YStep ->Text    =   TipCleaningData->Value["RECIPE"]["YSTEP"];
	edt_Rcp_XIdx  ->Text    =   TipCleaningData->Value["RECIPE"]["XIDX"];
	edt_Rcp_YIdx  ->Text    =   TipCleaningData->Value["RECIPE"]["YIDX"];
	edt_Rcp_CycleCnt->Text  = 	TipCleaningData->Value["RECIPE"]["CYCLE_CNT"];

	edtMaxCounter  ->Text = TipCleaningData->Value["Max Contact"]["Value"]   ;

	// Kevin add 2014.11.05 : Pin LRA (진동 )
//	if( TipCleaningData->Value["PIN_LRA"]["Value"] == "True" ) chkPIN_LRA->Checked = true;
//	else                                                       chkPIN_LRA->Checked = false;

	// Kevin Modify : Tip Cleaning Enable / Disable 추가
	rgrpEnabled->ItemIndex = StrToIntDef(TipCleaningData->Value["Enabled"]["Value"],0);

	edtFLX_2     ->Text = TipCleaningData->Value["Front left head_2"]["X_Position"];
	edtFLY_2     ->Text = TipCleaningData->Value["Front left head_2"]["Y_Position"];
	edtCameraFL_2->Text = TipCleaningData->Value["Front left head_2"]["Camera"];
	edtFRX_2     ->Text = TipCleaningData->Value["Front right head_2"]["X_Position"];
	edtFRY_2     ->Text = TipCleaningData->Value["Front right head_2"]["Y_Position"];
	edtCameraFR_2->Text = TipCleaningData->Value["Front right head_2"]["Camera"];
	edtRLX_2     ->Text = TipCleaningData->Value["Rear left head_2"]["X_Position"];
	edtRLY_2     ->Text = TipCleaningData->Value["Rear left head_2"]["Y_Position"];
	edtCameraRL_2->Text = TipCleaningData->Value["Rear left head_2"]["Camera"];
	edtRRX_2     ->Text = TipCleaningData->Value["Rear right head_2"]["X_Position"];
	edtRRY_2     ->Text = TipCleaningData->Value["Rear right head_2"]["Y_Position"];
	edtCameraRR_2->Text = TipCleaningData->Value["Rear right head_2"]["Camera"];

	edtContact_2 ->Text = TipCleaningData->Value["Contact Count_2"]["Value"]    ;

	edtFLCount_2     ->Text = TipCleaningData->Value["Front left contact_2"]["Value"]   ;
	edtFRCount_2     ->Text = TipCleaningData->Value["Front right contact_2"]["Value"]  ;
	edtRLCount_2     ->Text = TipCleaningData->Value["Rear left contact_2"]["Value"]    ;
	edtRRCount_2     ->Text = TipCleaningData->Value["Rear right contact_2"]["Value"]   ;

//	edt_Rcp_XRange_2->Text	= 	TipCleaningData->Value["RECIPE"]["XRANGE"];
//	edt_Rcp_YRange_2->Text    =   TipCleaningData->Value["RECIPE"]["YRANGE"];
//	edt_Rcp_XStep_2 ->Text    =   TipCleaningData->Value["RECIPE"]["XSTEP"];
//	edt_Rcp_YStep_2 ->Text    =   TipCleaningData->Value["RECIPE"]["YSTEP"];
//	edt_Rcp_XIdx_2  ->Text    =   TipCleaningData->Value["RECIPE"]["XIDX"];
//	edt_Rcp_YIdx_2  ->Text    =   TipCleaningData->Value["RECIPE"]["YIDX"];
//	edt_Rcp_CycleCnt_2->Text  = 	TipCleaningData->Value["RECIPE"]["CYCLE_CNT"];

	edtMaxCounter_2  ->Text = TipCleaningData->Value["Max Contact_2"]["Value"]   ;

	// Kevin Modify : Tip Cleaning Enable / Disable 추가
	rgrpEnabled_2->ItemIndex = StrToIntDef(TipCleaningData->Value["Enabled_2"]["Value"],0);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::btnSaveClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

    SaveData();
}
//---------------------------------------------------------------------------

void TfrmTipCleaning2::SaveData()
{
    TipCleaningData->SetDefaultPath = "DATASECTION|TIPCLEANING";

	TipCleaningData->Value["Front left head"]["X_Position"]     =  edtFLX      ->Text;
	TipCleaningData->Value["Front left head"]["Y_Position"]     =  edtFLY      ->Text;
	TipCleaningData->Value["Front left head"]["Camera"]         =  edtCameraFL ->Text;
	TipCleaningData->Value["Front right head"]["X_Position"]    =  edtFRX      ->Text;
	TipCleaningData->Value["Front right head"]["Y_Position"]    =  edtFRY      ->Text;
	TipCleaningData->Value["Front right head"]["Camera"]        =  edtCameraFR ->Text;
	TipCleaningData->Value["Rear left head"]["X_Position"]      =  edtRLX      ->Text;
	TipCleaningData->Value["Rear left head"]["Y_Position"]      =  edtRLY      ->Text;
	TipCleaningData->Value["Rear left head"]["Camera"]          =  edtCameraRL ->Text;
	TipCleaningData->Value["Rear right head"]["X_Position"]     =  edtRRX      ->Text;
	TipCleaningData->Value["Rear right head"]["Y_Position"]     =  edtRRY      ->Text;
	TipCleaningData->Value["Rear right head"]["Camera"]         =  edtCameraRR ->Text;
	TipCleaningData->Value["Stage"]["Index"]                    =  edtIndex    ->Text;
	TipCleaningData->Value["Stage"]["Theta"]                    =  edtTheta    ->Text;
	TipCleaningData->Value["Contact Count"]["Value"]       		=  edtContact  ->Text;

	TipCleaningData->Value["Max Contact"]["Value"]     			=  edtMaxCounter ->Text;

	TipCleaningData->Value["Front left contact"]["Value"]       =  edtFLCount  ->Text;
	TipCleaningData->Value["Front right contact"]["Value"]      =  edtFRCount  ->Text;
	TipCleaningData->Value["Rear left contact"]["Value"]        =  edtRLCount  ->Text;
	TipCleaningData->Value["Rear right contact"]["Value"]       =  edtRRCount  ->Text;

	TipCleaningData->Value["RECIPE"]["XRANGE"]       			= edt_Rcp_XRange->Text;
	TipCleaningData->Value["RECIPE"]["YRANGE"]                  = edt_Rcp_YRange->Text;
	TipCleaningData->Value["RECIPE"]["XSTEP"]                   = edt_Rcp_XStep ->Text;
	TipCleaningData->Value["RECIPE"]["YSTEP"]                   = edt_Rcp_YStep ->Text;
	TipCleaningData->Value["RECIPE"]["XIDX"]                    = edt_Rcp_XIdx  ->Text;
	TipCleaningData->Value["RECIPE"]["YIDX"]                    = edt_Rcp_YIdx  ->Text;
	TipCleaningData->Value["RECIPE"]["CYCLE_CNT"]               = edt_Rcp_CycleCnt->Text;

	// Kevin Modify : Tip Cleaning Enable / Disable 추가
	TipCleaningData->Value["Enabled"]["Value"] = IntToStr(rgrpEnabled->ItemIndex);

	TipCleaningData->Value["Front left head_2"]["X_Position"]    =  edtFLX_2      ->Text;
	TipCleaningData->Value["Front left head_2"]["Y_Position"]    =  edtFLY_2      ->Text;
	TipCleaningData->Value["Front left head_2"]["Camera"]    =  edtCameraFL_2 ->Text;
	TipCleaningData->Value["Front right head_2"]["X_Position"]    =  edtFRX_2      ->Text;
	TipCleaningData->Value["Front right head_2"]["Y_Position"]    =  edtFRY_2      ->Text;
	TipCleaningData->Value["Front right head_2"]["Camera"]    =  edtCameraFR_2 ->Text;
	TipCleaningData->Value["Rear left head_2"]["X_Position"]    =  edtRLX_2      ->Text;
	TipCleaningData->Value["Rear left head_2"]["Y_Position"]   =  edtRLY_2      ->Text;
	TipCleaningData->Value["Rear left head_2"]["Camera"]   =  edtCameraRL_2 ->Text;
	TipCleaningData->Value["Rear right head_2"]["X_Position"]   =  edtRRX_2      ->Text;
	TipCleaningData->Value["Rear right head_2"]["Y_Position"]    =  edtRRY_2      ->Text;
	TipCleaningData->Value["Rear right head_2"]["Camera"]    =  edtCameraRR_2 ->Text;

	TipCleaningData->Value["Contact Count_2"]["Value"]       		=  edtContact_2  ->Text;

	TipCleaningData->Value["Max Contact_2"]["Value"]     			=  edtMaxCounter_2 ->Text;

	TipCleaningData->Value["Front left contact_2"]["Value"]       =  edtFLCount_2  ->Text;
	TipCleaningData->Value["Front right contact_2"]["Value"]      =  edtFRCount_2  ->Text;
	TipCleaningData->Value["Rear left contact_2"]["Value"]        =  edtRLCount_2  ->Text;
	TipCleaningData->Value["Rear right contact_2"]["Value"]       =  edtRRCount_2  ->Text;

//	TipCleaningData->Value["RECIPE"]["XRANGE"]       			= edt_Rcp_XRange_2->Text;
//	TipCleaningData->Value["RECIPE"]["YRANGE"]                  = edt_Rcp_YRange_2->Text;
//	TipCleaningData->Value["RECIPE"]["XSTEP"]                   = edt_Rcp_XStep_2 ->Text;
//	TipCleaningData->Value["RECIPE"]["YSTEP"]                   = edt_Rcp_YStep_2 ->Text;
//	TipCleaningData->Value["RECIPE"]["XIDX"]                    = edt_Rcp_XIdx_2  ->Text;
//	TipCleaningData->Value["RECIPE"]["YIDX"]                    = edt_Rcp_YIdx_2  ->Text;
//	TipCleaningData->Value["RECIPE"]["CYCLE_CNT"]               = edt_Rcp_CycleCnt_2->Text;

	// Kevin Modify : Tip Cleaning Enable / Disable 추가
	TipCleaningData->Value["Enabled_2"]["Value"] = IntToStr(rgrpEnabled_2->ItemIndex);

	TipCleaningData->Save();
}

void __fastcall TfrmTipCleaning2::FormClose(TObject *Sender,
		TCloseAction &Action)
{
	Action = caFree;
	frmTipCleaning2 = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::FormShow(TObject *Sender)
{
	for( int i = 1; i < 10; i++ )
	{
		float j = i * 0.5;
		String Time = FloatToStr(j);
	}

	for( int i = 1; i < 100; i++ )
	{
		String Intensity = IntToStr(i);
	}

	LoadData();

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::btnStartClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to execute Tip Cleaning?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Variable["TipCleaning"]["FORCE"] = "TRUE" ;
	JobDataList->Start("TipCleaning") ;

	JobEndCheck->AddMsg("TipCleaning","Tip cleaning finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::btnStopClick(TObject *Sender)
{
    JobDataList->Stop("TipCleaning");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnIndexPosSetClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	edtIndex->Text = FormatFloat("###################.0000", HWEngine->ReadLP["STAGE_INDEX"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnThetaPosSetClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	edtTheta->Text = FormatFloat("###################.0", HWEngine->ReadLP["STAGE_THETA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnIndexPosMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloatDef(edtIndex->Text,0);
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnThetaPosMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloatDef(edtTheta->Text,0);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnCameraSetFLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	edtCameraFL->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_LEFT_CAMERA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnCameraSetFRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtCameraFR->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_RIGHT_CAMERA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnCameraSetRLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtCameraRL->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_LEFT_CAMERA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnCameraSetRRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtCameraRR->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_RIGHT_CAMERA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::btnHeadPinAirBlowOnClick(TObject *Sender)
{
	bool chk = false;

	_IOOnOff ret1 = HWEngine->OnOff["FL_HEAD_SAFETY_POS"];
	_IOOnOff ret2 = HWEngine->OnOff["FR_HEAD_SAFETY_POS"];
	_IOOnOff ret3 = HWEngine->OnOff["RL_HEAD_SAFETY_POS"];
	_IOOnOff ret4 = HWEngine->OnOff["RR_HEAD_SAFETY_POS"];

	if( ret1 == ioOn && ret2 == ioOn && ret3 == true && ret4 == true )
	{
		chk = true;
	}
	else
	{
		chk = false;
	}

	if( chk == false )
	{
		MessageDlg("Linear Head가 안전위치가 아닙니다.\n안전위치 이동 후 사용 바랍니다.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
    }

//	if( HWEngine->IOExist["FL_HEATING_SOL"] == true )	HWEngine->OnOff["FL_HEATING_SOL"] = ioOn;
//	if( HWEngine->IOExist["FR_HEATING_SOL"] == true )	HWEngine->OnOff["FR_HEATING_SOL"] = ioOn;
//	if( HWEngine->IOExist["RL_HEATING_SOL"] == true )	HWEngine->OnOff["RL_HEATING_SOL"] = ioOn;
//	if( HWEngine->IOExist["RR_HEATING_SOL"] == true )	HWEngine->OnOff["RR_HEATING_SOL"] = ioOn;

	if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"] = ioOn;
	if( HWEngine->IOExist["HEAD_AIR_BLOW_1"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_1"] = ioOn;
	if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOn;

	if( HWEngine->IOExist["FRONT_PIN_BLOW"] == true )	HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOn;
	if( HWEngine->IOExist["REAR_PIN_BLOW"] == true )	HWEngine->OnOff["REAR_PIN_BLOW"] = ioOn;
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::btnHeadPinAirBlowOffClick(TObject *Sender)
{
//	if( HWEngine->IOExist["FL_HEATING_SOL"] == true )	HWEngine->OnOff["FL_HEATING_SOL"]  = ioOff;
//	if( HWEngine->IOExist["FR_HEATING_SOL"] == true )	HWEngine->OnOff["FR_HEATING_SOL"]  = ioOff;
//	if( HWEngine->IOExist["RL_HEATING_SOL"] == true )	HWEngine->OnOff["RL_HEATING_SOL"]  = ioOff;
//	if( HWEngine->IOExist["RR_HEATING_SOL"] == true )	HWEngine->OnOff["RR_HEATING_SOL"]  = ioOff;

	if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"]   = ioOff;
	if( HWEngine->IOExist["HEAD_AIR_BLOW_1"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_1"] = ioOff;
	if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOff;

	if( HWEngine->IOExist["FRONT_PIN_BLOW"] == true )	HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOff;
	if( HWEngine->IOExist["REAR_PIN_BLOW"] == true )	HWEngine->OnOff["REAR_PIN_BLOW"] = ioOff;
}
//---------------------------------------------------------------------------


void __fastcall TfrmTipCleaning2::edt_Rcp_IdxResetClick(TObject *Sender)
{
	edt_Rcp_XIdx->Text 		= "0";
	edt_Rcp_YIdx->Text 		= "0";
	edt_Rcp_CycleCnt->Text  =  "0";

	//Uini->TipCleaningNowCntWrite();
}
//---------------------------------------------------------------------------


void __fastcall TfrmTipCleaning2::sbtnCountReset_2Click(TObject *Sender)
{
	edtFLCount_2->Text = "0";
	edtFRCount_2->Text = "0";
	edtRLCount_2->Text = "0";
	edtRRCount_2->Text = "0";
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::edt_Rcp_IdxReset_2Click(TObject *Sender)
{
	edt_Rcp_XIdx_2->Text 		= "0";
	edt_Rcp_YIdx_2->Text 		= "0";
	edt_Rcp_CycleCnt_2->Text  	=  "0";
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearSetFL_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtFLX_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	edtFLY_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_GANTRY"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearMoveFL_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float flx = StrToFloat(edtFLX_2->Text);
	float fly = StrToFloat(edtFLY_2->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(flx);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(fly);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnCameraSetFL_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	edtCameraFL_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_LEFT_CAMERA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearSetRL_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtRLX_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_LEFT_HEAD"]);
	edtRLY_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_GANTRY"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearMoveRL_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float x = StrToFloat(edtRLX_2->Text);
	float y = StrToFloat(edtRLY_2->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(x);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(y);
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnCameraSetRL_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtCameraRL_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_LEFT_CAMERA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearSetRR_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtRRX_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_RIGHT_HEAD"]);
	edtRRY_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_GANTRY"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearMoveRR_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	float x = StrToFloat(edtRRX_2->Text);
	float y = StrToFloat(edtRRY_2->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = FloatToStr(x);
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(y);
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnCameraSetRR_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtCameraRR_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_RIGHT_CAMERA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearSetFR_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtFRX_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_RIGHT_HEAD"]);
	edtFRY_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_GANTRY"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnLinearMoveFR_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	float x = StrToFloat(edtFRX_2->Text);
    float y = StrToFloat(edtFRY_2->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(x);
	JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(y);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmTipCleaning2::sbtnCameraSetFR_2Click(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtCameraFR_2->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_RIGHT_CAMERA"]);
}
//---------------------------------------------------------------------------


