//---------------------------------------------------------------------------

#pragma hdrstop

#include "clsEMSInterlock.h"

#include <stdio.h>
#include "uHWCommon.h"
#include "uLogCommon.h"
#include "uXMLAlarmDataList.h"
#include "uXMLTimeData.h"
#include "uFrmAlarm_CSOT.h"
#include "uJobDataList.h"
#include "uAutoLinear.h"
#include "uAutoInitial.h"
#include "uFrmPM_KR.h"
#include "ufrmMain.h"
#include "uXMLEtcData.h"
#include "uFrmFM_Keymsg.h"
#include "uHCComm.h"
#include "uFrmBoxTemp.h"
#include "dm_MCC.h"
#include "uCommAccura.h"
#include "uIONComm.h"
#include "uXMLRunData.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TclsEMSInterlock* EMSInterlock;

__fastcall TclsEMSInterlock::TclsEMSInterlock(bool CreateSuspended)
	: TThread(CreateSuspended)
{
	Init();
	mDoorKeyflag = false;
	EMO_RESET	 = false;
	mFireReset   = false;
	mFireEvent   = false;
	Light_Curtain_Check = false;
	ODTDelay  = Now();
	TimeOut = 0;

	for(int i = 0; i < 6; i++)
	{
        AMPDelay[i] = GetTickCount();
	}
	EMS_PARAM.MAINT_KEY_LOCK.ONOFF = ON;

	OldMaintMode = false;
	NowMaintMode = false;

}
//---------------------------------------------------------------------------

__fastcall TclsEMSInterlock::~TclsEMSInterlock()
{
	m_bExit = true;
	WaitForSingleObject(this, 2000);

	this->FreeOnTerminate = false;
	this->Terminate();
}
//---------------------------------------------------------------------------

void __fastcall TclsEMSInterlock::Execute()
{
	m_bExit = false;
	//---- Place thread code here ----

	while( Terminated == false )
	{
		::SleepEx(100, false);

		try
		{
			Synchronize(&IOCheck);
			Synchronize(&InterlockEvent);
		}
		catch(Exception &e)
		{
			LogException->AddLog("[TclsEMSInterlock] Execute : " + e.Message);
		}

		if( true == m_bExit )
		{
        	this->Terminate();
        }
	};
}
//---------------------------------------------------------------------------

void __fastcall TclsEMSInterlock::InterlockEvent()
{
//	if(AlarmList->AlarmExist() == true ) return;
	if(HWCommon->Simulation == true ) 			return;
	KeyEvent();
	EMOEvent();
	FireEvent();
//	FireResetEvent();
	SMPSEvent();
	ODTEvent();
	AMP_FANEvent();
	Light_Curtain_Event();
	BOX_Limit_Event();
	ETC_Event();
	ElecBoxOpenCheck();
	LeakCurrentCheck();
	MainModeEvent();
	String Code = "";
	BottomDoorOpenCheck(Code);
	IonAlarmCheck();
}
//---------------------------------------------------------------------------

void __fastcall TclsEMSInterlock::IOCheck()
{
	for(int i = 0; i < PARAM_LIST.Length; i++)
	{
		if( PARAM_LIST[i] != NULL )
		{
			PARAM_LIST[i]->mOnOff = HWEngine->OnOff[PARAM_LIST[i]->IO_Name];
        }
	}
}
//---------------------------------------------------------------------------

