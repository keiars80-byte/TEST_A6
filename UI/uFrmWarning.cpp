//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmWarning.h"

#include "uXMLAlarmDataList.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmWarning *frmWarning;
//---------------------------------------------------------------------------
__fastcall TfrmWarning::TfrmWarning(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TfrmWarning::FormShow(TObject *Sender)
{

    pnlCode->Caption = WarningList->LastWarningData["Code"];
    pnlDate->Caption = WarningList->LastWarningData["Name"];
	lstMessage->Items->Add(WarningList->LastWarningData["Message"]);
}
//---------------------------------------------------------------------------
void __fastcall TfrmWarning::btnCloseClick(TObject *Sender)
{
    ModalResult = mrOk;
}
//---------------------------------------------------------------------------
void __fastcall TfrmWarning::FormClose(TObject *Sender, TCloseAction &Action)
{
    Action = caFree;
}
//---------------------------------------------------------------------------
