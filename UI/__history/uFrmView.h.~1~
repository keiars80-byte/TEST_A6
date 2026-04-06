//---------------------------------------------------------------------------

#ifndef uFrmViewH
#define uFrmViewH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.Menus.hpp>

#include "uFrmStageOperation.h"
#include "uFrmEtcStatus.h"
#include "uFrmStageNavigator.h"
#include "uFrmSensorStatus.h"
#include "ufrmClampSensor.h"

//---------------------------------------------------------------------------
class TfrmView : public TForm
{
__published:    // IDE-managed Components
	TPageControl *PageControl1;
    TTabSheet *tbStage;
    TTabSheet *tbNavigator;
    TTabSheet *tbFlow;
    TPopupMenu *PopupMenu1;
    TMenuItem *SetDefault1;
    TTabSheet *tbEtc;
    TTabSheet *TabSheet2;
	TTabSheet *tbSensorStatus;
	TTabSheet *tbClampSensor;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall SetDefault1Click(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormDestroy(TObject *Sender);
	void __fastcall PageControl1Change(TObject *Sender);


private:    // User declarations
    TfrmStageOperation          *ViewStage;
	TfrmEtcStatus               *ViewEtcStatus;
	TfrmStageNavigator          *ViewNavigator;
	TfrmSensorStatus            *ViewSensorStatus;
	TfrmClampIOMap				*ViewClampIOMap;

	void InitView();
	void SaveView();
	int DefaultPageIndex;


public:     // User declarations
	__fastcall TfrmView(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmView *frmView1;
extern PACKAGE TfrmView *frmView2;
//---------------------------------------------------------------------------
#endif
