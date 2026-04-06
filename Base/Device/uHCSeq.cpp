//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uHCSeq.h"

#include <memory>         // INI Files
#include <IniFiles.hpp>
#include <Math.h>

#include "uLogCommon.h"
#include "uHWCommon.h"
#include "uHWEngineObject.h"

#include "uHCComm.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsHCSeq* HCSeq[MAX_HC];
//---------------------------------------------------------------------------

__fastcall TclsHCSeq::TclsHCSeq(int idx)
{
	Index = idx;

	m_Safty_Chk = false;
	m_Alarm_Limit_Temp_Flag = false;
	m_Alarm_Air_Flow_Limit_Flag = false;

	RUN_MODE = RUN_NONE;

	CalData = new S_STREAM_CAL_DATA;

	CalData->COIL_TEMP        = 0;
	CalData->THERMOMETER_TEMP = 0;
	CalData->STABLE_TIME      = 0;

	switch( Index )
	{
		case 1 :	HeadName = "FL";	break;
		case 2 :	HeadName = "FR";	break;
		case 3 :	HeadName = "RL";	break;
		case 4 :	HeadName = "RR";	break;

		case 5 :         //Shinbh	20200908	:	[add] Box Temp
			HeadName = "TEMP_PID";
		break;
	}

	ReadInfo();

	HCCOMM[Index-1]->COMM_USE = true;

	String tmpJobName = "";

	tmpJobName = HeadName + "_HCMEA";
	JobDataList->Add(tmpJobName , jbl10 , &Start_Temp        );
	tmpJobName = HeadName + "_HCMEASTOP";
	JobDataList->Add(tmpJobName , jbl10 , &Stop_Temp         );

	tmpJobName = HeadName + "_HC_InterLock_Limit_Temp";
	JobDataList->Add(tmpJobName , jbl1 , &InterLock_Limit_Temp );
	JobDataList->Start(tmpJobName);

	// Kevin Add 2015.01.05 : Air Flow Limit Check
	tmpJobName = HeadName + "_HC_InterLock_Air_Flow_Limit";
	JobDataList->Add(tmpJobName , jbl1 , &InterLock_Air_Flow_Limit );
}
//---------------------------------------------------------------------------

__fastcall TclsHCSeq::~TclsHCSeq()
{
	String IOName = "";

	IOName = HeadName + "_HEATING_SOL";
	if( HWEngine->IOExist[IOName] == true )	HWEngine->OnOff[IOName] = ioOff;
	IOName = HeadName + "_TS_POWER";
	if( HWEngine->IOExist[IOName] == true )	HWEngine->OnOff[IOName] = ioOff;

	if( CalData )     delete CalData;
}
//---------------------------------------------------------------------------

void TclsHCSeq::ReadInfo()
{
	String  sFileName;           //Shinbh	20200908	:	[add] Box Temp
	if( Index == 5)   { sFileName = HeadName + ".ini";   }
	else			  { sFileName = "HC_PID_" + HeadName + ".ini";   }

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\HC\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	m_Ambient_Temp         	= IniFile->ReadFloat( "PID" , "AMBIENT TEMP"      , 0 );
	m_Alram_Limit_Temp		= IniFile->ReadFloat( "PID" , "ALARM_LIMIT_TEMP"  , 0 );

	m_Coil_Max_Temp 	    = IniFile->ReadFloat( "PID" , "COIL_MAX_TEMP"	  , 0 );
	m_Coil_Min_Temp     	= IniFile->ReadFloat( "PID" , "COIL_MIN_TEMP"	  , 0 );
	m_Stage_Max_Temp 	    = IniFile->ReadFloat( "PID" , "STAGE_MAX_TEMP"    , 0 );
	m_Stage_Min_Temp     	= IniFile->ReadFloat( "PID" , "STAGE_MIN_TEMP"    , 0 );
	m_Safe_Temp_Range   	= IniFile->ReadFloat( "PID" , "SAFE_RANGE"        , 0 );

	m_StopSafeTime          = IniFile->ReadFloat( "PID" , "STOP_SAFE_TIME"    , 0 );
}
//---------------------------------------------------------------------------

