//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ufmChuck.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmTC *frmTC;
//---------------------------------------------------------------------------
__fastcall TfrmTC::TfrmTC(TComponent* Owner)
	: TFrame(Owner)
{
}
//---------------------------------------------------------------------------
void TfrmTC::Init(int num)
{
	Index = num-1;
	pnlName->Caption	= "CHUCK " + IntToStr(num);
	tmrView->Enabled = true;
}

void __fastcall TfrmTC::tmrViewTimer(TObject *Sender)
{
	tmrView->Enabled = false;

	pnlPV->Caption = FormatFloat("0.0", StrToFloatDef(TCCOMM[Index]->Get_Value("PV"),0)/10);
	pnlSV->Caption = FormatFloat("0.0", StrToFloatDef(TCCOMM[Index]->Get_Value("RSV"),0)/10);

	pnlMV->Caption = FormatFloat("0.0", StrToFloatDef(TCCOMM[Index]->Get_Value("RH_MV"),0)/10);


	_IOOnOff ret1 = HWEngine->OnOff[TCCOMM[Index]->HPW_IO];
	_IOOnOff ret2 = HWEngine->OnOff[TCCOMM[Index]->CPW_IO];
	_IOOnOff ret3 = HWEngine->OnOff[TCCOMM[Index]->SOLON_IO];

	if( ret1 == ioOff )	pnlHPW->Color = clBtnFace;
	else				pnlHPW->Color = clLime;

	if( ret2 == ioOff )	pnlCPW->Color = clBtnFace;
	else				pnlCPW->Color = clLime;

	if( ret3 == ioOff ) pnlAir->Color = clBtnFace;
	else				pnlAir->Color = clLime;

	tmrView->Enabled = true;	
}
//---------------------------------------------------------------------------
void __fastcall TfrmTC::Button12Click(TObject *Sender)
{
	TCCOMM[Index]->Set_Value("O_TYPE",edtOType->Text,pHigh);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTC::btnSVClick(TObject *Sender)
{
	float tmp = StrToFloatDef(edtSV->Text,0)*10;

	TCCOMM[Index]->Set_Value("SV",FormatFloat("0",tmp),pHigh);

}
//---------------------------------------------------------------------------

void __fastcall TfrmTC::pnlAirClick(TObject *Sender)
{
	_IOOnOff ret = HWEngine->OnOff[TCCOMM[Index]->SOLON_IO];

	if( ret == ioOn )
	{
		ret = ioOff;
	}
	else
	{
		ret = ioOn;
	}

	HWEngine->OnOff[TCCOMM[Index]->SOLON_IO] = ret;

	if( ret == ioOn )
	{
		HWEngine->OnOff[TCCOMM[Index]->SOLOFF_IO] = ioOff;
	}
	else
	{
		HWEngine->OnOff[TCCOMM[Index]->SOLOFF_IO] = ioOn;
    }

}
//---------------------------------------------------------------------------

void __fastcall TfrmTC::pnlCPWClick(TObject *Sender)
{
	_IOOnOff ret = HWEngine->OnOff[TCCOMM[Index]->CPW_IO];

	if( ret == ioOn ) ret = ioOff;
	else ret = ioOn;

	HWEngine->OnOff[TCCOMM[Index]->CPW_IO] = ret;

}
//---------------------------------------------------------------------------

void __fastcall TfrmTC::pnlHPWClick(TObject *Sender)
{
	_IOOnOff ret = HWEngine->OnOff[TCCOMM[Index]->HPW_IO];

	if( ret == ioOn ) ret = ioOff;
	else ret = ioOn;

	HWEngine->OnOff[TCCOMM[Index]->HPW_IO] = ret;
}
//---------------------------------------------------------------------------

