//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmFM_Keymsg.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmPMKeyMsg *frmPMKeyMsg;
//---------------------------------------------------------------------------
__fastcall TfrmPMKeyMsg::TfrmPMKeyMsg(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TfrmPMKeyMsg::btnCloseClick(TObject *Sender)
{
	 Close();
}
//---------------------------------------------------------------------------
void __fastcall TfrmPMKeyMsg::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmPMKeyMsg = NULL;
}
//---------------------------------------------------------------------------
