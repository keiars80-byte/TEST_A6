//---------------------------------------------------------------------------

#pragma hdrstop

#include "uAutoStage.h"

#include "uCommon.h"
#include "uHWCommon.h"
#include "uHWEngineObject.h"
#include "uLogCommon.h"

#include "uDMCIMComm.h"

#include "uAutoLinear.h"
#include "uAutoStage.h"
#include "uAutoTester.h"

#include "uXMLEtcData.h"
#include "uXMLRunData.h"
#include "uXMLPPID_4Head2.h"
#include "uXMLSpeedData.h"
#include "uXMLOptionData.h"
#include "uXMLTimeData.h"
#include "uXMLPosData.h"

#include "uFrmMain.h"
#include "uFrmLogIn.h"
#include "uFrmPM_KR.h"
#include "dm_MCC.h"
#include "uIONComm.h"
#include "dm_FDC.h"

#include "clsEMSInterlock.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

_AutoStage *AutoStage;

_AutoStage::_AutoStage()
{
	JobDataList->Add("LiftInit"				, jbl10	   , &LiftInit			);
	JobDataList->Add("LiftUp"            	, jbl10    , &LiftUp        	);
	JobDataList->Add("LiftDown"             , jbl10    , &LiftDown      	);
	JobDataList->Add("LiftDisable"          , jbl10    , &LiftDisable      	);
	JobDataList->Add("LiftEnable"           , jbl10    , &LiftEnable      	);
	JobDataList->Add("LiftMove"       	    , jbl10    , &LiftMove			);
	JobDataList->AddVariable("LiftMove"		,  "NewPos", 0.0);

	JobDataList->Add("ClampUp"           	, jbl10    , &ClampUp           );
	JobDataList->Add("ClampDown"         	, jbl10    , &ClampDown         );
	JobDataList->Add("UDClampUp"           	, jbl10    , &UDClampUp         );
	JobDataList->Add("LDClampDown"         	, jbl10    , &LDClampDown       );
	JobDataList->Add("GuidePush"         	, jbl10    , &GuidePush         );
	JobDataList->Add("GuidePull"         	, jbl10    , &GuidePull         );
	JobDataList->Add("AlignPush"       		, jbl10    , &AlignPush         );
	JobDataList->Add("AlignPull"       		, jbl10    , &AlignPull         );

	JobDataList->Add("ClampDown_Half"    	, jbl10    , &ClampDown_Half         );

	JobDataList->Add("ServoOn"      		, jbl10    , &ServoOn           );
	JobDataList->Add("ServoOff"      		, jbl10    , &ServoOff     	    );

	JobDataList->Add("MoveToLoadingPos"  	, jbl10    , &MoveToLoadingPos  );
	JobDataList->Add("MoveToTestingPos"  	, jbl10    , &MoveToTestingPos  );

	JobDataList->Add("ShutterOpen"       	, jbl10    , &ShutterOpen       );
	JobDataList->Add("ShutterClose"      	, jbl10    , &ShutterClose      );

	JobDataList->Add("PreAlign"          	, jbl10    , &PreAlign          );
	JobDataList->AddVariable("PreAlign",  "MCC", "");
	JobDataList->Add("PreAlign_Manual"      , jbl10    , &PreAlign_Manual   );
	JobDataList->AddVariable("PreAlign_Manual",  "Type", "");

	JobDataList->Add("ClampUp_Manual"          	, jbl10    , &ClampUp_Manual          );
	JobDataList->Add("GuidePush_Manual"          	, jbl10    , &GuidePush_Manual          );
	JobDataList->Add("AlignPush_Manual"          	, jbl10    , &AlignPush_Manual          );

	//jeonjaehoon 20200325 : repeat test
	JobDataList->Add("RepeatIndexMotor"    	, jbl10    , &RepeatIndexMotor    );
	JobDataList->AddVariable("RepeatIndexMotor",  "NewPos_0", 0.0);
	JobDataList->AddVariable("RepeatIndexMotor",  "NewPos_180", 0.0);


	JobDataList->Add("MoveIndexMotor"    	, jbl10    , &MoveIndexMotor    );
	JobDataList->AddVariable("MoveIndexMotor",  "NewPos", 0.0);

	JobDataList->Add("MoveThetaMotor"    	, jbl10    , &MoveThetaMotor    );
	JobDataList->AddVariable("MoveThetaMotor",  "NewPos", 0.0);

	JobDataList->Add("VacuumBlowOn"    		, jbl10    , &VacuumBlowOn      );
	JobDataList->Add("VacuumBlowOff"     	, jbl10    , &VacuumBlowOff     );

	JobDataList->Add("VacuumDestroyOn"     	, jbl10    , &VacuumDestroyOn     );

	JobDataList->Add("VacuumOn"      		, jbl10    , &VacuumOn   	    );
	JobDataList->Add("VacuumOn_2"      		, jbl10    , &VacuumOn_2   	    );
	JobDataList->AddVariable("VacuumOn",  "MCC", "");
	JobDataList->Add("VacuumOff"     		, jbl10    , &VacuumOff   	    );

	JobDataList->Add("MakeRunReadyPos"		,jbl10	   , &MakeRunReadyPos   );
	JobDataList->Add("MakeLoadReadyPos"		,jbl10	   , &MakeLoadReadyPos  );

	JobDataList->Add("IonizerOn"			,jbl10	   , &IonizerOn	   		);
	JobDataList->Add("IonizerOff"			,jbl10	   , &IonizerOff	    );

	JobDataList->Add("CheckIonizerInterlock",jbl10	   , &CheckIonizerInterlock	    );

	JobDataList->Add("FFUOn"          		, jbl10    , &FFUOn       	    );
	JobDataList->Add("FFUOff"         		, jbl10    , &FFUOff       	    );

	JobDataList->Add("MachineLampOn"      	, jbl10    , &MachineLampOn     );
	JobDataList->Add("MachineLampOff"     	, jbl10    , &MachineLampOff    );

	JobDataList->Add("DoorLockFreeOn"      	, jbl10    , &DoorLockFreeOn    );
	JobDataList->Add("DoorLockFreeOff"     	, jbl10    , &DoorLockFreeOff   );

	JobDataList->Add("MaintModeChange"     	, jbl10    , &MaintModeChange   );
	JobDataList->Add("AutoModeChange"       , jbl10    , &AutoModeChange    );

	JobDataList->Add("LightCurtainMuting_On" , jbl0     , &LightCurtainMuting_On );    //Shinbh	20230418	:	[add] Light Curtain Muting Seq
	JobDataList->Add("LightCurtainMuting_Off", jbl0     , &LightCurtainMuting_Off );   // Shinsw 2024.06.26 : [add] Light Curtain Muting Off Seq

	// Kevin Add 2015.01.14 : Sensor check add
	JobDataList->Add("ChkCDA"     	        , jbl0     , &ChkCDA          	);
	JobDataList->Add("ChkVAC"     	        , jbl0     , &ChkVAC         	);
	JobDataList->Add("ChkVIS"     	        , jbl0     , &ChkVIS        	);
	JobDataList->Add("ChkISOLATOR"          , jbl0     , &ChkISOLATOR   	);
	// Kevin Add 2015.07.09 : FFU check add
	JobDataList->Add("ChkFFU"       		, jbl0     , &ChkFFU   			);

	m_bGlsExist = false;
}

_AutoStage::~_AutoStage()
{

}

void _fastcall _AutoStage::LiftUp(_JobData *Data)
{
	String Code = "";
	AnsiString log = "";
	String DelayMiddle1 = "";
	String DelayMiddle2 = "";

	float liftpos = 0;
	float liftacc = 0;
	float liftspd = 0;

	int TimeOut = 0;
	int Delay = 0;

	if( CheckLinearSafePos2(Code) == false )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Linear Safety Pos Check NG");
	}
	else if( CheckLoadingPos(Code) == false )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Stage Safety Pos Check NG");
	}
	else if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Probe Card Safety Pos Check NG");
	}
	else if( CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Robot Arm In Check NG");
	}
	else if( CheckAlignPull(Code) == false )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Align Clamp Pull check NG");
	}
	else if( CheckGuidePull(Code) == false )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Guide Clamp Pull check NG");
	}

	if( Code != "" )
	{
		if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :

			LogEqp->AddLog("[LIFT_UP][START] Lift pin up---------");
			s_Running_time.LiftUp_Time[4] = FormatDateTime("hhmmss",Now());
			SaveMCCLog("LIFT_UP_Z","START");
			SaveMCCLog("Y_LIFT_UP","START");
			PreAlignFinished = false;

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Lift Up/Down"]["Value"]) ;
			Data->SetTimeOut(TimeOut);

			if( CheckLiftUp(Code) == true )
			{
				LogEqp->AddLog("[LIFT_UP][CHECK] Lift pin up skip - already up status");
				Data->Seq = FINAL_STEP;
				break;
			}

			Data->Seq++;
		break;

		case 1 :
			JobDataList->Start("LiftEnable");
			JobDataList->Start("VacuumOff");
			SaveMCCLog(MCC_Msg+"_CDA_BLOW_OFF","START");

			if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				SaveMCCLog(MCC_Msg+"_IONIZER_ON","START");
				SaveMCCLog("Y_IONIZER_ON","START");

				// Shinsw 2024.08.21 : Ionizer Job del
//				if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOn");
				HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOn;
				LogEqp->AddLog("[X-RAY IONIZER] LIFT UP ON");

				// Shinsw 2024.06.28 : Ionizer Interlock Alarm add.
				JobDataList->Start("CheckIonizerInterlock");
			}
			else
			{
				HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
			}

			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("LiftEnable") != jbsNone ) break;
			if( JobDataList->GetState("VacuumOff")  != jbsNone ) break;
			SaveMCCLog(MCC_Msg+"_CDA_BLOW_OFF","END");

			SaveMCCLog("Y_IONIZER_ON","END");
			SaveMCCLog(MCC_Msg+"_IONIZER_ON","END");

			Data->Seq++;
		break;

		case 3 :
			if( HWEngine->IOExist["LIFT_UP"] == true )
			{
				HWEngine->OnOff["LIFT_UP"] 	= ioOn;
				HWEngine->OnOff["LIFT_DOWN"] 	= ioOff;
				s_Running_time.running_time_Lift_Total = Now();
				s_Running_time.running_time_Lift = Now();
			}
			else
			{
				liftpos = StrToFloatDef(PosData->GetPosData("LIFT_POS","Middle1","Value"),0);
				liftacc = StrToFloatDef(SpeedData->Value["STAGE"]["Lift LowAcc"]["Value"],0);
				liftspd = StrToFloatDef(SpeedData->Value["STAGE"]["Lift Low"]["Value"],0);

				s_Running_time.running_time_Lift_Total = Now();
				s_Running_time.running_time_Lift = Now();

				HWEngine->AccTime["LIFT_1"] = liftacc;
				HWEngine->AccTime["LIFT_2"] = liftacc;
				HWEngine->Speed["LIFT_1"] = liftspd;
				HWEngine->Speed["LIFT_2"] = liftspd;

				HWEngine->Move["LIFT_1"] = liftpos;
				HWEngine->Move["LIFT_2"] = liftpos;
				SaveMCCLog("LIFT_UP_MID1_Z","START");
			}
			Data->Seq++;
		break;

		case 4 :
			if( HWEngine->IOExist["LIFT_UP"] == true )
			{
				if( CheckLiftUp(Code) == false ) break;
				s_Running_time.LiftUp_Time[0] = "0";
				s_Running_time.LiftUp_Time[1] = "0";
				s_Running_time.LiftUp_Time[2] = "0";
				Data->Seq = 9;
				break;
			}
			else
			{
				if( HWEngine->IsMoving["LIFT_1"] == true ) break;
				if( HWEngine->IsMoving["LIFT_2"] == true ) break;
				SaveMCCLog("LIFT_UP_MID1_Z","END");
			}
			//Middle 1 running Time
			s_Running_time.LiftUp_Time[0] = FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_Lift);
			s_Running_time.running_time_Lift = Now();

			DelayMiddle1= TimeData->Value["DELAY"]["Lift Mid1"]["Value"];
			Data->SetDelay(StrToInt(DelayMiddle1));
			LogEqp->AddLog("[DELAY] Lift Middle1 Delay Set : " + TimeData->Value["DELAY"]["Lift Mid1"]["Value"] + "ms");

			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckDelay() == false ) break;

			liftpos = StrToFloatDef(PosData->GetPosData("LIFT_POS","Middle2","Value"),0);
			liftacc = StrToFloatDef(SpeedData->Value["STAGE"]["Lift LowAcc"]["Value"],0);
			liftspd = StrToFloatDef(SpeedData->Value["STAGE"]["Lift Move"]["Value"],0);

			HWEngine->AccTime["LIFT_1"] = liftacc;
			HWEngine->AccTime["LIFT_2"] = liftacc;
			HWEngine->Speed["LIFT_1"] = liftspd;
			HWEngine->Speed["LIFT_2"] = liftspd;

			HWEngine->Move["LIFT_1"] = liftpos;
			HWEngine->Move["LIFT_2"] = liftpos;
			SaveMCCLog("LIFT_UP_UP_Z","START");

			Data->Seq++;
		break;

		case 6 :
			if( HWEngine->IsMoving["LIFT_1"] == true ) break;
			if( HWEngine->IsMoving["LIFT_2"] == true ) break;

			//Middle 2 running Time
			s_Running_time.LiftUp_Time[1] = FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_Lift);
			s_Running_time.running_time_Lift = Now();

			DelayMiddle2= TimeData->Value["DELAY"]["Lift Mid2"]["Value"];
			Data->SetDelay(StrToInt(DelayMiddle2));
			LogEqp->AddLog("[DELAY] Lift Middle2 Delay Set : " + TimeData->Value["DELAY"]["Lift Mid2"]["Value"] + "ms");

			Data->Seq++;
		break;

		case 7 :
        	if( Data->CheckDelay() == false ) break;

			liftpos = StrToFloatDef(PosData->GetPosData("LIFT_POS","Up","Value"),0);
			liftacc = StrToFloatDef(SpeedData->Value["STAGE"]["Lift NormalAcc"]["Value"],0);
			liftspd = StrToFloatDef(SpeedData->Value["STAGE"]["Lift Low"]["Value"],0);

    		HWEngine->AccTime["LIFT_1"] = liftacc;
    		HWEngine->AccTime["LIFT_2"] = liftacc;
			HWEngine->Speed["LIFT_1"] = liftspd;
			HWEngine->Speed["LIFT_2"] = liftspd;

    		HWEngine->Move["LIFT_1"] = liftpos;
    		HWEngine->Move["LIFT_2"] = liftpos;

			Data->Seq++;
		break;

		case 8 :
			if( HWEngine->IsMoving["LIFT_1"] == true ) break;
			if( HWEngine->IsMoving["LIFT_2"] == true ) break;
			SaveMCCLog("LIFT_UP_UP_Z","END");

			Delay = StrToInt(TimeData->Value["DELAY"]["Lift Up"]["Value"]);
			Data->SetDelay(Delay);
			LogEqp->AddLog("[DELAY] Lift Up Delay Set : " + TimeData->Value["DELAY"]["Lift Up"]["Value"] + "ms");

			Data->Seq++;
		break;

		case 9 :
			if( Data->CheckDelay() == false ) break;

			LogEqp->AddLog("[DELAY] Lift Up Delay ... OK");

			if( CheckLiftUp(Code) == true )
			{
				LogEqp->AddLog("[LIFT][CHECK] Lift pin up..ok ");
				LogEqp->AddLog("[TIME] Lift Up :" + FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_Lift_Total));

				SaveMCCLog(MCC_Msg+"_IONIZER_OFF","START");

				if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");

				if( HWEngine->IOExist["LIFT_UP"] == false )
				{
					s_Running_time.LiftUp_Time[2] = FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_Lift);
				}
					s_Running_time.LiftUp_Time[3] = FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_Lift_Total);
				// Kevin add 2016.02.17 : Lift Disable after lift up
				JobDataList->Start("LiftDisable");

				Data->Seq++;
				break;
			}

			Data->Alarm(Code);
		break;

		case 10 :
			SaveMCCLog(MCC_Msg+"_IONIZER_OFF","END");

			Data->Seq = FINAL_STEP;
		break;

		case FINAL_STEP :

			// Kevin add 2016.02.17 : Lift Disable after lift up
			if( JobDataList->GetState("LiftDisable") == jbsRun ) break;

			if( CheckGlassCrackUp(Code) == true )
			{
				LogEqp->AddLog("[LIFT][ERROR] Glass Crack Sensing -------");
				if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");
				Data->Alarm(Code);
				break;
			}

			LogEqp->AddLog("[LIFT][END] Lift pin up -------");
			SaveMCCLog("X_LIFT_UP_CHECK","START");
			SaveMCCLog("Y_LIFT_UP","END");
			SaveMCCLog("X_LIFT_UP_CHECK","END");
			SaveMCCLog("LIFT_UP_Z","END");

			Data->Stop();
		break;
	}

	if( Data->CheckTimeOut() == true )
	{
		if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");
		Data->Alarm("2013");
		return;
	}
}

void _fastcall _AutoStage::LiftDown(_JobData *Data)
{
	String Code = "";
	AnsiString log = "";

	int TimeOut = 0;
	int Delay = 0;

	float liftpos = 0;
	float liftacc = 0;
	float liftspd = 0;

	bool ret1, ret2;

	if( CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[LIFT_DOWN][INTERLOCK] Robot Arim In Check NG");
	}
	else if( CheckAlignPull(Code) == false )
	{
		LogEqp->AddLog("[LIFT_DOWN][INTERLOCK] Align Clamp Pull check NG");
	}
	else if( CheckGuidePull(Code) == false )
	{
		LogEqp->AddLog("[LIFT_DOWN][INTERLOCK] Guide Clamp Pull check NG");
	}

	if( Code != "" )
	{
		if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[LIFT_DOWN][START] Lift pin down---------");
			s_Running_time.LiftDown_Time[4] = FormatDateTime("hhmmss",Now());
			SaveMCCLog("LIFT_DOWN","START");
			SaveMCCLog("Y_LIFT_DN","START");
			PreAlignFinished = false;

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Lift Up/Down"]["Value"]) ;
			Data->SetTimeOut(TimeOut);

			if( CheckLiftDown(Code) == true )
			{
				SaveMCCLog("X_LIFT_DN_CHECK","START");
				Data->Seq = FINAL_STEP;
				LogEqp->AddLog("[LIFT_DOWN][CHECK] Lift pin down skip - already down status");
				break;
			}

			Data->Seq++;
		break;

		case 1 :
			if( CheckGlassExist() == true )
			{
				JobDataList->Variable["VacuumOn"]["MCC"] = "LD";
				SaveMCCLog("LIFT_VAC_ON","START");
				JobDataList->Start("VacuumOn");
			}
			JobDataList->Start("LiftEnable");

			if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOn;
				LogEqp->AddLog("[X-RAY IONIZER] LIFT DOWN ON");

				if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOn");
//				HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOn;

				SaveMCCLog(MCC_Msg+"_IONIZER_ON","START");
				SaveMCCLog("Y_IONIZER_ON","START");

				// Shinsw 2024.06.28 : Ionizer Interlock Alarm add.
				JobDataList->Start("CheckIonizerInterlock");
			}
			else
			{
				HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
			}

			Delay = StrToInt(TimeData->Value["DELAY"]["Lift Down Before"]["Value"]);
			Data->SetDelay(Delay);

			LogEqp->AddLog("[DELAY] Lift Down Delay Set : " + TimeData->Value["DELAY"]["Lift Down Before"]["Value"] + "ms");

			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			LogEqp->AddLog("[DELAY] Lift Down Delay ... OK");

			if( JobDataList->GetState("VacuumOn")   != jbsNone ) break;
			if( JobDataList->GetState("LiftEnable") != jbsNone ) break;

			SaveMCCLog("Y_IONIZER_ON","END");
			SaveMCCLog(MCC_Msg+"_IONIZER_ON","END");

			SaveMCCLog("LIFT_VAC_ON","END");
			Data->Seq++;
		break;

		case 3 :
			if( HWEngine->IOExist["LIFT_UP"] == true )
			{
				HWEngine->OnOff["LIFT_UP"] 	= ioOff;
				HWEngine->OnOff["LIFT_DOWN"] 	= ioOn;
				s_Running_time.running_time_Lift = Now();
				s_Running_time.running_time_Lift_Total = Now();
			}
			else
			{
				liftpos = PosData->GetPosData("LIFT_POS","Middle1","Value");
				liftacc = StrToFloatDef(SpeedData->Value["STAGE"]["Lift LowAcc"]["Value"],0);
				liftspd = StrToFloatDef(SpeedData->Value["STAGE"]["Lift Move"]["Value"],0);

				s_Running_time.running_time_Lift = Now();
				s_Running_time.running_time_Lift_Total = Now();
				HWEngine->AccTime["LIFT_1"] = liftacc;
				HWEngine->AccTime["LIFT_2"] = liftacc;
				HWEngine->Speed["LIFT_1"] = liftspd;
				HWEngine->Speed["LIFT_2"] = liftspd;

				HWEngine->Move["LIFT_1"] = liftpos;
				HWEngine->Move["LIFT_2"] = liftpos;
			}
			Data->Seq++;
		break;

		case 4 :
			if( HWEngine->IOExist["LIFT_UP"] == true )
			{
				String sCode;
				if( CheckLiftDown( sCode ) == false ) break;

				Data->Seq = 7;
				break;
			}

			if( HWEngine->IsMoving["LIFT_1"] == true ) break;
			if( HWEngine->IsMoving["LIFT_2"] == true ) break;

			Data->Seq++;
		break;

		case 5 :
			liftpos = PosData->GetPosData("LIFT_POS","Down","Value");
			liftacc = StrToFloatDef(SpeedData->Value["STAGE"]["Lift LowAcc"]["Value"],0);
			liftspd = StrToFloatDef(SpeedData->Value["STAGE"]["Lift Low"]["Value"],0);

			HWEngine->AccTime["LIFT_1"] = liftacc;
			HWEngine->AccTime["LIFT_2"] = liftacc;
			HWEngine->Speed["LIFT_1"] = liftspd;
			HWEngine->Speed["LIFT_2"] = liftspd;

			HWEngine->Move["LIFT_1"] = liftpos;
			HWEngine->Move["LIFT_2"] = liftpos;

			Data->Seq++;
		break;

		case 6 :
			if( HWEngine->IsMoving["LIFT_1"] == true ) break;
			if( HWEngine->IsMoving["LIFT_2"] == true ) break;
			LogEqp->AddLog("[LIFT_DOWN][CHECK] Negative Move Complete.");
			LogEqp->AddLog("[TIME] Lift Down :" + FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_Lift));
			s_Running_time.LiftDown_Time[3] = FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_Lift);
			s_Running_time.running_time_Lift = 0;
			Data->Seq++;
		break;

		case 7 :
			if( CheckLiftDown(Code) == true )
			{
				LogEqp->AddLog("[LIFT][CHECK] Lift pin down..ok ");
				JobDataList->Start("LiftDisable");

				if( HWEngine->IOExist["LIFT_UP"] == true )
				{
					s_Running_time.LiftDown_Time[3] = FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_Lift);
					s_Running_time.running_time_Lift = 0;
				}
				SaveMCCLog(MCC_Msg+"_IONIZER_OFF","START");
				if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");

				SaveMCCLog("X_LIFT_DN_CHECK","START");
				Data->Seq++;
			}
			else
			{
				LogEqp->AddLog("[LIFT][CHECK] Lift pin down check..error ");

				if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");
				Data->Alarm("2014");
			}
		break;

		case 8 :
			if( JobDataList->GetState("LiftDisable") != jbsNone ) break;

			// Shinsw 20240725 MCC Modify : Ionizer On End 위치 변경.
			SaveMCCLog(MCC_Msg+"_IONIZER_OFF","END");

			Data->Seq = FINAL_STEP;
		break;

		case FINAL_STEP :

			if(	PosData->Value["ETC"]["Glass Crack Check Lift Down"]["Value"] == "TRUE" )
			{
				if( CheckGlassCrackDown(Code) == true )
				{
					Data->Alarm("2300");
					break;
				}
			}

			LogEqp->AddLog("[LIFT][END] Lift pin down -------");

			SaveMCCLog("Y_LIFT_DN","END");
			SaveMCCLog("X_LIFT_DN_CHECK","END");
			SaveMCCLog("LIFT_DOWN","END");

			Data->Stop();
		break;
	}

	if( Data->CheckTimeOut() == true )
	{
		if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");
		Data->Alarm("2014");
		return;
	}
}

void _fastcall _AutoStage::ClampUp(_JobData *Data)
{
	String Code = "";
	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Clamp up");
			JobDataList->Stop("ClampDown");
			Data->Seq++;
		break;

		case 1 :
			if( HWEngine->IsMovingAll() == true ) break;
			Data->Seq++;
		break;

		case 2 :
			if( CheckClampUp(Code) == true )
			{
				LogEqp->AddLog("[CHECK] Clamp up skip - already up status");
				Data->Seq = 5;
			}
			else
			{
				Data->Seq++;
			}
		break;

		case 3 :
			if( CheckGlassType() == Full_Glass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 			HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] 	= ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		= ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]		= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]		= ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_2"] )		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] )		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_3" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_4" , "START");

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP_1" , "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP_2" , "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP_3" , "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_12" , "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_3" , "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_12" , "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_3" , "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "END");
			}
			else if( CheckGlassType() == One_HalfGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] 		= ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]			= ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_2"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_3" , "START");

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_UP_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_UP_2" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_12" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_12" , "END");
			}
			else if( CheckGlassType() == Two_HalfGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 			HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] )		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] 			= ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] 	= ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]			= ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_4"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"] = ioOn;

					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_UP_3" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_UP_4" , "START");

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP_3" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_UP_3" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_UP_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_34", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_3", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_12", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_34", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_3", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_12", "END");
			}
			else if( CheckGlassType() == TwoGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 			HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] 		= ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] 			= ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] 	= ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]			= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]			= ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_2"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_4"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_3" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_UP_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_UP_2" , "START");

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP_3" , "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_UP_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_UP_2" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_UP_3" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_UP_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_12", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_UP_3", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_12" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_34" , "START");

				SaveMCCLog("Y_ALIGN_CLAMP_UP_3", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_12" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_34" , "END");
			}
			else
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] 		= ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 			HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] 			= ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] 	= ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] 	= ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"] 		= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]			= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]			= ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"] 	= ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"] 	= ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"]	   	= ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"] 		= ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"] 		= ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"] 		= ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"] 	= ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_2"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"] 	= ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"] 	= ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_4"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"] 	= ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"] 		= ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"] 		= ioOn;

					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] 	= ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] 	= ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"] 	 	= ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"] 		= ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"] 		= ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"] 		= ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] 	= ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] 	= ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] 	= ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] 	= ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"] 		= ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"] 		= ioOff;
				}
            }
			s_Running_time.running_time_UpStamp = Now();

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Clamp Up/Down"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("[CMD] Clamp up");
			Data->Seq++;
		break;

		case 4:
			if( Clamp_Monitoring(UP) == true )
			{
				Data->Seq++;
			}
		break;

		case 5:
			if( CheckClampUp(Code) == true )
			{
//				LogEqp->AddLog("[Clamp State Check]");
//
//				LogEqp->AddLog("[Glass Type : " + IntToStr(CheckGlassType()) + " / Move Type : UP ]");
//				LogEqp->AddLog("[Glass Type] 0: Not_Exist, 1: One_HalfGlass, 2: Two_HalfGlass, 3: Full_Glass, 4: TwoGlass");
//
//				ClampStateCheck();

				LogEqp->AddLog("[CHECK] Clamp up..ok ");
				Data->Seq++;
				break;
			}

			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Clamp up");
				Data->Alarm("2002");
			}
		break;

		case 6:
			LogEqp->AddLog("[END] Clamp up");

    		Data->Stop();
		break;
	}
}


void _fastcall _AutoStage::ClampDown(_JobData *Data)
{
	String Code = "";

	int TimeOut = 0;


	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Clamp down");
			JobDataList->Stop("ClampUp");
    		Data->Seq++;
		break;

		case 1 :
			if( CheckClampDown(Code) == true )
    		{
    			LogEqp->AddLog("[CHECK] Clamp down skip - already down status");
				Data->Seq = 4;
    		}
    		else
			{
    			Data->Seq++;
    		}
		break;

		case 2 :
			if( CheckGlassType() == Full_Glass )
			{
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]= ioOn;
//
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;
//
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;
//
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;

				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		  HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	     = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )  HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"]  = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"]    = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]	     = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]	     = ioOn;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"]  = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"]  = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_2"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_4"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_3" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_4" , "START");

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN_1" , "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN_2" , "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN_3" , "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_12" , "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_3" , "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_12" , "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_3" , "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "END");
			}
			else if( CheckGlassType() == One_HalfGlass )
			{
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;

				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		  HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	     = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )  HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"]  = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"]    = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]	     = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]	     = ioOn;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"]  = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"]  = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_2"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_4"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_3" , "START");

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_DN_3" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_DN_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34" , "END");
			}
			else if( CheckGlassType() == Two_HalfGlass )
			{
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;
//
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;

				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		  HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	     = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )  HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"]  = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"]    = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]	     = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]	     = ioOn;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"]  = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"]  = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_2"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_4"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_DN_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_DN_2" , "START");

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN_3" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_DN_3" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_DN_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_DN_12", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_3", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34", "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_DN_12", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_3", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34", "END");
			}
			else if( CheckGlassType() == TwoGlass )
			{
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] 	= ioOn;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;
//
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;

				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		  HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	     = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )  HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"]  = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"]    = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]	     = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]	     = ioOn;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"]  = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"]  = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_2"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_4"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_3" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_DN_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_DN_2" , "START");

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN_3" , "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_DN_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_DN_2" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_DN_3" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_DN_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_DN_12", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_DN_3", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_12" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_DN_12", "END");

				SaveMCCLog("Y_ALIGN_CLAMP_DN_3", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_12" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34" , "END");
			}
			else
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		  HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	     = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )  HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"]  = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"]    = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]	     = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]	     = ioOn;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"]  = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"]  = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"] = ioOff;

					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_2"] )		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_2"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_CHECK_4"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;

					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_2"] )		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_4"] = ioOn;
				}
            }
			s_Running_time.running_time_DownStamp = Now();

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Clamp Up/Down"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("[CMD] Clamp down");

    		Data->Seq++;
		break;

		case 3:									//Shinbh 20200724	:	EtcStatus -> Running Time 표시
			if(Clamp_Monitoring(DOWN) == true)
			{
				Data->Seq++;
			}
		break;

		case 4 :
			if (CheckClampDown(Code) == true)
			{
				LogEqp->AddLog("[CHECK] Clamp down..ok ");

				Data->Seq++;
				break;
			}

			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Clamp down");
				Data->Alarm("2002");
			}
		break;

		case 5 :
			LogEqp->AddLog("[END] Clamp down");

			Data->Stop();
		break;
            }
}

