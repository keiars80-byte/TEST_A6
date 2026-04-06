//---------------------------------------------------------------------------


#pragma hdrstop

#include "uTCSeq.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

#include <IniFiles.hpp>
#include <Math.h>

#include "clsCommon.h"
#include "uLogCommon.h"
#include "uDataCommon.h"
#include "uHWEngineObject.h"
#include "uTCComm.h"
#include "uTMETERComm.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsTCSeq* TCSeq[100];

__fastcall TclsTCSeq::TclsTCSeq(int TCNum)
{
	m_TC_Num = TCNum;
	
	m_Now_Offset_Temp = 0;

	m_Safty_Chk = false;

	Alarm_Limit_Temp_Flag = false;

	RUN_MODE = RUN_NONE;

	TCCOMM[m_TC_Num-1]->COMM_USE = true;

	m_Start_Time = GetCurrentTime();

	ReadInfo();

	TEMPList = new TStringList;
	Data = new S_TEMP_CAL_DATA;

	Data->TC_TEMP          = 0;
	Data->THERMOMETER_TEMP = 0;

	String tmpJobName = "";

	if( m_Type == "PELTIER" )
	{
	    tmpJobName = "Peltier_Calibration_" + IntToStr(m_TC_Num);
	    thScheduler->AddJob(tmpJobName , jbl10 , &Peltier_Calibration_Start , 0);
	    tmpJobName = "Peltier_Start_Temp_" + IntToStr(m_TC_Num);
	    thScheduler->AddJob(tmpJobName , jbl10 , &Peltier_Start_Temp        , 0);
	    tmpJobName = "Peltier_Stop_Temp_" + IntToStr(m_TC_Num);
		thScheduler->AddJob(tmpJobName , jbl10 , &Peltier_Stop_Temp         , 0);
	}
	else if( m_Type == "HOTCHUCK" )
	{
		tmpJobName = "HotChuck_Calibration_" + IntToStr(m_TC_Num);
		thScheduler->AddJob(tmpJobName , jbl10 , &HotChuck_Calibration_Start , 0);
		tmpJobName = "HotChuck_Start_Temp_" + IntToStr(m_TC_Num);
		thScheduler->AddJob(tmpJobName , jbl10 , &HotChuck_Start_Temp        , 0);
		tmpJobName = "HotChuck_Stop_Temp_" + IntToStr(m_TC_Num);
		thScheduler->AddJob(tmpJobName , jbl10 , &HotChuck_Stop_Temp         , 0);
	}

	tmpJobName = "Emergency_TC_OFF_" + IntToStr(m_TC_Num);
	thScheduler->AddJob(tmpJobName, jbl1, &Emergency_TC_OFF, 0);

	tmpJobName = "TC_Record_" + IntToStr(m_TC_Num);
	thScheduler->AddJob(tmpJobName, jbl10, &Record_TC, 0);
	
	tmpJobName = "TC_InterLock_Limit_Temp_" + IntToStr(m_TC_Num);
	thScheduler->AddJob(tmpJobName , jbl1 , &InterLock_Limit_Temp , 0);
	thScheduler->JobStart(tmpJobName);

	tmpJobName = "BL_Cooling_Check_" + IntToStr(m_TC_Num);
	thScheduler->AddJob(tmpJobName, jbl10, &BL_Cooling_Check, 0);
	thScheduler->JobStart(tmpJobName);
}

__fastcall TclsTCSeq::~TclsTCSeq()
{
	String tmpIOName = "";
	
	tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
	HWEngine->SetOnOff(tmpIOName,ioOff);

	tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
	HWEngine->SetOnOff(tmpIOName,ioOff);

	HWEngine->SetOnOff("CHILLER_POWER",ioOff);

	if( TEMPList ) delete TEMPList;
	if( Data )     delete Data;
}
//---------------------------------------------------------------------------

void TclsTCSeq::ReadInfo()
{
	String sFileName = "TC_PID_" + IntToStr(m_TC_Num) + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TC\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile* IniFile = new TIniFile(Path);

	m_Type                  = IniFile->ReadString( "PID" , "CHUCK_TYPE"       , "" );
	m_Ambient_Temp         	= IniFile->ReadFloat( "PID" , "AMBIENT_TEMP"      , 0 );

	m_Alram_Limit_Temp		= IniFile->ReadFloat( "PID" , "ALARM_LIMIT_TEMP"  , 0 );
	m_Max_Temp 	    		= IniFile->ReadFloat( "PID" , "MAX_TEMP"          , 0 );
	m_Min_Temp     			= IniFile->ReadFloat( "PID" , "MIN_TEMP"          , 0 );
	m_Safe_Temp_Range   	= IniFile->ReadFloat( "PID" , "SAFE_RANGE"        , 0 );

	m_Chiller_Temp     		= IniFile->ReadFloat( "PID" , "CHILLER_TEMP"      , 0 );

	m_Stable_Time           = IniFile->ReadFloat( "PID" , "STABLE_TIME"       , 0 );

	delete IniFile;
}
//---------------------------------------------------------------------------

