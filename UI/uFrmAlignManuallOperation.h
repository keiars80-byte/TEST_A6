//---------------------------------------------------------------------------

#ifndef uFrmAlignManuallOperationH
#define uFrmAlignManuallOperationH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include "uFrameHeadOperationSub.h"
#include "uFrameStageOperationSub.h"
#include <ComCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmAlignManualOperation : public TForm
{
__published:    // IDE-managed Components
    TPageControl *PageControl1;
    TTabSheet *TabSheet1;
    TPageControl *PageControl2;
    TTabSheet *TabSheet2;
    TTabSheet *TabSheet4;
    TTabSheet *tbStage;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall fmFrontLefttmrMonitorTimer(TObject *Sender);
    void __fastcall fmRearLefttmrMonitorTimer(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
private:    // User declarations
public:     // User declarations
    __fastcall TfrmAlignManualOperation(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmAlignManualOperation *frmAlignManualOperation;
//---------------------------------------------------------------------------
#endif
