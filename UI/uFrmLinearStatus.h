//---------------------------------------------------------------------------

#ifndef uFrmLinearStatusH
#define uFrmLinearStatusH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <Graphics.hpp>
//---------------------------------------------------------------------------
class TfrmLinearStatus : public TForm
{
__published:    // IDE-managed Components
    TTimer *tmrMonitor;
    TImage *imgStage;
    TPanel *pnlRRSafe;
    TPanel *pnlRLSafe;
    TPanel *pnlFLSafe;
    TShape *shpGlassCheck1;
    TShape *shpGlassCheck3;
    TShape *shpGlassCheck4;
    TShape *shpGlassCheck2;
    TLabel *Label1;
    TLabel *Label2;
    TLabel *Label3;
    TLabel *Label4;
    TPanel *Panel8;
    TShape *shpEdgeSensorFL;
    TLabel *Label7;
    TShape *shpEdgeSensorFR;
    TLabel *Label8;
    TPanel *pnlLeftDoorOpen;
    TPanel *pnlRightDoorOpen;
    TPanel *pnlRearGantry;
    TPanel *pnlFrontGantry;
    TShape *shpGlassCheck5;
    TLabel *Label9;
    TShape *shpGlassCheck6;
    TLabel *Label10;
    TPanel *Panel1;
    TShape *shpEdgeSensorRL;
    TLabel *Label5;
    TShape *shpEdgeSensorRR;
    TLabel *Label6;
    TPanel *pnlFRSafe;
    TImage *imgRearLeft;
    TImage *imgRearRight;
    TImage *imgFrontLeft;
    TImage *imgFrontRight;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall tmrMonitorTimer(TObject *Sender);
    void __fastcall FormResize(TObject *Sender);
private:    // User declarations
    void  ControlRounded(TWinControl *Control, int RoundPer );
public:     // User declarations
    __fastcall TfrmLinearStatus(TComponent* Owner);
    void SetFL_View(double X, double Y, bool Value);

};
//---------------------------------------------------------------------------
extern PACKAGE TfrmLinearStatus *frmLinearStatus;
//---------------------------------------------------------------------------
#endif