void _fastcall _AutoStage::UDClampUp(_JobData *Data)
{
	String Code = "";
	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] UD Clamp up");
			JobDataList->Stop("ClampDown");
			SaveMCCLog("CLAMP_UP_UD" , "START");
			SaveMCCLog("GUIDE_CLAMP_UP_UD" , "START");
			SaveMCCLog("ALIGN_CLAMP_UP_UD" , "START");
			Data->Seq++;
		break;

		case 1 :
			if( HWEngine->IsMovingAll() == true ) break;
			Data->Seq++;
		break;

		case 2 :
			if( CheckClampUp(Code) == true )
			{
				LogEqp->AddLog("[CHECK] Clamp up skip - already up status");
				Data->Seq = 5;
			}
			else
			{
				Data->Seq++;
			}
		break;

		case 3 :
			if( CheckGlassType() == Full_Glass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] 	= ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 			HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		= ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]		= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]		= ioOff;

				SaveMCCLog("GUIDE_CLAMP_UP_1_UD" , "START");
				SaveMCCLog("GUIDE_CLAMP_UP_2_UD" , "START");
				SaveMCCLog("GUIDE_CLAMP_UP_3_UD" , "START");
				SaveMCCLog("GUIDE_CLAMP_UP_4_UD" , "START");

				SaveMCCLog("ALIGN_CLAMP_UP_1_UD" , "START");
				SaveMCCLog("ALIGN_CLAMP_UP_2_UD" , "START");
				SaveMCCLog("ALIGN_CLAMP_UP_3_UD" , "START");
				SaveMCCLog("ALIGN_CLAMP_UP_4_UD" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_12" , "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_3" , "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_12" , "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_3" , "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "END");
			}
			else if( CheckGlassType() == One_HalfGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] 		= ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]			= ioOff;

				SaveMCCLog("GUIDE_CLAMP_UP_1_UD" , "START");
				SaveMCCLog("GUIDE_CLAMP_UP_2_UD" , "START");
				SaveMCCLog("GUIDE_CLAMP_UP_3_UD" , "START");

				SaveMCCLog("ALIGN_CLAMP_UP_4_UD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_UP_1_UD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_UP_2_UD" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_12" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_12" , "END");
			}
			else if( CheckGlassType() == Two_HalfGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 			HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] )		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] 			= ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] 	= ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]			= ioOff;

				SaveMCCLog("GUIDE_CLAMP_UP_4_UD" , "START");
				SaveMCCLog("HALF_GUIDE_CLAMP_UP_3_UD" , "START");
				SaveMCCLog("HALF_GUIDE_CLAMP_UP_4_UD" , "START");

				SaveMCCLog("ALIGN_CLAMP_UP_3_UD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_UP_3_UD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_UP_4_UD" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_34", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_3", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_12", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_34", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_3", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_12", "END");
			}
			else if( CheckGlassType() == TwoGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] 		= ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 			HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] 			= ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] 	= ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]			= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]			= ioOff;

				SaveMCCLog("GUIDE_CLAMP_UP_1_UD" , "START");
				SaveMCCLog("GUIDE_CLAMP_UP_2_UD" , "START");
				SaveMCCLog("GUIDE_CLAMP_UP_3_UD" , "START");
				SaveMCCLog("GUIDE_CLAMP_UP_4_UD" , "START");
				SaveMCCLog("HALF_GUIDE_CLAMP_UP_1_UD" , "START");
				SaveMCCLog("HALF_GUIDE_CLAMP_UP_2_UD" , "START");

				SaveMCCLog("ALIGN_CLAMP_UP_3_UD" , "START");
				SaveMCCLog("ALIGN_CLAMP_UP_4_UD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_UP_1_UD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_UP_2_UD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_UP_3_UD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_UP_4_UD" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_UP_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_UP_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_UP_12", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_UP_3", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_12" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_34" , "START");

				SaveMCCLog("Y_ALIGN_CLAMP_UP_3", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_UP_4" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_12" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_UP_34" , "END");
			}
			else
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] 		= ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 			HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] 			= ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] 	= ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 		= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] 	= ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"] 		= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]			= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 			= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]			= ioOff;
            }
			s_Running_time.running_time_UpStamp = Now();
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Clamp Up/Down"]["Value"] );
			Data->SetTimeOut(TimeOut);

			LogEqp->AddLog("[CMD] UD Clamp up");
			Data->Seq++;
		break;

		case 4:
			if(Clamp_Monitoring(UDUP) == true)
			{
				LogEqp->AddLog("[CMD] Monitoring ok");
				Data->Seq++;
			}
		break;

		case 5:
			if( CheckClampUp(Code) == true )
			{
				LogEqp->AddLog("[CHECK] Clamp up..ok ");
				Data->Seq++;
				break;
			}

			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Clamp up");
				Data->Alarm("2002");
			}
		break;

		case 6:
			LogEqp->AddLog("[END] Clamp up");
			SaveMCCLog("GUIDE_CLAMP_UP_UD" , "END");
			SaveMCCLog("ALIGN_CLAMP_UP_UD" , "END");
			SaveMCCLog("CLAMP_UP_UD" , "END");

			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::LDClampDown(_JobData *Data)
{
	String Code = "";

	int TimeOut = 0;


	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] LD Clamp down");
			JobDataList->Stop("ClampUp");
			SaveMCCLog("CLAMP_DN_LD" , "START");
			SaveMCCLog("GUIDE_CLAMP_DN_LD" , "START");
			SaveMCCLog("ALIGN_CLAMP_DN_LD" , "START");
    		Data->Seq++;
		break;

		case 1 :
			if( CheckClampDown(Code) == true )
			{
    			LogEqp->AddLog("[CHECK] Clamp down skip - already down status");
				Data->Seq = 4;
    		}
    		else
			{
    			Data->Seq++;
    		}
		break;

		case 2 :
			if( CheckGlassType() == Full_Glass )
			{
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]= ioOn;
//
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;

				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		  HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	     = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )  HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"]  = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"]    = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]	     = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]	     = ioOn;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"]  = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"]  = ioOn;

				SaveMCCLog("GUIDE_CLAMP_DN_1_LD" , "START");
				SaveMCCLog("GUIDE_CLAMP_DN_2_LD" , "START");
				SaveMCCLog("GUIDE_CLAMP_DN_3_LD" , "START");
				SaveMCCLog("GUIDE_CLAMP_DN_4_LD" , "START");

				SaveMCCLog("ALIGN_CLAMP_DN_1_LD" , "START");
				SaveMCCLog("ALIGN_CLAMP_DN_2_LD" , "START");
				SaveMCCLog("ALIGN_CLAMP_DN_3_LD" , "START");
				SaveMCCLog("ALIGN_CLAMP_DN_4_LD" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_12" , "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_3" , "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_12" , "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_3" , "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "END");
			}
			else if( CheckGlassType() == One_HalfGlass )
			{
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;

				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		  HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	     = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )  HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"]  = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"]    = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]	     = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]	     = ioOn;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"]  = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"]  = ioOn;


				SaveMCCLog("GUIDE_CLAMP_DN_1_LD" , "START");
				SaveMCCLog("GUIDE_CLAMP_DN_2_LD" , "START");
				SaveMCCLog("GUIDE_CLAMP_DN_3_LD" , "START");

				SaveMCCLog("ALIGN_CLAMP_DN_4_LD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_DN_3_LD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_DN_4_LD" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34" , "END");
			}
			else if( CheckGlassType() == Two_HalfGlass )
			{
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;

				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		  HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	     = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )  HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"]  = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"]    = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]	     = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]	     = ioOn;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"]  = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"]  = ioOn;


				SaveMCCLog("GUIDE_CLAMP_DN_4_LD" , "START");
				SaveMCCLog("HALF_GUIDE_CLAMP_DN_1_LD" , "START");
				SaveMCCLog("HALF_GUIDE_CLAMP_DN_2_LD" , "START");

				SaveMCCLog("ALIGN_CLAMP_DN_3_LD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_DN_3_LD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_DN_4_LD" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_DN_12", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_3", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34", "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_DN_12", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_3", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34", "END");
			}
			else if( CheckGlassType() == TwoGlass )
			{
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] 	= ioOn;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;

				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		  HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	     = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		  HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 		 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )  HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"]  = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"]    = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]	     = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	  HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]	     = ioOn;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"]  = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"]  = ioOn;


				SaveMCCLog("GUIDE_CLAMP_DN_1_LD" , "START");
				SaveMCCLog("GUIDE_CLAMP_DN_2_LD" , "START");
				SaveMCCLog("GUIDE_CLAMP_DN_3_LD" , "START");
				SaveMCCLog("GUIDE_CLAMP_DN_4_LD" , "START");
				SaveMCCLog("HALF_GUIDE_CLAMP_DN_1_LD" , "START");
				SaveMCCLog("HALF_GUIDE_CLAMP_DN_2_LD" , "START");

				SaveMCCLog("ALIGN_CLAMP_DN_3_LD" , "START");
				SaveMCCLog("ALIGN_CLAMP_DN_4_LD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_DN_1_LD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_DN_2_LD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_DN_3_LD" , "START");
				SaveMCCLog("HALF_ALIGN_CLAMP_DN_4_LD" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_DN_12", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_DN_3", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_12" , "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34" , "START");

				SaveMCCLog("Y_GUIDE_CLAMP_DN_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_DN_4", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_DN_12", "END");

				SaveMCCLog("Y_ALIGN_CLAMP_DN_3", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_DN_4" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_12" , "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_DN_34" , "END");
			}
			else
			{
                if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]= ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;


				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	= ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;

			}

//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]= ioOn;
//
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;
//
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;
//
//
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;
//
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;
//
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"] 	= ioOn;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;
//
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;
//
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_1_2_3"] )HWEngine->OnOff["GUIDE_CLAMP_DOWN_1_2_3"] = ioOn;
//				if(HWEngine->IOExist["GUIDE_CLAMP_UP_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["GUIDE_CLAMP_DOWN_4"]= ioOn;
//
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_3"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"]= ioOn;
//				if(HWEngine->IOExist["ALIGN_CLAMP_UP_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_UP_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_CLAMP_DOWN_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"]= ioOn;
//
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;
//
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	= ioOff;
//				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;

			s_Running_time.running_time_DownStamp = Now();

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Clamp Up/Down"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("[CMD] Clamp down");

    		Data->Seq++;
		break;

		case 3:									//Shinbh 20200724	:	EtcStatus -> Running Time 표시
			if(Clamp_Monitoring(LDDOWN) == true)
			{
				Data->Seq++;
			}
		break;

		case 4 :
			if (CheckClampDown(Code) == true)
			{
				LogEqp->AddLog("[CHECK] Clamp down..ok ");

				Data->Seq++;
				break;
			}

			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Clamp down");
				Data->Alarm("2002");
			}
		break;

		case 5 :
			LogEqp->AddLog("[END] Clamp down");
			SaveMCCLog("GUIDE_CLAMP_DN_LD" , "END");
			SaveMCCLog("ALIGN_CLAMP_DN_LD" , "END");
            SaveMCCLog("CLAMP_DN_LD" , "END");
			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::GuidePull(_JobData *Data)
{
	String Code = "";

	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Guide pin pull");
			JobDataList->Stop("GuidePush");

			Data->Seq++;
		break;

		case 1 :
//			if( HWEngine->IsMovingAll() == true ) break;

			Data->Seq++;
		break;

		case 2 :
			if (CheckGuidePull(Code) == true)
    		{
				LogEqp->AddLog("[CHECK] Guide pin pull skip - already pull status");
				Data->Seq = 5;
    		}
    		else
    		{
    			Data->Seq++;
			}
		break;

		case 3 :
			if( CheckGlassType() == Full_Glass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_1_2_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_1_2_3"] = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_4"] ) 	 HWEngine->OnOff["GUIDE_CLAMP_PUSH_4"] 	   = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_1_2_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_1_2_3"] = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_4"] ) 	 HWEngine->OnOff["GUIDE_CLAMP_PULL_4"]	   = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_4"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_3" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_4" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_4", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_4", "END");

			}
			else if( CheckGlassType() == One_HalfGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_1_2_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_1_2_3"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_1_2_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_1_2_3"] = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"] = ioOff;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_3"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_3" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_123", "END");

			}
			else if( CheckGlassType() == Two_HalfGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_4"] 		 = ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_1_2"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_4"]		 = ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_1_2"] = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_4"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_BW_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_BW_2" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_PULL_12", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_4", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_PULL_12", "END");
			}
			else if( CheckGlassType() == TwoGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_PUSH_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_4"] 		 = ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_1_2"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_PULL_1_2_3"] 	 = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_4"]		 = ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_1_2"] = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] = ioOff;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_2"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_3" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_BW_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_BW_2" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_PUSH_12", "START");

				SaveMCCLog("Y_GUIDE_CLAMP_PULL_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_PULL_4", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_PUSH_12", "END");
			}
			else
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_PUSH_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_4"] 		 = ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_1_2"] = ioOff;

				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_PULL_1_2_3"] 	 = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_4"]		 = ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_1_2"] = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] = ioOff;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_2"] = ioOn;
				}
			}

			s_Running_time.running_time_G_PullStamp = Now();
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Guide Clamp Push/Pull"]["Value"] );
    		Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("[CMD] Guide Clamp pull ");

			SaveMCCLog("Y_GUIDE_CLAMP_PULL","START");

    		Data->Seq++;
		break;

		case 4:									//Shinbh 20200724	:	EtcStatus -> Running Time 표시
			if(Clamp_Monitoring(GUIDE_PULL) == true)
			{
				Data->Seq++;
			}
		break;

		case 5 :
			if (CheckGuidePull(Code) == true)
			{
				LogEqp->AddLog("[CHECK] Guide clamp pull..ok ");
				LogEqp->AddLog("[END] Guide clamp push");

				Data->Seq++;
				break;
			}

			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Guide clamp up");
				Data->Alarm("2004");
			}
		break;

		case 6 :
			LogEqp->AddLog("[END] Guide clamp pull");

			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::GuidePush(_JobData *Data)
{
	static double PushStamp = 0;

	String Code = "";

	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Guide clamp push");
			JobDataList->Stop("GuidePull");
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Guide Clamp Push/Pull"]["Value"] );
			Data->SetTimeOut(TimeOut);

    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMovingAll() == true ) return;
			Data->Seq++;
		break;

		case 2 :
			if( CheckGuidePull(Code) == false )
    		{
    			Data->Seq++;
    		}
    		else
    		{
    			Data->Seq = 5;
			}
		break;

		case 3 :
			JobDataList->Start("GuidePull");
    		Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("GuidePull") == jbsNone )
    		{
    			Data->Seq++;
    		}
		break;

		case 5 :
			if( CheckGlassType() == Full_Glass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_1_2_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_1_2_3"] = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_1_2_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_1_2_3"] = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_4"] ) 	 HWEngine->OnOff["GUIDE_CLAMP_PUSH_4"] 	   = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_4"] ) 	 HWEngine->OnOff["GUIDE_CLAMP_PULL_4"]	   = ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_1"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_2"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_4"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_1"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_2"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_4"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_4"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_3" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_4" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_4", "START");

				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_4", "END");

			}
			else if( CheckGlassType() == One_HalfGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_1_2_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_1_2_3"] = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_1_2_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_1_2_3"] = ioOff;

                if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_1"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_2"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"] = ioOn;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_1"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_2"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_3"] ) HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_3"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_3" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_123", "END");
			}
			else if( CheckGlassType() == Two_HalfGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_4"] 		 = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_4"] )		HWEngine->OnOff["GUIDE_CLAMP_PULL_4"] 		 = ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_1_2"] = ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_1_2"] = ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] = ioOn;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_2"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_FW_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_FW_2" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_PUSH_12", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_PUSH_12", "END");
			}
			else if( CheckGlassType() == TwoGlass )
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_PUSH_1_2_3"] 	 = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_PULL_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_4"] 		 = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_4"] 		 = ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_1_2"] = ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_1_2"] = ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] = ioOn;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_2"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_1" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_2" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_3" , "START");
				SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_4" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_FW_1" , "START");
				SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_FW_2" , "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_123", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_4", "START");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_PUSH_12", "START");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_123", "END");
				SaveMCCLog("Y_GUIDE_CLAMP_PUSH_4", "END");
				SaveMCCLog("Y_HALF_GUIDE_CLAMP_PUSH_12", "END");
			}
			else
			{
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_1_2_3"] ) 	HWEngine->OnOff["GUIDE_CLAMP_PUSH_1_2_3"] 	 = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_1_2_3"] )	HWEngine->OnOff["GUIDE_CLAMP_PULL_1_2_3"] 	 = ioOff;
				if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_4"] 		 = ioOn;
				if(HWEngine->IOExist["GUIDE_CLAMP_PULL_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_4"] 		 = ioOff;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_1_2"] = ioOn;
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_1_2"] = ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_2"] = ioOn;

					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_1"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_3"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_1"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["GUIDE_HALF_CLAMP_PULL_CHECK_2"] ) HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_2"] = ioOff;
				}
            }
			s_Running_time.running_time_G_PushStamp = Now();

			PushStamp = GetCurrentTime();

			LogEqp->AddLog("[CMD] Guide clamp push");
			Data->Seq++;
		break;

		case 6:									//Shinbh 20200724	:	EtcStatus -> Running Time 표시
			if(Clamp_Monitoring(GUIDE_PUSH) == true)
			{
				Data->Seq++;
			}
		break;

		case 7 :
			if( GetCurrentTime() - PushStamp > 3000 )
			{
				if( HWEngine->OnOff["GUIDE_PUSH_PULL_PRESURE_CHECK"] == ioOff )
				{
					Data->Alarm("2080");
					break;
				}
			}

			if( CheckGuidePush(Code) == true )
			{
				LogEqp->AddLog("[CHECK] Guide clamp push..ok ");
				LogEqp->AddLog("[END] Guide clamp push");

				if( CheckGlassType() == Full_Glass )
				{
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_1" , "END");
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_2" , "END");
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_3" , "END");
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_4" , "END");
				}
				else if( CheckGlassType() == One_HalfGlass )
				{
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_1" , "END");
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_2" , "END");
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_3" , "END");
				}
				else if( CheckGlassType() == Two_HalfGlass )
				{
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_4" , "END");
//					SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_FW_1" , "END");
//					SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_FW_2" , "END");
				}
				else if( CheckGlassType() == TwoGlass )
				{
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_1" , "END");
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_2" , "END");
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_3" , "END");
//					SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW_4" , "END");
//					SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_FW_1" , "END");
//					SaveMCCLog(MCC_Msg+"_HALF_GUIDE_CLAMP_FW_2" , "END");
				}

				Data->Stop();
				return;
			}

			if( Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Guide clamp push");
				Data->Alarm("2004");
				Data->Stop();

			}
		break;
	}
}

void _fastcall _AutoStage::AlignPush(_JobData *Data)
{
	static double PushStamp = 0;

	String Code = "";

	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Align clamp push");
			JobDataList->Stop("AlignPull");
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Align Clamp Push/Pull"]["Value"] );
			Data->SetTimeOut(TimeOut);

			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMovingAll() == true ) break;
			Data->Seq++;
		break;

		case 2 :
			if( CheckAlignPull(Code) == false )
    		{
				Data->Seq++;
    		}
			else
    		{
    			Data->Seq = 5;
    		}
		break;

		case 3 :
			JobDataList->Start("AlignPull");
    		Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("AlignPull") == jbsNone )
    		{
    			Data->Seq++;
    		}
		break;

		case 5 :
			if( CheckGlassType() == Full_Glass )
			{
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["ALIGN_CLAMP_PUSH_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_3"] )   HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"]   = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_4"] )   HWEngine->OnOff["ALIGN_CLAMP_PUSH_4"]   = ioOn;

				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_1_2"] ) HWEngine->OnOff["ALIGN_CLAMP_PULL_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_3"] )   HWEngine->OnOff["ALIGN_CLAMP_PULL_3"]   = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_4"] )   HWEngine->OnOff["ALIGN_CLAMP_PULL_4"]   = ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_4"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW_1", "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW_2", "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW_3", "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW_4", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_12", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_3", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_4", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_12", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_3", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_4", "END");
			}
			else if( CheckGlassType() == One_HalfGlass )
			{
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_4"] 		 = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_4"]		 = ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"] 	 = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_4"] 	 = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW_4", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_FW_1", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_FW_2", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_4", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PUSH_12", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_4", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PUSH_12", "END");
			}
			else if( CheckGlassType() == Two_HalfGlass )
			{

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_3_4"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_3_4"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"] 		 = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_3_4"])  HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_3_4"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_3"]		 = ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"] 	 = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_3"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_3"] 	 = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW_3", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_FW_3", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_FW_4", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_3", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PUSH_34", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_3", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PUSH_34", "END");
			}
			else if( CheckGlassType() == TwoGlass )
			{
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_3_4"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"] 		 = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_4"] 		 = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_3_4"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_3"]		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_4"]		 = ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_4"] = ioOff;
				}

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW_3", "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW_4", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_FW_1", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_FW_2", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_FW_3", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_FW_4", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_3", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_4", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PUSH_12", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PUSH_34", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_3", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_PUSH_4", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PUSH_12", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PUSH_34", "END");
			}
			else
			{
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_PUSH_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_1_2"] ) 	HWEngine->OnOff["ALIGN_CLAMP_PULL_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"] 	= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_3"] ) 	HWEngine->OnOff["ALIGN_CLAMP_PULL_3"]	= ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_PUSH_4"] 	= ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_4"] ) 	HWEngine->OnOff["ALIGN_CLAMP_PULL_4"]	= ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_1_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_1_2"] 	= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_1_2"] 	= ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_3_4"]	= ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_3_4"] 	= ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_1"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_2"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"] = ioOn;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_1"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_2"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_4"] = ioOff;
				}
            }

			s_Running_time.running_time_A_PushStamp = Now();

			PushStamp = GetCurrentTime();

			LogEqp->AddLog("[CMD] Align clamp push");
			Data->Seq++;
		break;

		case 6:									//Shinbh 20200724	:	EtcStatus -> Running Time 표시
			if(Clamp_Monitoring(ALIGN_PUSH) == true)
			{
				Data->Seq++;
			}
		break;

		case 7 :
			if( GetCurrentTime() - PushStamp > 3000 )
			{
				if( HWEngine->OnOff["ALIGN_PUSH_PULL_PRESURE_CHECK"] == ioOff )
				{
					Data->Alarm("2081");
					break;
				}
			}

			if( CheckAlignPush(Code) == true )
			{
				LogEqp->AddLog("[CHECK] Align clamp push..ok ");
				LogEqp->AddLog("[END] Align clamp push");
				Data->Stop();
				break;
			}

			if( Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Align clamp push");
				Data->Alarm("2003");
  				Data->Stop();

			}
		break;
	}
}

void _fastcall _AutoStage::AlignPull(_JobData *Data)
{
	String Code = "";

	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Align clamp pull");
			JobDataList->Stop("AlignPush");
    		Data->Seq++;
		break;

		case 1 :
//			if( HWEngine->IsMovingAll() == true ) break;
			Data->Seq++;
		break;

		case 2 :
			if (CheckAlignPull(Code) == true)
    		{
    			LogEqp->AddLog("[CHECK] Align clamp pull skip - already pull status");
    			Data->Seq = 5;
    		}
    		else
			{
    			Data->Seq++;
    		}
		break;

		case 3 :
			if( CheckGlassType() == Full_Glass )
			{
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["ALIGN_CLAMP_PUSH_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_3"] )   HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"]   = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_4"] )   HWEngine->OnOff["ALIGN_CLAMP_PUSH_4"]   = ioOff;

				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_1_2"] ) HWEngine->OnOff["ALIGN_CLAMP_PULL_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_3"] )   HWEngine->OnOff["ALIGN_CLAMP_PULL_3"]   = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_4"] )   HWEngine->OnOff["ALIGN_CLAMP_PULL_4"]   = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_1"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_4"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW_1", "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW_2", "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW_3", "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW_4", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PULL_12", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PULL_3", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PULL_4", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PULL_12", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_PULL_3", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_PULL_4", "END");
			}
			else if( CheckGlassType() == One_HalfGlass )
			{
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_4"] 		 = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_4"]		 = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_1"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_4"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW_4", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_BW_1", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_BW_2", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PULL_4", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PULL_12", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PULL_4", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PULL_12", "END");
			}
			else if( CheckGlassType() == Two_HalfGlass )
			{
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_3_4"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"] 		 = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_3_4"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_3"]		 = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_3"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW_3", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_BW_3", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_BW_4", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PULL_3", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PULL_34", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PULL_3", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PULL_34", "END");
			}
			else if( CheckGlassType() == TwoGlass )
			{
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_1_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_3_4"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_3"]		 = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_4"]		 = ioOn;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_3_4"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_4"] 		 = ioOff;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_4"] = ioOn;
				}

				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW_3", "START");
				SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW_4", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_BW_1", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_BW_2", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_BW_3", "START");
				SaveMCCLog(MCC_Msg+"_HALF_ALIGN_CLAMP_BW_4", "START");

				SaveMCCLog("Y_ALIGN_CLAMP_PULL_3", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PULL_4", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PULL_12", "START");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PULL_34", "START");
				SaveMCCLog("Y_ALIGN_CLAMP_PULL_3", "END");
				SaveMCCLog("Y_ALIGN_CLAMP_PULL_4", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PULL_12", "END");
				SaveMCCLog("Y_HALF_ALIGN_CLAMP_PULL_34", "END");
			}
			else
			{
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_1_2"] ) HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_1_2"] = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_3_4"] = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"] 		 = ioOff;
				if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PUSH_4"] 		 = ioOff;

				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_3_4"] = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_1_2"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_1_2"] 	 = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_3"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_3"]		 = ioOn;
				if(HWEngine->IOExist["ALIGN_CLAMP_PULL_4"] ) 		HWEngine->OnOff["ALIGN_CLAMP_PULL_4"]		 = ioOn;

				if( HWCommon->Simulation == true )
				{
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_4"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_1"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_1"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_2"] )			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_2"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"] = ioOff;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"] = ioOff;

					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_1"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_2"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_3"] ) 	HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_HALF_CLAMP_PULL_CHECK_4"] )		HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_4"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_1"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_1"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK_2"] )			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_2"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_3"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_3"] = ioOn;
					if(HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK_4"] ) 			HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_4"] = ioOn;
				}
            }

			s_Running_time.running_time_A_PullStamp = Now();

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Align Clamp Push/Pull"]["Value"] );
    		Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("[CMD] Align clamp pull ");

			SaveMCCLog("Y_ALIGN_CLAMP_PULL","START");

    		Data->Seq++;
		break;

		case 4:									//Shinbh 20200724	:	EtcStatus -> Running Time 표시
			if(Clamp_Monitoring(ALIGN_PULL) == true)
			{
				Data->Seq++;
			}
		break;

		case 5 :
			if (CheckAlignPull(Code) == true)
			{
				LogEqp->AddLog("[CHECK] Align clamp pull..ok ");

				Data->Seq++;
				break;
			}

			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Align clamp up");
				Data->Alarm("2003");
			}
		break;

		case 6 :
			LogEqp->AddLog("[END] Align clamp pull");

			SaveMCCLog("X_ALIGN_CLAMP_PULL_CHECK","START");
			SaveMCCLog("Y_ALIGN_CLAMP_PULL","END");
			SaveMCCLog("X_ALIGN_CLAMP_PULL_CHECK","END");
			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::MoveToLoadingPos(_JobData *Data)
{
	String Code = "";

	int TimeOut = 0;

	AutoTester->MeasureTime->Stop();
	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Stage move to loading position");

    		if (AutoLinear->CheckProbeCardContact(Code) == true)
    		{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Edge sensor check .. NG");
				break;
    		}
			LogEqp->AddLog("[CHECK] Edge sensor check .. OK");

			if (AutoLinear->CheckProbeCardPLimit(Code) == true)
    		{
				Data->Alarm(Code);
    			LogEqp->AddLog("[CHECK] Probe Card N-Limit check .. NG");
    			break;
    		}
			LogEqp->AddLog("[CHECK] Probe Card N-Limit check .. OK");

    		if (CheckClampDown(Code) == false)
			{
    			LogEqp->AddLog("[CHECK] Clamp down check .. NG");
				Data->Alarm(Code);
    			break;
    		}

    		LogEqp->AddLog("[CHECK] Clamp down check .. OK");

    		if (CheckLiftDown(Code) == false)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Lift pin down check .. NG");
				break;
    		}

    		LogEqp->AddLog("[CHECK] Lift pin down check .. OK");

    		if (CheckRobotArmIn(Code) == true)
    		{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Robot arm check..NG")   ;
				break;
    		}

			LogEqp->AddLog("[CHECK] Robot arm check ..OK");

			if (CheckLoadingReadyPos(Code) == false)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Stage loading position..NG")   ;
				break;
			}
			if( CheckShutterClose(Code) == false )
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Stage Shutter Open..NG")   ;
				break;
            }

			LogEqp->AddLog("[CHECK] Stage loading position ..OK");
			SaveMCCLog(MCC_Msg+"_STG_FW_Y","START");

    		Data->Seq++;
		break;

		case 1 :
			if (CheckLoadingPos(Code) == true)
			{
				LogEqp->AddLog("[CHECK] Skip - already loading position");
				Data->Seq = 5;
				return;
			}
			Data->Seq++;
		break;

		case 2 :
			s_Running_time.running_time_StageStamp = Now();
			HWEngine->OnOff["STAGE_PUSH_ON"] = ioOn;
			HWEngine->OnOff["STAGE_PULL_ON"] = ioOff;
			LogEqp->AddLog("[CMD] Stage Push");
			SaveMCCLog("Y_STG_PUSH", "START");

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Stage Push/Pull"]["Value"]) ;
    		Data->SetTimeOut(TimeOut);

    		Data->Seq++;
		break;

		case 3 :
			if (Data->CheckTimeOut() == true )
    		{
				Data->Alarm("2017");
				break;
			}
			if (CheckLoadingPos(Code) == true)
			{
				LogEqp->AddLog("[TIME] Stage push :" + FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_StageStamp));
				s_Running_time.running_time_StageStamp = 0;
				LogEqp->AddLog("[CHECK] Stage push..ok");
				LogEqp->AddLog("[CHECK] Stage push delay");
				SaveMCCLog("Y_STG_PUSH", "END");
				SaveMCCLog("X_STG_PUSH_CHECK", "START");
				TimeOut = StrToInt(TimeData->Value["DELAY"]["Stage Push/Pull"]["Value"] );
				Data->SetTimeOut(TimeOut);
				Data->Seq++;
    		}
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
    		{
    			LogEqp->AddLog("[CHECK] Stage push delay..ok");
    			Data->Seq++;
    		}
		break;

		case 5 :
			LogEqp->AddLog("[END] Stage move to loading position");
			SaveMCCLog("X_STG_PUSH_CHECK", "END");
			SaveMCCLog(MCC_Msg+"_STG_FW_Y","END");
			Data->Stop() ;
		break;
	}
}

void _fastcall _AutoStage::MoveToTestingPos(_JobData *Data)
{
	String Code = "";

	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Stage move to testing position");

    		if (AutoLinear->CheckProbeCardContact(Code) == true)
    		{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Edge sensor check .. NG");
				break;
    		}
    		LogEqp->AddLog("[CHECK] Edge sensor check .. OK");

			if (AutoLinear->CheckProbeCardPLimit(Code) == true)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Probe Card N-Limit check .. NG");
				break;
			}
			LogEqp->AddLog("[CHECK] Probe Card N-Limit check .. OK");

			if (CheckClampDown(Code) == false)
			{
    			LogEqp->AddLog("[CHECK] Clamp down check .. NG");
				Data->Alarm(Code);
				break;
			}

			LogEqp->AddLog("[CHECK] Clamp down check .. OK");

			if (CheckLiftDown(Code) == false)
			{
				Data->Alarm(Code);
    			LogEqp->AddLog("[CHECK] Lift pin down check .. NG");
				break;
			}

			LogEqp->AddLog("[CHECK] Lift pin down check .. OK");

			if (CheckRobotArmIn(Code) == true)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Robot arm check..NG")   ;
				break;
			}
			if( CheckShutterClose(Code) == false )
			{
				JobDataList->Start("ShutterClose");
//				Data->Alarm(Code);
//				LogEqp->AddLog("[CHECK] Stage Shutter Open..NG")   ;
//				break;
			}
			JobDataList->Start("LiftInit");
			LogEqp->AddLog("[CHECK] Safety interlock sensor check ..OK");
			SaveMCCLog(MCC_Msg+"_STG_BW_Y","START");
			Data->Seq++;
		break;

		case 1 :
			if (CheckTestingPos(Code) == true)
			{
				LogEqp->AddLog("[CHECK] Skip - already Testing position");
				Data->Seq = 5;
				break;
			}
			// Shinsw 20240723 MCC Modify : VAC log 추가.
			if( CheckGlassExist() == true && CheckVacuumOn(Code) == false )
			{
//				SaveMCCLog(MCC_Msg+"_VAC_ON","START");
				JobDataList->Start("VacuumOn");
			}
			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("VacuumOn") == jbsError )
			{
				Data->Error();
				break;
			}
			if ( JobDataList->GetState("VacuumOn") != jbsNone ) break;

//			SaveMCCLog(MCC_Msg+"_VAC_ON","END");

			s_Running_time.running_time_StageStamp = Now();
			HWEngine->OnOff["STAGE_PUSH_ON"] = ioOff;
			HWEngine->OnOff["STAGE_PULL_ON"] = ioOn;


			TimeOut = StrToInt( TimeData->Value["TIMEOUT"]["Stage Push/Pull"]["Value"]);
    		Data->SetTimeOut(TimeOut);

			LogEqp->AddLog("[CMD] Stage Pull");
			SaveMCCLog("Y_STG_PULL", "START");
    		Data->Seq++;
		break;

		case 3 :
			if (Data->CheckTimeOut() == true )
    		{
				Data->Alarm("2018");
    			break;
    		}

    		if (CheckTestingPos(Code) == true)
			{
				LogEqp->AddLog("[TIME] Stage pull :" + FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_StageStamp));
				s_Running_time.running_time_StageStamp = 0;
				LogEqp->AddLog("[CHECK] Stage pull..ok");
				SaveMCCLog("X_STG_PULL_CHECK", "START");
				SaveMCCLog("X_STG_PULL_CHECK", "END");
				SaveMCCLog("Y_STG_PULL", "END");
    			TimeOut = StrToInt(TimeData->Value["DELAY"]["Stage Push/Pull"]["Value"] );
    			Data->SetTimeOut(TimeOut);
    			Data->Seq++;
			}
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[CHECK] Stage pull delay..ok");
				Data->Seq++;
			}
		break;

		case 5 :
			LogEqp->AddLog("[END] Stage move to testing position");
			SaveMCCLog(MCC_Msg+"_STG_BW_Y","END");

			Data->Stop() ;
		break;
	}
}

