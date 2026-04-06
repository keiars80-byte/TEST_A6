//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ufrmLostGlass.h"

#include "uDMCIMComm.h"

#include "uLanguageConvertor.h"  // Kevin add : Language convertor
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGlassButton"
#pragma link "AdvGlassButton"
#pragma link "AdvEdit"
#pragma resource "*.dfm"
TfrmLostGlass *frmLostGlass;
//---------------------------------------------------------------------------
__fastcall TfrmLostGlass::TfrmLostGlass(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TfrmLostGlass::FormShow(TObject *Sender)
{
	rgrpRequestType->ItemIndex = 0;

	edtGlassCodeLotNo->Enabled = true;
	edtGlassCodeSlotNo->Enabled = true;
	edtGlassID->Enabled = false;

	edtGlassCodeLotNo->Text = "";
	edtGlassCodeSlotNo->Text = "";
	edtGlassID->Text = "";

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void __fastcall TfrmLostGlass::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmLostGlass = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmLostGlass::btnRequestClick(TObject *Sender)
{
	if( rgrpRequestType->ItemIndex == 0 )
	{
		if( edtGlassCodeLotNo->Text == "" || edtGlassCodeSlotNo->Text == "" )
		{
			MessageDlg("Glass Code is empty.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}

		String tmp = edtGlassCodeLotNo->Text + "," + edtGlassCodeSlotNo->Text;
		DMCIMComm->FireEvent("LOST_GLASS_DATA_REQUEST","P",tmp);
	}
	else if( rgrpRequestType->ItemIndex == 1 )
	{
		if( edtGlassID->Text == "" )
		{
			MessageDlg("Glass ID is empty.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
		DMCIMComm->FireEvent("LOST_GLASS_DATA_REQUEST","I",edtGlassID->Text);
	}
}
//---------------------------------------------------------------------------


void __fastcall TfrmLostGlass::btnCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmLostGlass::rgrpRequestTypeClick(TObject *Sender)
{
	if( rgrpRequestType->ItemIndex == 0 )
	{
		edtGlassCodeLotNo->Enabled = true;
		edtGlassCodeSlotNo->Enabled = true;
		edtGlassID->Enabled = false;
	}
	else if( rgrpRequestType->ItemIndex == 1 )
	{
		edtGlassCodeLotNo->Enabled = false;
		edtGlassCodeSlotNo->Enabled = false;
		edtGlassID->Enabled = true;
    }
}
//---------------------------------------------------------------------------

