//---------------------------------------------------------------------------

#pragma hdrstop

#include "uAutoInitial.h"

#include "uLogCommon.h"
#include "uHWCommon.h"
#include "uHWEngineObject.h"

#include "uAutoStage.h"

#include "uXMLPosData.h"
#include "uXMLTimeData.h"
#include "uXMLSpeedData.h"
#include "uXMLRunData.h"

#include "uDMCIMComm.h"
#include "uFrmInitialize.h"
#include "uFrmMain.h"
#include "dm_MCC.h"

//---------------------------------------------------------------------------

_AutoInitial *AutoInitial;

#pragma package(smart_init)


_AutoInitial::_AutoInitial()
{
	JobDataList->Add("Initialize"            , jbl10      , &Initialize);
	JobDataList->Add("LinearInit"                , jbl10      , &LinearInit);
	JobDataList->Add("StageInit"                 , jbl10      , &StageInit);
	JobDataList->Add("MoveToFirstPosition"   , jbl10      , &MoveToFirstPosition);
	JobDataList->Add("MotorInit"				, jbl10		 , &MotorInit);
	JobDataList->AddVariable("MotorInit", "MotorName", 0);
	Percent = 0;
	Init_Running_flag = false;      //shinbh 20200715	:	[add]Interlock flag
}

_AutoInitial::~_AutoInitial()
{


}
//---------------------------------------------------------------------------

