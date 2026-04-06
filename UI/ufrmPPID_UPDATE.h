//---------------------------------------------------------------------------

#ifndef ufrmPPID_UPDATEH
#define ufrmPPID_UPDATEH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmPPIDUpdate : public TForm
{
__published:	// IDE-managed Components
	TButton *btnUpdate;
	TPanel *pnlMsg;
	TTimer *tmrUpdate;
	void __fastcall btnUpdateClick(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmPPIDUpdate(TComponent* Owner);

	void ppid_update();
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmPPIDUpdate *frmPPIDUpdate;
//---------------------------------------------------------------------------
#endif
