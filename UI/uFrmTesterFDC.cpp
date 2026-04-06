//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmTesterFDC.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmTesterFDC *FrmTesterFDC;
//---------------------------------------------------------------------------
__fastcall TFrmTesterFDC::TFrmTesterFDC(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void TFrmTesterFDC::InitializeUI()
{
	Left   = 800;
	Top    = 580;
	Width  = 540;
	Height = 182;

	tmp =0;
}
//---------------------------------------------------------------------------

void __fastcall TFrmTesterFDC::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
}
//---------------------------------------------------------------------------
void __fastcall TFrmTesterFDC::FormDestroy(TObject *Sender)
{
	FrmTesterFDC = NULL;
	Timer1->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TFrmTesterFDC::FormShow(TObject *Sender)
{
	InitializeUI();
	Timer1->Enabled = true;
}
//---------------------------------------------------------------------------
void __fastcall TFrmTesterFDC::Timer1Timer(TObject *Sender)
{
  	Timer1->Enabled = false;
	if( tmp == 1 )
	{
		tmp = 0;
		Panel1->Font->Color = clLime;
	}
	else
	{
		tmp = 1;
		Panel1->Font->Color = clBlack;
	}

	Timer1->Enabled = true;
}
//---------------------------------------------------------------------------
