//---------------------------------------------------------------------------

#ifndef uFrmVCRKeyInH
#define uFrmVCRKeyInH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmVCRKeyIn : public TForm
{
__published:    // IDE-managed Components
    TTimer *tmrKeyInTimeOut;
    TBitBtn *btnOk;
    TBitBtn *btnCancel;
    TBitBtn *BitBtn1;
	TLabel *Label1;
	TEdit *edtUserVCRCode;
	TLabel *Label3;
	TEdit *edtVCRCode;
	TLabel *Label2;
	TEdit *edtHostGlassId;
	TSpeedButton *sbtnSource;
    void __fastcall btnOkClick(TObject *Sender);
    void __fastcall tmrKeyInTimeOutTimer(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall btnCancelClick(TObject *Sender);
    void __fastcall BitBtn1Click(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
	void __fastcall sbtnSourceClick(TObject *Sender);
private:    // User declarations
    int StatusBackup ;
public:     // User declarations
    __fastcall TFrmVCRKeyIn(TComponent* Owner);
public :
    String GlassID;

};
//---------------------------------------------------------------------------
extern PACKAGE TFrmVCRKeyIn *FrmVCRKeyIn;
//---------------------------------------------------------------------------
#endif
