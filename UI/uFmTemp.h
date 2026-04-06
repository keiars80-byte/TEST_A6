//---------------------------------------------------------------------------

#ifndef uFmTempH
#define uFmTempH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.pngimage.hpp>
//---------------------------------------------------------------------------
class TFmTempHumi : public TFrame
{
__published:	// IDE-managed Components
	TPanel *pnlNum;
	TPanel *pnlPVinfo;
	TPanel *pnlHumidity;
	TImage *imgHumidity;
	TLabel *Label2;
	TPanel *pnlTemp;
	TImage *imgTemp;
	TLabel *Label1;
	TPanel *pnlAlarminfo;
	TPanel *pnlT_WARN;
	TPanel *pnlT_ALARM;
	TPanel *pnlWARN_DVA;
	TPanel *Panel9;
	TPanel *Panel8;
	TPanel *Panel7;
	TTimer *tmrStatus;
	TPanel *pnlStatus;
	void __fastcall tmrStatusTimer(TObject *Sender);
private:	// User declarations
	int Index;
public:		// User declarations
	void Init(int Num);
	__fastcall TFmTempHumi(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFmTempHumi *FmTempHumi;
//---------------------------------------------------------------------------
#endif
