//---------------------------------------------------------------------------

#include <vcl.h>

#include "uFmHeadObject.h"

#include "uLogCommon.h"
#include "uHWCommon.h"
#include "uHWEngineObject.h"
#include "uJobDataList.h"

#include "uXMLSpeedData.h"
#include "uXMLPosData.h"

#include "uAutoStage.h"
#include "uAutoLinear.h"
#include "uXMLEtcData.h"

#pragma hdrstop

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfmHeadObject *fmHeadObject;
//---------------------------------------------------------------------------
__fastcall TfmHeadObject::TfmHeadObject(TComponent* Owner)
    : TFrame(Owner)
{
}

void __fastcall TfmHeadObject::tmrMonitorTimer(TObject *Sender)
{
	bool ret;

	if (XMotorName == "")
	{
		edtXPosition->Text = "Name Error";
        return; ;
    }
    if (YMotorName == "")
    {
		edtYPosition->Text = "Name Error";
		return; ;
    }
	if (ZProberName == "")
    {
		edtZProber->Text   = "Name Error";
		return; ;
    }
    if (ZCameraName == "")
    {
        edtZCamera->Text   = "Name Error";
		return; ;
	}

	edtXPosition->Text = FormatFloat("################0.0", HWEngine->ReadLP[XMotorName   ] );
	edtYPosition->Text = FormatFloat("################0.0", HWEngine->ReadLP[YMotorName   ] );;
	edtZProber  ->Text = FormatFloat("0.00", HWEngine->ReadLP[ZProberName  ] );;
	edtZCamera  ->Text = FormatFloat("0.00", HWEngine->ReadLP[ZCameraName  ] );;

	if (TipMotorName != "")
	{
		edPinPos->Text = FormatFloat("0.00", HWEngine->ReadLP[TipMotorName  ] );;
	}

//	if (CheckXYInterlockSafe() == true)
//	{
//		btnLeft->Enabled = true;
//		btnProberPos->Enabled = true;
//		btnLeftTop->Enabled = true;
//		btnUp->Enabled = true;
//		btnLeftUp->Enabled = true;
//        btnRight->Enabled = true;
//        btnRightUp->Enabled = true;
//        btnDown->Enabled = true;
//		btnRightDown->Enabled = true;
//        btnMove->Enabled = true;
//        btnCameraMove->Enabled = true;
//		btnProberMove->Enabled = true;
//		btnTipMotorReady->Enabled = true;
//		btnProberPinNeg->Enabled = true;
//		btnProberPinPos->Enabled = true;
//	}
//	else
//	{
//		btnLeft->Enabled = false;
//		btnProberPos->Enabled = false;
//		btnLeftTop->Enabled = false;
//		btnUp->Enabled = false;
//		btnLeftUp->Enabled = false;
//		btnRight->Enabled = false;
//		btnRightUp->Enabled = false;
//		btnDown->Enabled = false;
//		btnRightDown->Enabled = false;
//		btnMove->Enabled = false;
//		btnCameraMove->Enabled = false;
//		btnProberMove->Enabled = false;
//		btnTipMotorReady->Enabled = false;
//		btnProberPinNeg->Enabled = false;
//		btnProberPinPos->Enabled = false;
//		btnContact ->Enabled = false;
//	}
	//Shinbh 20200716	:  Mainform	Maint Mode Button Limit
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if((HWEngine->OnOff["AUTO_MODE"] == ioOff && HWEngine->OnOff["GRIP_SW"] == ioOff && HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn)
		 || CheckXYInterlockSafe() == false) //MaintMode
		{
			btnLeft->Enabled = false;
			btnProberPos->Enabled = false;
			btnLeftTop->Enabled = false;
			btnUp->Enabled = false;
			btnLeftUp->Enabled = false;
			btnRight->Enabled = false;
			btnRightUp->Enabled = false;
			btnDown->Enabled = false;
			btnRightDown->Enabled = false;
			btnMove->Enabled = false;
			btnCameraMove->Enabled = false;
			btnProberMove->Enabled = false;
			btnTipMotorReady->Enabled = false;
			btnProberPinNeg->Enabled = false;
			btnProberPinPos->Enabled = false;
			btnContact ->Enabled = false;
			btnSeparate->Enabled = false;
			chkRelativJogMove->Enabled = false;

			pnlMaxSpeed->Visible = true;
		}
		else
		{
			btnLeft->Enabled = true;
			btnProberPos->Enabled = true;
			btnLeftTop->Enabled = true;
			btnUp->Enabled = true;
			btnLeftUp->Enabled = true;
			btnRight->Enabled = true;
			btnRightUp->Enabled = true;
			btnDown->Enabled = true;
			btnRightDown->Enabled = true;
			btnMove->Enabled = true;
			btnCameraMove->Enabled = true;
			btnProberMove->Enabled = true;
			btnTipMotorReady->Enabled = true;
			btnProberPinNeg->Enabled = true;
			btnProberPinPos->Enabled = true;
			btnContact ->Enabled = true;
			btnSeparate->Enabled = true;
			chkRelativJogMove->Enabled = true;

			pnlMaxSpeed->Visible = false;
		}
	}


    ret = HWEngine->EdgeGet(ZProberName, 3);
	if (ret == true || CheckXYInterlockSafe() == false)
	{
		shpEdgeSensor->Brush->Color = clRed;
		btnContact->Enabled = false;
	}
	else
	{
		shpEdgeSensor->Brush->Color = clLime;
		btnContact->Enabled = true;
	}

    if (chkCalc->Checked)
    {
        edtXCalcPosition->Text = FormatFloat("###########################0.0", XCalcOrigin);
		edtYCalcPosition->Text = FormatFloat("###########################0.0", YCalcOrigin);
		// Kevin Modify 2015.04.06 : Distance Calculation bug fix
//		edtXDistance->Text = FormatFloat("###########################0.0", (XCalcOrigin - HWEngine->ReadLP[XMotorName]));
//		edtYDistance->Text = FormatFloat("###########################0.0", (YCalcOrigin - HWEngine->ReadLP[YMotorName]));
		edtXDistance->Text = FormatFloat("###########################0.0", (HWEngine->ReadLP[XMotorName] - XCalcOrigin ));
		edtYDistance->Text = FormatFloat("###########################0.0", (HWEngine->ReadLP[YMotorName] - YCalcOrigin ));
	}

	ret = HWEngine->LimitOnNegative[ZCameraName];
	if ( ret == true)
	{
		pnlCameraNegLimit->Color = clRed;
	}
	else
	{
		pnlCameraNegLimit->Color = clLime;
	}

	ret = HWEngine->LimitOnPositive[ZCameraName];
	if ( ret == true)
	{
		pnlCameraPosLimit->Color = clRed;
	}
	else
	{
		pnlCameraPosLimit->Color = clLime;
	}

	ret = HWEngine->LimitOnNegative[ZProberName];
	if ( ret == true)
	{
		pnlProbeNegLimit->Color = clRed;
	}
	else
	{
		pnlProbeNegLimit->Color = clLime;
	}

	ret = HWEngine->LimitOnPositive[ZProberName];
	if ( ret == true)
	{
		pnlProbePosLimit->Color = clRed;
	}
	else
	{
		pnlProbePosLimit->Color = clLime;
	}
	
	if (TipMotorName != "")
	{
		switch( HeadSelect )
		{
		    case hdmFrontLeft:
			case hdmFrontRight:
			
				ret = HWEngine->LimitOnNegative[TipMotorName];
				if( ret == true )
				{
					pnlPinPositive->Color = clRed;
				}
				else
    			{
					pnlPinPositive->Color = clLime;
				}

				ret = HWEngine->LimitOnPositive[TipMotorName];
				if( ret == true )
				{
					pnlPinNegative->Color = clRed;
				}
				else
				{
					pnlPinNegative->Color = clLime;
				}
			break;

			case hdmRearLeft:
			case hdmRearRight:

				ret = HWEngine->LimitOnNegative[TipMotorName];
				if( ret == true )
				{
					pnlPinNegative->Color = clRed;
				}
				else
				{
					pnlPinNegative->Color = clLime;
				}

				ret = HWEngine->LimitOnPositive[TipMotorName];
				if( ret == true )
				{
					pnlPinPositive->Color = clRed;
				}
				else
				{
					pnlPinPositive->Color = clLime;
				}
			break;
		}
	}
}
//---------------------------------------------------------------------------