void _fastcall _AutoStage::ShutterOpen(_JobData *Data)
{
	String Code = "";

	int TimeOut = 0;

	_IOOnOff ret1, ret2;

	if (CheckRobotArmIn(Code) == true)
	{
		HWEngine->OnOff["SHUTTER_OPEN"] = ioOff;
		HWEngine->OnOff["SHUTTER_CLOSE"] = ioOff;
		Data->Alarm(Code);
		LogEqp->AddLog("[CHECK] Robot arm check..NG. stop shutter open/close action.");
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Shutter open --------");
			SaveMCCLog("SHUT_OPEN","START");

//    		if (CheckShutterOpen(Code) == true)
//    		{
//    			Data->Seq = 3;
//    			break;
//    		}
    		Data->Seq++;
		break;

		case 1 :
			if (CheckRobotArmIn(Code) == true)
    		{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Robot arm check ..NG");
				break;
    		}

    		TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Shutter Open/Close"]["Value"]);
    		Data->SetTimeOut(TimeOut);

			LogEqp->AddLog("[CMD] Shutter open");

			s_Running_time.running_time_ShutterStamp = Now();
			HWEngine->OnOff["SHUTTER_OPEN"] = ioOn  ;
			HWEngine->OnOff["SHUTTER_CLOSE"] = ioOff;

			SaveMCCLog("Y_SHUT_OPEN", "START");

    		Data->Seq++;
		break;

		case 2 :

    		if (CheckShutterOpen(Code) == true)
			{
				SaveMCCLog("X_SHUT_OPEN_CHECK", "START");
				Data->Seq++;
				break;
    		}

    		if (Data->CheckTimeOut() == true )
    		{
				LogEqp->AddLog("[CHECK] Shutter open time out");

				ret1 = HWEngine->OnOff["SHUTTER_OPEN_CHECK"];
				ret2 = HWEngine->OnOff["SHUTTER_CLOSE_CHECK"];

    			if ( ret1    == ioOff )
    				LogEqp->AddLog("[CHECK ]Shutter open check sensor = OFF");
    			if ( ret2    == ioOn  )
					LogEqp->AddLog("[CHECK ]Shutter close check sensor = ON");

				Data->Alarm(Code);
				break;
    		}
		break;

		case 3 :
			HWEngine->OnOff["SHUTTER_OPEN"] = ioOff;
			HWEngine->OnOff["SHUTTER_CLOSE"] = ioOff;

			LogEqp->AddLog("[TIME] Shutter open :" + FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_ShutterStamp));
			FDC_DATA.STG_SHUTTER_OC_TIME = FormatDateTime("SS.ZZ",Now() - s_Running_time.running_time_ShutterStamp);
			LogEqp->AddLog("[CHECK] Shutter open..ok");

			LogEqp->AddLog("[END] Shutter open --------");

			SaveMCCLog("Y_SHUT_OPEN", "END");
			SaveMCCLog("X_SHUT_OPEN_CHECK", "END");
			SaveMCCLog("SHUT_OPEN","END");

    		Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::ShutterClose(_JobData *Data)
{
	String Code = "";

	int TimeOut = 0;

	_IOOnOff ret1, ret2;

	if (CheckRobotArmIn(Code) == true)
	{
		HWEngine->OnOff["SHUTTER_OPEN"] = ioOff;
		HWEngine->OnOff["SHUTTER_CLOSE"] = ioOff;
		Data->Alarm(Code);
		LogEqp->AddLog("[CHECK] Robot arm check..NG. stop shutter open/close action.");
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Shutter Close");
			SaveMCCLog("SHUT_CLOSE", "START");

//            if (CheckShutterClose(Code) == true)
//			{
//				SaveMCCLog("Y_SHUT_CLOSE", "START");
//				SaveMCCLog("X_SHUT_CLOSE_CHECK", "START");
//    			Data->Seq = 3;
//    			break;
//            }
            Data->Seq++;
		break;

		case 1 :

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Shutter Open/Close"]["Value"]);
    		Data->SetTimeOut(TimeOut);

			LogEqp->AddLog("[CMD] Shutter Close");

			s_Running_time.running_time_ShutterStamp = Now();
    		HWEngine->OnOff["SHUTTER_OPEN"] = ioOff;
			HWEngine->OnOff["SHUTTER_CLOSE"] = ioOn;
			SaveMCCLog("Y_SHUT_CLOSE", "START");

			Data->Seq++;
		break;

		case 2 :

			if (CheckShutterClose(Code) == true)
			{
//				HWEngine->OnOff["SHUTTER_CLOSE"] = ioOn;
				SaveMCCLog("X_SHUT_CLOSE_CHECK", "START");
				Data->Seq++;
				break;
    		}

			if (Data->CheckTimeOut() == true )
    		{
    			LogEqp->AddLog("[CHECK] Shutter open time out");

				ret1 = HWEngine->OnOff["SHUTTER_OPEN_CHECK"];
				ret2 = HWEngine->OnOff["SHUTTER_CLOSE_CHECK"];

    			if ( ret1    == ioOff )
    				LogEqp->AddLog("[CHECK ]Shutter open check sensor = OFF");
    			if ( ret2    == ioOn  )
					LogEqp->AddLog("[CHECK ]Shutter close check sensor = ON");

				Data->Alarm(Code);
				break;
    		}
		break;

		case 3 :
			HWEngine->OnOff["SHUTTER_OPEN"] = ioOff;
			HWEngine->OnOff["SHUTTER_CLOSE"] = ioOff;
//			HWEngine->OnOff["SHUTTER_CLOSE"] = ioOn;
			LogEqp->AddLog("[END] Shutter Close --------");

			LogEqp->AddLog("[TIME] Shutter Close :" + FormatDateTime("SS.ZZ",Now()-s_Running_time.running_time_ShutterStamp));
			FDC_DATA.STG_SHUTTER_OC_TIME = FormatDateTime("SS.ZZ",Now() - s_Running_time.running_time_ShutterStamp);
			LogEqp->AddLog("[CHECK] Shutter Close..ok");

			SaveMCCLog("Y_SHUT_CLOSE", "END");
            SaveMCCLog("X_SHUT_CLOSE_CHECK", "END");
			SaveMCCLog("SHUT_CLOSE","END");
			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::MoveIndexMotor(_JobData *Data)
{
	String Code = "";
	String log = "";

	float Speed = 0;

	double ep = 0;

	if( CheckStagePull(Code) == false )
	{
		LogEqp->AddLog("[CHECK] Stage pull check .. NG");
	}

	if( Code != "" ) Data->Alarm(Code);

	String NewPos = "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Index Motor Move.");

			if (CheckMoveSafe(Code) == false)
			{
				Data->Alarm(Code);
				break;
			}
			JobDataList->Start("ServoOn");
			if( CheckGlassExist() == true )
			{
				if( !CheckVacuumOn(Code) ) JobDataList->Start("VacuumOn");
			}

			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("ServoOn") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("VacuumOn") == jbsError )
			{
				Data->Error();
				break;
			}

			if (JobDataList->GetState("ServoOn") != jbsNone ) break;
			if( JobDataList->GetState("VacuumOn") != jbsNone ) break;

			Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage Move"]["Value"]);
			HWEngine->Speed ["STAGE_INDEX"] = Speed;
			log.sprintf(L"[CMD] Index Speed : %f", Speed);
			LogEqp->AddLog(log);
			Data->Seq++;
		break;

		case 2 :
			if (HWEngine->IsMoving["STAGE_INDEX"] == true) break;
		{
//			float sPos = Data->Variable["NewPos"];
//			String tmp = FormatFloat("0.0000",sPos);

			double TargetPos = StrToFloatDef(Data->Variable["NewPos"],0);
			HWEngine->Move ["STAGE_INDEX"]  = TargetPos;
			log.sprintf(L"[CMD] Index Move : %f", StrToFloatDef(TargetPos,0));
			LogEqp->AddLog(log);
			Data->Seq++;
		}
		break;

		case 3 :
			if (HWEngine->IsMoving["STAGE_INDEX"] == true) break;
 			Data->SetTimeOut(500);
			Data->Seq++;
		break;

		case 4 :
		{
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["STAGE_INDEX"] == true) break;
			double TargetPos = Data->Variable["NewPos"];
			ep = HWEngine->ReadEP["STAGE_INDEX"];

			if( fabs(TargetPos - ep) > 0.002 )
			{
//				HWEngine->SetLP("STAGE_INDEX", ep);
				Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage Move"]["Value"]);
				HWEngine->Speed ["STAGE_INDEX"] = Speed;
				Data->Seq = 2;
				//LogEqp->AddLog(log);
				break;
			}

			Data->Seq++;
		}
		break;

		case 5 :
			Data->Stop();
			LogEqp->AddLog("[END] Index Motor Move.");
		break;
	}
}

void _fastcall _AutoStage::MoveThetaMotor(_JobData *Data)
{
	float Speed = 0;
	float Pos   = 0;

	String Code = "";
	String log = "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Theta Motor Move.");
    		if (CheckMoveSafe(Code) == false)
    		{
				Data->Alarm(Code);
				break;
			}
			if( CheckGlassExist() == true )
			{
				if( !CheckVacuumOn(Code) ) JobDataList->Start("VacuumOn");
			}
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["STAGE_THETA"] == true) break;
			if( JobDataList->GetState("VacuumOn") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("VacuumOn") != jbsNone ) break;

			Speed = StrToFloat(SpeedData->Value["STAGE"]["Theta Move"]["Value"]);
			HWEngine->Speed ["STAGE_THETA"] = Speed;

			Pos = Data->Variable["NewPos"];
			HWEngine->Move ["STAGE_THETA"]  = Pos;
			log.sprintf(L"[CMD] Theta Speed : %f, Move : %f", Speed, Pos);
			LogEqp->AddLog(log);
    		Data->Seq++;
		break;

		case 2 :
			if (HWEngine->IsMoving["STAGE_THETA"] == true) break;
    		LogEqp->AddLog("[END] Theta Motor Move.");
    		Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::PreAlign(_JobData *Data) // Blow Off & Destroy On & Push
{
	String Code = "";
	int TimeOut = 0;

//	if( CheckGlassCrackDown(Code) == true )
//	{
//		LogEqp->AddLog("[PreAlign][INTERLOCK] Glass Crack Check NG");
//	}

	if( AutoStage->CheckLinearSafePos1(Code) == false )
	{
		LogEqp->AddLog("[PreAlign][INTERLOCK] Check Linear Safety Position Error!");
	}

	if( CheckLiftDown(Code) == false )
	{
		LogEqp->AddLog("[PreAlign][INTERLOCK] Lift down check .. NG");
    }

	if( Code != "" )
	{
		Data->Alarm(Code);
	}

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] PreAlign Type1 ----------")   ;
			s_Running_time.running_time_STG_PreAlign = Now();
			SaveMCCLog(MCC_Msg+"_CLAMP_ALIGN","START");

    		if ( CheckLinearSafePos1(Code) == false && CheckLinearSafePos2(Code) == false )
			{
				Data->Error();
				Data->Alarm(Code);
    			return;
			}

			// JJangse 2019.03.12 : Tact Time
			JobDataList->Start("LiftInit");
			LogEqp->AddLog("[_AutoStage][PreAlign]LiftInit New Add");
			//

    		if( CheckAlignPull(Code) == false || CheckGuidePull(Code) == false )
    		{
    			Data->Seq++;
    		}
    		else
    		{
    			Data->Seq = Data->Seq + 3;
    		}
		break;

		case 1 :
			JobDataList->Start("AlignPull");
			JobDataList->Start("GuidePull");
    		LogEqp->AddLog("[CMD] Align/Guide clamp pull ");
    		Data->Seq++;
		break;

		case 2 :
			if (JobDataList->GetState("AlignPull") != jbsNone) break;
			if (JobDataList->GetState("GuidePull") != jbsNone) break;
			Data->Seq++;
		break;

		case 3 :
			if( CheckClampUp(Code) == false )
    		{
    			Data->Seq++;
			}
    		else
    		{
    			Data->Seq = Data->Seq + 4;
    		}
		break;

		case 4 :
			SaveMCCLog(MCC_Msg+"_CLAMP_UP","START");
			JobDataList->Start("ClampUp");
			LogEqp->AddLog("[CMD] Align/Guide clamp up ");
			SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP" , "START");
			SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP" , "START");
			Data->Seq++;
		break;

		case 5 :
			if (JobDataList->GetState("ClampUp") != jbsNone) break;
			SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_UP" , "END");
			SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_UP" , "END");
			SaveMCCLog(MCC_Msg+"_CLAMP_UP","END");

			TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Up After"]["Value"] );
    		Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("[CMD] Clamp up after delay : " + IntToStr(TimeOut));
    		Data->Seq++;
		break;

		case 6 :
			if (Data->CheckTimeOut() == true )
    		{
				LogEqp->AddLog("[CMD] Clamp up after delay..ok") ;

				SaveMCCLog(MCC_Msg+"_VAC_OFF","START");
				JobDataList->Start("VacuumOff");

				Data->Seq++;
			}
		break;

		case 7 :
			if( JobDataList->GetState("VacuumBlowOn") != jbsNone ) break;
			SaveMCCLog(MCC_Msg+"_VAC_OFF","END");

			JobDataList->Start("VacuumBlowOn");
			// Shinbh 20200721 	:	[Add] PreAlign Vacuum
			if( HWEngine->IOExist["GUIDE_ALIGN_VACUUM"] ) HWEngine->OnOff["GUIDE_ALIGN_VACUUM"] = ioOn;
			SaveMCCLog(MCC_Msg+"_STG_CDA_BLOW_ON","START");
			LogEqp->AddLog("[CMD] Air blow ON")    ;

			TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Air Blow"]["Value"] );
			LogEqp->AddLog("[CMD] Air blow ON after delay : " + IntToStr(TimeOut));

			Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 8 :
			if( JobDataList->GetState("VacuumBlowOn") == jbsError )
			{
				LogEqp->AddLog("[VacuumBlowOn] JobError");
				Data->Error();
				break;
			}
			if( JobDataList->GetState("VacuumBlowOn") != jbsNone ) break;

			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[CHECK] Air blow delay..ok")  ;
				SaveMCCLog(MCC_Msg+"_STG_CDA_BLOW_ON","END");
				Data->Seq++;
			}
		break;

		case 9 :
			Data->Seq++;
		break;

		case 10 :
			SaveMCCLog(MCC_Msg+"_CLAMP_FW","START");
			JobDataList->Start("GuidePush");
			LogEqp->AddLog("[CMD] Guide clamp push ");
            SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW","START");
			Data->SetDelay(700);
//			JobDataList->Start("AlignPush");	//jeonjaehoon 20180712 : PreAlign Guide / Align Push together
//			LogEqp->AddLog("[CMD] Guide / Align clamp push ");

			Data->Seq++;
		break;

		case 11 :
			if( Data->CheckDelay() == false ) break;
			JobDataList->Start("AlignPush");
			SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW","START");
			LogEqp->AddLog("[CMD] Align clamp push ");

			Data->Seq++;
		break;

		case 12 :
			if( JobDataList->GetState("GuidePush") == jbsError )
			{
				Data->Error();
				break;
			}
			if (JobDataList->GetState("GuidePush") != jbsNone) break;
			SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_FW","END");

			Data->Seq++;
		break;

		case 13 :
			if( JobDataList->GetState("AlignPush") == jbsError )
			{
				Data->Error();
				break;
			}
			if (JobDataList->GetState("AlignPush") != jbsNone) break;
            SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_FW","END");
			Data->Seq++;
		break;

		case 14 :
			TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Push"]["Value"] );
			SaveMCCLog("T_" + MCC_Msg + "_CLAMP_FW_DELAY","START");
			Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 15 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[CHECK] Guide Clamp push delay..ok") ;
				Data->Seq++;
			}
		break;

		case 16 :
			TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Push"]["Value"] );
			Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 17 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[CHECK] Align Clamp push delay..ok") ;
				Data->Seq++;
			}
		break;

		case 18 :
			TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Push After"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("[CMD] Clamp push delay : " + IntToStr(TimeOut) )  ;
			Data->Seq++;
		break;

		case 19 :
			if (Data->CheckTimeOut() == true )
			{
				SaveMCCLog("T_" + MCC_Msg + "_CLAMP_FW_DELAY","END");
				LogEqp->AddLog("[CHECK] Clamp push delay..ok") ;
				Data->Seq++;
				SaveMCCLog(MCC_Msg+"_CLAMP_FW","END");
			}
		break;

		case 20 :
			if( CheckGlassExist() == true )
			{
				SaveMCCLog(MCC_Msg+"_STG_CDA_BLOW_OFF","START");
				SaveMCCLog(MCC_Msg+"_VAC_ON","START");

				JobDataList->Start("VacuumOn");
			}
			Data->Seq++;
		break;

		case 21 :
			if( JobDataList->GetState("VacuumBlowOff") != jbsNone ) break;

            SaveMCCLog(MCC_Msg+"_STG_CDA_BLOW_OFF","END");

            Data->Seq++;
		break;

		case 22 :
			if( JobDataList->GetState("VacuumOn") == jbsError )
			{
				Data->Error();
				break;
			}
			if ( JobDataList->GetState("VacuumOn") != jbsNone ) break;

			SaveMCCLog(MCC_Msg+"_VAC_ON","END");
			Data->Seq++;
		break;

		case 23 :
			SaveMCCLog(MCC_Msg+"_CLAMP_BW","START");
			JobDataList->Start("GuidePull");
			JobDataList->Start("AlignPull");
			LogEqp->AddLog("[CMD] Guide / Align clamp pull " )  ;

			SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW","START");
			SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW","START");

    		Data->Seq++;
		break;

		case 24 :
			if( JobDataList->GetState("AlignPull") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("GuidePull") == jbsError )
			{
				Data->Error();
				break;
            }
			if (JobDataList->GetState("AlignPull") != jbsNone) break;
			if (JobDataList->GetState("GuidePull") != jbsNone) break;

			SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_BW" ,"END");
			SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_BW" ,"END");
			SaveMCCLog(MCC_Msg+"_CLAMP_BW","END");

    		Data->Seq++;
		break;

		case 25 :
			SaveMCCLog(MCC_Msg+"_CLAMP_DN","START");

			if( CheckClampDown(Code) == false )
			{
				JobDataList->Start("ClampDown");
			}

			SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN","START");
			SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN","START");
			LogEqp->AddLog("[CMD] Guide / Align clamp down" )  ;
			//----------------------------------------

    		Data->Seq++;
		break;

		case 26 :
			// JJangse 2019.03.12 : Tact Time
			if( JobDataList->GetState("LiftInit") == jbsError )
			{
				LogEqp->AddLog("[PreAlign] - LiftInit jbsError Occur!!!");
				Data->Error();
				break;
			}
			if( JobDataList->GetState("LiftInit")  != jbsNone ) break;
//			LogEqp->AddLog("[_AutoStage][PreAlign]LiftInit New OK");

			if (JobDataList->GetState("ClampDown") != jbsNone) break;
            SaveMCCLog(MCC_Msg+"_ALIGN_CLAMP_DN","END");
			SaveMCCLog(MCC_Msg+"_GUIDE_CLAMP_DN","END");
			SaveMCCLog(MCC_Msg+"_CLAMP_DN","END");

			//hcy attention check !!// Shinbh 20200721 	:	[Add] PreAlign Vacuum
			if( HWEngine->IOExist["GUIDE_ALIGN_VACUUM"] ) HWEngine->OnOff["GUIDE_ALIGN_VACUUM"] = ioOff;

			if( CheckGlassCrackDown(Code) == true )
			{
				LogEqp->AddLog("[LIFT_UP][INTERLOCK] Glass Crack Check NG");
			}

			if( Code != "" )
			{
				Data->Alarm(Code);
			}

			SaveMCCLog(MCC_Msg+"_CLAMP_ALIGN","END");


			Data->Stop();
			LogEqp->AddLog("[END] PreAlign  ----------")  ;
			FDC_DATA.STG_PREALINE_TIME = FormatDateTime("SS.ZZ",Now() - s_Running_time.running_time_STG_PreAlign);
			PreAlignFinished = true;
		break;

	}
}

bool _AutoStage::CheckMoveSafe(String &Code)
{
	if( CheckClampDown(Code) == false )
	{
		return false;
	}

	if( CheckLiftDown(Code) == false )
	{
		return false;
	}

	if( CheckTestingPos(Code) == false )
	{
		return false;
	}

	if( CheckRobotArmIn(Code) == true )
	{
		return false;
	}

	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		return false;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
        return false;
	}

	return true;
}

// Kevin add : to check Probe Pin position Safty
bool __fastcall _AutoStage::CheckSaftyToMoveHead()
{
	bool ret = true;

	double FL_NowPos = HWEngine->ReadLP["FRONT_LEFT_PROBER"];
	double FR_NowPos = HWEngine->ReadLP["FRONT_RIGHT_PROBER"];
	double RL_NowPos = HWEngine->ReadLP["REAR_LEFT_PROBER"];
	double RR_NowPos = HWEngine->ReadLP["REAR_RIGHT_PROBER"];

	double FL_SeparatePos  = StrToFloat(PosData->Value["FRONT_LEFT_POS"]["Probe card separate"]["Value"]);
	double FR_SeparatePos  = StrToFloat(PosData->Value["FRONT_RIGHT_POS"]["Probe card separate"]["Value"]);
	double RL_SeparatePos  = StrToFloat(PosData->Value["REAR_LEFT_POS"]["Probe card separate"]["Value"]);
	double RR_SeparatePos  = StrToFloat(PosData->Value["REAR_RIGHT_POS"]["Probe card separate"]["Value"]);

	if( FL_NowPos > FL_SeparatePos + 50 ) ret = false;
	if( FR_NowPos > FR_SeparatePos + 50 ) ret = false;
	if( RL_NowPos > RL_SeparatePos + 50 ) ret = false;
	if( RR_NowPos > RR_SeparatePos + 50 ) ret = false;

	if( ret == false )
	{
		JobDataList->Start("AllProbeCardUpReady");
	}

	return ret;
}

bool _AutoStage::CheckLiftUp(String &Code)
{
	Code = "";

	_IOOnOff ret1 = HWEngine->OnOff["LIFT_UP_CHECK"];
	_IOOnOff ret2 = HWEngine->OnOff["LIFT_DOWN_CHECK"];

//	bool ret1 = HWEngine->LimitOnPositive["LIFT_1"];
//	bool ret2 = HWEngine->LimitOnPositive["LIFT_2"];

//	float liftpos_up = StrToFloatDef(PosData->GetPosData("LIFT_POS","Up","Value"),0);
//	float liftpos_1 = HWEngine->ReadLP["LIFT_1"];
//	float liftpos_2 = HWEngine->ReadLP["LIFT_2"];

	if( ret1 == ioOff || ret2 == ioOn )
	{
		Code = "2025";
		return false;
	}
//	if( ret1 == false || ret2 == false )
//	{
//		Code = "2025";
//		return false;
//	}

	return true;
}

bool _AutoStage::CheckLiftDown(String &Code)
{

	Code = "";

//	bool ret1 = HWEngine->LimitOnNegative["LIFT_1"];
//	bool ret2 = HWEngine->LimitOnNegative["LIFT_2"];
	_IOOnOff ret1 = HWEngine->OnOff["LIFT_UP_CHECK"];
	_IOOnOff ret2 = HWEngine->OnOff["LIFT_DOWN_CHECK"];

	if( ret1 == ioOn || ret2 == ioOff )
	{
		Code = "2026";
		return false;
	}
//	if( ret1 == false || ret2 == false )
//	{
//		Code = "2026";
//		return false;
//	}
	return true;
}

bool _AutoStage::CheckRobotArmIn(String &Code)
{

	_IOOnOff ret1 = HWEngine->OnOff["ROBOT_ARM_LEFT_CHECK"];
	_IOOnOff ret2 = HWEngine->OnOff["ROBOT_ARM_RIGHT_CHECK"];

	if( ret1 == ioOff || ret2 == ioOff )
	{
		Code = "2070";
		return true;
	}
	return false;
}

bool _AutoStage::CheckRobotArmIn()
{

	_IOOnOff ret1 = HWEngine->OnOff["ROBOT_ARM_LEFT_CHECK"];
	_IOOnOff ret2 = HWEngine->OnOff["ROBOT_ARM_RIGHT_CHECK"];

	if( ret1 == ioOff || ret2 == ioOff )
	{
		return true;
	}	return false;
}


bool _AutoStage::CheckGlassCrackUp(String &Code)
{
	Code = "";

	if( HWCommon->GlassCheckPass ) return false;

	if( HWCommon->CIMGlassSimulation ) return false;

	if( CheckGlassType() == One_HalfGlass )
	{
		if( PosData->Value["ETC"]["Glass Crack Check 9"]["Value"] == "TRUE" )
		{
			if( HWEngine->IOExist["GLASS_EXIST_CHECK_9"] )
			{
				if (HWEngine->OnOff["GLASS_EXIST_CHECK_9"]     == ioOff) {
					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_9 - Crack Occur");
					Code = "2406";
				}
			}
		}
		if( PosData->Value["ETC"]["Glass Crack Check 10"]["Value"] == "TRUE" )
		{
			if( HWEngine->IOExist["GLASS_EXIST_CHECK_10"] )
			{
				if (HWEngine->OnOff["GLASS_EXIST_CHECK_10"]     == ioOff) {
					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_10 - Crack Occur");
					Code = "2407";
				}
			}
		}
	}
	else if( CheckGlassType() == Two_HalfGlass )
	{
		if( PosData->Value["ETC"]["Glass Crack Check 11"]["Value"] == "TRUE" )
		{
			if( HWEngine->IOExist["GLASS_EXIST_CHECK_11"] )
			{
				if (HWEngine->OnOff["GLASS_EXIST_CHECK_11"]     == ioOff) {
					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_11 - Crack Occur");
					Code = "2408";
				}
			}
		}
		if( PosData->Value["ETC"]["Glass Crack Check 12"]["Value"] == "TRUE" )
		{
			if( HWEngine->IOExist["GLASS_EXIST_CHECK_12"] )
			{
				if (HWEngine->OnOff["GLASS_EXIST_CHECK_12"]     == ioOff) {
					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_12 - Crack Occur");
					Code = "2409";
				}
			}
		}
	}
	else if( CheckGlassType() == Full_Glass )
	{
		if( PosData->Value["ETC"]["Glass Crack Check 9"]["Value"] == "TRUE" )
		{
			if( HWEngine->IOExist["GLASS_EXIST_CHECK_9"] )
			{
				if (HWEngine->OnOff["GLASS_EXIST_CHECK_9"]     == ioOff) {
					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_9 - Crack Occur");
					Code = "2406";
				}
			}
		}
		if( PosData->Value["ETC"]["Glass Crack Check 10"]["Value"] == "TRUE" )
		{
			if( HWEngine->IOExist["GLASS_EXIST_CHECK_10"] )
			{
				if (HWEngine->OnOff["GLASS_EXIST_CHECK_10"]     == ioOff) {
					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_10 - Crack Occur");
					Code = "2407";
				}
			}
		}
		if( PosData->Value["ETC"]["Glass Crack Check 11"]["Value"] == "TRUE" )
		{
			if( HWEngine->IOExist["GLASS_EXIST_CHECK_11"] )
			{
				if (HWEngine->OnOff["GLASS_EXIST_CHECK_11"]     == ioOff) {
					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_11 - Crack Occur");
					Code = "2408";
				}
			}
		}
		if( PosData->Value["ETC"]["Glass Crack Check 12"]["Value"] == "TRUE" )
		{
			if( HWEngine->IOExist["GLASS_EXIST_CHECK_12"] )
			{
				if (HWEngine->OnOff["GLASS_EXIST_CHECK_12"]     == ioOff) {
					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_12 - Crack Occur");
					Code = "2409";
				}
			}
		}
    }
//	if (CheckGlassExist() == true )
//	{
//		// 180511 fixed by james
//		if( PosData->Value["ETC"]["Glass Crack Check 5"]["Value"] == "TRUE" )
//		{
//			if( HWEngine->IOExist["GLASS_EXIST_CHECK_5"] )
//			{
//				if (HWEngine->OnOff["GLASS_EXIST_CHECK_5"]     == ioOff) {
//					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_5 - Crack Occur");
//					Code = "2404";
//				}
//			}
//		}
//		if( PosData->Value["ETC"]["Glass Crack Check 6"]["Value"] == "TRUE" )
//		{
//			if( HWEngine->IOExist["GLASS_EXIST_CHECK_6"] )
//			{
//				if (HWEngine->OnOff["GLASS_EXIST_CHECK_6"]     == ioOff) {
//					LogEqp->AddLog("[ERROR] [CheckGlassCrackUp] GLASS_EXIST_CHECK_6 - Crack Occur");
//					Code = "2405";
//				}
//			}
//		}
//		//
//	}

	if (Code == "")
	{
		return false;
	}

	return true;
}

