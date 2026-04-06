//---------------------------------------------------------------------------

#ifndef uFrmTimeDataH
#define uFrmTimeDataH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ToolWin.hpp>
//---------------------------------------------------------------------------
class TfrmTimeData : public TForm
{
__published:    // IDE-managed Components
    TCoolBar *CoolBar1;
    TPanel *Panel1;
    TSpeedButton *btnLoadData;
    TSpeedButton *btnSaveData;
    TSplitter *Splitter1;
    TSplitter *Splitter2;
    TSpeedButton *btnClose;
    TSplitter *Splitter3;
    TPageControl *PageControl1;
    TTabSheet *TabSheet1;
    TGroupBox *GroupBox1;
    TEdit *edtTOGuideUpDown;
    TEdit *edtTOGuidePushPull;
    TPanel *Panel2;
    TPanel *Panel3;
    TPanel *Panel4;
    TEdit *edtTOAlignPushPull;
    TPanel *Panel6;
    TPanel *Panel7;
    TEdit *edtTOTesterComm;
    TEdit *edtTOLiftUpDown;
    TPanel *Panel8;
    TEdit *edtTOShutterOpenClose;
    TTabSheet *TabSheet2;
    TEdit *edtDLServoOnOff;
    TEdit *edtDLLiftUp;
    TPanel *Panel9;
    TPanel *Panel10;
    TPanel *Panel11;
    TPanel *Panel12;
    TEdit *edtDLLiftUpAirBlow;
    TEdit *edtDLVacuumOn;
    TPanel *Panel13;
    TEdit *edtDLAlignPush;
    TPanel *Panel15;
    TEdit *edtDLPrealignPush;
    TPanel *Panel14;
    TEdit *edtTOTesterMEDComm;
    TPanel *Panel16;
    TEdit *edtTOStagePushPull;
    TPanel *Panel17;
    TEdit *edtTOVisionComm;
    TPanel *Panel18;
    TEdit *edtTOVCRComm;
    TEdit *edtDLPreAlignPushAfter;
    TEdit *edtDLPreAlignVacuumOn;
    TPanel *Panel19;
    TPanel *Panel20;
    TPanel *Panel21;
    TPanel *Panel22;
    TEdit *edtDLPReAlignPinUpAfter;
    TEdit *edtDLPreAlignAirBlow;
    TPanel *Panel23;
    TEdit *edtDLPreAlignPinPushBefore;
    TPanel *Panel24;
    TEdit *edtDLStagePushPull;
    TPanel *Panel25;
	TEdit *edtDLLiftDownBefore;
    TPanel *Panel26;
    TEdit *edtIlluminatorOff;
	TPanel *Panel5;
	TEdit *edtVCRTimeOut;
	TPanel *Panel27;
	TEdit *edtVacuumDestory;
	TPanel *Panel28;
	TEdit *edtSemiPinCont;
	TEdit *edtUnloadTimeout;
	TPanel *Panel29;
	TPanel *Panel30;
	TEdit *edtTOAmpFan;
	TPanel *Panel31;
	TEdit *edtDLLiftMid1;
	TPanel *Panel32;
	TEdit *edtDLLiftMid2;
    void __fastcall btnLoadDataClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall btnCloseClick(TObject *Sender);
    void __fastcall btnSaveDataClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);


private :

private:    // User declarations
    void LoadTimeOut() ;
    void SaveTimeOut();

    void LoadDelay()   ;
    void SaveDelay()   ;

public:     // User declarations
    __fastcall TfrmTimeData(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmTimeData *frmTimeData;
//---------------------------------------------------------------------------
#endif
