//---------------------------------------------------------------------------

#ifndef uFrmMessageDlgH
#define uFrmMessageDlgH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
//---------------------------------------------------------------------------
class TFrmMessageDlg : public TForm
{
__published:	// IDE-managed Components
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:	// User declarations
public:		// User declarations
	__fastcall TFrmMessageDlg(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFrmMessageDlg *FrmMessageDlg;
//---------------------------------------------------------------------------
#endif
