//---------------------------------------------------------------------------

#ifndef uFrmStartOptionH
#define uFrmStartOptionH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmStartOption : public TForm
{
__published:	// IDE-managed Components
	TCheckBox *chkWithoutIOReset;
	TCheckBox *chkSimulationMode;
	TButton *btnStart;
	TCheckBox *chkVisionPass;
	TCheckBox *chkGlassCheckPass;
	TCheckBox *chkFastSimulation;
	TCheckBox *chkGlassSimulation;
	TCheckBox *chkTesterPass;
	TRadioGroup *rdgGlassPassType;
	TCheckBox *chkInitializePass;
	void __fastcall btnStartClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall chkFastSimulationClick(TObject *Sender);
	void __fastcall chkSimulationModeClick(TObject *Sender);
	void __fastcall chkGlassCheckPassClick(TObject *Sender);
	void __fastcall chkGlassSimulationClick(TObject *Sender);
	void __fastcall chkWithoutIOResetClick(TObject *Sender);
	void __fastcall chkTesterPassClick(TObject *Sender);


private:	// User declarations


public:		// User declarations
	__fastcall TFrmStartOption(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmStartOption *FrmStartOption;
//---------------------------------------------------------------------------
#endif
