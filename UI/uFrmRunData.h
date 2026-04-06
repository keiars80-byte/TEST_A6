//---------------------------------------------------------------------------

#ifndef uFrmRunDataH
#define uFrmRunDataH
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmRunData : public TForm
{
__published:    // IDE-managed Components
    TTimer *tmrRefresh;
	TPanel *Panel1;
	TAdvStringGrid *adsRunData;
	TProgressBar *prgRunProgress;
	TEdit *edtRunPercent;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall adsRunDataGetCellColor(TObject *Sender, int ARow, int ACol,
                                           TGridDrawState AState, TBrush *ABrush, TFont *AFont);
    void __fastcall adsRunDataGetAlignment(TObject *Sender, int ARow, int ACol,
                                           TAlignment &HAlign, TVAlignment &VAlign);
    void __fastcall tmrRefreshTimer(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);


private:    // User declarations


public:     // User declarations
	__fastcall TfrmRunData(TComponent* Owner);
	int AddGrid(TAdvStringGrid *grid, int Count, char *Name, ...);


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmRunData *frmRunData;
//---------------------------------------------------------------------------
#endif
