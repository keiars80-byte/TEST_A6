//---------------------------------------------------------------------------

#ifndef uFrmPLCMap_HistoryH
#define uFrmPLCMap_HistoryH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.jpeg.hpp>
#include <Vcl.Imaging.pngimage.hpp>
//---------------------------------------------------------------------------
class TfrmPLCMap_History : public TForm
{
__published:	// IDE-managed Components
	TEdit *edtInfo;
	TButton *btnAdd;
	TButton *btndelete;
	TListBox *lbPLC;
	TImage *Image1;
	void __fastcall btnAddClick(TObject *Sender);
	void __fastcall btndeleteClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:	// User declarations
public:		// User declarations
	TStringList* PLC_HIS;

	String PLC_HIS_PATH;

	void Load_PLC();
	void Save_PLC();
	__fastcall TfrmPLCMap_History(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmPLCMap_History *frmPLCMap_History;
//---------------------------------------------------------------------------
#endif