void __fastcall TclsTCSeq::Peltier_Calibration_Start(_JobData* JData)
{
	String tmpStr     = "";
	String tmpIOName  = "";
	String tmpJobName = "";
	double tmpGap = 0;
	
	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... calibration start");

			m_Safty_Chk = false;

			if( Alarm_Limit_Temp_Flag == true )
			{
				JData->Stop();
				LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... limit temperature over[ALARM]");
				break;
			}
			
			RUN_MODE = RUN_CAL;
			
			ReadInfo();

			m_TargetTemp = m_Min_Temp;

        	TCCOMM[m_TC_Num-1]->Set_Value("RUN_STOP","0",pHigh);     // 0 : RUN, 1 : STOP
			TCCOMM[m_TC_Num-1]->Set_Value("SV","0",pHigh);

			JData->Inc();
		}
		break;

		case 1 :  // I/O 출력
		{
			if( m_TargetTemp <= m_Ambient_Temp - m_Chiller_Temp )
			{
				tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOn);

				HWEngine->SetOnOff("CHILLER_POWER",ioOn);

				// Kevin : Thermal Chuck(Peltier) IO
//				tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOn);
//
//				tmpIOName = "N2_PURGE_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOn);
//
//				if( m_TC_Num <= 4 )
//				{
//					tmpIOName = "CHILLER_PUMP_1";
//				}
//				else
//				{
//					tmpIOName = "CHILLER_PUMP_2";
//				}
//				HWEngine->SetOnOff(tmpIOName,ioOn);

				TCCOMM[m_TC_Num-1]->Set_Value("O_TYPE","1",pHigh);     // Direct
			}
			else if( m_TargetTemp > m_Ambient_Temp - m_Chiller_Temp && m_TargetTemp <= m_Ambient_Temp )
			{
				tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOn);

				tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				HWEngine->SetOnOff("CHILLER_POWER",ioOn);

				// Kevin : Thermal Chuck(Peltier) IO
//				tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOn);
//
//				tmpIOName = "N2_PURGE_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOff);
//
//				if( m_TC_Num <= 4 )
//				{
//					tmpIOName = "CHILLER_PUMP_1";
//				}
//				else
//				{
//					tmpIOName = "CHILLER_PUMP_2";
//				}
//				HWEngine->SetOnOff(tmpIOName,ioOn);

				TCCOMM[m_TC_Num-1]->Set_Value("O_TYPE","0",pHigh);     // Reverse
			}
			else
			{
				tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOn);

				tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				HWEngine->SetOnOff("CHILLER_POWER",ioOff);

				// Kevin : Thermal Chuck(Peltier) IO
