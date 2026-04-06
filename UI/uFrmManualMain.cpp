//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmManualMain.h"

#include "uJobDataList.h"
#include "uHWEngineObject.h"
#include "uJobEndMessage.h"

#include "uLanguageConvertor.h"
#include "uXMLEtcData.h"
// Kevin add : Language convertor

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "uFmHeadObject"
#pragma link "uFmJogStageObject"
#pragma resource "*.dfm"
TfrmManualMain *frmManualMain;
//---------------------------------------------------------------------------
__fastcall TfrmManualMain::TfrmManualMain(TComponent* Owner)
    : TForm(Owner)
{

}
//---------------------------------------------------------------------------
void __fastcall TfrmManualMain::FormShow(TObject *Sender)
{
	fmHeadFL->FrontLeft 	= true;
	fmHeadFR->FrontRight 	= true;

	fmHeadRL->RearLeft 		= true;
	fmHeadRR->RearRight 	= true;
	Top = 0;

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
	//Shinbh 20200716	:  Mainform	Maint Mode Button Limit
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if( HWEngine->OnOff["AUTO_MODE"] == ioOff && HWEngine->OnOff["GRIP_SW"] == ioOn && HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
		{
			sbtn_AVoid->Enabled = false;
		}
		else
		{
			sbtn_AVoid->Enabled = true;
		}
	}
}
//---------------------------------------------------------------------------
void __fastcall TfrmManualMain::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmManualMain::FormDestroy(TObject *Sender)
{
	frmManualMain = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmManualMain::sbtn_AVoidClick(TObject *Sender)
{
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	int Ret = MessageDlg("Do you want to move to avoid position?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","Move to avoid finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmManualMain::btnAllStopClick(TObject *Sender)
{
	JobDataList->Start("FL_HCMEASTOP");
	JobDataList->Start("FR_HCMEASTOP");
	JobDataList->Start("RL_HCMEASTOP");
	JobDataList->Start("RR_HCMEASTOP");

	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");


//	JobDataList->Start("BL_STOP_DEFAULT");

	JobDataList->StopBelowLevel(jbl5) ;
	HWEngine->AllStop();
}
//---------------------------------------------------------------------------

void __fastcall TfrmManualMain::fmHeadRLbtnMoveClick(TObject *Sender)
{
  	fmHeadRL->btnMoveClick(Sender);
}
//---------------------------------------------------------------------------

void __fastcall TfrmManualMain::btnProbeCardUpClick(TObject *Sender)
{
	JobDataList->Start("AllProbeCardUpReady");
	JobEndCheck->AddMsg("AllProbeCardUpReady","All probe card up ready finished");
}
//---------------------------------------------------------------------------




