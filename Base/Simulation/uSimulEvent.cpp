//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

// Kevin Simulation Mode
#include "uSimulEvent.h"

#include "uHWEngineObject.h"
#include "uHWCommon.h"
#include "uDMCIMComm.h"

#include "uXMLPosData.h"

#pragma package(smart_init)

class TthrSimulEvent : TThread
{
private:
	void __fastcall Execute()
	{
		while(Terminated == false)
		{
			if( SimulEvent != NULL )
			{
//				Synchronize(&SimulEvent->EventCheck);
			}
			::SleepEx(100, false);
		}
	}
public:
	__fastcall TthrSimulEvent(bool CreateSuspended)
	{
		CoInitialize(NULL);
	}
	__fastcall ~TthrSimulEvent()
	{
		Terminate();
		CoUninitialize();
	}
};
TthrSimulEvent* thrSimulEvent;

//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
__fastcall TCylinderSensor::TCylinderSensor(String sName, int iDelay, String sOnSolName, String sOffSolName)
{
	CylinderSeneorName = sName;
	Delay = iDelay;
	OnSolName = sOnSolName;
	OffSolName = sOffSolName;
	ChangeFlag = false;

	tmTimeStamp = GetCurrentTime();
}
//---------------------------------------------------------------------------

__fastcall TCylinderSensor::~TCylinderSensor()
{

}
//---------------------------------------------------------------------------

