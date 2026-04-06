//---------------------------------------------------------------------------

#ifndef uFrmJobMonitorH
#define uFrmJobMonitorH
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>

#include "uJobData.h"
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmJobMonitor : public TForm
{
__published:	// IDE-managed Components
	TPanel *Panel2;
	TSpeedButton *btnClose;
	TPanel *Panel1;
	TAdvStringGrid *grdJob;
	TTimer *tmrMonitoring;
	TSpeedButton *sbtnJobControl;
	TEdit *edtFindJob;
	TSpeedButton *sbtnFindJob;
	void __fastcall grdJobDblClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall tmrMonitoringTimer(TObject *Sender);
	void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall sbtnJobControlClick(TObject *Sender);
	void __fastcall sbtnFindJobClick(TObject *Sender);
	void __fastcall edtFindJobKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);



private:	// User declarations
	TStringList *stList;

	String sOldFindStr;
	bool   bFind;

	void InitGrid();
	void LoadData();
	void SaveData();


public:		// User declarations
	__fastcall TFrmJobMonitor(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmJobMonitor *FrmJobMonitor;
//---------------------------------------------------------------------------
#endif
