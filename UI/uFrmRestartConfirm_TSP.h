//---------------------------------------------------------------------------

#ifndef uFrmRestartConfirm_TSPH
#define uFrmRestartConfirm_TSPH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmRestartConfirm : public TForm
{
__published:	// IDE-managed Components
	TPanel *pnlGrid;
	TPanel *pnlMeaInfor;
	TPanel *Panel20;
	TPanel *pnlCSTSeqNoA;
	TPanel *Panel22;
	TPanel *Panel23;
	TPanel *pnlJobSeqNoA;
	TPanel *Panel25;
	TPanel *Panel29;
	TPanel *pnlPPIDA;
	TPanel *Panel31;
	TPanel *Panel32;
	TPanel *Panel34;
	TPanel *pnlGlassIDA;
	TSpeedButton *sbtnRecovery;
	TSpeedButton *sbtnRetest;
	TSpeedButton *sbtnClose;
	TSpeedButton *sbtnResume;
	TTimer *tmrBtnView;
	TPanel *pnl_GlasType;
	TPanel *pnl_FrontGlassB;
	TPanel *Panel1;
	TPanel *pnl_RearGlassA;
	TPanel *pnJobType;
	TPanel *pnlJobTypeB;
	TPanel *pnlJobTypeA;
	TPanel *pnlJobTypeName;
	TPanel *pnlCSTSeqNoB;
	TPanel *pnlJobSeqNoB;
	TPanel *pnlGlassIDB;
	TPanel *pnlPPIDB;
	TSpeedButton *sbtnRetestB;
	TSpeedButton *sbtnRetestA;
	TButton *btnSendGED;
	TButton *btnSendLED;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall sbtnRecoveryClick(TObject *Sender);
	void __fastcall sbtnRetestClick(TObject *Sender);
	void __fastcall sbtnRetestAClick(TObject *Sender);
	void __fastcall sbtnRetestBClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall sbtnCloseClick(TObject *Sender);
	void __fastcall sbtnResumeClick(TObject *Sender);
	void __fastcall tmrBtnViewTimer(TObject *Sender);
	void __fastcall btnSendGEDClick(TObject *Sender);
	void __fastcall btnSendLEDClick(TObject *Sender);


private:	// User declarations
	void __fastcall RetestClick(String sHalfType);
	void RunGlassTypeDisplay();	// JJangse 2018.06.11 : RunGlassType

	void __fastcall DisplayGlassInfo();


public:		// User declarations
	__fastcall TFrmRestartConfirm(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmRestartConfirm *FrmRestartConfirm;
//---------------------------------------------------------------------------
#endif