void __fastcall TCylinderSensor::CylinderSensorEvent()
{
	if( true != HWEngine->IOExist[CylinderSeneorName]	)	return;
	if( true != HWEngine->IOExist[OnSolName] 			)	return;
	if( true != HWEngine->IOExist[OffSolName] 			)	return;

	_IOOnOff io1 = HWEngine->OnOff[CylinderSeneorName];

	_IOOnOff io2 = HWEngine->OnOff[OnSolName];
	_IOOnOff io3 = HWEngine->OnOff[OffSolName];

	if( io2 == ioOn && io3 == ioOff )
	{
		if( io1 == ioOff && ChangeFlag == false )
		{
			tmTimeStamp = GetCurrentTime();
			ChangeFlag = true;

			// Kevin 2014.11.21 : Fast Simulation
			if( HWCommon->FastSimulation ){
				HWEngine->OnOff[CylinderSeneorName] = ioOn;
            }
		}
	}
	else
	{
		ChangeFlag = false;
		if( io2 == ioOff && io3 == ioOn )
		{
			if( io1 == ioOn ){
				HWEngine->OnOff[CylinderSeneorName] = ioOff;
            }
		}
	}

	if( ChangeFlag == true && GetCurrentTime() - tmTimeStamp > Delay )
	{
		HWEngine->OnOff[CylinderSeneorName] = ioOn;
		ChangeFlag = false;
	}
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

TSimulEvent* SimulEvent;

__fastcall TSimulEvent::TSimulEvent()
{
	CylSensorList = new TThreadList;
	InitCylSensorList();

	JobDataList->Add("EventCheck", jbl0, &EventCheck);
	JobDataList->Start("EventCheck");

//	thrSimulEvent = new TthrSimulEvent(false);

	// Add Cylinder Sensor
	//            Sensor Name               , Delay, On Sol Name        , Off Sol Name
	AddCylSensor("SHUTTER_OPEN_CHECK"       , 2000 , "SHUTTER_OPEN"     , "SHUTTER_CLOSE"    );
	AddCylSensor("SHUTTER_CLOSE_CHECK"      , 2000 , "SHUTTER_CLOSE"    , "SHUTTER_OPEN"     );

	AddCylSensor("STAGE_LOADING_CHECK"      , 4000 , "STAGE_PUSH_ON"    , "STAGE_PULL_ON"    );
	AddCylSensor("STAGE_WORK_CHECK"         , 4000 , "STAGE_PULL_ON"    , "STAGE_PUSH_ON"    );

//	AddCylSensor("GUIDE_CLAMP_UP_CHECK_1"     , 500  , "GUIDE_CLAMP_UP"   , "GUIDE_CLAMP_DOWN" );
//	AddCylSensor("GUIDE_CLAMP_DOWN_CHECK_1"   , 500  , "GUIDE_CLAMP_DOWN" , "GUIDE_CLAMP_UP"   );
//	AddCylSensor("GUIDE_CLAMP_PUSH_CHECK_1"   , 1000 , "GUIDE_CLAMP_PUSH" , "GUIDE_CLAMP_PULL" );
//	AddCylSensor("GUIDE_CLAMP_PULL_CHECK_1"   , 500  , "GUIDE_CLAMP_PULL" , "GUIDE_CLAMP_PUSH" );
//	AddCylSensor("GUIDE_CLAMP_UP_CHECK_2"     , 500  , "GUIDE_CLAMP_UP"   , "GUIDE_CLAMP_DOWN" );
//	AddCylSensor("GUIDE_CLAMP_DOWN_CHECK_2"   , 500  , "GUIDE_CLAMP_DOWN" , "GUIDE_CLAMP_UP"   );
//	AddCylSensor("GUIDE_CLAMP_PUSH_CHECK_2"   , 1000 , "GUIDE_CLAMP_PUSH" , "GUIDE_CLAMP_PULL" );
//	AddCylSensor("GUIDE_CLAMP_PULL_CHECK_2"   , 500  , "GUIDE_CLAMP_PULL" , "GUIDE_CLAMP_PUSH" );
//	AddCylSensor("GUIDE_CLAMP_UP_CHECK_3"     , 500  , "GUIDE_CLAMP_UP"   , "GUIDE_CLAMP_DOWN" );
//	AddCylSensor("GUIDE_CLAMP_DOWN_CHECK_3"   , 500  , "GUIDE_CLAMP_DOWN" , "GUIDE_CLAMP_UP"   );
//	AddCylSensor("GUIDE_CLAMP_PUSH_CHECK_3"   , 1000 , "GUIDE_CLAMP_PUSH" , "GUIDE_CLAMP_PULL" );
//	AddCylSensor("GUIDE_CLAMP_PULL_CHECK_3"   , 500  , "GUIDE_CLAMP_PULL" , "GUIDE_CLAMP_PUSH" );
//	AddCylSensor("GUIDE_CLAMP_UP_CHECK_4"     , 500  , "GUIDE_CLAMP_UP"   , "GUIDE_CLAMP_DOWN" );
//	AddCylSensor("GUIDE_CLAMP_DOWN_CHECK_4"   , 500  , "GUIDE_CLAMP_DOWN" , "GUIDE_CLAMP_UP"   );
//	AddCylSensor("GUIDE_CLAMP_PUSH_CHECK_4"   , 1000 , "GUIDE_CLAMP_PUSH" , "GUIDE_CLAMP_PULL" );
//	AddCylSensor("GUIDE_CLAMP_PULL_CHECK_4"   , 500  , "GUIDE_CLAMP_PULL" , "GUIDE_CLAMP_PUSH" );
//	AddCylSensor("GUIDE_PUSH_PRESURE_CHECK" , 200  , "GUIDE_CLAMP_PUSH" , "GUIDE_CLAMP_PULL" );
//
//	AddCylSensor("ALIGN_CLAMP_UP_CHECK_1"     , 500  , "ALIGN_CLAMP_UP"   , "ALIGN_CLAMP_DOWN" );
//	AddCylSensor("ALIGN_CLAMP_DOWN_CHECK_1"   , 500  , "ALIGN_CLAMP_DOWN" , "ALIGN_CLAMP_UP"   );
//	AddCylSensor("ALIGN_CLAMP_PUSH_CHECK_1"   , 1000 , "ALIGN_CLAMP_PUSH" , "ALIGN_CLAMP_PULL" );
//	AddCylSensor("ALIGN_CLAMP_PULL_CHECK_1"   , 500  , "ALIGN_CLAMP_PULL" , "ALIGN_CLAMP_PUSH" );
//	AddCylSensor("ALIGN_CLAMP_UP_CHECK_2"     , 500  , "ALIGN_CLAMP_UP"   , "ALIGN_CLAMP_DOWN" );
//	AddCylSensor("ALIGN_CLAMP_DOWN_CHECK_2"   , 500  , "ALIGN_CLAMP_DOWN" , "ALIGN_CLAMP_UP"   );
//	AddCylSensor("ALIGN_CLAMP_PUSH_CHECK_2"   , 1000 , "ALIGN_CLAMP_PUSH" , "ALIGN_CLAMP_PULL" );
//	AddCylSensor("ALIGN_CLAMP_PULL_CHECK_2"   , 500  , "ALIGN_CLAMP_PULL" , "ALIGN_CLAMP_PUSH" );
//	AddCylSensor("ALIGN_CLAMP_UP_CHECK_3"     , 500  , "ALIGN_CLAMP_UP"   , "ALIGN_CLAMP_DOWN" );
//	AddCylSensor("ALIGN_CLAMP_DOWN_CHECK_3"   , 500  , "ALIGN_CLAMP_DOWN" , "ALIGN_CLAMP_UP"   );
//	AddCylSensor("ALIGN_CLAMP_PUSH_CHECK_3"   , 1000 , "ALIGN_CLAMP_PUSH" , "ALIGN_CLAMP_PULL" );
//	AddCylSensor("ALIGN_CLAMP_PULL_CHECK_3"   , 500  , "ALIGN_CLAMP_PULL" , "ALIGN_CLAMP_PUSH" );
//	AddCylSensor("ALIGN_CLAMP_UP_CHECK_4"     , 500  , "ALIGN_CLAMP_UP"   , "ALIGN_CLAMP_DOWN" );
//	AddCylSensor("ALIGN_CLAMP_DOWN_CHECK_4"   , 500  , "ALIGN_CLAMP_DOWN" , "ALIGN_CLAMP_UP"   );
//	AddCylSensor("ALIGN_CLAMP_PUSH_CHECK_4"   , 1000 , "ALIGN_CLAMP_PUSH" , "ALIGN_CLAMP_PULL" );
//	AddCylSensor("ALIGN_CLAMP_PULL_CHECK_4"   , 500  , "ALIGN_CLAMP_PULL" , "ALIGN_CLAMP_PUSH" );

//	AddCylSensor("ALIGN_PUSH_PRESURE_CHECK" , 200  , "ALIGN_CLAMP_PUSH" , "ALIGN_CLAMP_PULL" );
}
//---------------------------------------------------------------------------

__fastcall TSimulEvent::~TSimulEvent()
{
	if( thrSimulEvent )delete thrSimulEvent;

	InitCylSensorList();
	delete CylSensorList;
}
//---------------------------------------------------------------------------

void TSimulEvent::InitCylSensorList()
{
	TList* List = CylSensorList->LockList();
	try
	{
		for( int i = 0; i < List->Count; i++ )
		{
			TCylinderSensor* tmp = NULL;
			tmp = (TCylinderSensor*) List->Items[i];
			if( tmp ) delete tmp;
		}
		List->Clear();
	}
	__finally
	{
		CylSensorList->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TSimulEvent::AddCylSensor(String sCylSensorName, int iDelay, String sOnSolName, String sOffSolName)
{
	TList* List = CylSensorList->LockList();

	try
	{
		TCylinderSensor* tmp = new TCylinderSensor(sCylSensorName, iDelay, sOnSolName, sOffSolName);

		List->Add(tmp);
	}
	__finally
	{
		CylSensorList->UnlockList();
	}
}
//---------------------------------------------------------------------------

//void __fastcall TSimulEvent::EventCheck()
void __fastcall TSimulEvent::EventCheck(_JobData* Data)
{
	if( HWCommon->Simulation == false ) return;

	SensorEvent_HeadSafty();
	SensorEvent_StageAngle();
	SensorEvent_AutoMode();
	SensorEvent_RearGantry();
	SensorEvent_Lift();

	CylinderEvent();
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::CylinderEvent()
{
	TList* List = CylSensorList->LockList();
	try
	{
		_IOOnOff io1, io2, io3;

		for( int i = 0; i < List->Count; i++ )
		{
			TCylinderSensor* tmp = (TCylinderSensor*) List->Items[i];
			tmp->CylinderSensorEvent();
		}
	}
	__finally
	{
		CylSensorList->UnlockList();
	}
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SensorEvent_HeadSafty()
{
	float tmpPos = 0.0;
//	float tmpPos2 = 0.0;

	// Front Left
	tmpPos = StrToFloatDef(PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Front", "Left"),0) + 100;
	if( HWEngine->ReadLP["FRONT_LEFT_HEAD"] > tmpPos )
	{
		HWEngine->OnOff["FL_HEAD_SAFETY_POS"] = ioOff;
	}
	else
	{
		HWEngine->OnOff["FL_HEAD_SAFETY_POS"] = ioOn;
	}

	// Front Right
	tmpPos = StrToFloatDef(PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Front", "Right"),0) - 100;
	if( HWEngine->ReadLP["FRONT_RIGHT_HEAD"] < tmpPos )
	{
		HWEngine->OnOff["FR_HEAD_SAFETY_POS"] = ioOff;
	}
	else
	{
		HWEngine->OnOff["FR_HEAD_SAFETY_POS"] = ioOn;
	}

	// Rear Left
	tmpPos = StrToFloatDef(PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Rear", "Left"),0) + 100;
	if( HWEngine->ReadLP["REAR_LEFT_HEAD"] > tmpPos )
	{
		HWEngine->OnOff["RL_HEAD_SAFETY_POS"] = ioOff;
	}
	else
	{
		HWEngine->OnOff["RL_HEAD_SAFETY_POS"] = ioOn;
	}

	// Rear Right
	tmpPos = StrToFloatDef(PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Rear", "Right"),0) - 100;
	if( HWEngine->ReadLP["REAR_RIGHT_HEAD"] < tmpPos )
	{
		HWEngine->OnOff["RR_HEAD_SAFETY_POS"] = ioOff;
	}
	else
	{
		HWEngine->OnOff["RR_HEAD_SAFETY_POS"] = ioOn;
	}
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SensorEvent_StageAngle()
{
	float NowPos = HWEngine->ReadEP["STAGE_INDEX"];

	float Pos0   = StrToFloatDef(PosData->Value["STAGE_POS"]["Angle 0"]["Value"],0);
	float Pos90  = StrToFloatDef(PosData->Value["STAGE_POS"]["Angle 90"]["Value"],0);
	float Pos180 = StrToFloatDef(PosData->Value["STAGE_POS"]["Angle 180"]["Value"],0);
	float Pos270 = StrToFloatDef(PosData->Value["STAGE_POS"]["Angle 270"]["Value"],0);
	float PosLU  = StrToFloatDef(PosData->Value["STAGE_POS"]["Angle Loading/Unloading"]["Value"],0);

	if( fabs(NowPos - Pos0) < 1 )
	{
		HWEngine->OnOff["STAGE_ANGLE_0"] = ioOn;
		HWEngine->OnOff["STAGE_ANGLE_90"] = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_180"] = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_270"] = ioOff;
	}
	else if( fabs(NowPos - Pos90) < 1 )
	{
		HWEngine->OnOff["STAGE_ANGLE_0"]   = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_90"]  = ioOn;
		HWEngine->OnOff["STAGE_ANGLE_180"] = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_270"] = ioOff;
	}
	else if( fabs(NowPos - Pos180) < 1 )
	{
		HWEngine->OnOff["STAGE_ANGLE_0"]   = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_90"]  = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_180"] = ioOn;
		HWEngine->OnOff["STAGE_ANGLE_270"] = ioOff;
	}
	else if( fabs(NowPos - Pos270) < 1 )
	{
		HWEngine->OnOff["STAGE_ANGLE_0"]   = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_90"]  = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_180"] = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_270"] = ioOn;
	}
	else if( fabs(NowPos - PosLU) < 1 )
	{
		HWEngine->OnOff["STAGE_ANGLE_0"]   = ioOn;
		HWEngine->OnOff["STAGE_ANGLE_90"]  = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_180"] = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_270"] = ioOff;
	}
	else
	{
		HWEngine->OnOff["STAGE_ANGLE_0"]   = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_90"]  = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_180"] = ioOff;
		HWEngine->OnOff["STAGE_ANGLE_270"] = ioOff;
	}
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SensorEvent_AutoMode()
{
	if( HWEngine->OnOff["AUTO_MODE"] != ioOn ) return;

	// Emergency
	if( HWEngine->OnOff["EMO_LEFT_LEFT"] 	== ioOn ||
		HWEngine->OnOff["EMO_FRONT_LEFT"] 	== ioOn ||
		HWEngine->OnOff["EMO_RIGHT_RIGHT"] 	== ioOn ||
		HWEngine->OnOff["EMO_OP_TABLE"] == ioOn    )
	{
		SetIO("GN_EMG"			, ioOff);
		SetIO("DOOR_INTERLOCK"	, ioOff);
	}

	// Door Interlock
//	if( HWEngine->OnOff["FL_DOOR"] 		  == ioOn ||
//		HWEngine->OnOff["FR_DOOR"] 		  == ioOn ||
//		HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn    )
//	{
//		if( HWEngine->OnOff["DOOR_INTERLOCK"] != ioOff )
//		{
//			HWEngine->OnOff["DOOR_INTERLOCK"] = ioOff;
//		}
//	}
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SensorEvent_Lift()
{
	float liftpos_up = StrToFloatDef(PosData->GetPosData("LIFT_POS","Up","Value"),0);
	float liftpos_1 = HWEngine->ReadLP["LIFT_1"];
	float liftpos_2 = HWEngine->ReadLP["LIFT_2"];

	if( liftpos_up - 10 <= liftpos_1 && liftpos_up - 10 <= liftpos_2 )
	{
		HWEngine->OnOff["LIFT_UP_CHECK"] = ioOn;
		HWEngine->OnOff["LIFT_DOWN_CHECK"] = ioOff;
	}
	else if( 10 >= liftpos_1 && 10 >= liftpos_2 )
	{
		HWEngine->OnOff["LIFT_UP_CHECK"] = ioOff;
		HWEngine->OnOff["LIFT_DOWN_CHECK"] = ioOn;
	}
	else
	{
		HWEngine->OnOff["LIFT_UP_CHECK"] = ioOff;
		HWEngine->OnOff["LIFT_DOWN_CHECK"] = ioOff;
    }
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SensorEvent_RearGantry()
{
	float rgpos		 = HWEngine->ReadLP["REAR_GANTRY"];

	float rgAvoidPos = PosData->GetPosData("LINEAR_AVOID2", "Rear",  "Gantry");

	bool ret4;

	if( rgpos > rgAvoidPos - 10000 && rgpos < rgAvoidPos + 10000 )
	{
		ret4 = true;
	}
	else
	{
		ret4 = false;
	}

	if( ret4 == false )
	{
		SetIO("LEFT_GANTRY_CHECK"	, ioOff);
		SetIO("RIGHT_GANTRY_CHECK"	, ioOff);
	}
	else
	{
		SetIO("LEFT_GANTRY_CHECK"	, ioOn);
		SetIO("RIGHT_GANTRY_CHECK"	, ioOn);
	}
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SetPowerSaftyIOOn()
{
	if( !HWCommon->Simulation ) return;

	SetIO("GN_EMG"				, ioOn);
	SetIO("AUTO_MODE"			, ioOn);
	SetIO("DOOR_INTERLOCK"		, ioOn);
	SetIO("FL_DOOR"				, ioOff);
	SetIO("FR_DOOR"				, ioOff);
	SetIO("DOOR_LOCK_FREE"		, ioOff);
	SetIO("ODT_SIGNAL"			, ioOn);
	SetIO("DCP_DC24V"			, ioOn);
	SetIO("INDEX_ALARM"			, ioOn);
	SetIO("TEMP_ALARM"			, ioOn);
	SetIO("SMPS12_CHECK" 		, ioOn);
	SetIO("INSIDE_KEY_SWITCH"  	, ioOn);

	SetIO("GPS_CIRCUIT_BREAKER_TRIP" 		, ioOn);
	SetIO("UPS_CIRCUIT_BREAKER_TRIP" 		, ioOn);

	SetIO("EMO_LEFT_LEFT"		, ioOff);
	SetIO("EMO_LEFT_RIGHT"		, ioOff);
	SetIO("EMO_LEFT_RIGHT"		, ioOff);
	SetIO("EMO_FRONT_RIGHT"		, ioOff);
	SetIO("EMO_RIGHT_LEFT"		, ioOff);
	SetIO("EMO_RIGHT_RIGHT"		, ioOff);
	SetIO("EMO_OP_TABLE"		, ioOff);

	SetIO("CDA1_LIMIT"			, ioOn);
	SetIO("CDA2_LIMIT"			, ioOn);
	SetIO("VAC1_LIMIT"			, ioOn);
	SetIO("VAC2_LIMIT"			, ioOn);
	SetIO("VAC3_LIMIT"			, ioOn);
	SetIO("VAC4_LIMIT"			, ioOn);
	SetIO("VIS_SAFE"			, ioOn);

	SetIO("ROBOT_ARM_LEFT_CHECK" , ioOn);
	SetIO("ROBOT_ARM_RIGHT_CHECK" , ioOn);

//	SetIO("IONIZER_AIR_FLOW_CHECK_1"	, ioOn);
//	SetIO("IONIZER_AIR_FLOW_CHECK_2"	, ioOn);
//	SetIO("IONIZER_AIR_FLOW_CHECK_3"	, ioOn);
//	SetIO("IONIZER_AIR_FLOW_CHECK_4"	, ioOn);

//	SetIO("ION_CONDITION_1"		, ioOff);
//	SetIO("ION_CONDITION_2"		, ioOff);
//	SetIO("ION_CONDITION_3"		, ioOff);
//	SetIO("ION_CONDITION_4"		, ioOff);

//	SetIO("ION_LEVEL_1"			, ioOff);
//	SetIO("ION_LEVEL_2"			, ioOff);
//	SetIO("ION_LEVEL_3"			, ioOff);
//	SetIO("ION_LEVEL_4"			, ioOff);

//	SetIO("IONIZER_ALARM_1"		, ioOff);
//	SetIO("IONIZER_ALARM_2"		, ioOff);
//	SetIO("IONIZER_ALARM_3"		, ioOff);
//	SetIO("IONIZER_ALARM_4"		, ioOff);

//	SetIO("BOX_EMS_1"			, ioOn);
//	SetIO("BOX_EMS_2"			, ioOn);

//	SetIO("SMOKE_SENSOR_IO"		, ioOn);
//	SetIO("TEMP_SENSOR_IO"		, ioOn);
//	SetIO("SMOKE_SENSOR_PC"		, ioOn);
//	SetIO("TEMP_SENSOR_PC"		, ioOn);
//	SetIO("SMOKE_SENSOR_DRV"	, ioOn);
//	SetIO("TEMP_SENSOR_DRV"		, ioOn);

//	SetIO("SMPS12_CHECK"		, ioOn);
//	SetIO("SMPS3_CHECK"			, ioOn);
//	SetIO("SMPS4_CHECK"			, ioOn);
//	SetIO("SMPS5_CHECK"			, ioOn);

//	SetIO("BOX_TEMP"			, ioOn);
//	SetIO("BOX_SMOKE"			, ioOn);

//	SetIO("DOOR_BOTTOM_LC_L"	, ioOn);
//	SetIO("DOOR_BOTTOM_LC_R"	, ioOn);
//	SetIO("DOOR_BOTTOM_LL"		, ioOn);

//	SetIO("ESD_POWER_CHECK"		, ioOn);

}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SetPowerSaftyIOOff()
{
	if( HWCommon->Simulation == false ) return;

//	SetIO("GN_EMG"				, ioOff);
//	SetIO("AUTO_MODE"			, ioOff);
//	SetIO("DOOR_INTERLOCK"		, ioOff);
//
//	SetIO("FL_DOOR"				, ioOn);
//	SetIO("FR_DOOR"				, ioOn);
//	SetIO("DOOR_LOCK_FREE"		, ioOn);
//
//	SetIO("ODT_SIGNAL"			, ioOff);
//	SetIO("DCP_DC24V"			, ioOff);
//
//	SetIO("INDEX_ALARM"			, ioOff);
//	SetIO("TEMP_ALARM"			, ioOff);

	SetIO("EMO_LEFT_LEFT"		, ioOff);
	SetIO("EMO_FRONT_LEFT"		, ioOff);
	SetIO("EMO_RIGHT_RIGHT"		, ioOff);
	SetIO("EMO_OP_TABLE"		, ioOff);

	SetIO("CDA1_LIMIT"			, ioOff);
	SetIO("CDA2_LIMIT"			, ioOff);
	SetIO("VAC1_LIMIT"			, ioOff);
	SetIO("VIS_SAFE"			, ioOff);

	SetIO("IONIZER_AIR_FLOW_CHECK_1"	, ioOff);
	SetIO("IONIZER_AIR_FLOW_CHECK_2"	, ioOff);
	SetIO("IONIZER_AIR_FLOW_CHECK_3"	, ioOff);
	SetIO("IONIZER_AIR_FLOW_CHECK_4"	, ioOff);

	SetIO("ION_CONDITION_1"		, ioOff);
	SetIO("ION_CONDITION_2"		, ioOff);
	SetIO("ION_CONDITION_3"		, ioOff);
	SetIO("ION_CONDITION_4"		, ioOff);

	SetIO("ION_LEVEL_1"			, ioOff);
	SetIO("ION_LEVEL_2"			, ioOff);
	SetIO("ION_LEVEL_3"			, ioOff);
	SetIO("ION_LEVEL_4"			, ioOff);

	SetIO("IONIZER_ALARM_1"		, ioOff);
	SetIO("IONIZER_ALARM_2"		, ioOff);
	SetIO("IONIZER_ALARM_3"		, ioOff);
	SetIO("IONIZER_ALARM_4"		, ioOff);
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SetLoaderSaftyIOOn()
{
	SetIO("LOADER_EMO1"			, ioOn);
	SetIO("LOADER_EMO2"			, ioOn);	// 180307 - add by james

//	HWEngine->OnOff["LOADER_IN_ALIVE"]         = ioOn;
//	HWEngine->OnOff["LOADER_IN_NET_READY"]     = ioOn;
//WEngine->OnOff["LOADER_IN_EMG"] = ioOn;
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SetLoaderSaftyIOOff()
{
	SetIO("LOADER_EMO1"			, ioOff);
	SetIO("LOADER_EMO2"			, ioOff);	// 180307 - add by james

//	HWEngine->OnOff["LOADER_IN_ALIVE"]         = ioOff;
//	HWEngine->OnOff["LOADER_IN_NET_READY"]     = ioOff;
//WEngine->OnOff["LOADER_IN_EMG"] = ioOff;
}
//---------------------------------------------------------------------------

void __fastcall TSimulEvent::SetIO(String sIOName, bool bSet)
{
	if(HWEngine->IOExist[sIOName])
	{
		HWEngine->OnOff[sIOName] = bSet;
	}
}
//---------------------------------------------------------------------------

