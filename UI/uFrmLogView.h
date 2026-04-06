//---------------------------------------------------------------------------

#ifndef uFrmLogViewH
#define uFrmLogViewH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>

#include "uLogCommon.h"
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmLogView : public TForm
{
__published:    // IDE-managed Components
    TPageControl *PageControl1;
    TTabSheet *pgEqpLog;
    TTabSheet *pgVision;
    TTabSheet *pgTester;
    TTabSheet *pgIndexer;
    TTabSheet *pgCIM;
    TMemo *memEqp;
    TMemo *memVision;
    TMemo *memTester;
    TMemo *memIndexer;
	TMemo *memCIM;
    TTabSheet *tbAlarmHistory;
    TMemo *memAlarmHistory;
	TTabSheet *tbException;
	TMemo *memException;
	TTabSheet *tbAllLog;
	TMemo *memAllLog;
	TTabSheet *tbMCC;
	TMemo *memMCC;
	TTabSheet *tbTime;
	TMemo *memTime;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
	void __fastcall FormResize(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:    // User declarations
public:     // User declarations
	__fastcall TFrmLogView(TComponent* Owner);
	void SetLogParam(TLogObject *Log, TMemo *LogMemo);
	void SetLogViewDisable(TLogObject *Log);
    void InitPosition();

};
//---------------------------------------------------------------------------
extern PACKAGE TFrmLogView *FrmLogView;
//---------------------------------------------------------------------------
#endif