//				tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOff);
//
//				tmpIOName = "N2_PURGE_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOff);
//
//				if( StopChillerCheck() == false )
//				{
//					if( m_TC_Num <= 4 )
//					{
//						tmpIOName = "CHILLER_PUMP_1";
//					}
//					else
//					{
//						tmpIOName = "CHILLER_PUMP_2";
//					}
//					HWEngine->SetOnOff(tmpIOName,ioOff);
//				}

				TCCOMM[m_TC_Num-1]->Set_Value("O_TYPE","0",pHigh);     // Reverse
			}

			JData->Inc();
		}
		break;

		case 2 : // 온도 출력
		{
			TCCOMM[m_TC_Num-1]->Set_Value("SV", FormatFloat("0",m_TargetTemp*10),pHigh);

			JData->Inc();
		}
		break;

		case 3 :
		{
			tmpGap = fabs( m_TargetTemp - (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10) );

			if( tmpGap <= m_Safe_Temp_Range )
			{
				m_Start_Time = GetCurrentTime();

				JData->Inc();
			}
		}
		break;

		case 4 :
			tmpGap = fabs( m_TargetTemp - (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10) );

			if( tmpGap <= m_Safe_Temp_Range )
			{
				if( GetCurrentTime() - m_Start_Time > m_Stable_Time )
				{
					JData->Inc();
				}
			}
			else
			{
				JData->Dec();
            }
		break;

		case 5 : // Temp List에 저장
		{
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... calibration(" + FloatToStr(m_TargetTemp) + " - success");
			
			Data->TC_TEMP          = StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10;
			Data->THERMOMETER_TEMP = StrToFloatDef(TMETER_COMM->Get_Value("PV"),0)/10;

			tmpStr = FloatToStr(Data->TC_TEMP) + "," +  FloatToStr(Data->THERMOMETER_TEMP) + ",";
			Add_TEMPData(tmpStr);

			JData->Inc();
		}
		break;

		case 6 :
		{
			if( m_Max_Temp > m_TargetTemp )
			{
				m_TargetTemp = m_TargetTemp + 10;
				JData->Jump(1);
			}
			else
			{
				File_Save();
				JData->Inc();
			}
		}
		break;

		case 8 :
		{
			RUN_MODE = RUN_NONE;

			tmpJobName = "Peliter_Stop_Temp_" + IntToStr(m_TC_Num);
			thScheduler->JobStart(tmpJobName);
			
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... calibration finished");
			JData->Stop();
        }
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TclsTCSeq::Peltier_Start_Temp(_JobData* JData)
{
	String tmpIOName = "";
	String tmpJobName = "";
	double CurrentTemp = StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10;
	double tmpGap = 0;

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... run : " + FloatToStr(TargetTemp) + " 'C start");

			if( DataSystem->Value["Record"]["Enable"] == true )
			{
				tmpJobName = "TC_Record_" + IntToStr(m_TC_Num);
				thScheduler->JobStart(tmpJobName);
			}

			MeaStableTime_Stamp = Now();

			m_Safty_Chk = false;
            m_bTempChk = false;
			if( Alarm_Limit_Temp_Flag == true )
			{
				JData->Stop();
				LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... limit temperature over[ALARM]");
				break;
			}

			RUN_MODE = RUN_MEA;

			ReadInfo();

			Data->THERMOMETER_TEMP = m_TargetTemp;

			if( Get_MID_TEMPData(m_TargetTemp) == false )
			{
				Data->TC_TEMP = m_TargetTemp;
			}

			TCCOMM[m_TC_Num-1]->Set_Value("RUN_STOP","0",pHigh);     // 0 : RUN, 1 : STOP

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( Data->TC_TEMP <= m_Ambient_Temp - m_Chiller_Temp )
			{
				tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOn);

				HWEngine->SetOnOff("CHILLER_POWER",ioOn);

				// Kevin : Thermal Chuck(Peltier) IO

//				tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOn);
//
//				tmpIOName = "N2_PURGE_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOn);
//
//				if( m_TC_Num <= 4 )
//				{
//					tmpIOName = "CHILLER_PUMP_1";
//				}
//				else
//				{
//					tmpIOName = "CHILLER_PUMP_2";
//				}
//				HWEngine->SetOnOff(tmpIOName,ioOn);

				TCCOMM[m_TC_Num-1]->Set_Value("O_TYPE","1",pHigh);     // Direct
			}
			else if( ( m_TargetTemp > m_Ambient_Temp - m_Chiller_Temp && m_TargetTemp <= m_Ambient_Temp )
					  || ( m_TargetTemp > m_Ambient_Temp && CurrentTemp > m_TargetTemp ) )
			{
				tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOn);

				tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				HWEngine->SetOnOff("CHILLER_POWER",ioOn);

				// Kevin : Thermal Chuck(Peltier) IO

//				tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOn);
//
//				tmpIOName = "N2_PURGE_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOff);
//
//				if( m_TC_Num <= 4 )
//				{
//					tmpIOName = "CHILLER_PUMP_1";
//				}
//				else
//				{
//					tmpIOName = "CHILLER_PUMP_2";
//				}
//				HWEngine->SetOnOff(tmpIOName,ioOn);

				TCCOMM[m_TC_Num-1]->Set_Value("O_TYPE","0",pHigh);     // Reverse
			}
			else
			{
				tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOn);

				tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				HWEngine->SetOnOff("CHILLER_POWER",ioOff);

				// Kevin : Thermal Chuck(Peltier) IO

//				tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOff);
//
				if( m_TargetTemp > 70 )
				{
					tmpIOName = "BL_COOLING_SOL_" + IntToStr(m_TC_Num);
					HWEngine->SetOnOff(tmpIOName,ioOn);
				}
				else
				{
					tmpIOName = "BL_COOLING_SOL_" + IntToStr(m_TC_Num);
					HWEngine->SetOnOff(tmpIOName,ioOff);
				}
