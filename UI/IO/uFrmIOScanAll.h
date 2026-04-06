//---------------------------------------------------------------------------

#ifndef uFrmIOScanAllH
#define uFrmIOScanAllH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmIOScanAll : public TForm
{
__published:	// IDE-managed Components
	TSpeedButton *sbtnIOScan;
	TListBox *lboxIOBoardList;
	TComboBox *cboxBoardType;
	TPanel *Panel3;
	TButton *btnSet;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall sbtnIOScanClick(TObject *Sender);
	void __fastcall btnSetClick(TObject *Sender);


private:	// User declarations


public:		// User declarations
	__fastcall TFrmIOScanAll(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmIOScanAll *FrmIOScanAll;
//---------------------------------------------------------------------------
#endif