bool _AutoStage::CheckGlassCrackDown(String &Code)
{
//	Code = "";
//
//	if( HWCommon->GlassCheckPass ) return false;
//
//	if( HWCommon->CIMGlassSimulation ) return false;
//
//  	// 180511 fixed by james
////	if( PosData->Value["ETC"]["Glass Crack Check"]["Value"] == "FALSE" )	return false;
//
//	if (CheckGlassExist() == true )
//	{
//		if( PosData->Value["ETC"]["Glass Crack Check 1"]["Value"] == "TRUE" )
//		{
//        	if (HWEngine->OnOff["GLASS_EXIST_CHECK_1"]     == ioOff)
//			{
//				LogEqp->AddLog("[ERROR][CheckGlassCrackDown] GLASS_EXIST_CHECK_1 - Crack Occur");
//				Code = "2400";
//			}
//		}
//
//		if( PosData->Value["ETC"]["Glass Crack Check 2"]["Value"] == "TRUE" )
//		{
//        	if (HWEngine->OnOff["GLASS_EXIST_CHECK_2"]     == ioOff)
//			{
//				LogEqp->AddLog("[ERROR][CheckGlassCrackDown] GLASS_EXIST_CHECK_2 - Crack Occur");
//				Code = "2401";
//			}
//		}
//
//		if( PosData->Value["ETC"]["Glass Crack Check 3"]["Value"] == "TRUE" )
//		{
//			if( HWEngine->IOExist["GLASS_EXIST_CHECK_3"] )
//			if (HWEngine->OnOff["GLASS_EXIST_CHECK_3"]     == ioOff)
//			{
//				LogEqp->AddLog("[ERROR][CheckGlassCrackDown] GLASS_EXIST_CHECK_3 - Crack Occur");
//				Code = "2402";
//			}
//		}
//
//		if( PosData->Value["ETC"]["Glass Crack Check 4"]["Value"] == "TRUE" )
//		{
//			if( HWEngine->IOExist["GLASS_EXIST_CHECK_4"] )
//			if (HWEngine->OnOff["GLASS_EXIST_CHECK_4"]     == ioOff)
//			{
//				LogEqp->AddLog("[ERROR][CheckGlassCrackDown] GLASS_EXIST_CHECK_4 - Crack Occur");
//				Code = "2403";
//			}
//		}
//
//		if( PosData->Value["ETC"]["Glass Crack Check 5"]["Value"] == "TRUE" )
//		{
//			if( HWEngine->IOExist["GLASS_EXIST_CHECK_5"] )
//			if (HWEngine->OnOff["GLASS_EXIST_CHECK_5"]     == ioOff)
//			{
//				LogEqp->AddLog("[ERROR][CheckGlassCrackDown] GLASS_EXIST_CHECK_5 - Crack Occur");
//				Code = "2404";
//			}
//		}
//
//		if( PosData->Value["ETC"]["Glass Crack Check 6"]["Value"] == "TRUE" )
//		{
//			if( HWEngine->IOExist["GLASS_EXIST_CHECK_6"] )
//			if (HWEngine->OnOff["GLASS_EXIST_CHECK_6"]     == ioOff)
//			{
//				LogEqp->AddLog("[ERROR][CheckGlassCrackDown] GLASS_EXIST_CHECK_6 - Crack Occur");
//				Code = "2405";
//			}
//		}
//	}
//	//
//
//	if (Code == "")
//	{
//		return false;
//	}
//
//	return true;

	Code = "";

	if( HWCommon->GlassCheckPass ) return false;

	if( HWCommon->CIMGlassSimulation ) return false;

//	if( PosData->Value["ETC"]["Glass Crack Check"]["Value"] != "TRUE" )
//	{
//		LogEqp->AddLog("[CheckGlassCrackDown] GLASS_EXIST_CHECK Skip" );
//		return false;
//	}

	// 0:Not_Exist, 1:A_Glass, 2:B_Glass, 3:Two_Glass, 4:Full_Glass
	//--[ Sensor Position ]--
	// 3              4
	// 	   12	10
	// 6              8
	// 5              7
	//     11    9
	// 1              2
	//-----------------------
	// FullGlass  : On(1,2,3,4,5,6,7,8,9,10,11,12)
	// BGlass  : On(1,2,9,10),   Off(3,4,5,6,7,8,11,12)
	// AGlass  : On(3,4,11,12),  Off(1,2,5,6,7,8,9,10)

	//Shinbh 2019.12.09	:	[Add] Each Glass Crack Check Enable option

	String sCrack01 = PosData->Value["ETC"]["Glass Crack Check 1" ]["Value"];
	String sCrack02 = PosData->Value["ETC"]["Glass Crack Check 2" ]["Value"];
	String sCrack03 = PosData->Value["ETC"]["Glass Crack Check 3" ]["Value"];
	String sCrack04 = PosData->Value["ETC"]["Glass Crack Check 4" ]["Value"];
	String sCrack05 = PosData->Value["ETC"]["Glass Crack Check 5" ]["Value"];
	String sCrack06 = PosData->Value["ETC"]["Glass Crack Check 6" ]["Value"];
	String sCrack07 = PosData->Value["ETC"]["Glass Crack Check 7" ]["Value"];
	String sCrack08 = PosData->Value["ETC"]["Glass Crack Check 8" ]["Value"];
	String sCrack09 = PosData->Value["ETC"]["Glass Crack Check 9" ]["Value"];
	String sCrack10 = PosData->Value["ETC"]["Glass Crack Check 10" ]["Value"];
	String sCrack11 = PosData->Value["ETC"]["Glass Crack Check 11" ]["Value"];
	String sCrack12 = PosData->Value["ETC"]["Glass Crack Check 12" ]["Value"];

	int nIo01 = HWEngine->OnOff["GLASS_EXIST_CHECK_1"];
	int nIo02 = HWEngine->OnOff["GLASS_EXIST_CHECK_2"];
	int nIo03 = HWEngine->OnOff["GLASS_EXIST_CHECK_3"];
	int nIo04 = HWEngine->OnOff["GLASS_EXIST_CHECK_4"];
	int nIo05 = HWEngine->OnOff["GLASS_EXIST_CHECK_5"];
	int nIo06 = HWEngine->OnOff["GLASS_EXIST_CHECK_6"];
	int nIo07 = HWEngine->OnOff["GLASS_EXIST_CHECK_7"];
	int nIo08 = HWEngine->OnOff["GLASS_EXIST_CHECK_8"];
	int nIo09 = HWEngine->OnOff["GLASS_EXIST_CHECK_9"];
	int nIo10 = HWEngine->OnOff["GLASS_EXIST_CHECK_10"];
	int nIo11 = HWEngine->OnOff["GLASS_EXIST_CHECK_11"];
	int nIo12 = HWEngine->OnOff["GLASS_EXIST_CHECK_12"];

	String sLogH = "[ERROR] GLASS_EXIST_CHECK_";

	if( CheckGlassType() == Full_Glass )
	{
		if( nIo01 == false && sCrack01 == "TRUE")	{	 LogEqp->AddLog(sLogH + "01" );	Code = "2300";	}
		if( nIo02 == false && sCrack02 == "TRUE")	{	 LogEqp->AddLog(sLogH + "02" );	Code = "2300";	}
		if( nIo03 == false && sCrack03 == "TRUE")	{	 LogEqp->AddLog(sLogH + "03" );	Code = "2300";	}
		if( nIo04 == false && sCrack04 == "TRUE")	{	 LogEqp->AddLog(sLogH + "04" );	Code = "2300";	}
		if( nIo05 == false && sCrack05 == "TRUE")	{	 LogEqp->AddLog(sLogH + "05" );	Code = "2300";	}
		if( nIo06 == false && sCrack06 == "TRUE")	{	 LogEqp->AddLog(sLogH + "06" );	Code = "2300";	}
		if( nIo07 == false && sCrack07 == "TRUE")	{	 LogEqp->AddLog(sLogH + "07" );	Code = "2300";	}
		if( nIo08 == false && sCrack08 == "TRUE")	{	 LogEqp->AddLog(sLogH + "08" );	Code = "2300";	}
		if( nIo09 == false && sCrack09 == "TRUE")	{	 LogEqp->AddLog(sLogH + "09" );	Code = "2300";	}
		if( nIo10 == false && sCrack10 == "TRUE")	{	 LogEqp->AddLog(sLogH + "10");	Code = "2300";	}
		if( nIo11 == false && sCrack11 == "TRUE")	{	 LogEqp->AddLog(sLogH + "11");	Code = "2300";	}
		if( nIo12 == false && sCrack12 == "TRUE")	{	 LogEqp->AddLog(sLogH + "12");	Code = "2300";	}

		if( Code != "" )
		{
			LogEqp->AddLog("[ERROR] FULL_GLASS_EXIST_CHECK");
			//Code = "2300";
		}
	}
	else if( CheckGlassType() == TwoGlass )
	{
		if( nIo01 == false && sCrack01 == "TRUE")	{	 LogEqp->AddLog(sLogH + "01" );	Code = "2300";	}
		if( nIo02 == false && sCrack02 == "TRUE")	{	 LogEqp->AddLog(sLogH + "02" );	Code = "2300";	}
		if( nIo03 == false && sCrack03 == "TRUE")	{	 LogEqp->AddLog(sLogH + "03" );	Code = "2300";	}
		if( nIo04 == false && sCrack04 == "TRUE")	{	 LogEqp->AddLog(sLogH + "04" );	Code = "2300";	}
		if( nIo09 == false && sCrack09 == "TRUE")	{	 LogEqp->AddLog(sLogH + "09" );	Code = "2300";	}
		if( nIo10 == false && sCrack10 == "TRUE")	{	 LogEqp->AddLog(sLogH + "10");	Code = "2300";	}
		if( nIo11 == false && sCrack11 == "TRUE")	{	 LogEqp->AddLog(sLogH + "11");	Code = "2300";	}
		if( nIo12 == false && sCrack12 == "TRUE")	{	 LogEqp->AddLog(sLogH + "12");	Code = "2300";	}

		if( nIo05 == true && sCrack05 == "TRUE")	{	 LogEqp->AddLog(sLogH + "5");	Code = "2300";	}
		if( nIo06 == true && sCrack06 == "TRUE")	{	 LogEqp->AddLog(sLogH + "6");	Code = "2300";	}
		if( nIo07 == true && sCrack07 == "TRUE")	{	 LogEqp->AddLog(sLogH + "7");	Code = "2300";	}
		if( nIo08 == true && sCrack08 == "TRUE")	{	 LogEqp->AddLog(sLogH + "8");	Code = "2300";	}

		if( Code != "" )
		{
			LogEqp->AddLog("[ERROR] TWO_GLASS_EXIST_CHECK");
			//Code = "2300";
		}
	}
	else if( CheckGlassType() == One_HalfGlass )
	{
		if( nIo01 == false && sCrack01 == "TRUE")	{	 LogEqp->AddLog(sLogH + "01" );	Code = "2300";	}
		if( nIo02 == false && sCrack02 == "TRUE")	{	 LogEqp->AddLog(sLogH + "02" );	Code = "2300";	}
		if( nIo09 == false && sCrack09 == "TRUE")	{	 LogEqp->AddLog(sLogH + "09" );	Code = "2300";	}
		if( nIo10 == false && sCrack10 == "TRUE")	{	 LogEqp->AddLog(sLogH + "10");	Code = "2300";	}
//		if( nIo10 == false && sCrack11 == "TRUE")	{	 LogEqp->AddLog(sLogH + "11");	Code = "2300";	}

		if( Code != "" )
		{
			LogEqp->AddLog("[ERROR] ONE_HALF_GLASS_EXIST_CHECK");
			//Code = "2300";
		}
	}
	else if( CheckGlassType() == Two_HalfGlass )
	{
		if( nIo03 == false && sCrack03 == "TRUE")	{	 LogEqp->AddLog(sLogH + "03" );	Code = "2300";	}
		if( nIo04 == false && sCrack04 == "TRUE")	{	 LogEqp->AddLog(sLogH + "04" );	Code = "2300";	}
//		if( nIo11 == false && sCrack10 == "TRUE")	{	 LogEqp->AddLog(sLogH + "10");	Code = "2300";	}
		if( nIo11 == false && sCrack11 == "TRUE")	{	 LogEqp->AddLog(sLogH + "11");	Code = "2300";	}
		if( nIo12 == false && sCrack12 == "TRUE")	{	 LogEqp->AddLog(sLogH + "12");	Code = "2300";	}

		if( Code != "" )
		{
			LogEqp->AddLog("[ERROR] TWO_HALF_GLASS_EXIST_CHECK");
			//Code = "2300";
		}
	}

	if (Code == "")
	{
		return false;
	}

	return true;
}

bool _AutoStage::CheckStagePush(String &Code)
{
	Code = "";

	_IOOnOff ret1, ret2;

	ret1 = HWEngine->OnOff["STAGE_LOADING_CHECK"];
	ret2 = HWEngine->OnOff["STAGE_WORK_CHECK"];

	if( ret1 != ioOn || ret2 == ioOn )
	{
		Code = 2015;
		return false;
	}
	return true;
}

bool _AutoStage::CheckStagePull(String &Code)
{
	Code = "";

	_IOOnOff ret1, ret2;

	ret1 = HWEngine->OnOff["STAGE_WORK_CHECK"];
	ret2 = HWEngine->OnOff["STAGE_LOADING_CHECK"];

	if( ret1 != ioOn || ret2 == ioOn )
	{
		Code = 2016;
		return false;
	}
	return true;
}

bool _AutoStage::CheckGlassExist_LiftUp()
{
	if( HWCommon->GlassCheckPass ) return true;

	if( HWEngine->OnOff["GLASS_EXIST_CHECK_9"]  == true || HWEngine->OnOff["GLASS_EXIST_CHECK_11"] == true ||
		HWEngine->OnOff["GLASS_EXIST_CHECK_10"] == true || HWEngine->OnOff["GLASS_EXIST_CHECK_12"] == true )
	{
		return Ok_Exist;
	}
	else
	{
		return Not_Exist;
	}

//	if( HWCommon->GlassCheckPass ) return true;
//
//	if( Version.EQP_TYPE == 1 )
//	{
//	    if( PosData->Value["ETC"]["Glass Crack Check 5"]["Value"] == "TRUE" )
//	    {
//	    	if (HWEngine->OnOff["GLASS_EXIST_CHECK_5"] == ioOn) {
//	    		return true;
//	    	}
//	    }
//	    if( PosData->Value["ETC"]["Glass Crack Check 6"]["Value"] == "TRUE" )
//		{
//	    	if (HWEngine->OnOff["GLASS_EXIST_CHECK_6"] == ioOn) {
//	    		return true;
//	    	}
//		}
//	}
//	else if( Version.EQP_TYPE == 2 )
//	{
//		if( PosData->Value["ETC"]["Glass Crack Check 1"]["Value"] == "TRUE" )
//	    {
//			if (HWEngine->OnOff["GLASS_EXIST_CHECK_1"] == ioOn) {
//	    		return true;
//	    	}
//	    }
//		if( PosData->Value["ETC"]["Glass Crack Check 2"]["Value"] == "TRUE" )
//		{
//	    	if (HWEngine->OnOff["GLASS_EXIST_CHECK_2"] == ioOn) {
//	    		return true;
//	    	}
//		}
//    }
//	return false;
}

int _AutoStage::CheckGlassType()
{
	if( HWCommon->GlassCheckPass ) return HWCommon->GlassPassType;

	if( HWEngine->OnOff["GLASS_EXIST_CHECK_5"] == true && HWEngine->OnOff["GLASS_EXIST_CHECK_6"] == true
		&&	HWEngine->OnOff["GLASS_EXIST_CHECK_7"] == true && HWEngine->OnOff["GLASS_EXIST_CHECK_8"] == true
		||  RunData->RunData["GLASS"]["CST_TYPE"] == "EPM" && ( HWEngine->OnOff["GLASS_EXIST_CHECK_9"] == true || HWEngine->OnOff["GLASS_EXIST_CHECK_11"] == true
		||  HWEngine->OnOff["GLASS_EXIST_CHECK_10"] == true || HWEngine->OnOff["GLASS_EXIST_CHECK_12"] == true ) )
	{
			return Full_Glass;
	}
	if(  ( HWEngine->OnOff["GLASS_EXIST_CHECK_9"] == true && HWEngine->OnOff["GLASS_EXIST_CHECK_11"] == true )
	&& (	HWEngine->OnOff["GLASS_EXIST_CHECK_10"] == true && HWEngine->OnOff["GLASS_EXIST_CHECK_12"] == true ) )
	{
		return TwoGlass;
	}
	else if( HWEngine->OnOff["GLASS_EXIST_CHECK_9"] == true && HWEngine->OnOff["GLASS_EXIST_CHECK_10"] == true)
	{
		return One_HalfGlass;     // A Glass
	}
	else if( HWEngine->OnOff["GLASS_EXIST_CHECK_11"] == true && HWEngine->OnOff["GLASS_EXIST_CHECK_12"] == true)
	{
		return Two_HalfGlass;     // B Glass
	}
	else														return Not_Exist;
}

bool _AutoStage::CheckGlassExist()
{

//	if( HWCommon->GlassCheckPass ) return HWCommon->GlassPassType;
//
//	if( HWEngine->OnOff["GLASS_EXIST_CHECK_5"] == true && HWEngine->OnOff["GLASS_EXIST_CHECK_6"] == true
//		&&	HWEngine->OnOff["GLASS_EXIST_CHECK_7"] == true && HWEngine->OnOff["GLASS_EXIST_CHECK_8"] == true )
//	{
//			return Full_Glass;
//	}
//	if(  ( HWEngine->OnOff["GLASS_EXIST_CHECK_9"] == true || HWEngine->OnOff["GLASS_EXIST_CHECK_11"] == true )
//	&& (	HWEngine->OnOff["GLASS_EXIST_CHECK_10"] == true || HWEngine->OnOff["GLASS_EXIST_CHECK_12"] == true ) )
//	{
//		return TwoGlass;
//	}
//	else if( HWEngine->OnOff["GLASS_EXIST_CHECK_9"] == true || HWEngine->OnOff["GLASS_EXIST_CHECK_11"] == true)
//	{
//		return One_HalfGlass;
//	}
//	else if( HWEngine->OnOff["GLASS_EXIST_CHECK_10"] == true || HWEngine->OnOff["GLASS_EXIST_CHECK_12"] == true)
//	{
//		return Two_HalfGlass;
//	}
//	else														return Not_Exist;

	if( HWCommon->GlassCheckPass ) return true;

	String sName;
	int max_count = 12;

	for( int i = 1; i <= max_count; i++ )
	{
		sName = "GLASS_EXIST_CHECK_" + IntToStr(i);
		if( HWEngine->IOExist[sName] == true )
		{
			if (HWEngine->OnOff[sName] == ioOn) return true;
		}
	}
	return false;
}

bool _AutoStage::CheckGlassNoExist_LiftUp()
{
	if( HWCommon->GlassCheckPass ) return true;

	if( Version.EQP_TYPE == 1 )
	{
	if( PosData->Value["ETC"]["Glass Crack Check 5"]["Value"] == "TRUE" )
	{
		if (HWEngine->OnOff["GLASS_EXIST_CHECK_5"]     == ioOn) {
			return false;
		}
	}
	if( PosData->Value["ETC"]["Glass Crack Check 6"]["Value"] == "TRUE" )
	{
		if (HWEngine->OnOff["GLASS_EXIST_CHECK_6"]     == ioOn) {
			return false;
		}
	}
	}
	if( Version.EQP_TYPE == 1 )
	{
	if( PosData->Value["ETC"]["Glass Crack Check 1"]["Value"] == "TRUE" )
	{
		if (HWEngine->OnOff["GLASS_EXIST_CHECK_1"]     == ioOn) {
			return false;
		}
	}
	if( PosData->Value["ETC"]["Glass Crack Check 2"]["Value"] == "TRUE" )
	{
		if (HWEngine->OnOff["GLASS_EXIST_CHECK_2"]     == ioOn) {
			return false;
		}
	}
    }
    return true;
}

bool _AutoStage::CheckGlassNotExist()
{
	if( HWCommon->GlassCheckPass ) return false;

	if (HWEngine->OnOff["GLASS_EXIST_CHECK_1"]     == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_2"]     == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_3"]     == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_4"]     == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_5"]     == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_6"]     == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_7"]     == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_8"]     == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_9"]     == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_10"]    == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_11"]    == ioOn) return false;
	if (HWEngine->OnOff["GLASS_EXIST_CHECK_12"]    == ioOn) return false;

	return true;

//	if( HWCommon->GlassCheckPass ) return true;
//
//	String sName;
//	int max_count = 6;
//	if( Version.EQP_TYPE == 1 )			max_count = 6;
//	else if( Version.EQP_TYPE == 2 )	max_count = 2;
//
//	for( int i=1; i<max_count; i++ )
//	{
//		sName = "GLASS_EXIST_CHECK_" + IntToStr(i);
//		if( HWEngine->IOExist[sName] == true )
//		{
//			if (HWEngine->OnOff[sName] == ioOn) return false;
//        }
//	}
//    return true;
}


// 2017.01.12 DongBin
bool _AutoStage::CheckSldingGlass(String &Code)
{
	bool ret = false;
	Code = "";

	if( CheckGlassType() != Full_Glass )
	{
		if( HWEngine->OnOff["GLASS_EXIST_CHECK_8"] == ioOn  || HWEngine->OnOff["GLASS_EXIST_CHECK_10"] == ioOn
		||  HWEngine->OnOff["GLASS_EXIST_CHECK_6"] == ioOn  || HWEngine->OnOff["GLASS_EXIST_CHECK_12"] == ioOn )
		Code = "2240";
    	ret = true;
    }

	return ret;
}

bool _AutoStage::CheckClampUp(String &Code)
{
	Code = "";

	_IOOnOff G_1 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"];
	_IOOnOff G_2 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"];
	_IOOnOff G_3 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"];
	_IOOnOff G_4 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"];
	_IOOnOff GH_1 = HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"];
	_IOOnOff GH_2 = HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"];
	_IOOnOff A_1 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_1"];
	_IOOnOff A_2 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_2"];
	_IOOnOff A_3 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"];
	_IOOnOff A_4 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"];
	_IOOnOff AH_1 = HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"];
	_IOOnOff AH_2 = HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"];
	_IOOnOff AH_3 = HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"];
	_IOOnOff AH_4 = HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"];

//	 2017.01.13 DongBin
//	if( HWCommon->Simulation == true )
//	{
//		G_1 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"];
//		if( G_1 == ioOff )	return false;
//		return true;
//	}

	if( CheckGlassType() == Full_Glass )
	{
		if( G_1 == ioOff ) Code = "2450";
		if( G_2 == ioOff ) Code = "2451";
		if( G_3 == ioOff ) Code = "2452";
		if( G_4 == ioOff ) Code = "2453";
		if( A_1 == ioOff ) Code = "2456";
		if( A_2 == ioOff ) Code = "2457";
		if( A_3 == ioOff ) Code = "2458";
		if( A_4 == ioOff ) Code = "2459";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == One_HalfGlass )
	{
		if( G_1 == ioOff ) Code = "2450";
		if( G_2 == ioOff ) Code = "2451";
		if( G_3 == ioOff ) Code = "2552";
		if( AH_1 == ioOff ) Code = "2460";
		if( AH_2 == ioOff ) Code = "2461";
		if( A_4 == ioOff ) Code = "2459";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == Two_HalfGlass )
	{
		if( G_4 == ioOff ) Code = "2453";
		if( GH_1 == ioOff ) Code = "2454";
		if( GH_2 == ioOff ) Code = "2455";
		if( A_3 == ioOff ) Code = "2458";
		if( AH_3 == ioOff ) Code = "2462";
		if( AH_4 == ioOff ) Code = "2463";

		if( Code != "" )return false;
	}
	else if( CheckGlassType() == TwoGlass )
	{
		if( G_1 == ioOff ) Code = "2450";
		if( G_2 == ioOff ) Code = "2451";
		if( G_3 == ioOff ) Code = "2552";
		if( G_4 == ioOff ) Code = "2453";
		if( GH_1 == ioOff ) Code = "2454";
		if( GH_2 == ioOff ) Code = "2455";

		if( A_3 == ioOff ) Code = "2458";
		if( A_4 == ioOff ) Code = "2459";
		if( AH_1 == ioOff ) Code = "2460";
		if( AH_2 == ioOff ) Code = "2461";
		if( AH_3 == ioOff ) Code = "2462";
		if( AH_4 == ioOff ) Code = "2463";
		if( Code != "" )return false;
	}
	else
	{
        if( G_1 == ioOff ) Code = "2450";
		if( G_2 == ioOff ) Code = "2451";
		if( G_3 == ioOff ) Code = "2452";
		if( G_4 == ioOff ) Code = "2453";
		if( A_1 == ioOff ) Code = "2456";
		if( A_2 == ioOff ) Code = "2457";
		if( A_3 == ioOff ) Code = "2458";
		if( A_4 == ioOff ) Code = "2459";
		if( GH_1 == ioOff ) Code = "2454";
		if( GH_2 == ioOff ) Code = "2455";
		if( AH_1 == ioOff ) Code = "2460";
		if( AH_2 == ioOff ) Code = "2461";
		if( AH_3 == ioOff ) Code = "2462";
		if( AH_4 == ioOff ) Code = "2463";
		if( Code != "" )return false;
	}

	return true;

//	Code = "";
//
//	String sTmpName;
//	if( HWEngine->IOExist["GUIDE_CLAMP_UP_CHECK"] )
//	{
//		if( HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK"] == ioOff ) { Code = "2007"; return false; }
//	}
//	if( HWEngine->IOExist["ALIGN_CLAMP_UP_CHECK"] )
//	{
//		if( HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK"] == ioOff ) { Code = "2007"; return false; }
//	}
//
//	int max_count = 4;
//	if( Version.EQP_TYPE == 1 )			max_count = 4;
//	else if( Version.EQP_TYPE == 2 )	max_count = 1;
//
//	for( int i=1;i<=max_count;i++)
//	{
//		sTmpName = "GUIDE_CLAMP_UP_CHECK_" + IntToStr(i);
//		if( HWEngine->IOExist[sTmpName] )
//		{
//			if( HWEngine->OnOff[sTmpName] == ioOff ) { Code = "2007"; return false; }
//		}
//		sTmpName = "ALIGN_CLAMP_UP_CHECK_" + IntToStr(i);
//		if( HWEngine->IOExist[sTmpName] )
//		{
//			if( HWEngine->OnOff[sTmpName] == ioOff ) { Code = "2007"; return false; }
//		}
//	}
//	return true;
}

bool _AutoStage::CheckClampDown(String &Code)
{

	Code = "";

	_IOOnOff G_1 = HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"];
	_IOOnOff G_2 = HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_2"];
	_IOOnOff G_3 = HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_3"];
	_IOOnOff G_4 = HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_4"];
	_IOOnOff GH_1 = HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_1"];
	_IOOnOff GH_2 = HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_CHECK_2"];
	_IOOnOff A_1 = HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_1"];
	_IOOnOff A_2 = HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_2"];
	_IOOnOff A_3 = HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_3"];
	_IOOnOff A_4 = HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK_4"];
	_IOOnOff AH_1 = HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_1"];
	_IOOnOff AH_2 = HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_2"];
	_IOOnOff AH_3 = HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_3"];
	_IOOnOff AH_4 = HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_CHECK_4"];

	// 2017.01.13 DongBin
//	if( HWCommon->Simulation == true )
//	{
//		G_1 = HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK_1"];
//		if( G_1 == ioOff )	return false;
//		return true;
//	}

	if( G_1 == ioOff ) Code = "2464";
	if( G_2 == ioOff ) Code = "2465";
	if( G_3 == ioOff ) Code = "2466";
	if( G_4 == ioOff ) Code = "2467";
	if( A_1 == ioOff ) Code = "2470";
	if( A_2 == ioOff ) Code = "2471";
	if( A_3 == ioOff ) Code = "2472";
	if( A_4 == ioOff ) Code = "2473";

	if( GH_1 == ioOff ) Code = "2468";
	if( GH_2 == ioOff ) Code = "2469";
	if( AH_1 == ioOff ) Code = "2474";
	if( AH_2 == ioOff ) Code = "2475";
	if( AH_3 == ioOff ) Code = "2476";
	if( AH_4 == ioOff ) Code = "2477";

	if( Code != "" )return false;

//	if( CheckGlassType() == Full_Glass )
//	{
//		if( G_1 == ioOff ) Code = "2464";
//		if( G_2 == ioOff ) Code = "2465";
//		if( G_3 == ioOff ) Code = "2466";
//		if( G_4 == ioOff ) Code = "2467";
//		if( A_1 == ioOff ) Code = "2470";
//		if( A_2 == ioOff ) Code = "2471";
//		if( A_3 == ioOff ) Code = "2472";
//		if( A_4 == ioOff ) Code = "2473";
//
//		if( Code != "" )return false;
//
//	}
//	else if( CheckGlassType() == One_HalfGlass )
//	{
//		if( G_1 == ioOff ) Code = "2464";
//		if( G_2 == ioOff ) Code = "2465";
//		if( G_3 == ioOff ) Code = "2466";
//		if( AH_1 == ioOff ) Code = "2474";
//		if( AH_2 == ioOff ) Code = "2475";
//		if( A_4 == ioOff ) Code = "2473";
//
//		if( Code != "" )return false;
//
//	}
//	else if( CheckGlassType() == Two_HalfGlass )
//	{
//		if( G_4 == ioOff ) Code = "2467";
//		if( GH_1 == ioOff ) Code = "2468";
//		if( GH_2 == ioOff ) Code = "2469";
//		if( A_3 == ioOff ) Code = "2472";
//		if( AH_3 == ioOff ) Code = "2476";
//		if( AH_4 == ioOff ) Code = "2477";
//
//		if( Code != "" )return false;
//	}
//	else if( CheckGlassType() == TwoGlass )
//	{
//		if( G_1 == ioOff ) Code = "2464";
//		if( G_2 == ioOff ) Code = "2465";
//		if( G_3 == ioOff ) Code = "2466";
//        if( G_4 == ioOff ) Code = "2467";
//		if( GH_1 == ioOff ) Code = "2468";
//		if( GH_2 == ioOff ) Code = "2469";
//
//		if( A_3 == ioOff ) Code = "2472";
//		if( A_4 == ioOff ) Code = "2473";
//		if( AH_1 == ioOff ) Code = "2474";
//		if( AH_2 == ioOff ) Code = "2475";
//		if( AH_3 == ioOff ) Code = "2476";
//		if( AH_4 == ioOff ) Code = "2477";
//		if( Code != "" )return false;
//	}
//	else
//	{
//        if( G_1 == ioOff ) Code = "2464";
//		if( G_2 == ioOff ) Code = "2465";
//		if( G_3 == ioOff ) Code = "2466";
//		if( G_4 == ioOff ) Code = "2467";
//		if( A_1 == ioOff ) Code = "2470";
//		if( A_2 == ioOff ) Code = "2471";
//		if( A_3 == ioOff ) Code = "2472";
//		if( A_4 == ioOff ) Code = "2473";
//		if( GH_1 == ioOff ) Code = "2468";
//		if( GH_2 == ioOff ) Code = "2469";
//		if( AH_1 == ioOff ) Code = "2474";
//		if( AH_2 == ioOff ) Code = "2475";
//		if( AH_3 == ioOff ) Code = "2476";
//		if( AH_4 == ioOff ) Code = "2477";
//
//		if( Code != "" )return false;
//    }

	return true;

//	Code = "";
//	String sTmpName;
//
//	if( HWEngine->IOExist["GUIDE_CLAMP_DOWN_CHECK"] )
//	{
//		if( HWEngine->OnOff["GUIDE_CLAMP_DOWN_CHECK"] == ioOff ) { Code = "2008"; return false; }
//	}
//	if( HWEngine->IOExist["ALIGN_CLAMP_DOWN_CHECK"] )
//	{
//		if( HWEngine->OnOff["ALIGN_CLAMP_DOWN_CHECK"] == ioOff ) { Code = "2008"; return false; }
//	}
//
//
//	int max_count = 4;
//	if( Version.EQP_TYPE == 1 )			max_count = 4;
//	else if( Version.EQP_TYPE == 2 )	max_count = 1;
//
//	for( int i=1;i<=max_count;i++)
//	{
//		sTmpName = "GUIDE_CLAMP_DOWN_CHECK_" + IntToStr(i);
//		if( HWEngine->IOExist[sTmpName] )
//		{
//			if( HWEngine->OnOff[sTmpName] == ioOff ) { Code = "2008"; return false; }
//		}
//		sTmpName = "ALIGN_CLAMP_DOWN_CHECK_" + IntToStr(i);
//		if( HWEngine->IOExist[sTmpName] )
//		{
//			if( HWEngine->OnOff[sTmpName] == ioOff ) { Code = "2008"; return false; }
//		}
//	}
//	return true;
}

bool _AutoStage::CheckGuidePush(String &Code)
{
	Code = "";

	_IOOnOff G_1 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"];
	_IOOnOff G_2 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"];
	_IOOnOff G_3 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"];
	_IOOnOff G_4 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"];
	_IOOnOff GH_1 = HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_1"];
	_IOOnOff GH_2 = HWEngine->OnOff["GUIDE_HALF_CLAMP_PUSH_CHECK_2"];

	// 2017.01.13 DongBin
//	if( HWCommon->Simulation == true )
//	{
//		G_1 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"];
//		if( G_1 == ioOff )	return false;
//		return true;
//    }

	if( CheckGlassType() == Full_Glass )
	{
		if( G_1 == ioOff ) Code = "2478";
		if( G_2 == ioOff ) Code = "2479";
		if( G_3 == ioOff ) Code = "2480";
		if( G_4 == ioOff ) Code = "2481";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == One_HalfGlass )
	{
		if( G_1 == ioOff ) Code = "2478";
		if( G_2 == ioOff ) Code = "2479";
		if( G_3 == ioOff ) Code = "2480";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == Two_HalfGlass )
	{
		if( G_4 == ioOff ) Code = "2481";
		if( GH_1 == ioOff ) Code = "2482";
		if( GH_2 == ioOff ) Code = "2483";

		if( Code != "" )return false;
	}
	else if( CheckGlassType() == TwoGlass )
	{
		if( G_1 == ioOff ) Code = "2478";
		if( G_2 == ioOff ) Code = "2479";
		if( G_3 == ioOff ) Code = "2480";
		if( G_4 == ioOff ) Code = "2481";
		if( GH_1 == ioOff ) Code = "2482";
		if( GH_2 == ioOff ) Code = "2483";

		if( Code != "" )return false;
	}
	else
	{
        if( G_1 == ioOff ) Code = "2478";
		if( G_2 == ioOff ) Code = "2479";
		if( G_3 == ioOff ) Code = "2480";
		if( G_4 == ioOff ) Code = "2481";
		if( GH_1 == ioOff ) Code = "2482";
		if( GH_2 == ioOff ) Code = "2483";
		if( Code != "" )return false;
    }

	return true;

//	Code = "";
//    String sTmpName;
//
//	if( HWEngine->IOExist["GUIDE_CLAMP_PUSH_CHECK"] )
//	{
//		if( HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK"] == ioOff ) { Code = "2005"; return false; } //2011
//	}
//
//	int max_count = 4;
//	if( Version.EQP_TYPE == 1 )			max_count = 4;
//	else if( Version.EQP_TYPE == 2 )	max_count = 1;
//
//	for( int i=1;i<=max_count;i++)
//	{
//		sTmpName = "GUIDE_CLAMP_PUSH_CHECK_" + IntToStr(i);
//		if( HWEngine->IOExist[sTmpName] )
//		{
//			if( HWEngine->OnOff[sTmpName] == ioOff ) { Code = "2005"; return false; }
//		}
//	}
//
//	return true;
}

