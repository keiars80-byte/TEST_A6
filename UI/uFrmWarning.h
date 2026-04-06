//---------------------------------------------------------------------------

#ifndef uFrmWarningH
#define uFrmWarningH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmWarning : public TForm
{
__published:    // IDE-managed Components
    TPanel *pnTitle;
    TPanel *Panel1;
    TSpeedButton *btnClose;
    TPanel *pnlDate;
    TPanel *Panel2;
    TPanel *Panel3;
    TPanel *pnlCode;
    TPanel *Panel4;
    TListBox *lstMessage;
    TPanel *Panel5;
    TListBox *lstAction;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall btnCloseClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:    // User declarations
public:     // User declarations
    __fastcall TfrmWarning(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmWarning *frmWarning;
//---------------------------------------------------------------------------
#endif
