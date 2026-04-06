	//---------------------------------------------------------------------------

#ifndef ufmHCH
#define ufmHCH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfmHC : public TFrame
{
__published:	// IDE-managed Components
	TPageControl *PageControl1;
	TTabSheet *TabSheet1;
	TTabSheet *TabSheet2;
	TLabel *labPV;
	TLabel *labMV;
	TLabel *labAT;
	TPanel *pnlPV;
	TPanel *pnlMV;
	TPanel *pnlAT;
	TButton *btnAT;
	TPanel *pnlName;
	TTimer *tmrView;
	TLabel *Label5;
	TPanel *Panel1;
	TEdit *Edit1;
	TButton *Button5;
	TLabel *Label6;
	TPanel *Panel2;
	TEdit *Edit2;
	TButton *Button6;
	TLabel *Label7;
	TPanel *Panel3;
	TEdit *Edit3;
	TButton *Button7;
	TLabel *Label8;
	TPanel *Panel4;
	TEdit *Edit4;
	TButton *Button8;
	TLabel *Label9;
	TPanel *Panel5;
	TEdit *Edit5;
	TButton *Button9;
	TLabel *Label10;
	TPanel *Panel6;
	TEdit *Edit6;
	TButton *Button10;
	TLabel *Label11;
	TPanel *Panel7;
	TEdit *Edit7;
	TButton *Button11;
	TPanel *pnlPW;
	TPanel *pnlAir;
	TGroupBox *gbRun;
	TEdit *edtTargetTemp;
	TPanel *pnlRunningTime;
	TButton *btnRunStart;
	TButton *btnRunStop;
	TPanel *pnlSV;
	TEdit *edtSV;
	TButton *btnSV;
	TLabel *labSV;
	TPanel *pnlRealPV;
	TCheckBox *cboxBLGlass;
	void __fastcall tmrViewTimer(TObject *Sender);
	void __fastcall pnlPWClick(TObject *Sender);
	void __fastcall pnlAirClick(TObject *Sender);
	void __fastcall btnSVClick(TObject *Sender);
	void __fastcall btnATClick(TObject *Sender);
	void __fastcall btnRunStartClick(TObject *Sender);
	void __fastcall btnRunStopClick(TObject *Sender);


private:	// User declarations

	String HeadName;
	TDateTime StartTime;
	bool   StartFlag;

public:		// User declarations
	__fastcall TfmHC(TComponent* Owner);
	int Index;
	void Init(int num);

};
//---------------------------------------------------------------------------
extern PACKAGE TfmHC *fmHC;
//---------------------------------------------------------------------------
#endif
