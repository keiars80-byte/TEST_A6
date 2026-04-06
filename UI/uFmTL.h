//---------------------------------------------------------------------------

#ifndef uFmTLH
#define uFmTLH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TfmTL : public TFrame
{
__published:	// IDE-managed Components
	TLabel *Label1;
	TLabel *Label2;
	TLabel *Label3;
	TLabel *Label4;
	TLabel *Label5;
	TLabel *Label6;
	TLabel *Label7;
	TLabel *Label8;
	TLabel *Label9;
	TPanel *pnlMode;
	TPanel *pnlSensor;
	TPanel *pnlPower;
	TPanel *pnlBit;
	TPanel *pnlRange;
	TEdit *edtMode;
	TEdit *edtSensor;
	TEdit *edtPower;
	TEdit *edtBit;
	TEdit *edtRange;
	TPanel *pnlIVL;
	TEdit *edtIVL;
	TPanel *pnlMax;
	TEdit *edtMax;
	TButton *Button1;
	TButton *Button2;
	TButton *Button3;
	TButton *Button4;
	TButton *Button5;
	TButton *Button6;
	TButton *Button7;
	TPanel *pnlName;
	TButton *Button9;
	TEdit *edtPowlevel;
	TButton *Button8;
	TEdit *edtsafeCount;
	TPanel *pnlSafeCount;
	TPanel *pnlPowLevel;
	TTimer *tmrView;
	void __fastcall tmrViewTimer(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
	void __fastcall Button3Click(TObject *Sender);
	void __fastcall Button4Click(TObject *Sender);
	void __fastcall Button5Click(TObject *Sender);
	void __fastcall Button6Click(TObject *Sender);
	void __fastcall Button7Click(TObject *Sender);
	void __fastcall Button8Click(TObject *Sender);
	void __fastcall Button9Click(TObject *Sender);


private:	// User declarations


public:		// User declarations
	__fastcall TfmTL(TComponent* Owner);

	int Index;
	void Init(int num);


};
//---------------------------------------------------------------------------
extern PACKAGE TfmTL *fmTL;
//---------------------------------------------------------------------------
#endif