void __fastcall TclsHCSeq::Start_Temp(_JobData* JData)
{
	double tmpGap = 0;
	String IOName = "";

	switch( JData->Seq )
	{
		case 0 :
		{
			// Kevin Modify 2015.07.10 : CSOT T3 TEG 1,2호기 차이때문에 IO 존재 유무 확인 코드 삽입
			IOName = HeadName + "_TS_POWER";
			if( HWEngine->IOExist[IOName] == false )
			{
				JData->Stop();
				return;
			}

			LogEqp->AddLog("[T/S] " + HeadName + "Head ... run : " + FloatToStr(TargetTemp) + " 'C start");

			MeaStableTime_Stamp = Now();

			m_Safty_Chk = false;
			HCCOMM[Index-1]->Safty_Chk = false;

			if( m_Alarm_Limit_Temp_Flag == true )
			{
				if( Index == 1 ) 		JData->Alarm("4021");
				else if( Index == 2 ) 	JData->Alarm("4022");
				else if( Index == 3 ) 	JData->Alarm("4023");
				else if( Index == 4 ) 	JData->Alarm("4024");
				else if( Index == 5 ) 	JData->Alarm("4025");
				else if( Index == 6 ) 	JData->Alarm("4026");

				JData->Stop();
				LogEqp->AddLog("[T/S] " + HeadName + "Head ... limit temperature over[ALARM]");
				break;
			}

			RUN_MODE = RUN_MEA;

			ReadInfo();

			CalData->THERMOMETER_TEMP = TargetTemp;

			if( Get_MID_TEMPData(TargetTemp) == false )
			{
				CalData->COIL_TEMP = TargetTemp;
				CalData->STABLE_TIME = 300000;
			}

			// Kevin Add 2015.01.05 : Air Flow Limit Check
			String tmpJobName = HeadName + "_HC_InterLock_Air_Flow_Limit";
			JobDataList->Stop(tmpJobName);

			// Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
				if( m_HC_Type == "STAGE" )
				{
					CalData->STABLE_TIME = 5000;  // 시뮬레이션시 동작시간 줄이기위해서 5초만.
				}
				else if( m_HC_Type == "GLASS" )
				{
					CalData->STABLE_TIME = 10000;  // 시뮬레이션시 동작시간 줄이기위해서 10초만.
				}
			}

			LogEqp->AddLog("[T/S] " + HeadName + "Head ... \ time : " + FloatToStr(CalData->STABLE_TIME/1000) + " sec" );

//			HCCOMM[Index-1]->Set_Value("RUN_STOP","0",pHigh);     // 0 : RUN, 1 : STOP

			JData->Inc();
		}
		break;

		case 1 :
		{
			IOName = HeadName + "_HEATING_SOL";
			HWEngine->OnOff[IOName] = ioOn;
			IOName = HeadName + "_TS_POWER";
			HWEngine->OnOff[IOName] = ioOn;

			 // Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
			    IOName = "AIR_FLOW_LIMIT_" + HeadName;
				HWEngine->OnOff[IOName] = ioOn;
			}

			HCCOMM[Index-1]->Set_Value("SV", FormatFloat("0", CalData->COIL_TEMP*10),pHigh);

			JData->SetTimeOut( CalData->STABLE_TIME * 2 );

			// Kevin Add 2015.01.05 : Air Flow Limit Check
			String tmpJobName = HeadName + "_HC_InterLock_Air_Flow_Limit";
			JobDataList->Start(tmpJobName);

			JData->Inc();
		}
		break;

		case 2:
			tmpGap = fabs(CalData->COIL_TEMP - (StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10));

			if( tmpGap <= m_Safe_Temp_Range )
			{
				m_Start_Time = GetCurrentTime();
				JData->Inc();
			}

			if( JData->CheckTimeOut() == true )
			{
				IOName = HeadName + "_HEATING_SOL";
				HWEngine->OnOff[IOName] = ioOn;
				IOName = HeadName + "_TS_POWER";
				HWEngine->OnOff[IOName] = ioOff;

				switch( Index )
				{
					case 1 : JData->Alarm("4009");  break;
					case 2 : JData->Alarm("4010");  break;
					case 3 : JData->Alarm("4011");  break;
					case 4 : JData->Alarm("4012");  break;
					case 5 : JData->Alarm("4013");  break;
					case 6 : JData->Alarm("4014");  break;
				}
				break;
			}

			// Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
				JData->Seq++;
				break;
            }
		break;

		case 3 :
		{
			tmpGap = fabs(CalData->COIL_TEMP - (StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10));

			if( JData->CheckTimeOut() == true )
			{
				IOName = HeadName + "_HEATING_SOL";
				HWEngine->OnOff[IOName] = ioOn;
				IOName = HeadName + "_TS_POWER";
				HWEngine->OnOff[IOName] = ioOff;

				switch( Index )
				{
					case 1 : JData->Alarm("4009");  break;
					case 2 : JData->Alarm("4010");  break;
					case 3 : JData->Alarm("4011");  break;
					case 4 : JData->Alarm("4012");  break;
					case 5 : JData->Alarm("4013");  break;
					case 6 : JData->Alarm("4014");  break;
				}
				break;
			}

			// Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
				if( GetCurrentTime() - m_Start_Time > CalData->STABLE_TIME )
				{
					MeaStableTime = Now() - MeaStableTime_Stamp;
					HCCOMM[Index-1]->Safty_Chk = false;
					LogEqp->AddLog("[T/S] " + HeadName + "Head ... STABLE TIME : " + FormatDateTime("NN:SS:ZZZ",MeaStableTime));
					JData->Stop();
					break;
                }
			}

			if( tmpGap <= m_Safe_Temp_Range && GetCurrentTime() - m_Start_Time > CalData->STABLE_TIME )
			{
				m_Safty_Chk = true;
				MeaStableTime = Now() - MeaStableTime_Stamp;
				HCCOMM[Index-1]->Safty_Chk = false;
				LogEqp->AddLog("[T/S] " + HeadName + "Head ... STABLE TIME : " + FormatDateTime("NN:SS:ZZZ",MeaStableTime));

				JData->Stop();
//				JData->Inc();
			}
		}
		break;

