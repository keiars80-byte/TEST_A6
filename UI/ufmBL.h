//---------------------------------------------------------------------------

#ifndef ufmBLH
#define ufmBLH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfmBL : public TFrame
{
__published:	// IDE-managed Components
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
	TLabel *Label1;
	TLabel *Label2;
	TLabel *Label3;
	TLabel *Label4;
	TLabel *Label5;
	TLabel *Label6;
	TPanel *pnlIVL;
	TEdit *edtIVL;
	TLabel *Label7;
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
	TTimer *tmrView;
	TButton *Button9;
	TLabel *Label8;
	TLabel *Label9;
	TEdit *edtPowlevel;
	TButton *Button8;
	TEdit *edtsafeCount;
	TPanel *pnlSafeCount;
	TPanel *pnlPowLevel;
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
	__fastcall TfmBL(TComponent* Owner);

	int Index;
	void Init(int num);


};
//---------------------------------------------------------------------------
extern PACKAGE TfmBL *fmBL;
//---------------------------------------------------------------------------
#endif
