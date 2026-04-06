//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFmJogStageObject.h"

#include "uCommon.h"
#include "uLogCommon.h"
#include "uHWEngineObject.h"
#include "uJobDataList.h"

#include "uXMLSpeedData.h"
#include "uXMLPosData.h"

#include "uAutoStage.h"
#include "uAutoLinear.h"
#include "uXMLEtcData.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfmJogStageObject *fmJogStageObject;
//---------------------------------------------------------------------------
__fastcall TfmJogStageObject::TfmJogStageObject(TComponent* Owner)
	: TFrame(Owner)
{
	StageDefaultSet();
	ThetaDefaultSet();

	if( Version.EQP_TYPE == 1 )	LiftDefaultSet();

	pnlName->Caption  = "Index/Theta Axis";
	pnlName2->Caption = "Lift Pin";

	tmrView->Enabled = true;

	LiftUI_Init();
}
//---------------------------------------------------------------------------
void __fastcall TfmJogStageObject::tmrViewTimer(TObject *Sender)
{
	tmrView->Enabled = false;

	String Log;

    _IOOnOff ret1, ret2, ret3, ret4;

    ret1 = HWEngine->OnOff["STAGE_ANGLE_0"];
    ret2 = HWEngine->OnOff["STAGE_ANGLE_90"];
    ret3 = HWEngine->OnOff["STAGE_ANGLE_180"];
    ret4 = HWEngine->OnOff["STAGE_ANGLE_270"];

	if ( ret1 == ioOn) pnlAngle0->Color = clRed;
	else               pnlAngle0->Color = clLime;
	if ( ret2 == ioOn) pnlAngle90->Color = clRed;
	else               pnlAngle90->Color = clLime;
	if ( ret3 == ioOn) pnlAngle180->Color = clRed;
	else               pnlAngle180->Color = clLime;
	if ( ret4 == ioOn) pnlAngle270->Color = clRed;
	else               pnlAngle270->Color = clLime;

    edtStagePosition -> Text   = FormatFloat("###############0.0000", HWEngine->ReadLP[StageName   ] );
	edtThetaPosition -> Text   = FormatFloat("###############0.00",   HWEngine->ReadLP[ThetaName   ] );
	edtStageEncoder  -> Text   = FormatFloat("###############0.0000", HWEngine->ReadEP[StageName   ] );


	if( Version.EQP_TYPE == 1 )
	{
		edtLiftPosition1 -> Text   = FormatFloat("###############0.0000", HWEngine->ReadLP[LiftName1   ] );
		edtLiftPosition2 -> Text   = FormatFloat("###############0.0000", HWEngine->ReadLP[LiftName2   ] );
		edtLiftPositionEP1-> Text  = FormatFloat("###############0.0000", HWEngine->ReadEP[LiftName1   ] );
		edtLiftPositionEP2-> Text  = FormatFloat("###############0.0000", HWEngine->ReadEP[LiftName2   ] );
	}

	if( CheckLiftInterlockSafe() == true )
	{
		btnLiftBrake->Enabled    = true;
		btnLiftMove->Enabled     = true;
		sbtnLiftRMove->Enabled   = true;
		sbtn_LiftUpMove->Enabled = true;
	}
	else
	{
		btnLiftBrake->Enabled    = false;
		btnLiftMove->Enabled     = false;
		sbtnLiftRMove->Enabled   = false;
		sbtn_LiftUpMove->Enabled = false;
	}

//	if( CheckInterlockSafe() == true )
//	{
//		btnIndexNeg->Enabled        = true;
//		btnIndexPos->Enabled        = true;
//		btnThetaNeg->Enabled        = true;
//		btnThetaPos->Enabled        = true;
//		pnlAngle0->Enabled          = true;
//		pnlAngle90->Enabled         = true;
//		pnlAngle180->Enabled        = true;
//		pnlAngle270->Enabled 	    = true;
//		pnlAngleTransfer->Enabled   = true;
//		btnIndexMove->Enabled       = true;
//		btnThetaMove->Enabled       = true;
//		pnlTheta0->Enabled	        = true;
//		pnlTheta90->Enabled	        = true;
//		pnlTheta180->Enabled        = true;
//		pnlTheta270->Enabled        = true;
//		pnlThetaLoad->Enabled       = true;
//		sbtnThetaHome->Enabled      = true;
//		sbtnIndexHome->Enabled      = true;
//
//		btnLiftMove->Enabled        = true;
//		sbtnLiftRMove->Enabled      = true;
//
//		btnServoOn->Enabled         = true;
//		btnServoOff->Enabled        = true;
//		btnIndexRelativeMove->Enabled = true;
//		sbtnThetaRMove->Enabled   	= true;
//    }
//	else
//    {
//		btnIndexNeg->Enabled        = false;
//		btnIndexPos->Enabled        = false;
//		btnThetaNeg->Enabled        = false;
//		btnThetaPos->Enabled        = false;
//		pnlAngle0->Enabled          = false;
//		pnlAngle90->Enabled         = false;
//		pnlAngle180->Enabled        = false;
//		pnlAngle270->Enabled        = false;
//		pnlAngleTransfer->Enabled 	= false;
//		btnIndexMove->Enabled     	= false;
//		btnThetaMove->Enabled       = false;
//		pnlTheta0->Enabled	        = false;
//		pnlTheta90->Enabled	        = false;
//		pnlTheta180->Enabled        = false;
//		pnlTheta270->Enabled        = false;
//		pnlThetaLoad->Enabled       = false;
//		sbtnThetaHome->Enabled      = false;
//		sbtnIndexHome->Enabled      = false;
//
//		btnLiftMove->Enabled    	= false;
//		sbtnLiftRMove->Enabled    	= false;
//
//		btnServoOn->Enabled     	= false;
//		btnServoOff->Enabled    	= false;
//		btnIndexRelativeMove->Enabled = false;
//		sbtnThetaRMove->Enabled 	= false;
//	}

	//Shinbh 20200716	:  Mainform	Maint Mode Button Limit
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(( HWEngine->OnOff["AUTO_MODE"] == ioOff && HWEngine->OnOff["GRIP_SW"] == ioOff && HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn)|| CheckInterlockSafe () == false) //MaintMode
		{
			btnIndexNeg->Enabled        = false;
			btnIndexPos->Enabled        = false;
			btnThetaNeg->Enabled        = false;
			btnThetaPos->Enabled        = false;
			pnlAngle0->Enabled          = false;
			pnlAngle90->Enabled         = false;
			pnlAngle180->Enabled        = false;
			pnlAngle270->Enabled        = false;
			pnlAngleTransfer->Enabled 	= false;
			btnIndexMove->Enabled     	= false;
			btnThetaMove->Enabled       = false;
			pnlTheta0->Enabled	        = false;
			pnlTheta90->Enabled	        = false;
			pnlTheta180->Enabled        = false;
			pnlTheta270->Enabled        = false;
			pnlThetaLoad->Enabled       = false;
			sbtnThetaHome->Enabled      = false;
			sbtnIndexHome->Enabled      = false;

			btnLiftMove->Enabled    	= false;
			sbtnLiftRMove->Enabled    	= false;

			btnServoOn->Enabled     	= false;
			btnServoOff->Enabled    	= false;
			btnIndexRelativeMove->Enabled = false;
			sbtnThetaRMove->Enabled 	= false;
		}
		else
		{
			btnIndexNeg->Enabled        = true;
			btnIndexPos->Enabled        = true;
			btnThetaNeg->Enabled        = true;
			btnThetaPos->Enabled        = true;
			pnlAngle0->Enabled          = true;
			pnlAngle90->Enabled         = true;
			pnlAngle180->Enabled        = true;
			pnlAngle270->Enabled 	    = true;
			pnlAngleTransfer->Enabled   = true;
			btnIndexMove->Enabled       = true;
			btnThetaMove->Enabled       = true;
			pnlTheta0->Enabled	        = true;
			pnlTheta90->Enabled	        = true;
			pnlTheta180->Enabled        = true;
			pnlTheta270->Enabled        = true;
			pnlThetaLoad->Enabled       = true;
			sbtnThetaHome->Enabled      = true;
			sbtnIndexHome->Enabled      = true;

			btnLiftMove->Enabled        = true;
			sbtnLiftRMove->Enabled      = true;

			btnServoOn->Enabled         = true;
			btnServoOff->Enabled        = true;
			btnIndexRelativeMove->Enabled = true;
			sbtnThetaRMove->Enabled   	= true;
		}
	}

	if (HWEngine->LimitOnNegative["STAGE_INDEX"] == true)
    {
		pnlStageNegative->Color = clRed;
    }
    else
    {
		pnlStageNegative->Color = clLime;
    }

    if (HWEngine->LimitOnPositive["STAGE_INDEX"] == true)
    {
		pnlStagePositive->Color = clRed;
    }
    else
    {
		pnlStagePositive->Color = clLime;
    }

    if (HWEngine->LimitOnNegative["STAGE_THETA"] == true)
    {
		pnlThetaNegative->Color = clRed;
    }
	else
    {
		pnlThetaNegative->Color = clLime;
    }

	if (HWEngine->LimitOnPositive["STAGE_THETA"] == true)
    {
		pnlThetaPositive->Color = clRed;
    }
    else
    {
		pnlThetaPositive->Color = clLime;
	}

	if(	Version.EQP_TYPE == 1 )
	{
		if (HWEngine->LimitOnNegative["LIFT_1"] == true)
		{
			pnlLiftNegative1->Color = clRed;
		}
		else
		{
			pnlLiftNegative1->Color = clLime;
		}
		
		if (HWEngine->LimitOnPositive["LIFT_1"] == true)
    	{
			pnlLiftPositive1->Color = clRed;
    	}
    	else
    	{
			pnlLiftPositive1->Color = clLime;
		}

		if (HWEngine->LimitOnNegative["LIFT_2"] == true)
		{
			pnlLiftNegative2->Color = clRed;
		}
		else
		{
			pnlLiftNegative2->Color = clLime;
		}

		if (HWEngine->LimitOnPositive["LIFT_2"] == true)
		{
			pnlLiftPositive2->Color = clRed;
		}
		else
		{
			pnlLiftPositive2->Color = clLime;
		}

		if( AutoStage->CheckLiftEnable() ) shpLiftEnable->Brush->Color = clRed;
		else                               shpLiftEnable->Brush->Color = clLime;
	}
	else if( Version.EQP_TYPE == 2 )
	{

		if (HWEngine->OnOff["LIFT_UP_CHECK"] == true)
		{
			pnlLiftPositive1->Color = clLime;
			pnlLiftPositive2->Color = clLime;
		}
		else
		{
			pnlLiftPositive1->Color = clRed;
			pnlLiftPositive2->Color = clRed;
		}

		if (HWEngine->OnOff["LIFT_DOWN_CHECK"] == true)
		{
			pnlLiftNegative1->Color = clRed;
			pnlLiftNegative2->Color = clRed;
		}
		else
		{
			pnlLiftNegative1->Color = clLime;
			pnlLiftNegative2->Color = clLime;
		}

		if( AutoStage->CheckLiftEnable() ) shpLiftEnable->Brush->Color = clRed;
		else                               shpLiftEnable->Brush->Color = clLime;

    }

	if( AutoStage->CheckServoOn() == true )
	{
		btnServoOn->Font->Color  = clRed;
		btnServoOff->Font->Color = clBlack;
	}
	else
	{
		btnServoOn->Font->Color  = clBlack;
		btnServoOff->Font->Color = clRed;
	}

	String Code;
	bool CheckDoorOpen = AutoLinear->CheckDoorOpen(Code);
	if( CheckDoorOpen == false )
	{
	//jeonjaehoon 20200212 : tmp 평탄도 준비
		sbtnStageSpeedSet->Caption = "L";
		sldStage->Enabled = false;
		float Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage Low"]["Value"]);
		sldStage->Position = (sldStage->Max - Speed * 100) ;

		if (sldStage->Enabled == true) sldStage->Enabled = false;
		if (sbtnStageSpeedSet->Enabled == true) sbtnStageSpeedSet->Enabled = false;
	}
	else
	{
		if (sldStage->Enabled == false) sldStage->Enabled = true;
		if (sbtnStageSpeedSet->Enabled == false) sbtnStageSpeedSet->Enabled = true;
	}

	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlAngle0Click(TObject *Sender)
{
	String Code = "";


//	if ( AutoLinear->CheckDoorOpen(Code) == false )
//	{
//		MessageDlg("You have to close door.",
//			 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
//		return;
//	}
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}

	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = PosData->Value["STAGE_POS"]["Angle 0"]["Value"];
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnIndexNegMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
	String Code = "";
	if( AutoStage->CheckGlassExist() == true )
	{
		if( AutoStage->CheckVacuumOn(Code) == false )
		{
			MessageDlg("Check Vacuum Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
	}

	if( AutoStage->CheckLiftDown(Code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(Code) == false ||
		AutoStage->CheckGuidePull(Code) == false ||
		AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg("Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckTestingPos(Code) == false )
	{
		MessageDlg("Check Test Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Check Probe Card Conatct On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Check Probe Card P-Limit On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckServoOn() == false )
	{
		MessageDlg("Index is not enabled.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetSpeedIndex();

	HWEngine->CMoveNegative("STAGE_INDEX");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnIndexPosMouseDown(TObject *Sender,
		TMouseButton Button, TShiftState Shift, int X, int Y)
{
	String Code = "";

	if( AutoStage->CheckGlassExist() == true )
	{
		if( AutoStage->CheckVacuumOn(Code) == false )
		{
			MessageDlg("Check Vacuum Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
    		return;
		}
	}

	if( AutoStage->CheckLiftDown(Code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(Code) == false ||
		AutoStage->CheckGuidePull(Code) == false ||
		AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg("Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckTestingPos(Code) == false )
	{
		MessageDlg("Check Test Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Check Probe Card Conatct On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Check Probe Card P-Limit On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckServoOn() == false )
	{
		MessageDlg("Index is not enabled.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetSpeedIndex();

	HWEngine->CMovePositive("STAGE_INDEX");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnStageMouseUP(TObject *Sender,
		TMouseButton Button, TShiftState Shift, int X, int Y)
{
    HWEngine->Stop("STAGE_INDEX");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtnStageSpeedSetClick(TObject *Sender)
{
	TButton *btn = (TButton *) Sender;

	String Code;
	//jeonjaehoon 20200212 : tmp 평탄도 준비
	if ( AutoLinear->CheckDoorOpen(Code) == false )
	{
		btn->Caption = "L";
		float Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage Low"]["Value"]);
		sldStage->Position = (sldStage->Max - Speed * 100) ;
		return;
	}

	if (btn->Caption == "L" || AutoLinear->CheckDoorOpen(Code) == false )
	{
        btn->Caption = "M";
        float Speed = StrToFloat(SpeedData->Value ["STAGE"]["Stage Middle"]["Value"])  ;

        sldStage->Position = (sldStage->Max - Speed * 100) ;
    }
    else if (btn->Caption == "M" )
    {
        btn->Caption = "H";
        float Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage High"]["Value"]);

        sldStage->Position = (sldStage->Max - Speed * 100) ;
    }
    else if (btn->Caption == "H" )
    {
        btn->Caption = "L";
		float Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage Low"]["Value"]);

		sldStage->Position = (sldStage->Max - Speed * 100) ;
	}
}
//---------------------------------------------------------------------------

void TfmJogStageObject::SetSpeedIndex()
{
	int nPos, nDiv, nMod;
	double dDiv;

	nPos = (sldStage->Max - sldStage->Position);// / Mag ;
	if (nPos <= 0)
	{
		nPos = 2;
	}
	nDiv = nPos / 100;
	dDiv = (nPos % 100) * 0.01;
	dDiv = (nDiv + dDiv);
	if(dDiv <= 0)
	{
		dDiv = 0.01;
	}

	HWEngine->Speed[StageName] = dDiv;
}
//---------------------------------------------------------------------------

void TfmJogStageObject::SetSpeedTheta()
{
	int nPos, nDiv, nMod;
	double dDiv;

	nPos = (sldTheta->Max - sldTheta->Position);
	nDiv = nPos / 100;
	dDiv = (nPos % 100) * 0.01;
	dDiv = (nDiv + dDiv);
	if(dDiv <= 0)
	{
		dDiv = 0.01;
	}

	HWEngine->Speed[ThetaName] = dDiv;
}
//---------------------------------------------------------------------------

void TfmJogStageObject::SetSpeedLift()
{
    int nPos, nDiv, nMod;
	double dDiv;

	nPos = (sldLift->Max - sldLift->Position);
	nDiv = nPos / 100;
	dDiv = (nPos % 100) * 0.01;
	dDiv = (nDiv + dDiv);
	if(dDiv <= 0)
	{
		dDiv = 0.01;
	}

	HWEngine->Speed[LiftName1] = dDiv;
	HWEngine->Speed[LiftName2] = dDiv;
}
//---------------------------------------------------------------------------

void TfmJogStageObject::StageDefaultSet()
{
	StageName = "STAGE_INDEX";

	sbtnStageSpeedSet->Caption = "L";
	float Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage Low"]["Value"]);

	//HWEngine->Speed[StageName] = Speed;
	sldStage->Position = (sldStage->Max - Speed * 100) ;
}
//---------------------------------------------------------------------------

void TfmJogStageObject::ThetaDefaultSet()
{
	ThetaName = "STAGE_THETA";

	sbtnLiftSpeedSet->Caption = "L";

	float Speed = StrToFloat(SpeedData->Value["STAGE"]["Theta Low"]["Value"]);

	//HWEngine->Speed[ThetaName] = Speed;
	sldTheta->Position = (sldTheta->Max - Speed * 100) ;
}
//---------------------------------------------------------------------------

void TfmJogStageObject::LiftDefaultSet()
{
	LiftName1 = "LIFT_1";
	LiftName2 = "LIFT_2";

	sldLift->Visible = true;

	sbtnThetaSpeedSet->Caption = "L";

	float Speed = StrToFloat(SpeedData->Value["STAGE"]["Lift Low"]["Value"]);

//	HWEngine->Speed[LiftName1] = Speed;
//	HWEngine->Speed[LiftName2] = Speed;
	sldLift->Position = (sldLift->Max - Speed * 100) ;
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlAngle90Click(TObject *Sender)
{
	String Code = "";

//	if ( AutoLinear->CheckDoorOpen(Code) == false )
//	{
//		MessageDlg("You have to close door.",
//			 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
//		return;
//	}
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = PosData->Value["STAGE_POS"]["Angle 90"]["Value"];
    JobDataList->Start("MoveIndexMotor");

}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnThetaNegMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
	String Code = "";
	if( AutoStage->CheckGlassExist() == true )
	{
		if( AutoStage->CheckVacuumOn(Code) == false )
		{
			MessageDlg("Check Vacuum Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
    		return;
		}
	}

	if( AutoStage->CheckLiftDown(Code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(Code) == false ||
		AutoStage->CheckGuidePull(Code) == false || AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg("Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckTestingPos(Code) == false )
	{
		MessageDlg("Check Test Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Check Probe Card Conatct On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Check Probe Card P-Limit On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetSpeedTheta();

	HWEngine->CMoveNegative("STAGE_THETA");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnThetaPosMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
	String Code = "";
	if( AutoStage->CheckGlassExist() == true )
	{
		if( AutoStage->CheckVacuumOn(Code) == false )
		{
			MessageDlg("Check Vacuum Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
    		return;
		}
	}

	if( AutoStage->CheckLiftDown(Code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(Code) == false ||
		AutoStage->CheckGuidePull(Code) == false || AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg("Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckTestingPos(Code) == false )
	{
		MessageDlg("Check Test Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Check Probe Card Conatct On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Check Probe Card P-Limit On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetSpeedTheta();

    HWEngine->CMovePositive("STAGE_THETA");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnThetaMouseUp(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
    HWEngine->Stop("STAGE_THETA");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtnThetaSpeedSetClick(TObject *Sender)
{
	TButton *btn = (TButton *) Sender;
    if (btn->Caption == "L" )
    {
        btn->Caption = "M";
        float Speed = StrToFloat(SpeedData->Value ["STAGE"]["Theta Middle"]["Value"])  ;

		sldTheta->Position = (sldTheta->Max - Speed * 100) ;
	}
    else if (btn->Caption == "M" )
    {
		btn->Caption = "H";
		float Speed = StrToFloat(SpeedData->Value["STAGE"]["Theta High"]["Value"]);

        sldTheta->Position = (sldTheta->Max - Speed * 100) ;
    }
    else if (btn->Caption == "H" )
    {
		btn->Caption = "L";
		float Speed = StrToFloat(SpeedData->Value["STAGE"]["Theta Low"]["Value"]);

		sldTheta->Position = (sldTheta->Max - Speed * 100) ;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlAngle180Click(TObject *Sender)
{
	String Code = "";

//	if ( AutoLinear->CheckDoorOpen(Code) == false )
//	{
//		MessageDlg("You have to close door.",
//			 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
//		return;
//	}
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = PosData->Value["STAGE_POS"]["Angle 180"]["Value"];
	JobDataList->Start("MoveIndexMotor");

}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlAngle270Click(TObject *Sender)
{
	String Code = "";

//	if ( AutoLinear->CheckDoorOpen(Code) == false )
//	{
//		MessageDlg("You have to close door.",
//			 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
//		return;
//	}
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = PosData->Value["STAGE_POS"]["Angle 270"]["Value"];
    JobDataList->Start("MoveIndexMotor");

}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlAngleTransferClick(TObject *Sender)
{
	String Code = "";

	_IOOnOff ret1;
	_IOOnOff ret2;

//	if( ret1 == ioOn && ret2 == ioOn  )
//	{
//		MessageDlg("You have to close door.",
//			 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
//		return;
//	}
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}

	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = PosData->Value["STAGE_POS"]["Angle Loading/Unloading"]["Value"];
    JobDataList->Start("MoveIndexMotor");

}
//---------------------------------------------------------------------------

bool TfmJogStageObject::CheckInterlockSafe()
{
	String Code = "";

	if( AutoStage->CheckTestingPos(Code)  == false ) return false;
	if( AutoStage->CheckRobotArmIn(Code)  == true  ) return false;
	if( AutoStage->CheckLiftDown(Code)    == false ) return false;
	if( AutoStage->CheckClampDown(Code)   == false ) return false;
	if( AutoStage->IsMovingStage() == true ) return false;
	if( AutoLinear->CheckProbeCardContact(Code) == true ) return false;
	if( AutoLinear->CheckProbeCardPLimit(Code)  == true ) return false;

	return true;
}

bool TfmJogStageObject::CheckLiftInterlockSafe()
{
	String Code = "";

	//hcy attention need check !!// 180425 fixed by james
	if( AutoStage->CheckLoadingPos(Code)  == false ) return false;
	//
	if( AutoStage->CheckRobotArmIn(Code)  == true  ) return false;
	if( AutoStage->CheckClampDown(Code)   == false ) return false;
	if( AutoStage->CheckTestingPos(Code)  == false ) return false;
	if( AutoStage->CheckLinearSafePos2(Code)    == false ) return false;
	//
	if( AutoStage->IsMovingStage() == true ) return false;
	if( AutoLinear->CheckProbeCardContact(Code) == true  ) return false;
	if( AutoLinear->CheckProbeCardPLimit(Code)  == true  ) return false;

	return true;
}

void __fastcall TfmJogStageObject::btnIndexMoveClick(TObject *Sender)
{
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	String Code = "";

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLinearSafePos1(Code) == false )
	{
		MessageDlg("Check Linear Safety Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGlassExist() == true )
	{
		if( AutoStage->CheckVacuumOn(Code) == false )
		{
			JobDataList->Start("VacuumOn");
		}
	}

	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if( ret != mrYes ) return;

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloat(edtIndexNewPos->Text);
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnThetaMoveClick(TObject *Sender)
{
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	String Code = "";

//	if( AutoStage->CheckLinearSafePos1(Code) == false )
//	{
//		MessageDlg("Check Linear Safety Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	if( AutoStage->CheckGlassExist() == true )
	{
		if( AutoStage->CheckVacuumOn(Code) == false )
		{
			JobDataList->Start("VacuumOn");
		}
	}

	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if( ret != mrYes ) return;

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(edtThetaNewPos->Text);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnServoOnClick(TObject *Sender)
{
	JobDataList->Start("ServoOn");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnServoOffClick(TObject *Sender)
{
    JobDataList->Start("ServoOff");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtnIndexHomeClick(TObject *Sender)
{
	String Code = "";

	if( AutoStage->CheckVacuumOn(Code) == false )
	{
		MessageDlg("Check Vacuum Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( AutoStage->CheckLiftDown(Code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(Code) == false ||
		AutoStage->CheckGuidePull(Code) == false || AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg("Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckTestingPos(Code) == false )
	{
		MessageDlg("Check Test Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Check Probe Card Conatct On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Check Probe Card P-Limit On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to excute initializing index motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	JobDataList->Variable["MotorInit"]["MotorName"] = "STAGE_INDEX";
	JobDataList->Start("MotorInit");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlTheta0Click(TObject *Sender)
{
	String Code = "";

	int ret = MessageDlg("Do you want to move Theta motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(PosData->Value["THETA_POS"]["Theta 0"]["Value"]);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlTheta90Click(TObject *Sender)
{
	String Code = "";

	int ret = MessageDlg("Do you want to move Theta motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(PosData->Value["THETA_POS"]["Theta 90"]["Value"]);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlTheta180Click(TObject *Sender)
{
	String Code = "";

	int ret = MessageDlg("Do you want to move Theta motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(PosData->Value["THETA_POS"]["Theta 180"]["Value"]);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlTheta270Click(TObject *Sender)
{
	String Code = "";

	int ret = MessageDlg("Do you want to move Theta motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(PosData->Value["THETA_POS"]["Theta 270"]["Value"]);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::pnlThetaLoadClick(TObject *Sender)
{
	String Code = "";

	int ret = MessageDlg("Do you want to move Theta motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(PosData->Value["THETA_POS"]["Theta Loading/Unloading"]["Value"]);
	JobDataList->Start("MoveThetaMotor");
}

void __fastcall TfmJogStageObject::btnLiftMoveClick(TObject *Sender)
{
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	String Code ="";

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckVacuumOn(Code) == true )
	{
		MessageDlg("Check Vacuum Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGuidePull(Code) == false ||AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg("Check Clamp Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin modify 2014.04.03 : Loading / Unloading Position change
	if( AutoStage->CheckLoadingPos(Code) == false )
	{
		MessageDlg("Check Loading Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["LiftMove"]["NewPos"] = StrToFloat(edtLiftNewPos->Text);
	JobDataList->Start("LiftMove");
}
//---------------------------------------------------------------------------



void __fastcall TfmJogStageObject::sbtnThetaHomeClick(TObject *Sender)
{
	String Code = "";

	if( AutoStage->CheckVacuumOn(Code) == false )
	{
		MessageDlg("Check Vacuum Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( AutoStage->CheckLiftDown(Code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(Code) == false ||
		AutoStage->CheckGuidePull(Code) == false || AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg("Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckTestingPos(Code) == false )
	{
		MessageDlg("Check Test Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Check Probe Card Conatct On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Check Probe Card P-Limit On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to excute initializing theta motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	JobDataList->Variable["MotorInit"]["MotorName"] = "STAGE_THETA";
	JobDataList->Start("MotorInit");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtnLiftRMoveClick(TObject *Sender)
{
	String Code ="";

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckVacuumOn(Code) == true )
	{
		MessageDlg("Check Vacuum Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGuidePull(Code) == false ||AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg("Check Clamp Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin modify 2014.04.03 : Loading / Unloading Position change
	if( AutoStage->CheckLoadingPos(Code) == false )
	{
		MessageDlg("Check Loading Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLinearSafePos2(Code) == false )
	{
		MessageDlg("Check Linear Safety Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float NewPos = StrToFloat(edtLiftRelativeMove->Text) + HWEngine->ReadLP["LIFT_1"];
	JobDataList->Variable["MoveLift"]["NewPos"] = NewPos;
	JobDataList->Start("MoveLift");

}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnIndexRelativeMoveClick(TObject *Sender)
{
	String Code = "";

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLinearSafePos1(Code) == false )
	{
		MessageDlg("Check Linear Safety Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGlassExist() == true )
	{
		if( AutoStage->CheckVacuumOn(Code) == false )
		{
			JobDataList->Start("VacuumOn");
		}
	}

	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if( ret != mrYes ) return;

	float NewPos = StrToFloat(edtIndexRelativeMove->Text) + HWEngine->ReadLP["STAGE_INDEX"];
	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = NewPos;
	JobDataList->Start("MoveIndexMotor");
	
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtnThetaRMoveClick(TObject *Sender)
{
	String Code = "";

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLinearSafePos1(Code) == false )
	{
		MessageDlg("Check Linear Safety Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGlassExist() == true )
	{
		if( AutoStage->CheckVacuumOn(Code) == false )
		{
			JobDataList->Start("VacuumOn");
		}
	}

	int ret = MessageDlg("Do you want to move Index motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if( ret != mrYes ) return;

	float NewPos = StrToFloat(edtThetaRelativeMove->Text) + HWEngine->ReadLP["STAGE_THETA"];
	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = NewPos;
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtn_LiftHomeMoveClick(TObject *Sender)
{

//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	String Code = "";

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGuidePull(Code) == false ||AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg("Check Clamp Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to excute initialize lift motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	JobDataList->Start("LiftInit");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtn_LiftUpMoveClick(TObject *Sender)
{
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	String Code ="";

	// 180425 fixed by james
	if( AutoStage->CheckLinearSafePos2(Code) == false )
	{
		MessageDlg("Check Linear Safety Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	//

	if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOff )
	{
		MessageDlg("Please check stage index angle.\nDegree 0 is available.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to move Lift Pin to Up Position?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	JobDataList->Start("LiftUp");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtn_LiftDownMoveClick(TObject *Sender)
{
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	String Code ="";

	int ret = MessageDlg("Do you want to move Lift Pin to Down Position?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (ret != mrYes) return;

	JobDataList->Start("LiftDown");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtn_LiftStopClick(TObject *Sender)
{
	JobDataList->Stop("LiftMove");
	JobDataList->Stop("LiftUp");
	JobDataList->Stop("LiftDown");

	HWEngine->Stop("LIFT_2");
	HWEngine->Stop("LIFT_1");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnLiftBrakeClick(TObject *Sender)
{
	if( AutoStage->CheckLiftEnable() == false ) JobDataList->Start("LiftEnable");
	else  										JobDataList->Start("LiftDisable");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::sbtnLiftSpeedSetClick(TObject *Sender)
{
	TButton *btn = (TButton *) Sender;
	if (btn->Caption == "L" )
	{
		btn->Caption = "M";
		float Speed = StrToFloat(SpeedData->Value ["STAGE"]["Lift Middle"]["Value"]);

		sldLift->Position = (sldLift->Max - Speed * 100) ;
	}
	else if (btn->Caption == "M" )
	{
		btn->Caption = "H";
		float Speed = StrToFloat(SpeedData->Value["STAGE"]["Lift High"]["Value"]);

		sldLift->Position = (sldLift->Max - Speed * 100) ;
	}
	else if (btn->Caption == "H" )
	{
		btn->Caption = "L";
		float Speed = StrToFloat(SpeedData->Value["STAGE"]["Lift Low"]["Value"]);

		sldLift->Position = (sldLift->Max - Speed * 100) ;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnLiftPosMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y)
{
	String code ="";

	if( AutoStage->CheckRobotArmIn(code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckVacuumOn(code) == true )
	{
		MessageDlg("Check Vacuum Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGuidePull(code) == false ||AutoStage->CheckAlignPull(code) == false )
	{
		MessageDlg("Check Clamp Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOff )
	{
		MessageDlg("Please check stage index angle.\nDegree 0 is available.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
    }

	if( AutoStage->CheckLiftEnable() == false )
	{
		MessageDlg("Lift is not enabled.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetSpeedLift();

	HWEngine->CMovePositive("LIFT_1");
	HWEngine->CMovePositive("LIFT_2");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnLiftPosMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y)
{
	HWEngine->Stop("LIFT_2");
	HWEngine->Stop("LIFT_1");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnLiftNegMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y)
{
	String code = "";

	if( AutoStage->CheckRobotArmIn(code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLiftEnable() == false )
	{
		MessageDlg("Lift is not enabled.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetSpeedLift();

	HWEngine->CMoveNegative("LIFT_1");
	HWEngine->CMoveNegative("LIFT_2");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnLiftNegMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y)
{
	HWEngine->Stop("LIFT_1");
	HWEngine->Stop("LIFT_2");
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnIndexPosSetClick(TObject *Sender)
{
	edtIndexNewPos->Text = FormatFloat("0.0000",HWEngine->ReadLP["STAGE_INDEX"]);
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnThetaSetClick(TObject *Sender)
{
	edtThetaNewPos->Text = FormatFloat("0.0",HWEngine->ReadLP["STAGE_THETA"]);
}
//---------------------------------------------------------------------------

void __fastcall TfmJogStageObject::btnLiftSetClick(TObject *Sender)
{
	edtLiftNewPos->Text = FormatFloat("0.0",HWEngine->ReadLP["LIFT_1"]);
}
//---------------------------------------------------------------------------


void __fastcall TfmJogStageObject::SpeedButton1Click(TObject *Sender)
{
	Motor ->LoadData();
	Motor ->InitAll();
}
//---------------------------------------------------------------------------



void TfmJogStageObject::LiftUI_Init()
{
	if( Version.EQP_TYPE == 2 )
	{
		sbtn_LiftHomeMove->Visible = false;
		pnllLiftLPos     ->Visible = false;
		pnllLiftEPos     ->Visible = false;
		edtLiftPosition1 ->Visible = false;
		edtLiftPosition2 ->Visible = false;
		edtLiftPositionEP1->Visible = false;
		edtLiftPositionEP2->Visible = false;
		sldLift           ->Visible = false;
		btnLiftPos        ->Visible = false;
		sbtnLiftSpeedSet  ->Visible = false;
		btnLiftNeg        ->Visible = false;
		pgLiftControl	  ->Visible = false;
    }
}

