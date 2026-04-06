//---------------------------------------------------------------------------

#ifndef uFrmLockH
#define uFrmLockH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmLock : public TForm
{
__published:    // IDE-managed Components
    TImage *Image1;
    TSpeedButton *btnClose;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormResize(TObject *Sender);
    void __fastcall btnCloseClick(TObject *Sender);
    void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
private:    // User declarations
public:     // User declarations
    __fastcall TfrmLock(TComponent* Owner);
public :
	String Type;
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmLock *frmLock;
//---------------------------------------------------------------------------
#endif