//		case 3 :
//		{
//			tmpGap = fabs(Data->COIL_TEMP - (StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10));
//
//			if( tmpGap <= m_Safe_Temp_Range && GetCurrentTime() - m_Start_Time > CalData->STABLE_TIME )
//			{
//				m_Safty_Chk = true;
//			}
//			else
//			{
//				m_Safty_Chk = false;
//			}
//		}
//		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TclsHCSeq::Stop_Temp(_JobData* JData)
{
	String tmpJobName = "";
	String IOName = "";

	switch( JData->Seq )
	{
		case 0 : //ondo down
		{
			// Kevin Modify 2015.07.10 : CSOT T3 TEG 1,2호기 차이때문에 IO 존재 유무 확인 코드 삽입
			IOName = HeadName + "_TS_POWER";
			if( HWEngine->IOExist[IOName] == false )
			{
				JData->Stop();
				return;
            }

			LogEqp->AddLog("[T/S] " + HeadName + "Head ... stop start");

			if( m_Alarm_Limit_Temp_Flag == true )
			{
				JData->Stop();
				LogEqp->AddLog("[T/S] " + HeadName + "Head ... limit temperature over[ALARM]");
				break;
			}

			tmpJobName = HeadName + "_HCMEA";
			JobDataList->Stop(tmpJobName);

			RUN_MODE = RUN_STOP;

			m_Safty_Chk = false;

			// Kevin Add 2015.01.05 : Air Flow Limit Check
			String tmpJobName = HeadName + "_HC_InterLock_Air_Flow_Limit";
			JobDataList->Stop(tmpJobName);

			HCCOMM[Index-1]->Set_Value("SV",FormatFloat("0", m_Ambient_Temp*10),pHigh);

			if( StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10 < m_Ambient_Temp + 15 )
			{
				JData->Seq = 4;
				break;
			}

			JData->Inc();
		}
		break;

		case 1 :
		{
			IOName = HeadName + "_HEATING_SOL";
			HWEngine->OnOff[IOName] = ioOn;
			IOName = HeadName + "_TS_POWER";
			HWEngine->OnOff[IOName] = ioOff;

			// Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
				// Kevin Simulation Mode
    			IOName = "AIR_FLOW_LIMIT_" + HeadName;
    			HWEngine->OnOff[IOName] = ioOn;
			}

			// Kevin Add 2015.01.05 : Air Flow Limit Check
			String tmpJobName = HeadName + "_HC_InterLock_Air_Flow_Limit";
			JobDataList->Start(tmpJobName);
			JData->Inc();

			JData->SetTimeOut(120000);
        }
		break;

		case 2 :
		{
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
				JData->SetTimeOut(m_StopSafeTime);

				JData->Inc();
				break;
			}

			if( JData->CheckTimeOut() == true )
			{
				IOName = HeadName + "_HEATING_SOL";
				HWEngine->OnOff[IOName] = ioOn;
				IOName = HeadName + "_TS_POWER";
				HWEngine->OnOff[IOName] = ioOff;

				switch( Index )
				{
					case 1 : JData->Alarm("4009");  break;
					case 2 : JData->Alarm("4010");  break;
					case 3 : JData->Alarm("4011");  break;
					case 4 : JData->Alarm("4012");  break;
					case 5 : JData->Alarm("4013");  break;
					case 6 : JData->Alarm("4014");  break;
				}
				break;
			}

			if( StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10 < m_Ambient_Temp + 15 )
			{
				JData->SetTimeOut(m_StopSafeTime);

				JData->Inc();
			}
		}
		break;

		case 3 :
		{
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
			    if( JData->CheckTimeOut() == true )
				{
					JData->Inc();
					break;
				}
            }
			if( StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10 < m_Ambient_Temp + 15 )
			{
				if( JData->CheckTimeOut() == true )
				{
					JData->Inc();
				}
			}
		}
		break;

		case 4 :
		{
			HCCOMM[Index-1]->Set_Value("SV",FormatFloat("0", 0),pHigh);

			JData->Inc();
		}
		break;

		case 5 :
		{
			// Kevin Add 2015.01.05 : Air Flow Limit Check
			String tmpJobName = HeadName + "_HC_InterLock_Air_Flow_Limit";
			JobDataList->Stop(tmpJobName);

			IOName = HeadName + "_HEATING_SOL";
			HWEngine->OnOff[IOName] = ioOff;
			IOName = HeadName + "_TS_POWER";
			HWEngine->OnOff[IOName] = ioOff;

			 // Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
			    IOName = "AIR_FLOW_LIMIT_" + HeadName;
				HWEngine->OnOff[IOName] = ioOff;
			}