bool TfmHeadObject::FGetFrontLeft()
{
	return true;
}
//---------------------------------------------------------------------------

bool TfmHeadObject::FGetFrontRight()
{
	return true;
}
//---------------------------------------------------------------------------

bool TfmHeadObject::FGetRearLeft()
{
	return true;
}
//---------------------------------------------------------------------------

bool TfmHeadObject::FGetRearRight()
{
	return true;
}
//---------------------------------------------------------------------------

void TfmHeadObject::FSetFrontLeft(bool ModeOn)
{
    tmrMonitor->Enabled = false;
	HeadSelect = hdmFrontLeft;
	XMotorName = "FRONT_LEFT_HEAD";
	YMotorName = "FRONT_GANTRY";
	ZCameraName = "FRONT_LEFT_CAMERA";
	ZProberName = "FRONT_LEFT_PROBER";
	TipMotorName = "FRONT_LEFT_PUSHPULL"  ;
    ContactName = "FLContact";
	SeparateName = "FLSeparate";
	ReadyName	 = "FLReady";

	pnlTipMotor->Visible = true;
    Panel14->Visible = true;
	tmrMonitor->Enabled = true;
    pnlName->Caption = "Front Left";
    edtPinNewPos->Visible = true;
//  pnlPin->Visible = false ;
    FocusName = "FLAutoFocus2";
	FocusReadyName = "FLFocusReady";

	TipReadyName = "FLTipMotorDefault";
	TipAvoidName = "FLTipMotorAvoid";

    XLimitNegative = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left" ]["Negative"]);
    XLimitPositive = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left" ]["Positive"]);
    YLimitNegative = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry" ]["Negative"]);
    YLimitPositive = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry" ]["Positive"]);

	FocusReadyName = "FLFocusReady";

	LinearDefaultSet();

	CameraDefaultSet();
    ProberDefaultSet();
    SetDefaultSpeed();

    btnPinMove->Visible = true;
    btnPinSet->Visible = true;
}
//---------------------------------------------------------------------------

void TfmHeadObject::FSetFrontRight(bool ModeOn)
{
	tmrMonitor->Enabled = false;
	HeadSelect = hdmFrontRight;
	XMotorName = "FRONT_RIGHT_HEAD";
	YMotorName = "FRONT_GANTRY";
	ZCameraName = "FRONT_RIGHT_CAMERA";
	ZProberName = "FRONT_RIGHT_PROBER";
	TipMotorName = "FRONT_RIGHT_PUSHPULL"  ;
	ContactName = "FRContact";
	SeparateName = "FRSeparate";
	ReadyName	 = "FRReady";
	edtPinNewPos->Visible = true;
	FocusName = "FRAutoFocus2";

	FocusReadyName = "FRFocusReady";

	pnlTipMotor->Visible = true;
	Panel14->Visible = true;

	tmrMonitor->Enabled = true;
	pnlName->Caption = "Front Right";


	TipReadyName = "FRTipMotorDefault";
	TipAvoidName = "FRTipMotorAvoid";

	XLimitNegative = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front right" ]["Negative"]);
	XLimitPositive = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front right" ]["Positive"]);
	YLimitNegative = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry" ]["Negative"]);
	YLimitPositive = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry" ]["Positive"]);

	LinearDefaultSet();
	CameraDefaultSet();
	ProberDefaultSet();
	SetDefaultSpeed();

	btnPinMove->Visible = true;
	btnPinSet->Visible  = true;
}
//---------------------------------------------------------------------------

