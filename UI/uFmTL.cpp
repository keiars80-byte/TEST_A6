//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFmTL.h"

#include "uTLComm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfmTL *fmTL;
//---------------------------------------------------------------------------
__fastcall TfmTL::TfmTL(TComponent* Owner)
	: TFrame(Owner)
{
}
//---------------------------------------------------------------------------

void TfmTL::Init(int num)
{
	tmrView->Enabled = false;
	Index = num-1;

	TLCOMM[Index]->Set_Value("GET_MODE" 		,"" ,pHigh);
	TLCOMM[Index]->Set_Value("GET_BIT"  		,"" ,pHigh);
	TLCOMM[Index]->Set_Value("GET_ADC_READ_IVL" ,"" ,pHigh);
	TLCOMM[Index]->Set_Value("GET_POWER"        ,"" ,pHigh);
	TLCOMM[Index]->Set_Value("GET_SAFTY_RANGE"  ,"" ,pHigh);
	TLCOMM[Index]->Set_Value("GET_MAX_POWER"    ,"" ,pHigh);
	TLCOMM[Index]->Set_Value("GET_SAFE_COUNT"   ,"" ,pHigh);
	TLCOMM[Index]->Set_Value("GET_POW_LEVEL"    ,"" ,pHigh);

	String tmpStr = "";
	switch( num )
	{
		case 1 : tmpStr = "[T/L] FL"; break;
		case 2 : tmpStr = "[T/L] FR"; break;
		case 3 : tmpStr = "[T/L] RL"; break;
		case 4 : tmpStr = "[T/L] RR"; break;
	}

	pnlName->Caption	= tmpStr + " Top Light";
	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::tmrViewTimer(TObject *Sender)
{
	tmrView->Enabled = false;

	String mode = TLCOMM[Index]->Get_Value("MODE");

	pnlMode->Caption = mode;

	pnlSensor->Caption    = TLCOMM[Index]->Get_Value("SENSOR");
	pnlPower->Caption     = TLCOMM[Index]->Get_Value("POWER");
	pnlBit->Caption	      = TLCOMM[Index]->Get_Value("BIT");
	pnlRange->Caption     = TLCOMM[Index]->Get_Value("SAFTY_RANGE");
	pnlIVL->Caption	      = TLCOMM[Index]->Get_Value("ADC_READ_IVL");
	pnlMax->Caption       = TLCOMM[Index]->Get_Value("MAX_POWER");
	pnlSafeCount->Caption = TLCOMM[Index]->Get_Value("SAFE_COUNT");
	pnlPowLevel->Caption  = TLCOMM[Index]->Get_Value("POW_LEVEL");

	if( TLCOMM[Index]->Get_Value("SAFTY_BIT") == "1" ) pnlSensor->Font->Color = clLime;
	else pnlSensor->Font->Color = clYellow;

	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::Button1Click(TObject *Sender)
{
	TLCOMM[Index]->Set_Value("SET_MODE",edtMode->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::Button2Click(TObject *Sender)
{
	TLCOMM[Index]->Set_Value("SET_TARGET_SENSOR",edtSensor->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::Button3Click(TObject *Sender)
{
	TLCOMM[Index]->Set_Value("SET_POWER",edtPower->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::Button4Click(TObject *Sender)
{
	TLCOMM[Index]->Set_Value("SET_BIT",edtBit->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::Button5Click(TObject *Sender)
{
	TLCOMM[Index]->Set_Value("SET_SAFTY_RANGE",edtRange->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::Button6Click(TObject *Sender)
{
	TLCOMM[Index]->Set_Value("SET_ADC_READ_IVL",edtIVL->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::Button7Click(TObject *Sender)
{
	TLCOMM[Index]->Set_Value("SET_MAX_POWER",edtMax->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::Button8Click(TObject *Sender)
{
	TLCOMM[Index]->Set_Value("SET_SAFE_COUNT",edtsafeCount->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmTL::Button9Click(TObject *Sender)
{
	TLCOMM[Index]->Set_Value("SET_POW_LEVEL",edtPowlevel->Text,pHigh);
}
//---------------------------------------------------------------------------

