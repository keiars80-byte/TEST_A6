//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmTimeData.h"

#include "uCommon.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include "uXMLTimeData.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmTimeData *frmTimeData;
//---------------------------------------------------------------------------
__fastcall TfrmTimeData::TfrmTimeData(TComponent* Owner)
    : TForm(Owner)
{
//    TimeData = new _XMLDataObjectV3;
//    TimeData->Open("data\\Timedata.xml");
}
//---------------------------------------------------------------------------

void TfrmTimeData::LoadTimeOut()
{

	edtTOGuideUpDown      ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "Clamp Up/Down"				, "Value")   ;
	edtTOGuidePushPull    ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "Guide Clamp Push/Pull"		, "Value")   ;
	edtTOAlignPushPull    ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "Align Clamp Push/Pull"		, "Value")   ;
	edtTOTesterComm       ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "Tester Communication"		, "Value")   ;
	edtTOLiftUpDown       ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "Lift Up/Down"				, "Value")   ;
	edtTOShutterOpenClose ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "Shutter Open/Close"			, "Value")   ;
	edtTOTesterMEDComm    ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "Tester Measure"				, "Value")   ;
	edtTOStagePushPull    ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "Stage Push/Pull"				, "Value")   ;
	edtTOVisionComm       ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "Vision Communication"		, "Value")   ;
	edtTOVCRComm          ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "VCR Communication"			, "Value")   ;
	//jeonjaehoon 20180118 : VCR modify (VCR_KeyIn_Mismatch & TimeOut)
	edtVCRTimeOut         ->Text    =   TimeData->GetAttribute("DATASECTION|TIMEOUT", "VCR Time Out"				, "Value")   ;
	edtSemiPinCont		  ->Text 	=	TimeData->GetAttribute("DATASECTION|TIMEOUT", "Semi Pin Contact Time Out"	, "Value")   ;
	edtUnloadTimeout	  ->Text 	=	TimeData->GetAttribute("DATASECTION|TIMEOUT", "Glass Unload Time Out"		, "Value")   ;
	edtTOAmpFan			  ->Text 	=	TimeData->GetAttribute("DATASECTION|TIMEOUT", "Amp Fan Time Out"			, "Value")   ;
}

void TfrmTimeData::LoadDelay()
{
	edtDLServoOnOff             ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Index Servo On/Off",               "Value")  ;
//	edtDLLiftUpAirBlow          ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Lift Up Air Blow",                 "Value")  ;
	edtDLVacuumOn               ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Vacuum On",                        "Value")  ;
	edtDLAlignPush              ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Align Pin Push",                   "Value")  ;
	edtDLPrealignPush           ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "PreAlign Push",                    "Value")  ;
	edtDLPreAlignPushAfter      ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "PreAlign Push After",              "Value")  ;
	edtDLPreAlignVacuumOn       ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "PreAlign Vacuum On",               "Value")  ;
//	edtDLPReAlignPinUpAfter     ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "PreAlign Pin Up After",            "Value")  ;
	edtDLPreAlignAirBlow        ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "PreAlign Air Blow",                "Value")  ;

	// JJangse 2018.05.25 : VacuumBlowOn & VacuumOff Delay divide
	edtVacuumDestory            ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "VacuumDestory",                    "Value")  ;
	//-----------------------------------------------------------

//    edtDLPreAlignPinPushBefore  ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "PreAlign Align Pin Push Before", "Value")  ;
	edtDLStagePushPull          ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Stage Push/Pull",                  "Value")  ;
	edtIlluminatorOff           ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Illuminator off",                  "Value")  ;

	edtDLLiftUp         ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Lift Up",          		"Value");
	edtDLLiftMid1       ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Lift Mid1",        		"Value");
	edtDLLiftMid2       ->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Lift Mid2",        		"Value");
	edtDLLiftDownBefore	->Text  =   TimeData->GetAttribute("DATASECTION|DELAY", "Lift Down Before", 		"Value");
}

