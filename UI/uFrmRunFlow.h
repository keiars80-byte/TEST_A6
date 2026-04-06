//---------------------------------------------------------------------------

#ifndef uFrmRunFlowH
#define uFrmRunFlowH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
#include <ExtCtrls.hpp>
#include <Graphics.hpp>
//---------------------------------------------------------------------------
class TfrmRunFlow : public TForm
{
__published:    // IDE-managed Components
    TPanel *Panel1;
    TPageControl *PageControl1;
    TTabSheet *tbLoading;
    TTabSheet *tbTipCleaning;
    TTabSheet *tbVCR;
    TTabSheet *tbGlassAlign;
    TPanel *pnlMainLoading;
    TPanel *plnMainTipCleaning;
    TPanel *plnMainVCR;
    TPanel *pnlMainGlassAlign;
    TPanel *pnlMainMeasure;
    TTabSheet *tbMeasure;
    TPanel *Panel2;
    TPanel *Panel3;
    TPanel *Panel4;
    TPanel *Panel16;
    TPanel *Panel17;
    TPanel *Panel18;
    TPanel *Panel5;
    TPanel *Panel6;
    TPanel *Panel7;
    TPanel *Panel8;
    TPanel *Panel9;
    TPanel *Panel36;
    TPanel *Panel37;
    TPanel *Panel38;
    TPanel *Panel39;
    TPanel *Panel40;
    TPanel *Panel41;
    TPanel *Panel42;
	TPanel *pnlAlgMoveToAlign;
	TPanel *pnlAlgVisionSearch;
	TPanel *pnlAlgThetaAlign;
	TPanel *pnlAlgStageRotation;
	TImage *Image1;
	TLabel *lblMoveToGroup;
	TImage *Image2;
	TLabel *lblVisionSearch;
	TImage *Image3;
	TLabel *lblMoveToSubSite;
	TImage *Image4;
	TLabel *lblContact;
	TImage *Image5;
	TLabel *lblMeasure;
	TButton *Button1;
	TButton *Button2;
	TImage *Image6;
	TLabel *lbLoadingMoveToLoad;
	TImage *Image7;
	TLabel *lbLoadingLiftUp;
	TImage *Image8;
	TLabel *lbLoadingGlassInOut;
	TImage *Image9;
	TLabel *lbLoadingLiftDown;
	TImage *Image10;
	TLabel *lbLoadingPreAlign;
	TImage *Image11;
	TLabel *lbLoadingTestPos;
	TTimer *tmrMonitor;
	TShape *Shape1;
	TShape *Shape2;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall tmrMonitorTimer(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
private:    // User declarations
    int MainIndex;

    void Status(int Status, TPanel *Pnl);
    
    TPanel      *Main[10];
	TPanel      *TipCleaning[10];
	TPanel      *VCR[10];
	TPanel      *GlassAlign[10];

	TLabel      *Measure[10];
	TLabel      *Loading[10];

    void TabVisibleAll();

	void StatusLbl(int Status, TLabel *lbl);	

public:     // User declarations
    __fastcall TfrmRunFlow(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmRunFlow *frmRunFlow;
//---------------------------------------------------------------------------
#endif
