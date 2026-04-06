//---------------------------------------------------------------------------

#ifndef uFrmSpeedDataH
#define uFrmSpeedDataH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ToolWin.hpp>
//---------------------------------------------------------------------------
class TfrmSpeedData : public TForm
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
    TPageControl *pgDataGrid;
    TTabSheet *TabSheet1;
    TPanel *pnlDockHead;
    TGroupBox *GroupBox1;
    TTrackBar *tbarHead2;
    TPanel *pnlHeadSpeed;
    TTabSheet *sfsdfsdf;
    TPanel *pnlDockStage;
    TGroupBox *GroupBox2;
    TTrackBar *tbarStage2;
    TPanel *pnlStageSpeed;
    TTabSheet *sdfded;
    TPanel *pnlDockLinear;
    TGroupBox *GroupBox3;
    TTrackBar *tbarLinear2;
    TPanel *pnlLinearSpeed;
    TGroupBox *GroupBox4;
    TPanel *Panel2;
    TEdit *edtProberLow;
    TPanel *Panel3;
    TEdit *edtProberMiddle;
    TPanel *Panel4;
    TEdit *edtProberHigh;
    TPanel *Panel5;
    TEdit *edtProberMove;
    TPanel *Panel6;
    TEdit *edtProberContact;
    TGroupBox *GroupBox5;
    TPanel *Panel7;
    TEdit *edtCameraLow;
    TPanel *Panel8;
    TEdit *edtCameraMiddle;
    TPanel *Panel9;
    TEdit *edtCameraHigh;
    TPanel *Panel10;
    TEdit *edtCameraMove;
    TPanel *Panel11;
    TEdit *edtCameraFocus;
    TGroupBox *GroupBox6;
    TPanel *Panel12;
    TEdit *edtStageLow;
    TPanel *Panel13;
    TEdit *edtStageMiddle;
    TPanel *Panel14;
    TEdit *edtStageHigh;
    TPanel *Panel15;
    TEdit *edtStageVeryLow;
    TPanel *Panel16;
    TEdit *edtStageMove;
    TGroupBox *GroupBox7;
    TPanel *Panel17;
    TEdit *edtThetaLow;
    TPanel *Panel18;
    TEdit *edtThetaMiddle;
    TPanel *Panel19;
    TEdit *edtThetaHigh;
    TPanel *Panel20;
    TEdit *edtThetaVeryLow;
    TPanel *Panel21;
    TEdit *edtThetaMove;
    TGroupBox *GroupBox8;
    TPanel *Panel22;
    TEdit *edtLinearLow;
    TPanel *Panel23;
    TEdit *edtLinearMiddle;
    TPanel *Panel24;
    TEdit *edtLinearHigh;
    TPanel *Panel25;
    TEdit *edtLinearVeryLow;
    TPanel *Panel26;
    TEdit *edtLinearMove;
    TPanel *Panel27;
    TEdit *edtCameraFocusAccTime;
    TPanel *Panel28;
    TEdit *edtCameraNormalAccTime;
	TPanel *Panel29;
	TEdit *edtLinearSubSiteAccTime;
	TEdit *edtLinearNormalAccTime;
	TPanel *Panel30;
	TGroupBox *GroupBox9;
	TPanel *Panel31;
	TEdit *edtLiftLow;
	TPanel *Panel32;
	TEdit *edtLiftMiddle;
	TPanel *Panel33;
	TEdit *edtLiftHigh;
	TPanel *Panel34;
	TEdit *edtLiftVeryLow;
	TPanel *Panel35;
	TEdit *edtLiftMove;
	TPanel *Panel36;
	TEdit *edtLiftNormalAcc;
	TEdit *edtLiftLowAcc;
	TPanel *Panel37;
	TPanel *Panel38;
	TEdit *edtLinearGantryMove;
	TTabSheet *TabSheet2;
	TPanel *Panel39;
	TEdit *edtDoorOpenSpeed;
	TCheckBox *chkIntkSpd;
    void __fastcall tbarHead2Change(TObject *Sender);
    void __fastcall edtProberLowEnter(TObject *Sender);
    void __fastcall btnCloseClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall tbarStage2Change(TObject *Sender);
    void __fastcall tbarLinear2Change(TObject *Sender);
    void __fastcall OnEnterLinear(TObject *Sender);
    void __fastcall OnEnterStage(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall btnLoadDataClick(TObject *Sender);
    void __fastcall btnSaveDataClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
	void __fastcall edtLinearNormalAccTimeExit(TObject *Sender);
	void __fastcall chkIntkSpdClick(TObject *Sender);
private:    // User declarations
    TEdit *SelectedHead;
    TEdit *SelectedStage;
    TEdit *SelectedLinear;

    void LoadHead();
    void LoadStage();
	void LoadLinear();
	void LoadDoor();

	// Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
	void LoadDoorOpenSpeed();
	void SaveDoorOpenSpeed();

    void SaveHead();
    void SaveStage();
	void SaveLinear();
	void SaveDoor();

public:     // User declarations

    __fastcall TfrmSpeedData(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmSpeedData *frmSpeedData;
//---------------------------------------------------------------------------
#endif
