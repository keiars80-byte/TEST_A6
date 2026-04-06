//---------------------------------------------------------------------------

#ifndef ufmChuckH
#define ufmChuckH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
#include <ExtCtrls.hpp>
//---------------------------------------------------------------------------
#include "uHWEngineObject.h"
#include "uTCComm.h"

class TfrmTC : public TFrame
{
__published:	// IDE-managed Components
	TPageControl *PageControl1;
	TTabSheet *TabSheet1;
	TLabel *labPV;
	TLabel *labMV;
	TLabel *labSV;
	TPanel *pnlPV;
	TPanel *pnlMV;
	TButton *btnAT;
	TPanel *pnlName;
	TPanel *pnlHPW;
	TPanel *pnlAir;
	TPanel *pnlSV;
	TTabSheet *TabSheet3;
	TGroupBox *gbCal;
	TLabel *Label1;
	TEdit *Edit8;
	TPanel *pnlCalTime;
	TButton *Button1;
	TButton *Button2;
	TEdit *Edit9;
	TTabSheet *TabSheet2;
	TLabel *Label5;
	TLabel *Label6;
	TLabel *Label7;
	TLabel *Label8;
	TLabel *Label9;
	TLabel *Label10;
	TLabel *Label11;
	TPanel *Panel1;
	TEdit *Edit1;
	TButton *Button5;
	TPanel *Panel2;
	TEdit *Edit2;
	TButton *Button6;
	TPanel *Panel3;
	TEdit *Edit3;
	TButton *Button7;
	TPanel *Panel4;
	TEdit *Edit4;
	TButton *Button8;
	TPanel *Panel5;
	TEdit *Edit5;
	TButton *Button9;
	TPanel *Panel6;
	TEdit *Edit6;
	TButton *Button10;
	TPanel *Panel7;
	TEdit *Edit7;
	TButton *Button11;
	TTimer *tmrView;
	TPanel *pnlCPW;
	TLabel *labAT;
	TPanel *pnlAT;
	TEdit *edtSV;
	TButton *btnSV;
	TLabel *Label2;
	TPanel *Panel9;
	TEdit *edtOType;
	TButton *Button12;
	TGroupBox *gbRun;
	TEdit *Edit10;
	TPanel *Panel8;
	TButton *Button3;
	TButton *Button4;
	void __fastcall tmrViewTimer(TObject *Sender);
	void __fastcall Button12Click(TObject *Sender);
	void __fastcall btnSVClick(TObject *Sender);
	void __fastcall pnlAirClick(TObject *Sender);
	void __fastcall pnlCPWClick(TObject *Sender);
	void __fastcall pnlHPWClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmTC(TComponent* Owner);
	int Index;
	void Init(int num);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmTC *frmTC;
//---------------------------------------------------------------------------
#endif
