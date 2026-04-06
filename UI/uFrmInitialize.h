//---------------------------------------------------------------------------

#ifndef uFrmInitializeH
#define uFrmInitializeH
//---------------------------------------------------------------------------
#include "cgauges.h"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.jpeg.hpp>
#include <Vcl.StdCtrls.hpp>

#define UM_INITIALIZE (WM_USER + 101) // up update  ¿ë User Message

//---------------------------------------------------------------------------
class TfrmInitialize : public TForm
{
__published:    // IDE-managed Components
    TLabel *labelProgress;
    TImage *imageArea;
    TLabel *labelProbeStation;
    TCGauge *cGaugeProgram;
	TSpeedButton *sbtnInitStart;
	TSpeedButton *sbtnInitStop;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall sbtnInitStopClick(TObject *Sender);
	void __fastcall sbtnInitStartClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);


private:    // User declarations
    void __fastcall UI_EVENT(TMessage &msg);

public:     // User declarations
    __fastcall TfrmInitialize(TComponent* Owner);
    BEGIN_MESSAGE_MAP
        VCL_MESSAGE_HANDLER(UM_INITIALIZE, TMessage, UI_EVENT);
	END_MESSAGE_MAP(TForm);


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmInitialize *frmInitialize;
//---------------------------------------------------------------------------
#endif
