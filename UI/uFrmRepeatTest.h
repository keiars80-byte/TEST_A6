//---------------------------------------------------------------------------

#ifndef uFrmRepeatTestH
#define uFrmRepeatTestH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmRepeatTest : public TForm
{
__published:	// IDE-managed Components
	TEdit *edtDelay;
	TLabel *Label1;
	TEdit *edtCount;
	TLabel *Label2;
	TButton *Button2;
	TButton *Button3;
	TButton *Button5;
	TButton *Button6;
	TButton *Button7;
	TButton *sbtnStop;
	TPanel *pnlCount;
	TTimer *tmrRun;
	TTimer *tmrRun2;
	TButton *Button1;
	TButton *Button4;
	TButton *Button8;
	TButton *Button9;
	TButton *Button10;
	TButton *Button11;
	TButton *Button12;
	TButton *Button13;
	TButton *Button14;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall sbtnStopClick(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
	void __fastcall Button3Click(TObject *Sender);
	void __fastcall Button6Click(TObject *Sender);
	void __fastcall Button7Click(TObject *Sender);
	void __fastcall Button5Click(TObject *Sender);
	void __fastcall tmrRunTimer(TObject *Sender);
	void __fastcall tmrRun2Timer(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall Button4Click(TObject *Sender);
	void __fastcall Button8Click(TObject *Sender);
	void __fastcall Button9Click(TObject *Sender);
	void __fastcall Button10Click(TObject *Sender);
	void __fastcall Button11Click(TObject *Sender);
	void __fastcall Button12Click(TObject *Sender);
	void __fastcall Button13Click(TObject *Sender);
	void __fastcall Button14Click(TObject *Sender);


private:	// User declarations

	TStringList *JobList;
	int MaxCount;
	int Current;
	int Seq;
	int index;

	double TimeStamp;
	double Delay;

	void SetTimeOut(int Time);
	bool CheckTimeOut();


public:		// User declarations
	__fastcall TFrmRepeatTest(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmRepeatTest *FrmRepeatTest;
//---------------------------------------------------------------------------
#endif