void TfmHeadObject::FSetRearLeft(bool ModeOn)
{
	tmrMonitor->Enabled = false;
	HeadSelect = hdmRearLeft;
	XMotorName = "REAR_LEFT_HEAD";
	YMotorName = "REAR_GANTRY";
	ZCameraName = "REAR_LEFT_CAMERA";
	ZProberName  = "REAR_LEFT_PROBER";
	TipMotorName = "REAR_LEFT_PUSHPULL"  ;
	ContactName  = "RLContact";
	SeparateName = "RLSeparate";
	ReadyName	 = "RLReady";
	FocusName 	 = "RLAutoFocus2";

    FocusReadyName = "RLFocusReady";

    edtPinNewPos->Visible = true;
    pnlTipMotor->Visible = true;

    Panel14->Visible = true;

    tmrMonitor->Enabled = true;
	pnlName->Caption = "Rear Left";

	TipReadyName = "RLTipMotorDefault";
	TipAvoidName = "RLTipMotorAvoid";
	XLimitNegative = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left" ]["Negative"]);
    XLimitPositive = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left" ]["Positive"]);
    YLimitNegative = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear gantry" ]["Negative"]);
    YLimitPositive = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear gantry" ]["Positive"]);

    LinearDefaultSet();
	CameraDefaultSet();
	ProberDefaultSet();
    SetDefaultSpeed();

	btnPinMove->Visible = true;
	btnPinSet->Visible = true;

}
//---------------------------------------------------------------------------

