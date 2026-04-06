//---------------------------------------------------------------------------

#ifndef uFrmEtcDataH
#define uFrmEtcDataH
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ToolWin.hpp>
//---------------------------------------------------------------------------
class TfrmEtcData : public TForm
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
    TTabSheet *sfsdfsdf;
    TGroupBox *GroupBox3;
    TPanel *Panel10;
    TEdit *edtCurrContactFL;
    TPanel *Panel11;
    TEdit *edtCurrContactFR;
    TPanel *Panel12;
    TEdit *edtCurrContactRL;
    TPanel *Panel13;
    TEdit *edtCurrContactRR;
    TGroupBox *GroupBox4;
    TPanel *Panel14;
    TEdit *edtMaxContactFL;
    TPanel *Panel15;
    TEdit *edtMaxContactFR;
    TPanel *Panel16;
    TEdit *edtMaxContactRL;
    TPanel *Panel17;
    TEdit *edtMaxContactRR;
    TEdit *edtDateContactFL;
    TEdit *edtDateContactFR;
    TEdit *edtDateContactRL;
    TEdit *edtDateContactRR;
	TSpeedButton *sbtn_Reset_FL;
	TSpeedButton *sbtn_Reset_FR;
	TSpeedButton *sbtn_Reset_RL;
	TSpeedButton *sbtn_Reset_RR;
    TTabSheet *TabSheet2;
    TPanel *Panel22;
    TEdit *edtGlassCount;
    TSpeedButton *btnGlassCountReset;
	TTabSheet *TabSheet3;
	TGroupBox *GroupBox5;
	TPanel *Panel25;
	TEdit *edtStageBaseY;
	TEdit *edtStageBaseX;
	TPanel *Panel24;
	TEdit *edtGlassBaseX_A_0;
	TEdit *edtGlassBaseY_A_0;
	TTabSheet *TabSheet4;
	TGroupBox *GroupBox7;
	TSpeedButton *btnFLSet;
	TSpeedButton *FLMove;
	TPanel *Panel26;
	TEdit *edtOffsetFLX;
	TEdit *edtOffsetFLY;
	TPanel *Panel27;
	TGroupBox *GroupBox8;
	TSpeedButton *btnFRSet;
	TSpeedButton *FRMove;
	TPanel *Panel31;
	TEdit *edtOffsetFRX;
	TEdit *edtOffsetFRY;
	TPanel *Panel32;
	TGroupBox *GroupBox9;
	TSpeedButton *btnRLSet;
	TSpeedButton *RLMove;
	TPanel *Panel33;
	TEdit *edtOffsetRLX;
	TEdit *edtOffsetRLY;
	TPanel *Panel34;
	TGroupBox *GroupBox10;
	TSpeedButton *btnRRSet;
	TSpeedButton *RRMove;
	TPanel *Panel37;
	TEdit *edtOffsetRRX;
	TEdit *edtOffsetRRY;
	TPanel *Panel38;
	TPanel *Panel44;
	TPanel *Panel45;
	TEdit *edtTRetry;
	TEdit *edtARetry;
	TGroupBox *GroupBox1;
	TAdvStringGrid *adsSDPos;
	TSpeedButton *sbtnStageBaseMove;
	TEdit *edtDisFL;
	TPanel *Panel2;
	TEdit *edtDisFR;
	TPanel *Panel3;
	TEdit *edtDisRL;
	TPanel *Panel4;
	TEdit *edtDisFG;
	TPanel *Panel5;
	TEdit *edtDisRG;
	TPanel *Panel6;
	TEdit *edtDisRR;
	TPanel *Panel7;
	TSpeedButton *sbtnLinDisReset;
	TPanel *Panel56;
	TEdit *edtLogSaveDays;
	TPanel *Panel8;
	TEdit *edtCurrContactFC;
	TEdit *edtDateContactFC;
	TSpeedButton *sbtn_Reset_FC;
	TPanel *Panel9;
	TEdit *edtCurrContactRC;
	TEdit *edtDateContactRC;
	TSpeedButton *sbtn_Reset_RC;
	TPanel *Panel18;
	TEdit *edtMaxContactFC;
	TPanel *Panel19;
	TEdit *edtMaxContactRC;
	TPanel *Panel28;
	TEdit *edtSystemAutoLogout;
	TPanel *Panel20;
	TEdit *edtSVDataUploadtime;
	TTabSheet *tabEngineerOption;
	TGroupBox *GroupBox2;
	TPanel *Panel21;
	TGroupBox *GroupBox15;
	TCheckBox *chkBOXTempLimitUsed;
	TEdit *edtBoxTempLimit;
	TPanel *Panel23;
	TGroupBox *GroupBox6;
	TCheckBox *chkMCCUsed;
	TPanel *Panel29;
	TGroupBox *GroupBox11;
	TCheckBox *chkGrip_SW;
	TPanel *Panel30;
	TPanel *Panel35;
	TGroupBox *GroupBox13;
	TCheckBox *chkTesterFDCUsed;
	TEdit *edtTesterFDC_Gls_Cnt;
	TPanel *Panel36;
	TPanel *Panel39;
	TEdit *edtImageUploadPath;
	TEdit *edtEQPName;
	TPanel *Panel40;
	TGroupBox *GroupBox12;
	TCheckBox *chkLinearSquareness;
	TPanel *Panel41;
	TEdit *edtEQPType;
	TButton *Button1;
	TButton *Button2;
	TButton *Button3;
	TButton *btnMuting;
	TPanel *pnlMuting;
	TTimer *tmrETC;
	TPanel *Panel42;
	TEdit *edtGlassBaseX_B_0;
	TEdit *edtGlassBaseY_B_0;
	TPanel *Panel43;
	TEdit *edtMissVoltage;
	TPanel *Panel46;
	TEdit *edtLogPath;
	TEdit *edtGlassBaseY_A_90;
	TEdit *edtGlassBaseX_A_90;
	TPanel *Panel47;
	TPanel *Panel48;
	TEdit *edtGlassBaseX_A_180;
	TEdit *edtGlassBaseY_A_180;
	TPanel *Panel49;
	TEdit *edtGlassBaseX_A_270;
	TEdit *edtGlassBaseY_A_270;
	TPanel *Panel50;
	TEdit *edtGlassBaseX_B_90;
	TEdit *edtGlassBaseY_B_90;
	TPanel *Panel51;
	TEdit *edtGlassBaseX_B_180;
	TEdit *edtGlassBaseY_B_180;
	TPanel *Panel52;
	TEdit *edtGlassBaseX_B_270;
	TEdit *edtGlassBaseY_B_270;
	TPanel *Panel53;
	TGroupBox *GroupBox14;
	TCheckBox *chkRandomESVMUsed;
	TComboBox *cboxType;
	TComboBox *cboxAngle;
    void __fastcall btnLoadDataClick(TObject *Sender);
    void __fastcall btnSaveDataClick(TObject *Sender);
    void __fastcall btnCloseClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall sbtn_Reset_FLClick(TObject *Sender);
    void __fastcall sbtn_Reset_FRClick(TObject *Sender);
    void __fastcall sbtn_Reset_RLClick(TObject *Sender);
    void __fastcall sbtn_Reset_RRClick(TObject *Sender);
    void __fastcall btnGlassCountResetClick(TObject *Sender);
	void __fastcall adsSDPosSelectCell(TObject *Sender, int ACol, int ARow,
          bool &CanSelect);
	void __fastcall btnFLSetClick(TObject *Sender);
	void __fastcall FLMoveClick(TObject *Sender);
	void __fastcall btnFRSetClick(TObject *Sender);
	void __fastcall FRMoveClick(TObject *Sender);
	void __fastcall btnRLSetClick(TObject *Sender);
	void __fastcall RLMoveClick(TObject *Sender);
	void __fastcall btnRRSetClick(TObject *Sender);
	void __fastcall RRMoveClick(TObject *Sender);
	void __fastcall sbtnStageBaseMoveClick(TObject *Sender);
	void __fastcall sbtnLinDisResetClick(TObject *Sender);
	void __fastcall sbtn_Reset_RCClick(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
	void __fastcall Button3Click(TObject *Sender);
	void __fastcall btnMutingClick(TObject *Sender);
	void __fastcall tmrETCTimer(TObject *Sender);
private:    // User declarations

    void LoadLinear();
	void LoadContact();

    void SaveContact();
	void LoadEtc();
	void SaveEtc();
	void LoadNavi();
	void SaveNavi();

	void LoadEngOption();
	void SaveEngOption();



public:     // User declarations
    __fastcall TfrmEtcData(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmEtcData *frmEtcData;
//---------------------------------------------------------------------------
#endif