//
//				if( StopChillerCheck() == false )
//				{
//					if( m_TC_Num <= 4 )
//					{
//						tmpIOName = "CHILLER_PUMP_1";
//					}
//					else
//					{
//						tmpIOName = "CHILLER_PUMP_2";
//					}
//					HWEngine->SetOnOff(tmpIOName,ioOff);
//				}

				TCCOMM[m_TC_Num-1]->Set_Value("O_TYPE","0",pHigh);     // Reverse
			}

			TCCOMM[m_TC_Num-1]->Set_Value("SV", FormatFloat("0", Data->TC_TEMP*10),pHigh);

			JData->Inc();
		}
		break;

		case 2 :
		{
			tmpGap = fabs(Data->TC_TEMP - (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10));

			if( tmpGap <= m_Safe_Temp_Range && m_bTempChk)
			{
				m_Start_Time = GetCurrentTime();

				JData->Inc();
			}
			else if(tmpGap <= m_Safe_Temp_Range)
			{
                m_bTempChk = true;
				JData->Dec();
            }
		}
		break;

		case 3 :
			tmpGap = fabs(Data->TC_TEMP - (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10));

			if( tmpGap <= m_Safe_Temp_Range )
			{
				if( GetCurrentTime() - m_Start_Time > m_Stable_Time )
				{
					if( m_Safty_Chk == false )
					{
						MeaStableTime = Now() - MeaStableTime_Stamp;
						LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... STABLE TIME : " + FormatDateTime("NN:SS:ZZZ",MeaStableTime));
					}
					m_Safty_Chk = true;
				}
			}
			else
			{
				m_Safty_Chk = false;
				JData->Dec();
            }
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TclsTCSeq::Peltier_Stop_Temp(_JobData* JData)
{
	String tmpIOName = "";
	String tmpJobName = "";
	
	switch( JData->Seq )
	{
		case 0 : 
		{
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... stop start");
			
			if( DataSystem->Value["Record"]["Enable"] == true )
			{
				tmpJobName = "TC_Record_" + IntToStr(m_TC_Num);
				thScheduler->JobStop(tmpJobName);
			}

			m_Safty_Chk = false;

			if( Alarm_Limit_Temp_Flag == true )
			{
				JData->Stop();
				LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... limit temperature over[ALARM]");
				break;
			}

			RUN_MODE = RUN_STOP;

			if( m_Ambient_Temp <= (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10) - 3 )     //Dir
			{
				tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOn);

				HWEngine->SetOnOff("CHILLER_POWER",ioOn);

				// Kevin : Thermal Chuck(Peltier) IO

//				tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOn);
//
				tmpIOName = "BL_COOLING_SOL_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);
//
//				if( m_TC_Num <= 4 )
//				{
//					tmpIOName = "CHILLER_PUMP_1";
//				}
//				else
//				{
//					tmpIOName = "CHILLER_PUMP_2";
//				}
//				HWEngine->SetOnOff(tmpIOName,ioOn);

				TCCOMM[m_TC_Num-1]->Set_Value("O_TYPE","1",pHigh);     // Direct
			}
			else if( m_Ambient_Temp >= (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10) + 3 )  //Rev
			{
				tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOn);

				tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				HWEngine->SetOnOff("CHILLER_POWER",ioOff);

				// Kevin : Thermal Chuck(Peltier) IO

//				tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//				HWEngine->SetOnOff(tmpIOName,ioOff);
//
				tmpIOName = "BL_COOLING_SOL_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);
//
//				if( StopChillerCheck() == false )
//				{
//					if( m_TC_Num <= 4 )
//					{
//						tmpIOName = "CHILLER_PUMP_1";
//					}
//					else
//					{
//						tmpIOName = "CHILLER_PUMP_2";
//					}
//					HWEngine->SetOnOff(tmpIOName,ioOff);
//				}

				TCCOMM[m_TC_Num-1]->Set_Value("O_TYPE","0",pHigh);     // Reverse
			}

			TCCOMM[m_TC_Num-1]->Set_Value("SV",FormatFloat("0", m_Ambient_Temp*10),pHigh);

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10 >= m_Ambient_Temp - 3
			 &&  StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10 <= m_Ambient_Temp + 3 ))
			{
				JData->Inc();
			}
		}
		break;

		case 2 :
		{
			TCCOMM[m_TC_Num-1]->Set_Value("SV",FormatFloat("0", 0),pHigh);

			tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
			HWEngine->SetOnOff(tmpIOName,ioOff);

			tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
			HWEngine->SetOnOff(tmpIOName,ioOff);

			HWEngine->SetOnOff("CHILLER_POWER",ioOff);

			// Kevin : Thermal Chuck(Peltier) IO

//			tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//			HWEngine->SetOnOff(tmpIOName,ioOff);
//
			tmpIOName = "BL_COOLING_SOL_" + IntToStr(m_TC_Num);
			HWEngine->SetOnOff(tmpIOName,ioOff);
//
//			if( StopChillerCheck() == false )
//			{
//				if( m_TC_Num <= 4 )
//				{
//					tmpIOName = "CHILLER_PUMP_1";
//				}
//				else
//				{
//					tmpIOName = "CHILLER_PUMP_2";
//				}
//				HWEngine->SetOnOff(tmpIOName,ioOff);
//			}

			JData->Inc();
		}
		break;

		case 3 :
		{
        	TCCOMM[m_TC_Num-1]->Set_Value("RUN_STOP","1",pHigh);     // 0 : RUN, 1 : STOP
			m_TargetTemp = 0;
			RUN_MODE = RUN_NONE;
			
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... stop finished");
			JData->Stop();
        }
		break; 
	}
}
//---------------------------------------------------------------------------