void TfmHeadObject::FSetRearRight(bool ModeOn)
{
	tmrMonitor->Enabled = false;

	HeadSelect   = hdmRearRight;
	XMotorName   = "REAR_RIGHT_HEAD";
	YMotorName   = "REAR_GANTRY";
	ZCameraName  = "REAR_RIGHT_CAMERA";
	ZProberName  = "REAR_RIGHT_PROBER";
	TipMotorName = "REAR_RIGHT_PUSHPULL"  ;
	ContactName  = "RRContact";
	SeparateName = "RRSeparate";
	ReadyName	 = "RRReady";
	FocusName    = "RRAutoFocus2";

	FocusReadyName = "RRFocusReady";

    TipReadyName = "RRTipMotorDefault";
	TipAvoidName = "RRTipMotorAvoid";
    edtPinNewPos->Visible = true;
	Panel14->Visible = true;

	pnlTipMotor->Visible = true;

	tmrMonitor->Enabled = true;
	pnlName->Caption = "Rear Right";

    XLimitNegative = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear right" ]["Negative"]);
	XLimitPositive = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear right" ]["Positive"]);
    YLimitNegative = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear gantry" ]["Negative"]);
    YLimitPositive = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear gantry" ]["Positive"]);

    LinearDefaultSet();
    CameraDefaultSet();
	ProberDefaultSet();
    SetDefaultSpeed();

    btnPinMove->Visible = true;
	btnPinSet->Visible  = true;

}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnLeft1MouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
    HWEngine->CMoveNegative(XMotorName);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnRightMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
	float jogPos ;
	float limit;
	String Code = "";

	if( AutoLinear->AmpAlarm() != "" )
	{
		MessageDlg("Check Amp Fault Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if(	AutoStage->CheckMoveSafe(Code) == false)
	{
      	MessageDlg("[Not Safe]Linear Move Check Code : " + Code, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetLinearSpeed();

    switch(HeadSelect)
    {
		case hdmFrontLeft:
			limit = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-right" ]["Value"]);
            if (chkRelativJogMove->Checked)
			{
				jogPos = HWEngine->ReadLP[XMotorName] + edtRvMoveX->Text.ToDouble();
				if (jogPos > limit)
				{
					jogPos = limit;
                }
            }
            else
				jogPos = limit;
			break;

        case hdmFrontRight:
			limit = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front right" ]["Positive"]);
			if (chkRelativJogMove->Checked)
            {
                jogPos = HWEngine->ReadLP[XMotorName] + edtRvMoveX->Text.ToDouble();
				if (jogPos > limit)
                {
                    jogPos = limit;
                }
            }
            else
                jogPos = limit;

			break;

		case hdmRearLeft:
			limit = HWEngine->ReadLP["REAR_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-right" ]["Value"]);
            if (chkRelativJogMove->Checked)
            {
				jogPos = HWEngine->ReadLP[XMotorName] + edtRvMoveX->Text.ToDouble();
				if (jogPos > limit)
				{
					jogPos = limit;
                }
            }
            else
                jogPos = limit;

			break;

        case hdmRearRight:
            limit = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear right" ]["Positive"]);
			if (chkRelativJogMove->Checked)
			{
				jogPos = HWEngine->ReadLP[XMotorName] + edtRvMoveX->Text.ToDouble();
				if (jogPos > limit)
                {
					jogPos = limit;
                }
            }
            else
                jogPos = limit;
            break;
	}

	HWEngine->Move[XMotorName] = jogPos;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnLeftMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
	float jogPos ;
	float limit;
	String Code = "";

	if( AutoLinear->AmpAlarm() != "" )
	{
		MessageDlg("Check Amp Fault Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if(	AutoStage->CheckMoveSafe(Code) == false)
	{
      	MessageDlg("[Not Safe]Linear Move Check Code : " + Code, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetLinearSpeed();
	switch(HeadSelect)
    {
        case hdmFrontLeft:
            limit = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left" ]["Negative"]) ;
			if (chkRelativJogMove->Checked)
            {
				jogPos = HWEngine->ReadLP[XMotorName] - edtRvMoveX->Text.ToDouble();
                if (jogPos < limit)
                {
                    jogPos = limit;
                }
            }
            else
				jogPos = limit;

			break;

		case hdmFrontRight:
			limit = HWEngine->ReadLP["FRONT_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-right" ]["Value"]);
			if (chkRelativJogMove->Checked)
			{
				jogPos = HWEngine->ReadLP[XMotorName] - edtRvMoveX->Text.ToDouble();
				if (jogPos < limit)
				{
					jogPos = limit;
				}
			}
			else
				jogPos = limit;

			break;
		case hdmRearLeft:
            limit = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left" ]["Negative"]);
			if (chkRelativJogMove->Checked)
            {
				jogPos = HWEngine->ReadLP[XMotorName] - edtRvMoveX->Text.ToDouble();
				if (jogPos < limit)
                {
                    jogPos = limit;
                }
            }
            else
                jogPos = limit;
			break;

		case hdmRearRight:
			limit = HWEngine->ReadLP["REAR_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-right" ]["Value"]);
			if (chkRelativJogMove->Checked)
			{
                jogPos = HWEngine->ReadLP[XMotorName] - edtRvMoveX->Text.ToDouble();
                if (jogPos < limit)
				{
                    jogPos = limit;
                }
            }
            else
				jogPos = limit;
            break;
	}

	HWEngine->Move[XMotorName] = jogPos;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnDownMouseDown(TObject *Sender,
		TMouseButton Button, TShiftState Shift, int X, int Y)
{
	float jogPos ;
	float limit;
	String Code = "";

	if( AutoLinear->AmpAlarm() != "" )
	{
		MessageDlg("Check Amp Fault Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if(	AutoStage->CheckMoveSafe(Code) == false)
	{
      	MessageDlg("[Not Safe]Linear Move Check Code : " + Code, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetLinearSpeed();

	switch(HeadSelect)
	{
		case hdmFrontLeft:
		case hdmFrontRight:
			limit = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry" ]["Negative"]);

			if (chkRelativJogMove->Checked)
			{
				jogPos = HWEngine->ReadLP[YMotorName] - edtRvMoveY->Text.ToDouble();
				if (jogPos < limit)
				{
					jogPos = limit;
				}
			}
			else
				jogPos = limit;
			break;

		case hdmRearLeft:
		case hdmRearRight:
			limit = HWEngine->ReadLP["FRONT_GANTRY"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry-Rear gantry" ]["Value"]);

			if (chkRelativJogMove->Checked)
			{
				jogPos = HWEngine->ReadLP[YMotorName] - edtRvMoveY->Text.ToDouble();
				if (jogPos < limit)
				{
					jogPos = limit;
				}
			}
			else
				jogPos = limit;
			break;
	}

	HWEngine->Move[YMotorName] = jogPos;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnDownMouseUp(TObject *Sender,
		TMouseButton Button, TShiftState Shift, int X, int Y)
{
	if (chkRelativJogMove->Checked == false)
	{
		HWEngine->Stop(YMotorName);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnLeftMouseUp(TObject *Sender,
		TMouseButton Button, TShiftState Shift, int X, int Y)
{
	if (chkRelativJogMove->Checked == false)
	{
		HWEngine->Stop(XMotorName);
	}
}
//---------------------------------------------------------------------------


void __fastcall TfmHeadObject::btnUpMouseDown(TObject *Sender,
		TMouseButton Button, TShiftState Shift, int X, int Y)
{
	float jogPos ;
	float limit;
	String Code = "";

	if( AutoLinear->AmpAlarm() != "" )
	{
		MessageDlg("Check Amp Fault Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if(	AutoStage->CheckMoveSafe(Code) == false)
	{
      	MessageDlg("[Not Safe]Linear Move Check Code : " + Code, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	SetLinearSpeed();

    switch(HeadSelect)
    {
        case hdmFrontLeft:
		case hdmFrontRight :
			limit = HWEngine->ReadLP["REAR_GANTRY"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry-Rear gantry" ]["Value"]);

			if (chkRelativJogMove->Checked)
			{
				jogPos = HWEngine->ReadLP[YMotorName] + edtRvMoveY->Text.ToDouble();
				if (jogPos > limit)
				{
					jogPos = limit;
				}
			}
			else
				jogPos = limit;
			break;

		case hdmRearLeft:
		case hdmRearRight:
			limit = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear gantry" ]["Positive"]);

			if (chkRelativJogMove->Checked)
			{
                jogPos = HWEngine->ReadLP[YMotorName] + edtRvMoveY->Text.ToDouble();
				if (jogPos > limit)
				{
					jogPos = limit;
                }
            }
            else
				jogPos = limit;
            break;
    }

	HWEngine->Move[YMotorName] = jogPos;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnLeftTopMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
	String Code = "";
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if(	AutoStage->CheckMoveSafe(Code) == false)
	{
      	MessageDlg("[Not Safe]Linear Move Check Code : " + Code, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	btnLeft->OnMouseDown(btnLeft,Button,Shift,X,Y);
	btnUp->OnMouseDown(btnUp,Button,Shift,X,Y);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnLeftUpMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
	String Code = "";
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if(	AutoStage->CheckMoveSafe(Code) == false)
	{
      	MessageDlg("[Not Safe]Linear Move Check Code : " + Code, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	btnRight->OnMouseDown(btnLeft,Button,Shift,X,Y);
	btnUp->OnMouseDown(btnUp,Button,Shift,X,Y);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnRightDownMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
	String Code = "";
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if(	AutoStage->CheckMoveSafe(Code) == false)
	{
      	MessageDlg("[Not Safe]Linear Move Check Code : " + Code, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	btnLeft->OnMouseDown(btnLeft,Button,Shift,X,Y);
	btnDown->OnMouseDown(btnUp,Button,Shift,X,Y);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnRightUpMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
	String Code = "";
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if(	AutoStage->CheckMoveSafe(Code) == false)
	{
      	MessageDlg("[Not Safe]Linear Move Check Code : " + Code, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	btnRight->OnMouseDown(btnLeft,Button,Shift,X,Y);
	btnDown->OnMouseDown(btnUp,Button,Shift,X,Y);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnXYMouseUp(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{

	btnRight->OnMouseUp(Sender, Button, Shift, X, Y);
    btnDown->OnMouseUp(Sender, Button, Shift, X, Y);

}
//---------------------------------------------------------------------------

void TfmHeadObject::LinearDefaultSet()
{

}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::spdbtnLinearSpdClick(TObject *Sender)
{

    TButton *btn = (TButton *) Sender;

	float AccTime = StrToFloat(SpeedData->Value["LINEAR"]["Normal AccTime"]["Value"]);
	HWEngine->AccTime[XMotorName] = AccTime;
	HWEngine->AccTime[YMotorName] = AccTime;

	if (btn->Caption == "L" )
    {
        btn->Caption = "M";
		float Speed = StrToFloat(SpeedData->Value ["LINEAR"]["Linear Middle"]["Value"])  ;

		sldLinSpeed->Position = (sldLinSpeed->Max - Speed * 100) ;
	}
	else if (btn->Caption == "M" )
	{
		btn->Caption = "H";
		float Speed = StrToFloat(SpeedData->Value["LINEAR"]["Linear High"]["Value"]);

		sldLinSpeed->Position = (sldLinSpeed->Max - Speed * 100) ;
	}
	else if (btn->Caption == "H" )
	{
		btn->Caption = "V";
		float Speed = StrToFloat(SpeedData->Value["LINEAR"]["Linear Very Low"]["Value"]);
//        HWEngine->Speed[XMotorName] = Speed;
//        HWEngine->Speed[YMotorName] = Speed;
		sldLinSpeed->Position = (sldLinSpeed->Max - Speed * 100) ;
	}
	else if (btn->Caption == "V" )
	{
		btn->Caption = "L";
		float Speed = StrToFloat(SpeedData->Value["LINEAR"]["Linear Low"]["Value"]);
//        HWEngine->Speed[XMotorName] = Speed;
//        HWEngine->Speed[YMotorName] = Speed;
        sldLinSpeed->Position = (sldLinSpeed->Max - Speed * 100) ;
    }

//  else
//  {
//      btn->Caption = "M";
//      HWEngine->Speed[XMotorName] = SpeedData->Property["LINEAR"]["Linear Low"]["Value"];
//      HWEngine->Speed[YMotorName] = SpeedData->Property["LINEAR"]["Linear Low"]["Value"];
//      sldLinSpeed->Position = (sldLinSpeed->Max - SpeedData->Property["LINEAR"]["Linear Low"]["Value"]*100) ;
//  }


}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnCameraSpdClick(TObject *Sender)
{
    TButton *btn = (TButton *) Sender;
    if (btn->Caption == "L" )
    {
        btn->Caption = "M";
		float Speed = StrToFloat(SpeedData->Value ["HEAD"]["Camera Middle"]["Value"])  ;

//        HWEngine->Speed[ZCameraName] = Speed;
		sldCamera->Position = (sldCamera->Max - Speed * 100) ;
	}
	else if (btn->Caption == "M" )
	{
		btn->Caption = "H";
		float Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera High"]["Value"]);

//        HWEngine->Speed[ZCameraName] = Speed;
		sldCamera->Position = (sldCamera->Max - Speed * 100) ;
	}
	else if (btn->Caption == "H" )
	{
		btn->Caption = "L";
		float Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Low"]["Value"]);
//        HWEngine->Speed[ZCameraName] = Speed;
        sldCamera->Position = (sldCamera->Max - Speed * 100) ;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnProbeSpdClick(TObject *Sender)
{
	TButton *btn = (TButton *) Sender;
    if (btn->Caption == "L" )
    {
        btn->Caption = "M";
        float Speed = StrToFloat(SpeedData->Value ["HEAD"]["Prober Card Middle"]["Value"])  ;

//        HWEngine->Speed[ZProberName] = Speed;
        sldProber->Position = (sldProber->Max - Speed * 100) ;
    }
    else if (btn->Caption == "M" )
    {
        btn->Caption = "H";
        float Speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card High"]["Value"]);

//        HWEngine->Speed[ZProberName] = Speed;
        sldProber->Position = (sldProber->Max - Speed * 100) ;
    }
    else if (btn->Caption == "H" )
    {
        btn->Caption = "L";
        float Speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Low"]["Value"]);
//        HWEngine->Speed[ZProberName] = Speed;
        sldProber->Position = (sldProber->Max - Speed * 100) ;
    }
}
//---------------------------------------------------------------------------




void TfmHeadObject::CameraDefaultSet()
{

    String Category = "HEAD";
    String Name = "Camera Move";

//    sldCamera->Min = SpeedData->Property[Category][Name]["MIN"] ;
//    sldCamera->Max = SpeedData->Property[Category][Name]["MAX"] ;
//    sldCamera->Frequency = SpeedData->Property[Category][Name]["FREQ"]  ;
//
//    float Mag = SpeedData->Property[Category][Name]["MAG"]  ;
//    int Pos = sldCamera->Max - SpeedData->Value[Category][Name]["Value"] * Mag;

//    sldCamera->Position = Pos;

}


void TfmHeadObject::ProberDefaultSet()
{

    String Category = "HEAD";
    String Name = "Probe Card Move";

//    sldCamera->Min = SpeedData->Property[Category][Name]["MIN"] ;
//    sldCamera->Max = SpeedData->Property[Category][Name]["MAX"] ;
//    sldCamera->Frequency = SpeedData->Property[Category][Name]["FREQ"]  ;
//
//    float Mag = SpeedData->Property[Category][Name]["MAG"]  ;

//    int Pos = sldCamera->Max - SpeedData->Value[Category][Name]["Value"] * Mag;

//    sldCamera->Position = Pos;

}


void __fastcall TfmHeadObject::btnCameraNegMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
//    sldCameraChange(sldCamera);
	SetCameraSpeed();
	HWEngine->CMoveNegative(ZCameraName);

}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnCameraPosMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
//	sldCameraChange(sldCamera);

	SetCameraSpeed();
	HWEngine->CMovePositive(ZCameraName);

}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnProberPosMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{

//    sldProberChange(sldProber);
	SetProberSpeed();
	HWEngine->EdgeSet(ZProberName, 3, true);
    HWEngine->CMovePositive(ZProberName);

}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnProberNegMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
//    sldProberChange(sldProber);
	SetProberSpeed();

	HWEngine->EdgeSet(ZProberName, 3, false);
	HWEngine->CMoveNegative(ZProberName);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnCameraMouseUp(TObject *Sender,
		TMouseButton Button, TShiftState Shift, int X, int Y)
{
    HWEngine->Stop(ZCameraName);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnProberMouseUp(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
    HWEngine->Stop(ZProberName);
}
//---------------------------------------------------------------------------

bool TfmHeadObject::CheckXYInterlockSafe()
{
	String Code = "";

	if( AutoStage->CheckRobotArmIn(Code)  == true  ) return false;
	if( AutoStage->CheckLiftDown(Code)    == false ) return false;
	if( AutoStage->CheckTestingPos(Code)  == false ) return false;
	if( AutoStage->CheckClampDown(Code)   == false ) return false;
	if( AutoLinear->CheckProbeCardContact(Code) == true ) return false;
	if( AutoLinear->CheckProbeCardPLimit(Code)  == true ) return false;

	return true;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnMoveClick(TObject *Sender)
{
    if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
	{
		MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

 	float XnewPos, YnewPos;
	String XHead = "";
	String YHead = "";

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	switch(HeadSelect)
	{
		case hdmFrontLeft:
			XHead = "FL";
			YHead = "FG";
			break;

		case hdmFrontRight:
			XHead = "FR";
			YHead = "FG";
			break;

		case hdmRearLeft:
			XHead = "RL";
			YHead = "RG";
			break;

		case hdmRearRight:
			XHead = "RR";
			YHead = "RG";
			break;
	}

	if (!chkRelativJogMove->Checked )
	{
		XnewPos = StrToFloatDef(edtXNewPos->Text,0);
		YnewPos = StrToFloatDef(edtYNewPos->Text,0);
	}
	else
	{
		XnewPos = HWEngine->ReadLP[XMotorName] + StrToFloatDef(edtRvMoveY->Text,0);
		YnewPos = HWEngine->ReadLP[YMotorName] + StrToFloatDef(edtRvMoveY->Text,0);
	}

	JobDataList->Variable["MoveLinearAll"][XHead] = FloatToStr(XnewPos);
	JobDataList->Variable["MoveLinearAll"][YHead] = FloatToStr(YnewPos);

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnCameraMoveClick(TObject *Sender)
{
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;
	HWEngine->Move[ZCameraName] = edtCamera->Text.ToDouble();
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnProberMoveClick(TObject *Sender)
{
	// JJangse 2018.02.28 : Probe Positive Limit
	if( edtProber->Text == "" ) return;
	float PrbNowPos 	= edtProber->Text.ToDouble();
	float PrbPLimitPos 	= 0.0;

	if( ZProberName=="FRONT_LEFT_PROBER" )
	{
		PrbPLimitPos = StrToFloat(PosData->Value["FRONT_LEFT_POS"]["Probe card PositiveLimit"]["Value"]);
	}
	else if( ZProberName=="FRONT_RIGHT_PROBER" )
	{
		PrbPLimitPos = StrToFloat(PosData->Value["FRONT_RIGHT_POS"]["Probe card PositiveLimit"]["Value"]);
	}
	else if( ZProberName=="REAR_LEFT_PROBER" )
	{
		PrbPLimitPos = StrToFloat(PosData->Value["REAR_LEFT_POS"]["Probe card PositiveLimit"]["Value"]);
	}
	else if( ZProberName=="REAR_RIGHT_PROBER" )
	{
		PrbPLimitPos = StrToFloat(PosData->Value["REAR_RIGHT_POS"]["Probe card PositiveLimit"]["Value"]);
	}

	if( PrbNowPos > PrbPLimitPos )
	{
		MessageDlg("Greate than the Probe Positive Limit", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	//---------------------------------------------

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;
	HWEngine->Move[ZProberName] = edtProber->Text.ToDouble();

}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::chkCalcClick(TObject *Sender)
{
    XCalcOrigin = HWEngine->ReadLP[XMotorName];
	YCalcOrigin = HWEngine->ReadLP[YMotorName];
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnProberPinPosMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{

	SetPinSpeed();
	switch(HeadSelect)
	{
		case hdmFrontLeft:
		case hdmFrontRight:
			HWEngine->CMoveNegative(TipMotorName);
			break;

		case hdmRearLeft:
		case hdmRearRight:
			HWEngine->CMovePositive(TipMotorName);
			break;
	}

}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnProberPinNegMouseDown(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{

//	sldPinChange(sldPin);
	SetPinSpeed();

	switch(HeadSelect)
	{
		case hdmFrontLeft:
		case hdmFrontRight:
			HWEngine->CMovePositive(TipMotorName);
			break;

		case hdmRearLeft:
		case hdmRearRight:
			HWEngine->CMoveNegative(TipMotorName);
			break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnPinSpdClick(TObject *Sender)
{
	TButton *btn = (TButton *) Sender;
    if (btn->Caption == "L" )
    {
        btn->Caption = "M";
        float Speed = StrToFloat(SpeedData->Value ["HEAD"]["Prober Card Pin Middle"]["Value"])  ;

//        HWEngine->Speed[TipMotorName] = Speed;
		sldPin->Position = (sldPin->Max - Speed * 100) ;
	}
	else if (btn->Caption == "M" )
	{
		btn->Caption = "H";
		float Speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin High"]["Value"]);

//        HWEngine->Speed[TipMotorName] = Speed;
		sldPin->Position = (sldPin->Max - Speed * 100) ;
	}
	else if (btn->Caption == "H" )
	{
		btn->Caption = "L";
		float Speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Low"]["Value"]);
//        HWEngine->Speed[TipMotorName] = Speed;
        sldPin->Position = (sldPin->Max - Speed * 100) ;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnProberPinPosMouseUp(TObject *Sender,
        TMouseButton Button, TShiftState Shift, int X, int Y)
{
    HWEngine->Stop(TipMotorName);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnAllStopClick(TObject *Sender)
{
    JobDataList->Stop(FocusName);
    JobDataList->Stop(FocusReadyName);
    JobDataList->Stop(FocusReadyName);
    JobDataList->Stop(ContactName);
    JobDataList->Stop(SeparateName);

    HWEngine->Stop(XMotorName) ;
    HWEngine->Stop(YMotorName) ;
    HWEngine->Stop(ZCameraName);
    HWEngine->Stop(ZProberName);

	if (TipMotorName != "")
    {
        HWEngine->Stop(TipMotorName);
    }
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnPinMoveClick(TObject *Sender)
{
    int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	HWEngine->Move[TipMotorName] = edtPinNewPos->Text.ToDouble();
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::sbtnCmrAutoFocusClick(TObject *Sender)
{
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (Ret != mrYes) return;

	JobDataList->Start(FocusName);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnSeparateClick(TObject *Sender)
{
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Start(SeparateName);

}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnContactClick(TObject *Sender)
{
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (Ret != mrYes) return;

	JobDataList->Start(ContactName);
    chkInterlockSkip->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::sbtnCmrReadyClick(TObject *Sender)
{
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (Ret != mrYes) return;

	JobDataList->Start(FocusReadyName);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnTipMotorReadyClick(TObject *Sender)
{
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Start(TipReadyName);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnOverrideDownClick(TObject *Sender)
{
	float Speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Low"]["Value"]);
	sldProber->Position = (sldProber->Max - Speed * 100) ;

	SetProberSpeed();

	// JJangse 2018.02.28 : Probe Positive Limit
	bool chk = chkInterlockSkip->Checked;
	if( chk != true )
	{
		if( speOverride->Value > 50 )
		{
			speOverride->Value = 50;
			MessageDlg("Override Max Value : 50\nif you want to Action, Please Interlock Skip Checked.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
        }
    }

	float PrbNowPos 	= HWEngine->ReadLP[ZProberName] + speOverride->Value;
	float PrbPLimitPos 	= 0.0;

	if( ZProberName=="FRONT_LEFT_PROBER" )
	{
		PrbPLimitPos = StrToFloatDef(PosData->Value["FRONT_LEFT_POS"]["Probe card PositiveLimit"]["Value"],7000);
	}
	else if( ZProberName=="FRONT_RIGHT_PROBER" )
	{
		PrbPLimitPos = StrToFloatDef(PosData->Value["FRONT_RIGHT_POS"]["Probe card PositiveLimit"]["Value"],7000);
	}
	else if( ZProberName=="REAR_LEFT_PROBER" )
	{
		PrbPLimitPos = StrToFloatDef(PosData->Value["REAR_LEFT_POS"]["Probe card PositiveLimit"]["Value"],7000);
	}
	else if( ZProberName=="REAR_RIGHT_PROBER" )
	{
		PrbPLimitPos = StrToFloatDef(PosData->Value["REAR_RIGHT_POS"]["Probe card PositiveLimit"]["Value"],7000);
	}

	if( PrbNowPos <= PrbPLimitPos )
	{
		HWEngine->Move[ZProberName] = HWEngine->ReadLP[ZProberName] + speOverride->Value ;
	}
	else
	{
		MessageDlg("Greate than the Probe Positive Limit", mtWarning, TMsgDlgButtons() << mbOK, 0);
	}
	//---------------------------------------------

//	HWEngine->Move[ZProberName] = HWEngine->ReadLP[ZProberName] + speOverride->Value ;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnOverrideUpClick(TObject *Sender)
{
	HWEngine->Move[ZProberName] = HWEngine->ReadLP[ZProberName] - speOverride->Value ;
	chkInterlockSkip->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::chkRelativJogMoveClick(TObject *Sender)
{
	if (chkRelativJogMove->Checked )
	{
		pnlXY->Color =  clSkyBlue ;
	}
	else
	{
		pnlXY->Color = clWindow;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnLinearSetClick(TObject *Sender)
{
    edtXNewPos->Text = edtXPosition->Text;
    edtYNewPos->Text = edtYPosition->Text;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnCameraSetClick(TObject *Sender)
{
    edtCamera->Text = edtZCamera->Text;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnProberSetClick(TObject *Sender)
{
	edtProber->Text = edtZProber->Text;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnPinSetClick(TObject *Sender)
{
    edtPinNewPos->Text = edPinPos->Text;
}
//---------------------------------------------------------------------------

void TfmHeadObject::SetDefaultSpeed()
{
    spdbtnLinearSpd->Click();
    btnCameraSpd->Click();
    btnProbeSpd->Click();
	btnPinSpd->Click();
}

void __fastcall TfmHeadObject::btnLinSpeedSetHClick(TObject *Sender)
{
	spdbtnLinearSpd->Caption = "H";
    float Speed = StrToFloat(SpeedData->Value["LINEAR"]["Linear High"]["Value"]);
	sldLinSpeed->Position = (sldLinSpeed->Max - Speed * 100) ;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnLinSpeedSetMClick(TObject *Sender)
{
	spdbtnLinearSpd->Caption = "M";
	float Speed = StrToFloat(SpeedData->Value ["LINEAR"]["Linear Middle"]["Value"])  ;
	sldLinSpeed->Position = (sldLinSpeed->Max - Speed * 100) ;

}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnLinSpeedSetVClick(TObject *Sender)
{
	spdbtnLinearSpd->Caption = "V";
	float Speed = StrToFloat(SpeedData->Value["LINEAR"]["Linear Very Low"]["Value"]);
    sldLinSpeed->Position = (sldLinSpeed->Max - Speed * 100) ;
    
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnLinSpeedSetLClick(TObject *Sender)
{
	spdbtnLinearSpd->Caption = "L";
    float Speed = StrToFloat(SpeedData->Value ["LINEAR"]["Linear Low"]["Value"])  ;
    sldLinSpeed->Position = (sldLinSpeed->Max - Speed * 100) ;
}
//---------------------------------------------------------------------------

void TfmHeadObject::SetLinearSpeed()
{
	int nPos, nDiv, nMod;
	double dDiv;

	nPos = (sldLinSpeed->Max - sldLinSpeed->Position);
	nDiv = nPos / 100;
	dDiv = (nPos % 100) * 0.01;
	dDiv = (nDiv + dDiv);


    String strSpeed	 = SpeedData->GetAttribute("DATASECTION|DOOR", "Interlock Speed", "Value");
	String strEnable = SpeedData->GetAttribute("DATASECTION|DOOR", "Interlock Enable", "Value");
	if( strEnable == "1" )
	{
		int SpeedDoor = StrToInt(strSpeed);
		dDiv = dDiv*(SpeedDoor/100);
	}
	if(dDiv <= 0)
	{
		dDiv = 0.01;
	}
	if( HWEngine->OnOff["AUTO_MODE"] != ioOn && nDiv > 99)     //Shinbhe  20201130	:	Teaching Mode 에서 Linear Max Speed = 99
	{
		dDiv = 99;
	}

	float AccTime;

	if (chkLinSpeedFix->Checked == false)
	{
		AccTime = dDiv / 0.5;
		if( AccTime < 200 ) AccTime = 200;
		HWEngine->AccTime[XMotorName] = AccTime;
		HWEngine->AccTime[YMotorName] = AccTime;
		HWEngine->Speed[XMotorName] = dDiv;
		HWEngine->Speed[YMotorName] = dDiv;
	}
	else
	{
		AccTime = edtLinSpeedFix->Text.ToDouble() / 0.5;
		if( AccTime < 200 ) AccTime = 200;
		HWEngine->AccTime[XMotorName] = AccTime;
		HWEngine->AccTime[YMotorName] = AccTime;
		HWEngine->Speed[XMotorName] = edtLinSpeedFix->Text.ToDouble();
		HWEngine->Speed[YMotorName] = edtLinSpeedFix->Text.ToDouble();
	}


}
//---------------------------------------------------------------------------

void TfmHeadObject::SetCameraSpeed()
{
	int nPos, nDiv, nMod;
	double dDiv;

    String Category = "HEAD";
    String Name = "Camera Move";

	nPos = (sldCamera->Max - sldCamera->Position);
	nDiv = nPos / 100;
	dDiv = (nPos % 100) * 0.01;
	dDiv = (nDiv + dDiv);
	if(dDiv <= 0)
	{
		dDiv = 0.01;
	}

//	float AccTime = StrToFloat(SpeedData->Value["HEAD"]["Camera Normal Acc Time"]["Value"]);
//	HWEngine->AccTime[ZCameraName] = AccTime;
	HWEngine->Speed[ZCameraName] = dDiv;
}
//---------------------------------------------------------------------------

void TfmHeadObject::SetProberSpeed()
{
	int nPos, nDiv, nMod;
	double dDiv;

    String Category = "HEAD";
    String Name = "Probe Card Move";

	nPos = (sldProber->Max - sldProber->Position);// / Mag ;
    nDiv = nPos / 100;
    dDiv = (nPos % 100) * 0.01;
    dDiv = (nDiv + dDiv);
    if(dDiv <= 0)
    {
        dDiv = 0.01;
    }

	HWEngine->Speed[ZProberName] = dDiv;
}
//---------------------------------------------------------------------------

void TfmHeadObject::SetPinSpeed()
{
	int nPos, nDiv, nMod;
	double dDiv;

	String Category = "HEAD";
	String Name = "Probe Pin";

	nPos = (sldPin->Max - sldPin->Position);// / Mag ;
	nDiv = nPos / 100;
	dDiv = (nPos % 100) * 0.01;
	dDiv = (nDiv + dDiv);
	if(dDiv <= 0)
	{
		dDiv = 0.01;
	}

	HWEngine->Speed[TipMotorName] = dDiv;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::sbtnCmrInitClick(TObject *Sender)
{
	JobDataList->Variable["MotorInit"]["MotorName"] =  ZCameraName;
	JobDataList->Start("MotorInit");
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::sbtnProberHomeClick(TObject *Sender)
{
	JobDataList->Variable["MotorInit"]["MotorName"] = ZProberName;
	JobDataList->Start("MotorInit");
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::btnContactReadyClick(TObject *Sender)
{
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Start(ReadyName);
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::sbtnTipInitClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to excute initialize pin push/pull motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	JobDataList->Variable["MotorInit"]["MotorName"] = TipMotorName;
	JobDataList->Start("MotorInit");
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::sbtnCmrDownClick(TObject *Sender)
{
	HWEngine->Move[ZCameraName] = HWEngine->ReadLP[ZCameraName] + CSpinEdit1->Value;
}
//---------------------------------------------------------------------------

void __fastcall TfmHeadObject::sbtnCmrUpClick(TObject *Sender)
{
	HWEngine->Move[ZCameraName] = HWEngine->ReadLP[ZCameraName] - CSpinEdit1->Value;
}
//---------------------------------------------------------------------------


void __fastcall TfmHeadObject::sbtnCopyRelativeClick(TObject *Sender)
{
	edtRvMoveX->Text = edtXDistance->Text;
	edtRvMoveY->Text = edtYDistance->Text;
}
//---------------------------------------------------------------------------


void __fastcall TfmHeadObject::SpeedButton1Click(TObject *Sender)
{
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Start(TipAvoidName);
}
//---------------------------------------------------------------------------


