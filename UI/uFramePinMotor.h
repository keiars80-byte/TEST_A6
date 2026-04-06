//---------------------------------------------------------------------------

#ifndef uFramePinMotorH
#define uFramePinMotorH
//---------------------------------------------------------------------------
#include <Buttons.hpp>
#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfmPinMotor : public TFrame
{
__published:	// IDE-managed Components
	TPanel *pnlPinTitle;
	TPanel *pnPinJogControl;
	TSpeedButton *sbtnPinSpeed;
	TSpeedButton *sbtnPinForward;
	TSpeedButton *sbtnPinBackward;
	TSpeedButton *sbtnPinReady;
	TSpeedButton *sbtnPinSave;
	TSpeedButton *sbtnPinPosSet;
	TSpeedButton *sbtnPinMove;
	TSpeedButton *sbtnPinUpStep;
	TSpeedButton *sbtnPinDownStep;
	TBitBtn *bbtnPinStop;
	TPanel *pnPinFRSpeedMain;
	TTrackBar *tbarPinSpeed;
	TPanel *pnPinPos;
	TEdit *edtPinPosSet;
	TEdit *edtPinStep;
	TPanel *pnlPinStep;
	TPanel *pnPinSpeedDesc;
	TPanel *pnlPinSpeedValue;
	TPanel *pnlPinPos;
	TSpeedButton *SpeedButton1;
	TLabel *lbPinFRN;
	TShape *shpPinNLimit;
	TLabel *lbPinFRP;
	TShape *shpPinPLimit;
	void __fastcall sbtnPinForwardMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
	void __fastcall sbtnPinSpeedClick(TObject *Sender);
	void __fastcall sbtnPinForwardMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
	void __fastcall sbtnPinBackwardMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
	void __fastcall sbtnPinBackwardMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
	void __fastcall tbarPinSpeedChange(TObject *Sender);
	void __fastcall sbtnPinReadyClick(TObject *Sender);
	void __fastcall sbtnPinUpStepClick(TObject *Sender);
	void __fastcall sbtnPinDownStepClick(TObject *Sender);
	void __fastcall bbtnPinStopClick(TObject *Sender);
	void __fastcall sbtnPinSaveClick(TObject *Sender);
	void __fastcall sbtnPinPosSetClick(TObject *Sender);
	void __fastcall sbtnPinMoveClick(TObject *Sender);
	void __fastcall SpeedButton1Click(TObject *Sender);
private:	// User declarations
	void SetPinSpeed();
	String TipMotorName;
public:


public:		// User declarations
	__fastcall TfmPinMotor(TComponent* Owner);
	void LimitCheck();
	void ViewPos();
	void SetMotorName(String name);

};
//---------------------------------------------------------------------------
extern PACKAGE TfmPinMotor *fmPinMotor;
//---------------------------------------------------------------------------
#endif
