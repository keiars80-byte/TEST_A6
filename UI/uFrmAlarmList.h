//---------------------------------------------------------------------------

#ifndef uFrmAlarmListH
#define uFrmAlarmListH
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmAlarmList : public TForm
{
__published:    // IDE-managed Components
    TPanel *Panel1;
    TSpeedButton *SpeedButton1;
    TAdvStringGrid *adsAlarm;
    TEdit *edtAlarmCode;
    TLabel *Label1;
    TSpeedButton *btnSearch;
	TButton *Button1;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SpeedButton1Click(TObject *Sender);
    void __fastcall btnSearchClick(TObject *Sender);
    void __fastcall edtAlarmCodeKeyDown(TObject *Sender, WORD &Key,
                                        TShiftState Shift);
	void __fastcall Button1Click(TObject *Sender);
private:    // User declarations
public:     // User declarations
    __fastcall TfrmAlarmList(TComponent* Owner);
    void LoadData();

};
//---------------------------------------------------------------------------
extern PACKAGE TfrmAlarmList *frmAlarmList;
//---------------------------------------------------------------------------
#endif
