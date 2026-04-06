//---------------------------------------------------------------------------

#ifndef uFrmIOAddH
#define uFrmIOAddH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>

#include "uIOList.h"
//---------------------------------------------------------------------------
class TFrmIOAdd : public TForm
{
__published:	// IDE-managed Components
	TPanel *Panel1;
	TButton *btnAdd;
	TPanel *Panel2;
	TEdit *edtBoardNo;
	TComboBox *cboxBoardType;
	TPanel *Panel3;
	void __fastcall btnAddClick(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);

private:	// User declarations

public:		// User declarations
	__fastcall TFrmIOAdd(TComponent* Owner);

	int BoardNo;
	_IOBoardType BoardType;


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmIOAdd *FrmIOAdd;
//---------------------------------------------------------------------------
#endif
