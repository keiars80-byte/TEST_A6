//---------------------------------------------------------------------------

#ifndef uFrmAlarmH
#define uFrmAlarmH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmAlarm : public TForm
{
__published:    // IDE-managed Components
    TPanel *pnTitle;
    TPanel *Panel1;
    TPanel *pnlDate;
    TPanel *Panel2;
    TPanel *Panel3;
    TPanel *pnlCode;
    TPanel *Panel5;
    TListBox *lstMessage;
    TPanel *Panel6;
    TListBox *lstAction;
    TSpeedButton *btnBuzzerOff;
    TPanel *Panel7;
    TPanel *pnlHeavy;
    TSpeedButton *btnEmgRecovery;
    TSpeedButton *btnClose;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall btnBuzzerOffClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall btnEmgRecoveryClick(TObject *Sender);
    void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall FormDestroy(TObject *Sender);


private:    // User declarations


public:     // User declarations
	__fastcall TfrmAlarm(TComponent* Owner);

	void __fastcall Alarm();


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmAlarm *frmAlarm;
//---------------------------------------------------------------------------
#endif
