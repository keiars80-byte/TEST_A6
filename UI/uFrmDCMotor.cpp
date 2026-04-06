//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop


#include "uFrmDCMotor.h"

#include "uHWEngineObject.h"

#include "uJobDataList.h"
#include "uLogCommon.h"
#include "uXMLPosData.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "uFramePinMotor"
#pragma link "uFramePinMotor"
#pragma resource "*.dfm"

TFrmDCMotor *FrmDCMotor;
TIniFile *IniFile;
//---------------------------------------------------------------------------
__fastcall TFrmDCMotor::TFrmDCMotor(TComponent* Owner)
	: TForm(Owner)
{
	if( DCMCTRL == NULL ) DCMCTRL = new TDCMCTRL;

	DCMCTRL->SelectPin = PIN_FRONT_LEFT;

	DCMCTRL->PinLight = PIN_NONE;

	PinDetectIniRead();

	// Kevin 2015.09.07 : Pin Auto Adjust
	SelectHead();
	PinAdjustIniRead();
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::FormShow(TObject *Sender)
{
	InitializeUI();

	tmrdpy->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrdpy->Enabled = false;
	
	Action = caFree;
	FrmDCMotor = NULL;
}
//---------------------------------------------------------------------------

void TFrmDCMotor::InitializeUI()
{
	int nMax,nPos;
	nMax = tbarPDSpeed->Max;
	nPos = DCMCTRL->s_PIN_DETECT.Speed_VeryLow;
	nPos = nMax - nPos;

	tbarPDSpeed->Position = nPos;
	pnlPDSpeed->Caption =  DCMCTRL->s_PIN_DETECT.Speed_VeryLow;
	pgctrlPinDetect->ActivePageIndex = 0;

	fmPinMotorFL->SetMotorName("FRONT_LEFT_PUSHPULL");
	fmPinMotorRL->SetMotorName("REAR_LEFT_PUSHPULL");
	fmPinMotorFR->SetMotorName("FRONT_RIGHT_PUSHPULL");
	fmPinMotorRR->SetMotorName("REAR_RIGHT_PUSHPULL");

	cboxLRA_Time->Clear();
	for( int i = 1; i < 10; i++ )
	{
		float j = i * 0.5;
		String Time = FloatToStr(j);
		cboxLRA_Time->Items->Add(Time);
	}
	cboxLRA_Time->ItemIndex = 0;

	cboxLRA_Intensity->Clear();
	for( int i = 1; i < 100; i++ )
	{
		String Intensity = IntToStr(i);
		cboxLRA_Intensity->Items->Add(Intensity);
	}
	cboxLRA_Intensity->ItemIndex = 0;

	if( PosData->Value["ETC"]["PIN ADJUST Used"]["Value"] == "TRUE" )
	{
		tabPinAdjust->TabVisible = true;
	}
	else
	{
    	tabPinAdjust->TabVisible = false;
    }
}
//----------------------------------------------------------------------------

void __fastcall TFrmDCMotor::tbarPDSpeedChange(TObject *Sender)
{
//var
    int nPos, nMax;
//end
    nMax = tbarPDSpeed->Max;
    nPos = tbarPDSpeed->Position;
	nPos = nMax - nPos;
	pnlPDSpeed->Caption = IntToStr(nPos);
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::sbtnSaveClick(TObject *Sender)
{
//var
	int idx;
	String sData;
//end;
	DCMCTRL->s_PIN_DETECT.Speed_VeryLow      =   StrToIntDef(pnlVeryLowValue->Caption, 0);
    DCMCTRL->s_PIN_DETECT.Speed_Low          =   StrToIntDef(pnlLowValue->Caption    , 0);
    DCMCTRL->s_PIN_DETECT.Speed_Mid          =   StrToIntDef(pnlMidValue->Caption    , 0);
    DCMCTRL->s_PIN_DETECT.Speed_High         = StrToIntDef(pnlHighValue->Caption     , 0);

	idx = cboxFLXP->ItemIndex;
	switch(idx)
	{
		case 0:
			DCMCTRL->s_PIN_DETECT.FL_XP_Direct = "+";
			DCMCTRL->s_PIN_DETECT.FL_XN_Direct = "-";
			break;

		case 1:
			DCMCTRL->s_PIN_DETECT.FL_XP_Direct = "-";
			DCMCTRL->s_PIN_DETECT.FL_XN_Direct = "+";
			break;
    }

    idx = cboxFLYP->ItemIndex;
	switch(idx)
	{
		case 0:
			DCMCTRL->s_PIN_DETECT.FL_YP_Direct = "+";
			DCMCTRL->s_PIN_DETECT.FL_YN_Direct = "-";
			break;

		case 1:
			DCMCTRL->s_PIN_DETECT.FL_YP_Direct = "-";
			DCMCTRL->s_PIN_DETECT.FL_YN_Direct = "+";
			break;
	}

	idx = cboxFRXP->ItemIndex;
    switch(idx)
    {
        case 0:
            DCMCTRL->s_PIN_DETECT.FR_XP_Direct = "+";
            DCMCTRL->s_PIN_DETECT.FR_XN_Direct = "-";
            break;

        case 1:
            DCMCTRL->s_PIN_DETECT.FR_XP_Direct = "-";
            DCMCTRL->s_PIN_DETECT.FR_XN_Direct = "+";
            break;
    }

    idx = cboxFRYP->ItemIndex;
    switch(idx)
    {
        case 0:
            DCMCTRL->s_PIN_DETECT.FR_YP_Direct = "+";
            DCMCTRL->s_PIN_DETECT.FR_YN_Direct = "-";
            break;

        case 1:
            DCMCTRL->s_PIN_DETECT.FR_YP_Direct = "-";
            DCMCTRL->s_PIN_DETECT.FR_YN_Direct = "+";
            break;
    }

	idx = cboxRLXP->ItemIndex;
	switch(idx)
	{
		case 0:
			DCMCTRL->s_PIN_DETECT.RL_XP_Direct = "+";
            DCMCTRL->s_PIN_DETECT.RL_XN_Direct = "-";
			break;

		case 1:
			DCMCTRL->s_PIN_DETECT.RL_XP_Direct = "-";
			DCMCTRL->s_PIN_DETECT.RL_XN_Direct = "+";
			break;
	}

	idx = cboxRLYP->ItemIndex;
	switch(idx)
	{
		case 0:
			DCMCTRL->s_PIN_DETECT.RL_YP_Direct = "+";
			DCMCTRL->s_PIN_DETECT.RL_YN_Direct = "-";
			break;

		case 1:
			DCMCTRL->s_PIN_DETECT.RL_YP_Direct = "-";
			DCMCTRL->s_PIN_DETECT.RL_YN_Direct = "+";
			break;
	}

	idx = cboxRRXP->ItemIndex;
    switch(idx)
    {
        case 0:
            DCMCTRL->s_PIN_DETECT.RR_XP_Direct = "+";
            DCMCTRL->s_PIN_DETECT.RR_XN_Direct = "-";
            break;

        case 1:
            DCMCTRL->s_PIN_DETECT.RR_XP_Direct = "-";
            DCMCTRL->s_PIN_DETECT.RR_XN_Direct = "+";
            break;
    }

    idx = cboxRRYP->ItemIndex;
    switch(idx)
    {
        case 0:
            DCMCTRL->s_PIN_DETECT.RR_YP_Direct = "+";
            DCMCTRL->s_PIN_DETECT.RR_YN_Direct = "-";
            break;

        case 1:
            DCMCTRL->s_PIN_DETECT.RR_YP_Direct = "-";
            DCMCTRL->s_PIN_DETECT.RR_YN_Direct = "+";
            break;
    }

    sData = cboxFLNO->Items->Strings[cboxFLNO->ItemIndex];
    DCMCTRL->s_PIN_DETECT.FL_NO = sData;

	sData = cboxFRNO->Items->Strings[cboxFRNO->ItemIndex];
    DCMCTRL->s_PIN_DETECT.FR_NO = sData;

	sData = cboxRLNO->Items->Strings[cboxRLNO->ItemIndex];
	DCMCTRL->s_PIN_DETECT.RL_NO = sData;

	sData = cboxRRNO->Items->Strings[cboxRRNO->ItemIndex];
	DCMCTRL->s_PIN_DETECT.RR_NO = sData;
	DCMCTRL->PinDetectWrite();
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::sbtnLoadClick(TObject *Sender)
{
	PinDetectIniRead();	
}
//---------------------------------------------------------------------------

void TFrmDCMotor::PinDetectIniRead()
{
//var
    String sData;
//end;
	DCMCTRL->PinDetectRead();
    tbarVeryLow->Position = DCMCTRL->s_PIN_DETECT.Speed_VeryLow;
	tbarLow->Position     = DCMCTRL->s_PIN_DETECT.Speed_Low;
	tbarMid->Position     = DCMCTRL->s_PIN_DETECT.Speed_Mid;
	tbarHigh->Position    = DCMCTRL->s_PIN_DETECT.Speed_High;

	sData = DCMCTRL->s_PIN_DETECT.FL_XP_Direct;
	if(sData == "+")	cboxFLXP->ItemIndex = 0;
	else				cboxFLXP->ItemIndex = 1;
	sData = DCMCTRL->s_PIN_DETECT.FL_YP_Direct;
	if(sData == "+")	cboxFLYP->ItemIndex = 0;
	else				cboxFLYP->ItemIndex = 1;

	sData = DCMCTRL->s_PIN_DETECT.FR_XP_Direct;
	if(sData == "+")	cboxFRXP->ItemIndex = 0;
	else				cboxFRXP->ItemIndex = 1;
	sData = DCMCTRL->s_PIN_DETECT.FR_YP_Direct;
	if(sData == "+")	cboxFRYP->ItemIndex = 0;
	else				cboxFRYP->ItemIndex = 1;

	sData = DCMCTRL->s_PIN_DETECT.RL_XP_Direct;
	if(sData == "+")	cboxRLXP->ItemIndex = 0;
	else				cboxRLXP->ItemIndex = 1;
	sData = DCMCTRL->s_PIN_DETECT.RL_YP_Direct;
	if(sData == "+")	cboxRLYP->ItemIndex = 0;
	else				cboxRLYP->ItemIndex = 1;

	sData = DCMCTRL->s_PIN_DETECT.RR_XP_Direct;
	if(sData == "+")	cboxRRXP->ItemIndex = 0;
	else				cboxRRXP->ItemIndex = 1;
	sData = DCMCTRL->s_PIN_DETECT.RR_YP_Direct;
	if(sData == "+")	cboxRRYP->ItemIndex = 0;
	else				cboxRRYP->ItemIndex = 1;

	sData = DCMCTRL->s_PIN_DETECT.FL_XP_Direct;
	if(sData == "+")	cboxFLXP->ItemIndex = 0;
	else				cboxFLXP->ItemIndex = 1;
	sData = DCMCTRL->s_PIN_DETECT.FL_YP_Direct;
	if(sData == "+")	cboxFLYP->ItemIndex = 0;
	else				cboxFLYP->ItemIndex = 1;

	sData = DCMCTRL->s_PIN_DETECT.FR_XP_Direct;
	if(sData == "+")	cboxFRXP->ItemIndex = 0;
	else				cboxFRXP->ItemIndex = 1;
	sData = DCMCTRL->s_PIN_DETECT.FR_YP_Direct;
	if(sData == "+")	cboxFRYP->ItemIndex = 0;
	else				cboxFRYP->ItemIndex = 1;

	sData = DCMCTRL->s_PIN_DETECT.RL_XP_Direct;
	if(sData == "+")	cboxRLXP->ItemIndex = 0;
	else				cboxRLXP->ItemIndex = 1;
	sData = DCMCTRL->s_PIN_DETECT.RL_YP_Direct;
	if(sData == "+")	cboxRLYP->ItemIndex = 0;
	else				cboxRLYP->ItemIndex = 1;

	sData = DCMCTRL->s_PIN_DETECT.RR_XP_Direct;
	if(sData == "+")	cboxRRXP->ItemIndex = 0;
	else				cboxRRXP->ItemIndex = 1;
	sData = DCMCTRL->s_PIN_DETECT.RR_YP_Direct;
	if(sData == "+")	cboxRRYP->ItemIndex = 0;
	else				cboxRRYP->ItemIndex = 1;

    for(int i = 0; i <= cboxFLNO->Items->Count - 1; i++)
    {
        sData = cboxFLNO->Items->Strings[i];
        if(sData == DCMCTRL->s_PIN_DETECT.FL_NO)
        {
            cboxFLNO->ItemIndex = i;
            break;
        }
    }
	for(int i = 0; i <= cboxFRNO->Items->Count - 1; i++)
    {
        sData = cboxFRNO->Items->Strings[i];
        if(sData == DCMCTRL->s_PIN_DETECT.FR_NO)
        {
            cboxFRNO->ItemIndex = i;
            break;
        }
    }
    for(int i = 0; i <= cboxRLNO->Items->Count - 1; i++)
    {
        sData = cboxRLNO->Items->Strings[i];
        if(sData == DCMCTRL->s_PIN_DETECT.RL_NO)
        {
            cboxRLNO->ItemIndex = i;
            break;
        }
	}
	for(int i = 0; i <= cboxRRNO->Items->Count - 1; i++)
    {
        sData = cboxRRNO->Items->Strings[i];
        if(sData == DCMCTRL->s_PIN_DETECT.RR_NO)
        {
            cboxRRNO->ItemIndex = i;
            break;
		}
    }

}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::sbtnCloseClick(TObject *Sender)
{
	Close();	
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::rgpPinSelectClick(TObject *Sender)
{
//var
    int idx;
//end
    idx = rgpPinSelect->ItemIndex;
    switch(idx)
    {
		case 0:
			DCMCTRL->SelectPin = PIN_FRONT_LEFT;
			sbtnYN->Enabled         = false;
			sbtnXNYN->Enabled       = false;
			sbtnXPYN->Enabled       = false;
			sbtnYP->Enabled         = false;
			sbtnXNYP->Enabled       = false;
			sbtnXPYP->Enabled       = false;
			break;

		case 1:
			DCMCTRL->SelectPin = PIN_FRONT_RIGHT;
			sbtnYN->Enabled         = false;
			sbtnXNYN->Enabled       = false;
			sbtnXPYN->Enabled       = false;
			sbtnYP->Enabled         = false;
			sbtnXNYP->Enabled       = false;
			sbtnXPYP->Enabled       = false;
            break;

		case 2:
			DCMCTRL->SelectPin = PIN_REAR_LEFT;
			sbtnYN->Enabled         = false;
			sbtnXNYN->Enabled       = false;
			sbtnXPYN->Enabled       = false;
			sbtnYP->Enabled         = false;
			sbtnXNYP->Enabled       = false;
			sbtnXPYP->Enabled       = false;
			break;

		case 3:
			DCMCTRL->SelectPin = PIN_REAR_RIGHT;
			sbtnYN->Enabled         = false;
			sbtnXNYN->Enabled       = false;
			sbtnXPYN->Enabled       = false;
			sbtnYP->Enabled         = false;
			sbtnXNYP->Enabled       = false;
			sbtnXPYP->Enabled       = false;
            break;
    }	
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::sbtnXYSpeedClick(TObject *Sender)
{
	int nPos;
	DCMCTRL->PinDetectRead();
    if(sbtnXYSpeed->Caption == "V")
	{
		sbtnXYSpeed->Caption = "L";
		sbtntiltSpeed->Caption = "L";
		nPos = DCMCTRL->s_PIN_DETECT.Speed_Low;
		tbarPDSpeed->Position = tbarPDSpeed->Max - nPos;

	}
	else if(sbtnXYSpeed->Caption == "L")
	{
		sbtnXYSpeed->Caption = "M";
		sbtntiltSpeed->Caption = "M";
		nPos = DCMCTRL->s_PIN_DETECT.Speed_Mid;
        tbarPDSpeed->Position = tbarPDSpeed->Max - nPos;

    }
    else if(sbtnXYSpeed->Caption == "M")
    {
		sbtnXYSpeed->Caption = "H";
		sbtntiltSpeed->Caption = "H";
		nPos = DCMCTRL->s_PIN_DETECT.Speed_High;
		tbarPDSpeed->Position = tbarPDSpeed->Max - nPos;

	}
	else if(sbtnXYSpeed->Caption == "H")
	{
		sbtnXYSpeed->Caption = "V";
		sbtntiltSpeed->Caption = "V";
        nPos = DCMCTRL->s_PIN_DETECT.Speed_VeryLow;
        tbarPDSpeed->Position = tbarPDSpeed->Max - nPos;
    }
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::sbtnXNYNMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	DCMCTRL->Stop = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::sbtnXNYNMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	PinJogMove(Sender);
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::tbarVeryLowChange(TObject *Sender)
{
    //var
    TTrackBar *tmp;
    String sName;
    int nPos, nTag;
    tmp     = dynamic_cast <TTrackBar *> (Sender);
    //sName = tmp->Name;
    nTag = tmp->Tag;

    switch(nTag)
    {
        case 1://VeryLow
            nPos = tbarVeryLow->Position;
            pnlVeryLowValue->Caption = IntToStr(nPos);
            break;
        case 2://Low
            nPos = tbarLow->Position;
            pnlLowValue->Caption = IntToStr(nPos);
            break;
        case 3://Mid
            nPos = tbarMid->Position;
            pnlMidValue->Caption = IntToStr(nPos);
            break;
        case 4://High
            nPos = tbarHigh->Position;
            pnlHighValue->Caption = IntToStr(nPos);
            break;
    }	
}
//---------------------------------------------------------------------------

void TFrmDCMotor::PinJogMove(TObject* Sender)
{
	TButton* btn = (TButton*)Sender;
	int idx = rgpPinSelect->ItemIndex;
    int nMax,nPos;	
	E_PIN_AXIS axis = PIN_NONE;

	if     ( idx == 0 ) axis = PIN_FRONT_LEFT;
	else if( idx == 1 ) axis = PIN_FRONT_RIGHT;
	else if( idx == 2 ) axis = PIN_REAR_LEFT;
	else if( idx == 3 ) axis = PIN_REAR_RIGHT;

	nMax = tbarPDSpeed->Max;
	nPos = tbarPDSpeed->Position;
	nPos = nMax - nPos;

	DCMCTRL->Speed = nPos;

	switch( btn->Tag )
	{   
		case 1 :
			DCMCTRL->Move[axis] = "XN";
		break;

		case 2 :
			DCMCTRL->Move[axis] = "XNYP";
		break;

		case 3 :
			DCMCTRL->Move[axis] = "YP";
		break;

		case 4 :
			DCMCTRL->Move[axis] = "XPYP";
		break;

		case 5 :
			DCMCTRL->Move[axis] = "XP";
		break;

		case 6 :
			DCMCTRL->Move[axis] = "XPYN";
		break;

		case 7 :
			DCMCTRL->Move[axis] = "YN";
		break;

		case 8 :
			DCMCTRL->Move[axis] = "XNYN";
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::tmrdpyTimer(TObject *Sender)
{
	tmrdpy->Enabled = false;

	bool chk, chk1, chk2, chk3, chk4, chk5, chk6;

	chk1 = HWEngine->EdgeGet("FRONT_LEFT_PROBER",3) 	;
	chk2 = HWEngine->EdgeGet("FRONT_RIGHT_PROBER",3) 	;
	chk3 = HWEngine->EdgeGet("REAR_LEFT_PROBER",3) 		;
	chk4 = HWEngine->EdgeGet("REAR_RIGHT_PROBER",3) 	;

	chk = chk1 | chk2 | chk3 | chk4;
	if(chk)
	{
		pnlPinDetectCtrl->Enabled = false;//contact
		pnlPinDetectCtrl->Color = clRed;
	}
	else
	{
		pnlPinDetectCtrl->Enabled = true;//not contact
		pnlPinDetectCtrl->Color = TColor(0x00EFD3C6);
	}

	fmPinMotorFL->ViewPos();
	fmPinMotorFL->LimitCheck();
	fmPinMotorRL->ViewPos();
	fmPinMotorRL->LimitCheck();
	fmPinMotorFR->ViewPos();
	fmPinMotorFR->LimitCheck();
	fmPinMotorRR->ViewPos();
	fmPinMotorRR->LimitCheck();


	// Kevin 2015.09.07 : Pin Auto Adjust
	// Pin Light가 한번에 한Head만 동작 가능하기 때문에 하나라도 동작 중이면 관련 조작 모두 Disable
	if( JobDataList->GetState("FLSetPinAdjust") == jbsRun ||
		JobDataList->GetState("FRSetPinAdjust") == jbsRun ||
		JobDataList->GetState("RLSetPinAdjust") == jbsRun ||
		JobDataList->GetState("RRSetPinAdjust") == jbsRun ||
		JobDataList->GetState("FLPinAdjust")    == jbsRun ||
		JobDataList->GetState("FRPinAdjust")    == jbsRun ||
		JobDataList->GetState("RLPinAdjust")    == jbsRun ||
		JobDataList->GetState("RRPinAdjust")    == jbsRun )
	{
		sbtnMoveCameraReady->Enabled = false;
		sbtnMoveProbeReady->Enabled  = false;
		sbtnPinLightOn->Enabled      = false;
		sbtnPinLightOff->Enabled     = false;
		sbtnSetDefaultPos->Enabled   = false;
		sbtnStartAutoAdjust->Enabled = false;
	}
	else
	{
		sbtnMoveCameraReady->Enabled = true;
		sbtnMoveProbeReady->Enabled  = true;
		sbtnPinLightOn->Enabled      = true;
		sbtnPinLightOff->Enabled     = true;
		sbtnSetDefaultPos->Enabled   = true;
		sbtnStartAutoAdjust->Enabled = true;
	}

	tmrdpy->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::Button1Click(TObject *Sender)
{
	int time      = cboxLRA_Time->ItemIndex + 1;
	int intensity = cboxLRA_Intensity->ItemIndex + 1;

	JobDataList->Variable["FLPinLRA"]["Time"] = time;
	JobDataList->Variable["FLPinLRA"]["Intensity"] = intensity;
	JobDataList->Start("FLPinLRA");
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::Button2Click(TObject *Sender)
{
	int time      = cboxLRA_Time->ItemIndex + 1;
	int intensity = cboxLRA_Intensity->ItemIndex + 1;

	JobDataList->Variable["FRPinLRA"]["Time"] = time;
	JobDataList->Variable["FRPinLRA"]["Intensity"] = intensity;
	JobDataList->Start("FRPinLRA");
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::Button3Click(TObject *Sender)
{
	int time      = cboxLRA_Time->ItemIndex + 1;
	int intensity = cboxLRA_Intensity->ItemIndex + 1;

	JobDataList->Variable["RLPinLRA"]["Time"] = time;
	JobDataList->Variable["RLPinLRA"]["Intensity"] = intensity;
	JobDataList->Start("RLPinLRA");
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::Button4Click(TObject *Sender)
{
	int time      = cboxLRA_Time->ItemIndex + 1;
	int intensity = cboxLRA_Intensity->ItemIndex + 1;

	JobDataList->Variable["RRPinLRA"]["Time"] = time;
	JobDataList->Variable["RRPinLRA"]["Intensity"] = intensity;
	JobDataList->Start("RRPinLRA");
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void TFrmDCMotor::SelectHead()
{
	switch( rgrpPinAdjustHead->ItemIndex )
	{
		case 0: mSelectHead = PIN_FRONT_LEFT;   break;
		case 1: mSelectHead = PIN_FRONT_RIGHT;  break;
		case 2: mSelectHead = PIN_REAR_LEFT;    break;
		case 3: mSelectHead = PIN_REAR_RIGHT;   break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::rgrpPinAdjustHeadClick(TObject *Sender)
{
	SelectHead();
	PinAdjustIniRead();
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnSetDefaultPosClick(TObject *Sender)
{
	String sData = "Do you want to execute Pin Position enrollment?";
	int ret = MessageDlg(sData, mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	LogUI->AddLog("Click Set Default Position for Pin Adjust - " + IntToStr(mSelectHead));

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   : JobDataList->Start("FLSetPinAdjust"); break;
		case PIN_FRONT_RIGHT  : JobDataList->Start("FRSetPinAdjust"); break;
		case PIN_REAR_LEFT    : JobDataList->Start("RLSetPinAdjust"); break;
		case PIN_REAR_RIGHT   : JobDataList->Start("RRSetPinAdjust"); break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnPinLightOnClick(TObject *Sender)
{
	LogUI->AddLog("Click Pin Light On - " + IntToStr(mSelectHead));
	DCMCTRL->PinLight = mSelectHead;

	int Value = edtIlluminatorValue->Text.ToIntDef(0);

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   :
			JobDataList->Variable["FLIlluminator"]["VALUE"] = Value;
			JobDataList->Start("FLIlluminator");
		break;

		case PIN_FRONT_RIGHT  :
			JobDataList->Variable["FRIlluminator"]["VALUE"] = Value;
			JobDataList->Start("FRIlluminator");
		break;

		case PIN_REAR_LEFT    :
			JobDataList->Variable["RLIlluminator"]["VALUE"] = Value;
			JobDataList->Start("RLIlluminator");
		break;

		case PIN_REAR_RIGHT   :
			JobDataList->Variable["RRIlluminator"]["VALUE"] = Value;
			JobDataList->Start("RRIlluminator");
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnPinLightOffClick(TObject *Sender)
{
	LogUI->AddLog("Click Pin Light Off");

	DCMCTRL->PinLight = PIN_NONE;

	int Value = 0;

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   :
			Value = StrToIntDef(PosData->Value["FRONT_LEFT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable["FLIlluminator"]["VALUE"] = Value;
			JobDataList->Start("FLIlluminator");
		break;

		case PIN_FRONT_RIGHT  :
			Value = StrToIntDef(PosData->Value["FRONT_RIGHT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable["FRIlluminator"]["VALUE"] = Value;
			JobDataList->Start("FRIlluminator");
		break;

		case PIN_REAR_LEFT    :
			Value = StrToIntDef(PosData->Value["REAR_LEFT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable["RLIlluminator"]["VALUE"] = Value;
			JobDataList->Start("RLIlluminator");
		break;

		case PIN_REAR_RIGHT   :
			Value = StrToIntDef(PosData->Value["REAR_RIGHT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable["RRIlluminator"]["VALUE"] = Value;
			JobDataList->Start("RRIlluminator");
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnStartAutoAdjustClick(TObject *Sender)
{
	String sData = "Do you want to execute Pin Auto Adjustment?";
	int ret = MessageDlg(sData, mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	LogUI->AddLog("Click Start Auto Pin Adjust - " + IntToStr(mSelectHead));

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   : JobDataList->Start("FLPinAdjust"); break;
		case PIN_FRONT_RIGHT  : JobDataList->Start("FRPinAdjust"); break;
		case PIN_REAR_LEFT    : JobDataList->Start("RLPinAdjust"); break;
		case PIN_REAR_RIGHT   : JobDataList->Start("RRPinAdjust"); break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void TFrmDCMotor::PinAdjustIniRead()
{
	String sSection = "";

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   : sSection = "FrontLeft";   break;
		case PIN_FRONT_RIGHT  : sSection = "FrontRight";  break;
		case PIN_REAR_LEFT    : sSection = "RearLeft";    break;
		case PIN_REAR_RIGHT   : sSection = "RearRight";   break;
	}

	edtCameraReady->Text       = DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"];
	edtFocusStep->Text         = DCMCTRL->DataPinAdjust->Value[sSection]["FocusStep"];
	edtProbeReady->Text        = DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"];
	edtIlluminatorValue->Text  = DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"];
	chkFocusEnabled->Checked   = DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"];
	edtSearchFailRetry->Text   = DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"];
	edtVisionRecipe->Text      = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];

	edtSearchRangeStartX->Text = DCMCTRL->DataPinAdjust->Value[sSection]["SearchStartX"];
	edtSearchRangeEndX->Text   = DCMCTRL->DataPinAdjust->Value[sSection]["SearchEndX"];
	edtSearchRangeStartY->Text = DCMCTRL->DataPinAdjust->Value[sSection]["SearchStartY"];
	edtSearchRangeEndY->Text   = DCMCTRL->DataPinAdjust->Value[sSection]["SearchEndY"];

	edtModelRangeStartX->Text  = DCMCTRL->DataPinAdjust->Value[sSection]["ModelStartX"];
	edtModelRangeEndX->Text    = DCMCTRL->DataPinAdjust->Value[sSection]["ModelEndX"];
	edtModelRangeStartY->Text  = DCMCTRL->DataPinAdjust->Value[sSection]["ModelStartY"];
	edtModelRangeEndY->Text    = DCMCTRL->DataPinAdjust->Value[sSection]["ModelEndY"];
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void TFrmDCMotor::PinAdjustIniWrite()
{
	String sSection = "";

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   : sSection = "FrontLeft";   break;
		case PIN_FRONT_RIGHT  : sSection = "FrontRight";  break;
		case PIN_REAR_LEFT    : sSection = "RearLeft";    break;
		case PIN_REAR_RIGHT   : sSection = "RearRight";   break;
	}

	DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"] = StrToFloatDef(edtCameraReady->Text,0.0);
	DCMCTRL->DataPinAdjust->Value[sSection]["FocusStep"] = StrToIntDef(edtFocusStep->Text,0.0);

	DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"] = StrToFloatDef(edtProbeReady->Text,0.0);
	DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"] = StrToIntDef(edtIlluminatorValue->Text,0);

	if( chkFocusEnabled->Checked ) DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] = 1;
	else                           DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] = 0;

	DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] = StrToIntDef(edtSearchFailRetry->Text,0);
	DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"] = edtVisionRecipe->Text;


	DCMCTRL->DataPinAdjust->Value[sSection]["SearchStartX"] = edtSearchRangeStartX->Text.ToIntDef(0);
	DCMCTRL->DataPinAdjust->Value[sSection]["SearchEndX"] = edtSearchRangeEndX->Text.ToIntDef(0);
	DCMCTRL->DataPinAdjust->Value[sSection]["SearchStartY"] = edtSearchRangeStartY->Text.ToIntDef(0);
	DCMCTRL->DataPinAdjust->Value[sSection]["SearchEndY"] = edtSearchRangeEndY->Text.ToIntDef(0);

	DCMCTRL->DataPinAdjust->Value[sSection]["ModelStartX"] = edtModelRangeStartX->Text.ToIntDef(0);
	DCMCTRL->DataPinAdjust->Value[sSection]["ModelEndX"] = edtModelRangeEndX->Text.ToIntDef(0);
	DCMCTRL->DataPinAdjust->Value[sSection]["ModelStartY"] = edtModelRangeStartY->Text.ToIntDef(0);
	DCMCTRL->DataPinAdjust->Value[sSection]["ModelEndY"] = edtModelRangeEndY->Text.ToIntDef(0);
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnPinAdjustSaveClick(TObject *Sender)
{
	LogUI->AddLog("Click Pin Adjust Save - " + IntToStr(mSelectHead));
	PinAdjustIniWrite();
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnPinAdjustLoadClick(TObject *Sender)
{
	LogUI->AddLog("Click Pin Adjust Load - " + IntToStr(mSelectHead));
	PinAdjustIniRead();
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnSetCameraReadyClick(TObject *Sender)
{
	LogUI->AddLog("Click Set Camera Ready Position for Pin Adjust - " + IntToStr(mSelectHead));

	String sMotorName = "";

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   : sMotorName = "FRONT_LEFT_CAMERA";   break;
		case PIN_FRONT_RIGHT  : sMotorName = "FRONT_RIGHT_CAMERA";  break;
		case PIN_REAR_LEFT    : sMotorName = "REAR_LEFT_CAMERA";    break;
		case PIN_REAR_RIGHT   : sMotorName = "REAR_RIGHT_CAMERA";   break;
	}

	edtCameraReady->Text = FormatFloat("0.0",HWEngine->ReadLP[sMotorName]);
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnSetProbeReadyClick(TObject *Sender)
{
	LogUI->AddLog("Click Set Probe Ready Position for Pin Adjust - " + IntToStr(mSelectHead));

	String sMotorName = "";

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   : sMotorName = "FRONT_LEFT_PROBER";   break;
		case PIN_FRONT_RIGHT  : sMotorName = "FRONT_RIGHT_PROBER";  break;
		case PIN_REAR_LEFT    : sMotorName = "REAR_LEFT_PROBER";    break;
		case PIN_REAR_RIGHT   : sMotorName = "REAR_RIGHT_PROBER";   break;
	}

	edtProbeReady->Text = FormatFloat("0.0",HWEngine->ReadLP[sMotorName]);
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnMoveCameraReadyClick(TObject *Sender)
{
	LogUI->AddLog("Click Move Camera Ready Position for Pin Adjust - Head " + IntToStr(mSelectHead) + " : " + edtCameraReady->Text);

	String sMotorName = "";

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   : sMotorName = "FRONT_LEFT_CAMERA";   break;
		case PIN_FRONT_RIGHT  : sMotorName = "FRONT_RIGHT_CAMERA";  break;
		case PIN_REAR_LEFT    : sMotorName = "REAR_LEFT_CAMERA";    break;
		case PIN_REAR_RIGHT   : sMotorName = "REAR_RIGHT_CAMERA";   break;
	}

	HWEngine->Move[sMotorName] = StrToFloatDef(edtCameraReady->Text,0);
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnMoveProbeReadyClick(TObject *Sender)
{
	LogUI->AddLog("Click Move Camera Ready Position for Pin Adjust - Head " + IntToStr(mSelectHead) + " : " + edtProbeReady->Text);

	String sMotorName = "";

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   : sMotorName = "FRONT_LEFT_PROBER";   break;
		case PIN_FRONT_RIGHT  : sMotorName = "FRONT_RIGHT_PROBER";  break;
		case PIN_REAR_LEFT    : sMotorName = "REAR_LEFT_PROBER";    break;
		case PIN_REAR_RIGHT   : sMotorName = "REAR_RIGHT_PROBER";   break;
	}

	HWEngine->Move[sMotorName] = StrToFloatDef(edtProbeReady->Text,0);
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall TFrmDCMotor::sbtnPinAdjustStopClick(TObject *Sender)
{
	LogUI->AddLog("Click Pin Adjust Stop");

	JobDataList->Stop("FLSetPinAdjust");
	JobDataList->Stop("FRSetPinAdjust");
	JobDataList->Stop("RLSetPinAdjust");
	JobDataList->Stop("RRSetPinAdjust");

	JobDataList->Stop("FLPinAdjust");
	JobDataList->Stop("FRPinAdjust");
	JobDataList->Stop("RLPinAdjust");
	JobDataList->Stop("RRPinAdjust");

	DCMCTRL->PinLight = PIN_NONE;
	DCMCTRL->Stop = true;

	int Value = 0;

	switch( mSelectHead )
	{
		case PIN_FRONT_LEFT   :
			Value = StrToIntDef(PosData->Value["FRONT_LEFT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable["FLIlluminator"]["VALUE"] = Value;
			JobDataList->Start("FLIlluminator");
		break;

		case PIN_FRONT_RIGHT  :
			Value = StrToIntDef(PosData->Value["FRONT_RIGHT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable["FRIlluminator"]["VALUE"] = Value;
			JobDataList->Start("FRIlluminator");
		break;

		case PIN_REAR_LEFT    :
			Value = StrToIntDef(PosData->Value["REAR_LEFT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable["RLIlluminator"]["VALUE"] = Value;
			JobDataList->Start("RLIlluminator");
		break;

		case PIN_REAR_RIGHT   :
			Value = StrToIntDef(PosData->Value["REAR_RIGHT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable["RRIlluminator"]["VALUE"] = Value;
			JobDataList->Start("RRIlluminator");
		break;
	}

	HWEngine->AllStop();
}
//---------------------------------------------------------------------------

void __fastcall TFrmDCMotor::sbtnStopClick(TObject *Sender)
{
	DCMCTRL->Stop = true;
}
//---------------------------------------------------------------------------


