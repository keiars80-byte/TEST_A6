//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmAlarm.h"

#include "uXMLAlarmDataList.h"

#include "uCommon.h"
#include "uHWEngineObject.h"
#include "uJobDataList.h"

#include "uDMCIMComm.h"

#include "uAutoRun.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmAlarm *frmAlarm;
//---------------------------------------------------------------------------
__fastcall TfrmAlarm::TfrmAlarm(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarm::FormClose(TObject *Sender, TCloseAction &Action)
{
	JobDataList->Stop ("BuzzerTowerAlarm");
	JobDataList->Start("BuzzerTowerMaint");

	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarm::btnBuzzerOffClick(TObject *Sender)
{
	JobDataList->Stop("BuzzerTowerAlarm");
	JobDataList->Start("BuzzerTowerMaint");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarm::Alarm()
{
	if( AlarmList->LastAlarmData["Heavy"].UpperCase() == "TRUE" )
	{
	    RunMode = Mode_None;

	    JobDataList->Stop("AutoRunSeq");
	    JobDataList->Stop("ModeLoading");
	    JobDataList->Stop("ModeUnloading");
	    JobDataList->Stop("ModeExchange");
	    JobDataList->Stop("MakeLoadReadyPos");
	    JobDataList->Stop("ModeAlign");

	    JobDataList->StopLevel(jbl10);
	    JobDataList->StopLevel(jbl9);

		HWEngine->AllStop(); // Kevin Add : AllStop Hardware on alarm
    }


	pnlCode->Caption  = AlarmList->LastAlarmData["Code"];
	pnlDate->Caption  = AlarmList->LastAlarmData["Name"];
	pnlHeavy->Caption = AlarmList->LastAlarmData["Heavy"];
	lstMessage->Items->Insert(0,AlarmList->LastAlarmData["Message"]); //Add(AlarmList->LastAlarmData["Message"]);
//  lstAction->Items->Add(AlarmList->LastAlarmData["Action"]);

	JobDataList->Start("BuzzerTowerAlarm");
}

void __fastcall TfrmAlarm::FormShow(TObject *Sender)
{
	Alarm();
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarm::btnEmgRecoveryClick(TObject *Sender)
{
	JobDataList->Start("PowerOnInit");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarm::btnCloseClick(TObject *Sender)
{
	if( JobDataList->GetState("PowerOnInit") != jbsNone )
	{
		MessageDlg("Emergency Recovery is running!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	AlarmList->ResetAllAlarm();
//	String sDesc = lstMessage->Items->Strings[0];
//
//	DMCIMComm->FireEvent("ALARM_RESET",pnlCode->Caption,sDesc);

	JobDataList->Start("EMGCheck");

	// Kevin Add 2015.01.14 : Sensor check add
	JobDataList->Start("ChkCDA");
//	JobDataList->Start("ChkVAC");
	JobDataList->Start("ChkVIS");
//	JobDataList->Start("ChkION");
	JobDataList->Start("ChkISOLATOR");
	// Kevin Add 2015.07.09 : FFU check add
//	JobDataList->Start("ChkFFU");

	Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarm::FormDestroy(TObject *Sender)
{
    frmAlarm = NULL;
}
//---------------------------------------------------------------------------

