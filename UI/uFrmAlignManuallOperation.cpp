//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmAlignManuallOperation.h"
#include "uCommon.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "uFrameHeadOperationSub"
#pragma link "uFrameStageOperationSub"
#pragma resource "*.dfm"
TfrmAlignManualOperation *frmAlignManualOperation;
//---------------------------------------------------------------------------
__fastcall TfrmAlignManualOperation::TfrmAlignManualOperation(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TfrmAlignManualOperation::FormClose(TObject *Sender,
        TCloseAction &Action)
{
    Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignManualOperation::FormDestroy(TObject *Sender)
{
    frmAlignManualOperation = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignManualOperation::fmFrontLefttmrMonitorTimer(
    TObject *Sender)
{
    fmFrontLeft->tmrMonitorTimer(Sender);

}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignManualOperation::fmRearLefttmrMonitorTimer(
    TObject *Sender)
{
    fmRearLeft->tmrMonitorTimer(Sender);

}
//---------------------------------------------------------------------------

void __fastcall TfrmAlignManualOperation::FormShow(TObject *Sender)
{
    fmFrontLeft ->FrontLeft     = true;
    fmRearLeft  ->RearLeft      = true;
    InitPageIndex(this);
}
//---------------------------------------------------------------------------

