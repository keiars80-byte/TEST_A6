//---------------------------------------------------------------------------

#ifndef uFrmLogInH
#define uFrmLogInH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.jpeg.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmLogIn : public TForm
{
__published:    // IDE-managed Components
    TImage *imgTitle;
    TPanel *Panel2;
    TPanel *pnlEngId;
    TEdit *edtUserID;
    TPanel *Panel1;
    TEdit *edtPassword;
    TButton *btnLogIn;
    TButton *btnExit;
    TButton *btnLogOut;
	TImage *Image1;
	TButton *btnClose;
    void __fastcall btnLogInClick(TObject *Sender);
    void __fastcall btnExitClick(TObject *Sender);
    void __fastcall edtPasswordKeyDown(TObject *Sender, WORD &Key,
                                       TShiftState Shift);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall btnLogOutClick(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall Image1Click(TObject *Sender);
	void __fastcall btnCloseClick(TObject *Sender);
private:    // User declarations
public:     // User declarations
	__fastcall TfrmLogIn(TComponent* Owner);
public :
	String Type;
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmLogIn *frmLogIn;
//---------------------------------------------------------------------------
#endif
