//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmVCRReadingFail.h"

#include "uJobDataList.h"

#include "uXMLRunData.h"
#include "uXMLAlarmDataList.h"

#include "uAutoMeasure.h"

#include "uDMCIMComm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmVCRReadingFail *FrmVCRReadingFail;
//---------------------------------------------------------------------------
__fastcall TFrmVCRReadingFail::TFrmVCRReadingFail(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRReadingFail::BitBtn1Click(TObject *Sender)
{
	JobDataList->Stop("BuzzerTowerAlarm");
	JobDataList->Start("BuzzerTowerIdle");
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRReadingFail::btnOkClick(TObject *Sender)
{
	if (lbledtVCRKeyIn->Text == "")
	{
		MessageDlg("Invalid glass ID", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	else
	{
		RunData->RunData["GLASS"]["VCRID"] = Trim(lbledtVCRKeyIn->Text);
		String sVCRID = Trim(lbledtVCRKeyIn->Text);

		String sRejectFlag = "";
		String sVCRResult  = "";
		// Kevin CIM temp

		if( DMCIMComm->GlassData["GLASSID"] == sVCRID )
		{
			sRejectFlag = "1";
//			RunData->RunData["GLASS"]["VCR_RESULT"] = "2";
			sVCRResult = "2";
		}
		else
		{
			sRejectFlag = "1";
//			RunData->RunData["GLASS"]["VCR_RESULT"] = "3";
			sVCRResult = "3";
		}

//		String sVCRResult = RunData->RunData["GLASS"]["VCR_RESULT"];

		String sData2 = DMCIMComm->GlassData["GLASSID"] + "," +
						DMCIMComm->GlassData["CST_SEQNO"] + "," +
						DMCIMComm->GlassData["SLOT_SEQNO"] + "," + sRejectFlag + "," + sVCRResult;

		// 180402 fixed by james
		DMCIMComm->FireEvent("VCR_EVENT_REPORT",sVCRID,sData2);
		//
	}

	AutoMeasure->KeyInFinished = true;
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRReadingFail::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	FrmVCRReadingFail = NULL;
}
//---------------------------------------------------------------------------
void __fastcall TFrmVCRReadingFail::Button1Click(TObject *Sender)
{
	String sRejectFlag, sVCRID = "";

	sVCRID = "FAIL";
	sRejectFlag = "1";
	String sVCRResult = "4";
	String sData2 = DMCIMComm->GlassData["GLASSID"] + "," +
					DMCIMComm->GlassData["CST_SEQNO"] + "," +
					DMCIMComm->GlassData["SLOT_SEQNO"] + "," + sRejectFlag + "," + sVCRResult;

	// 180402 fixed by james
	DMCIMComm->FireEvent("VCR_EVENT_REPORT",sVCRID,sData2);
	//

	AutoMeasure->KeyInFinished = true;
	Close();
}
//---------------------------------------------------------------------------

