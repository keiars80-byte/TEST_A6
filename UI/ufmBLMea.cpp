//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uBLMeacomm.h"

#include "ufmBLMea.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfmBLMea *fmBLMea;
//---------------------------------------------------------------------------
__fastcall TfmBLMea::TfmBLMea(TComponent* Owner)
    : TFrame(Owner)
{
}
//---------------------------------------------------------------------------

void TfmBLMea::Init(int num)
{
	Index = num-1;

	if( BL_MEACOMM[Index]->CTRL->Name == "YLC101" )
	{
	    BL_MEACOMM[Index]->Set_Value("GET_MODE","",pHigh);
	    BL_MEACOMM[Index]->Set_Value("GET_BIT","",pHigh);
	    BL_MEACOMM[Index]->Set_Value("GET_ADC_READ_IVL","",pHigh);
	    BL_MEACOMM[Index]->Set_Value("GET_POWER","",pHigh);
	    BL_MEACOMM[Index]->Set_Value("GET_SAFTY_RANGE","",pHigh);
		BL_MEACOMM[Index]->Set_Value("GET_MAX_POWER","",pHigh);
//		BL_MEACOMM[Index]->Set_Value("GET_SAFE_COUNT"   ,"" ,pHigh);
//		BL_MEACOMM[Index]->Set_Value("GET_POW_LEVEL"    ,"" ,pHigh);
	}

	switch( Index )
	{
//		case 0 : pnlName->Caption	= "Measurement Left"; break;
//		case 1 : pnlName->Caption	= "Measurement Right"; break;
		case 0 : pnlName->Caption	= "Measurement Front Right"; break;
		case 1 : pnlName->Caption	= "Measurement Rear Left"; break;
	}

	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfmBLMea::Button1Click(TObject *Sender)
{
	BL_MEACOMM[Index]->Set_Value("SET_MODE",edtMode->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBLMea::Button2Click(TObject *Sender)
{
	BL_MEACOMM[Index]->Set_Value("SET_TARGET_SENSOR",edtSensor->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBLMea::Button3Click(TObject *Sender)
{
	BL_MEACOMM[Index]->Set_Value("SET_POWER",edtPower->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBLMea::Button4Click(TObject *Sender)
{
	BL_MEACOMM[Index]->Set_Value("SET_BIT",edtBit->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBLMea::Button5Click(TObject *Sender)
{
	BL_MEACOMM[Index]->Set_Value("SET_SAFTY_RANGE",edtRange->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBLMea::Button6Click(TObject *Sender)
{
	BL_MEACOMM[Index]->Set_Value("SET_ADC_READ_IVL",edtIVL->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBLMea::Button7Click(TObject *Sender)
{
	BL_MEACOMM[Index]->Set_Value("SET_MAX_POWER",edtMax->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfmBLMea::tmrViewTimer(TObject *Sender)
{
	tmrView->Enabled = false;

	if( BL_MEACOMM[Index]->CTRL->Name == "YLC101" )
	{
	    String mode = BL_MEACOMM[Index]->Get_Value("MODE");

	    pnlMode->Caption = mode;

		pnlSensor->Caption = BL_MEACOMM[Index]->Get_Value("SENSOR");
	    pnlPower->Caption  = BL_MEACOMM[Index]->Get_Value("POWER");
	    pnlBit->Caption	   = BL_MEACOMM[Index]->Get_Value("BIT");
		pnlRange->Caption  = BL_MEACOMM[Index]->Get_Value("SAFTY_RANGE");
		pnlIVL->Caption	   = BL_MEACOMM[Index]->Get_Value("ADC_READ_IVL");
		pnlMax->Caption    = BL_MEACOMM[Index]->Get_Value("MAX_POWER");
//		pnlSafeCount->Caption = BL_MEACOMM[Index]->Get_Value("SAFE_COUNT");
//		pnlPowLevel->Caption  = BL_MEACOMM[Index]->Get_Value("POW_LEVEL");

	    if( BL_MEACOMM[Index]->Get_Value("SAFTY_BIT") == "1" ) pnlSensor->Font->Color = clLime;
		else pnlSensor->Font->Color = clYellow;
	}
	else
	{
		pnlSensor->Caption = BL_MEACOMM[Index]->Get_Value("PV");
    }

	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

