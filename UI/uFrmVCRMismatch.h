//---------------------------------------------------------------------------

#ifndef uFrmVCRMismatchH
#define uFrmVCRMismatchH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmVCRMismatch : public TForm
{
__published:	// IDE-managed Components
	TBitBtn *btnOk;
	TBitBtn *BitBtn1;
	TRadioGroup *rgrpOption;
	TPanel *pnTitle;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall btnOkClick(TObject *Sender);
	void __fastcall BitBtn1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TFrmVCRMismatch(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFrmVCRMismatch *FrmVCRMismatch;
//---------------------------------------------------------------------------
#endif
