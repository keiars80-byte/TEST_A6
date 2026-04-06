//---------------------------------------------------------------------------

#ifndef ufrmUserManagerH
#define ufrmUserManagerH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmUserManager : public TForm
{
__published:    // IDE-managed Components
    TPageControl *PageControl1;
    TTabSheet *tbPassword;
    TPanel *pnlEngId;
    TEdit *edtUserID;
    TPanel *Panel1;
    TEdit *edtPassword;
    TButton *Button1;
    TPanel *Panel2;
    TEdit *edtConfirm;
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
private:    // User declarations
    //THyperGrid *HUserInfo;

public:     // User declarations
    __fastcall TfrmUserManager(TComponent* Owner);
	//void InitGrid();
	//void LoadData();

};
//---------------------------------------------------------------------------
extern PACKAGE TfrmUserManager *frmUserManager;
//---------------------------------------------------------------------------
#endif
