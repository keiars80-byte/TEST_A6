//---------------------------------------------------------------------------

#ifndef uFrmSplashH
#define uFrmSplashH
//---------------------------------------------------------------------------
#include "cgauges.h"
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.jpeg.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------

enum _SplashType
{
    splNone, splLoadProgram, splUnloadProgramPowerOff, splUnloadProgram
};

//---------------------------------------------------------------------------
class TfrmSplash : public TForm
{
__published:    // IDE-managed Components
    TImage *imageArea;
    TLabel *labelProgress;
    TCGauge *cGaugeProgram;
    TLabel *labelTitle;
    TTimer *tmrLoadProgram;
    TTimer *tmrUnloadProgram;
    void __fastcall tmrLoadProgramTimer(TObject *Sender);
    void __fastcall tmrUnloadProgramTimer(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);


private:    // User declarations
	_SplashType splType;
	int Seq;
	int SubSeq;
	String Msg;
	bool Finish;


public:     // User declarations
	__fastcall TfrmSplash(TComponent* Owner, _SplashType ReceiveType );


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmSplash *frmSplash;
//---------------------------------------------------------------------------
#endif
