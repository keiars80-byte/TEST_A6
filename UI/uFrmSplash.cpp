//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmSplash.h"

#include "uThrScheduler.h"

#include "uHWEngineObject.h"

#include "uXMLPosData.h"
#include "uXMLTimeData.h"
#include "uXMLOptionData.h"
#include "uXMLSpeedData.h"
#include "uXMLRunData.h"
#include "uXMLEtcData.h"
#include "uXMLTipCleaning.h"
#include "uXMLAlignData.h"
#include "uXMLAlarmDataList.h"
#include "uXMLOptionData.h"
#include "uXMLPPID_4Head2.h"
#include "uXMLGoldPlate.h"	// JJangse 2018.07.12 : GoldPlate

#include "uAutoLinear.h"
#include "uAutoStage.h"
#include "uAutoMeasure.h"
#include "uAutoInitial.h"
#include "uAutoGlassAlign.h"
#include "uAutoVision.h"
#include "uAutoTester.h"
#include "uAutoTipCleaning.h"
#include "uAutoRun.h"
#include "uAutoEvent.h"
#include "uAutoEtc.h"
#include "uAutoGoldPlate.h"
// Kevin Simulation Mode
#include "uSimulEvent.h"

#include "clsRS232_Manager.h"
#include "clsDevice_Manager.h"
#include "uLanguageConvertor.h"
#include "uCommon.h"
#include "uHWCommon.h"
#include "uLogCommon.h"
#include "uDMCIMComm.h"
#include "uDCMotorControl.h"
#include "uJobEndMessage.h"

#include "uFrmRunData.h"
#include "uFrmAutoRun.h"
#include "uLogAlarmHistory.h"

#include "uFrmStartOption.h"

#include "uCommAccura.h"
#include "uCommPA10041.h"
#include "clsEMSInterlock.h"
#include "uMCCLog.h"
#include "dm_MCC.h"
#include "dm_FDC.h"
#include "clsMCC.h"
#include "clsPinBlobMng.h"

#include "clsESVMMng.h"

#define SEQ_FINAL 100
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "cgauges"
#pragma link "cgauges"
#pragma resource "*.dfm"
TfrmSplash *frmSplash;
//---------------------------------------------------------------------------
__fastcall TfrmSplash::TfrmSplash(TComponent* Owner, _SplashType ReceiveType )
	: TForm(Owner)
{
	splType = ReceiveType;
}
//---------------------------------------------------------------------------