void __fastcall TclsTCSeq::HotChuck_Calibration_Start(_JobData* JData)
{
	String tmpStr     = "";
	String tmpIOName  = "";
	String tmpJobName = "";
	
	double tmpGap    = 0;
	
	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... calibration start");
			
			m_Safty_Chk = false;
			
			if( Alarm_Limit_Temp_Flag == true )
			{
				JData->Stop();
				LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... limit temperature over[ALARM]");
				break;
			}

			RUN_MODE = RUN_CAL;
			
			ReadInfo();

			m_TargetTemp = m_Min_Temp;

            TCCOMM[m_TC_Num-1]->Set_Value("RUN_STOP","0",pHigh);     // 0 : RUN, 1 : STOP
			TCCOMM[m_TC_Num-1]->Set_Value("SV","0",pHigh);

			JData->Inc();
		}
		break;

		case 1 :
		{
			tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
			HWEngine->SetOnOff(tmpIOName,ioOn);

			tmpIOName = "CHUCK_COOLING_AIR_" + IntToStr(m_TC_Num);
			HWEngine->SetOnOff(tmpIOName,ioOff);

			TCCOMM[m_TC_Num-1]->Set_Value("SV",FormatFloat("0", m_TargetTemp*10),pHigh);

			JData->Inc();
		}
		break;

		case 2 :
		{
			tmpGap = fabs(m_TargetTemp - (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10));

			if( tmpGap < m_Safe_Temp_Range )
			{
				m_Start_Time = GetCurrentTime();

				JData->Inc();
            }
		}
		break;

		case 3 :
		{
			tmpGap = fabs(m_TargetTemp - (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10));

			if( tmpGap < m_Safe_Temp_Range )
			{
				if( GetCurrentTime() - m_Start_Time > m_Stable_Time )
				{
					JData->Inc();
				}
			}
			else
			{
                JData->Seq--;
            }
		}
		break;

		case 4 : // Temp List에 저장
		{
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... calibration(" + FloatToStr(m_TargetTemp) + " - success");

			Data->TC_TEMP          = StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10;
			Data->THERMOMETER_TEMP = StrToFloatDef(TMETER_COMM->Get_Value("PV"),0)/10;

			tmpStr = FloatToStr(Data->TC_TEMP) + "," +  FloatToStr(Data->THERMOMETER_TEMP) + ",";
			Add_TEMPData(tmpStr);

			JData->Inc();
		}
		break;

		case 5 :
		{
			if( m_Max_Temp > m_TargetTemp )
			{
				m_TargetTemp = m_TargetTemp + 10;
				JData->Jump(1);
			}
			else
			{
				File_Save();
				JData->Inc();
			}
		}
		break;

		case 6 :
		{
			tmpJobName = "HotChuck_Stop_Temp_" + IntToStr(m_TC_Num);
			thScheduler->JobStart(tmpJobName);

			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... calibration finished");
			JData->Stop();
        }
		break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TclsTCSeq::HotChuck_Start_Temp(_JobData* JData)
{
	String tmpIOName = "";
	String tmpJobName = "";

	double tmpGap = 0;

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... run : " + FloatToStr(TargetTemp) + " 'C start");

			if( DataSystem->Value["Record"]["Enable"] == true )
			{
				tmpJobName = "TC_Record_" + IntToStr(m_TC_Num);
				thScheduler->JobStart(tmpJobName);
			}

			MeaStableTime_Stamp = Now();
			
			m_Safty_Chk = false;

			if( Alarm_Limit_Temp_Flag == true )
			{
				JData->Stop();
				LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... limit temperature over[ALARM]");
				break;
			}
			
			RUN_MODE = RUN_MEA;

			ReadInfo();

			Data->THERMOMETER_TEMP = m_TargetTemp;

			if( Get_MID_TEMPData(m_TargetTemp) == false )
			{
				Data->TC_TEMP = m_TargetTemp;
			}

			TCCOMM[m_TC_Num-1]->Set_Value("RUN_STOP","0",pHigh);     // 0 : RUN, 1 : STOP

			JData->Inc();
        }
		break;

		case 1 :
		{
			tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
			HWEngine->SetOnOff(tmpIOName,ioOn);

			if( Data->TC_TEMP < StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10 )
			{
				tmpIOName = "CHUCK_COOLING_AIR_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOn);
				JData->Inc();
			}
			else
			{
				tmpIOName = "CHUCK_COOLING_AIR_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				JData->Seq += 2;
            }

			TCCOMM[m_TC_Num-1]->Set_Value("O_TYPE","0",pHigh);     // Reverse
			TCCOMM[m_TC_Num-1]->Set_Value("SV", FormatFloat("0", Data->TC_TEMP*10),pHigh);
		}
		break;

		case 2 :
		{
			if( Data->TC_TEMP >= (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10) - 5 )
			{
				tmpIOName = "CHUCK_COOLING_AIR_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				JData->Inc();
			}
		}
		break;

		case 3 :
		{
			tmpGap = fabs(Data->TC_TEMP - (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10));

			if( tmpGap <= m_Safe_Temp_Range )
			{
				m_Start_Time = GetCurrentTime();

				JData->Inc();
			}
		}
		break;

		case 4 :
		{
			tmpGap = fabs(Data->TC_TEMP - (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10));

			if( tmpGap <= m_Safe_Temp_Range )
			{
				if( GetCurrentTime() - m_Start_Time > m_Stable_Time )
				{
					if( m_Safty_Chk == false )
					{
						MeaStableTime = Now() - MeaStableTime_Stamp;
						LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... STABLE TIME : " + FormatDateTime("NN:SS:ZZZ",MeaStableTime));
					}
					m_Safty_Chk = true;
				}
			}
			else
			{
				m_Safty_Chk = false;
				JData->Seq--;
			}
		}
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TclsTCSeq::HotChuck_Stop_Temp (_JobData* JData)
{
	String tmpIOName = "";
	String tmpJobName = "";

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... stop start");

			if( DataSystem->Value["Record"]["Enable"] == true )
			{
				tmpJobName = "TC_Record_" + IntToStr(m_TC_Num);
				thScheduler->JobStop(tmpJobName);
			}

			m_Safty_Chk = false;
			
			if( Alarm_Limit_Temp_Flag == true )
			{
				JData->Stop();
				LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... limit temperature over[ALARM]");
				break;
			}
			
			RUN_MODE = RUN_STOP;

			tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
			HWEngine->SetOnOff(tmpIOName,ioOff);

			tmpIOName = "CHUCK_COOLING_AIR_" + IntToStr(m_TC_Num);
			HWEngine->SetOnOff(tmpIOName,ioOn);

			TCCOMM[m_TC_Num-1]->Set_Value("SV", FormatFloat("0", 0),pHigh);

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( m_Ambient_Temp + 8 > StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10 )
			{
				tmpIOName = "CHUCK_COOLING_AIR_" + IntToStr(m_TC_Num);
				HWEngine->SetOnOff(tmpIOName,ioOff);

				JData->Inc();
            }
		}
		break;

		case 2 :
		{
			TCCOMM[m_TC_Num-1]->Set_Value("RUN_STOP","1",pHigh);     // 0 : RUN, 1 : STOP
			RUN_MODE = RUN_NONE;

        	LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... stop finished");
			JData->Stop();
		}
		break;
    }
}
//---------------------------------------------------------------------------

