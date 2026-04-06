//---------------------------------------------------------------------------

#ifndef uFrmIOBoardH
#define uFrmIOBoardH
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
//---------------------------------------------------------------------------
class TFrmIOBoard : public TForm
{
__published:	// IDE-managed Components
	TAdvStringGrid *adsIOBoard;
	TTimer *tmrIO;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall adsIOBoardButtonClick(TObject *Sender, int ACol, int ARow);
	void __fastcall tmrIOTimer(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall adsIOBoardGetAlignment(TObject *Sender, int ARow, int ACol, TAlignment &HAlign,
          TVAlignment &VAlign);
	void __fastcall adsIOBoardGetEditorType(TObject *Sender, int ACol, int ARow, TEditorType &AEditor);
	void __fastcall adsIOBoardDblClickCell(TObject *Sender, int ARow, int ACol);
	void __fastcall adsIOBoardCanDeleteRow(TObject *Sender, int ARow, bool &CanDelete);



private:	// User declarations
	TStringList* ListIO;
	int          mSlaveNo;

	void InitGrid();
	void LiveCheck();


public:		// User declarations
	__fastcall TFrmIOBoard(TComponent* Owner);

	void InitBoard(int SlvNo);
	void AddIO(String IO);
	TStringList* GetList();

	__property int SlaveNo = { read = mSlaveNo };


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmIOBoard *FrmIOBoard;
//---------------------------------------------------------------------------
#endif
