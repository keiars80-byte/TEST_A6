//---------------------------------------------------------------------------

#ifndef uFrmIORemoveH
#define uFrmIORemoveH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmIORemove : public TForm
{
__published:	// IDE-managed Components
	TPanel *Panel1;
	TButton *btnSet;
	TPanel *Panel2;
	TComboBox *cboxBoardName;
	void __fastcall btnSetClick(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);


private:	// User declarations
	void RenewBoardList();


public:		// User declarations
	__fastcall TFrmIORemove(TComponent* Owner);

	int BoardNo;


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmIORemove *FrmIORemove;
//---------------------------------------------------------------------------
#endif