bool _AutoStage::CheckGuidePull(String &Code)
{
	Code = "";

	_IOOnOff G_1 = HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_1"];
	_IOOnOff G_2 = HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_2"];
	_IOOnOff G_3 = HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_3"];
	_IOOnOff G_4 = HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK_4"];
	_IOOnOff GH_1 = HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_1"];
	_IOOnOff GH_2 = HWEngine->OnOff["GUIDE_HALF_CLAMP_PULL_CHECK_2"];

	// 2017.01.13 DongBin
//	if( HWCommon->Simulation == true )
//	{
//		G_1 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"];
//		if( G_1 == ioOff )	return false;
//		return true;
//    }

	if( CheckGlassType() == Full_Glass )
	{
		if( G_1 == ioOff ) Code = "2492";
		if( G_2 == ioOff ) Code = "2493";
		if( G_3 == ioOff ) Code = "2494";
		if( G_4 == ioOff ) Code = "2495";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == One_HalfGlass )
	{
		if( G_1 == ioOff ) Code = "2492";
		if( G_2 == ioOff ) Code = "2493";
		if( G_3 == ioOff ) Code = "2494";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == Two_HalfGlass )
	{
		if( G_4 == ioOff ) Code = "2495";
		if( GH_1 == ioOff ) Code = "2496";
		if( GH_2 == ioOff ) Code = "2497";

		if( Code != "" )return false;
	}
	else if( CheckGlassType() == TwoGlass )
	{
		if( G_1 == ioOff ) Code = "2492";
		if( G_2 == ioOff ) Code = "2493";
		if( G_3 == ioOff ) Code = "2494";
		if( G_4 == ioOff ) Code = "2495";
		if( GH_1 == ioOff ) Code = "2496";
		if( GH_2 == ioOff ) Code = "2497";

		if( Code != "" )return false;
	}
	else
	{
        if( G_1 == ioOff ) Code = "2492";
		if( G_2 == ioOff ) Code = "2493";
		if( G_3 == ioOff ) Code = "2494";
		if( G_4 == ioOff ) Code = "2495";
		if( GH_1 == ioOff ) Code = "2496";
		if( GH_2 == ioOff ) Code = "2497";

		if( Code != "" )return false;
    }
	return true;

//	Code = "";
//    String sTmpName;
//
//	if( HWEngine->IOExist["GUIDE_CLAMP_PULL_CHECK"] )
//	{
//		if( HWEngine->OnOff["GUIDE_CLAMP_PULL_CHECK"] == ioOff ) { Code = "2006"; return false; } //2011
//	}
//
//	int max_count = 4;
//	if( Version.EQP_TYPE == 1 )			max_count = 4;
//	else if( Version.EQP_TYPE == 2 )	max_count = 1;
//
//	for( int i=1;i<=max_count;i++)
//	{
//		sTmpName = "GUIDE_CLAMP_PULL_CHECK_" + IntToStr(i);
//		if( HWEngine->IOExist[sTmpName] )
//		{
//			if( HWEngine->OnOff[sTmpName] == ioOff ) { Code = "2006"; return false; }
//		}
//	}
//	return true;
}

bool _AutoStage::CheckAlignPush(String &Code)
{
	Code = "";

	_IOOnOff A_1 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_1"];
	_IOOnOff A_2 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_2"];
	_IOOnOff A_3 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"];
	_IOOnOff A_4 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"];
	_IOOnOff AH_1 = HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_1"];
	_IOOnOff AH_2 = HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_2"];
	_IOOnOff AH_3 = HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_3"];
	_IOOnOff AH_4 = HWEngine->OnOff["ALIGN_HALF_CLAMP_PUSH_CHECK_4"];

	// 2017.01.13 DongBin
//	if( HWCommon->Simulation == true )
//	{
//		A_1 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_1"];
//		if( A_1 == ioOff )	return false;
//		if( Code != "" )return false;
//    }

	if( CheckGlassType() == Full_Glass )
	{
		if( A_1 == ioOff ) Code = "2484";
		if( A_2 == ioOff ) Code = "2485";
		if( A_3 == ioOff ) Code = "2486";
		if( A_4 == ioOff ) Code = "2487";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == One_HalfGlass )
	{
		if( AH_1 == ioOff ) Code = "2488";
		if( AH_2 == ioOff ) Code = "2489";
		if( A_4 == ioOff ) Code = "2487";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == Two_HalfGlass )
	{
		if( A_3 == ioOff ) Code = "2486";
		if( AH_3 == ioOff ) Code = "2490";
		if( AH_4 == ioOff ) Code = "2491";

		if( Code != "" )return false;
	}
	else if( CheckGlassType() == TwoGlass )
	{
//		if( A_1 == ioOff ) Code = "2484";
//		if( A_2 == ioOff ) Code = "2485";
		if( A_3 == ioOff ) Code = "2486";
		if( A_4 == ioOff ) Code = "2487";
		if( AH_1 == ioOff ) Code = "2488";
		if( AH_2 == ioOff ) Code = "2489";
		if( AH_3 == ioOff ) Code = "2490";
		if( AH_4 == ioOff ) Code = "2491";

		if( Code != "" )return false;
	}
	else
	{
		if( A_1 == ioOff ) Code = "2484";
		if( A_2 == ioOff ) Code = "2485";
		if( A_3 == ioOff ) Code = "2486";
		if( A_4 == ioOff ) Code = "2487";
		if( AH_1 == ioOff ) Code = "2488";
		if( AH_2 == ioOff ) Code = "2489";
		if( AH_3 == ioOff ) Code = "2490";
		if( AH_4 == ioOff ) Code = "2491";
		if( Code != "" )return false;
    }

	return true;

//	Code = "";
//	String sTmpName;
//
//	if( HWEngine->IOExist["ALIGN_CLAMP_PUSH_CHECK"] )
//	{
//		if( HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK"] == ioOff ) { Code = "2009"; return false; } //2011
//	}
//
//	int max_count = 4;
//	if( Version.EQP_TYPE == 1 )			max_count = 4;
//	else if( Version.EQP_TYPE == 2 )	max_count = 1;
//
//	for( int i=1;i<=max_count;i++)
//	{
//		sTmpName = "ALIGN_CLAMP_PUSH_CHECK_" + IntToStr(i);
//		if( HWEngine->IOExist[sTmpName] )
//		{
//			if( HWEngine->OnOff[sTmpName] == ioOff ) { Code = "2009"; return false; }
//		}
//	}
//	return true;
}

bool _AutoStage::CheckAlignPull(String &Code)
{
	Code = "";

	_IOOnOff A_1 = HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_1"];
	_IOOnOff A_2 = HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_2"];
	_IOOnOff A_3 = HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_3"];
	_IOOnOff A_4 = HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_4"];
	_IOOnOff AH_1 = HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_1"];
	_IOOnOff AH_2 = HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_2"];
	_IOOnOff AH_3 = HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_3"];
	_IOOnOff AH_4 = HWEngine->OnOff["ALIGN_HALF_CLAMP_PULL_CHECK_4"];

	// 2017.01.13 DongBin
//	if( HWCommon->Simulation == true )
//	{
//		A_1 = HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK_1"];
//		if( A_1 == ioOff )	return false;
//		return true;
//    }

	if( CheckGlassType() == Full_Glass )
	{
		if( A_1 == ioOff ) Code = "2498";
		if( A_2 == ioOff ) Code = "2499";
		if( A_3 == ioOff ) Code = "2500";
		if( A_4 == ioOff ) Code = "2501";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == One_HalfGlass )
	{
		if( AH_1 == ioOff ) Code = "2502";
		if( AH_2 == ioOff ) Code = "2503";
		if( A_4 == ioOff ) Code = "2501";

		if( Code != "" )return false;

	}
	else if( CheckGlassType() == Two_HalfGlass )
	{
		if( A_3 == ioOff ) Code = "2500";
		if( AH_3 == ioOff ) Code = "2502";
		if( AH_4 == ioOff ) Code = "2503";

		if( Code != "" )return false;
	}
	else if( CheckGlassType() == TwoGlass )
	{
//		if( A_1 == ioOff ) Code = "2498";
//		if( A_2 == ioOff ) Code = "2499";
		if( A_3 == ioOff ) Code = "2500";
		if( A_4 == ioOff ) Code = "2501";
		if( AH_1 == ioOff ) Code = "2502";
		if( AH_2 == ioOff ) Code = "2503";
		if( AH_3 == ioOff ) Code = "2504";
		if( AH_4 == ioOff ) Code = "2505";

		if( Code != "" )return false;
	}
	else
	{
        if( A_1 == ioOff ) Code = "2498";
		if( A_2 == ioOff ) Code = "2499";
		if( A_3 == ioOff ) Code = "2500";
		if( A_4 == ioOff ) Code = "2501";
		if( AH_1 == ioOff ) Code = "2502";
		if( AH_2 == ioOff ) Code = "2503";
		if( AH_3 == ioOff ) Code = "2504";
		if( AH_4 == ioOff ) Code = "2505";

		if( Code != "" )return false;
    }
	return true;

//	Code = "";
//
//	String sTmpName;
//	if( HWEngine->IOExist["ALIGN_CLAMP_PULL_CHECK"] )
//	{
//		if( HWEngine->OnOff["ALIGN_CLAMP_PULL_CHECK"] == ioOff ) { Code = "2010"; return false; } //2011
//	}
//
//	int max_count = 4;
//	if( Version.EQP_TYPE == 1 )			max_count = 4;
//	else if( Version.EQP_TYPE == 2 )	max_count = 1;
//
//	for( int i=1;i<=max_count;i++)
//	{
//		sTmpName = "ALIGN_CLAMP_PULL_CHECK_" + IntToStr(i);
//		if( HWEngine->IOExist[sTmpName] )
//		{
//			if( HWEngine->OnOff[sTmpName] == ioOff ) { Code = "2010"; return false; }
//		}
//	}
//	return true;
}

void _fastcall _AutoStage::VacuumOn(_JobData *Data)
{
	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Vacuum ON");

			if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) HWEngine->OnOff["VACUUM_DESTROY_1"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_DESTROY_2"] ) HWEngine->OnOff["VACUUM_DESTROY_2"] = ioOff ;

			if( HWEngine->IOExist["STAGE_AIR_BLOW_1"] ) HWEngine->OnOff["STAGE_AIR_BLOW_1"] = ioOff ;
			if( HWEngine->IOExist["STAGE_AIR_BLOW_2"] ) HWEngine->OnOff["STAGE_AIR_BLOW_2"] = ioOff ;

			if( HWEngine->IOExist["VACUUM_ON"] )   HWEngine->OnOff["VACUUM_ON"] = ioOn ;
			if( HWEngine->IOExist["VACUUM_ON_1"] ) HWEngine->OnOff["VACUUM_ON_1"] = ioOn ;
			if( HWEngine->IOExist["VACUUM_ON_2"] ) HWEngine->OnOff["VACUUM_ON_2"] = ioOn ;


			if( HWEngine->IOExist["VACUUM_BLOW_1"] ) HWEngine->OnOff["VACUUM_BLOW_1"] = ioOn ;
			if( HWEngine->IOExist["VACUUM_BLOW_2"] ) HWEngine->OnOff["VACUUM_BLOW_2"] = ioOn ;

			if( Version.EQP_TYPE == 1 )
			{
				//HEEHO : 20210414 : VACUUM_DISPLY_SOL IS Always off
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_2"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_2"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOn ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOn ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOn ;
			}
			else if( Version.EQP_TYPE == 2 )
			{
				//HEEHO : 20210414 : different type VACUUM DISPLY SOL ON/OFF
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOn ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
			}

			SaveMCCLog("Y_VAC_ON", "START");

			if( CheckGlassExist() == true )
			{
				TimeOut = StrToInt(TimeData->Value["DELAY"]["PreAlign Vacuum On"]["Value"] );
			}
			else
			{
				TimeOut = 20;
			}
			Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 1 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[CHECK] Vacuum on delay..ok");
				Data->Stop();
				LogEqp->AddLog("[END] Vacuum ON");
				SaveMCCLog("Y_VAC_ON", "END");

			}
		break;
	}
}

void _fastcall _AutoStage::VacuumOn_2(_JobData *Data)
{
//	int TimeOut = 0;
//
//	switch( Data->Seq )
//	{
//		case 0 :
//			LogEqp->AddLog("[START] Vacuum ON");
//
//			if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) HWEngine->OnOff["VACUUM_DESTROY_1"] = ioOff ;
//			if( HWEngine->IOExist["VACUUM_DESTROY_2"] ) HWEngine->OnOff["VACUUM_DESTROY_2"] = ioOff ;
//
//			if( HWEngine->IOExist["STAGE_AIR_BLOW_1"] ) HWEngine->OnOff["STAGE_AIR_BLOW_1"] = ioOff ;
//			if( HWEngine->IOExist["STAGE_AIR_BLOW_2"] ) HWEngine->OnOff["STAGE_AIR_BLOW_2"] = ioOff ;
//
//			if( HWEngine->IOExist["VACUUM_ON"] )   HWEngine->OnOff["VACUUM_ON"] = ioOn ;
//			if( HWEngine->IOExist["VACUUM_ON_1"] ) HWEngine->OnOff["VACUUM_ON_1"] = ioOn ;
//			if( HWEngine->IOExist["VACUUM_ON_2"] ) HWEngine->OnOff["VACUUM_ON_2"] = ioOn ;
//
//
//			if( HWEngine->IOExist["VACUUM_BLOW_1"] ) HWEngine->OnOff["VACUUM_BLOW_1"] = ioOn ;
//			if( HWEngine->IOExist["VACUUM_BLOW_2"] ) HWEngine->OnOff["VACUUM_BLOW_2"] = ioOn ;
//
//			if( Version.EQP_TYPE == 1 )
//			{
//				//HEEHO : 20210414 : VACUUM_DISPLY_SOL IS Always off
//				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
//				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_2"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_2"] = ioOff;
//				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOn ;
//				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOn ;
//				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOn ;
//			}
//			else if( Version.EQP_TYPE == 2 )
//			{
//				//HEEHO : 20210414 : different type VACUUM DISPLY SOL ON/OFF
//				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOn ;
//				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff ;
//				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff ;
//				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
//			}
//
//			SaveMCCLog("Y_VAC_ON", "START");
//
//			if( CheckGlassExist() == true )
//			{
//				TimeOut = StrToInt(TimeData->Value["DELAY"]["PreAlign Vacuum On"]["Value"] );
//			}
//			else
//			{
//				TimeOut = 20;
//			}
//			Data->SetTimeOut(TimeOut);
//			Data->Seq++;
//		break;
//
//		case 1 :
//			if (Data->CheckTimeOut() == true )
//			{
//				LogEqp->AddLog("[CHECK] Vacuum on delay..ok");
//				Data->Stop();
//				LogEqp->AddLog("[END] Vacuum ON");
//				SaveMCCLog("Y_VAC_ON", "END");
//
//			}
//		break;
//	}
}

void _fastcall _AutoStage::VacuumOff(_JobData *Data)
{
	int TimeOut = 0;


	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Vacuum Off");
			PreAlignFinished = false;

			if( HWEngine->IOExist["VACUUM_ON_1"] ) HWEngine->OnOff["VACUUM_ON_1"]      = ioOff ;
			if( HWEngine->IOExist["VACUUM_ON_2"] ) HWEngine->OnOff["VACUUM_ON_2"]      = ioOff ;
			if( HWEngine->IOExist["VACUUM_ON"] ) HWEngine->OnOff["VACUUM_ON"]      = ioOff ;

			if( HWEngine->IOExist["VACUUM_BLOW_1"] ) HWEngine->OnOff["VACUUM_BLOW_1"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_BLOW_2"] ) HWEngine->OnOff["VACUUM_BLOW_2"] = ioOff ;

			if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) HWEngine->OnOff["VACUUM_DESTROY_1"] = ioOn ;
			if( HWEngine->IOExist["VACUUM_DESTROY_2"] ) HWEngine->OnOff["VACUUM_DESTROY_2"] = ioOn ;
			if( HWEngine->IOExist["VACUUM_DESTROY"] ) HWEngine->OnOff["VACUUM_DESTROY"] = ioOn ;


			if( HWEngine->IOExist["STAGE_AIR_BLOW_1"] ) HWEngine->OnOff["STAGE_AIR_BLOW_1"] = ioOff ;
			if( HWEngine->IOExist["STAGE_AIR_BLOW_2"] ) HWEngine->OnOff["STAGE_AIR_BLOW_2"] = ioOff ;

			if( Version.EQP_TYPE == 1 )
			{
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_2"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_2"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
			}
			else if( Version.EQP_TYPE == 2 )
			{
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
            }


			//SaveMCCLog("VACUUM_OFF_" + MCC_Msg,"START");
			SaveMCCLog("Y_VAC_DESTROY","START");



			if( CheckGlassExist() == true )
			{
				// JJangse 2018.05.25 : VacuumBlowOn & VacuumOff Delay divide
				if( TimeData->Value["DELAY"]["VacuumDestory"]["Value"] == "" )
				{
					TimeOut = 2000;
					LogEqp->AddLog("[CMD] VacuumDestory delay(NULL) : 2000");
					//LogEqp->AddLog("[하성수차장님 TimeData.xml파일에 Delay항목 추가해주세요");
				}
				else
				{
					TimeOut = StrToInt( TimeData->Value["DELAY"]["VacuumDestory"]["Value"] );
					LogEqp->AddLog("[CMD] VacuumDestory delay : " + IntToStr(TimeOut));
				}
//				TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Air Blow"]["Value"] );
				//-----------------------------------------------------------
			}
			else
			{
				TimeOut = 20;
			}
			Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 1 :
			if (Data->CheckTimeOut() == true )
			{
				if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) HWEngine->OnOff["VACUUM_DESTROY_1"] = ioOff ;
				if( HWEngine->IOExist["VACUUM_DESTROY_2"] ) HWEngine->OnOff["VACUUM_DESTROY_2"] = ioOff ;
				if( HWEngine->IOExist["VACUUM_DESTROY"] ) 	HWEngine->OnOff["VACUUM_DESTROY"] = ioOff ;

				LogEqp->AddLog("[CHECK] Vacuum destory delay..ok");
				LogEqp->AddLog("[END] Vacuum Off");

				//SaveMCCLog("VACUUM_OFF_" + MCC_Msg,"END");
				SaveMCCLog("Y_VAC_DESTROY","END");

				Data->Stop();
			}
		break;
    }
}

void _fastcall _AutoStage::VacuumDestroyOn(_JobData *Data)
{
	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Vacuum Destroy ON");

			if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) HWEngine->OnOff["VACUUM_DESTROY_1"] = ioOn ;
			if( HWEngine->IOExist["VACUUM_DESTROY_2"] ) HWEngine->OnOff["VACUUM_DESTROY_2"] = ioOn ;
			if( HWEngine->IOExist["VACUUM_DESTROY"] ) 	HWEngine->OnOff["VACUUM_DESTROY"] = ioOn ;

			if( HWEngine->IOExist["STAGE_AIR_BLOW_1"] ) HWEngine->OnOff["STAGE_AIR_BLOW_1"] = ioOff ;
			if( HWEngine->IOExist["STAGE_AIR_BLOW_2"] ) HWEngine->OnOff["STAGE_AIR_BLOW_2"] = ioOff ;

			if( HWEngine->IOExist["VACUUM_ON_1"] ) 		HWEngine->OnOff["VACUUM_ON_1"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_ON_2"] ) 		HWEngine->OnOff["VACUUM_ON_2"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_ON"] ) 		HWEngine->OnOff["VACUUM_ON"] = ioOff ;

			if( HWEngine->IOExist["VACUUM_BLOW_1"] ) HWEngine->OnOff["VACUUM_BLOW_1"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_BLOW_2"] ) HWEngine->OnOff["VACUUM_BLOW_2"] = ioOff ;


			if( Version.EQP_TYPE == 1 )
			{
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_2"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_2"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
			}
			else if( Version.EQP_TYPE == 2 )
			{
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
            }

			TimeOut = StrToInt(TimeData->Value["DELAY"]["PreAlign Vacuum On"]["Value"] );
    		Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 1 :
			if (Data->CheckTimeOut() == true )
    		{
				LogEqp->AddLog("[CHECK] Vacuum destroy on delay..ok");
    			Data->Stop();
				LogEqp->AddLog("[END] Vacuum destroy ON");
			}
		break;
	}
}

void _fastcall _AutoStage::VacuumDestroyOff(_JobData *Data)
{
	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Vacuum Destroy Off");
			if( HWEngine->IOExist["VACUUM_ON_1"] ) HWEngine->OnOff["VACUUM_ON_1"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_ON_2"] ) HWEngine->OnOff["VACUUM_ON_2"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_ON"] ) HWEngine->OnOff["VACUUM_ON"] = ioOff ;

			if( HWEngine->IOExist["VACUUM_BLOW_1"] ) HWEngine->OnOff["VACUUM_BLOW_1"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_BLOW_2"] ) HWEngine->OnOff["VACUUM_BLOW_2"] = ioOff ;

			if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) HWEngine->OnOff["VACUUM_DESTROY_1"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_DESTROY_2"] ) HWEngine->OnOff["VACUUM_DESTROY_2"] = ioOff ;
			if( HWEngine->IOExist["VACUUM_DESTROY"] ) HWEngine->OnOff["VACUUM_DESTROY"] = ioOff ;


			if( HWEngine->IOExist["STAGE_AIR_BLOW_1"] ) HWEngine->OnOff["STAGE_AIR_BLOW_1"] = ioOff ;
			if( HWEngine->IOExist["STAGE_AIR_BLOW_2"] ) HWEngine->OnOff["STAGE_AIR_BLOW_2"] = ioOff ;

			if( Version.EQP_TYPE == 1 )
			{
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_2"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_2"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
			}
			else if( Version.EQP_TYPE == 2 )
			{
				if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff ;
				if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
            }

			TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Air Blow"]["Value"] );
			Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 1 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[CHECK] Vacuum destroy delay..ok");
				LogEqp->AddLog("[END] Vacuum destroy Off");
				Data->Stop();
			}
		break;
    }
}

void _fastcall _AutoStage::VacuumBlowOn(_JobData *Data)
{
	String MCCMsg = "";

	PreAlignFinished = false;

	String Code = "";
	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		Data->Alarm(Code);
		return;
    }

	if( HWEngine->IOExist["VACUUM_ON_1"] )		HWEngine->OnOff["VACUUM_ON_1"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_ON_2"] )		HWEngine->OnOff["VACUUM_ON_2"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_ON"] )		HWEngine->OnOff["VACUUM_ON"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_BLOW_1"] ) HWEngine->OnOff["VACUUM_BLOW_1"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_BLOW_2"] ) HWEngine->OnOff["VACUUM_BLOW_2"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_DESTROY_1"] )	HWEngine->OnOff["VACUUM_DESTROY_1"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_DESTROY_2"] )	HWEngine->OnOff["VACUUM_DESTROY_2"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_DESTROY"] )	HWEngine->OnOff["VACUUM_DESTROY"] = ioOff ;
	if( HWEngine->IOExist["STAGE_AIR_BLOW_1"] )	HWEngine->OnOff["STAGE_AIR_BLOW_1"] = ioOn ;
	if( HWEngine->IOExist["STAGE_AIR_BLOW_2"] )	HWEngine->OnOff["STAGE_AIR_BLOW_2"] = ioOn ;

	if( Version.EQP_TYPE == 1 )
	{
		if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
		if( HWEngine->IOExist["VACUUM_DISPLY_SOL_2"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_2"] = ioOff;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
	}
	else if( Version.EQP_TYPE == 2 )
	{
		if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOn;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOn;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOn;
	}

	LogEqp->AddLog("[CMD] Air blow On");
	Data->Stop();
}

void _fastcall _AutoStage::VacuumBlowOff(_JobData *Data)
{

	String MCCMsg = "";

	if( HWEngine->IOExist["VACUUM_ON_1"] ) 		HWEngine->OnOff["VACUUM_ON_1"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_ON_2"] ) 		HWEngine->OnOff["VACUUM_ON_2"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_ON"] ) 		HWEngine->OnOff["VACUUM_ON"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_BLOW_1"] ) HWEngine->OnOff["VACUUM_BLOW_1"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_BLOW_2"] ) HWEngine->OnOff["VACUUM_BLOW_2"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) HWEngine->OnOff["VACUUM_DESTROY_1"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_DESTROY_2"] ) HWEngine->OnOff["VACUUM_DESTROY_2"] = ioOff ;
	if( HWEngine->IOExist["VACUUM_DESTROY"] ) 	HWEngine->OnOff["VACUUM_DESTROY"] = ioOff ;
	if( HWEngine->IOExist["STAGE_AIR_BLOW_1"] ) HWEngine->OnOff["STAGE_AIR_BLOW_1"] = ioOff ;
	if( HWEngine->IOExist["STAGE_AIR_BLOW_2"] ) HWEngine->OnOff["STAGE_AIR_BLOW_2"] = ioOff ;

	if( Version.EQP_TYPE == 1 )
	{
		if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
		if( HWEngine->IOExist["VACUUM_DISPLY_SOL_2"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_2"] = ioOff;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
	}
	else if( Version.EQP_TYPE == 2 )
	{
		if( HWEngine->IOExist["VACUUM_DISPLY_SOL_1"] )   HWEngine->OnOff["VACUUM_DISPLY_SOL_1"] = ioOff;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_1"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] = ioOff ;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL_2"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] = ioOff ;
		if( HWEngine->IOExist["VACCUM_BACK_FLOW_PREVENT_SOL"] ) HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL"] = ioOff;
    }

	LogEqp->AddLog("[CMD] Air blow ioOff");
	Data->Stop();
}


bool _AutoStage::CheckLoadingReadyPos(String &Code)
{
	Code = "";

	CheckLinearSafePos2(Code);

	float load_ipos = HWEngine->ReadLP["STAGE_INDEX"];
	float load_tpos = HWEngine->ReadLP["STAGE_THETA"];
	float load_tipos = PosData->GetPosData("STAGE_POS","Angle Loading/Unloading", "Value");
	float load_ttpos = PosData->GetPosData("THETA_POS","Theta Loading/Unloading", "Value");

	if( fabs(load_ipos-load_tipos) > 0.002 || fabs(load_tpos-load_ttpos) > 1 )
	{
		Code = "2021";
	}

	if (Code != "" ) return false;
	return true;
}

bool _AutoStage::CheckLoadingPos(String &Code)
{
	Code = "";

	CheckLinearSafePos2(Code);

	_IOOnOff ret1 = HWEngine->OnOff["STAGE_ANGLE_0"];
	_IOOnOff ret2 = HWEngine->OnOff["STAGE_LOADING_CHECK"];
	_IOOnOff ret3 = HWEngine->OnOff["STAGE_WORK_CHECK"];

	if( ret1 == ioOff || ret2 == ioOff || ret3 == ioOn )
	{
		Code = "2021";
	}

	float load_ipos = HWEngine->ReadLP["STAGE_INDEX"];
	float load_tpos = HWEngine->ReadLP["STAGE_THETA"];
	float load_tipos = PosData->GetPosData("STAGE_POS","Angle Loading/Unloading", "Value");
	float load_ttpos = PosData->GetPosData("THETA_POS","Theta Loading/Unloading", "Value");

	if( fabs(load_ipos-load_tipos) > 0.002 || fabs(load_tpos-load_ttpos) > 1 )
	{
		Code = "2021";
	}

	if (Code != "" ) return false;
	return true;
}

bool _AutoStage::CheckTestingPos(String &Code)
{
	Code = "";

	_IOOnOff ret1 = HWEngine->OnOff["STAGE_LOADING_CHECK"];
	_IOOnOff ret2 = HWEngine->OnOff["STAGE_WORK_CHECK"];

	if ( ret1 == ioOn || ret2 == ioOff )
	{
		Code = "2020";
	}

	if (Code != "" ) return false;

	return true;
}

bool _AutoStage::CheckLinearSafePos1(String &Code)
{
	Code = "";

	bool ret1 = AutoLinear->CheckFLHeadSafty();
	bool ret2 = AutoLinear->CheckFRHeadSafty();
	bool ret3 = AutoLinear->CheckRLHeadSafty();
	bool ret4 = AutoLinear->CheckRRHeadSafty();

		 if( ret1 == false ){	Code = "2138";	}
	else if( ret2 == false ){	Code = "2139";	}
	else if( ret3 == false ){	Code = "2140";	}
	else if( ret4 == false ){	Code = "2141";	}

	float fgAvoidPos = PosData->GetPosData("LINEAR_AVOID", "Front", "Gantry");
	float rgAvoidPos = PosData->GetPosData("LINEAR_AVOID", "Rear",  "Gantry");
	float fgpos		 = HWEngine->ReadLP["FRONT_GANTRY"];
	float rgpos		 = HWEngine->ReadLP["REAR_GANTRY"];

	if( fgpos > (fgAvoidPos + 100) || rgpos > (rgAvoidPos + 100 ) )
	{
		Code = "2029";
	}

	if( Code != "" ) return false;
	return true;
}

bool _AutoStage::CheckLinearSafePos2(String &Code)
{
	Code = "";
	bool ret1 = AutoLinear->CheckFLHeadSafty();
	bool ret2 = AutoLinear->CheckFRHeadSafty();
	bool ret3 = AutoLinear->CheckRLHeadSafty();
	bool ret4 = AutoLinear->CheckRRHeadSafty();

//  heeho : 2017.03.09 B7 : 4HEAD DELETE
//	// Kevin modify 2014.04.03 : Loading / Unloading Position change
//	bool ret7 = AutoLinear->CheckGantryLoadingSafty();

		 if( ret1 == false ){	Code = "2138";	}
	else if( ret2 == false ){	Code = "2139";	}
	else if( ret3 == false ){	Code = "2140";	}
	else if( ret4 == false ){	Code = "2141";	}
//	else if( ret7 == false ){	Code = "2028";	}

	if( Code != "" )
	{
		return false;
	}
	return true;
}

bool _AutoStage::CheckShutterOpen(String &Code)
{
	Code = "";
    if (HWEngine->OnOff["SHUTTER_OPEN_CHECK"] == ioOff) Code = "2023";
	if (HWEngine->OnOff["SHUTTER_CLOSE_CHECK"] == ioOn) Code = "2023";

	if (Code != "" ) return false;
	return true;
}

bool _AutoStage::CheckShutterClose(String &Code)
{
	Code = "";
	if (HWEngine->OnOff["SHUTTER_OPEN_CHECK"] == ioOn) Code = "2024";
	if (HWEngine->OnOff["SHUTTER_CLOSE_CHECK"] == ioOff) Code = "2024";

	if (Code != "" ) return false;
	return true;
}

bool _AutoStage::CheckRearGantry(String &Code)
{
    Code = "";
	if (HWEngine->OnOff["REAR_GANTRY_CHECK_L"] == ioOff) Code = "2023";
	if (HWEngine->OnOff["REAR_GANTRY_CHECK_R"] == ioOff) Code = "2023";

	if (Code != "" ) return false;
	return true;
}

void _fastcall _AutoStage::ServoOn(_JobData *Data)
{
	int TimeOut = 0;

	_IOOnOff io1, io2, io3;
	float ep = 0;
	float lp = 0;

	String log = "";

	switch( Data->Seq )
	{
		case 0 :
			if( CheckServoOn() == false )
			{
				LogEqp->AddLog("[START] Indexer Servo On");
				Data->Seq++;
			}
			else
			{
				LogEqp->AddLog("[CHECK] Skip - Indexer servo already ON");
				LogEqp->AddLog("[END] Indexer Servo On");
				Data->Stop();
			}
		break;

		case 1 :
			HWEngine->OnOff["INDEX_POWER"]  = ioOn;
			HWEngine->OnOff["INDEX_ENABLE"] = ioOn;
			HWEngine->OnOff["INDEX_BRAKE_FREE"] = ioOn;

			TimeOut = StrToInt(TimeData->Value["DELAY"]["Index Servo On/Off"]["Value"])  ;
			Data->SetTimeOut(TimeOut);

			LogEqp->AddLog("[CMD] Indexer Servo On");
			Data->Seq++;
		break;

		case 2 :
			if (Data->CheckTimeOut( ) == true )
			{
				LogEqp->AddLog("[CHECK] Index servo on delay time..OK");
				Data->Inc();
			}
		break;

		case 3 :
			ep = HWEngine->ReadEP["STAGE_INDEX"];
			lp = HWEngine->ReadLP["STAGE_INDEX"];
			HWEngine->SetLP("STAGE_INDEX", ep);
			log.sprintf(L"[CMD] STAGE Index position reset lp: %f -> ep: %f", lp, ep);
    		LogEqp->AddLog(log);
			LogEqp->AddLog("[END] Indexer Servo On");

			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::ServoOff(_JobData *Data)
{
	int TimeOut = 0;

	_IOOnOff io1, io2, io3;

	switch( Data->Seq )
	{
		case 0 :
			if( CheckServoOff() == false )
			{
				LogEqp->AddLog("[START] Indexer Servo Off");
				Data->Seq++;
			}
			else
			{
				LogEqp->AddLog("[CHECK] Skip - Indexer servo already OFF");
				LogEqp->AddLog("[END] Indexer Servo Off");
				Data->Stop();
			}
		break;

		case 1 :
			HWEngine->OnOff["INDEX_ENABLE"]     = ioOff;
			HWEngine->OnOff["INDEX_BRAKE_FREE"] = ioOff;

			TimeOut = StrToInt(TimeData->Value["DELAY"]["Index Servo On/Off"]["Value"]);
			Data->SetTimeOut(TimeOut);

			LogEqp->AddLog("[CMD] Indexer Servo Off");
			Data->Seq++;
		break;

		case 2 :
			if (Data->CheckTimeOut( ) == true )
			{
				LogEqp->AddLog("[CHECK] Index servo off delay time..OK");
				LogEqp->AddLog("[END] Indexer Servo Off");
    			Data->Stop();
			}
		break;
	}
}

void _fastcall _AutoStage::LiftInit(_JobData *Data)
{
	String Code = "";

	if( CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[LIFT_DOWN][INTERLOCK] Robot Arim In Check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	if( HWEngine->IOExist["LIFT_UP"] == false ) HWEngine->HomeExecute();

	switch( Data->Seq )
	{
		case 0 :
			if( HWEngine->IOExist["LIFT_UP"] == false )
			{
				HWEngine->Stop("LIFT_1");
				HWEngine->Stop("LIFT_2");
			}

			LogEqp->AddLog("[INIT] Lift Home search start --------------------");

			SaveMCCLog("INIT_LIFT_ORIGIN","START");

			Data->Seq++;
		break;

		case 1 :
			JobDataList->Start("LiftEnable");
			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("LiftEnable") != jbsNone ) break;

			if( HWEngine->IOExist["LIFT_UP"] == false )
			{
				HWEngine->StartHoming("LIFT_1");
				HWEngine->StartHoming("LIFT_2");
			}
			else
			{
				HWEngine->OnOff["LIFT_DOWN"] = ioOn;
				HWEngine->OnOff["LIFT_UP"] = ioOff;
			}
			Data->Seq++;
		break;

		case 3 :
			if( HWEngine->IOExist["LIFT_UP"] == false )
			{
				if (HWEngine->IsHome("LIFT_1") == false  ) break;
				if (HWEngine->IsHome("LIFT_2") == false  ) break;
			}
			else
			{
				if( HWEngine->OnOff["LIFT_UP_CHECK"] == ioOn ) break;
				if( HWEngine->OnOff["LIFT_DOWN_CHECK"] == ioOff ) break;
			}

			JobDataList->Start("LiftDisable");

			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("LiftDisable") != jbsNone ) break;

			LogEqp->AddLog("[INIT][CHECK] Lift home search...ok");

			LogEqp->AddLog("[INIT] Lift Home search finished --------------------");
			SaveMCCLog("INIT_LIFT_ORIGIN","END");

			Data->Stop();
		break;
	}
}

bool _AutoStage::CheckVacuumOn(String &Code)
{
	_IOOnOff ret1, ret2, ret3, ret4;

	if( HWEngine->IOExist["VACUUM_ON_1"] ) ret1 = HWEngine->OnOff["VACUUM_ON_1"];
	if( HWEngine->IOExist["VACUUM_ON"] ) 	ret1 = HWEngine->OnOff["VACUUM_ON"];

	if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) ret2 = HWEngine->OnOff["VACUUM_DESTROY_1"];
	if( HWEngine->IOExist["VACUUM_DESTROY"] ) 	ret2 = HWEngine->OnOff["VACUUM_DESTROY"];

	ret3 = HWEngine->OnOff["STAGE_AIR_BLOW_1"];
	ret4 = HWEngine->OnOff["STAGE_AIR_BLOW_2"];


	if( ret1 == ioOn && ret2 == ioOff && ret3 == ioOff && ret4 == ioOff )
	{
		return true;
	}

	return false;
}

bool _AutoStage::CheckVacuumOff(String &Code)
{
	_IOOnOff ret1, ret2, ret3, ret4;
	if( HWEngine->IOExist["VACUUM_ON_1"] ) ret1 = HWEngine->OnOff["VACUUM_ON_1"];
	if( HWEngine->IOExist["VACUUM_ON"] ) 	ret1 = HWEngine->OnOff["VACUUM_ON"];

	if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) ret2 = HWEngine->OnOff["VACUUM_DESTROY_1"];
	if( HWEngine->IOExist["VACUUM_DESTROY"] ) 	ret2 = HWEngine->OnOff["VACUUM_DESTROY"];

	ret3 = HWEngine->OnOff["STAGE_AIR_BLOW_1"];
	ret4 = HWEngine->OnOff["STAGE_AIR_BLOW_2"];

	if( ret1 == ioOff && ret2 == ioOff && ret3 == ioOff &&
		ret4 == ioOff )
	{
		return true;
	}

	return false;
}

bool _AutoStage::CheckVacuumBlow(String &Code)
{
	_IOOnOff ret1, ret2, ret3, ret4;
	
	if( HWEngine->IOExist["VACUUM_ON_1"] ) ret1 = HWEngine->OnOff["VACUUM_ON_1"];
	if( HWEngine->IOExist["VACUUM_ON"] ) 	ret1 = HWEngine->OnOff["VACUUM_ON"];

	if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) ret2 = HWEngine->OnOff["VACUUM_DESTROY_1"];
	if( HWEngine->IOExist["VACUUM_DESTROY"] ) 	ret2 = HWEngine->OnOff["VACUUM_DESTROY"];

	ret3 = HWEngine->OnOff["STAGE_AIR_BLOW_1"];
	ret4 = HWEngine->OnOff["STAGE_AIR_BLOW_2"];

	if( ret1 == ioOff && ret2 == ioOff && ret3 == ioOn &&
		ret4 == ioOn )
	{
		return true;
	}

	return false;
}

