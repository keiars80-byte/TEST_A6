//---------------------------------------------------------------------------

#ifndef uFrmPM_KRH
#define uFrmPM_KRH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.jpeg.hpp>
//---------------------------------------------------------------------------
class TfrmPM_KR : public TForm
{
__published:	// IDE-managed Components
	TButton *btnClose;
	TImage *imgPM;
	TButton *btnMaintOn;
	TButton *btnClose_tmp;
	void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall btnMaintOnClick(TObject *Sender);
	void __fastcall btnClose_tmpClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmPM_KR(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmPM_KR *frmPM_KR;
//---------------------------------------------------------------------------
#endif