double TclsTCSeq::Get_Process_Temp()
{
	double tmp = 0;

	if( RUN_MODE == RUN_MEA )
	{
		tmp = (Data->THERMOMETER_TEMP - Data->TC_TEMP) + (StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10) ;
	}
	else if( RUN_MODE == RUN_CAL || RUN_MODE == RUN_STOP || RUN_MODE == RUN_NONE )
	{
		tmp = StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10;
	}

	String tmp1 = FormatFloat("0.0", tmp);

	tmp = StrToFloatDef(tmp1,0);	

	return tmp;
}
//---------------------------------------------------------------------------

void TclsTCSeq::Add_TEMPData(String tmpData)
{
	TEMPList->Add(tmpData);
}
//---------------------------------------------------------------------------

bool TclsTCSeq::Get_MID_TEMPData(double Temp)
{
	TStringList* stList = new TStringList();

	String sFileName = "TC_CAL_DATA_" + IntToStr(m_TC_Num) + ".csv";

	S_TEMP_CAL_DATA* tmp1 = new S_TEMP_CAL_DATA;
	S_TEMP_CAL_DATA* tmp2 = new S_TEMP_CAL_DATA;

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\Device\\TC\\" + sFileName;

	double Reverse_Gradient_COIL = 0;
	double tmp = 0;

	//------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
	TStringList *tmpData = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;

	tmpSeparators << ',';
	//------------------------------------------------------------------

	if( FileExists(Path) == false )
	{
		//MessageDlg(sFileName + " file not found", mtError, TMsgDlgButtons() << mbOK, 0);
		return false;
	}

	stList->LoadFromFile(Path);

	for( int i = 1; i < stList->Count; i++ )   // SetTemp와 가장 가까운 큰값 구함
	{
		tmpData->Clear();
		ExtractStrings(tmpSeparators, tmpWhiteSpace, stList->Strings[i].c_str(), tmpData);

		tmp = StrToFloatDef(tmpData->Strings[1],0);

		if( tmp == Temp )
		{
			Data->TC_TEMP   = StrToFloatDef(tmpData->Strings[0],0);

			delete tmp1;
			delete tmp2;
			delete stList;
			delete tmpData;
			return true;
		}
		else if( tmp > Temp )
		{
			tmp1->TC_TEMP        = StrToFloatDef(tmpData->Strings[0],0);
			tmp1->THERMOMETER_TEMP = StrToFloatDef(tmpData->Strings[1],0);

			i = stList->Count; // for문 종료 조건
		}
		else if( i == stList->Count-1 && tmp < Temp )
		{
			delete tmp1;
			delete tmp2;
			delete stList;
			delete tmpData;
			return false;
        }
	}

	for( int i = stList->Count-1; i > 0; i-- ) // SetTemp와 가장 가까운  작은 값 구함
	{
		tmpData->Clear();
		stList->Strings[i] = Trim(stList->Strings[i]);
		ExtractStrings(tmpSeparators, tmpWhiteSpace, stList->Strings[i].c_str(), tmpData);

		tmp = StrToFloatDef(tmpData->Strings[1],0);

		if( tmp < Temp )
		{
			tmp2->TC_TEMP        = StrToFloatDef(tmpData->Strings[0],0);
			tmp2->THERMOMETER_TEMP = StrToFloatDef(tmpData->Strings[1],0);

			i = 0; // for문 종료 조건
		}
		else if( i == 1 && tmp > Temp )
		{
			delete tmp1;
			delete tmp2;
			delete stList;
			delete tmpData;
			return false;
		}
	}
	// 중간값 구함
	Reverse_Gradient_COIL = ( tmp2->TC_TEMP - tmp1->TC_TEMP ) / ( tmp2->THERMOMETER_TEMP - tmp1->THERMOMETER_TEMP );

	Data->TC_TEMP   = ( Reverse_Gradient_COIL * ( Temp - tmp1->THERMOMETER_TEMP ) ) + tmp1->TC_TEMP;

	delete tmp1;
	delete tmp2;
	delete stList;
	delete tmpData;
	return true;
}
//---------------------------------------------------------------------------