bool _AutoStage::CheckVacuumDestroy(String &Code)
{
	_IOOnOff ret1, ret2, ret3, ret4;
	
	if( HWEngine->IOExist["VACUUM_ON_1"] ) ret1 = HWEngine->OnOff["VACUUM_ON_1"];
	if( HWEngine->IOExist["VACUUM_ON"] ) 	ret1 = HWEngine->OnOff["VACUUM_ON"];

	if( HWEngine->IOExist["VACUUM_DESTROY_1"] ) ret2 = HWEngine->OnOff["VACUUM_DESTROY_1"];
	if( HWEngine->IOExist["VACUUM_DESTROY"] ) 	ret2 = HWEngine->OnOff["VACUUM_DESTROY"];

	ret3 = HWEngine->OnOff["STAGE_AIR_BLOW_1"];
	ret4 = HWEngine->OnOff["STAGE_AIR_BLOW_2"];


	if( ret1 == ioOff && ret2 == ioOn && ret3 == ioOff &&
		ret4 == ioOff )
	{
		return true;
	}

	return false;
}

void _fastcall _AutoStage::MakeLoadReadyPos(_JobData *Data)
{
	String Code = "";
	String Code1= "";

	_IOOnOff ret1,ret2,ret3;

	if( CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[READY][CHECK] Robot Arm in check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("");
			LogEqp->AddLog("[READY] Make Load ready pos start.");
			SaveMCCLog(MCC_Msg+"_DCT_UNLOAD_POS_MOV","START");
			s_Running_time.running_time_STG_Loading = Now();
			Data->Inc();
		break;

		case 1 :
			JobDataList->Start("FFUOn");
//			if(OptionData->GetOptionBool("PIN IONIZER") == false) JobDataList->Start("IonizerOn");

			if( CheckLoadingPos(Code) == true )
			{
				String code = "";
				if( CheckLiftUp(code) == true )
				{
					LogEqp->AddLog("Pre Align Skip - Lift PinUp");
					JobDataList->Start("AllProbeCardUpReady");
					Data->Seq = 15;
					break;
				}
			}

			LogEqp->AddLog("Pre Align Execute");
			JobDataList->Start("AllProbeCardUpReady");
			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("AllProbeCardUpReady") != jbsNone ) break;

			if( CheckAlignPull(Code) == false || CheckGuidePull(Code) == false )
			{
				JobDataList->Start("AlignPull");
				JobDataList->Start("GuidePull");
			}
			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("GuidePull") == jbsError ||
				JobDataList->GetState("AlignPull") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("GuidePull") != jbsNone ) break;
			if( JobDataList->GetState("AlignPull") != jbsNone ) break;
			if( CheckClampDown(Code) == false )
			{
				JobDataList->Start("ClampDown");
            }

			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("ClampDown") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("ClampDown") != jbsNone )	break;

			if( CheckGlassType() )
			{
				if( CheckVacuumOn(Code) == false ) JobDataList->Start("VacuumOn");
			}
			if( CheckLiftDown(Code) == false)
			{
				JobDataList->Start("LiftDown");
			}

			Data->Seq++;
		break;

		case 5 :
			if( JobDataList->GetState("LiftDown") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("LiftDown") != jbsNone )	break;
			if( JobDataList->GetState("VacuumOn") != jbsNone )	break;

			Data->Seq++;
		break;

		case 6 :
			Data->Seq++;
		break;

		case 7 :
			if( CheckTestingPos(Code) == false )
			{
				JobDataList->Start("MoveToTestingPos");
            }
			Data->Seq++;
		break;

		case 8 :
			if( JobDataList->GetState("MoveToTestingPos") != jbsNone ) break;
			Data->Seq++;
		break;

		case 9 :
			SaveMCCLog(MCC_Msg+"_LIN_SAFE_POS_MOV","START");
			SaveMCCLog(MCC_Msg+"_FL_SAFE_POS_MOV_X","START");
			SaveMCCLog(MCC_Msg+"_FR_SAFE_POS_MOV_X","START");
			SaveMCCLog(MCC_Msg+"_RL_SAFE_POS_MOV_X","START");
			SaveMCCLog(MCC_Msg+"_RR_SAFE_POS_MOV_X","START");
			SaveMCCLog(MCC_Msg+"_FG_SAFE_POS_MOV_Y","START");
			SaveMCCLog(MCC_Msg+"_RG_SAFE_POS_MOV_Y","START");

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID2";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID2";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID2";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID2";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID2";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID2";
			JobDataList->Start("MoveLinearAll");

			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = PosData->Value["STAGE_POS"]["Angle Loading/Unloading"]["Value"];
			JobDataList->Start("MoveIndexMotor");

			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = PosData->Value["THETA_POS"]["Theta Loading/Unloading"]["Value"];
			JobDataList->Start("MoveThetaMotor");
            SaveMCCLog(MCC_Msg+"_STG_POS_MOV","START");
			Data->Seq++;
		break;

		case 10 :
			if( JobDataList->GetState("MoveLinearAll")  != jbsNone ) break;
			if( JobDataList->GetState("MoveIndexMotor") != jbsNone ) break;
			if( JobDataList->GetState("MoveThetaMotor") != jbsNone ) break;

			SaveMCCLog(MCC_Msg+"_FL_SAFE_POS_MOV_X","END");
			SaveMCCLog(MCC_Msg+"_FR_SAFE_POS_MOV_X","END");
			SaveMCCLog(MCC_Msg+"_RL_SAFE_POS_MOV_X","END");
			SaveMCCLog(MCC_Msg+"_RR_SAFE_POS_MOV_X","END");
			SaveMCCLog(MCC_Msg+"_FG_SAFE_POS_MOV_Y","END");
			SaveMCCLog(MCC_Msg+"_RG_SAFE_POS_MOV_Y","END");
			SaveMCCLog(MCC_Msg+"_LIN_SAFE_POS_MOV","END");
			SaveMCCLog(MCC_Msg+"_STG_POS_MOV","END");

			Data->Seq++;
		break;

		case 11 :
			JobDataList->Start("MoveToLoadingPos");

			// Shinsw 2025.06.24 : HeadPinAirBlow 위치변경(TactTime)
			if( PosData->Value["ETC"]["HeadPinAirBlow"]["Value"] == "TRUE" )
			{
				JobDataList->Variable["HeadPinAirBlow"]["RepeatCnt"] =
					PosData->Value["ETC"]["HeadPinAirBlowRepCnt"]["Value"];
				JobDataList->Variable["HeadPinAirBlow"]["GlassCnt"] =
					PosData->Value["ETC"]["HeadPinAirBlowGlsCnt"]["Value"];
				JobDataList->Variable["HeadPinAirBlow"]["RunTime"] =
					PosData->Value["ETC"]["HeadPinAirBlowRunTime"]["Value"];

				JobDataList->Start("HeadPinAirBlow");
				LogEqp->AddLog("[GlassAlignType2] Head Pin Air Blow Start.");
			}

			Data->Seq++;
		break;

		case 12 :
			if( JobDataList->GetState("MoveToLoadingPos") != jbsNone ) break;
			Data->Seq++;
		break;

		case 13 :
			if( AutoStage->CheckGlassExist() == true )
			{
				// Shinsw 2025.06.04 : Unload Crack Check add.
				if( CheckGlassCrackDown(Code) == true )
				{
					Data->Alarm("2300");
					break;
				}

				JobDataList->Start("PreAlign");
			}
			Data->Seq++;
		break;

		case 14 :
			if (JobDataList->GetState("PreAlign")        != jbsNone ) break;

			if( AutoStage->CheckGlassExist() == true )	//hcy attention need check !!
			{
				JobDataList->Start("UDClampUp");
			}
			Data->Seq++;
		break;

		case 15 :
			if (JobDataList->GetState("UDClampUp")        != jbsNone ) break;

			Data->Seq++;
		break;

		case 16 :
			if( JobDataList->GetState("AllProbeCardUpReady") != jbsNone ) break;

			JobDataList->Start("LiftUp");

			Data->Seq++;
		break;

		case 17 :
			if( JobDataList->GetState("LiftUp") != jbsNone ) break;

			if(HWEngine->OnOff["X-RAY_REMOTE_ON"] == ioOn)
			{
				HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;

				LogEqp->AddLog("[X-RAY IONIZER] LIFT UP Off");
			}
			else	{ HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;	}

			if( HWEngine->OnOff["SHUTTER_OPEN_CHECK"] == ioOff )
			{
				JobDataList->Start("ShutterOpen");
			}

			Data->Seq++;

		break;

		case 18:
			if( JobDataList->GetState("ShutterOpen") != jbsNone ) break;
			if( AutoStage->CheckGlassExist() == true && RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				RunData->RunData["GLASS"]["TACTTIME"] = (int)((GetCurrentTime() - mdTactTimeStamp) * 0.001);
			}

			FDC_DATA.STG_LOAD_TIME = FormatDateTime("SS.ZZ",Now() - s_Running_time.running_time_STG_Loading );
			SaveMCCLog("UPLOAD_DATA","START");

			Data->Seq++;
		break;

		case 19:
			SaveMCCLog("UPLOAD_DATA","END");
			SaveMCCLog(MCC_Msg+"_DCT_UNLOAD_POS_MOV","END");
			LogEqp->AddLog("[READY] Make load ready pos finish.");

			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::MakeRunReadyPos(_JobData *Data)
{
	String Code = "";

	if( CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[READY][CHECK] Robot Arm in check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("");
			LogEqp->AddLog("[READY] Make run ready pos start.");

            JobDataList->Start("ShutterClose");

			s_Running_time.running_time_STG_UnLoading = Now();

			Data->Inc();
			AutoTester->MeasureTime->Stop();

			if( AutoStage->CheckGlassExist() == true )
			{
				mdTactTimeStamp = GetCurrentTime();
				m_bGlsExist = true;
			}
		break;

		case 1 :
			if( JobDataList->GetState("ShutterClose") != jbsNone ) break;
			JobDataList->Start("AllProbeCardUpReady");

			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("AllProbeCardUpReady") != jbsNone ) break;

			if( CheckAlignPull(Code) == false || CheckGuidePull(Code) == false )
			{
				JobDataList->Start("AlignPull");
				JobDataList->Start("GuidePull");
			}
    		Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("GuidePull") == jbsError ||
				JobDataList->GetState("AlignPull") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("GuidePull") != jbsNone ) break;
			if( JobDataList->GetState("AlignPull") != jbsNone ) break;

			// Shinsw 2024.09.05 : CST Type 기준으로 Clamp Down
			if( RunData->RunData["GLASS"]["CST_TYPE"] == "EPM" )
			{
				JobDataList->Start("ClampDown_Half");
			}

			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("ClampDown_Half") != jbsNone ) break;

			if( JobDataList->GetState("VacuumOff") != jbsNone )	break;

			// shinsw : Glass Data, PPID Glass Type 비교 추가 예정

			JobDataList->Start("LiftDown");
			Data->Seq++;
		break;

		case 5 :
			if( JobDataList->GetState("LiftDown") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("LiftDown") != jbsNone )	break;

			HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;

			LogEqp->AddLog("[X-RAY IONIZER] LIFT UP Off");
			LogEqp->AddLog("[X-RAY IONIZER] OFF AFTER LIFT DOWN");

			if( CheckClampDown(Code) == false )
			{
				JobDataList->Start("LDClampDown");
//				JobDataList->Start("ClampDown");
			}

			Data->Seq++;
		break;

		case 6 :
			// JJangse 2019.03.12 : Tact Time
			if( JobDataList->GetState("LiftInit") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("LiftInit") 		  != jbsNone ) break;

			if( JobDataList->GetState("LDClampDown") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("LDClampDown") != jbsNone ) break;

			Data->Seq++;
		break;

		case 7 :
//			JobDataList->Start("ShutterClose");
			JobDataList->Start("MoveToTestingPos");
			Data->Seq++;
		break;

		case 8 :
			if( JobDataList->GetState("MoveToTestingPos") != jbsNone ) break;
//			if( JobDataList->GetState("ShutterClose")     != jbsNone ) break;
			Data->Seq++;
		break;

		case 9 :
			SaveMCCLog(MCC_Msg+"_LIN_SAFE_POS_MOV","START");
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			SaveMCCLog(MCC_Msg+"_FL_SAFE_POS_MOV_X","START");
			SaveMCCLog(MCC_Msg+"_FR_SAFE_POS_MOV_X","START");
			SaveMCCLog(MCC_Msg+"_RL_SAFE_POS_MOV_X","START");
			SaveMCCLog(MCC_Msg+"_RR_SAFE_POS_MOV_X","START");
			SaveMCCLog(MCC_Msg+"_FG_SAFE_POS_MOV_Y","START");
			SaveMCCLog(MCC_Msg+"_RG_SAFE_POS_MOV_Y","START");

			Data->Seq++;
		break;

		case 10 :
			if( JobDataList->GetState("MoveLinearAll")    != jbsNone ) break;
			//

			Data->Seq++;
		break;

		case 11 :
			SaveMCCLog(MCC_Msg+"_FL_SAFE_POS_MOV_X","END");
			SaveMCCLog(MCC_Msg+"_FR_SAFE_POS_MOV_X","END");
			SaveMCCLog(MCC_Msg+"_RL_SAFE_POS_MOV_X","END");
			SaveMCCLog(MCC_Msg+"_RR_SAFE_POS_MOV_X","END");
			SaveMCCLog(MCC_Msg+"_FG_SAFE_POS_MOV_Y","END");
			SaveMCCLog(MCC_Msg+"_RG_SAFE_POS_MOV_Y","END");
			SaveMCCLog(MCC_Msg+"_LIN_SAFE_POS_MOV","END");

			if( CheckGlassExist() == true )
			{
				JobDataList->Start("PreAlign");
			}
			Data->Seq++;
		break;

		case 12 :
			if( JobDataList->GetState("PreAlign") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("PreAlign") 		  != jbsNone ) break;

			Data->Seq++;
		break;

		case 13 :
			FDC_DATA.STG_UNLOAD_TIME =  FormatDateTime("SS.ZZ", Now() - s_Running_time.running_time_STG_UnLoading);

			LogEqp->AddLog("[READY] Make run ready pos finish.");
			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::LiftMove(_JobData *Data)
{
	String Code = "";

	float Speed = 0;

	AnsiString log = "";

	if( CheckLinearSafePos2(Code) == false )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Linear Safety Pos Check NG");
	}
	else if( CheckLoadingPos(Code) == false )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Stage Safety Pos Check NG");
	}
	else if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Probe Card Safety Pos Check NG");
	}
	else if( CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[LIFT_UP][INTERLOCK] Robot Arim In Check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Lift pin move");
			JobDataList->Start("VacuumOff");
			JobDataList->Start("LiftEnable");
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("VacuumOff") != jbsNone ) break;
			if( JobDataList->GetState("LiftEnable") != jbsNone ) break;

			Data->Seq++;
		break;

		case 2 :
			if (HWEngine->IsMoving["LIFT_1"] == true) break;
			if (HWEngine->IsMoving["LIFT_2"] == true) break;

			Speed = StrToFloat(SpeedData->Value["STAGE"]["Lift Move"]["Value"]);

			HWEngine->Speed ["LIFT_1"] = Speed;
    		HWEngine->Speed ["LIFT_2"] = Speed;

    		HWEngine->Move ["LIFT_1"]  = Data->Variable["NewPos"];
			HWEngine->Move ["LIFT_2"]  = Data->Variable["NewPos"];
    		Data->Seq++;
		break;

		case 3 :
			if( HWEngine->IsMoving["LIFT_1"] == true ) break;
			if( HWEngine->IsMoving["LIFT_2"] == true ) break;

			JobDataList->Start("LiftDisable");

			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("LiftDisable") != jbsNone ) break;

			LogEqp->AddLog("[END] Lift pin move");
			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::LiftDisable(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[CMD] Lift Disable");
			if( HWEngine->IOExist["LIFT_BRAKE_FREE"] ) HWEngine->OnOff["LIFT_BRAKE_FREE"] = ioOff;
			Data->SetTimeOut(500);
			Data->Seq++;
		break;

		case 1 :
			if( !Data->CheckTimeOut() ) break;

			if( HWEngine->IOExist["LIFT_DISABLE"] ) HWEngine->OnOff["LIFT_DISABLE"] = ioOn;
			LogEqp->AddLog("[END] Lift Disable");
			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::LiftEnable(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[CMD] Lift Enable");
			if( HWEngine->IOExist["LIFT_POWER"] ) HWEngine->OnOff["LIFT_POWER"] = ioOn;
			if( HWEngine->IOExist["LIFT_DISABLE"] ) HWEngine->OnOff["LIFT_DISABLE"] = ioOff;
			Data->SetTimeOut(500);
			Data->Seq++;
		break;

		case 1 :
			if( !Data->CheckTimeOut() ) break;

			if( HWEngine->IOExist["LIFT_BRAKE_FREE"] ) HWEngine->OnOff["LIFT_BRAKE_FREE"] = ioOn;
			LogEqp->AddLog("[END] Lift Enable");
			Data->Stop();
		break;
	}
}

bool _AutoStage::CheckLiftEnable()
{
	if( HWEngine->IOExist["LIFT_POWER"] ) {
	if( HWEngine->OnOff["LIFT_POWER"]      == ioOff ) return false;
	}
	if( HWEngine->IOExist["LIFT_DISABLE"] )	{
	if( HWEngine->OnOff["LIFT_DISABLE"]    == ioOn  ) return false;
	}
	if( HWEngine->IOExist["LIFT_BRAKE_FREE"] ) {
	if( HWEngine->OnOff["LIFT_BRAKE_FREE"] == ioOff ) return false;
    }

	return true;
}

bool _AutoStage::CheckServoOn()
{
	if( HWEngine->OnOff["INDEX_POWER"]      == ioOff ) return false;
	if( HWEngine->OnOff["INDEX_ENABLE"]     == ioOff ) return false;
	if( HWEngine->OnOff["INDEX_BRAKE_FREE"] == ioOff ) return false;

	return true;
}

bool _AutoStage::CheckServoOff()
{
	if( HWEngine->OnOff["INDEX_ENABLE"]     == ioOn ) return false;
	if( HWEngine->OnOff["INDEX_BRAKE_FREE"] == ioOn ) return false;

	return true;
}

bool _AutoStage::CheckIonizerOn()
{
	_IOOnOff chk1, chk2, chk3, chk4, chk5, chk6;

	String sName;
	for(int i=1; i<7; i++)
	{
		sName = "IONIZER_AIR_" + IntToStr(i);
		if( HWEngine->IOExist[sName] )
		{
			if( HWEngine->OnOff[sName] == ioOff ) return false;
		}
	}

	return true;
}

void _fastcall _AutoStage::CheckIonizerInterlock(_JobData *Data)
{
	String Code = "";
	String sIonizerCode = "";

	if( HWEngine->OnOff["AUTO_MODE"] == ioOff )
	{
		HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
		sIonizerCode = "2546";

		LogEqp->AddLog("[Ionizer Interlock] Auto Mode Off");
	}
	if( CheckShutterClose(Code) == false )
	{
		HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
		sIonizerCode = "2546";

		LogEqp->AddLog("[Ionizer Interlock] Shutter Open");
	}
	if( EMSInterlock->BottomDoorOpenCheck(Code) == false )
	{
		HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
		sIonizerCode = "2546";

		LogEqp->AddLog("[Ionizer Interlock] Bottom Door Open");
	}
	if( HWEngine->OnOff["LOADER_INDEX_DOOR_OPEN"] == ioOff )
	{
		HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
		sIonizerCode = "2546";

		LogEqp->AddLog("[Ionizer Interlock] Loader Index Door Open");
	}
	if( HWEngine->OnOff["EFU_COVER_ALARM"] == ioOff )
	{
		HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
		sIonizerCode = "2546";

		LogEqp->AddLog("[Ionizer Interlock] EFU Cover Alarm Off");
	}

	if( sIonizerCode != "" )
	{
		Data->Alarm(sIonizerCode);
	}
}

void _fastcall _AutoStage::IonizerOn(_JobData* Data)
{
	if( HWEngine->IOExist["X-RAY_REMOTE_ON"] == true ) HWEngine->OnOff["X-RAY_REMOTE_ON"]   = ioOn;
//	if( HWEngine->IOExist["IONIZER_AIR_1"] == true ) HWEngine->OnOff["IONIZER_AIR_1"]   = ioOn;
//	if( HWEngine->IOExist["IONIZER_AIR_2"] == true ) HWEngine->OnOff["IONIZER_AIR_2"]   = ioOn;
//	if( HWEngine->IOExist["IONIZER_AIR_3"] == true ) HWEngine->OnOff["IONIZER_AIR_3"]   = ioOn;
//	if( HWEngine->IOExist["IONIZER_AIR_4"] == true ) HWEngine->OnOff["IONIZER_AIR_4"]   = ioOn;
//	if( HWEngine->IOExist["IONIZER_AIR_5"] == true ) HWEngine->OnOff["IONIZER_AIR_5"]   = ioOn;
//	if( HWEngine->IOExist["IONIZER_AIR_6"] == true ) HWEngine->OnOff["IONIZER_AIR_6"]   = ioOn;

	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_IONIZER_ON , 0);

	LogEqp->AddLog("Ionizer On");
	Data->Stop();
}

void _fastcall _AutoStage::IonizerOff(_JobData* Data)
{
	JobDataList->Stop("CheckIonizerInterlock");

	if( HWEngine->IOExist["X-RAY_REMOTE_ON"] == true ) HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
//	if( HWEngine->IOExist["IONIZER_AIR_1"] == true ) HWEngine->OnOff["IONIZER_AIR_1"]   = ioOff;
//	if( HWEngine->IOExist["IONIZER_AIR_2"] == true ) HWEngine->OnOff["IONIZER_AIR_2"]   = ioOff;
//	if( HWEngine->IOExist["IONIZER_AIR_3"] == true ) HWEngine->OnOff["IONIZER_AIR_3"]   = ioOff;
//	if( HWEngine->IOExist["IONIZER_AIR_4"] == true ) HWEngine->OnOff["IONIZER_AIR_4"]   = ioOff;
//	if( HWEngine->IOExist["IONIZER_AIR_5"] == true ) HWEngine->OnOff["IONIZER_AIR_5"]   = ioOff;
//	if( HWEngine->IOExist["IONIZER_AIR_6"] == true ) HWEngine->OnOff["IONIZER_AIR_6"]   = ioOff;

	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_IONIZER_OFF , 0);

	LogEqp->AddLog("Ionizer Off");
	Data->Stop();
}

void _fastcall _AutoStage::FFUOn(_JobData *Data)
{
    HWEngine->OnOff["EFU_POWER"] = ioOn;

	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_FFU_ON , 0);

	LogEqp->AddLog("EFU On");
	Data->Stop();
}

void _fastcall _AutoStage::FFUOff(_JobData *Data)
{
    HWEngine->OnOff["EFU_POWER"] = ioOff;

	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_FFU_OFF , 0);

	LogEqp->AddLog("EFU Off");
	Data->Stop();
}

void _fastcall _AutoStage::MachineLampOn(_JobData *Data)
{
	HWEngine->OnOff["LAMP_ON"] = ioOn;

	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_LAMP_ON , 0);

    LogEqp->AddLog("Lamp On");
	Data->Stop();
}
void _fastcall _AutoStage::MachineLampOff(_JobData *Data)
{
	HWEngine->OnOff["LAMP_ON"] = ioOff;

	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_LAMP_OFF , 0);

	LogEqp->AddLog("Lamp Off");
	Data->Stop();
}

void _fastcall  _AutoStage::DoorLockFreeOn(_JobData *Data)
{
	HWEngine->OnOff["DOOR_LOCK_FREE"] = ioOn;

	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_DOOR_ON , 0);

	LogEqp->AddLog("Door Lock Free On");
	Data->Stop();

}

void _fastcall  _AutoStage::DoorLockFreeOff(_JobData *Data)
{
	HWEngine->OnOff["DOOR_LOCK_FREE"] = ioOff;

	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_DOOR_OFF , 0);

	LogEqp->AddLog("Door Lock Free Off");
	Data->Stop();
}

bool _AutoStage::IsMovingStage()
{
	if (HWEngine->IsMoving["STAGE_THETA"] == true) return true;
	if (HWEngine->IsMoving["STAGE_INDEX"] == true) return true;
	if (HWEngine->IsMoving["LIFT_1"] == true) return true;
	if (HWEngine->IsMoving["LIFT_2"] == true) return true;

	return false;
}
//---------------------------------------------------------------------------

bool _AutoStage::CheckCDALimit(String &Code)
{
	Code = "";

	if( HWEngine->IOExist["CDA1_LIMIT"] == true )
	{
		if( HWEngine->OnOff["CDA1_LIMIT"] == ioOff ) Code = "2331";
    }
	if( HWEngine->IOExist["CDA2_LIMIT"] == true )
	{
		if( HWEngine->OnOff["CDA2_LIMIT"] == ioOff ) Code = "2332";
	}
	if( HWEngine->IOExist["CDA3_LIMIT"] == true )
	{
		if( HWEngine->OnOff["CDA3_LIMIT"] == ioOff ) Code = "2333";
	}
	if( PosData->Value["ETC"]["CDAAlarmSkip"]["Value"] == "TRUE" ) Code = "";
	//-------------------------------------------

	if( Code == "" ) return true;
	else             return false;

}
//---------------------------------------------------------------------------

