//---------------------------------------------------------------------------
// JJangse 2018.07.12 : GoldPlate
#include <vcl.h>
#pragma hdrstop

#include "uFrmGoldPlate.h"

#include "uJobDataList.h"
#include "uLanguageConvertor.h" // Kevin add : Language convertor
#include "uHWEngineObject.h"
#include "uCommon.h"
#include "uJobEndMessage.h"

#include "uXMLGoldPlate.h"
#include "uAutoGoldPlate.h"
#include "uAutoLinear.h"


//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmGoldenPlate *frmGoldenPlate;
//---------------------------------------------------------------------------

__fastcall TfrmGoldenPlate::TfrmGoldenPlate(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::FormCreate(TObject *Sender)
{
//
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::FormShow(TObject *Sender)
{
	LoadData();

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;

	grboxFL->Visible = true;
	grboxFC->Visible = false;
	grboxFR->Visible = true;
	grboxRL->Visible = true;
	grboxRC->Visible = false;
	grboxRR->Visible = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::FormCloseQuery(TObject *Sender, bool &CanClose)
{
//
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::FormDestroy(TObject *Sender)
{
	frmGoldenPlate = NULL;
}
//---------------------------------------------------------------------------

void TfrmGoldenPlate::LoadData()
{
	GoldPlateData->SetDefaultPath = "DATASECTION|GOLDPLATE";

	edtFLX     ->Text = GoldPlateData->Value["Front left head"]["X_Position"];
	edtFLY     ->Text = GoldPlateData->Value["Front left head"]["Y_Position"];
	edtCameraFL->Text = GoldPlateData->Value["Front left head"]["Camera"];
	edtFCX     ->Text = GoldPlateData->Value["Front center head"]["X_Position"];
	edtFCY     ->Text = GoldPlateData->Value["Front center head"]["Y_Position"];
	edtCameraFC->Text = GoldPlateData->Value["Front center head"]["Camera"];
	edtFRX     ->Text = GoldPlateData->Value["Front right head"]["X_Position"];
	edtFRY     ->Text = GoldPlateData->Value["Front right head"]["Y_Position"];
	edtCameraFR->Text = GoldPlateData->Value["Front right head"]["Camera"];
	edtRLX     ->Text = GoldPlateData->Value["Rear left head"]["X_Position"];
	edtRLY     ->Text = GoldPlateData->Value["Rear left head"]["Y_Position"];
	edtCameraRL->Text = GoldPlateData->Value["Rear left head"]["Camera"];
	edtRCX     ->Text = GoldPlateData->Value["Rear center head"]["X_Position"];
	edtRCY     ->Text = GoldPlateData->Value["Rear center head"]["Y_Position"];
	edtCameraRC->Text = GoldPlateData->Value["Rear center head"]["Camera"];
	edtRRX     ->Text = GoldPlateData->Value["Rear right head"]["X_Position"];
	edtRRY     ->Text = GoldPlateData->Value["Rear right head"]["Y_Position"];
	edtCameraRR->Text = GoldPlateData->Value["Rear right head"]["Camera"];
	edtIndex   ->Text = GoldPlateData->Value["Stage"]["Index"];
	edtTheta   ->Text = GoldPlateData->Value["Stage"]["Theta"];

	edtMaxCounter->Text = GoldPlateData->Value["Max Contact"]["Value"];

	edtFLCount  ->Text  = GoldPlateData->Value["Front left contact"]["Value"];
	edtFRCount  ->Text	= GoldPlateData->Value["Front right contact"]["Value"];
	edtRLCount  ->Text	= GoldPlateData->Value["Rear left contact"]["Value"];
	edtRRCount  ->Text	= GoldPlateData->Value["Rear right contact"]["Value"];

	rgrpEnabled->ItemIndex = StrToIntDef(GoldPlateData->Value["Enabled"]["Value"],0);
	rgrpTesterEnabled->ItemIndex = StrToIntDef(GoldPlateData->Value["Tester Enabled"]["Value"],0);
}
//---------------------------------------------------------------------------

void TfrmGoldenPlate::SaveData()
{
	int Ret = MessageDlg("Do you want to Save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( Ret != mrYes ) return;

	GoldPlateData->SetDefaultPath = "DATASECTION|GOLDPLATE";

	GoldPlateData->Value["Front left head"]["X_Position"]     =  edtFLX      ->Text;
	GoldPlateData->Value["Front left head"]["Y_Position"]     =  edtFLY      ->Text;
	GoldPlateData->Value["Front left head"]["Camera"]         =  edtCameraFL ->Text;
	GoldPlateData->Value["Front center head"]["X_Position"]   =  edtFCX      ->Text;
	GoldPlateData->Value["Front center head"]["Y_Position"]   =  edtFCY      ->Text;
	GoldPlateData->Value["Front center head"]["Camera"]       =  edtCameraFC ->Text;
	GoldPlateData->Value["Front right head"]["X_Position"]    =  edtFRX      ->Text;
	GoldPlateData->Value["Front right head"]["Y_Position"]    =  edtFRY      ->Text;
	GoldPlateData->Value["Front right head"]["Camera"]        =  edtCameraFR ->Text;
	GoldPlateData->Value["Rear left head"]["X_Position"]      =  edtRLX      ->Text;
	GoldPlateData->Value["Rear left head"]["Y_Position"]      =  edtRLY      ->Text;
	GoldPlateData->Value["Rear left head"]["Camera"]          =  edtCameraRL ->Text;
	GoldPlateData->Value["Rear center head"]["X_Position"]    =  edtRCX      ->Text;
	GoldPlateData->Value["Rear center head"]["Y_Position"]    =  edtRCY      ->Text;
	GoldPlateData->Value["Rear center head"]["Camera"]        =  edtCameraRC ->Text;
	GoldPlateData->Value["Rear right head"]["X_Position"]     =  edtRRX      ->Text;
	GoldPlateData->Value["Rear right head"]["Y_Position"]     =  edtRRY      ->Text;
	GoldPlateData->Value["Rear right head"]["Camera"]         =  edtCameraRR ->Text;
	GoldPlateData->Value["Stage"]["Index"]                    =  edtIndex    ->Text;
	GoldPlateData->Value["Stage"]["Theta"]                    =  edtTheta    ->Text;
	GoldPlateData->Value["Enabled"]["Value"] = IntToStr(rgrpEnabled->ItemIndex);
	GoldPlateData->Value["Tester Enabled"]["Value"] = IntToStr(rgrpTesterEnabled->ItemIndex);

	GoldPlateData->Value["Max Contact"]["Value"]     			=  edtMaxCounter ->Text;

	GoldPlateData->Value["Front left contact"]["Value"]       =  edtFLCount  ->Text;
	GoldPlateData->Value["Front right contact"]["Value"]      =  edtFRCount  ->Text;
	GoldPlateData->Value["Rear left contact"]["Value"]        =  edtRLCount  ->Text;
	GoldPlateData->Value["Rear right contact"]["Value"]       =  edtRRCount  ->Text;

	GoldPlateData->Save();
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnLinearSetFLClick(TObject *Sender)
{
	int nTag;
	int Ret = mrNone;

	TSpeedButton *tmp;

	tmp = dynamic_cast <TSpeedButton *> (Sender);

	nTag = tmp->Tag;

	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float flx = StrToFloat(edtFLX->Text);
	float fly = StrToFloat(edtFLY->Text);

	switch(nTag)
	{
		case 1 :
			edtFLX->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
			edtFLY->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_GANTRY"]);
		break;

		case 2 :
			Ret = MessageDlg("Do you want to Linear Move?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
			if( Ret == mrYes )
			{
				JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(flx);
				JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(fly);
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
				JobDataList->Start("MoveLinearAll");
			}
		break;

		case 3 :
			edtCameraFL->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_LEFT_CAMERA"]);
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnLinearSetFRClick(TObject *Sender)
{
	int nTag;
	int Ret = mrNone;

	TSpeedButton *tmp;

	tmp = dynamic_cast <TSpeedButton *> (Sender);

	nTag = tmp->Tag;

	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float frx = StrToFloat(edtFRX->Text);
	float fry = StrToFloat(edtFRY->Text);

	switch(nTag)
	{
		case 1 :
			edtFRX->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_RIGHT_HEAD"]);
			edtFRY->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_GANTRY"]);
		break;

		case 2 :
			Ret = MessageDlg("Do you want to Linear Move?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
			if( Ret == mrYes )
			{
				JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(frx);
				JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(fry);
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
				JobDataList->Start("MoveLinearAll");
			}
		break;

		case 3 :
			edtCameraFR->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_RIGHT_CAMERA"]);
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnLinearSetRLClick(TObject *Sender)
{
	int nTag;
	int Ret = mrNone;

	TSpeedButton *tmp;

	tmp = dynamic_cast <TSpeedButton *> (Sender);

	nTag = tmp->Tag;

	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float rlx = StrToFloat(edtRLX->Text);
	float rly = StrToFloat(edtRLY->Text);

	switch(nTag)
	{
		case 1 :
			edtRLX->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_LEFT_HEAD"]);
			edtRLY->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_GANTRY"]);
		break;

		case 2 :
			Ret = MessageDlg("Do you want to Linear Move?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
			if( Ret == mrYes )
			{
				JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(rlx);
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(rly);
				JobDataList->Start("MoveLinearAll");
			}
		break;

		case 3 :
			edtCameraRL->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_LEFT_CAMERA"]);
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnLinearSetRRClick(TObject *Sender)
{
	int nTag;
	int Ret = mrNone;

	TSpeedButton *tmp;

	tmp = dynamic_cast <TSpeedButton *> (Sender);

	nTag = tmp->Tag;

	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float rrx = StrToFloat(edtRRX->Text);
	float rry = StrToFloat(edtRRY->Text);

	switch(nTag)
	{
		case 1 :
			edtRRX->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_RIGHT_HEAD"]);
			edtRRY->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_GANTRY"]);
		break;

		case 2 :
			Ret = MessageDlg("Do you want to Linear Move?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
			if( Ret == mrYes )
			{
				JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = FloatToStr(rrx);
				JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(rry);
				JobDataList->Start("MoveLinearAll");
			}
		break;

		case 3 :
			edtCameraRR->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_RIGHT_CAMERA"]);
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnThetaPosSetClick(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	edtTheta->Text = FormatFloat("###################.0", HWEngine->ReadLP["STAGE_THETA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnThetaPosMoveClick(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloatDef(edtTheta->Text,0);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnIndexPosSetClick(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	edtIndex->Text = FormatFloat("###################.0000", HWEngine->ReadLP["STAGE_INDEX"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnIndexPosMoveClick(TObject *Sender)
{
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloatDef(edtIndex->Text,0);
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::btnStartClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}
	int Ret = MessageDlg("Do you want to execute GoldPlated?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( rgrpTesterEnabled->ItemIndex == 0 )	//Disable
	{
		JobDataList->Variable["GoldPlate"]["Tester"] = "FALSE";
	}
	else
	{
		JobDataList->Variable["GoldPlate"]["Tester"] = "TRUE";
	}

	JobDataList->Start("GoldPlate");
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::btnStopClick(TObject *Sender)
{
	JobDataList->Stop("GoldPlate");
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::btnSaveClick(TObject *Sender)
{
	SaveData();
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnLinearSetFCClick(TObject *Sender)
{
	int nTag;
	int Ret = mrNone;

	TSpeedButton *tmp;

	tmp = dynamic_cast <TSpeedButton *> (Sender);

	nTag = tmp->Tag;

	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float fcx = StrToFloat(edtFCX->Text);
	float fcy = StrToFloat(edtFCY->Text);

	switch(nTag)
	{
		case 1 :
			edtFCX->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_CENTER_HEAD"]);
			edtFCY->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_GANTRY"]);
		break;

		case 2 :
			Ret = MessageDlg("Do you want to Linear Move?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
			if( Ret == mrYes )
			{
				JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FC"] = FloatToStr(fcx);
				JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(fcy);
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RC"] = "CAVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			    JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
				JobDataList->Start("MoveLinearAll");
			}
		break;

		case 3 :
			edtCameraFC->Text = FormatFloat("###################.0", HWEngine->ReadLP["FRONT_CENTER_CAMERA"]);
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnLinearSetRCClick(TObject *Sender)
{
	int nTag;
	int Ret = mrNone;

	TSpeedButton *tmp;

	tmp = dynamic_cast <TSpeedButton *> (Sender);

	nTag = tmp->Tag;

	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float rcx = StrToFloat(edtRCX->Text);
	float rcy = StrToFloat(edtRCY->Text);

	switch(nTag)
	{
		case 1 :
			edtRCX->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_CENTER_HEAD"]);
			edtRCY->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_GANTRY"]);
		break;

		case 2 :
			Ret = MessageDlg("Do you want to Linear Move?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
			if( Ret == mrYes )
			{
				JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FC"] = "CAVOID";
				JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RC"] = FloatToStr(rcx);
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(rcy);
				JobDataList->Start("MoveLinearAll");
			}
		break;

		case 3 :
			edtCameraRC->Text = FormatFloat("###################.0", HWEngine->ReadLP["REAR_CENTER_CAMERA"]);
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmGoldenPlate::sbtnCountResetClick(TObject *Sender)
{
	edtFLCount->Text = "0";
	edtFRCount->Text = "0";
	edtRLCount->Text = "0";
	edtRRCount->Text = "0";
}
//---------------------------------------------------------------------------

