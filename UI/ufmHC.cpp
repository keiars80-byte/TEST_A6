//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ufmHC.h"

#include "uHWEngineObject.h"
#include "uCommon.h"

#include "uHCSeq.h"
#include "uHCComm.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfmHC *fmHC;
//---------------------------------------------------------------------------
__fastcall TfmHC::TfmHC(TComponent* Owner)
	: TFrame(Owner)
{
	StartTime = Now();
	StartFlag = false;
	pnlRunningTime->Caption = "00:00:00";

	cboxBLGlass->Checked = true;
}
//---------------------------------------------------------------------------

void TfmHC::Init(int num)
{
	Index = num-1;

	switch( Index )
	{
		case FL_HEAD:
			HeadName = "FL";
		break;

		case FR_HEAD:
			HeadName = "FR";
		break;

		case RL_HEAD:
			HeadName = "RL";
		break;

		case RR_HEAD:
			HeadName = "RR";
		break;
	}

	HCCOMM[Index]->Set_Value("PV","", pLow);
	HCCOMM[Index]->Set_Value("SV","",pLow);
	HCCOMM[Index]->Set_Value("RH_MV","",pLow);
	HCCOMM[Index]->Set_Value("ATE","",pHigh);

	pnlName->Caption	= HeadName + " Thermo Stream";

	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfmHC::tmrViewTimer(TObject *Sender)
{
	tmrView->Enabled = false;

	String tmpStr = FormatFloat("0.0", StrToFloatDef(HCCOMM[Index]->Get_Value("PV"),0)/10) + " 'C";
	pnlRealPV->Caption = tmpStr;

	tmpStr     = FormatFloat("0.0", StrToFloatDef(HCSeq[Index]->Process_Temp,0)) + " 'C";
	pnlPV->Caption     = tmpStr;

	tmpStr     = FormatFloat("0.0", StrToFloatDef(HCCOMM[Index]->Get_Value("SV"),0)/10) + " 'C";
	pnlSV->Caption     = tmpStr;

	tmpStr     = FormatFloat("0.0", StrToFloatDef(HCCOMM[Index]->Get_Value("RH_MV"),0)/10) + " %";
	pnlMV->Caption     = tmpStr;

	tmpStr     = FormatFloat("0", StrToFloatDef(HCCOMM[Index]->Get_Value("ATE"),0));
	pnlAT->Caption     = tmpStr;

	String IOName = "";

	IOName = HeadName + "_TS_POWER";
	_IOOnOff ret1 = HWEngine->OnOff[IOName];
	if( ret1 == ioOff )	pnlPW->Color = clBtnFace;
	else				pnlPW->Color = clLime;

	IOName = HeadName + "_HEATING_SOL";
	_IOOnOff ret2 = HWEngine->OnOff[IOName];
	if( ret2 == ioOff ) pnlAir->Color = clBtnFace;
	else				pnlAir->Color = clLime;

	if( StartFlag == true )
	{
		pnlRunningTime->Caption = FormatDateTime("HH:NN:SS", Now() - StartTime);
		if( HCSeq[Index]->SAFTY_CHK == true )
		{
			if( edtTargetTemp->Color != clLime ) edtTargetTemp->Color = clLime;
		}
		else
		{
			if( edtTargetTemp->Color != clWindow ) edtTargetTemp->Color = clWindow;
		}
	}
	else
	{
		if( edtTargetTemp->Color != clWindow ) edtTargetTemp->Color = clWindow;
    }
	
	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfmHC::pnlPWClick(TObject *Sender)
{
	String IOName = HeadName + "_TS_POWER";
	_IOOnOff ret = HWEngine->OnOff[IOName];

	if( ret == ioOn ) ret = ioOff;
	else ret = ioOn;

	HWEngine->OnOff[IOName] = ret;
}
//---------------------------------------------------------------------------

void __fastcall TfmHC::pnlAirClick(TObject *Sender)
{
	String IOName = HeadName + "_HEATING_SOL";
	_IOOnOff ret = HWEngine->OnOff[IOName];

	if( ret == ioOn ) ret = ioOff;
	else ret = ioOn;

	HWEngine->OnOff[IOName] = ret;
}
//---------------------------------------------------------------------------

void __fastcall TfmHC::btnSVClick(TObject *Sender)
{
	float temp = StrToFloatDef(edtSV->Text,0);

	if( HCSeq[Index]->Coil_Min_Temp > temp ||
		HCSeq[Index]->Coil_Max_Temp < temp )
	{
		String tmpStr = "Coil Temperature Range : " + FloatToStr(HCSeq[Index]->Coil_Min_Temp) +
							 " ~ " + FloatToStr(HCSeq[Index]->Coil_Max_Temp);
		MessageDlg(tmpStr, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	temp = temp * 10;

	HCCOMM[Index]->Set_Value("SV",FormatFloat("0",temp),pHigh);
	HCCOMM[Index]->Set_Value("O_TYPE","0",pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmHC::btnATClick(TObject *Sender)
{
	if( HCCOMM[Index]->Get_Value("ATE") == "0" )
	{
		HCCOMM[Index]->Set_Value("ATE","1",pHigh);
	}
	else
	{
		HCCOMM[Index]->Set_Value("ATE","0",pHigh);
    }
}
//---------------------------------------------------------------------------

void __fastcall TfmHC::btnRunStartClick(TObject *Sender)
{
	StartTime = Now();
	StartFlag = true;

	if( cboxBLGlass->Checked == true )
	{
		HCSeq[Index]->HCType = "GLASS";
	}
	else
	{
		HCSeq[Index]->HCType = "STAGE";
	}

	float temp = StrToFloatDef(edtTargetTemp->Text,0);

	if( HCSeq[Index]->Stage_Min_Temp > temp ||
		HCSeq[Index]->Stage_Max_Temp < temp )
	{
		String tmpStr = "Stage Temperature Range : " + FloatToStr(HCSeq[Index]->Stage_Min_Temp) +
							 " ~ " + FloatToStr(HCSeq[Index]->Stage_Max_Temp);
		MessageDlg(tmpStr, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HCSeq[Index]->TargetTemp = temp;
	String tmp = HeadName + "_HCMEA";
	JobDataList->Start(tmp);
}
//---------------------------------------------------------------------------

void __fastcall TfmHC::btnRunStopClick(TObject *Sender)
{
	String tmp = HeadName + "_HCMEASTOP";
	JobDataList->Start(tmp);
	StartFlag = false;
}
//---------------------------------------------------------------------------

