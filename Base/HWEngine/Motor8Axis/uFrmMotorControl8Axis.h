//---------------------------------------------------------------------------

#ifndef uFrmMotorControl8AxisH
#define uFrmMotorControl8AxisH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmMotorControl8Axis : public TForm
{
__published:	// IDE-managed Components
	TPanel *pnlTopMenu;
	TSpeedButton *sbtnAllStop;
	TSpeedButton *sbtnTwoAxis;
	TSpeedButton *sbtnOpen;
	TSpeedButton *sbtnSet;
	TPanel *pnlMotorBack;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormMouseWheelDown(TObject *Sender, TShiftState Shift, TPoint &MousePos,
          bool &Handled);
	void __fastcall FormMouseWheelUp(TObject *Sender, TShiftState Shift, TPoint &MousePos,
          bool &Handled);
	void __fastcall sbtnAllStopClick(TObject *Sender);
	void __fastcall sbtnTwoAxisClick(TObject *Sender);
	void __fastcall sbtnSetClick(TObject *Sender);
	void __fastcall sbtnOpenClick(TObject *Sender);
private:	// User declarations
	TStringList* LstMotor;
	int          MotorCount;
	int          FMaxShow;

private:
	void ClearData();
	void DisplayMotor();

public:		// User declarations
	__fastcall TFrmMotorControl8Axis(TComponent* Owner);

	void LoadData();
};
//---------------------------------------------------------------------------
extern PACKAGE TFrmMotorControl8Axis *FrmMotorControl8Axis;
//---------------------------------------------------------------------------
#endif
