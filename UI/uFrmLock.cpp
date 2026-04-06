//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmLock.h"

#include "uFrmLogIn.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmLock *frmLock;
//---------------------------------------------------------------------------
__fastcall TfrmLock::TfrmLock(TComponent* Owner)
    : TForm(Owner)
{
	this->WindowState = wsMaximized ;
	Type = 0;
}
//---------------------------------------------------------------------------
void __fastcall TfrmLock::FormShow(TObject *Sender)
{
	Image1->Picture->LoadFromFile("Image\\Lock.jpg");
}
//---------------------------------------------------------------------------
void __fastcall TfrmLock::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmLock = NULL;
}
//---------------------------------------------------------------------------
void __fastcall TfrmLock::FormResize(TObject *Sender)
{
    btnClose->Left = this->Width - btnClose->Width - 10;
}
//---------------------------------------------------------------------------
void __fastcall TfrmLock::btnCloseClick(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmLock::FormCloseQuery(TObject *Sender, bool &CanClose)
{
    frmLogIn = new TfrmLogIn(Application);
	frmLogIn->ShowModal();

	String Type = frmLogIn->Type;

	if (Type == "0")
	{
		//return ;
	}
	else if (Type == "1")
	{

	}
	else
	{
		CanClose = true;
	}

	delete frmLogIn;
	return;

}
//---------------------------------------------------------------------------

