//---------------------------------------------------------------------------

#ifndef uFrmRestartConfirmH
#define uFrmRestartConfirmH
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
	TPanel *pnlCSTSeqNo;
	TPanel *Panel22;
	TPanel *Panel23;
	TPanel *pnlJobSeqNo;
	TPanel *Panel25;
	TPanel *Panel29;
	TPanel *pnlPPID;
	TPanel *Panel31;
	TPanel *Panel32;
	TPanel *Panel34;
	TPanel *pnlGlassID;
	TSpeedButton *sbtnRecovery;
	TSpeedButton *sbtnRetest;
	TSpeedButton *sbtnClose;
	TSpeedButton *sbtnResume;
	TTimer *tmrBtnView;
	TCheckBox *chkPointSkip;
	TSpeedButton *sbtnSendLED;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall sbtnRecoveryClick(TObject *Sender);
	void __fastcall sbtnRetestClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall sbtnCloseClick(TObject *Sender);
	void __fastcall sbtnResumeClick(TObject *Sender);
	void __fastcall tmrBtnViewTimer(TObject *Sender);
	void __fastcall sbtnSendLEDClick(TObject *Sender);


private:	// User declarations

	void __fastcall DisplayGlassInfo();


public:		// User declarations
	__fastcall TFrmRestartConfirm(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmRestartConfirm *FrmRestartConfirm;
//---------------------------------------------------------------------------
#endif