void TclsEMSInterlock::KeyEvent()
{
	bool chkDoor 		= EMS_PARAM.DOOR_FR.ONOFF;
	bool chkMaint 		= EMS_PARAM.AUTO_MODE.ONOFF;
	bool chkInKey 		= EMS_PARAM.IN_KEY.ONOFF;
	bool chkOutKey 		= EMS_PARAM.OUT_KEY.ONOFF;
	bool chkDoorUnLock  = EMS_PARAM.DOOR_LOCK_FREE.ONOFF;
	bool chkGripSW		= EMS_PARAM.GRIP_SW.ONOFF;

	chkDoor = chkDoor | !HWEngine->OnOff["DOOR_BOTTOM_F"] | !HWEngine->OnOff["DOOR_BOTTOM_L"] | !HWEngine->OnOff["DOOR_BOTTOM_R"];

	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";

	if( chkMaint == OFF )//maint mode
	{
		//DOOR 잠금해제, 인사이드키 없음
		if( chkDoorUnLock == true && chkInKey == true)
		{
//			if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
			{

			if( EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF == OFF )
			{
				EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF = ON;
			}


				//도어 열리고 인사이드키 걸리고  아웃사이드키 없을때
				if( chkDoor == true && chkInKey == OFF && chkOutKey == ON )
				{
					EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF = OFF;
				}
				else if ( chkDoor == false )
				{
                    EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF = OFF;
				}
				else
				{
					if(frmPM_KR == NULL)
					{
						frmPM_KR = new TfrmPM_KR(MainForm);
//							frmPM_KR->ShowModal();
						frmPM_KR->Show();
						frmPM_KR->BringToFront();
					}
				}
			}
		}
				//도어 락 풀리고 인사이드키가 걸리고 아웃키 해제
		else if( chkDoorUnLock == true && chkInKey == false && chkOutKey == true )
		{
			//jeonjaehoon 20210927 : tmp
//			if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
			{
			if( EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF == ON )
			{
				EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF = OFF;
			}
				// Maint mode 전환 후 Door Open시 그립스위치 Enable 되기 전까지 조작금지창 발생
				if( chkDoor == true && chkGripSW == false )
				{
					if(frmPM_KR == NULL)
					{
						frmPM_KR = new TfrmPM_KR(MainForm);
//							frmPM_KR->ShowModal();
						frmPM_KR->Show();
						frmPM_KR->BringToFront();
					}

					//EMS_PARAM.MAINT_KEY_LOCK.ONOFF = ON;
				}
				else if (chkDoor == false && chkGripSW == true)
				{
					EMS_PARAM.MAINT_KEY_LOCK.ONOFF = ON;
				}
			}
		}

		//예외사항 처리. 예외사항에선 DOOR 잠그지 않도록 하는게 종료
		// 락이잠겼는데 KEY 가 안에 꽂혀있는 경우
		else if(chkDoorUnLock == false && chkInKey == false)
		{
			if( EMS_PARAM.DOOR_LOCK_FREE.ONOFF == OFF )
			{
				EMS_PARAM.DOOR_LOCK_FREE.ONOFF = ON;
			}
		}
		//문이 열렸있고 인키가 안꽂혀 있는 경우
		else if (chkDoor == true && chkInKey == true )
		{
//			if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
			{
			if( EMS_PARAM.MAINT_KEY_LOCK.ONOFF == OFF )
			{
				EMS_PARAM.MAINT_KEY_LOCK.ONOFF = ON;
			}
			if( EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF == OFF )
			{
				EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF = ON;
			}
			}
		}
		else
		{
			if( EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF == ON )
			{
				EMS_PARAM.DOOR_OPEN_BUZZER.ONOFF = OFF;
			}
		}
	}

	if( chkDoorUnLock == false || chkInKey == false )
	{
		mDoorKeyflag = false;
	}
	else if( chkDoorUnLock == true && chkInKey == true && mDoorKeyflag == false )
	{
		mDoorKeyflag = true;

		if( frmPMKeyMsg == NULL )
		{
			frmPMKeyMsg = new TfrmPMKeyMsg(Application);
		}
		frmPMKeyMsg->Show();
	}
}
//---------------------------------------------------------------------------

