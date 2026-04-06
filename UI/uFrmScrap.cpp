//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmScrap.h"

#include "uDMCIMComm.h"

#include "uCommon.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include "uXMLRunData.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmScrap *frmScrap;

//---------------------------------------------------------------------------

__fastcall TfrmScrap::TfrmScrap(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TfrmScrap::btnScrapClick(TObject *Sender)
{
	if( DMCIMComm->Connected == false )
	{
		MessageDlg("CIM Agent is not connected.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	String GlassID = DMCIMComm->GlassData["H_PANELID_A"]           ;//DMCIMComm->GlassData["GLASSID"];

	String sType = ( rgScrap->ItemIndex ) ? "Unscrap" : "Scrap";
	if( GlassID == "" ) return;

	String csReason = cbReson->Text;

	DMCIMComm->FireEvent("GLASS_SCRAP", sType , GlassID );

//	DMCIMComm->FireEvent("GLASS_SCRAP", GlassID , IntToStr(cbReson->ItemIndex + 1));
//	DMCIMComm->FireEvent("GLASS_SCRAP", GlassID , csReason.SubString(0, 2) );
}
//---------------------------------------------------------------------------

void __fastcall TfrmScrap::FormShow(TObject *Sender)
{
	pnlGlassID->Caption  = DMCIMComm->GlassData["H_PANELID_A"]           ;//DMCIMComm->GlassData["GLASSID"];

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------
void __fastcall TfrmScrap::SpeedButton3Click(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------
void __fastcall TfrmScrap::FormClose(TObject *Sender, TCloseAction &Action)
{
	frmScrap = NULL;
    Action = caFree;
}
//---------------------------------------------------------------------------


