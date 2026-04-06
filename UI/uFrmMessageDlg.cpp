//---------------------------------------------------------------------------

// Kevin add : Message Dlalog window
#include <vcl.h>
#pragma hdrstop

#include "uFrmMessageDlg.h"

#include "uCommon.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmMessageDlg *FrmMessageDlg;
//---------------------------------------------------------------------------
__fastcall TFrmMessageDlg::TFrmMessageDlg(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TFrmMessageDlg::FormShow(TObject *Sender)
{
	s_MsgDlg.Btns;

	if( s_MsgDlg.Btns == 0 )
	{

    }


//	this->ShowModal();
}
//---------------------------------------------------------------------------

void __fastcall TFrmMessageDlg::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	FrmMessageDlg = NULL;
}
//---------------------------------------------------------------------------