void __fastcall TfrmTimeData::btnLoadDataClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to load?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( Ret != mrYes ) return;

	LoadTimeOut();
    LoadDelay();

}
//---------------------------------------------------------------------------

void __fastcall TfrmTimeData::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmTimeData = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmTimeData::btnCloseClick(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------


void TfrmTimeData::SaveTimeOut()
{
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Clamp Up/Down"				, "Value", edtTOGuideUpDown      ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Guide Clamp Push/Pull"		, "Value", edtTOGuidePushPull    ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Align Clamp Push/Pull"		, "Value", edtTOAlignPushPull    ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Tester Communication"		, "Value", edtTOTesterComm       ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Lift Up/Down"				, "Value", edtTOLiftUpDown       ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Shutter Open/Close"			, "Value", edtTOShutterOpenClose ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Tester Measure"				, "Value", edtTOTesterMEDComm    ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Stage Push/Pull"				, "Value", edtTOStagePushPull    ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Vision Communication"		, "Value", edtTOVisionComm       ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "VCR Communication"			, "Value", edtTOVCRComm          ->Text)   ;
	//jeonjaehoon 20180118 : VCR modify (VCR_KeyIn_Mismatch & TimeOut)
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "VCR Time Out"				, "Value", edtVCRTimeOut         ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Semi Pin Contact Time Out"	, "Value", edtSemiPinCont		 ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Glass Unload Time Out"		, "Value", edtUnloadTimeout		 ->Text)   ;
	TimeData->SetAttribute("DATASECTION|TIMEOUT", "Amp Fan Time Out"			, "Value", edtTOAmpFan			 ->Text)   ;
}

void TfrmTimeData::SaveDelay()
{
	TimeData->SetAttribute("DATASECTION|DELAY", "Index Servo On/Off"			, "Value", edtDLServoOnOff             ->Text  )   ;
//    TimeData->SetAttribute("DATASECTION|DELAY", "Lift Up Air Blow"			, "Value", edtDLLiftUpAirBlow          ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "Vacuum On"						, "Value", edtDLVacuumOn               ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "Align Pin Push"				, "Value", edtDLAlignPush              ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "PreAlign Push"					, "Value", edtDLPrealignPush           ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "PreAlign Push After"			, "Value", edtDLPreAlignPushAfter      ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "PreAlign Vacuum On"			, "Value", edtDLPreAlignVacuumOn       ->Text  )   ;
//    TimeData->SetAttribute("DATASECTION|DELAY", "PreAlign Pin Up After"		, "Value", edtDLPReAlignPinUpAfter     ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "PreAlign Air Blow"				, "Value", edtDLPreAlignAirBlow        ->Text  )   ;

	// JJangse 2018.05.25 : VacuumBlowOn & VacuumOff Delay divide
	TimeData->SetAttribute("DATASECTION|DELAY", "VacuumDestory"					, "Value", edtVacuumDestory            ->Text  )   ;
	//-----------------------------------------------------------

//    TimeData->SetAttribute("DATASECTION|DELAY", "PreAlign Align Pin Push Before",    "Value",    edtDLPreAlignPinPushBefore  ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "Stage Push/Pull"               , "Value", edtDLStagePushPull         ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "Illuminator off"               , "Value", edtIlluminatorOff          ->Text  )   ;

	TimeData->SetAttribute("DATASECTION|DELAY", "Lift Up"						, "Value", edtDLLiftUp                ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "Lift Mid1"						, "Value", edtDLLiftMid1              ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "Lift Mid2"						, "Value", edtDLLiftMid2              ->Text  )   ;
	TimeData->SetAttribute("DATASECTION|DELAY", "Lift Down Before"              , "Value", edtDLLiftDownBefore        ->Text  )   ;
}

void __fastcall TfrmTimeData::btnSaveDataClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( Ret != mrYes ) return;

	SaveTimeOut();
    SaveDelay();
    TimeData->Save();
}
//---------------------------------------------------------------------------

void __fastcall TfrmTimeData::FormShow(TObject *Sender)
{
    InitPageIndex(this);
    LoadTimeOut();
    LoadDelay();

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

