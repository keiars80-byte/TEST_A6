//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmPinStatus.h"
#include "uCommon.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmPinStatus *FrmPinStatus;
//---------------------------------------------------------------------------
__fastcall TFrmPinStatus::TFrmPinStatus(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TFrmPinStatus::FormShow(TObject *Sender)
{
	for(int i = 0; i < PIN_COUNT; i++)
	{
		s_PinSearch.FL[i] = true;
		s_PinSearch.FR[i] = true;
		s_PinSearch.RL[i] = true;
		s_PinSearch.RR[i] = true;
	}
}
//---------------------------------------------------------------------------

void TFrmPinStatus::StatusView()
{
	TObject* tmp;
	TShape* tmp_comp_fl;
	TShape* tmp_comp_fr;
	TShape* tmp_comp_rl;
	TShape* tmp_comp_rr;

	String FL_ObjName = "shpPin_FL_";
	String FR_ObjName = "shpPin_FR_";
	String RL_ObjName = "shpPin_RL_";
	String RR_ObjName = "shpPin_RR_";

	for(int i = 0; i < 12; i++)
	{
		tmp_comp_fl = (TShape*)FindComponent(FL_ObjName + IntToStr(i + 1));
		tmp_comp_fr = (TShape*)FindComponent(FR_ObjName + IntToStr(i + 1));
		tmp_comp_rl = (TShape*)FindComponent(RL_ObjName + IntToStr(i + 1));
		tmp_comp_rr = (TShape*)FindComponent(RR_ObjName + IntToStr(i + 1));

		if( s_PinSearch.FL[i] == true ) tmp_comp_fl->Brush->Color = clLime;
		else                            tmp_comp_fl->Brush->Color = clRed;

		if( s_PinSearch.FR[i] == true ) tmp_comp_fr->Brush->Color = clLime;
		else                            tmp_comp_fr->Brush->Color = clRed;

		if( s_PinSearch.RL[i] == true ) tmp_comp_rl->Brush->Color = clLime;
		else                            tmp_comp_rl->Brush->Color = clRed;

		if( s_PinSearch.RR[i] == true ) tmp_comp_rr->Brush->Color = clLime;
		else                            tmp_comp_rr->Brush->Color = clRed;
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmPinStatus::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrStatus->Enabled = false;
}
//---------------------------------------------------------------------------