void _fastcall _AutoInitial::Initialize(_JobData *Data)
{
	HWEngine->HomeExecute();

	String Code = "";

	switch(Data->Seq)
	{
		case 0:
			HomeMsg = "Home Search Start";

			CIM_STATE.EQPSTATE = eqsInit;

			Init_Running_flag = true;     //shinbh 20200715	:	[add]Interlock flag

			// Kevin add : EQP Initialized Flag
			RunData->RunData["RUN"]["INIT"] = "NONE";
			RunData->Save();

			RunData->RunData["RUN"]["EXECUTE"] = "Machine Initializing";

			// Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
				HWEngine->OnOff["ROBOT_ARM_LEFT_CHECK"]  = ioOn;
				HWEngine->OnOff["ROBOT_ARM_RIGHT_CHECK"] = ioOn;
			}
			HWEngine->OnOff["SHUTTER_OPEN"]  = ioOff;
            HWEngine->OnOff["SHUTTER_CLOSE"]  = ioOn;
			Percent = 0;
			LogEqp->AddLog("[INIT] Home search start --------------------");

			SendMessage(MainForm->Handle , UM_UIUPDATE , SM_INIT_START , 0);

			JobDataList->Start("FFUOn");
			JobDataList->Stop("AmpCheck");
			JobDataList->Stop("LinearDistanceCalculation"); // Kevin Add : Linear Distance

			// 7/3/2014 JHCHO
			if( JobDataList->GetState("FL_HCMEA") != jbsNone ) JobDataList->Start("FL_HCMEASTOP");
			if( JobDataList->GetState("FR_HCMEA") != jbsNone ) JobDataList->Start("FR_HCMEASTOP");
			if( JobDataList->GetState("RL_HCMEA") != jbsNone ) JobDataList->Start("RL_HCMEASTOP");
			if( JobDataList->GetState("RR_HCMEA") != jbsNone ) JobDataList->Start("RR_HCMEASTOP");

			if( JobDataList->GetState("FL_BLMEA") != jbsNone ) JobDataList->Start("FL_BLMEASTOP");
			if( JobDataList->GetState("FR_BLMEA") != jbsNone ) JobDataList->Start("FR_BLMEASTOP");
			if( JobDataList->GetState("RL_BLMEA") != jbsNone ) JobDataList->Start("RL_BLMEASTOP");
			if( JobDataList->GetState("RR_BLMEA") != jbsNone ) JobDataList->Start("RR_BLMEASTOP");

			if( JobDataList->GetState("FL_TLMEASTOP") != jbsNone ) JobDataList->Start("FL_TLMEASTOP");
			if( JobDataList->GetState("FR_TLMEASTOP") != jbsNone ) JobDataList->Start("FR_TLMEASTOP");
			if( JobDataList->GetState("RL_TLMEASTOP") != jbsNone ) JobDataList->Start("RL_TLMEASTOP");
			if( JobDataList->GetState("RR_TLMEASTOP") != jbsNone ) JobDataList->Start("RR_TLMEASTOP");

			Data->Seq = 5;
			break;

		case 5:
			HomeMsg = "All Motor Stop";
			Percent = 5;
			LogEqp->AddLog("[INIT] All Motor Stop --------------------");

			HWEngine->AllStop();

			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );

			Data->Inc();
			break;

		case 6:
			HomeMsg = "Power Init";
			Percent = 6;
 			LogEqp->AddLog("[INIT] Power Init --------------------");

			JobDataList->Start("PowerOffInit");

			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );

			Data->Inc();
			break;

		case 7:
			if( JobDataList->GetState("PowerOffInit") != jbsNone ) break;

			Data->Inc();
			break;

		case 8:
			HomeMsg = "Power Init";
			Percent = 8;

		    JobDataList->Start("PowerOnInit");

    		PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );

			Data->Inc();
		break;

		case 9:
    		if( JobDataList->GetState("PowerOnInit") == jbsNone )
	    	{
			    Percent = 9;
			    PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );
		    	Data->Inc();
            }
			break;

		case 11 :
			HomeMsg = "All camera & probe home search start";
			Percent = 15;
			LogEqp->AddLog("[INIT] All camera home search start");
			SaveMCCLog("INIT_HEAD_ORIGIN","START");

			HWEngine->StartHoming("FRONT_LEFT_CAMERA");
			HWEngine->StartHoming("FRONT_RIGHT_CAMERA");
			HWEngine->StartHoming("REAR_LEFT_CAMERA");
			HWEngine->StartHoming("REAR_RIGHT_CAMERA");

			HWEngine->StartHoming("FRONT_LEFT_PROBER");
			HWEngine->StartHoming("FRONT_RIGHT_PROBER");
			HWEngine->StartHoming("REAR_LEFT_PROBER");
			HWEngine->StartHoming("REAR_RIGHT_PROBER");

			SaveMCCLog("INIT_HEAD_SUB_UNIT_ORIGIN","START");
			SaveMCCLog("INIT_HEAD1_PIN_Z_ORIGIN","START");
			SaveMCCLog("INIT_HEAD1_CAM_Z_ORIGIN","START");
			SaveMCCLog("INIT_HEAD2_PIN_Z_ORIGIN","START");
			SaveMCCLog("INIT_HEAD2_CAM_Z_ORIGIN","START");
			SaveMCCLog("INIT_HEAD3_PIN_Z_ORIGIN","START");
			SaveMCCLog("INIT_HEAD3_CAM_Z_ORIGIN","START");
			SaveMCCLog("INIT_HEAD4_PIN_Z_ORIGIN","START");
			SaveMCCLog("INIT_HEAD4_CAM_Z_ORIGIN","START");

			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );

			Data->Inc();
			break;

		case 12:
			// Camera
			if( HWEngine->IsHome("FRONT_LEFT_CAMERA"  ) == false ) break;
			if( HWEngine->IsHome("FRONT_RIGHT_CAMERA" ) == false ) break;
			if( HWEngine->IsHome("REAR_LEFT_CAMERA"   ) == false ) break;
			if( HWEngine->IsHome("REAR_RIGHT_CAMERA"  ) == false ) break;

			// Prober
			if( HWEngine->IsHome("FRONT_LEFT_PROBER"  ) == false ) break;
			if( HWEngine->IsHome("FRONT_RIGHT_PROBER" ) == false ) break;
			if( HWEngine->IsHome("REAR_LEFT_PROBER"   ) == false ) break;
			if( HWEngine->IsHome("REAR_RIGHT_PROBER"  ) == false ) break;

			HomeMsg = "Camera and Prober home search finished";
			Percent = 20;
			LogEqp->AddLog("[INIT] All camera & probe homing finished");

			SaveMCCLog("INIT_HEAD1_PIN_Z_ORIGIN","END");
			SaveMCCLog("INIT_HEAD1_CAM_Z_ORIGIN","END");
			SaveMCCLog("INIT_HEAD2_PIN_Z_ORIGIN","END");
			SaveMCCLog("INIT_HEAD2_CAM_Z_ORIGIN","END");
			SaveMCCLog("INIT_HEAD3_PIN_Z_ORIGIN","END");
			SaveMCCLog("INIT_HEAD3_CAM_Z_ORIGIN","END");
			SaveMCCLog("INIT_HEAD4_PIN_Z_ORIGIN","END");
			SaveMCCLog("INIT_HEAD4_CAM_Z_ORIGIN","END");

			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );

			Data->Inc();
			break;

		case 13:
			HomeMsg = "Push/Pull home search start";
			Percent = 25;
			LogEqp->AddLog("[INIT] Pin Push/Pull motor home start");

			HWEngine->StartHoming("FRONT_LEFT_PUSHPULL");
			HWEngine->StartHoming("REAR_LEFT_PUSHPULL");
			HWEngine->StartHoming("FRONT_RIGHT_PUSHPULL");
			HWEngine->StartHoming("REAR_RIGHT_PUSHPULL");

			SaveMCCLog("INIT_HEAD2_PIN_Y_ORIGIN","START");
			SaveMCCLog("INIT_HEAD4_PIN_Y_ORIGIN","START");

			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );
			Data->Inc();
			break;

		case 14:

			if( HWEngine->IsHome("FRONT_LEFT_PUSHPULL" ) == false ) break;
			if( HWEngine->IsHome("REAR_RIGHT_PUSHPULL"  ) == false ) break;
			if( HWEngine->IsHome("FRONT_LEFT_PUSHPULL" ) == false ) break;
			if( HWEngine->IsHome("REAR_RIGHT_PUSHPULL"  ) == false ) break;

			HomeMsg = "Push/Pull home search finished";
			LogEqp->AddLog("[INIT] Pin Push/Pull motor home finished");

			SaveMCCLog("INIT_HEAD2_PIN_Y_ORIGIN","END");
			SaveMCCLog("INIT_HEAD4_PIN_Y_ORIGIN","END");
			SaveMCCLog("INIT_HEAD_SUB_UNIT_ORIGIN","END");

			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );
			Data->Inc();
			break;

		case 15:
			JobDataList->Start("GuidePull");
			JobDataList->Start("AlignPull");
			LogEqp->AddLog("[INIT] Guide / Align Pin Pull");

			SaveMCCLog("INIT_CLAMP_ORIGIN","START");
			SaveMCCLog("INIT_GUIDE_CLAMP_ORIGIN","START");
			SaveMCCLog("INIT_ALIGN_CLAMP_ORIGIN","START");

			Data->Inc();
			break;

		case 16:

			if( JobDataList->GetState("GuidePull") == jbsRun ) break;
			if(	JobDataList->GetState("AlignPull") == jbsRun ) break;

			LogEqp->AddLog("[INIT][CHECK] Guide / Align Pin Pull...ok");
			Data->Inc();
			break;

		case 17:
