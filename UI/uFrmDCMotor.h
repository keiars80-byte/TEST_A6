//---------------------------------------------------------------------------

#ifndef uFrmDCMotorH
#define uFrmDCMotorH
//---------------------------------------------------------------------------
#include "uFramePinMotor.h"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.StdCtrls.hpp>

#include "uDCMotorControl.h"
#include <Vcl.Imaging.pngimage.hpp>
//---------------------------------------------------------------------------
class TFrmDCMotor : public TForm
{
__published:	// IDE-managed Components
	TPageControl *pgctrlPinDetect;
	TTabSheet *tbsetPinCtrl;
	TPanel *pnlPinDetectCtrl;
	TSpeedButton *sbtnStop;
	TPanel *pnlPDJogCtrl;
	TSpeedButton *sbtnXNYN;
	TSpeedButton *sbtnYN;
	TSpeedButton *sbtnXPYN;
	TSpeedButton *sbtnXP;
	TSpeedButton *sbtnXYSpeed;
	TSpeedButton *sbtnXN;
	TSpeedButton *sbtnXNYP;
	TSpeedButton *sbtnYP;
	TSpeedButton *sbtnXPYP;
	TRadioGroup *rgpPinSelect;
	TPanel *pnlSpeed;
	TTrackBar *tbarPDSpeed;
	TPanel *pnlPDSpeed;
	TfmPinMotor *fmPinMotorRR;
	TTabSheet *tbsetSpeed;
	TPanel *pnlJogSpeed;
	TPanel *pnlVeryLowtbar;
	TTrackBar *tbarVeryLow;
	TPanel *pnlVeryLow;
	TPanel *pnlVeryLowValue;
	TPanel *pnlLow;
	TPanel *pnlLowValue;
	TPanel *pnlLowtbar;
	TTrackBar *tbarLow;
	TPanel *pnlMid;
	TPanel *pnlMidValue;
	TPanel *pnlMidtbar;
	TTrackBar *tbarMid;
	TPanel *pnlHigh;
	TPanel *pnlHighValue;
	TPanel *pnlHightbar;
	TTrackBar *tbarHigh;
	TTabSheet *tbsetDirection;
	TPanel *pnlDirection;
	TPanel *pnlFLXP;
	TComboBox *cboxFLXP;
	TComboBox *cboxFLNO;
	TPanel *pnlFLYP;
	TComboBox *cboxFLYP;
	TPanel *pnlFRXP;
	TComboBox *cboxFRXP;
	TPanel *pnlFRYP;
	TComboBox *cboxFRYP;
	TComboBox *cboxFRNO;
	TPanel *pnlRLXP;
	TComboBox *cboxRLXP;
	TPanel *pnlRLYP;
	TComboBox *cboxRLYP;
	TComboBox *cboxRLNO;
	TPanel *pnlRRXP;
	TComboBox *cboxRRXP;
	TPanel *pnlRRYP;
	TComboBox *cboxRRYP;
	TComboBox *cboxRRNO;
	TPanel *pnlMenuBar;
	TSpeedButton *sbtnSave;
	TSpeedButton *sbtnLoad;
	TSpeedButton *sbtnClose;
	TTimer *tmrdpy;
	TTabSheet *TabSheet1;
	TButton *Button1;
	TButton *Button2;
	TButton *Button3;
	TButton *Button4;
	TPanel *Panel5;
	TPanel *Panel6;
	TComboBox *cboxLRA_Time;
	TComboBox *cboxLRA_Intensity;
	TfmPinMotor *fmPinMotorFR;
	TTabSheet *tabPinAdjust;
	TPanel *Panel7;
	TSpeedButton *sbtnPinAdjustSave;
	TSpeedButton *sbtnPinAdjustLoad;
	TSpeedButton *sbtnPinAdjustClose;
	TRadioGroup *rgrpPinAdjustHead;
	TGroupBox *GroupBox1;
	TPanel *pnlFLCReady;
	TPanel *Panel8;
	TEdit *edtCameraReady;
	TEdit *edtProbeReady;
	TSpeedButton *sbtnSetCameraReady;
	TSpeedButton *sbtnMoveCameraReady;
	TSpeedButton *sbtnMoveProbeReady;
	TSpeedButton *sbtnSetProbeReady;
	TEdit *edtIlluminatorValue;
	TPanel *Panel9;
	TGroupBox *GroupBox18;
	TCheckBox *chkFocusEnabled;
	TPanel *Panel10;
	TPanel *Panel11;
	TEdit *edtSearchFailRetry;
	TSpeedButton *sbtnSetDefaultPos;
	TSpeedButton *sbtnStartAutoAdjust;
	TSpeedButton *sbtnPinLightOff;
	TSpeedButton *sbtnPinLightOn;
	TSpeedButton *sbtnPinAdjustStop;
	TPanel *Panel12;
	TEdit *edtVisionRecipe;
	TEdit *edtFocusStep;
	TPanel *Panel13;
	TGroupBox *GroupBox2;
	TEdit *edtSearchRangeStartX;
	TEdit *edtSearchRangeEndX;
	TEdit *edtSearchRangeStartY;
	TEdit *edtSearchRangeEndY;
	TPanel *Panel14;
	TPanel *Panel15;
	TPanel *Panel16;
	TPanel *Panel17;
	TGroupBox *GroupBox3;
	TEdit *edtModelRangeStartX;
	TEdit *edtModelRangeEndX;
	TEdit *edtModelRangeStartY;
	TEdit *edtModelRangeEndY;
	TPanel *Panel18;
	TPanel *Panel19;
	TPanel *Panel20;
	TPanel *Panel21;
	TfmPinMotor *fmPinMotorFL;
	TfmPinMotor *fmPinMotorRL;
	TPanel *Panel1;
	TPanel *Panel3;
	TPanel *Panel2;
	TSpeedButton *sbtnYN_T;
	TSpeedButton *sbtntiltSpeed;
	TSpeedButton *sbtnYP_T;
	TImage *Image1;
	TImage *Image2;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall tbarPDSpeedChange(TObject *Sender);
	void __fastcall sbtnSaveClick(TObject *Sender);
	void __fastcall sbtnLoadClick(TObject *Sender);
	void __fastcall sbtnCloseClick(TObject *Sender);
	void __fastcall rgpPinSelectClick(TObject *Sender);
	void __fastcall sbtnXYSpeedClick(TObject *Sender);
	void __fastcall sbtnXNYNMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
	void __fastcall sbtnXNYNMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
	void __fastcall tbarVeryLowChange(TObject *Sender);
	void __fastcall tmrdpyTimer(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
	void __fastcall Button3Click(TObject *Sender);
	void __fastcall Button4Click(TObject *Sender);
	void __fastcall sbtnSetDefaultPosClick(TObject *Sender);
	void __fastcall rgrpPinAdjustHeadClick(TObject *Sender);
	void __fastcall sbtnPinLightOnClick(TObject *Sender);
	void __fastcall sbtnPinLightOffClick(TObject *Sender);
	void __fastcall sbtnStartAutoAdjustClick(TObject *Sender);
	void __fastcall sbtnPinAdjustSaveClick(TObject *Sender);
	void __fastcall sbtnPinAdjustLoadClick(TObject *Sender);
	void __fastcall sbtnSetCameraReadyClick(TObject *Sender);
	void __fastcall sbtnSetProbeReadyClick(TObject *Sender);
	void __fastcall sbtnMoveCameraReadyClick(TObject *Sender);
	void __fastcall sbtnMoveProbeReadyClick(TObject *Sender);
	void __fastcall sbtnPinAdjustStopClick(TObject *Sender);
	void __fastcall sbtnStopClick(TObject *Sender);


private:	// User declarations
	void PinDetectIniRead();
	void InitializeUI();
	void PinJogMove(TObject* Sender);

	// Kevin 2015.09.07 : Pin Auto Adjust
	E_PIN_AXIS mSelectHead;
	void SelectHead();
	void PinAdjustIniRead();
	void PinAdjustIniWrite();


public:		// User declarations
	__fastcall TFrmDCMotor(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmDCMotor *FrmDCMotor;
//---------------------------------------------------------------------------
#endif
