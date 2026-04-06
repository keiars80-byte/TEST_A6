//---------------------------------------------------------------------------

#ifndef uFrmVCRReadingFailH
#define uFrmVCRReadingFailH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmVCRReadingFail : public TForm
{
__published:	// IDE-managed Components
	TLabeledEdit *lbledtVCRKeyIn;
	TBitBtn *btnOk;
	TBitBtn *BitBtn1;
	TPanel *pnTitle;
	TButton *Button1;
	void __fastcall BitBtn1Click(TObject *Sender);
	void __fastcall btnOkClick(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall Button1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TFrmVCRReadingFail(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFrmVCRReadingFail *FrmVCRReadingFail;
//---------------------------------------------------------------------------
#endif
