//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmVCRKeyIn.h"

#include "uXMLRunData.h"

#include "uAutoMeasure.h"

#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include "uDMCIMComm.h"

#include "uJobDataList.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmVCRKeyIn *FrmVCRKeyIn;
//---------------------------------------------------------------------------
__fastcall TFrmVCRKeyIn::TFrmVCRKeyIn(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TFrmVCRKeyIn::btnOkClick(TObject *Sender)
{
	//jeonjaehoon 20180109 : VCR modify (key in mode : reading ok, host id <-> reading ID mismatch )
//	if (lbledtVCRKeyIn->Text == "")
//	{
//		MessageDlg("Invalid glass ID", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
//
//	RunData->RunData["GLASS"]["VCRID"] = Trim(lbledtVCRKeyIn->Text);
//	AutoMeasure->KeyInFinished = true;
//	ModalResult = mrOk;
//	JobDataList->Start("BuzzerTowerRun");
//	Close();

	String sVCRID = Trim(edtUserVCRCode->Text);
	RunData->RunData["GLASS"]["VCRID"] = Trim(edtUserVCRCode->Text);

	if (edtUserVCRCode->Text == "")
	{
		MessageDlg("Invalid glass ID", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	else
	{
		String sResult = "1";

		String sData2 = DMCIMComm->GlassData["GLASSID"] + "," +
						DMCIMComm->GlassData["CST_SEQNO"] + "," +
						DMCIMComm->GlassData["SLOT_SEQNO"] + ",1," + sResult;

		// 180402 fixed by james
		DMCIMComm->FireEvent("VCR_EVENT_REPORT",sVCRID,sData2);
		//
	}

	AutoMeasure->KeyInFinished = true;
	ModalResult = mrOk;
	JobDataList->Start("BuzzerTowerRun");
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRKeyIn::tmrKeyInTimeOutTimer(TObject *Sender)
{
    ModalResult = mrCancel;
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRKeyIn::FormShow(TObject *Sender)
{
//	lbledtVCRKeyIn->Text = GlassID;
	//jeonjaehoon 20180109 : VCR modify (key in mode : reading ok, host id <-> reading ID mismatch )
	edtVCRCode->Text = AutoMeasure->m_sVCRID ;
	edtHostGlassId->Text = DMCIMComm->GlassData["GLASSID"];
    edtUserVCRCode->Text = "";
//	JobDataList->Start("BuzzerTowerAlarm");

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRKeyIn::btnCancelClick(TObject *Sender)
{
	//jeonjaehoon 20180109 : VCR modify (key in mode : reading ok, host id <-> reading ID mismatch )
	String sVCRID = Trim(edtHostGlassId->Text);
	String sResult = "1";

	String sData2 = DMCIMComm->GlassData["GLASSID"] + "," +
					DMCIMComm->GlassData["CST_SEQNO"] + "," +
					DMCIMComm->GlassData["SLOT_SEQNO"] + ",1," + sResult;

	// 180402 fixed by james
	DMCIMComm->FireEvent("VCR_EVENT_REPORT",sVCRID,sData2);
	//
    AutoMeasure->KeyInFinished = true;
	ModalResult = mrCancel;
	JobDataList->Start("BuzzerTowerRun");
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRKeyIn::BitBtn1Click(TObject *Sender)
{
	JobDataList->Start("BuzzerTowerRun");
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRKeyIn::FormDestroy(TObject *Sender)
{
	FrmVCRKeyIn = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRKeyIn::sbtnSourceClick(TObject *Sender)
{
	edtUserVCRCode->Text = Trim(edtVCRCode->Text);
}
//---------------------------------------------------------------------------

