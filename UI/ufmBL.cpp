//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ufmBL.h"

#include "uBLComm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfmBL *fmBL;
//---------------------------------------------------------------------------
__fastcall TfmBL::TfmBL(TComponent* Owner)
	: TFrame(Owner)
{

}
//---------------------------------------------------------------------------

void TfmBL::Init(int num)
{
	tmrView->Enabled = false;
	Index = num-1;

	BLCOMM[Index]->Set_Value("GET_MODE" 		,"" ,pHigh);
	BLCOMM[Index]->Set_Value("GET_BIT"  		,"" ,pHigh);
	BLCOMM[Index]->Set_Value("GET_ADC_READ_IVL" ,"" ,pHigh);
	BLCOMM[Index]->Set_Value("GET_POWER"        ,"" ,pHigh);
	BLCOMM[Index]->Set_Value("GET_SAFTY_RANGE"  ,"" ,pHigh);
	BLCOMM[Index]->Set_Value("GET_MAX_POWER"    ,"" ,pHigh);
	BLCOMM[Index]->Set_Value("GET_SAFE_COUNT"   ,"" ,pHigh);
	BLCOMM[Index]->Set_Value("GET_POW_LEVEL"    ,"" ,pHigh);

	String tmpStr = "";
	switch( num )
	{
		case 1 : tmpStr = "[B/L] FL"; break;
		case 2 : tmpStr = "[B/L] FR"; break;
		case 3 : tmpStr = "[B/L] RL"; break;
		case 4 : tmpStr = "[B/L] RR"; break;
	}

	pnlName->Caption	= tmpStr;
	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::tmrViewTimer(TObject *Sender)
{
	tmrView->Enabled = false;

	String mode = BLCOMM[Index]->Get_Value("MODE");

	pnlMode->Caption = mode;

	pnlSensor->Caption    = BLCOMM[Index]->Get_Value("SENSOR");
	pnlPower->Caption     = BLCOMM[Index]->Get_Value("POWER");
	pnlBit->Caption	      = BLCOMM[Index]->Get_Value("BIT");
	pnlRange->Caption     = BLCOMM[Index]->Get_Value("SAFTY_RANGE");
	pnlIVL->Caption	      = BLCOMM[Index]->Get_Value("ADC_READ_IVL");
	pnlMax->Caption       = BLCOMM[Index]->Get_Value("MAX_POWER");
	pnlSafeCount->Caption = BLCOMM[Index]->Get_Value("SAFE_COUNT");
	pnlPowLevel->Caption  = BLCOMM[Index]->Get_Value("POW_LEVEL");

	if( BLCOMM[Index]->Get_Value("SAFTY_BIT") == "1" ) pnlSensor->Font->Color = clLime;
	else pnlSensor->Font->Color = clYellow;

	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::Button1Click(TObject *Sender)
{
	BLCOMM[Index]->Set_Value("SET_MODE",edtMode->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::Button2Click(TObject *Sender)
{
	BLCOMM[Index]->Set_Value("SET_TARGET_SENSOR",edtSensor->Text,pHigh);	
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::Button3Click(TObject *Sender)
{
	BLCOMM[Index]->Set_Value("SET_POWER",edtPower->Text,pHigh);		
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::Button4Click(TObject *Sender)
{
	BLCOMM[Index]->Set_Value("SET_BIT",edtBit->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::Button5Click(TObject *Sender)
{
	BLCOMM[Index]->Set_Value("SET_SAFTY_RANGE",edtRange->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::Button6Click(TObject *Sender)
{
	BLCOMM[Index]->Set_Value("SET_ADC_READ_IVL",edtIVL->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::Button7Click(TObject *Sender)
{
	BLCOMM[Index]->Set_Value("SET_MAX_POWER",edtMax->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::Button8Click(TObject *Sender)
{
	BLCOMM[Index]->Set_Value("SET_SAFE_COUNT",edtsafeCount->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBL::Button9Click(TObject *Sender)
{
	BLCOMM[Index]->Set_Value("SET_POW_LEVEL",edtPowlevel->Text,pHigh);
}
//---------------------------------------------------------------------------

