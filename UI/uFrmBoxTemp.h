//---------------------------------------------------------------------------

#ifndef uFrmBoxTempH
#define uFrmBoxTempH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmBoxTemp : public TForm
{
__published:	// IDE-managed Components
	TPanel *pnlMsg;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmBoxTemp(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmBoxTemp *frmBoxTemp;
//---------------------------------------------------------------------------
#endif