//			if( AutoStage->CheckClampDown(Code) == false )
//			{
				JobDataList->Start("ClampDown");
//            }

			LogEqp->AddLog("[INIT] Guide / Align Clamp Down");
			Data->Inc();
			break;

		case 18:
			if( JobDataList->GetState("ClampDown") == jbsRun ) break;

			LogEqp->AddLog("[INIT][CHECK] Guide / Align Clamp Down...ok");

			SaveMCCLog("INIT_GUIDE_CLAMP_ORIGIN","END");
			SaveMCCLog("INIT_ALIGN_CLAMP_ORIGIN","END");
			SaveMCCLog("INIT_CLAMP_ORIGIN","END");

			Data->Inc();
			break;

		case 19:
			HomeMsg = "Lift pin home search start.";
			Percent = 35;
			
			if( AutoStage->CheckGlassExist() == true )
			{
				LogEqp->AddLog("[INIT][CHECK] Glass exist. Vacuum on");
				JobDataList->Start("VacuumOn");
			}
			else
			{
				LogEqp->AddLog("[INIT][CHECK] Glass not exist. Vacuum off");
				JobDataList->Start("VacuumOff");
			}

			JobDataList->Start("LiftInit");

			SaveMCCLog("INIT_LIFT_ORIGIN","START");

			LogEqp->AddLog("[INIT] Lift pin home search start.");
			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );
			Data->Inc();
			break;

		case 20:

			if( JobDataList->GetState("LiftInit") != jbsNone ) break;

			SaveMCCLog("INIT_LIFT_ORIGIN","END");

			HomeMsg = "Lift pin home search finish.";
			Percent = 40;
			LogEqp->AddLog("[INIT] Lift pin home search finish.");
			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );
			Data->Inc();
			break;

		case 21 :
