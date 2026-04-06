//---------------------------------------------------------------------------

#ifndef uFrmMaintModeChangeH
#define uFrmMaintModeChangeH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmModeChange : public TForm
{
__published:	// IDE-managed Components
	TPanel *pnlDoorInterlock;
	TPanel *pnlMaintModeSwitchStatus;
	TTimer *tmrMonitor;
	TSpeedButton *btnModeChange;
	TSpeedButton *btnLock;
	TPageControl *PageControl1;
	TTabSheet *TabSheet1;
	TTabSheet *TabSheet2;
	TPanel *pnlMaintModeSwitch;
	TPanel *pnlMaintDoorInterlock;
	TPanel *pnlMaintDoor;
	TPanel *pnlAutoModeDoor;
	TPanel *pnlAutoDoorInterlock;
	TPanel *pnlAutoModeSwitch;
	void __fastcall tmrMonitorTimer(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall btnLockClick(TObject *Sender);
	void __fastcall btnModeChangeClick(TObject *Sender);
private:	// User declarations
	bool ColorOff;
	int  Mode;

public:		// User declarations
	__fastcall TfrmModeChange(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmModeChange *frmModeChange;
//---------------------------------------------------------------------------
#endif