//			HCCOMM[Index-1]->Set_Value("RUN_STOP","1",pHigh);     // 0 : RUN, 1 : STOP
			RUN_MODE = RUN_NONE;
            HCCOMM[Index-1]->Safty_Chk = false;
			LogEqp->AddLog("[T/S] " + HeadName + "Head ... stop finished");
			JData->Stop();
		}
		break; 
	}
}
//---------------------------------------------------------------------------

double TclsHCSeq::Get_Process_Temp()
{
	double tmp = 0;

	if( RUN_MODE == RUN_MEA )
	{
		tmp = (CalData->THERMOMETER_TEMP - CalData->COIL_TEMP) + (StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10) ;
		//tmp = CalData->COIL_TEMP * ( CalData->THERMOMETER_TEMP / (StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10) );
	}
	else if( RUN_MODE == RUN_CAL )
	{
//		tmp = StrToFloatDef(TMETER_COMM->Get_Value("PV"),0)/10;
	}
	else if( RUN_MODE == RUN_STOP )
	{
		tmp = StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10;
	}
	else if( RUN_MODE == RUN_NONE )
	{
		tmp = (StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10);
	}

	String tmp1 = FormatFloat("0.0", tmp);

	tmp = StrToFloatDef(tmp1,0);

	return tmp;
}
//---------------------------------------------------------------------------

