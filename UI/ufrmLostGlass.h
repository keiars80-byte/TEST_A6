//---------------------------------------------------------------------------

#ifndef ufrmLostGlassH
#define ufrmLostGlassH
//---------------------------------------------------------------------------
#include "AdvGlassButton.hpp"
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
#include "AdvEdit.hpp"
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TfrmLostGlass : public TForm
{
__published:	// IDE-managed Components
	TPanel *Panel1;
	TSpeedButton *btnRequest;
	TSpeedButton *btnClose;
	TPanel *Panel3;
	TPanel *Panel4;
	TAdvEdit *edtGlassCodeLotNo;
	TPanel *Panel6;
	TPanel *Panel7;
	TAdvEdit *edtGlassID;
	TRadioGroup *rgrpRequestType;
	TPanel *Panel2;
	TPanel *Panel5;
	TAdvEdit *edtGlassCodeSlotNo;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall btnRequestClick(TObject *Sender);
	void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall rgrpRequestTypeClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmLostGlass(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmLostGlass *frmLostGlass;
//---------------------------------------------------------------------------
#endif
