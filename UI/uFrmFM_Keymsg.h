//---------------------------------------------------------------------------

#ifndef uFrmFM_KeymsgH
#define uFrmFM_KeymsgH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmPMKeyMsg : public TForm
{
__published:	// IDE-managed Components
	TButton *btnClose;
	TPanel *Panel1;
	void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmPMKeyMsg(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmPMKeyMsg *frmPMKeyMsg;
//---------------------------------------------------------------------------
#endif
