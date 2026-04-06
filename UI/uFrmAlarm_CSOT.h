//---------------------------------------------------------------------------

#ifndef uFrmAlarm_CSOTH
#define uFrmAlarm_CSOTH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
//---------------------------------------------------------------------------
class TFrmAlarmCSOT : public TForm
{
__published:	// IDE-managed Components
	TAdvStringGrid *grdAlarm;
	TPanel *pnTitle;
	TSpeedButton *btnEmgRecovery;
	TSpeedButton *btnBuzzerOff;
	TSpeedButton *btnClose;
	TMemo *memDescription;
	TPanel *Panel1;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall grdAlarmButtonClick(TObject *Sender, int ACol, int ARow);
	void __fastcall grdAlarmCanEditCell(TObject *Sender, int ARow, int ACol, bool &CanEdit);
	void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall btnBuzzerOffClick(TObject *Sender);
	void __fastcall btnEmgRecoveryClick(TObject *Sender);
	void __fastcall grdAlarmClickCell(TObject *Sender, int ARow, int ACol);



private:	// User declarations


public:		// User declarations
	__fastcall TFrmAlarmCSOT(TComponent* Owner);

   void __fastcall Alarm();


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmAlarmCSOT *FrmAlarmCSOT;
//---------------------------------------------------------------------------
#endif