bool TclsHCSeq::Get_MID_TEMPData(double TargetTemp)
{
	TStringList* stList = new TStringList();

	String sFileName = HeadName + "_HC_CALDATA_" + m_HC_Type + ".csv";

	S_STREAM_CAL_DATA* tmp1 = new S_STREAM_CAL_DATA;
	S_STREAM_CAL_DATA* tmp2 = new S_STREAM_CAL_DATA;

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\HC\\" + sFileName;

	double Reverse_Gradient_COIL = 0;
	double Reverse_Gradient_TIME = 0;

	//------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
	TStringList *tmpData = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;

	tmpSeparators << ',';
	//------------------------------------------------------------------

	if( FileExists(Path) == false )
	{
		delete tmp1;
		delete tmp2;
		delete stList;
		return false;
	}

	stList->LoadFromFile(Path);

	for( int i = 1; i < stList->Count; i++ )   // SetTemp와 가장 가까운 큰값 구함
	{
		tmpData->Clear();
		ExtractStrings(tmpSeparators, tmpWhiteSpace, stList->Strings[i].c_str(), tmpData);

		if( StrToFloatDef(tmpData->Strings[1],0) == TargetTemp )
		{
			CalData->COIL_TEMP   = StrToFloatDef(tmpData->Strings[0],0);
			CalData->STABLE_TIME = StrToFloatDef(tmpData->Strings[2],0);

			delete tmp1;
			delete tmp2;
			delete stList;
			delete tmpData;
			return true;
		}
		else if( StrToFloatDef(tmpData->Strings[1],0) > TargetTemp )
		{
			tmp1->COIL_TEMP        = StrToFloatDef(tmpData->Strings[0],0);
			tmp1->THERMOMETER_TEMP = StrToFloatDef(tmpData->Strings[1],0);
			tmp1->STABLE_TIME      = StrToFloatDef(tmpData->Strings[2],0);

			i = stList->Count; // for문 종료 조건
		}
		else if( i == stList->Count-1 && StrToFloatDef(tmpData->Strings[1],0) < TargetTemp )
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

		if( StrToFloatDef(tmpData->Strings[1],0) < TargetTemp )
		{
			tmp2->COIL_TEMP        = StrToFloatDef(tmpData->Strings[0],0);
			tmp2->THERMOMETER_TEMP = StrToFloatDef(tmpData->Strings[1],0);
			tmp2->STABLE_TIME      = StrToFloatDef(tmpData->Strings[2],0);

			i = 0; // for문 종료 조건
		}
		else if( i == 1 && StrToFloatDef(tmpData->Strings[1],0) > TargetTemp )
		{
			delete tmp1;
			delete tmp2;
			delete stList;
			delete tmpData;
			return false;
		}
	}
	// 중간값 구함
	Reverse_Gradient_COIL = ( tmp2->COIL_TEMP - tmp1->COIL_TEMP ) / ( tmp2->THERMOMETER_TEMP - tmp1->THERMOMETER_TEMP );
	Reverse_Gradient_TIME = ( tmp2->STABLE_TIME  - tmp1->STABLE_TIME  ) / ( tmp2->THERMOMETER_TEMP - tmp1->THERMOMETER_TEMP );

	CalData->COIL_TEMP   = ( Reverse_Gradient_COIL * ( TargetTemp - tmp1->THERMOMETER_TEMP ) ) + tmp1->COIL_TEMP;
	CalData->STABLE_TIME =  ( Reverse_Gradient_TIME  * ( TargetTemp - tmp1->THERMOMETER_TEMP  ) ) + tmp1->STABLE_TIME;

	delete tmp1;
	delete tmp2;
	delete stList;
	delete tmpData;
	return true;
}
//---------------------------------------------------------------------------

