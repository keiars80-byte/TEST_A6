//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmVCRMismatch.h"

#include "uJobDataList.h"

#include "uXMLRunData.h"
#include "uXMLAlarmDataList.h"

#include "uAutoMeasure.h"

#include "uDMCIMComm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmVCRMismatch *FrmVCRMismatch;
//---------------------------------------------------------------------------
__fastcall TFrmVCRMismatch::TFrmVCRMismatch(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRMismatch::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	FrmVCRMismatch = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRMismatch::btnOkClick(TObject *Sender)
{
	switch( rgrpOption->ItemIndex )
	{
		case 0 :
			RunData->RunData["GLASS"]["VCRID"] = DMCIMComm->GlassData["GLASSID"] ;
		break;

		case 1 :
			DMCIMComm->GlassData["GLASSID"] = RunData->RunData["GLASS"]["VCRID"];
//			DMEcs->SendGlassDataChange("","");
		break;
	}

	String tmpStr = RunData->RunData["GLASS"]["GLASSCODE"];
	tmpStr = tmpStr + ",";
	tmpStr = tmpStr + DMCIMComm->GlassData["GLASSID"];

//	DMEcs->SendVCRDataMismatchReport("0",tmpStr);

	TStringList* lstAlarm = new TStringList;
	AlarmList->FindAlarm("7002",lstAlarm);

//	DMEcs->SendAlarmReset(lstAlarm->Strings[0],lstAlarm->Strings[1]);
	delete lstAlarm;

	JobDataList->Start("BuzzerTowerRun");
	AutoMeasure->KeyInFinished = true;
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmVCRMismatch::BitBtn1Click(TObject *Sender)
{
	JobDataList->Stop("BuzzerTowerAlarm");
    JobDataList->Start("BuzzerTowerIdle");
}
//---------------------------------------------------------------------------