bool _AutoStage::CheckVACLimit(String &Code)
{
	Code = "";

	if( HWEngine->IOExist["VAC1_LIMIT"] == true)
	{
		if( HWEngine->OnOff["VAC1_LIMIT"] == ioOff && HWEngine->OnOff["VACUUM_ON_1"] == ioOn ) Code = "2336";
	}
	if( HWEngine->IOExist["VAC2_LIMIT"] == true )
	{
		if( HWEngine->OnOff["VAC2_LIMIT"] == ioOff && HWEngine->OnOff["VACUUM_ON_2"] == ioOn ) Code = "2337";
	}
	if( HWEngine->IOExist["VAC3_LIMIT"] == true )
	{
		if( HWEngine->OnOff["VAC3_LIMIT"] == ioOff && HWEngine->OnOff["VACUUM_ON_1"] == ioOn
		&&  HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_1"] == ioOn)
		{
			Code = "2338";
		}
	}
	if( HWEngine->IOExist["VAC4_LIMIT"] == true )
	{
		if( HWEngine->OnOff["VAC4_LIMIT"] == ioOff && HWEngine->OnOff["VACUUM_ON_2"] == ioOn
		&&  HWEngine->OnOff["VACCUM_BACK_FLOW_PREVENT_SOL_2"] == ioOn )
		{
			Code = "2339";
		}
	}
	if( PosData->Value["ETC"]["VACAlarmSkip"]["Value"] == "TRUE" ) Code = "";

	if( Code == "" ) return true;
	else             return false;

}

bool _AutoStage::CheckVISLimit(String &Code)
{
	Code = "";
	if( HWEngine->IOExist["VIS_SAFE"] == true)
	{
		if( HWEngine->OnOff["VIS_SAFE"] == ioOff ) Code = "2335";
	}
	if( PosData->Value["ETC"]["VISAlarmSkip"]["Value"] == "TRUE" ) Code = "";

	if( Code == "" ) return true;
	else             return false;

}
//---------------------------------------------------------------------------

bool _AutoStage::CheckIONLimit(String &Code)
{
	Code = "";
// 180505 fixed by james
	if( HWEngine->OnOff["IONIZER_POWER"] == ioOff || HWEngine->OnOff["STEPPING_POWER"] == ioOff) return true;

	String sName1, sName2;

	for(int i=1; i<7; i++)
	{
		sName1 = "IONIZER_AIR_" + IntToStr(i);
		sName2 = "IONIZER_AIR_FLOW_CHECK_" + IntToStr(i);

		if( HWEngine->IOExist[sName1] )
		{
			if( HWEngine->OnOff[sName1] == ioOn )
			{
				if( HWEngine->OnOff[sName2] == ioOff )
				{
					switch( i )
					{
						case 1 : Code = "2341"; break;
						case 2 : Code = "2342"; break;
						case 3 : Code = "2343"; break;
						case 4 : Code = "2344"; break;
						case 5 : Code = "2360"; break;
						case 6 : Code = "2361"; break;
}
                }
			}
        }
	}

	// JJangse 2018.06.21 : Ionizer Alarm Skip
	if( PosData->Value["ETC"]["IONAlarmSkip"]["Value"] == "TRUE" )
	{
		Code = "";
	}
	//----------------------------------------------
	if( Code == "" ) return true;
	else             return false;
	//
}
//---------------------------------------------------------------------------

// Kevin Add 2016.10.06 : Add Stage Pin Ionizer Alarm
bool _AutoStage::CheckIonizerCondition(String &Code)
{
	Code = "";

	if( HWEngine->OnOff["IONIZER_POWER"] == ioOff || HWEngine->OnOff["STEPPING_POWER"] == ioOff) return true;

	String sName1, sName2;

	for(int i=1; i<7; i++)
	{
		sName1 = "IONIZER_AIR_1" + IntToStr(i);
		sName2 = "ION_CONDITION_" + IntToStr(i);

		if( HWEngine->IOExist[sName1] )
		{
			if( HWEngine->OnOff[sName1] == ioOn )
			{
				if( HWEngine->OnOff[sName2] == ioOn )
				{
					switch( i )
					{
						case 1 : Code = "2345"; break;
						case 2 : Code = "2346"; break;
						case 3 : Code = "2347"; break;
						case 4 : Code = "2348"; break;
						case 5 : Code = "2360"; break;
						case 6 : Code = "2361"; break;
}
                }
			}
        }
	}

//	if( HWEngine->OnOff["IONIZER_AIR_1"] == ioOn )
//	{
//		if( HWEngine->OnOff["ION_CONDITION_1"] == ioOn ) Code = "2345";
//	}
//	if( HWEngine->OnOff["IONIZER_AIR_2"] == ioOn )
//	{
//		if( HWEngine->OnOff["ION_CONDITION_2"] == ioOn ) Code = "2346";
//	}
//	if( HWEngine->OnOff["IONIZER_AIR_3"] == ioOn )
//	{
//		if( HWEngine->OnOff["ION_CONDITION_3"] == ioOn ) Code = "2347";
//	}
//	if( HWEngine->OnOff["IONIZER_AIR_4"] == ioOn )
//	{
//		if( HWEngine->OnOff["ION_CONDITION_4"] == ioOn ) Code = "2348";
//	}

	// JJangse 2018.06.21 : Ionizer Alarm Skip
	if( PosData->Value["ETC"]["IONAlarmSkip"]["Value"] == "TRUE" )
	{
		Code = "";
	}
	//----------------------------------------------

	if( Code == "" ) return true;
	else             return false;
}
//---------------------------------------------------------------------------

// Kevin Add 2016.10.06 : Add Stage Pin Ionizer Alarm
bool _AutoStage::CheckIonizerIonLevel(String &Code)
{
	Code = "";
// 180505 fixed by james
	if( HWEngine->OnOff["IONIZER_POWER"] == ioOff || HWEngine->OnOff["STEPPING_POWER"] == ioOff) return true;

	String sName1, sName2;

	for(int i=1; i<7; i++)
	{
		sName1 = "IONIZER_AIR_" + IntToStr(i);
		sName2 = "ION_LEVEL_" + IntToStr(i);

		if( HWEngine->IOExist[sName1] )
		{
			if( HWEngine->OnOff[sName1] == ioOn )
			{
				if( HWEngine->OnOff[sName2] == ioOn )
				{
					switch( i )
					{
						case 1 : Code = "2349"; break;
						case 2 : Code = "2350"; break;
						case 3 : Code = "2351"; break;
						case 4 : Code = "2352"; break;
						case 5 : Code = "2360"; break;
						case 6 : Code = "2361"; break;
}
                }
			}
        }
	}

//	if( HWEngine->OnOff["IONIZER_AIR_1"] == ioOn )
//	{
//		if( HWEngine->OnOff["ION_LEVEL_1"] == ioOn ) Code = "2349";
//	}
//	if( HWEngine->OnOff["IONIZER_AIR_2"] == ioOn )
//	{
//		if( HWEngine->OnOff["ION_LEVEL_2"] == ioOn ) Code = "2350";
//	}
//	if( HWEngine->OnOff["IONIZER_AIR_3"] == ioOn )
//	{
//		if( HWEngine->OnOff["ION_LEVEL_3"] == ioOn ) Code = "2351";
//	}
//	if( HWEngine->OnOff["IONIZER_AIR_4"] == ioOn )
//	{
//		if( HWEngine->OnOff["ION_LEVEL_4"] == ioOn ) Code = "2352";
//	}

	// JJangse 2018.06.21 : Ionizer Alarm Skip
	if( PosData->Value["ETC"]["IONAlarmSkip"]["Value"] == "TRUE" )
	{
		Code = "";
	}
	//----------------------------------------------

	if( Code == "" ) return true;
	else             return false;
}
//---------------------------------------------------------------------------

// Kevin Add 2016.10.06 : Add Stage Pin Ionizer Alarm
bool _AutoStage::CheckIonizerAlarm(String &Code)
{
	Code = "";
	if( HWEngine->OnOff["IONIZER_POWER"] == ioOff || HWEngine->OnOff["STEPPING_POWER"] == ioOff) return true;

	if( HWEngine->OnOff["IONIZER_AIR_1"] == ioOn )
	{
		if( HWEngine->OnOff["IONIZER_ALARM_1"] == ioOn ) Code = "2353";
	}
	if( HWEngine->OnOff["IONIZER_AIR_2"] == ioOn )
	{
		if( HWEngine->OnOff["IONIZER_ALARM_2"] == ioOn ) Code = "2354";
	}
	if( HWEngine->OnOff["IONIZER_AIR_3"] == ioOn )
	{
		if( HWEngine->OnOff["IONIZER_ALARM_3"] == ioOn ) Code = "2355";
	}
	if( HWEngine->OnOff["IONIZER_AIR_4"] == ioOn )
	{
		if( HWEngine->OnOff["IONIZER_ALARM_4"] == ioOn ) Code = "2356";
	}
	//jeonjaehoon 20170916 : Shutter Ionizer add
	if( HWEngine->IOExist["IONIZER_AIR_5"] == true )
	{
		//if( HWEngine->OnOff["IONIZER_ALARM_5"] == ioOn ) Code = "2363";
	}
	if( HWEngine->IOExist["IONIZER_AIR_6"] == true )
	{
		//if( HWEngine->OnOff["IONIZER_ALARM_6"] == ioOn ) Code = "2363";
	}

	// JJangse 2018.06.21 : Ionizer Alarm Skip
	if( PosData->Value["ETC"]["IONAlarmSkip"]["Value"] == "TRUE" )
	{
		Code = "";
	}
	//----------------------------------------------

	if( Code == "" ) return true;
	else             return false;
}
//---------------------------------------------------------------------------

// Kevin Add 2015.01.14 : Sensor check add
bool _AutoStage::CheckISOLATORLimit(String &Code)
{
	Code = "";
//
//	if( HWEngine->OnOff["ISOLATOR_UP_CHECK_1"]   == ioOn ) Code = "2381";
//	if( HWEngine->OnOff["ISOLATOR_DOWN_CHECK_1"] == ioOn ) Code = "2382";
//	if( HWEngine->OnOff["ISOLATOR_UP_CHECK_2"]   == ioOn ) Code = "2383";
//	if( HWEngine->OnOff["ISOLATOR_DOWN_CHECK_2"] == ioOn ) Code = "2384";
//	if( HWEngine->OnOff["ISOLATOR_UP_CHECK_3"]   == ioOn ) Code = "2385";
//	if( HWEngine->OnOff["ISOLATOR_DOWN_CHECK_3"] == ioOn ) Code = "2386";
//	if( HWEngine->OnOff["ISOLATOR_UP_CHECK_4"]   == ioOn ) Code = "2387";
//	if( HWEngine->OnOff["ISOLATOR_DOWN_CHECK_4"] == ioOn ) Code = "2388";
//
//	if( Code == "" ) return true;
//	else             return false;

	return true;

}
//---------------------------------------------------------------------------

bool _AutoStage::CheckFFUAlarm(String &Code)
{
	Code = "";
	if( HWEngine->OnOff["EFU_POWER"] == ioOff ) return true;

	if( HWEngine->IOExist["EFU_ALARM"] == false ) return true;
	if( HWEngine->OnOff["EFU_ALARM"] == ioOn ) Code  = "2390";

	if( Code == "" ) return true;
	else             return false;
}
//---------------------------------------------------------------------------

// Kevin Add 2015.01.14 : Sensor check add
void _fastcall _AutoStage::ChkCDA(_JobData* Data)
{
	String Code = "";

	switch( Data->Seq )
	{
		case 0 :
			if( CheckCDALimit(Code) == true ) break;

			Data->SetTimeOut(10000);
			Data->Inc();
		break;

		case 1 :
			if( CheckCDALimit(Code) == true ) Data->Seq--;

			if( Data->CheckTimeOut() == true )
			{
				Data->Alarm(Code);
				break;
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin Add 2015.01.14 : Sensor check add
void _fastcall _AutoStage::ChkVAC(_JobData* Data)
{
	String Code = "";

	switch( Data->Seq )
	{
		case 0 :
			if( CheckVACLimit(Code) == true ) break;

			Data->SetTimeOut(10000);
			Data->Inc();
		break;

		case 1 :
			if( CheckVACLimit(Code) == true ) Data->Seq--;

			if( Data->CheckTimeOut() == true )
			{
				Data->Alarm(Code);
				break;
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin Add 2015.01.14 : Sensor check add
void _fastcall _AutoStage::ChkVIS(_JobData* Data)
{
	String Code = "";

	switch( Data->Seq )
	{
		case 0 :
			if( CheckVISLimit(Code) == true ) break;

			Data->SetTimeOut(10000);
			Data->Inc();
		break;

		case 1 :
			if( CheckVISLimit(Code) == true ) Data->Seq--;

			if( Data->CheckTimeOut() == true )
			{
				Data->Alarm(Code);
				break;
			}
		break;
	}
}
//---------------------------------------------------------------------------


// Kevin Add 2015.01.14 : Sensor check add
void _fastcall _AutoStage::ChkISOLATOR(_JobData* Data)
{
	String Code = "";

	switch( Data->Seq )
	{
		case 0 :
			if( CheckISOLATORLimit(Code) == true ) break;

			Data->SetTimeOut(10000);
			Data->Inc();
		break;

		case 1 :
			if( CheckISOLATORLimit(Code) == true ) Data->Seq--;

			if( Data->CheckTimeOut() == true )
			{
				Data->Alarm(Code);
				break;
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin Add 2015.07.09 : FFU check add
void _fastcall _AutoStage::ChkFFU(_JobData* Data)
{
	String Code = "";

	switch( Data->Seq )
	{
		case 0 :
			if( CheckFFUAlarm(Code) == true ) break;

			Data->SetTimeOut(10000);
			Data->Inc();
		break;

		case 1 :
			if( CheckFFUAlarm(Code) == true ) Data->Seq--;

			if( Data->CheckTimeOut() == true )
			{
				Data->Alarm(Code);
				break;
			}
		break;
	}
}
//---------------------------------------------------------------------------
//jeonjaehoon 20200325 : repeat test
void _fastcall _AutoStage::RepeatIndexMotor(_JobData *Data)
{
	String Code = "";
	String log = "";

	float Speed = 0;

	double ep = 0;

	if( CheckStagePull(Code) == false )
	{
		LogEqp->AddLog("[CHECK] Stage pull check .. NG");
	}

	if( Code != "" ) Data->Alarm(Code);

	String NewPos = "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[RepeatTest] Index Motor Move. - Strat");

			if (CheckMoveSafe(Code) == false)
			{
				Data->Alarm(Code);
				break;
			}
			JobDataList->Start("ServoOn");
			if( CheckGlassExist() == true )
			{
				if( !CheckVacuumOn(Code) ) JobDataList->Start("VacuumOn");
			}

			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("ServoOn") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("VacuumOn") == jbsError )
			{
				Data->Error();
				break;
			}

			if (JobDataList->GetState("ServoOn") != jbsNone ) break;
			if( JobDataList->GetState("VacuumOn") != jbsNone ) break;

			Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage Move"]["Value"]);
			HWEngine->Speed ["STAGE_INDEX"] = Speed;
			log.sprintf(L"[CMD] Index Speed : %f", Speed);
			LogEqp->AddLog(log);
			Data->Seq++;
		break;

		case 2 :
			if (HWEngine->IsMoving["STAGE_INDEX"] == true) break;

		{
			float TargetPos = StrToFloatDef(Data->Variable["NewPos_0"],0);
			HWEngine->Move ["STAGE_INDEX"]  = TargetPos;
			log.sprintf(L"[CMD] Index Move : %f", StrToFloatDef(TargetPos,0));
			LogEqp->AddLog(log);
			Data->Seq++;
        }

		break;

		case 3 :
			if (HWEngine->IsMoving["STAGE_INDEX"] == true) break;

			Data->SetTimeOut(500);
			Data->Seq++;
		break;

		case 4 :
		{
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["STAGE_INDEX"] == true) break;
//			double TargetPos = Data->Variable["NewPos_0"];
//			ep = HWEngine->ReadEP["STAGE_INDEX"];
//
//			if( fabs(TargetPos - ep) > 0.0002 )
//			{
//				HWEngine->SetLP("STAGE_INDEX", ep);
//				Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage Move"]["Value"]);
//				HWEngine->Speed ["STAGE_INDEX"] = Speed;
//				Data->Seq = 2;
//				break;
//			}
//			else
			{
				Data->SetTimeOut(3000);
				Data->Seq++;
			}
		}
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["STAGE_INDEX"] == true) break;

		{
			float TargetPos = StrToFloatDef(Data->Variable["NewPos_180"],0);
			HWEngine->Move ["STAGE_INDEX"]  = TargetPos;
			log.sprintf(L"[CMD] Index Move : %f", StrToFloatDef(TargetPos,0));
			LogEqp->AddLog(log);
			Data->Seq++;
		 }

		break;

		case 6 :
			if (HWEngine->IsMoving["STAGE_INDEX"] == true) break;
			Data->SetTimeOut(500);
			Data->Seq++;
		break;

		case 7 :
		{
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["STAGE_INDEX"] == true) break;

//			float TargetPos = Data->Variable["NewPos_180"];
//			ep = HWEngine->ReadEP["STAGE_INDEX"];
//
//			if( fabs(TargetPos - ep) > 0.0002 )
//			{
//				HWEngine->SetLP("STAGE_INDEX", ep);
//				Speed = StrToFloat(SpeedData->Value["STAGE"]["Stage Move"]["Value"]);
//				HWEngine->Speed ["STAGE_INDEX"] = Speed;
//				Data->Seq = 5;
//				break;
//			}
//			else
			{
				Data->SetTimeOut(3000);
				Data->Seq++;
			}
		}
		break;

		case 8 :
			if( Data->CheckTimeOut() == false ) break;
			Data->Seq = 2;
			LogEqp->AddLog("[END] Index Motor Move.");
		break;

//		case 8 :
//			Data->Stop();
//			LogEqp->AddLog("[END] Index Motor Move.");
//		break;
	}
}

void _fastcall  _AutoStage::MaintModeChange(_JobData *Data)
{
	switch(Data->Seq)
	{
		case 0 :
			if(UserData.Level != "")
			{
				LogEqp->AddLog("[Mode Change] Maint Key Lock On");
				HWEngine->OnOff["MAINT_KEY_LOCK"] = ioOn;
				Data->Seq++;
			}
		break;

		case 1 :
			if(HWEngine->OnOff["AUTO_MODE"] == ioOff)
			{
//				HWEngine->OnOff["MAINT_KEY_LOCK"] = ioOff;
				LogEqp->AddLog("[Mode Change] Auto->Maint");
				Data->Stop();
			}
		break;

		case 2:
			if( frmPM_KR == NULL )
			{
				UserData.Name = "";
				UserData.Level= "";
				//DMCIMComm->FireEvent("USER_LOGIN","X","");

				frmPM_KR = new TfrmPM_KR(MainForm);
				frmPM_KR->Show();
			}
			Data->Seq++;
		break;
	}
}

void _fastcall  _AutoStage::AutoModeChange(_JobData *Data)
{
	switch(Data->Seq)
	{
		case 0 :
			if(UserData.Level != "")
			{
				LogEqp->AddLog("[Mode Change] Maint Key Lock On");
				HWEngine->OnOff["MAINT_KEY_LOCK"] = ioOn;
				Data->Seq++;
			}
		break;

		case 1 :
			if(HWEngine->OnOff["AUTO_MODE"] == ioOn)
			{
//				HWEngine->OnOff["MAINT_KEY_LOCK"] = ioOff;
				LogEqp->AddLog("[Mode Change] Maint->Auto");
				Data->Stop();
			}
		break;

		case 2:
			if( frmPM_KR == NULL )
			{
				UserData.Name = "";
				UserData.Level= "";
				//DMCIMComm->FireEvent("USER_LOGIN","X","");

				frmPM_KR = new TfrmPM_KR(MainForm);
				frmPM_KR->Show();
			}
			Data->Seq++;
		break;
	}
}
//Shinbh	20230418	:	[add] Light Curtain Muting Seq
void _fastcall _AutoStage::LightCurtainMuting_On(_JobData *Data)
{
	switch(Data->Seq)
	{
		case 0 :
			LogEqp->AddLog("[Light Curtain Muting] A On");
			HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"] = ioOn;
			Data->SetDelay(1000);          //Delay 1 Sec
			Data->Seq++;
		break;

		case 1 :
			if(Data->CheckDelay() == true)
			{
				LogEqp->AddLog("[Light Curtain Muting] B On");
                HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"] = ioOn;
				Data->Seq++;
			}
		break;

		case 2:
			LogEqp->AddLog("[Light Curtain Muting] On Complete");
          	Data->Stop();
		break;
	}
}
// Shinsw 2024.06.26 : [add] Light Curtain Muting Off Seq
void _fastcall _AutoStage::LightCurtainMuting_Off(_JobData *Data)
{
	switch(Data->Seq)
	{
		case 0 :
			LogEqp->AddLog("[Light Curtain Muting] A Off");
			LogEqp->AddLog("[Light Curtain Muting] B Off");
			HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"] = ioOff;
			HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"] = ioOff;
			Data->SetDelay(1000);          //Delay 1 Sec
			Data->Seq++;
		break;

		case 1 :
			if(Data->CheckDelay() == true)
			{
				LogEqp->AddLog("[Light Curtain Muting] Off Complete");
				Data->Stop();
			}
		break;
	}
}

void _AutoStage::saveMCCLog(String ioName, String startMsg, String endMsg, bool &flag, bool &overallFlag, String &runningTime, TDateTime startTime)
{
	if ( HWEngine->IOExist[ioName] && HWEngine->OnOff[ioName] == ioOn )
	{
		if(flag == true) return;
		runningTime = FormatDateTime("SS.ZZ", Now() - startTime);
		flag = true;
		SaveMCCLog(startMsg, "START");
		SaveMCCLog(startMsg, "END");

		// Shinsw 20240725 MCC Modify : 동작 End Log 추가.
		SaveMCCLog(endMsg  , "END");
	}
	else
	{
		flag = false;
    }
    overallFlag = overallFlag && flag;
}

bool _AutoStage::Clamp_Monitoring(_CLAMPTYPE Type)
{
    String Guide_IoName, Align_IoName;
	int i;
	int max_count = 4;
	int max_HalfGuide = 2;
	int max_HalfAlign = 4;

    bool overallGuideFlag = true, overallAlignFlag = true;
	bool overallHalfGuideFlag = true, overallHalfAlignFlag = true;
	int	glassType = CheckGlassType();

	switch (Type) {
		case UP:
			for (i = 0; i < max_count; i++)
			{
				if (glassType == Full_Glass || glassType == TwoGlass || (glassType == One_HalfGlass && i < 3) || (glassType == Two_HalfGlass && i == 3))
				{
					Guide_IoName = "GUIDE_CLAMP_UP_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Guide_IoName, "X_GUIDE_CLAMP_UP_CHECK_" + IntToStr(i + 1), MCC_Msg+"_GUIDE_CLAMP_UP_" + IntToStr(i + 1), Guide_Flag[i], overallGuideFlag, s_Running_time.Clamp_Up[8 + i], s_Running_time.running_time_UpStamp);
				}

				if (glassType == Full_Glass || glassType == TwoGlass && i > 2 || (glassType == One_HalfGlass && i == 3) || (glassType == Two_HalfGlass && i == 2))
				{
					Align_IoName = "ALIGN_CLAMP_UP_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Align_IoName, "X_ALIGN_CLAMP_UP_CHECK_" + IntToStr(i + 1), MCC_Msg+"_ALIGN_CLAMP_UP_" + IntToStr(i + 1), Align_Flag[i], overallAlignFlag, s_Running_time.Clamp_Up[i], s_Running_time.running_time_UpStamp);
				}
			}

			if (glassType != Full_Glass)
			{
				for (i = 0; i < max_HalfGuide; i++)
				{
					if (glassType == Two_HalfGlass || glassType == TwoGlass)
					{
						Guide_IoName = "GUIDE_HALF_CLAMP_UP_CHECK_" + IntToStr(i + 1);
						saveMCCLog(Guide_IoName, "X_HALF_GUIDE_CLAMP_UP_CHECK_" + IntToStr(i + 1), MCC_Msg+"_GUIDE_HALF_CLAMP_UP_" + IntToStr(i + 1), Guide_Half_Flag[i], overallHalfGuideFlag, s_Running_time.Clamp_Up[12 + i], s_Running_time.running_time_UpStamp);
					}
				}

				for (i = 0; i < max_HalfAlign; i++)
				{
					if (glassType == TwoGlass || (glassType == One_HalfGlass && i < 2) || (glassType == Two_HalfGlass && i > 1))
					{
						Align_IoName = "ALIGN_HALF_CLAMP_UP_CHECK_" + IntToStr(i + 1);
						saveMCCLog(Align_IoName, "X_HALF_ALIGN_CLAMP_UP_CHECK_" + IntToStr(i + 1), MCC_Msg+"_ALIGN_HALF_CLAMP_UP_" + IntToStr(i + 1), Align_Half_Flag[i], overallHalfAlignFlag, s_Running_time.Clamp_Up[4 + i], s_Running_time.running_time_UpStamp);
					}
				}
			}

			if (overallGuideFlag && overallAlignFlag && overallHalfGuideFlag && overallHalfAlignFlag)
			{
                std::fill_n(Guide_Flag, max_count, false);
                std::fill_n(Align_Flag, max_count, false);
                std::fill_n(Guide_Half_Flag, max_HalfGuide, false);
                std::fill_n(Align_Half_Flag, max_HalfAlign, false);
                return true;
            }
            return false;
            break;

		case DOWN:
			for (i = 0; i < max_count; i++)
			{
				if (glassType == Full_Glass || glassType == TwoGlass || (glassType == One_HalfGlass && i < 3) || (glassType == Two_HalfGlass && i == 3))
				{
					Guide_IoName = "GUIDE_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Guide_IoName, "X_GUIDE_CLAMP_DN_CHECK_" + IntToStr(i + 1), MCC_Msg+"_GUIDE_CLAMP_DN_" + IntToStr(i + 1) , Guide_Flag[i], overallGuideFlag, s_Running_time.Clamp_Down[8 + i], s_Running_time.running_time_DownStamp);
				}

				if (glassType == Full_Glass || glassType == TwoGlass && i > 2 || (glassType == One_HalfGlass && i == 3) || (glassType == Two_HalfGlass && i == 2))
				{
					Align_IoName = "ALIGN_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Align_IoName, "X_ALIGN_CLAMP_DN_CHECK_" + IntToStr(i + 1), MCC_Msg+"_ALIGN_CLAMP_DN_" + IntToStr(i + 1) , Align_Flag[i], overallAlignFlag, s_Running_time.Clamp_Down[i], s_Running_time.running_time_DownStamp);
				}
			}

			if (glassType != Full_Glass)
			{
				for (i = 0; i < max_HalfGuide; i++)
				{
					if (glassType == Two_HalfGlass || glassType == TwoGlass)
					{
						Guide_IoName = "GUIDE_HALF_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
						saveMCCLog(Guide_IoName, "X_HALF_GUIDE_CLAMP_DN_CHECK_" + IntToStr(i + 1), MCC_Msg+"_GUIDE_HALF_CLAMP_DN_" + IntToStr(i + 1) , Guide_Half_Flag[i], overallHalfGuideFlag, s_Running_time.Clamp_Down[12 + i], s_Running_time.running_time_DownStamp);
					}
				}

				for (i = 0; i < max_HalfAlign; i++)
				{
					if (glassType == TwoGlass || (glassType == One_HalfGlass && i < 2) || (glassType == Two_HalfGlass && i > 1))
					{
						Align_IoName = "ALIGN_HALF_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
						saveMCCLog(Align_IoName, "X_HALF_ALIGN_CLAMP_DN_CHECK_" + IntToStr(i + 1), MCC_Msg+"_ALIGN_HALF_CLAMP_DN_" + IntToStr(i + 1) , Align_Half_Flag[i], overallHalfAlignFlag, s_Running_time.Clamp_Down[4 + i], s_Running_time.running_time_DownStamp);
					}
				}
            }

            if (overallGuideFlag && overallAlignFlag && overallHalfGuideFlag && overallHalfAlignFlag) {
                std::fill_n(Guide_Flag, max_count, false);
                std::fill_n(Align_Flag, max_count, false);
                std::fill_n(Guide_Half_Flag, max_HalfGuide, false);
                std::fill_n(Align_Half_Flag, max_HalfAlign, false);
                return true;
            }
			return false;
			break;

			case LDDOWN:
			for (i = 0; i < max_count; i++)
			{
				if (glassType == Full_Glass || glassType == TwoGlass || (glassType == One_HalfGlass && i < 3) || (glassType == Two_HalfGlass && i == 3))
				{
					Guide_IoName = "GUIDE_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Guide_IoName, "X_GUIDE_CLAMP_DN_CHECK_" + IntToStr(i + 1), "GUIDE_CLAMP_DN_" + IntToStr(i + 1) + "_LD" , Guide_Flag[i], overallGuideFlag, s_Running_time.Clamp_Down[8 + i], s_Running_time.running_time_DownStamp);
				}

				if (glassType == Full_Glass || glassType == TwoGlass && i > 2 || (glassType == One_HalfGlass && i == 3) || (glassType == Two_HalfGlass && i == 2))
				{
					Align_IoName = "ALIGN_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Align_IoName, "X_ALIGN_CLAMP_DN_CHECK_" + IntToStr(i + 1), "ALIGN_CLAMP_DN_" + IntToStr(i + 1) + "_LD" , Align_Flag[i], overallAlignFlag, s_Running_time.Clamp_Down[i], s_Running_time.running_time_DownStamp);
				}
			}

			if (glassType != Full_Glass)
			{
				for (i = 0; i < max_HalfGuide; i++)
				{
					if (glassType == Two_HalfGlass || glassType == TwoGlass)
					{
						Guide_IoName = "GUIDE_HALF_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
						saveMCCLog(Guide_IoName, "X_HALF_GUIDE_CLAMP_DN_CHECK_" + IntToStr(i + 1), "GUIDE_HALF_CLAMP_DN_" + IntToStr(i + 1) + "_LD" , Guide_Half_Flag[i], overallHalfGuideFlag, s_Running_time.Clamp_Down[12 + i], s_Running_time.running_time_DownStamp);
					}
				}

				for (i = 0; i < max_HalfAlign; i++)
				{
					if (glassType == TwoGlass || (glassType == One_HalfGlass && i < 2) || (glassType == Two_HalfGlass && i > 1))
					{
						Align_IoName = "ALIGN_HALF_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
						saveMCCLog(Align_IoName, "X_HALF_ALIGN_CLAMP_DN_CHECK_" + IntToStr(i + 1), "ALIGN_HALF_CLAMP_DN_" + IntToStr(i + 1) + "_LD" , Align_Half_Flag[i], overallHalfAlignFlag, s_Running_time.Clamp_Down[4 + i], s_Running_time.running_time_DownStamp);
					}
                }
            }

            if (overallGuideFlag && overallAlignFlag && overallHalfGuideFlag && overallHalfAlignFlag) {
                std::fill_n(Guide_Flag, max_count, false);
                std::fill_n(Align_Flag, max_count, false);
                std::fill_n(Guide_Half_Flag, max_HalfGuide, false);
                std::fill_n(Align_Half_Flag, max_HalfAlign, false);
                return true;
            }
            return false;
			break;

		case UDUP:
			for (i = 0; i < max_count; i++)
			{
				if (glassType == Full_Glass || glassType == TwoGlass || (glassType == One_HalfGlass && i < 3) || (glassType == Two_HalfGlass && i == 3))
				{
					Guide_IoName = "GUIDE_CLAMP_UP_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Guide_IoName, "X_GUIDE_CLAMP_UP_CHECK_" + IntToStr(i + 1), "GUIDE_CLAMP_UP_" + IntToStr(i + 1) + "_UD" , Guide_Flag[i], overallGuideFlag, s_Running_time.Clamp_Down[8 + i], s_Running_time.running_time_DownStamp);
				}

				if (glassType == Full_Glass || glassType == TwoGlass && i > 2 || (glassType == One_HalfGlass && i == 3) || (glassType == Two_HalfGlass && i == 2))
				{
					Align_IoName = "ALIGN_CLAMP_UP_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Align_IoName, "X_ALIGN_CLAMP_UP_CHECK_" + IntToStr(i + 1), "ALIGN_CLAMP_UP_" + IntToStr(i + 1) + "_UD" , Align_Flag[i], overallAlignFlag, s_Running_time.Clamp_Down[i], s_Running_time.running_time_DownStamp);
				}
			}

			if (glassType != Full_Glass)
			{
				for (i = 0; i < max_HalfGuide; i++)
				{
					if (glassType == Two_HalfGlass || glassType == TwoGlass)
					{
						Guide_IoName = "GUIDE_HALF_CLAMP_UP_CHECK_" + IntToStr(i + 1);
						saveMCCLog(Guide_IoName, "X_HALF_GUIDE_CLAMP_UP_CHECK_" + IntToStr(i + 1), "GUIDE_HALF_CLAMP_UP_" + IntToStr(i + 1) + "_UD" , Guide_Half_Flag[i], overallHalfGuideFlag, s_Running_time.Clamp_Down[12 + i], s_Running_time.running_time_DownStamp);
					}
				}

				for (i = 0; i < max_HalfAlign; i++)
				{
					if (glassType == TwoGlass || (glassType == One_HalfGlass && i < 2) || (glassType == Two_HalfGlass && i > 1))
					{
						Align_IoName = "ALIGN_HALF_CLAMP_UP_CHECK_" + IntToStr(i + 1);
						saveMCCLog(Align_IoName, "X_HALF_ALIGN_CLAMP_UP_CHECK_" + IntToStr(i + 1), "ALIGN_HALF_CLAMP_UP_" + IntToStr(i + 1) + "_UD" , Align_Half_Flag[i], overallHalfAlignFlag, s_Running_time.Clamp_Down[4 + i], s_Running_time.running_time_DownStamp);
					}
				}
            }

            if (overallGuideFlag && overallAlignFlag && overallHalfGuideFlag && overallHalfAlignFlag) {
				std::fill_n(Guide_Flag, max_count, false);
                std::fill_n(Align_Flag, max_count, false);
                std::fill_n(Guide_Half_Flag, max_HalfGuide, false);
                std::fill_n(Align_Half_Flag, max_HalfAlign, false);
				return true;
            }
            return false;
			break;

        case GUIDE_PUSH:
			for (i = 0; i < max_count; i++)
			{
				if (glassType == One_HalfGlass && i < 3 || glassType == Two_HalfGlass && i == 3 || glassType == TwoGlass || glassType == Full_Glass)
				{
					Guide_IoName = "GUIDE_CLAMP_PUSH_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Guide_IoName, "X_GUIDE_CLAMP_PUSH_CHECK_" + IntToStr(i + 1), MCC_Msg+"_GUIDE_CLAMP_FW_" + IntToStr(i + 1) , Guide_Push_Flag[i], overallGuideFlag, s_Running_time.Clamp_Push[8 + i], s_Running_time.running_time_G_PushStamp);
				}
            }

			for (i = 0; i < max_HalfGuide; i++)
			{
				if (glassType == Two_HalfGlass || glassType == TwoGlass)
				{
					Guide_IoName = "GUIDE_HALF_CLAMP_PUSH_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Guide_IoName, "X_HALF_GUIDE_CLAMP_PUSH_CHECK_" + IntToStr(i + 1), MCC_Msg+"_GUIDE_HALF_CLAMP_FW_" + IntToStr(i + 1) , Guide_Half_Push_Flag[i], overallHalfGuideFlag, s_Running_time.Clamp_Push[12 + i], s_Running_time.running_time_G_PushStamp);
				}
            }

            if (overallGuideFlag && overallHalfGuideFlag) {
                std::fill_n(Guide_Push_Flag, max_count, false);
                std::fill_n(Guide_Half_Push_Flag, max_HalfGuide, false);
                return true;
            }
            return false;
            break;

        case ALIGN_PUSH:
			for (i = 0; i < max_count; i++)
			{
				if (glassType == Full_Glass || glassType == TwoGlass && i > 1 || (glassType == One_HalfGlass && i == 3) || (glassType == Two_HalfGlass && i == 2))
				{
					Align_IoName = "ALIGN_CLAMP_PUSH_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Align_IoName, "X_ALIGN_CLAMP_PUSH_CHECK_" + IntToStr(i + 1), MCC_Msg+"_ALIGN_CLAMP_FW_" + IntToStr(i + 1) , Align_Push_Flag[i], overallAlignFlag, s_Running_time.Clamp_Push[i], s_Running_time.running_time_A_PushStamp);
				}
			}

			for (i = 0; i < max_HalfAlign; i++)
			{
				if (glassType == TwoGlass || (glassType == One_HalfGlass && i < 2) || (glassType == Two_HalfGlass && i > 1))
				{
					Align_IoName = "ALIGN_HALF_CLAMP_PUSH_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Align_IoName, "X_HALF_ALIGN_CLAMP_PUSH_CHECK_" + IntToStr(i + 1), MCC_Msg+"_ALIGN_HALF_CLAMP_FW_" + IntToStr(i + 1) , Align_Half_Push_Flag[i], overallHalfAlignFlag, s_Running_time.Clamp_Push[4 + i], s_Running_time.running_time_A_PushStamp);
				}
            }

            if (overallAlignFlag && overallHalfAlignFlag) {
                std::fill_n(Align_Push_Flag, max_count, false);
                std::fill_n(Align_Half_Push_Flag, max_HalfAlign, false);
                return true;
            }
            return false;
            break;

        case GUIDE_PULL:
			for (i = 0; i < max_count; i++)
			{
				if (glassType == One_HalfGlass && i < 3 || glassType == Two_HalfGlass && i == 3 || glassType == TwoGlass || glassType == Full_Glass)
				{
					Guide_IoName = "GUIDE_CLAMP_PULL_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Guide_IoName, "X_GUIDE_CLAMP_PULL_CHECK_" + IntToStr(i + 1), MCC_Msg+"_GUIDE_CLAMP_BW_" + IntToStr(i + 1) , Guide_Pull_Flag[i], overallGuideFlag, s_Running_time.Clamp_Pull[8 + i], s_Running_time.running_time_G_PullStamp);
				}
			}

			for (i = 0; i < max_HalfGuide; i++)
			{
				if (glassType == Two_HalfGlass || glassType == TwoGlass)
				{
                    Guide_IoName = "GUIDE_HALF_CLAMP_PULL_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Guide_IoName, "X_HALF_GUIDE_CLAMP_PULL_CHECK_" + IntToStr(i + 1), MCC_Msg+"_GUIDE_HALF_CLAMP_BW_" + IntToStr(i + 1) , Guide_Half_Pull_Flag[i], overallHalfGuideFlag, s_Running_time.Clamp_Pull[12 + i], s_Running_time.running_time_G_PullStamp);
				}
            }

            if (overallGuideFlag && overallHalfGuideFlag) {
                std::fill_n(Guide_Pull_Flag, max_count, false);
                std::fill_n(Guide_Half_Pull_Flag, max_HalfGuide, false);
                return true;
            }
            return false;
            break;

        case ALIGN_PULL:
			for (i = 0; i < max_count; i++)
			{
				if (glassType == Full_Glass || glassType == TwoGlass && i > 1 || (glassType == One_HalfGlass && i == 3) || (glassType == Two_HalfGlass && i == 2))
				{
					Align_IoName = "ALIGN_CLAMP_PULL_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Align_IoName, "X_ALIGN_CLAMP_PULL_CHECK_" + IntToStr(i + 1), MCC_Msg+"_ALIGN_CLAMP_BW_" + IntToStr(i + 1) , Align_Pull_Flag[i], overallAlignFlag, s_Running_time.Clamp_Pull[i], s_Running_time.running_time_A_PullStamp);
				}
            }

			for (i = 0; i < max_HalfAlign; i++)
			{
				if (glassType == TwoGlass || (glassType == One_HalfGlass && i < 2) || (glassType == Two_HalfGlass && i > 1))
				{
					Align_IoName = "ALIGN_HALF_CLAMP_PULL_CHECK_" + IntToStr(i + 1);
					saveMCCLog(Align_IoName, "X_HALF_ALIGN_CLAMP_PULL_CHECK_" + IntToStr(i + 1), MCC_Msg+"_ALIGN_HALF_CLAMP_BW_" + IntToStr(i + 1) , Align_Half_Pull_Flag[i], overallHalfAlignFlag, s_Running_time.Clamp_Pull[4 + i], s_Running_time.running_time_A_PullStamp);
				}
			}

			if (overallAlignFlag && overallHalfAlignFlag) {
                std::fill_n(Align_Pull_Flag, max_count, false);
                std::fill_n(Align_Half_Pull_Flag, max_HalfAlign, false);
                return true;
            }
            return false;
            break;

        default:
            return false;
    }

    return false;
}


void _fastcall _AutoStage::PreAlign_Manual(_JobData *Data) // Blow Off & Destroy On & Push
{
	String Code = "";
	int TimeOut = 0;
	String GlassType = Data->Variable["Type"];
	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] PreAlign Type Glass ---------- : " + GlassType)   ;

    		if ( CheckLinearSafePos1(Code) == false && CheckLinearSafePos2(Code) == false )
    		{
    			Data->Error();
    			Data->Alarm(Code);
    			return;
    		}

    		if( CheckAlignPull(Code) == false || CheckGuidePull(Code) == false )
    		{
    			Data->Seq++;
    		}
    		else
			{
    			Data->Seq = Data->Seq + 3;
    		}
		break;

		case 1 :
			JobDataList->Start("AlignPull");
    		JobDataList->Start("GuidePull");
    		LogEqp->AddLog("[CMD] Align/Guide clamp pull ");
    		Data->Seq++;
		break;

		case 2 :
			if (JobDataList->GetState("AlignPull") != jbsNone) break;
			if (JobDataList->GetState("GuidePull") != jbsNone) break;
    		Data->Seq++;
		break;

		case 3 :
			if( CheckClampUp_Manual(Code) == false )
    		{
    			Data->Seq++;
			}
    		else
    		{
    			Data->Seq = Data->Seq + 4;
    		}
		break;

		case 4 :
			JobDataList->Start("ClampUp_Manual");
    		LogEqp->AddLog("[CMD] Align/Guide clamp up ");
    		Data->Seq++;
		break;

		case 5 :
			if (JobDataList->GetState("ClampUp_Manual") != jbsNone) break;
			TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Up After"]["Value"] );
    		Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("[CMD] Clamp up after delay : " + IntToStr(TimeOut));
    		Data->Seq++;
		break;

		case 6 :
			if (Data->CheckTimeOut() == true )
    		{
    			LogEqp->AddLog("[CMD] Clamp up after delay..ok") ;
    			Data->Seq++;
			}
		break;

		case 7 :
			JobDataList->Start("VacuumBlowOn");

			LogEqp->AddLog("[CMD] Air blow ON")    ;

			TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Air Blow"]["Value"] );
			LogEqp->AddLog("[CMD] Air blow ON after delay : " + IntToStr(TimeOut));

    		Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 8 :
			if( JobDataList->GetState("VacuumBlowOn") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("VacuumBlowOn") != jbsNone ) break;
			if (Data->CheckTimeOut() == true )
			{
    			LogEqp->AddLog("[CHECK] Air blow delay..ok")  ;
				Data->Seq++;
			}
		break;

		case 9 :
			JobDataList->Start("VacuumDestroyOn");
			Data->Seq++;
		break;

		case 10 :
			if( JobDataList->GetState("VacuumDestroyOn") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("VacuumDestroyOn") != jbsNone ) break;
			JobDataList->Start("GuidePush_Manual");
			JobDataList->Start("AlignPush_Manual");

			LogEqp->AddLog("[CMD] Align/Guide clamp push ");
			Data->Seq++;
		break;

		case 11 :
			if( JobDataList->GetState("GuidePush_Manual") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("AlignPush_Manual") == jbsError )
			{
				Data->Error();
				break;
			}
			if (JobDataList->GetState("GuidePush_Manual") != jbsNone) break;
			if (JobDataList->GetState("AlignPush_Manual") != jbsNone) break;
			if( JobDataList->GetState("VacuumDestroyOn") != jbsNone ) break;


			TimeOut = StrToInt( TimeData->Value["DELAY"]["PreAlign Push After"]["Value"] );
    		Data->SetTimeOut(TimeOut);
    		LogEqp->AddLog("[CMD] Clamp push delay : " + IntToStr(TimeOut) )  ;

			Data->Seq++;
		break;

		case 12 :
			if (Data->CheckTimeOut() == true )
    		{
    			LogEqp->AddLog("[CHECK] Clamp push delay..ok") ;
    			Data->Seq++;
    		}
		break;

		case 13 :
			JobDataList->Start("VacuumOn");
    		Data->Seq++;
		break;

		case 14 :
			if( JobDataList->GetState("VacuumOn") == jbsError )
			{
				Data->Error();
				break;
			}
			if ( JobDataList->GetState("VacuumOn") != jbsNone ) break;

			Data->Seq++;
		break;

		case 15 :
			JobDataList->Start("GuidePull");
    		JobDataList->Start("AlignPull");
    		LogEqp->AddLog("[CMD] Guide / Align clamp pull " )  ;
    		Data->Seq++;
		break;

		case 16 :
			if( JobDataList->GetState("AlignPull") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("GuidePull") == jbsError )
			{
				Data->Error();
				break;
            }
			if (JobDataList->GetState("AlignPull") != jbsNone) break;
			if (JobDataList->GetState("GuidePull") != jbsNone) break;

    		Data->Seq++;
		break;

		case 17 :
			if( CheckClampDown(Code) == false )
			{
				JobDataList->Start("ClampDown");
			}

			LogEqp->AddLog("[CMD] Guide / Align clamp down" )  ;
    		Data->Seq++;
		break;

		case 18 :
			if (JobDataList->GetState("ClampDown") != jbsNone) break;

//			if( CheckGlassCrackDown(Code) == true )
//			{
//				LogEqp->AddLog("[LIFT_UP][INTERLOCK] Glass Crack Check NG");
//			}

			if( Code != "" )
			{
				Data->Alarm(Code);
			}

			Data->Stop();
			LogEqp->AddLog("[END] PreAlign  ----------")  ;
			PreAlignFinished = true;
		break;

	}
}


void _fastcall _AutoStage::ClampUp_Manual(_JobData *Data)
{
	String Code = "";
	int TimeOut = 0;
	String GlassType = JobDataList->Variable["PreAlign_Manual"]["Type"];
	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Clamp up");
			JobDataList->Stop("ClampDown");
			Data->Seq++;
		break;

		case 1 :

			if( HWEngine->IsMovingAll() == true ) break;
			Data->Seq++;
		break;

		case 2 :
			if( CheckClampUp_Manual(Code) == true )
			{
				LogEqp->AddLog("[CHECK] Clamp up skip - already up status");
				Data->Seq = 5;
			}
			else
			{
				Data->Seq++;
			}
		break;

		case 3 :
			// 2016.12.01 DongBin 분판
			if( GlassType == "Full_Glass" )
			{
				HWEngine->OnOff["GUIDE_CLAMP_UP_1"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_DOWN_1"] = ioOff;
				HWEngine->OnOff["GUIDE_CLAMP_UP_2"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_DOWN_2"] = ioOff;

				HWEngine->OnOff["ALIGN_CLAMP_UP_1"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_1"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_3"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_4"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_4"] = ioOff;
			}
			else if( GlassType == "One_HalfGlass" )
			{
            	HWEngine->OnOff["GUIDE_CLAMP_UP_1"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_DOWN_1"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_1"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_1"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_2"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_2"] = ioOff;
			}
			else if( GlassType == "Two_HalfGlass" )
			{
				HWEngine->OnOff["GUIDE_CLAMP_UP_2"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_DOWN_2"] = ioOff;
				HWEngine->OnOff["GUIDE_CLAMP_UP_3"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_DOWN_3"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_3"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_5"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_5"] = ioOff;
			}
			else if( GlassType == "TwoGlass" )
			{
				HWEngine->OnOff["GUIDE_CLAMP_UP_1"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_DOWN_1"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_1"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_1"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_2"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_2"] = ioOff;
				HWEngine->OnOff["GUIDE_CLAMP_UP_2"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_DOWN_2"] = ioOff;
				HWEngine->OnOff["GUIDE_CLAMP_UP_3"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_DOWN_3"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_3"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_3"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_UP_5"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_DOWN_5"] = ioOff;
			}

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Clamp Up/Down"]["Value"] );
    		Data->SetTimeOut(TimeOut);
    		LogEqp->AddLog("[CMD] Clamp up");

			Data->Seq++;
		break;

		case 4 :
    		if (CheckClampUp_Manual(Code) == true)
    		{
    			LogEqp->AddLog("[CHECK] Clamp up..ok ");
    			Data->Seq++;
    		}

    		if (Data->CheckTimeOut() == true )
    		{
    			LogEqp->AddLog("[TIMEOUT] Clamp up");
				Data->Alarm("2002");
    		}
		break;

		case 5 :
			LogEqp->AddLog("[END] Clamp up");
    		Data->Stop();
		break;
	}
}

//------------------------------------------------------------------------------

void _fastcall _AutoStage::GuidePush_Manual(_JobData *Data)
{
	static double PushStamp = 0;

	String Code = "";
	String GlassType = JobDataList->Variable["PreAlign_Manual"]["Type"];
	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Guide clamp push");
			JobDataList->Stop("GuidePull");

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Guide Clamp Push/Pull"]["Value"] );
			Data->SetTimeOut(TimeOut);

    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMovingAll() == true ) return;
    		Data->Seq++;
		break;

		case 2 :
			if( CheckGuidePull(Code) == false )
    		{
    			Data->Seq++;
    		}
    		else
    		{
    			Data->Seq = Data->Seq + 3;
			}
		break;

		case 3 :
			JobDataList->Start("GuidePull");
    		Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("GuidePull") == jbsNone )
    		{
    			Data->Seq++;
    		}
		break;

		case 5 :
			// 2016.12.01 DongBin 분판
			if( GlassType == "Full_Glass" )
			{
				HWEngine->OnOff["GUIDE_CLAMP_PUSH_1"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_PULL_1"] = ioOff;
				HWEngine->OnOff["GUIDE_CLAMP_PUSH_2"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_PULL_2"] = ioOff;
			}
			else if( GlassType == "One_HalfGlass" )
			{
				HWEngine->OnOff["GUIDE_CLAMP_PUSH_1"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_PULL_1"] = ioOff;
			}
			else if( GlassType == "Two_HalfGlass" )
			{
				HWEngine->OnOff["GUIDE_CLAMP_PUSH_2"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_PULL_2"] = ioOff;
				HWEngine->OnOff["GUIDE_CLAMP_PUSH_3"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_PULL_3"] = ioOff;
			}
			else if( GlassType == "TwoGlass" )
			{
				HWEngine->OnOff["GUIDE_CLAMP_PUSH_1"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_PULL_1"] = ioOff;
				HWEngine->OnOff["GUIDE_CLAMP_PUSH_2"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_PULL_2"] = ioOff;
				HWEngine->OnOff["GUIDE_CLAMP_PUSH_3"] = ioOn;
				HWEngine->OnOff["GUIDE_CLAMP_PULL_3"] = ioOff;
			}

			PushStamp = GetCurrentTime();

			LogEqp->AddLog("[CMD] Guide clamp push");
			Data->Seq++;
		break;

		case 6 :
			Data->Seq++;
		break;

		case 7 :
			if( GetCurrentTime() - PushStamp > 500 )
			{
				if( HWEngine->OnOff["GUIDE_PUSH_PULL_PRESURE_CHECK"] == ioOff )
				{
					Data->Alarm("2080");
					break;
				}
			}

			if( CheckGuidePush_Manual(Code) == true )
			{
    			LogEqp->AddLog("[CHECK] Guide clamp push..ok ");
    			LogEqp->AddLog("[END] Guide clamp push");
    			Data->Stop();
				return;
			}

			if( Data->CheckTimeOut() == true )
			{
    			LogEqp->AddLog("[TIMEOUT] Guide clamp push");
				Data->Alarm("2004");
    		}
		break;
	}
}

//------------------------------------------------------------------------------
void _fastcall _AutoStage::AlignPush_Manual(_JobData *Data)
{
	static double PushStamp = 0;
	String GlassType = JobDataList->Variable["PreAlign_Manual"]["Type"];
	String Code = "";

	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Align clamp push");
			JobDataList->Stop("AlignPull");

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Align Clamp Push/Pull"]["Value"] );
			Data->SetTimeOut(TimeOut);

			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMovingAll() == true ) break;
			Data->Seq++;
		break;

		case 2 :
			if( CheckAlignPull(Code) == false )
    		{
				Data->Seq++;
    		}
			else
    		{
    			Data->Seq = Data->Seq + 3;
    		}
		break;

		case 3 :
			JobDataList->Start("AlignPull");
    		Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("AlignPull") == jbsNone )
    		{
    			Data->Seq++;
    		}
		break;

		case 5 :
			// 2016.12.01 DongBin 분판
			if( GlassType == "Full_Glass" )
			{
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_1"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_1"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_3"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_4"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_4"] = ioOff;
			}
			else if( GlassType == "One_HalfGlass" )
			{
            	HWEngine->OnOff["ALIGN_CLAMP_PUSH_1"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_1"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_2"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_2"] = ioOff;
			}
			else if( GlassType == "Two_HalfGlass" )
			{
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_3"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_5"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_5"] = ioOff;
			}
			else if( GlassType == "TwoGlass" )
			{
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_1"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_1"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_2"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_2"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_3"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_3"] = ioOff;
				HWEngine->OnOff["ALIGN_CLAMP_PUSH_5"] = ioOn;
				HWEngine->OnOff["ALIGN_CLAMP_PULL_5"] = ioOff;
			}
			PushStamp = GetCurrentTime();

			LogEqp->AddLog("[CMD] Align clamp push");
			Data->Seq++;
		break;

		case 6 :
			if( GetCurrentTime() - PushStamp > 500 )
			{
				if( HWEngine->OnOff["ALIGN_PUSH_PULL_PRESURE_CHECK"] == ioOff )
				{
					Data->Alarm("2081");
					break;
				}
			}

			if( CheckAlignPush_Manual(Code) == true )
			{
    			LogEqp->AddLog("[CHECK] Align clamp push..ok ");
    			LogEqp->AddLog("[END] Align clamp push");
    			Data->Stop();
				break;
    		}

    		if( Data->CheckTimeOut() == true )
			{
    			LogEqp->AddLog("[TIMEOUT] Align clamp push");
				Data->Alarm("2003");
    		}
		break;
	}
}

bool _AutoStage::CheckClampUp_Manual(String &Code)
{
	Code = "";
    _IOOnOff io1 = ioOff;
	_IOOnOff io2 = ioOff;
	_IOOnOff io3 = ioOff;
	_IOOnOff io4 = ioOff;
	_IOOnOff io5 = ioOff;
	_IOOnOff io6 = ioOff;
	_IOOnOff io7 = ioOff;
	_IOOnOff io8 = ioOff;
	_IOOnOff io9 = ioOff;
	_IOOnOff io10 = ioOff;
	_IOOnOff io11 = ioOff;
	_IOOnOff io12 = ioOff;

	String GlassType = JobDataList->Variable["PreAlign_Manual"]["Type"];
	// 2017.01.13 DongBin
//	if( HWCommon->Simulation == true )
//	{
//		io1 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"];
//		if( io1 == ioOff )	return false;
//		return true;
//    }

	if( GlassType == "Full_Glass" )
	{
		io1 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"];
		io2 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"];
		io3 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"];
		io4 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"];

		io5 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"];
		io6 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"];
		io7 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_7"];
		io8 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_8"];
		if( io1 == ioOff || io2 == ioOff || io3 == ioOff || io4 == ioOff
		||	io5 == ioOff ||	io6 == ioOff ||	io7 == ioOff ||	io8 == ioOff )
		{
			Code = 2007;
			return false;
		}
	}
	else if( GlassType == "One_HalfGlass" )
	{
		io1 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"];
		io2 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"];
		io3 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"];

		io4 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"];
		io5 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_5"];
		io6 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_6"];
		if( io1 == ioOff || io2 == ioOff || io3 == ioOff
		||	io4 == ioOff || io5 == ioOff || io6 == ioOff )
		{
			Code = 2007;
			return false;
		}
	}
	else if( GlassType == "Two_HalfGlass" )
	{
		io1 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"];
		io2 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_5"];
		io3 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_6"];

		io4 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_1"];
		io5 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_2"];
		io6 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"];

		if( io1 == ioOff || io2 == ioOff || io3 == ioOff
		||  io4 == ioOff || io5 == ioOff || io6 == ioOff	)
		{
			Code = 2007;
			return false;
		}
	}
	else if( GlassType == "TwoGlass" )
	{
		io1 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_1"];
		io2 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_2"];
		io3 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_3"];
		io4 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_4"];
		io5 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_5"];
		io6 = HWEngine->OnOff["GUIDE_CLAMP_UP_CHECK_6"];
		io7 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_1"];
		io8 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_2"];
		io9 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_3"];
		io10 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_4"];
		io11 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_5"];
		io12 = HWEngine->OnOff["ALIGN_CLAMP_UP_CHECK_6"];
		if( io1 == ioOff || io2 == ioOff || io3 == ioOff || io4 == ioOff ||	io5 == ioOff
		||  io6 == ioOff ||	io7 == ioOff || io8 == ioOff ||	io9 == ioOff ||	io10 == ioOff
		||  io11 == ioOff || io12 == ioOff	)
		{
			Code = 2007;
			return false;
		}
	}
	return true;
}


bool _AutoStage::CheckGuidePush_Manual(String &Code)
{
	Code = "";
	String GlassType = JobDataList->Variable["PreAlign_Manual"]["Type"];
	_IOOnOff io1 = ioOff;
	_IOOnOff io2 = ioOff;
	_IOOnOff io3 = ioOff;
	_IOOnOff io4 = ioOff;
	_IOOnOff io5 = ioOff;
	_IOOnOff io6 = ioOff;

	// 2017.01.13 DongBin
//	if( HWCommon->Simulation == true )
//	{
//		io1 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"];
//		if( io1 == ioOff )	return false;
//		return true;
//    }

	if( GlassType == "Full_Glass" )
	{
		io1 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"];
		io2 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"];
		io3 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"];
		io4 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"];

		if( io1 == ioOff || io2 == ioOff || io3 == ioOff || io4 == ioOff)
		{
			ClampLog = "Guide Clamp Error : " "Guide Push Check : " + IntToStr(io1) + IntToStr(io2) + IntToStr(io3)
					   + IntToStr(io4);
			Code = "2005";
			return false;
		}
	}
	else if( GlassType == "One_HalfGlass" )
	{
		io1 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"];
		io2 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"];
		io3 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"];
		if( io1 == ioOff || io2 == ioOff || io3 == ioOff )
		{
			ClampLog = "Guide Clamp Error : " "Guide Push Check : " + IntToStr(io1) + IntToStr(io2) + IntToStr(io3);
			Code = "2005";
			return false;
		}
	}
	else if( GlassType == "Two_HalfGlass" )
	{
		io1 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"];
		io2 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_5"];
		io3 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_6"];
		if( io1 == ioOff || io2 == ioOff || io3 == ioOff )
		{
			ClampLog = "Guide Clamp Error : " "Guide Push Check : " + IntToStr(io1) + IntToStr(io2) + IntToStr(io3);
			Code = "2005";
			return false;
		}
	}
	else if( GlassType == "TwoGlass" )
	{
		io1 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_1"];
		io2 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_2"];
		io3 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_3"];
		io4 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_4"];
		io5 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_5"];
		io6 = HWEngine->OnOff["GUIDE_CLAMP_PUSH_CHECK_6"];

		if( io1 == ioOff || io2 == ioOff || io3 == ioOff
		 || io4 == ioOff || io5 == ioOff || io6 == ioOff)
		{
			ClampLog = "Guide Clamp Error : " "Guide Push Check : " + IntToStr(io1) + IntToStr(io2) + IntToStr(io3)
			           + IntToStr(io4) + IntToStr(io5) + IntToStr(io6);
			Code = "2005";
			return false;
		}
	}
	return true;

}

bool _AutoStage::CheckAlignPush_Manual(String &Code)
{
	Code = "";
	String GlassType = JobDataList->Variable["PreAlign_Manual"]["Type"];
	_IOOnOff io1 = ioOff;
	_IOOnOff io2 = ioOff;
	_IOOnOff io3 = ioOff;
	_IOOnOff io4 = ioOff;
	_IOOnOff io5 = ioOff;
	_IOOnOff io6 = ioOff;
	_IOOnOff io7 = ioOff;
	_IOOnOff io8 = ioOff;

	// 2017.01.13 DongBin
//	if( HWCommon->Simulation == true )
//	{
//		io1 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_1"];
//		if( io1 == ioOff )	return false;
//		return true;
//	}

	if( GlassType == "Full_Glass" )
	{
		io1 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"];
		io2 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"];
		io3 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_7"];
		io4 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_8"];

		if( io1 == ioOff || io2 == ioOff || io3 == ioOff || io3 == ioOff )
		{
			Code = "2009";
			return false;
		}
	}
	else if( GlassType == "One_HalfGlass" )
	{
		io1 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"];
		io2 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_5"];
		io3 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_6"];
		if( io1 == ioOff || io2 == ioOff || io3 == ioOff )
		{
			Code = "2009";
			return false;
		}
	}
	else if( GlassType == "Two_HalfGlass" )
	{
		io1 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_1"];
		io2 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_2"];
		io3 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"];
		if( io1 == ioOff || io2 == ioOff || io1 == ioOff )
		{
			Code = "2009";
			return false;
		}
	}
	else if( GlassType == "TwoGlass" )
	{
		io1 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_1"];
		io2 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_2"];
		io3 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_3"];
		io4 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_4"];
		io5 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_5"];
		io6 = HWEngine->OnOff["ALIGN_CLAMP_PUSH_CHECK_6"];
		if( io1 == ioOff || io2 == ioOff || io1 == ioOff
		 || io4 == ioOff || io5 == ioOff || io6 == ioOff )
		{
			Code = "2009";
			return false;
		}
	}
	return true;
}

// Shinsw 2024.09.05 : CST Type 기준으로 Clamp Down
void _fastcall _AutoStage::ClampDown_Half(_JobData *Data)
{
	String Code = "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Clamp Down EPM");

			Data->Seq++;
		break;

		case 1 :
				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_UP_1_2"] ) 	HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_1_2"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_1_2"] 	 = ioOff;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_UP_3_4"] )	HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_3_4"] 	 = ioOff;

				if(HWEngine->IOExist["GUIDE_HALF_CLAMP_DOWN_1_2"] )	HWEngine->OnOff["GUIDE_HALF_CLAMP_DOWN_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_1_2"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_1_2"] = ioOn;
				if(HWEngine->IOExist["ALIGN_HALF_CLAMP_DOWN_3_4"])	HWEngine->OnOff["ALIGN_HALF_CLAMP_DOWN_3_4"] = ioOn;

			Data->SetDelay(1000);
			Data->Seq++;
		break;

		case 2 :
			if (Data->CheckDelay() == false) break;

			if( HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_1"] == ioOn )
			{
				Code = "2468";
			}
			if( HWEngine->OnOff["GUIDE_HALF_CLAMP_UP_CHECK_2"] == ioOn )
			{
				Code = "2469";
			}
			if( HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_1"] == ioOn )
			{
				Code = "2474";
			}
			if( HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_2"] == ioOn )
			{
				Code = "2475";
			}
			if( HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_3"] == ioOn )
			{
				Code = "2476";
			}
			if( HWEngine->OnOff["ALIGN_HALF_CLAMP_UP_CHECK_4"] == ioOn )
			{
				Code = "2477";
			}

			if( Code != "" )
			{
				LogEqp->AddLog("[Alarm] Clamp Down EPM fail.");
				Data->Alarm(Code);
			}
			else
			{
				Data->Seq++;
				break;
			}

		case 3 :
			LogEqp->AddLog("[END] Clamp Down EPM");

			Data->Stop();
		break;
	}
}

void _fastcall _AutoStage::ClampStateCheck()
{
	int i = 0;
	int max_count = 4;
	int max_HalfGuide = 2;
	int max_HalfAlign = 4;

	String sIoName = "";
	bool bIoCheck = false;
	AnsiString LogMsg = "";

	for( i = 0; i < max_count; i++ )
	{
		sIoName = "GUIDE_CLAMP_UP_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "GUIDE_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "GUIDE_CLAMP_PUSH_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "GUIDE_CLAMP_PULL_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF");

		LogEqp->AddLog(LogMsg);

		sIoName = "ALIGN_CLAMP_UP_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "ALIGN_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "ALIGN_CLAMP_PUSH_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "ALIGN_CLAMP_PULL_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF");

		LogEqp->AddLog(LogMsg);
	}

	for( i = 0; i < max_HalfGuide; i++ )
	{
		sIoName = "GUIDE_HALF_CLAMP_UP_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "GUIDE_HALF_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "GUIDE_HALF_CLAMP_PUSH_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "GUIDE_HALF_CLAMP_PULL_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF");

		LogEqp->AddLog(LogMsg);
	}

	for( i = 0; i < max_HalfAlign; i++ )
	{
		sIoName = "ALIGN_HALF_CLAMP_UP_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "ALIGN_HALF_CLAMP_DOWN_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "ALIGN_HALF_CLAMP_PUSH_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF") + ", ";

		sIoName = "ALIGN_HALF_CLAMP_PULL_CHECK_" + IntToStr(i + 1);
		bIoCheck = HWEngine->OnOff[sIoName];
		LogMsg = LogMsg + sIoName + " : " + (bIoCheck ? "ON" : "OFF");

		LogEqp->AddLog(LogMsg);
	}
}
