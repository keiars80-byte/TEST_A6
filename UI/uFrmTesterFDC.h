//---------------------------------------------------------------------------

#ifndef uFrmTesterFDCH
#define uFrmTesterFDCH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmTesterFDC : public TForm
{
__published:	// IDE-managed Components
	TPanel *Panel1;
	TLabel *Label1;
	TTimer *Timer1;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall Timer1Timer(TObject *Sender);
private:	// User declarations
	void InitializeUI();
	int tmp;
public:		// User declarations
	__fastcall TFrmTesterFDC(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFrmTesterFDC *FrmTesterFDC;
//---------------------------------------------------------------------------
#endif