void TclsTCSeq::File_Save()
{
	String sTEMPData[2] = {"",};
	TStringList* stList = new TStringList();

	String sFileName = "TC_CAL_DATA_" + IntToStr(m_TC_Num) +".csv";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\Device\\TC\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) )
	{
		DeleteFile(Path);
	}
	
	stList->Add("TC_TEMP,THERMOMETER_TEMP,");
	
	for( int i = 0; i < TEMPList->Count; i++)
	{
		stList->Add(TEMPList->Strings[i].Trim());		
	}		

	stList->SaveToFile(Path);    // 리스트내용 파일에 저장

	delete stList;
}
//---------------------------------------------------------------------------

bool TclsTCSeq::StopChillerCheck()
{
	bool Stop = false;
	String tmpIOName = "";

	if( m_TC_Num <= 4 )
	{
		for( int i = 1; i <= 4; i++ )
		{
			tmpIOName = "CHILLER_SOL_" + IntToStr(i);

			if( HWEngine->GetOnOff(tmpIOName) == ioOn )
			{
				Stop = true;
			}
		}
	}
	else
	{
		for( int i = 5; i <= 8; i++ )
		{
			tmpIOName = "CHILLER_SOL_" + IntToStr(i);

			if( HWEngine->GetOnOff(tmpIOName) == ioOn )
			{
				Stop = true;
            }
		}
	}

	return Stop;
}
//---------------------------------------------------------------------------

