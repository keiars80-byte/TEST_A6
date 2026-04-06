//---------------------------------------------------------------------------

#ifndef uFrmCycleTestH
#define uFrmCycleTestH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>

#include "uJobDataList.h"
//---------------------------------------------------------------------------
class TfrmCycleTest : public TForm
{
__published:    // IDE-managed Components
    TPageControl *PageControl1;
	TTabSheet *TabSheet1;
    TButton *Button1;
    TButton *Button2;
    TTimer *tmrRun;
    TCheckBox *chkShutterOpen;
    TCheckBox *chkStagePush;
    TCheckBox *chkLiftUp;
    TCheckBox *chkLiftDown;
    TCheckBox *chkStagePull;
    TCheckBox *chkShutterClose;
    TEdit *edtMax;
    TLabel *Label1;
    TLabel *Label2;
    TEdit *edtCount;
	TCheckBox *chkPreAlign;
	TCheckBox *chkVisionTest;
	TEdit *Edit1;
	TEdit *Edit2;
	TEdit *Edit3;
	TEdit *Edit4;
	TButton *Button3;
	TButton *Button4;
	TEdit *Edit5;
	TEdit *Edit6;
	TLabel *Label3;
	TEdit *Edit7;
	TLabel *Label4;
	TRadioGroup *rgHead;
    void __fastcall tmrRunTimer(TObject *Sender);
    void __fastcall Button1Click(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall Button3Click(TObject *Sender);
	void __fastcall Button4Click(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);


private:    // User declarations
	TStringList *JobList;
	int MaxCount;
	int Current;
	int Seq;
	int index;

	double TimeStamp;
	double Delay;

	double visiontestx1;
    double visiontesty1;
    double visiontestx2;
    double visiontesty2;
	int    vtdelay;
    String vheadx;
    String vheady;

	void SetTimeOut(int Time);
	bool CheckTimeOut();


public:     // User declarations
	__fastcall TfrmCycleTest(TComponent* Owner);

	void _fastcall VisionTest2(_JobData* JData);

};


//---------------------------------------------------------------------------
extern PACKAGE TfrmCycleTest *frmCycleTest;
//---------------------------------------------------------------------------
#endif