void __fastcall TclsHCSeq::InterLock_Limit_Temp(_JobData* JData)
{
	String tmpJobName = "";
	String IOName = "";

	if( m_Alram_Limit_Temp <= StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10 && m_Alarm_Limit_Temp_Flag == false )
	{
		m_Alarm_Limit_Temp_Flag = true;

		m_Safty_Chk = false;
		RUN_MODE = RUN_NONE;

		HCCOMM[Index-1]->Set_Value("SV",FormatFloat("0", 0),pHigh);

		tmpJobName = HeadName + "_HCMEA";
		JobDataList->Stop(tmpJobName);
		tmpJobName = HeadName + "_HCMEASTOP";
		JobDataList->Stop(tmpJobName);

		IOName = HeadName + "_HEATING_SOL";
		HWEngine->OnOff[IOName] = ioOn;
		IOName = HeadName + "_TS_POWER";
		HWEngine->OnOff[IOName] = ioOff;

		LogEqp->AddLog("[T/S] " + HeadName + " Head ... limit temperature over[ALARM]");

		switch( Index )
		{
			case 1 : JData->Alarm("4015"); JData->Resume(); break;
			case 2 : JData->Alarm("4016"); JData->Resume(); break;
			case 3 : JData->Alarm("4017"); JData->Resume(); break;
			case 4 : JData->Alarm("4018"); JData->Resume(); break;
//			case 5 : JData->Alarm("4019"); JData->Resume(); break;
//			case 6 : JData->Alarm("4020"); JData->Resume(); break;
		}
	}
	else if( m_Alram_Limit_Temp > StrToFloatDef(HCCOMM[Index-1]->Get_Value("PV"),0)/10 )
	{
		m_Alarm_Limit_Temp_Flag = false;
	}
}
//---------------------------------------------------------------------------

// Kevin Add 2015.01.05 : Air Flow Limit Check
void __fastcall TclsHCSeq::InterLock_Air_Flow_Limit(_JobData* Data)
{
	String tmpJobName = "";
	String IOName = "";

	String AirFlowIOName = "AIR_FLOW_LIMIT_" + HeadName;
	_IOOnOff AirFlowIO = HWEngine->OnOff[AirFlowIOName];

	switch( Data->Seq )
	{
		case 0 :
			if( AirFlowIO == ioOff )
			{
				m_Alarm_Air_Flow_Limit_Flag = false;
				Data->SetTimeOut(5000);
				Data->Inc();
			}
		break;

		case 1 :
			if( Data->CheckTimeOut() == false ) break;

			if( AirFlowIO == ioOff )
			{
				if( m_Alarm_Air_Flow_Limit_Flag == false )
				{
				    m_Alarm_Air_Flow_Limit_Flag = true;

					switch( Index )
					{
						case 1 : Data->Alarm("4021"); Data->Resume(); break;
						case 2 : Data->Alarm("4022"); Data->Resume(); break;
						case 3 : Data->Alarm("4023"); Data->Resume(); break;
						case 4 : Data->Alarm("4024"); Data->Resume(); break;
						case 5 : Data->Alarm("4025"); Data->Resume(); break;
						case 6 : Data->Alarm("4026"); Data->Resume(); break;
					}

				    tmpJobName = HeadName + "_HCMEA";
					JobDataList->Stop(tmpJobName);
					tmpJobName = HeadName + "_HCMEASTOP";
				    JobDataList->Stop(tmpJobName);

				    IOName = HeadName + "_HEATING_SOL";
				    HWEngine->OnOff[IOName] = ioOn;
				    IOName = HeadName + "_TS_POWER";
					HWEngine->OnOff[IOName] = ioOff;

					LogEqp->AddLog("[T/S] " + HeadName + " Head ... Air Flow Limit Occur[ALARM]");
				}
			}
			else
			{
				Data->Seq--;
			}
		break;
	}
}
//---------------------------------------------------------------------------

