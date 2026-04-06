//---------------------------------------------------------------------------

#ifndef uFrmManualMainH
#define uFrmManualMainH
//---------------------------------------------------------------------------
#include "uFmHeadObject.h"
#include "uFmJogStageObject.h"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.Forms.hpp>
//---------------------------------------------------------------------------
class TfrmManualMain : public TForm
{
__published:    // IDE-managed Components
    TfmJogStageObject *fmJogStageObject1;
	TSpeedButton *sbtn_AVoid;
    TSpeedButton *btnAllStop;
	TPageControl *PageControl1;
	TTabSheet *tbFront;
	TTabSheet *tbRear;
	TfmHeadObject *fmHeadFR;
	TfmHeadObject *fmHeadRL;
	TfmHeadObject *fmHeadRR;
	TSpeedButton *btnProbeCardUp;
	TfmHeadObject *fmHeadFL;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall sbtn_AVoidClick(TObject *Sender);
    void __fastcall btnAllStopClick(TObject *Sender);
	void __fastcall fmHeadRLbtnMoveClick(TObject *Sender);
	void __fastcall btnProbeCardUpClick(TObject *Sender);
private:    // User declarations
public:     // User declarations
    __fastcall TfrmManualMain(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmManualMain *frmManualMain;
//---------------------------------------------------------------------------
#endif