void __fastcall TclsTCSeq::Emergency_TC_OFF(_JobData* JData)
{
	String tmpIOName  = "";
	String tmpJobName = "";

	switch( JData->Seq )
	{
		case 0 :
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... Emergency OFF start");
			m_Safty_Chk = false;
			RUN_MODE = RUN_NONE;

			TCCOMM[m_TC_Num-1]->Set_Value("SV",FormatFloat("0", 0),pHigh);
			JData->Inc();
		break;

		case 1 :
			if( m_Type == "HOTCHUCK" )
        	{
        		tmpJobName = "HotChuck_Calibration_" + IntToStr(m_TC_Num);
        		thScheduler->JobStop(tmpJobName);
        		tmpJobName = "HotChuck_Start_Temp_" + IntToStr(m_TC_Num);
        		thScheduler->JobStop(tmpJobName);
        		tmpJobName = "HotChuck_Stop_Temp_" + IntToStr(m_TC_Num);
        		thScheduler->JobStop(tmpJobName);

        		tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
        		HWEngine->SetOnOff(tmpIOName,ioOff);

        		tmpIOName = "CHUCK_COOLING_AIR" + IntToStr(m_TC_Num);
        		HWEngine->SetOnOff(tmpIOName,ioOff);
        	}
        	else if( m_Type == "PELTIER" )
        	{
        		tmpJobName = "Peltier_Calibration_" + IntToStr(m_TC_Num);
        		thScheduler->JobStop(tmpJobName);
        		tmpJobName = "Peltier_Start_Temp_" + IntToStr(m_TC_Num);
        		thScheduler->JobStop(tmpJobName);
        		tmpJobName = "Peltier_Stop_Temp_" + IntToStr(m_TC_Num);
        		thScheduler->JobStop(tmpJobName);

        //		tmpIOName = "CHUCK_HEATING_POWER_" + IntToStr(m_TC_Num);
        //		HWEngine->SetOnOff(tmpIOName,ioOff);
        //
        //		tmpIOName = "CHUCK_COOLING_POWER_" + IntToStr(m_TC_Num);
        //		HWEngine->SetOnOff(tmpIOName,ioOff);
        //
        //		HWEngine->SetOnOff("CHILLER_POWER",ioOff);

        		// Kevin : Thermal Chuck(Peltier) IO

        //		HWEngine->SetOnOff("CHILLER_POWER",ioOff);

//        		tmpIOName = "CHILLER_SOL_" + IntToStr(m_TC_Num);
//        		HWEngine->SetOnOff(tmpIOName,ioOff);

				tmpIOName = "BL_COOLING_SOL_" + IntToStr(m_TC_Num);
        		HWEngine->SetOnOff(tmpIOName,ioOff);

        		if( StopChillerCheck() == false )
        		{
        			if( m_TC_Num <= 4 )
        			{
        				tmpIOName = "CHILLER_PUMP_1";
        			}
        			else
        			{
        				tmpIOName = "CHILLER_PUMP_2";
        			}
        			HWEngine->SetOnOff(tmpIOName,ioOff);
        		}
			}
			JData->Inc();
		break;

		case 2 :
			LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... Emergency OFF finished");		
			JData->Stop();
		break;
	}
}

void __fastcall TclsTCSeq::InterLock_Limit_Temp(_JobData* JData)
{
	String tmpJobName = "";

	if( m_Alram_Limit_Temp <= StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10 && Alarm_Limit_Temp_Flag == false )
	{
		Alarm_Limit_Temp_Flag = true;

		LogEqp->AddLog("[T/C] No." + IntToStr(m_TC_Num) + " ... limit temperature over[ALARM]");

		tmpJobName = "Emergency_TC_OFF_" + IntToStr(m_TC_Num);
		thScheduler->JobStart(tmpJobName);
		JData->Alarm("4202");
		JData->Resume();
	}
	else if( m_Alram_Limit_Temp > StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10  )
	{
		Alarm_Limit_Temp_Flag = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TclsTCSeq::Record_TC(_JobData* JData)
{
	String tmpStr = "";

	switch( JData->Seq )
	{
		case 0 :
			tmpStr = "TC_Number, Target Temperature, Process Temperature, MVOUT";
			LogRecord->FileName = "ThermalChuck_" + IntToStr(m_TC_Num) + ".log";
			LogRecord->AddLog(tmpStr);
			JData->Inc();
		break;

		case 1 :
			JData->SetTimeOut(DataSystem->Value["Record"]["Interval"]);
			JData->Inc();
		break;

		case 2 :
			if( JData->CheckTimeOut() == true )
			{
				tmpStr = "[T/C] No." + IntToStr(m_TC_Num) + "," + FormatFloat("0.0",m_TargetTemp)
						+ " , " + FormatFloat("0.0",Process_Temp);
						//+ " , " + FormatFloat("0.0",StrToFloatDef(TMETER_COMM->Get_Value("PV"),0)/10);

				if( TCCOMM[m_TC_Num-1]->Get_Value("O_TYPE") == 0 )
				{
					tmpStr = tmpStr + " , " + FormatFloat("0.0",StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("RH_MV"),0)/10);
				}
				else
				{
					tmpStr = tmpStr + " , " + FormatFloat("0.0",StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("RC_MV"),0)/10);
				}
				
				LogRecord->FileName = "ThermalChuck_" + IntToStr(m_TC_Num) + ".log";
    			LogRecord->AddLog(tmpStr);
				JData->Dec();                          
            }
		break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TclsTCSeq::BL_Cooling_Check(_JobData* JData)
{
	String tmpIOName = "";
	tmpIOName = "BL_COOLING_SOL_" + IntToStr(m_TC_Num);
	if(StrToFloatDef(TCCOMM[m_TC_Num-1]->Get_Value("PV"),0)/10 > 70)
	{
		if(HWEngine->GetOnOff(tmpIOName) == ioOff )
		{
			HWEngine->SetOnOff(tmpIOName,ioOn);
		}
	}
	else
	{
		if(HWEngine->GetOnOff(tmpIOName) == ioOn)
		{
			HWEngine->SetOnOff(tmpIOName,ioOff);
		}
	}
}