//			JobDataList->Start("ShutterOpen");

			HomeMsg = "Shutter Open";
			Percent = 45;
			LogEqp->AddLog("[INIT] ShutterOpen.");
			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );
			Data->Inc();
			break;

		case 22 :
			if( JobDataList->GetState("ShutterOpen") == jbsRun ) break;

			HomeMsg = "Shutter Open Finish";
			Percent = 50;
			LogEqp->AddLog("[INIT] Shutter Open Finish.");
			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );
			Data->Inc();
			break;

		case 25:
			HomeMsg = "Linear and Stage home search start";
			Percent = 60;

			SaveMCCLog("INIT_LIN_STG_ORIGIN","START");

			JobDataList->Start("LinearInit");
			JobDataList->Start("StageInit");
			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );

			Data->Seq = 30;
			break;


		case 30:
			if( JobDataList->GetState("LinearInit") != jbsNone) break;
			if( JobDataList->GetState("StageInit" ) != jbsNone) break;

			SaveMCCLog("INIT_LIN_STG_ORIGIN","END");

			HomeMsg = "Linear / Stage home search finished";
			Percent = 85;
			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );

			JobDataList->Start("MoveToFirstPosition");

			HomeMsg = "Ready position move start";
			Percent = 95;

			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );
			LogEqp->AddLog("[INIT] Ready position move start --------------------");
			Data->Inc();
			break;

		case 31:
			if (JobDataList->GetState("MoveToFirstPosition") != jbsNone) break;
			HomeMsg = "Ready position move finish";
			Percent = 100;
			LogEqp->AddLog("[INIT] Ready position move finish --------------------");
			PostMessage(frmInitialize->Handle , UM_INITIALIZE, Percent, (LPARAM) HomeMsg.c_str() );
			Data->Seq = 300;
		break;

		case 300:
			// Kevin add : EQP Initialized Flag
			RunData->RunData["RUN"]["INIT"] = "INIT";
			RunData->Save();

			RunData->RunData["RUN"]["EXECUTE"] = "Machine Ready";

			// Kevin 2016.01.26 : Modify (ÇÁ·Î±×·¥ ´À·ÁÁü Çö»ó ¶§¹®¿¡ ¼öÁ¤)
			JobDataList->Start("LinearDistanceCalculation"); // Kevin Add : Linear Distance

			JobDataList->Start("AmpCheck"); // Kevin Amp Check Start Add

			LogEqp->AddLog("[INIT] Home search finished --------------------");

			SaveMCCLog("INIT_HEAD_ORIGIN","END");

			//HEEHO :
			HWEngine->OnOff["MAINT_KEY_LOCK"] = ioOff;
			// 180503 added by james
			MessageDlg("Initialize Completed.", mtInformation, TMsgDlgButtons() << mbOK, 0);
			//

			Init_Running_flag = true; //shinbh 20200715	:	[add]Interlock flag

			CIM_STATE.EQPSTATE = eqsPM;

			Data->Stop();
			SendMessage(MainForm->Handle , UM_UIUPDATE , SM_INIT_STOP , 0);
		break;

		default : Data->Inc(); break;
	}

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[INIT][INTERLOCK] Robot Arim In Check NG");
	}

	if( Code != "" )
	{
		HWEngine->AllStop();
		Data->Alarm(Code);
		return;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoInitial::LinearInit(_JobData *Data)
{
	String Code = "";

	switch(Data->Seq)
    {
		case 0 :
			Data->Seq = 10;
			break;

		case 10 :
			if (AutoStage->CheckRobotArmIn(Code) == true)
			{
				Data->Alarm(Code);
				break;
			}
			Data->Seq = 20;
			break;

		case 20:
			LogEqp->AddLog("[INIT][CMD] Linear motor homing start");

			SaveMCCLog("INIT_LIN_ORIGIN","START");
			SaveMCCLog("INIT_LIN_HEAD1_X_ORIGIN","START");
			SaveMCCLog("INIT_LIN_HEAD1_Y_ORIGIN","START");
			SaveMCCLog("INIT_LIN_HEAD2_X_ORIGIN","START");
			SaveMCCLog("INIT_LIN_HEAD2_Y_ORIGIN","START");
			SaveMCCLog("INIT_LIN_HEAD3_X_ORIGIN","START");
			SaveMCCLog("INIT_LIN_HEAD3_Y_ORIGIN","START");
			SaveMCCLog("INIT_LIN_HEAD4_X_ORIGIN","START");
			SaveMCCLog("INIT_LIN_HEAD4_Y_ORIGIN","START");

			HWEngine->Command("dis plc 0..31");
			Data->Inc();
			break;

		case 21 :
			HWEngine->OnOff["LIN_AMP1_CTRL_ON"] = ioOff;
//			HWEngine->OnOff["LIN_AMP2_CTRL_ON"] = ioOff;
			Data->SetTimeOut(500);

			LogEqp->AddLog("[INIT][CMD] Linear amp OFF");
			Data->Inc();
			break;

		case 22 :
			if (Data->CheckTimeOut() == true)
			{
				HWEngine->OnOff["LIN_AMP1_CTRL_ON"] = ioOn;
//				HWEngine->OnOff["LIN_AMP2_CTRL_ON"] = ioOn;
				Data->SetTimeOut(1000);
				LogEqp->AddLog("[INIT][CMD] Linear amp ON");
				Data->Inc();
			}
			break;

		case 23 :
			if( Data->CheckTimeOut() == true )
			{
				HWEngine->Command("$$$");
				Data->SetTimeOut(10000);  // Data->SetTimeOut(5000) -> 10000;
				LogEqp->AddLog("[INIT][CMD] Linear controller init (10sec Delay)");
				Data->Inc();
			}
			break;

		case 24 :
            if (Data->CheckTimeOut() == true)
			{
//				HWEngine->Command("ena plc 4"); //,9");
				HWEngine->Command("enable plc 4"); //,9");//ck3m
				LogEqp->AddLog("[INIT][CMD] ena plc 4");
				Data->Inc();
			}
			break;

		case 25 :
			// Kevin Simulation Mode
			if(HWCommon->Simulation == true)
			{
				Data->Inc();
				break;
            }

//			if (HWEngine->Command("P4000") == "1")
			if (HWEngine->Command("P400") == "P400=1")//ck3m
			{
				Data->Inc();
            }
			break;

		case 26 :
			LogEqp->AddLog("[INIT][CMD] Linear motor homing finished");
            Data->Inc();
			break;

		case 27 :
			SaveMCCLog("INIT_LIN_HEAD1_X_ORIGIN","END");
			SaveMCCLog("INIT_LIN_HEAD1_Y_ORIGIN","END");
			SaveMCCLog("INIT_LIN_HEAD2_X_ORIGIN","END");
			SaveMCCLog("INIT_LIN_HEAD2_Y_ORIGIN","END");
			SaveMCCLog("INIT_LIN_HEAD3_X_ORIGIN","END");
			SaveMCCLog("INIT_LIN_HEAD3_Y_ORIGIN","END");
			SaveMCCLog("INIT_LIN_HEAD4_X_ORIGIN","END");
			SaveMCCLog("INIT_LIN_HEAD4_Y_ORIGIN","END");
			SaveMCCLog("INIT_LIN_ORIGIN","END");

            Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoInitial::StageInit(_JobData *Data)
{
	String Code = "";
	int TimeOut;

	switch(Data->Seq)
	{
		case 0:
			LogEqp->AddLog("[INIT][CMD] Stage home search");
			SaveMCCLog("INIT_STG_SRVO_ORIGIN","START");
			Data->Inc();
			break;

		case 1:
			if (AutoStage->CheckRobotArmIn(Code) == true)
			{
				Data->Alarm(Code);
				break;
			}
			Data->Inc();
			break;

		case 2:
			JobDataList->Start("MoveToTestingPos");
			JobDataList->Start("ServoOn");
			Data->Inc();
		break;

		case 3:
			if( JobDataList->GetState("MoveToTestingPos") != jbsNone ) break;
			if( JobDataList->GetState("ServoOn") != jbsNone ) break;
			Data->Seq = 10;
			break;

		case 10:
			if ( AutoStage->CheckStagePull(Code) == false )
			{
				Data->Alarm("2020");
				LogEqp->AddLog("[INIT][CMD] Stage work position check..NG");
				break;
			}

			LogEqp->AddLog("[INIT][CMD] Stage work position check..OK");
			Data->Inc();
			break;

		case 11:
			HWEngine->StartHoming("STAGE_INDEX");
			HWEngine->StartHoming("STAGE_THETA");

			SaveMCCLog("INIT_STG_SRVO_ORIGIN","START");
			SaveMCCLog("INIT_STG_THETA_ORIGIN","START");

			LogEqp->AddLog("[INIT][CMD] Index/Theta homing start");
			Data->Inc();
			break;

		case 12:
			if (HWEngine->IsHome("STAGE_THETA") == false  ) break;
			if (HWEngine->IsHome("STAGE_INDEX") == false  ) break;

			SaveMCCLog("INIT_STG_SRVO_ORIGIN","END");
			SaveMCCLog("INIT_STG_THETA_ORIGIN","END");

			Data->Seq = 20;
			LogEqp->AddLog("[INIT][CHECK] Index/Theta homing finished");
			break;

		case 20:
			JobDataList->Variable["MoveIndexMotor"]["NewPos"]
				= PosData->Value["STAGE_POS"]["Angle Loading/Unloading"]["Value"];

			JobDataList->Start("MoveIndexMotor") ;

			Data->Inc();
			break;

		case 21:
			if( JobDataList->GetState("MoveIndexMotor") != jbsNone ) break;

			JobDataList->Variable["MoveThetaMotor"]["NewPos"]
				= PosData->Value["THETA_POS"]["Theta Loading/Unloading"]["Value"];

			JobDataList->Start("MoveThetaMotor") ;

			Data->Inc();
			break;

		case 22:
			if (JobDataList->GetState("MoveThetaMotor") != jbsNone) break;
            SaveMCCLog("INIT_STG_SRVO_ORIGIN","END");
			LogEqp->AddLog("[INIT][CMD] Stage home search finish");
			Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoInitial::MoveToFirstPosition(_JobData *Data)
{
	float speed = 0.0;

	switch(Data->Seq)
    {
		case 0 :
			Data->Seq = 10;
			break;

		case 10:
			if (HWEngine->IsMovingAll() == true) break;

			if( HWEngine->IsHome("FRONT_LEFT_CAMERA"  ) == false ) break;
			if( HWEngine->IsHome("FRONT_RIGHT_CAMERA" ) == false ) break;

			if( HWEngine->IsHome("REAR_LEFT_CAMERA"   ) == false ) break;
			if( HWEngine->IsHome("REAR_RIGHT_CAMERA"  ) == false ) break;


			if (HWEngine->IsHome("FRONT_LEFT_PUSHPULL" ) == false ) break;
			if (HWEngine->IsHome("REAR_LEFT_PUSHPULL"  ) == false ) break;
			if (HWEngine->IsHome("FRONT_RIGHT_PUSHPULL" ) == false ) break;
			if (HWEngine->IsHome("REAR_RIGHT_PUSHPULL"  ) == false ) break;

			speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_PUSHPULL"]  = speed;
			HWEngine->Speed["REAR_LEFT_PUSHPULL"]   = speed;
			HWEngine->Speed["FRONT_RIGHT_PUSHPULL"]  = speed;
			HWEngine->Speed["REAR_RIGHT_PUSHPULL"]   = speed;

			speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_CAMERA"]   = speed;
			HWEngine->Speed["FRONT_RIGHT_CAMERA"]  = speed;
			HWEngine->Speed["REAR_LEFT_CAMERA"]    = speed;
			HWEngine->Speed["REAR_RIGHT_CAMERA"]   = speed;


			HWEngine->Move["FRONT_LEFT_PUSHPULL"]  = PosData->GetPosData("FRONT_LEFT_POS", "Prober pin position", "Value");
			HWEngine->Move["REAR_LEFT_PUSHPULL"]   = PosData->GetPosData("REAR_LEFT_POS" , "Prober pin position", "Value");
			HWEngine->Move["FRONT_RIGHT_PUSHPULL"]  = PosData->GetPosData("FRONT_RIGHT_POS", "Prober pin position", "Value");
			HWEngine->Move["REAR_RIGHT_PUSHPULL"]   = PosData->GetPosData("REAR_RIGHT_POS" , "Prober pin position", "Value");

			HWEngine->Move["FRONT_LEFT_CAMERA"]    = PosData->GetPosData("FRONT_LEFT_POS", "Camera focus ready", "Value");
			HWEngine->Move["FRONT_RIGHT_CAMERA"]   = PosData->GetPosData("FRONT_RIGHT_POS", "Camera focus ready", "Value");
			HWEngine->Move["REAR_LEFT_CAMERA"]     = PosData->GetPosData("REAR_LEFT_POS", "Camera focus ready", "Value");
			HWEngine->Move["REAR_RIGHT_CAMERA"]    = PosData->GetPosData("REAR_RIGHT_POS", "Camera focus ready", "Value");

			Data->Inc();
			break;

		case 11:

			if (HWEngine->IsMovingAll() == true) break;
			if (JobDataList->GetState("MoveLinearAll") == jbsRun)  break;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");
			Data->Inc();
			break;

		case 12:
			if (HWEngine->IsMovingAll() == true) break;
            if (JobDataList->GetState("MoveLinearAll") == jbsRun)  break;
			Data->Inc();
			break;

		case 13:
            Data->Stop();
			break;

	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoInitial::MotorInit(_JobData* Data)
{
	String name = Data->Variable["MotorName"];

	HWEngine->HomeExecute();

	switch( Data->Seq )
	{
	   case 0:
			HWEngine->StartHoming(name);
			LogEqp->AddLog(name + " home search start");
			Data->Inc();
	   break;

	   case 1:
			if (HWEngine->IsHome(name) == false  ) break;

			LogEqp->AddLog(name + " homing finished");
			Data->Stop();
	   break;
	}
}
//---------------------------------------------------------------------------

