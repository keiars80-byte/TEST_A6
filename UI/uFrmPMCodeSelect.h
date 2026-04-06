//---------------------------------------------------------------------------

#ifndef uFrmPMCodeSelectH
#define uFrmPMCodeSelectH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmPMCodeSelect : public TForm
{
__published:	// IDE-managed Components
	TRadioGroup *rgPMCode;
	TButton *btnCancel;
	TButton *btnOK;
	void __fastcall btnOKClick(TObject *Sender);
	void __fastcall btnCancelClick(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:	// User declarations
public:		// User declarations
	__fastcall TFrmPMCodeSelect(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFrmPMCodeSelect *FrmPMCodeSelect;
//---------------------------------------------------------------------------
#endif
