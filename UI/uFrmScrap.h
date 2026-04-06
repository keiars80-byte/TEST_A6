//---------------------------------------------------------------------------

#ifndef uFrmScrapH
#define uFrmScrapH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmScrap : public TForm
{
__published:    // IDE-managed Components
    TPanel *Panel1;
    TPanel *pnlGlassID;
    TPanel *Panel3;
    TSpeedButton *SpeedButton2;
    TSpeedButton *btnScrap;
    TSpeedButton *SpeedButton3;
	TPanel *Panel2;
	TSpeedButton *SpeedButton1;
	TComboBox *cbReson;
	TRadioGroup *rgScrap;
    void __fastcall btnScrapClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall SpeedButton3Click(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:    // User declarations
public:     // User declarations
    __fastcall TfrmScrap(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmScrap *frmScrap;
//---------------------------------------------------------------------------
#endif