void TclsEMSInterlock::EMOEvent()
{
	if( EMS_PARAM.EMO.ONOFF == OFF )
	{
		if(EMO_RESET == true)
		{
			//EMO SW PUSH ALARM
			if( EMS_PARAM.LL_EMO_SW.ONOFF == ON )      		{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2101");		}
			else if(EMS_PARAM.LR_EMO_SW.ONOFF == ON) 		{   EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2102");		}
			else if( EMS_PARAM.FL_EMO_SW.ONOFF == ON )		{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2100");		}
			else if( EMS_PARAM.FR_EMO_SW.ONOFF == ON )		{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2104");		}
			else if( EMS_PARAM.RL_EMO_SW.ONOFF == ON )		{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2106");		}
			else if( EMS_PARAM.RR_EMO_SW.ONOFF == ON )		{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2105");		}
			else if( EMS_PARAM.OP_EMO_SW.ONOFF == ON )		{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2107");		}
			else if( EMS_PARAM.IN_FL_EMO_SW.ONOFF == ON )   {	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2150");   }
			else if( EMS_PARAM.IN_FR_EMO_SW.ONOFF == ON )   {	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2151");	}
			else if( EMS_PARAM.IN_L_EMO_SW.ONOFF == ON )	{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2152");	}
			else if( EMS_PARAM.IN_R_EMO_SW.ONOFF == ON )	{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2153");	}
			else if( EMS_PARAM.BOX_EMO_SW1.ONOFF == ON ) 	{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2154");		}
			else if( EMS_PARAM.BOX_EMO_SW2.ONOFF == ON )	{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2155");		}
			else if( EMS_PARAM.BOX_EMO_SW3.ONOFF == ON )	{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2156");		}

			else if( EMS_PARAM.GRIP_SW.ONOFF == ON )		{	EMO_RESET = false ; EMS_PARAM.DOOR_LOCK_FREE.ONOFF = true;	AlarmList->Alarm("2158");		}
			else if( EMS_PARAM.AUTO_MODE.ONOFF == OFF && (EMS_PARAM.MAINT_KEY_LOCK.ONOFF == ON || EMS_PARAM.DOOR_FR.ONOFF == ON) )
			{
				EMO_RESET = false ;
				AlarmList->Alarm("2111");
			}
			else
			{
				EMO_RESET = false ;
				AlarmList->Alarm("2121");
			}

		}
		else if (EMO_RESET == false && JobDataList->GetState("PowerOnInit") == jbsNone)
		{
			EMS_Stop();
//			SaveMCCLog("X_EMO_CHECK","START");
//			SaveMCCLog("X_EMO_CHECK","END");
		}
	}
	else
	{
		EMO_RESET = true;
	}
}
//---------------------------------------------------------------------------

void TclsEMSInterlock::FireEvent()
{
	if(HWCommon->Simulation == true ) 			return;
//	if(HWEngine->IOExist["BOX_TEMP"] == false) 	return;

//	if( mFireEvent == true ) return;

	// FIRE EVENT ALARM
	if( EMS_PARAM.DOOR_INTERLOCK.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2198");
		mFireEvent = true;
		EMS_Stop();
	}
	if( EMS_PARAM.RUN_SENSOR_BOX.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2160");
		mFireEvent = true;
		EMS_Stop();
	}
	if( EMS_PARAM.TEMP_SENSOR_BOX.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2161");
		mFireEvent = true;
		EMS_Stop();
	}
	else if( EMS_PARAM.TEMP_SENSOR_BOX_WARNING.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2162");
		mFireEvent = true;
		//EMS_Stop();
	}
	else if( EMS_PARAM.SMOKE_SENSOR_BOX.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2163");
		mFireEvent = true;
		EMS_Stop();
	}
	if( EMS_PARAM.RUN_SENSOR_IO.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2164");
		mFireEvent = true;
		EMS_Stop();
	}
	if( EMS_PARAM.TEMP_SENSOR_IO.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2165");
		mFireEvent = true;
		EMS_Stop();
	}
	else if( EMS_PARAM.TEMP_SENSOR_IO_WARNING.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2166");
		mFireEvent = true;
		//EMS_Stop();
	}
	else if( EMS_PARAM.SMOKE_SENSOR_IO.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2167");
		mFireEvent = true;
		EMS_Stop();
	}
	if( EMS_PARAM.RUN_SENSOR_DRV.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2190");
		mFireEvent = true;
		EMS_Stop();
	}
	if( EMS_PARAM.TEMP_SENSOR_DRV.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2191");
		mFireEvent = true;
		EMS_Stop();
	}
	else if( EMS_PARAM.TEMP_SENSOR_DRV_WARNING.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2192");
		mFireEvent = true;
		//EMS_Stop();
	}
	else if( EMS_PARAM.SMOKE_SENSOR_DRV.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2193");
		mFireEvent = true;
		EMS_Stop();
	}
	if( EMS_PARAM.RUN_SENSOR_RACK.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2194");
		mFireEvent = true;
		EMS_Stop();
	}
	if( EMS_PARAM.TEMP_SENSOR_RACK.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2195");
		mFireEvent = true;
		EMS_Stop();
	}
	else if( EMS_PARAM.TEMP_SENSOR_RACK_WARNING.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2196");
		mFireEvent = true;
		//EMS_Stop();
	}
	else if( EMS_PARAM.SMOKE_SENSOR_RACK.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2197");
		mFireEvent = true;
		EMS_Stop();
	}
	else if( EMS_PARAM.SMOKE_SENSOR_RACK_2.ONOFF == OFF && mFireEvent == false)
	{
		AlarmList->Alarm("2199");
		mFireEvent = true;
		EMS_Stop();
	}
}
//---------------------------------------------------------------------------

void TclsEMSInterlock::FireResetEvent()
{
	if(HWCommon->Simulation == true ) return;//EMS_PARAM.BOX_FIRE_RESET.ONOFF = ON;

}
//---------------------------------------------------------------------------

void TclsEMSInterlock::SMPSEvent()
{
	if(HWEngine->IOExist["SMPS12_CHECK"] == false) return;

	if( EMS_PARAM.SMPS12_SENSOR.ONOFF == OFF && SMPSCheck == false)
	{
		AlarmList->Alarm("2170");
		SMPSCheck = true;
	}

	if( EMS_PARAM.SMPS12_SENSOR.ONOFF == ON  )
	{
		SMPSCheck = false;
	}
	if (AlarmList->AlarmExist() == false)
	{
		SMPSCheck = false;
	}
}
//---------------------------------------------------------------------------

void  TclsEMSInterlock::ODTEvent()
{
	bool chk = false;

	if(AutoLinear->RuningPowerOn_Flag == true ) return; //Shinbh 20200716	:	RuningPowerOn Flag  (for EMSInterlock Check)

	if( EMS_PARAM.EMO.ONOFF == ON && EMS_PARAM.ODT.ONOFF == OFF )
	{
		chk = true;
	}

	if( chk == true )
	{
		ODTDelay_Stamp = FormatDateTime("SSSS",Now() - ODTDelay);
		if( ODTDelay_Stamp > 1000 )
		{
			AlarmList->Alarm("2108");
			ODTDelay = Now();
		}
	}
	else
	{
		ODTDelay = Now();
	}
}
//---------------------------------------------------------------------------

void TclsEMSInterlock::EMS_Stop()
{
	HWEngine->AllStop();
	JobDataList->StopBelowLevel(jbl5);
	JobDataList->Start("LinearReset");

	HWEngine->OnOff["INDEX_POWER"			] = OFF;
	HWEngine->OnOff["STEPPING_POWER"		] = OFF;
	HWEngine->OnOff["LIN_MOTOR_POWER"		] = OFF;
	HWEngine->OnOff["LIN_AMP1_CTRL_ON"		] = OFF;

	HWEngine->OnOff["LIN_POWER1"		] = OFF;
	HWEngine->OnOff["LIN_POWER2"		] = OFF;
	HWEngine->OnOff["LIN_POWER3"		] = OFF;

	HWEngine->OnOff["EFU_POWER"		] = OFF;
	HWEngine->OnOff["LIFT_POWER"		] = OFF;
	HWEngine->OnOff["TS_BOX_POWER"		] = OFF;

	HWEngine->OnOff["INDEX_BRAKE_FREE"		] = OFF;
	HWEngine->OnOff["INDEX_ENABLE"			] = OFF;

	HWEngine->OnOff["STAGE_PUSH_ON"			] = OFF;
	HWEngine->OnOff["STAGE_PULL_ON"			] = OFF;

	HWEngine->OnOff["SHUTTER_OPEN"			] = OFF;
	HWEngine->OnOff["SHUTTER_CLOSE"			] = OFF;

	if( Version.EQP_TYPE == 1 )
	{
	if( HWEngine->IOExist["LIFT_POWER"] ) HWEngine->OnOff["LIFT_POWER"] = OFF;
	HWEngine->OnOff["LIFT_DISABLE"			] = OFF;
	HWEngine->OnOff["LIFT_BRAKE_FREE"		] = OFF;
	}
	else if( Version.EQP_TYPE == 2 )
	{
	HWEngine->OnOff["LIFT_UP"			] = OFF;
	HWEngine->OnOff["LIFT_DOWN"			] = OFF;
	}

	if( HWEngine->IOExist["X-RAY_REMOTE_ON"] ) HWEngine->OnOff["X-RAY_REMOTE_ON"] = OFF;
}
//---------------------------------------------------------------------------

void TclsEMSInterlock::AMP_FANEvent()
{
	if(HWCommon->Simulation == true ) return;
	if(HWEngine->IOExist["AMP_FAN_1"] == false) return;
	if( EMS_PARAM.EMO.ONOFF == ON && EMS_PARAM.ODT.ONOFF == OFF ) return;


	TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Amp Fan Time Out"]["Value"] );
	if(TimeOut == 0 ) return;


	if( EMS_PARAM.AMP_FAN_1.ONOFF != AMP_Flag[0])
	{
		AMP_Flag[0] = EMS_PARAM.AMP_FAN_1.ONOFF;
		AMPDelay[0] = GetTickCount();
	}
	else
	{
		AMPDelay_Stamp[0] = (GetTickCount()- AMPDelay[0])/1000;
		if(AMPDelay_Stamp[0] > TimeOut)
		{
			AlarmList->Alarm("2181");
		}
	}

	if( EMS_PARAM.AMP_FAN_2.ONOFF != AMP_Flag[1])
	{
		AMP_Flag[1] = EMS_PARAM.AMP_FAN_2.ONOFF;
		AMPDelay[1] = GetTickCount();
	}
	else
	{
		AMPDelay_Stamp[1] = (GetTickCount()- AMPDelay[1])/1000;
		if(AMPDelay_Stamp[1] > TimeOut)
		{
			AlarmList->Alarm("2182");
		}
	}

	if( EMS_PARAM.AMP_FAN_3.ONOFF != AMP_Flag[2])
	{
		AMP_Flag[2] = EMS_PARAM.AMP_FAN_3.ONOFF;
		AMPDelay[2] = GetTickCount();
	}
	else
	{
		AMPDelay_Stamp[2] = (GetTickCount()- AMPDelay[2])/1000;
		if(AMPDelay_Stamp[2] > TimeOut)
		{
			AlarmList->Alarm("2183");
		}
	}

	if( EMS_PARAM.AMP_FAN_4.ONOFF != AMP_Flag[3])
	{
		AMP_Flag[3] = EMS_PARAM.AMP_FAN_4.ONOFF;
		AMPDelay[3] = GetTickCount();
	}
	else
	{
		AMPDelay_Stamp[3] = (GetTickCount()- AMPDelay[3])/1000;
		if(AMPDelay_Stamp[3] > TimeOut)
		{
			AlarmList->Alarm("2184");
		}
	}

	if( EMS_PARAM.AMP_FAN_5.ONOFF != AMP_Flag[4])
	{
		AMP_Flag[4] = EMS_PARAM.AMP_FAN_5.ONOFF;
		AMPDelay[4] = GetTickCount();
	}
	else
	{
		AMPDelay_Stamp[4] = (GetTickCount()- AMPDelay[4])/1000;
		if(AMPDelay_Stamp[4] > TimeOut)
		{
			AlarmList->Alarm("2185");
		}
	}

	if( EMS_PARAM.AMP_FAN_6.ONOFF != AMP_Flag[5])
	{
		AMP_Flag[5] = EMS_PARAM.AMP_FAN_6.ONOFF;
		AMPDelay[5] = GetTickCount();
	}
	else
	{
		AMPDelay_Stamp[5] = (GetTickCount()- AMPDelay[5])/1000;
		if(AMPDelay_Stamp[5] > TimeOut)
		{
			AlarmList->Alarm("2186");
		}
	}

	if( EMS_PARAM.TS_RACK_FAN_1.ONOFF == OFF )
	{
		AlarmList->Alarm("2187");
	}
	if( EMS_PARAM.TS_RACK_FAN_2.ONOFF == OFF )
	{
		AlarmList->Alarm("2188");
	}
	if( EMS_PARAM.TS_RACK_FAN_3.ONOFF == OFF )
	{
		AlarmList->Alarm("2189");
    }

}
//---------------------------------------------------------------------------

void TclsEMSInterlock::Light_Curtain_Event()
{
//	if( EMS_PARAM.AUTO_MODE.ONOFF == OFF &&
	if( EMS_PARAM.LIGHT_CURTAIN.ONOFF == ON && Light_Curtain_Check == false )
	{
		AlarmList->Alarm("2157");
		Light_Curtain_Check = true;
		EMO_RESET = false;
	}
	else
	{
		Light_Curtain_Check = false;
	}
}
//---------------------------------------------------------------------------

void TclsEMSInterlock::BOX_Limit_Event()
{
	// tmp
	return;
	if(HWCommon->Simulation == true ) return;
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
	float Limit_temp = StrToFloatDef(EtcData->Value["BOX TEMP LIMIT"]["Value"],0);
	if( EtcData->Value["BOX TEMP LIMIT USED"]["Value"] == "TRUE" )
	{
		float temp = StrToFloatDef(HCCOMM[4]->Get_Value("PV"),0) / 10;
		if( temp > Limit_temp )
		{
			DELAY_BOXTEMP++;
			if(DELAY_BOXTEMP <= 2) { return; } // 100 mili delay (150 * 5)
			DELAY_BOXTEMP = 0;
			//AlarmList->Alarm("2129");
		}

		if( HCCOMM != NULL )
		{
			if( temp > Limit_temp && EMS_PARAM.TEMP_SENSOR_BOX.ONOFF == OFF )
			{
				if( frmBoxTemp == NULL )
				{
					frmBoxTemp = new TfrmBoxTemp(Application);
					frmBoxTemp->Show();
				}
			}
		}
	}
}
//---------------------------------------------------------------------------

bool TclsEMSInterlock::DoorOpenCheck(String &Code)
{
	if( EMS_PARAM.DOOR_FR.ONOFF == OFF )   { Code = "2111"; }
	if( EMS_PARAM.EBOX_DOOR.ONOFF == OFF )
	{
        AlarmList->Alarm("2124");
	}
    if(Code == "") return true;

	return false;
}
//---------------------------------------------------------------------------

bool TclsEMSInterlock::ElecBoxOpenCheck()
{
	if( EMS_PARAM.EBOX_DOOR.ONOFF == OFF )
	{
		AlarmList->Alarm("2124");
	}
}
//---------------------------------------------------------------------------

bool TclsEMSInterlock::BottomDoorOpenCheck(String &Code)
{
	if(HWCommon->Simulation == true ) true;

	Code = "";

	if( 		EMS_PARAM.BOTTOM_DOOR_L.ONOFF == OFF )    { Code = "2114"; }
	else if(	EMS_PARAM.BOTTOM_DOOR_F.ONOFF == OFF )    { Code = "2115"; }
	else if(	EMS_PARAM.BOTTOM_DOOR_R.ONOFF == OFF )    { Code = "2116"; }
	else if(	EMS_PARAM.FR_DOOR.ONOFF 	  == ON  )	  { Code = "2111"; }
//	else if(	EMS_PARAM.BOTTOM_DOOR_RC_R.ONOFF == OFF )  { Code = "2116"; }
//	else if(	EMS_PARAM.BOTTOM_DOOR_RR.ONOFF == OFF )    { Code = "2118"; }

//	if( Version.EQP_TYPE == 2 )
//	{
//	if(	EMS_PARAM.BOTTOM_DOOR_LC_L.ONOFF == OFF )  { Code = "2122"; }
//	else if(	EMS_PARAM.BOTTOM_DOOR_LC_R.ONOFF == OFF )  { Code = "2123"; }
//	else if(	EMS_PARAM.BOTTOM_DOOR_LL.ONOFF == OFF )    { Code = "2115"; }
//    }

	if( EMS_PARAM.DOOR_INTERLOCK.ONOFF == OFF )
	{
		if( EMS_PARAM.AUTO_MODE.ONOFF == ON )      // shinsw 2024.06.25 Auto Mode일 때만 알람 발생
		{
			AlarmList->Alarm(Code);
        }
    }
	if(Code == "") return true;

	return false;
}
//---------------------------------------------------------------------------

void TclsEMSInterlock::ETC_Event()
{
//	if( EMS_PARAM.ESD_POWER.ONOFF == OFF )
//	{
//		AlarmList->Alarm("2126");
//	};
	if( EMS_PARAM.EFU_COVER.ONOFF == OFF )
	{
		AlarmList->Alarm("2420");
	};

	if( EMS_PARAM.GPS_TRIP.ONOFF == OFF )
	{
		AlarmList->Alarm("5502");
	};

	if( EMS_PARAM.UPS_TRIP.ONOFF == OFF )
	{
		AlarmList->Alarm("5503");
	};
}
//-------------------------------

bool TclsEMSInterlock::LeakCurrentCheck()
{
	float GPS_LC = CommAccura->s_Accura[6].fData;
	float UPS_LC = CommAccura->s_Accura[17].fData;
	EtcData->SetDefaultPath = "DATASECTION|ETC";
    double CheckData = StrToFloatDef( EtcData->Value["Miss Voltage"]["Value"],0.02);
	if( GPS_LC >CheckData )
	{
		AlarmList->Alarm("5500");
	}
	if( UPS_LC > CheckData )
	{
		AlarmList->Alarm("5501");
    }

}
//-------------------------------

void TclsEMSInterlock::MainModeEvent()
{
	NowMaintMode = EMS_PARAM.AUTO_MODE.ONOFF;

	if( OldMaintMode != NowMaintMode )
	{
		if(frmPM_KR == NULL)
		{
			frmPM_KR = new TfrmPM_KR(MainForm);
			frmPM_KR->Show();
			frmPM_KR->BringToFront();
		}
		OldMaintMode = NowMaintMode;
	}
}
//-------------------------------

void TclsEMSInterlock::IonAlarmCheck()
{
	if( HWEngine->OnOff["X-RAY_REMOTE_ON"] == ioOff )
	{
		return;
	}
	
	int Code = 2510;

	for( int i = 0; i < 4; i++ )
	{
		if( IONComm[0]->Get_Value("CONNECT_" + IntToStr(i+1)) != "1" )
		{
			AlarmList->Alarm(IntToStr(Code + i));
		}
		else
		{
			if( IONComm[0]->Get_Value("ALARM_" + IntToStr(i+1)) != "0" )
			{
				AlarmList->Alarm(IntToStr(Code + i + 12));
			}
			if( IONComm[0]->Get_Value("OVERTIME_" + IntToStr(i+1)) != "0" )
			{
				AlarmList->Alarm(IntToStr(Code + i + 24));
			}
		}
	}
	for( int i = 4; i < 8; i++ )
	{
		if( IONComm[1]->Get_Value("CONNECT_" + IntToStr(i-3)) != "1" )
		{
			AlarmList->Alarm(IntToStr(Code + i));
		}
		else
		{
			if( IONComm[1]->Get_Value("ALARM_" + IntToStr(i-3)) != "0" )
			{
				AlarmList->Alarm(IntToStr(Code + i + 12));
			}
			if( IONComm[1]->Get_Value("OVERTIME_" + IntToStr(i-3)) != "0" )
			{
				AlarmList->Alarm(IntToStr(Code + i + 24));
			}
		}
	}
	for( int i = 8; i < 12; i++ )
	{
		if( IONComm[2]->Get_Value("CONNECT_" + IntToStr(i-7)) != "1" )
		{
			AlarmList->Alarm(IntToStr(Code + i));
		}
		else
		{
			if( IONComm[2]->Get_Value("ALARM_" + IntToStr(i-7)) != "0" )
			{
				AlarmList->Alarm(IntToStr(Code + i + 12));
			}
			if( IONComm[2]->Get_Value("OVERTIME_" + IntToStr(i-7)) != "0" )
			{
				AlarmList->Alarm(IntToStr(Code + i + 24));
			}
		}
	}
}
//-------------------------------