void __fastcall TfrmSplash::tmrLoadProgramTimer(TObject *Sender)
{
	tmrLoadProgram->Enabled = false;

	cGaugeProgram->Progress = Seq * 10;
	labelProgress->Caption  = Msg;

	switch( Seq )
	{
		case 0 :
			HWCommon = new THWCommon(); // Kevin add : Hardware Common
			Sleep(100);
			Seq++;
		break;

		case 1 :
			// Kevin add : IO Loading without IO RESET 2014.1.5
			//---------------------------------------------------------------
			if( IsDebuggerPresent() == true )
			{
				if( FrmStartOption == NULL )
				{
					HWCommon->IOReset = false;

					FrmStartOption = new TFrmStartOption(Application);
					FrmStartOption->Show();
				}
				else
				{
					FrmStartOption->BringToFront();
				}
			}
			//---------------------------------------------------------------

			LanguageConvertor = new TLanguageConvertor;  // Kevin add : Language convertor

			AlarmHistory = new   thAlarmHistory(true);
			MCCLog       = new   thMCCLog(true);		//Shinbh 20200727	:	[add]MCC Log



			LogCommon = new TLogCommon();

			LogEqp->AddLog("[PROBE START] Probe Station Operation Program Start");
			LogEqp->AddLog("[PROBE START] Log Object Create");
			LogEqp->AddLog(CheckVersion());
			Msg = "Log Object Create";
			Seq++;
		break;

		case 2 :
			if( FrmStartOption ) break;

			JobDataList = new _JobDataList;
			thScheduler = new _thScheduler(false);
			LogEqp->AddLog("[PROBE START] Scheduler Object Create");
			Msg = "Scheduler Object Create";
			Seq++;
		break;

		case 3 :
			LogEqp->AddLog("Data load");

			PosData = new _XMLPosData;
			PosData->Open("Data\\PositionData.xml");

    		TimeData = new  _XMLTimeData ;
    		TimeData->Open("Data\\Timedata.xml");

    		OptionData = new _XMLOptionData;
    		OptionData->Open("Data\\Option.xml");

    		SpeedData = new _XMLSpeedData;
    		SpeedData->Open("Data\\SpeedData.xml");

    		RunData = new _XMLRunData;
    		RunData->Open("Data\\RunData.xml")   ;

    		EtcData = new _XMLEtcData;
    		EtcData->Open("Data\\EtcData.xml")   ;

    		TipCleaningData = new _XMLTipCleaningData;
			TipCleaningData->Open("Data\\TipCleaning.xml") ;

			// JJangse 2018.07.12 : GoldPlate
			GoldPlateData = new _XMLGoldPlateData;
			GoldPlateData->Open("Data\\GoldPlate.xml") ;
			//--------------------------------------------

    		AlarmList = new _XMLAlarmList;
    		AlarmList->Open("Data\\AlarmList.xml");

    		WarningList = new _XMLAlarmList;
    		WarningList->Open("Data\\WarningList.xml");

			//AlarmList->Init("ALARM");
    		//WarningList->Init("WARNING");

    		AlignData = new _XMLAlignData;

			PPID = new  _XMLPPID4Head2 ;

			LogEqp->AddLog("[PROBE START] XML Data Object Create");
			Msg = "XML Data Object Create";
			Seq++;
		break;

		case 4 :
			AutoStage 		= new _AutoStage;
    		AutoLinear  	= new _AutoLinear;
    		AutoGlassAlign	= new _AutoGlassAlign;
    		AutoMeasure 	= new _AutoMeasure;
			AutoInitial 	= new _AutoInitial ;
    		AutoVision  	= new _AutoVision ;
    		AutoTester  	= new _AutoTester ;
			AutoTipCleaning = new _AutoTipCleaning;
			AutoGoldPlate 	= new _AutoGoldPlate;	// JJangse 2018.07.12 : GoldPlate
			AutoRun 		= new _AutoRun;
			AutoEvent       = new _AutoEvent;
			AutoEtc         = new _AutoEtc;

			//HEEHO : 20201221 : EQP TYPE ADD
			EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
			Version.EQP_TYPE = StrToIntDef(EtcData->Value["EQP TYPE"]["Value"],1);
			LogEqp->AddLog("[PROBE START] EQP TYPE : " + IntToStr(Version.EQP_TYPE));

			LogEqp->AddLog("[PROBE START] Run Module Object Create");
    		Msg = "Run Module Object Create";
    		Seq++;
		break;

		case 5 :
			HWEngine = new _HWEngine;
    		HWEngine->AllStop();

			LogEqp->AddLog("[PROBE START] H/W Engine Object Create");
    		Msg = "H/W Engine Object Create";
    		Seq++;
		break;

		case 6 :
			// Serial Communication module 생성
			COMPORT = new TCOMPORT();
			LogEqp->AddLog("[PROBE START] RS232 Object Create");

			// JJangse 2018.07.12 : Accura - Utility Add
			CommAccura = new TCommAccura();
			CommPA10041 = new TCommPA10041();

        	// Device Manager module 생성
			DEVICE_MNG = new TclsDevManager();
			LogEqp->AddLog("[PROBE START] Device Manager Object Create");
    		Msg = "RS232 & Device Manager Object Create";
			Seq++;
		break;

		case 7 :
			SimulEvent = new TSimulEvent();

			DMCIMComm = new TDMCIMComm(NULL);

			DCMCTRL = new TDCMCTRL;

			JobEndCheck = new _JobEndCheck;

			Seq++;
		break;

		case 8 :
			// Kevin add : IO Loading without IO RESET 2014.1.5
			if( HWCommon->IOReset == true )
			{
				JobDataList->Start("PowerOnInit");
				RunData->RunData["RUN"]["INIT"] = "NONE";
			}
			else
			{
				// Kevin add : EQP Initialized Flag
//				if( HWCommon->Simulation == true )
//				{
//            		RunData->RunData["RUN"]["INIT"] = "NONE";
//            	}
//            	else
            	{
            		RunData->RunData["RUN"]["INIT"] = "INIT";
				}

				JobDataList->Start("AmpCheck"); // Kevin Amp Check Start Add
			}

			LogEqp->AddLog("[PROBE START] Power Unit Init");
			Msg = "Power Unit Init";
			Seq++;
		break;

		case 9 :
			Msg  = AutoLinear->SplashMsg;
			if( JobDataList->GetState("PowerOnInit") == jbsNone )
			{
				Seq++;
			}
		break;

		case 10 :
			if( EMSInterlock == NULL )
			{
				EMSInterlock = new TclsEMSInterlock(false);
				EMSInterlock->EMO_RESET = true;
			}
			if( dmMCC == NULL )
			{
				dmMCC = new TdmMCC(NULL);
			}
			if( dmFDC == NULL )                         //Shinbh 20200831	:	[Add]Create FDC Module
			{
				dmFDC = new TdmFDC(NULL);
			}
			if( MCC == NULL)
			{
				MCC = new TMCC;
			}
			//HEEHO : 20211102
			if( PinBlobMng == NULL )
			{
				PinBlobMng = new TclsPinBlobMng();
            }
			Seq++;

		break;

		case 11 :
			LogEqp->AddLog("[PROBE START] Probe Station Program Init Finish");
			Msg = "Probe Station Program Init Finish";
			ModalResult = mrOk;
		break;

		default :
			Seq++;
		break;
	}
	tmrLoadProgram->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmSplash::tmrUnloadProgramTimer(TObject *Sender)
{
	tmrUnloadProgram->Enabled = false;

	cGaugeProgram->Progress = Seq * 10;
	labelProgress->Caption  = Msg;

	switch( Seq )
	{
		case 0 :
			Msg = "Power Off Init";
			Seq++;
			JobDataList->Stop("PowerOffInit");
			break;

		case 1 :
			// Kevin add : IO Loading without IO RESET 2014.1.5
			if( HWCommon->IOReset == true )
			{
				JobDataList->Start("PowerOffInit");
			}
			// Kevin add : EQP Initialized Flag
			else
			{
				RunData->RunData["RUN"]["INIT"] = "NONE";
				RunData->Save();
			}
			Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("PowerOffInit") == jbsNone )
    		{
				Seq++;
			}
		break;

		case 3 :
			Msg = "Main Thread Module Terminate";
			thScheduler->Terminate();
			Msg = "GPIB Thread Module Terminate";
			Seq++;
			break;

		case 4 :
			Msg = "FDC Module Terminate";
			delete dmFDC;                               //Shinbh 20200831	:	[Add]Create FDC Module
			Seq++;
		break;

		case 5 :
			Msg = "RS232 Device Clsoe";

			LogEqp->AddLog("delete RS232 Manager");
			delete DEVICE_MNG;
			LogEqp->AddLog("delete RS232 Manager..OK");
			Seq++;
			break;

		case 6 :
			Msg = "RS232 Port Clsoe";

			LogEqp->AddLog("delete RS232 Port");
			delete COMPORT;
			LogEqp->AddLog("delete RS232 Port..OK");

			if( DCMCTRL )       delete DCMCTRL;
			LogEqp->AddLog("delete DC Motor Controller");

        	delete JobEndCheck;
        	LogEqp->AddLog("delete job end check");

			Seq++;
			break;

		case 7 :
			Msg = "Machine Status IO Off";

			if(HWEngine->IOExist["LAMP_ON"]) HWEngine->OnOff["LAMP_ON"]          = ioOff;
			if(HWEngine->IOExist["IONIZER_AIR_1"]) HWEngine->OnOff["IONIZER_AIR_1"]    = ioOff;
			if(HWEngine->IOExist["IONIZER_AIR_2"]) HWEngine->OnOff["IONIZER_AIR_2"]    = ioOff;
			if(HWEngine->IOExist["IONIZER_AIR_3"]) HWEngine->OnOff["IONIZER_AIR_3"]    = ioOff;
			if(HWEngine->IOExist["IONIZER_AIR_4"]) HWEngine->OnOff["IONIZER_AIR_4"]    = ioOff;//jeonjaehoon 20170831 : bug modify
			if(HWEngine->IOExist["IONIZER_AIR_5"]) HWEngine->OnOff["IONIZER_AIR_5"]    = ioOff;//jeonjaehoon 20170916 : Shutter Ionizer add
			if(HWEngine->IOExist["IONIZER_AIR_6"]) HWEngine->OnOff["IONIZER_AIR_6"]    = ioOff;
			if(HWEngine->IOExist["IONIZER_POWER"]) HWEngine->OnOff["IONIZER_POWER"]    = ioOff;

			if(HWEngine->IOExist["TOWER_RED"]) HWEngine->OnOff["TOWER_RED"] 		= ioOff;
			if(HWEngine->IOExist["TOWER_GREEN"]) HWEngine->OnOff["TOWER_GREEN"] 		= ioOff;
			if(HWEngine->IOExist["TOWER_YELLOW"]) HWEngine->OnOff["TOWER_YELLOW"] 	= ioOff;
//			HWEngine->OnOff["TOWER_BLUE"] 	    = ioOff;

			if(HWEngine->IOExist["TOWER2_RED"]) HWEngine->OnOff["TOWER2_RED"] 		= ioOff;
			if(HWEngine->IOExist["TOWER2_GREEN"]) HWEngine->OnOff["TOWER2_GREEN"] 	= ioOff;
			if(HWEngine->IOExist["TOWER2_YELLOW"]) HWEngine->OnOff["TOWER2_YELLOW"] 	= ioOff;

			if(HWEngine->IOExist["BUZZER_1"]) HWEngine->OnOff["BUZZER_1"]         = ioOff;
			if(HWEngine->IOExist["BUZZER_2"]) HWEngine->OnOff["BUZZER_2"]         = ioOff;
			if(HWEngine->IOExist["BUZZER_2"]) HWEngine->OnOff["BUZZER_2"]         = ioOff;
			Seq++;
		break;

		case 8 :

			delete MCCLog;
			delete dmMCC;


			delete AutoStage;
			delete AutoLinear ;
			delete AutoGlassAlign;
			delete AutoInitial;
			delete AutoMeasure;
			delete AutoVision;
			delete AutoTipCleaning;
			delete AutoGoldPlate;	// JJangse 2018.07.12 : GoldPlate
			delete AutoRun;
			delete AutoTester;
			delete AutoEvent;
			delete AutoEtc;
			delete SimulEvent;

    		delete PosData      ;
    		delete TimeData     ;
    		delete OptionData   ;
    		delete SpeedData    ;
    		delete RunData      ;
			delete EtcData;
			delete TipCleaningData;
			delete GoldPlateData;	// JJangse 2018.07.12 : GoldPlate
			delete AlarmList;
    		delete WarningList;
			delete AlignData ;

			delete ESVMMng;
			delete PPID;
			delete DMCIMComm;

			delete JobDataList;

			delete HWEngine;

			Seq++;
		break;

		case 10 :
			delete LogCommon;
			delete LanguageConvertor;  // Kevin add : Language convertor
			ModalResult = mrOk;
			return;

		default :
			Seq++;
		break;
	}
	tmrUnloadProgram->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmSplash::FormShow(TObject *Sender)
{
	AlphaBlend = false;
	AlphaBlendValue = 200;

	cGaugeProgram->MaxValue = SEQ_FINAL;
    cGaugeProgram->MinValue = 0;
    cGaugeProgram->Progress = 0;

	switch(splType)
    {
        case splLoadProgram :
            labelTitle->Caption    = "Load Program";
            labelProgress->Caption = "Program Loading...";

			Seq = 0;
			tmrLoadProgram->Enabled = true;
		break;

		case splUnloadProgram :
		case splUnloadProgramPowerOff :
			labelTitle->Caption    = "Unload Program";
			labelProgress->Caption = "Program Unloading...";

			Seq = 0;
			tmrUnloadProgram->Enabled = true;
		break;
	}


	if (IsDebuggerPresent() == true)
	{
//		Position = poDesigned ;
		Left = Screen->Width - this->Width - 100;
		Top  = Screen->Height - this->Height - 100;
	}
	else
	{
//		Position = poMainFormCenter ;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmSplash::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmSplash = NULL;
}
//---------------------------------------------------------------------------

