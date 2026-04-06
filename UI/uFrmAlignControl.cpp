//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmAlignControl.h"

#include <math.hpp>

#include "uCommon.h"
#include "uHWEngineObject.h"
#include "uJobDataList.h"
#include "uJobEndMessage.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include "uXMLPosData.h"

#include "uAutoStage.h"
#include "uAutoLinear.h"
#include "uXMLEtcData.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmAlignControl *frmAlignControl;
//---------------------------------------------------------------------------
__fastcall TfrmAlignControl::TfrmAlignControl(TComponent* Owner)
    : TForm(Owner)
{
	InterlockMsg = "";

	AlignSetup  = new _XMLAlignData;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::FormShow(TObject *Sender)
{
	InitPageIndex(this);

	InitVisionRecipe(); // Kevin add : Vision Recipe Selection

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;

//	tmrViewButton->Enabled = true;
}
//---------------------------------------------------------------------------

void TfrmAlignControl::Open(String RecipePath)
{
    String Path = ExtractFileName(Application->ExeName);
    Path = "Align\\" + RecipePath;

	AlignSetup->Open(Path);

	LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::sbtnAlignOpenClick(TObject *Sender)
{
	String AlignFile = OpenDialog("Align\\", "Align|*.agn");
    if (AlignFile == "") return;

	String Path = ExtractFileName(AlignFile);
	Path = "Align\\" + Path;

    AlignSetup->Open(Path);
	LoadData();

	this->Caption = "Align Control - " + ExtractFileName(AlignSetup->FileName());
	pnlAlignName->Caption = ExtractFileName(AlignSetup->FileName()) ;

	btnTwoHDAlign->Enabled = true;
	btnOneHDAlign->Enabled = true;
	btnFLMove1->Enabled = true;
	btnFLMove2->Enabled = true;
	btnFLMove3->Enabled = true;
	btnMakeIndexAlign->Enabled = true;
	btnDistanceMoveY->Enabled = true;
	btnDistanceMoveX->Enabled = true;
	btnIndexMove->Enabled = true;
	btnThetaMove->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::sbtnAlignDeleteClick(TObject *Sender)
{
	MessageDlg("Do you want to delete?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	String name = AlignSetup->FileName();
	AlignSetup->Close();
	DeleteFile(name);
	this->Caption = "Align Control";
}
//---------------------------------------------------------------------------

void TfrmAlignControl::LoadData()
{
	AlignSetup->SetDefaultPath = "DATASECTION|GENERAL";
	// DongBin
	if( rdoGlassType->ItemIndex == 2 )
	{
		edtAlignMarkFLX1 -> Text = AlignSetup->Value["FL Align Mark"]["X_Position"];
		edtAlignMarkFLY1 -> Text = AlignSetup->Value["FL Align Mark"]["Y_Position"];

		edtAlignMarkFLX2 -> Text = AlignSetup->Value["FL Align Mark 2"]["X_Position"];
		edtAlignMarkFLY2 -> Text = AlignSetup->Value["FL Align Mark 2"]["Y_Position"];

		edtAlignMarkFLX3 -> Text = AlignSetup->Value["FL Align Mark 3"]["X_Position"];
		edtAlignMarkFLY3 -> Text = AlignSetup->Value["FL Align Mark 3"]["Y_Position"];

		edtAlignMarkLDistanceY -> Text = AlignSetup->Value["FL Second"]["Y_Position"];
		edtAlignMarkLDistanceX -> Text = AlignSetup->Value["FL Third"]["X_Position"];


		edtIndexPos->Text  = AlignSetup->Value["STAGE"]["Index_Position"];
		edtThetaPos->Text  = AlignSetup->Value["STAGE"]["Theta_Position"];
	}
	else if( rdoGlassType->ItemIndex == 0 )	//Glass Type A
	{
		edtAlignMarkFLX1 -> Text = AlignSetup->Value["FL Align Mark_A"]["X_Position"];
		edtAlignMarkFLY1 -> Text = AlignSetup->Value["FL Align Mark_A"]["Y_Position"];

		edtAlignMarkFLX2 -> Text = AlignSetup->Value["FL Align Mark 2_A"]["X_Position"];
		edtAlignMarkFLY2 -> Text = AlignSetup->Value["FL Align Mark 2_A"]["Y_Position"];

		edtAlignMarkFLX3 -> Text = AlignSetup->Value["FL Align Mark 3_A"]["X_Position"];
		edtAlignMarkFLY3 -> Text = AlignSetup->Value["FL Align Mark 3_A"]["Y_Position"];

		edtAlignMarkLDistanceY -> Text = AlignSetup->Value["FL Second_A"]["Y_Position"];
		edtAlignMarkLDistanceX -> Text = AlignSetup->Value["FL Third_A"]["X_Position"];

		edtIndexPos->Text  = AlignSetup->Value["STAGE_A"]["Index_Position"];
		edtThetaPos->Text  = AlignSetup->Value["STAGE_A"]["Theta_Position"];
	}
	else if( rdoGlassType->ItemIndex == 1 )	//Glass Type B
	{
		edtAlignMarkFLX1 -> Text = AlignSetup->Value["FL Align Mark_B"]["X_Position"];
		edtAlignMarkFLY1 -> Text = AlignSetup->Value["FL Align Mark_B"]["Y_Position"];

		edtAlignMarkFLX2 -> Text = AlignSetup->Value["FL Align Mark 2_B"]["X_Position"];
		edtAlignMarkFLY2 -> Text = AlignSetup->Value["FL Align Mark 2_B"]["Y_Position"];

		edtAlignMarkFLX3 -> Text = AlignSetup->Value["FL Align Mark 3_B"]["X_Position"];
		edtAlignMarkFLY3 -> Text = AlignSetup->Value["FL Align Mark 3_B"]["Y_Position"];

		edtAlignMarkLDistanceY -> Text = AlignSetup->Value["FL Second_B"]["Y_Position"];
		edtAlignMarkLDistanceX -> Text = AlignSetup->Value["FL Third_B"]["X_Position"];

		edtIndexPos->Text  = AlignSetup->Value["STAGE_B"]["Index_Position"];
		edtThetaPos->Text  = AlignSetup->Value["STAGE_B"]["Theta_Position"];
	}
	rdoStageAngle-> ItemIndex = StrToInt(AlignSetup->Value["Stage Angle"]["X_Position"]);
	edtAlignJudge-> Text = AlignSetup->Value["Align judge"]["X_Position"];

	edtFLRLX->Text		 = AlignSetup->Value["Align Offset"]["FLRLX"];
	chkFLRLX->Checked	 = AlignSetup->Value["Align Offset"]["USE"] == "TRUE" ? true : false;


//	edtThetaPos->Text  = AlignSetup->GetAttribute("DATASECTION|GENERAL", "STAGE",       "Index_Position")   ;

	GlassPanel();

}
//---------------------------------------------------------------------------

void TfrmAlignControl::SaveData()
{
	AlignSetup->SetDefaultPath = "DATASECTION|GENERAL";

	// DongBin
	if( rdoGlassType->ItemIndex == 2 )	// WHOLE
	{
		AlignSetup->Value["FL Align Mark"]["X_Position"] 	= edtAlignMarkFLX1 -> Text ;
		AlignSetup->Value["FL Align Mark"]["Y_Position"] 	= edtAlignMarkFLY1 -> Text;
		AlignSetup->Value["FL Align Mark 2"]["X_Position"] 	= edtAlignMarkFLX2 -> Text ;
		AlignSetup->Value["FL Align Mark 2"]["Y_Position"] 	= edtAlignMarkFLY2 -> Text;
		AlignSetup->Value["FL Align Mark 3"]["X_Position"] 	= edtAlignMarkFLX3 -> Text ;
		AlignSetup->Value["FL Align Mark 3"]["Y_Position"] 	= edtAlignMarkFLY3 -> Text;

		AlignSetup->Value["FL Second"]["Y_Position"]  		= edtAlignMarkLDistanceY -> Text ;
		AlignSetup->Value["FL Third"]["X_Position"]  		= edtAlignMarkLDistanceX -> Text ;
		AlignSetup->Value["STAGE"]["Index_Position"] 		= edtIndexPos->Text;
		AlignSetup->Value["STAGE"]["Theta_Position"] 		= edtThetaPos->Text;
	}
	else if( rdoGlassType->ItemIndex == 0 )	// Glass Type B - ONE (STD:0Angle-Front)
	{
		AlignSetup->Value["FL Align Mark_A"]["X_Position"] 		= edtAlignMarkFLX1 -> Text ;
		AlignSetup->Value["FL Align Mark_A"]["Y_Position"] 		= edtAlignMarkFLY1 -> Text;
		AlignSetup->Value["FL Align Mark 2_A"]["X_Position"] 	= edtAlignMarkFLX2 -> Text ;
		AlignSetup->Value["FL Align Mark 2_A"]["Y_Position"] 	= edtAlignMarkFLY2 -> Text;
		AlignSetup->Value["FL Align Mark 3_A"]["X_Position"] 	= edtAlignMarkFLX3 -> Text ;
		AlignSetup->Value["FL Align Mark 3_A"]["Y_Position"] 	= edtAlignMarkFLY3 -> Text;

		AlignSetup->Value["FL Second_A"]["Y_Position"]  		= edtAlignMarkLDistanceY -> Text ;
		AlignSetup->Value["FL Third_A"]["X_Position"]  			= edtAlignMarkLDistanceX -> Text ;
		AlignSetup->Value["STAGE_A"]["Index_Position"] 			= edtIndexPos->Text;
		AlignSetup->Value["STAGE_A"]["Theta_Position"] 			= edtThetaPos->Text;
	}
	else if( rdoGlassType->ItemIndex == 1 )	// Glass Type A - TWO (STD:0Angle-Rear)
	{
		AlignSetup->Value["FL Align Mark_B"]["X_Position"] 		= edtAlignMarkFLX1 -> Text ;
		AlignSetup->Value["FL Align Mark_B"]["Y_Position"] 		= edtAlignMarkFLY1 -> Text;
		AlignSetup->Value["FL Align Mark 2_B"]["X_Position"] 	= edtAlignMarkFLX2 -> Text ;
		AlignSetup->Value["FL Align Mark 2_B"]["Y_Position"] 	= edtAlignMarkFLY2 -> Text;
		AlignSetup->Value["FL Align Mark 3_B"]["X_Position"] 	= edtAlignMarkFLX3 -> Text ;
		AlignSetup->Value["FL Align Mark 3_B"]["Y_Position"] 	= edtAlignMarkFLY3 -> Text;

		AlignSetup->Value["FL Second_B"]["Y_Position"]  			= edtAlignMarkLDistanceY -> Text ;
		AlignSetup->Value["FL Third_B"]["X_Position"]  			= edtAlignMarkLDistanceX -> Text ;
		AlignSetup->Value["STAGE_B"]["Index_Position"] 			= edtIndexPos->Text;
		AlignSetup->Value["STAGE_B"]["Theta_Position"] 			= edtThetaPos->Text;
	}

	AlignSetup->Value["Stage Angle"]["X_Position"] =   IntToStr(rdoStageAngle-> ItemIndex);
	AlignSetup->Value["Align judge"]["X_Position"] =   Trim(edtAlignJudge    -> Text);

	AlignSetup->Value["Align Offset"]["FLRLX"] =   Trim(edtFLRLX    -> Text);
	AlignSetup->Value["Align Offset"]["USE"] =   chkFLRLX->Checked == true ? "TRUE" : "FALSE";

}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::sbtnAlignSaveClick(TObject *Sender)
{
	int ret = MessageDlg("Are you sure to save Glass align data?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	//JJangse 20180330 : Half Modify
	int iGLSType 	= rdoGlassType->ItemIndex;
	String sGLSType = "";
	String sMsg		= "";

	if		( iGLSType == 2 )	{	sGLSType = "WHOLE";	}
	else if	( iGLSType == 1 )	{	sGLSType = "B";		}
	else if	( iGLSType == 0 )	{	sGLSType = "A";		}
	else                        {	sGLSType = "WHOLE";	}
	sMsg = "Are you sure Glass Type : " + sGLSType + "?";

	int ret1 = MessageDlg(sMsg, mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret1 != mrYes ) return;
	//--------------------------------

	SaveData();
    AlignSetup->Save();
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnFLSet1Click(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtAlignMarkFLX1 ->Text = FormatFloat("################0.0", HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	edtAlignMarkFLY1 ->Text = FormatFloat("################0.0", HWEngine->ReadLP["FRONT_GANTRY"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnFLMove1Click(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	JobDataList->Variable["MoveLinearAll"]["FL"] = Trim(edtAlignMarkFLX1->Text);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = Trim(edtAlignMarkFLY1->Text);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnTwoHDAlignClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if (AlignSetup->FileName() == "")
    {
		MessageDlg("Align recipe is not open.", mtInformation, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to start Two head glass align?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	String sGlassType = "";
	if		( rdoGlassType->ItemIndex == 0 )	{	sGlassType = "A";	} //FRONT A
	else if	( rdoGlassType->ItemIndex == 1 )	{	sGlassType = "B";	} //REAR B
	else                                        {	sGlassType = "WHOLE";	} //WHOLE

	JobDataList->Variable["GlassAlignType2"]["AlignType"	] 	= sGlassType;
	JobDataList->Variable["GlassAlignType2"]["AlignRecipe"	] 	= ExtractFileName(AlignSetup->FileName());
	JobDataList->Variable["GlassAlignType2"]["IMGSAVE"		] 	= "True";
	JobDataList->Variable["GlassAlignType2"]["VISIONRECIPE"	]	= "";

	JobDataList->Start("GlassAlignType2");

	JobEndCheck->AddMsg("GlassAlignType2","Two-Head-Glass-Align finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnOneHDAlignClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if (AlignSetup->FileName() == "")
	{
		MessageDlg("Align recipe is not open.", mtInformation, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to start One head glass align?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	String sGlassType = "";
	if		( rdoGlassType->ItemIndex == 0 )	{	sGlassType = "A";	} //Front B
	else if	( rdoGlassType->ItemIndex == 1 )	{	sGlassType = "B";	} //Rear A
	else                                        {	sGlassType = "WHOLE";	}

	JobDataList->Variable["GlassAlignType1"]["AlignType"	] = sGlassType;
	JobDataList->Variable["GlassAlignType1"]["AlignRecipe"	] = ExtractFileName(AlignSetup->FileName());
	JobDataList->Variable["GlassAlignType1"]["IMGSAVE"		] = "FALSE";
	JobDataList->Variable["GlassAlignType1"]["VISIONRECIPE"	] = "";

	JobDataList->Start("GlassAlignType1");

	JobEndCheck->AddMsg("GlassAlignType1","One-Head-Glass-Align finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnAlignStopClick(TObject *Sender)
{
	JobDataList->StopLevel(jbl10);
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::sbtnMakeIndexClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	double X, Y, X1, Y1, X2, Y2, dAngle, R, RCount;
	//because X BASE
	X1 = StrToFloatDef(edtAlignMarkFLY1->Text, 0);
	Y1 = StrToFloatDef(edtAlignMarkFLX1->Text, 0);

	X2 = StrToFloatDef(edtAlignMarkFLY2->Text, 0);
    Y2 = StrToFloatDef(edtAlignMarkFLX2->Text, 0);

    X = X2 - X1;
    Y = Y2 - Y1;
	dAngle = ArcTan2(Y, X);
	dAngle = RadToDeg(dAngle);

	R = HWEngine->ReadLP["STAGE_INDEX"];

	RCount = R + ((dAngle * StrToFloatDef(PosData->Value["STAGE_POS"]["AlignOffset"]["Value"],0)) * -1);

	edtMakeIndex->Text = FormatFloat("0.0000",RCount);
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnDistanceSetYClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	// JJangse 2018.06.04 : Align - X,Y Distance
//	edtAlignMarkLDistanceY ->Text = FormatFloat("################0.0", HWEngine->ReadLP["FRONT_GANTRY"] - edtAlignMarkFLY1 ->Text.ToDouble());
	edtAlignMarkLDistanceY ->Text = FormatFloat("################0.0", edtAlignMarkFLY2->Text.ToDouble() - edtAlignMarkFLY1->Text.ToDouble());
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	delete AlignSetup ;

	frmAlignControl = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnDistanceMoveYClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = Trim(edtAlignMarkFLX1->Text);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(StrToFloat(Trim(edtAlignMarkFLY1->Text)) + StrToFloat(edtAlignMarkLDistanceY->Text));
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
    JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

bool TfrmAlignControl::CheckXYInterlockSafe()
{
	String Code  = "";
	String Msg = "[Interlock Message]\n\n";
	InterlockMsg = "";

	if( AutoLinear->CheckFLContact()           == true  ) InterlockMsg += "Front left probe pin is contacted.\n";
	if( AutoLinear->CheckFRContact()           == true  ) InterlockMsg += "Front right probe pin is contacted.\n";
	if( AutoLinear->CheckRLContact()           == true  ) InterlockMsg += "Rear left probe pin is contacted.\n";
	if( AutoLinear->CheckRRContact()           == true  ) InterlockMsg += "Rear Right probe pin is contacted.\n";
	if( AutoLinear->CheckProbeCardPLimit(Code) == true  ) InterlockMsg += "probe pin p-limit check error.\n";

	if( AutoStage->CheckClampDown(Code) 	   == false ) InterlockMsg += "Clamp down check error.\n";
	if( AutoStage->CheckLiftDown(Code) 		   == false ) InterlockMsg += "Lift down check error.\n";
	if( AutoStage->CheckRobotArmIn(Code) 	   == true  ) InterlockMsg += "Robot arm sensor error.\n";
	if( AutoStage->CheckTestingPos(Code) 	   == false ) InterlockMsg += "Stage is not testing position\n";


	if (InterlockMsg == "")
	{
		InterlockMsg = Msg + InterlockMsg;
        return true;
    }

	return false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::FormDestroy(TObject *Sender)
{
	frmAlignControl = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnIndexOnClick(TObject *Sender)
{
    JobDataList->Start("ServoOn");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnIndexOffClick(TObject *Sender)
{
    JobDataList->Start("ServoOff");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnIndexSetClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtIndexPos -> Text   = FormatFloat("0.0000", HWEngine->ReadEP["STAGE_INDEX"] );
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnThethSetClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtThetaPos -> Text   = FormatFloat("###############0.00",   HWEngine->ReadLP["STAGE_THETA"] );
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnIndexMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	String code = "";

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = edtIndexPos->Text;
	JobDataList->Start("MoveIndexMotor");

}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnThetaMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	String code = "";

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to move Theta motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(edtThetaPos->Text);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnFLSet2Click(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}


	edtAlignMarkFLX2 ->Text = FormatFloat("################0.0", HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	edtAlignMarkFLY2 ->Text = FormatFloat("################0.0", HWEngine->ReadLP["FRONT_GANTRY"]);

	edtAlignMarkLDistanceY ->Text = FormatFloat("################0.0", edtAlignMarkFLY2->Text.ToDouble() - edtAlignMarkFLY1 ->Text.ToDouble());
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnFLMove2Click(TObject *Sender)
{

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = Trim(edtAlignMarkFLX2->Text);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = Trim(edtAlignMarkFLY2->Text);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnMakeIndexAlignClick(TObject *Sender)
{

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	String code = "";

	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;


	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = edtMakeIndex->Text;
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnDistanceSetXClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	// JJangse 2018.06.04 : Align - X,Y Distance
//	edtAlignMarkLDistanceX ->Text = FormatFloat("################0.0", HWEngine->ReadLP["FRONT_LEFT_HEAD"] - edtAlignMarkFLX1 ->Text.ToDouble());
	edtAlignMarkLDistanceX ->Text = FormatFloat("################0.0", fabs(edtAlignMarkFLX3->Text.ToDouble() - edtAlignMarkFLX1->Text.ToDouble()));
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnDistanceMoveXClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(StrToFloat(Trim(edtAlignMarkFLX1->Text)) + StrToFloat(edtAlignMarkLDistanceX->Text));
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = Trim(edtAlignMarkFLY1->Text);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnFLSet3Click(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	edtAlignMarkFLX3 ->Text = FormatFloat("################0.0", HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	edtAlignMarkFLY3 ->Text = FormatFloat("################0.0", HWEngine->ReadLP["FRONT_GANTRY"]);

	edtAlignMarkLDistanceX ->Text = FormatFloat("################0.0", edtAlignMarkFLX3->Text.ToDouble() - edtAlignMarkFLX1 ->Text.ToDouble());
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnFLMove3Click(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = Trim(edtAlignMarkFLX3->Text);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = Trim(edtAlignMarkFLY3->Text);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------
// JJangse 2018.06.04 : Align - Modify
void __fastcall TfrmAlignControl::btnFLAutofocusClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	JobDataList->Start("FLAutoFocus");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnFLSearchClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( CheckXYInterlockSafe() == false )
	{
		MessageDlg(InterlockMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Start("FLAlignMarkSearchAndMove");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::btnRecipeLoadClick(TObject *Sender)
{
	if( cboxVisionRecipe->ItemIndex == -1 )
	{
		MessageDlg("Vision recipe is not selected.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
    }
	JobDataList->Variable["RecipeLoad"]["Name"] = cboxVisionRecipe->Items->Strings[cboxVisionRecipe->ItemIndex]; // Kevin add : Vision Recipe Selection
	JobDataList->Start("RecipeLoad");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignControl::sbtnAlignNewClick(TObject *Sender)
{
	String Path = SaveDialog("Align\\", "Align|*.agn");

	if (Path == "" ) return;
	String defPath = ExtractFilePath(Application->ExeName) + "Default\\Align_Default.agn";
	CopyFile(defPath.c_str(), Path.c_str(), true);

	Path = ExtractFileName(Path);
    Path = "Align\\" + Path;

	AlignSetup->Open(Path);
    LoadData();

	this->Caption = "Align Control - " + ExtractFileName(AlignSetup->FileName());
	pnlAlignName->Caption = ExtractFileName(AlignSetup->FileName()) ;
}
//---------------------------------------------------------------------------

// Kevin add : Vision Recipe Selection
void TfrmAlignControl::InitVisionRecipe()
{
	TStringList* Lst = new TStringList();
	Lst->Clear();
	TSearchRec sr;
	int iAttributes = 0;
	iAttributes |= faReadOnly  * true;
	iAttributes |= faHidden    * false;
	iAttributes |= faSysFile   * false;
	iAttributes |= faSymLink  * false;

	iAttributes |= faDirectory * false;
	iAttributes |= faArchive   * true;
	iAttributes |= faAnyFile   * true;

	String path = "X:\\*.*";

	if (FindFirst(path , iAttributes, sr) == 0)
	{
		do
		{
		  if ((sr.Attr & iAttributes) == sr.Attr){
			if(sr.Name == "." ) continue;
			if(sr.Name == ".." ) continue;
			Lst ->Add(sr.Name);
		  }
		}
		while (FindNext(sr) == 0);
		FindClose(sr);
	}

	cboxVisionRecipe->Clear();
	for( int i = 0; i < Lst->Count; i++ )
	{
		cboxVisionRecipe->Items->Add(Lst->Strings[i]);
	}

	cboxVisionRecipe->ItemIndex = -1;

	delete Lst;
}
//---------------------------------------------------------------------------


//void __fastcall TfrmAlignControl::tmrViewButtonTimer(TObject *Sender)
//{
//	tmrViewButton->Enabled = false;
//
//	//Shinbh 20200716	:  Mainform	Maint Mode Button Limit
//	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
////	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
//	{
//		if( HWEngine->OnOff["AUTO_MODE"] == ioOff && HWEngine->OnOff["GRIP_SW"] == ioOn && HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode   /tmp
//		{
//			btnDistanceMoveX->Enabled = false;
//			btnDistanceMoveY->Enabled = false;
//			btnTwoHDAlign->Enabled = false;
//			btnOneHDAlign->Enabled = false;
//			btnFLMove1->Enabled = false;
//			btnFLMove2->Enabled = false;
//			btnFLMove3->Enabled = false;
//			btnMakeIndexAlign->Enabled = false;
//			btnFLSearch->Enabled = false;
//			btnIndexMove->Enabled = false;
//			btnThetaMove->Enabled = false;
//		}
//		else
//		{
//			btnDistanceMoveX->Enabled = true;
//			btnDistanceMoveY->Enabled = true;
//			btnTwoHDAlign->Enabled = true;
//			btnOneHDAlign->Enabled = true;
//			btnFLMove1->Enabled = true;
//			btnFLMove2->Enabled = true;
//			btnFLMove3->Enabled = true;
//			btnMakeIndexAlign->Enabled = true;
//			btnFLSearch->Enabled = true;
//			btnIndexMove->Enabled = true;
//			btnThetaMove->Enabled = true;
//		}
//	}
//
//	tmrViewButton->Enabled = true;
//}
//---------------------------------------------------------------------------
// DongBin
void __fastcall TfrmAlignControl::rdoGlassTypeClick(TObject *Sender)
{
	if (AlignSetup->FileName() == "")
    {
		MessageDlg("Align recipe is not open.", mtInformation, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LoadData();
}
//---------------------------------------------------------------------------

// Shinsw 2024.09.21 : Glass Panel Image add.
void TfrmAlignControl::GlassPanel()
{
	if( rdoGlassType->ItemIndex == 0 )   // Hlaf A
	{
		if( rdoStageAngle->ItemIndex == 0 ) // 0
		{
			pnlHalf_0->BringToFront();
		}
		else if( rdoStageAngle->ItemIndex == 1 ) // 90
		{
			pnlHalf_90->BringToFront();
		}
		else if( rdoStageAngle->ItemIndex == 2 ) // 180
		{
			pnlHalf_180->BringToFront();
		}
		else                                     // 270
		{
			pnlHalf_270->BringToFront();
		}
	}
	else if( rdoGlassType->ItemIndex == 1 )   // Hlaf B
	{
		if( rdoStageAngle->ItemIndex == 0 ) // 0
		{
			pnlHalf_180->BringToFront();
		}
		else if( rdoStageAngle->ItemIndex == 1 ) // 90
		{
			pnlHalf_270->BringToFront();
		}
		else if( rdoStageAngle->ItemIndex == 2 ) // 180
		{
			pnlHalf_0->BringToFront();
		}
		else                                     // 270
		{
			pnlHalf_90->BringToFront();
		}
	}
	else if( rdoGlassType->ItemIndex == 2 )   // Full
	{
		if( rdoStageAngle->ItemIndex == 0 || rdoStageAngle->ItemIndex == 2 ) // 0, 180
		{
			pnlFull_0->BringToFront();
		}
		else if( rdoStageAngle->ItemIndex == 1 || rdoStageAngle->ItemIndex == 3 ) // 90, 270
		{
			pnlFull_90->BringToFront();
		}
	}
}
//---------------------------------------------------------------------------
void __fastcall TfrmAlignControl::rdoStageAngleClick(TObject *Sender)
{
	if (AlignSetup->FileName() == "")
    {
		MessageDlg("Align recipe is not open.", mtInformation, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	GlassPanel();
}
//---------------------------------------------------------------------------

