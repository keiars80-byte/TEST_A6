//---------------------------------------------------------------------------

#ifndef uFrmPMH
#define uFrmPMH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
//---------------------------------------------------------------------------
class TFrmPM : public TForm
{
__published:	// IDE-managed Components
	TLabel *Label6;
	TButton *btnClose;
	void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);


private:	// User declarations


public:		// User declarations
	__fastcall TFrmPM(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmPM *FrmPM;
//---------------------------------------------------------------------------
#endif
