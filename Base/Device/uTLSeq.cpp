//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uTLSeq.h"

#include <math.h>
#include <IniFiles.hpp>

#include "uLogCommon.h"
#include "uHWEngineObject.h"
#include "uHWCommon.h"

#include "uTLComm.h"
#include "uTLMeacomm.h"
#include "uCommon.h"
//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsTLSeq* TLSeq[MAX_TL];

__fastcall TclsTLSeq::TclsTLSeq(int Head)
{
	m_HeadNum  = Head;

	switch( m_HeadNum )
	{
		case 1 : HeadName = "FL"; break;
		case 2 : HeadName = "FR"; break;
		case 3 : HeadName = "RL"; break;
		case 4 : HeadName = "RR"; break;
	}

//	RUN_TYPE = e_RUN_ENG;
//	RUN_TYPE = e_RUN_LUX;
	RUN_TYPE = e_RUN_NIT;

	m_WL = "WHITE";  // Init WL Data

	ReadInfo();

	m_Safty_Chk = false;

	RUN_MODE  = RUN_NONE;

	NOW_STEP  = STEP_NONE;
	PREV_STEP = STEP_NONE;

	String tmpJobName = "";
	tmpJobName = "TL_BitRangeSearch_" + HeadName;
	JobDataList->Add(tmpJobName, jbl10, &BitRange_Search);
	tmpJobName = "TL_Calibration_" + HeadName;
	JobDataList->Add(tmpJobName, jbl10, &Calibration_Sequence);
	tmpJobName = "TL_Measurement_" + HeadName;
	JobDataList->Add(tmpJobName, jbl10, &Measurement_Sequence);
	tmpJobName = "TL_Stop_" + HeadName;
	JobDataList->Add(tmpJobName, jbl10, &TL_Stop);

	// JJangse 2018.06.14 : TL Modify
	tmpJobName = HeadName+"_TLMEA";
	JobDataList->Add(tmpJobName, jbl10, &TL_Start);
//	JobDataList->Add(tmpJobName, jbl10, &Measurement_Sequence);

	JobDataList->Add("FL_TLMEASTOP", jbl10, &FL_TLMEASTOP);
	JobDataList->Add("FR_TLMEASTOP", jbl10, &FR_TLMEASTOP);
	JobDataList->Add("RL_TLMEASTOP", jbl10, &RL_TLMEASTOP);
	JobDataList->Add("RR_TLMEASTOP", jbl10, &RR_TLMEASTOP);
	//------------------------------------

//	InitTLBoard();

	TL_DataList = NULL;
	Data        = NULL;

	TL_DataList = new TList;
}

__fastcall TclsTLSeq::~TclsTLSeq()
{
//	if( mIOName != "" ) HWEngine->OnOff[mIOName] = ioOff;
	InitData();

	if( TL_DataList ) delete TL_DataList;

	RUN_MODE = RUN_NONE;

	TLSeq[m_HeadNum-1] = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TclsTLSeq::TL_Stop(_JobData* JData)
{
	String tmpJobName = "";

	switch( JData->Seq )
	{
		case 0 :
		{
			m_Safty_Chk = false;

			if( RUN_MODE == RUN_CAL )
        	{
				tmpJobName = "TL_BitRangeSearch_" + HeadName;
				JobDataList->Stop(tmpJobName);
				tmpJobName = "TL_Calibration_" + HeadName;
				JobDataList->Stop(tmpJobName);
			}
        	else if( RUN_MODE == RUN_MEA )
        	{
				tmpJobName = "TL_Measurement_" + HeadName;
				JobDataList->Stop(tmpJobName);
			}

			JData->Inc();
		}
		break;

		case 1 :
		{
			TLCOMM[m_HeadNum-1]->Set_Value("SET_MODE", "1", pHigh);         // Auto Mode로 변경
			TLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", 0, pHigh);  // Target Sensor값을 0으로 변경하여 동작 종료.
			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", 0, pHigh);


//			HWEngine->OnOff["HEAD1_TL_RED"] = ioOff;
//			HWEngine->OnOff["HEAD1_TL_GREEN"] = ioOff;
//			HWEngine->OnOff["HEAD1_TL_BLUE"] = ioOff;
//			HWEngine->OnOff["HEAD1_TL_WHITE"] = ioOff;
            HWEngine->OnOff[mIOName] = ioOff;
			RUN_MODE  = RUN_NONE;

			LogEqp->AddLog("[T/L] No." + HeadName + "... stop");
			JData->Stop();
        }
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TclsTLSeq::BitRange_Search(_JobData* JData)
{
	String tmpJobName   = "TL_Calibration_" + HeadName;

	double tmpValue = 0;
	double tmpSafeSnrRange = 0;
	double tmpSum = 0;

	float tmpPV = 0;

	if( COMPORT->MSG_COUNT[TLCOMM[m_HeadNum-1]->CTRL->PortName] == 0 )
	{
		TLCOMM[m_HeadNum-1]->AlwaysCommand();
	}

	tmpPV = StrToFloatDef(TL_MEACOMM[m_HeadNum-1]->Get_Value("PV"),0);

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/L] No." + HeadName + "... search bit_range start");

			m_NowBIT = 0;
			//m_NowBIT = 1;

			JData->Inc();
        }
		break;

		case 1 :
		{
			NOW_STEP  = STEP_NONE;
			PREV_STEP = STEP_NONE;

			m_StepPower = PID.StepPower;

			JData->Inc();
		}
		break;

		case 2 :
		{
			TLCOMM[m_HeadNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

			JData->SetTimeOut(PID.PowerDelay*2);

			JData->Inc();
		}
		break;

		case 3 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;
		
		case 4 :
		{
			Get_Power("BIT");

			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

			JData->SetTimeOut(PID.PowerDelay*2);

			JData->Inc();
		}
		break;

		case 5 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 6 :
		{
			//PID.MaxSensorRange = 53000
			//tmpSafeSnrRange = 530
			tmpSafeSnrRange = PID.MaxSensorRange * 0.01;

			if( HWCommon->Simulation == true )
			{
				JData->SetTimeOut(PID.SafeTime);
				JData->Inc();
				break;
			}

			tmpSum = fabs(StrToFloatDef(TLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) - PID.MaxSensorRange);
			LogEqp->AddLog("[tmpSafeSnrRange]-" + FloatToStr(tmpSafeSnrRange) + ",[tmpSum]-" + FloatToStr(tmpSum) );

			if( fabs(StrToFloatDef(TLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) - PID.MaxSensorRange) <=  tmpSafeSnrRange )
			{
				LogEqp->AddLog("tmpSafeSnrRange >= tmpSum ------------- SafetySucc1");
				JData->SetTimeOut(PID.SafeTime);
				JData->Seq = 9;
			}
			else if( (PID.EndENG <= tmpPV ) )
				 // || (PID.EndENG + PID.MaxSafeENGRange >= tmpPV ) ) //PID.MaxSafeENGRange=5
			{
				LogEqp->AddLog("[PID.EndENG]-" + FloatToStr(PID.EndENG) + ",[tmpPV]-" + FloatToStr(tmpPV) + "-SafetySucc2");
				JData->SetTimeOut(PID.SafeTime);
				JData->Seq = 9;
			}
			else if( PID.EndPower == m_NowPower )
			{
				LogEqp->AddLog("[PID.EndPower]=" + FloatToStr(PID.EndPower) + "==[m_NowPower]=" + FloatToStr(m_NowPower) +"-SafetySucc3");
				JData->SetTimeOut(PID.SafeTime);
				JData->Seq = 9;
			}
			else if( m_NowPower == 0 )
			{
				LogEqp->AddLog("m_NowPower=0");
				JData->SetTimeOut(PID.SafeTime);
				JData->Seq = 9;
			}
			else
			{
				JData->Seq = 4;
            }
		}
		break;

		case 7 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 8 :
		{
			if( HWCommon->Simulation == true )
			{
				JData->Inc();
				break;
			}
			tmpSafeSnrRange = PID.MaxSensorRange * 0.01;

			if( fabs(StrToFloatDef(TLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) - PID.MaxSensorRange) <=  tmpSafeSnrRange )
			{
				JData->Inc();
			}
			else if( (PID.EndENG <= tmpPV)
					&& (PID.EndENG + PID.MaxSafeENGRange >= tmpPV) )
			{
				JData->Inc();
			}
			else if( PID.EndPower == m_NowPower )
			{
				JData->Inc();
			}
			else if( m_NowPower == 0 )
			{
             	JData->Inc();
            }
			else
			{
				JData->Seq = 4;
			}
		}
		break;

		case 9 :
		{
			tmpValue = tmpPV;
			if( HWCommon->Simulation == false ) tmpValue = (int)(tmpValue / PID.Unit) * PID.Unit;

//			if( m_NowBIT == 3 && tmpValue < PID.EndENG && HWCommon->Simulation == false )
//			{
//				LogEqp->AddLog("[T/L] No." + HeadName + "... cannot reach to maximum unit.[ERROR]");
//				JData->Seq = 99;
//				break;
//			}

//			if( tmpValue < 100 )
//			{
//				tmpValue = 100;
//			}
			PID.TurningPoint_ENG[m_NowBIT] = tmpValue;

			switch( m_NowBIT )
			{
				case 0 : LogEqp->AddLog("[T/L] No." + HeadName + "... search bit_range(LOW) - success");   break;
				case 1 : LogEqp->AddLog("[T/L] No." + HeadName + "... search bit_range(MID) - success");   break;
				case 2 : LogEqp->AddLog("[T/L] No." + HeadName + "... search bit_range(HIGH1) - success"); break;
				case 3 : LogEqp->AddLog("[T/L] No." + HeadName + "... search bit_range(HIGH2) - success"); break;
			}

			LogEqp->AddLog("tmpValue : " + FloatToStr(tmpValue));
			//if( HWCommon->Simulation && m_NowBIT == 3 )
			if( m_NowBIT == 3 )
			{
				JData->Inc();
				break;
			}

			if( tmpValue >= PID.EndENG )
			{
				for( int i = m_NowBIT+1; i < 4; i++ )
				{
					switch( i )
					{
						case 1 : LogEqp->AddLog("[T/L] No." + HeadName + "... search bit_range(MID) - success");   break;
						case 2 : LogEqp->AddLog("[T/L] No." + HeadName + "... search bit_range(HIGH1) - success"); break;
						case 3 : LogEqp->AddLog("[T/L] No." + HeadName + "... search bit_range(HIGH2) - success"); break;
					}
					PID.TurningPoint_ENG[i] = tmpValue;
				}

				JData->Inc();
			}
			else
			{      				
				Get_Power("BIT");
                m_NowBIT++;
				JData->Seq = 1;
			}
		}
		break;

		case 10 :
		{
			SaveBitRangeData();

			JData->Seq = 100;
		}
		break;

		case 99 :   // Alarm Seq
		{
			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);
//			HWEngine->OnOff[mIOName] = ioOff;

			RUN_MODE = RUN_NONE;

//			TLCOMM[m_HeadNum-1]->COMM_USE = false;

			JData->Alarm("4004");
        }
		break;

		case 100 :
		{
			NOW_STEP  = STEP_NONE;
			PREV_STEP = STEP_NONE;

			m_NowPower  = PID.StartPower;
			m_NowBIT = 0;

        	LogEqp->AddLog("[T/L] No." + HeadName + "... search bit_range finished");
			JData->Stop();
		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsTLSeq::Calibration_Sequence(_JobData* JData)
{
	String tmpJobName   = "TL_BitRangeSearch_" + HeadName;

	double tmpSafeRange = 0;
	double tmpNowPV     = 0;

	float tmpPV = 0;
	tmpPV = StrToFloatDef(TL_MEACOMM[m_HeadNum-1]->Get_Value("PV"),0);

	// Kevin 2013.04.08 : Calibration시 통신 속도를 맞추기 위해서 추가.
	// GLR의 경우 여러개의 Top Light에서 동시에 Read Command가 나가기때문에 통신이 느리므로
	// 이를 정지 시켜놓고, Calibration할 Top Light Command만 나가도록 수정
//	if( COMPORT->MSG_COUNT[TLCOMM[m_HeadNum-1]->CTRL->PortName] == 0 )
//	{
//		TLCOMM[m_HeadNum-1]->AlwaysCommand();
//	}

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/L] No." + HeadName + "... calibration start");
//			JobDataList->Stop("ALWAYS_COMM_LIGHT");
//			HWEngine->OnOff["HEAD1_TL_RED"] = ioOff;
//			HWEngine->OnOff["HEAD1_TL_GREEN"] = ioOff;
//			HWEngine->OnOff["HEAD1_TL_BLUE"] = ioOff;
//			HWEngine->OnOff["HEAD1_TL_WHITE"] = ioOff;
//			HWEngine->OnOff[mIOName] = ioOff;
//			for(int i = 0; i < 4 ; i++)
//			{
//				String ioR = "HEAD" + IntToStr(i+1) + "_TL_R";
//				String ioG = "HEAD" + IntToStr(i+1) + "_TL_G";
//				String ioB = "HEAD" + IntToStr(i+1) + "_TL_B";
//				String ioW = "HEAD" + IntToStr(i+1) + "_TL_W";
//				HWEngine->OnOff[ioR] = ioOff;
//				HWEngine->OnOff[ioG] = ioOff;
//				HWEngine->OnOff[ioB] = ioOff;
//				HWEngine->OnOff[ioW] = ioOff;
//			}
//
//			if( m_WL == "R" ) 		{ s_WL = "625";	}
//			else if( m_WL == "G" ) 	{ s_WL = "525";	}
//			else if( m_WL == "B" ) 	{ s_WL = "450";	}

            HWEngine->OnOff["ILLUMINATOR"] = ioOff;
			ReadInfo();
			JData->Inc();
		break;

		case 1 :

			RUN_MODE   = RUN_CAL;

			NOW_STEP  = STEP_NONE;
			PREV_STEP = STEP_NONE;

			TLCOMM[m_HeadNum-1]->COMM_USE  = true;

			// Kevin tmp
//			DEVICE_MNG->MEA_NAME = TL_MEACOMM->CTRL->Name;
//			JobDataList->Start("ALWAYS_MEACOMM");

			m_NowPower = PID.StartPower;

			m_NowENG   = 0;

			JobDataList->Start("MeasureAllOff");
//			LogEqp->AddLog("--mIOName="+mIOName);
			HWEngine->OnOff[mIOName] = ioOn;
			JData->Inc();
		}
		break;

		case 2 :
		{
			TLCOMM[m_HeadNum-1]->Set_Value("SET_MODE" , "0", pHigh);
			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);

			TLCOMM[m_HeadNum-1]->Set_Value("SET_SAFE_COUNT" , IntToStr(iSafeCnt), pHigh);
			TLCOMM[m_HeadNum-1]->Set_Value("SET_POW_LEVEL"  , IntToStr(iPowl), pHigh);

			if( m_WL != "WHITE" )
			{
				TL_MEACOMM[m_HeadNum-1]->Set_Value("SET_WL" , m_WL, pHigh);
				TL_MEACOMM[m_HeadNum-1]->Set_Value("SET_SCALE", "", pHigh);
			}
			JData->SetTimeOut(1000);
			JData->Inc();
		}
		break;

		case 3 :
		{
			if( HWCommon->Simulation )
			{
				JData->Inc();
				break;
			}
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq--;
				break;
			}

			if( TLCOMM[m_HeadNum-1]->Get_Value("MODE") != "MANUAL_MODE" ) break;

			if( m_WL != "WHITE" )
			{
				if( TL_MEACOMM[m_HeadNum-1]->Get_Value("WL") != m_WL ) break;
            }

			JData->Inc();
		}
		break;

		case 4 :
		{
			// BitRange_Search() 작업 시작
			JobDataList->Start(tmpJobName);

			JData->Inc();
		}
		break;

		case 5 :
		{
			// BitRange_Search() 작업이 완료되면 다음 Sequence로 이동
			if( JobDataList->GetState(tmpJobName) == jbsNone )
			{
				m_NowENG    = PID.StartENG;
				LogEqp->AddLog("BIT SHEARCH END-------------");
				JData->Inc();
			}
			else if( JobDataList->GetState(tmpJobName) == jbsError )
			{
				// Kevin 2013.04.08 : Calibration시 통신 속도를 맞추기 위해서 추가.
				// GLR의 경우 여러개의 Top Light에서 동시에 Read Command가 나가기때문에 통신이 느리므로
				// 이를 정지 시켜놓고, Calibration할 Top Light Command만 나가도록 수정
				JobDataList->Start("ALWAYS_COMM_LIGHT");
				JData->Error();
			}
		}
		break;

		case 6 :
		{
			m_StepPower = PID.StepPower;

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
				LogEqp->AddLog("m_NowBIT : " + IntToStr(m_NowBIT));
            }

			TLCOMM[m_HeadNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
//			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);
			JData->SetTimeOut(PID.PowerDelay);
//			//JData->SetTimeOut(200);
			JData->Inc();
		}
		break;

		case 7 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 8 :
		{
			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

			JData->SetTimeOut(PID.PowerDelay);

			JData->Inc();
		}
		break;

		case 9 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 10 :
			JData->Inc();
		break;

		case 11 :
		{
			tmpSafeRange = m_NowENG * PID.SafeRange * 0.01;
			tmpNowPV     = tmpPV;

			if( tmpSafeRange < PID.MinSafeENGRange )
			{
				tmpSafeRange = PID.MinSafeENGRange;
			}
			else if( tmpSafeRange > PID.MaxSafeENGRange )
			{
				tmpSafeRange = PID.MaxSafeENGRange;
			}

			if( HWCommon->Simulation == true )
			{
				JData->Inc();
				break;
			}
			LogEqp->AddLog("tmpNowPV : " + FloatToStr(tmpNowPV) + ", m_NowENG : " + FloatToStr(m_NowENG) );
			if( tmpNowPV >= (m_NowENG - tmpSafeRange) && tmpNowPV <= (m_NowENG + tmpSafeRange) )
			{
				JData->SetTimeOut(PID.SafeTime);
				JData->Inc();
			}
			else if( m_NowPower == PID.EndPower )
			{
				JData->SetTimeOut(PID.SafeTime);
				JData->Inc();
			}
			else
			{
				Get_Power("CAL");
				JData->Seq = 8;
            }
		}
		break;

		case 12 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 13 :
		{
			tmpSafeRange = m_NowENG * PID.SafeRange * 0.01;
			tmpNowPV     = tmpPV;

			if( tmpSafeRange < PID.MinSafeENGRange )
			{
				tmpSafeRange = PID.MinSafeENGRange;
			}
			else if( tmpSafeRange > PID.MaxSafeENGRange )
			{
				tmpSafeRange = PID.MaxSafeENGRange;
			}

			if( HWCommon->Simulation == true )
			{
				JData->Inc();
				break;
			}
			if( tmpNowPV >= (m_NowENG - tmpSafeRange) && tmpNowPV <= (m_NowENG + tmpSafeRange) )
			{
				JData->Inc();
			}
			else if( m_NowPower == PID.EndPower )
			{
				JData->SetTimeOut(PID.SafeTime);
				JData->Inc();
            }
			else
			{
				Get_Power("CAL");
				JData->Seq = 8;
			}
		}
		break;

		case 14 :
		{
			LogEqp->AddLog("[T/L] No." + HeadName + "... calibration(" + FloatToStr(m_NowENG) + ") - success");

			Data = new S_TL_Data;

			Data->Bit    = m_NowBIT;
			Data->Energy = m_NowENG;
			Data->Sensor = StrToFloatDef(TLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0);
			LogEqp->AddLog("m_NowBIT : " + IntToStr(m_NowBIT) + ", m_NowENG : " + FloatToStr(m_NowENG) );

			// add to Data List
			Add_Data(Data);

			JData->Inc();
        }
		break;

		case 15 :
		{
//			if( HWCommon->Simulation && m_NowBIT > 3 )
//			{
//				JData->Inc();
//				break;
//			}
			if( m_NowBIT > 3 )
			{
            	JData->Inc();
				break;
			}

			if( m_NowENG < PID.EndENG )
			{
				LogEqp->AddLog("m_NowENG : " + FloatToStr(m_NowENG) + ", PID.EndENG : " + FloatToStr(PID.EndENG) );
				m_NowENG = m_NowENG + Get_StepENG();
				LogEqp->AddLog("m_NowENG : " + FloatToStr(m_NowENG) );
				JData->Seq = 6;
			}
			else
			{
				JData->Inc();
			}
        }
		break;

		case 16 :
		{
			// Save to file
			File_Save();

			JData->Seq = 100;
		}
		break;

		case 100 :
		{
			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(0), pHigh);

			HWEngine->OnOff[mIOName] = ioOff;

			RUN_MODE = RUN_NONE;

			// Kevin 2013.04.08 : Calibration시 통신 속도를 맞추기 위해서 추가.
			// GLR의 경우 여러개의 Top Light에서 동시에 Read Command가 나가기때문에 통신이 느리므로
			// 이를 정지 시켜놓고, Calibration할 Top Light Command만 나가도록 수정
			JobDataList->Start("ALWAYS_COMM_LIGHT");

			LogEqp->AddLog("[T/L] No." + HeadName + "... calibration finished");
			JData->Stop();
		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsTLSeq::Measurement_Sequence(_JobData* JData)
{
	String tmpJobName = "";
	String Code = "";
	
	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/L] No." + HeadName + "	Set : " + FloatToStr(m_NowENG) + " ... start");

			MeaStableTime_Stamp = Now();

//			HWEngine->OnOff["HEAD1_TL_RED"] = ioOff;
//			HWEngine->OnOff["HEAD1_TL_GREEN"] = ioOff;
//			HWEngine->OnOff["HEAD1_TL_BLUE"] = ioOff;
//			HWEngine->OnOff["HEAD1_TL_WHITE"] = ioOff;
//			LogEqp->AddLog("[T/L] TOP LIGHT IO - All OFF");

			ReadInfo();
			m_NowENG = TLSeq[m_HeadNum-1]->NOW_ENG;

//			// Lux 사용시 Energy를 Lux로 변환
			if( RUN_TYPE == e_RUN_LUX )
			{
				LogEqp->AddLog("[T/L] RUN_TYPE=e_RUN_LUX");
				LogEqp->AddLog("[T/L] m_NowENG = " + FloatToStr(m_NowENG));
				//Real ==> Lux(T10)->Eng(SOLO2-in EQP) Change
				//Calibration  : SOLO2 Used... , Path:_CalData\\TL\\ FL_TL_CAL_DATA_XXX.csv
				//Mapping Data : T10 Used...   , Path:Ini\\Device\\TL\\ FL_TL_XXX_MAPDATA.ini
//				m_NowENG = Get_EngToLux(m_NowENG);
//				LogEqp->AddLog("[T/L] Get_EngToLux:m_NowENG = " + FloatToStr(m_NowENG));
			}

			RUN_MODE = RUN_MEA;

			if( TLCOMM[m_HeadNum-1]->Get_Value("MODE") != "AUTO_MODE" )
			{
				TLCOMM[m_HeadNum-1]->Set_Value("SET_MODE", "1", pHigh);
            }
			TLCOMM[m_HeadNum-1]->COMM_USE = true;
			m_Safty_Chk = false;

			HWEngine->OnOff[mIOName] = ioOn;

			m_NowBIT = 0;

			JData->SetTimeOut(PID.OutTime);

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}
			
			if( TLCOMM[m_HeadNum-1]->Get_Value("MODE") == "AUTO_MODE" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
        }
		break;

		case 2 :
		{
			if( Get_MID_ENGData(m_WL, m_NowENG) == true )
			{
				JData->Inc();
			}
			else
			{
				JData->Seq = 100;
            }
		}
		break;

		case 3 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			TLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);

			HWEngine->OnOff[mIOName] = ioOn;

			JData->Inc();
		}
		break;

		case 4 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "0" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
		}
		break;

		case 5 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
				break;
			}

			LogEqp->AddLog("[T/L] m_NowENG : " + FloatToStr(m_NowENG) + ",TurningPoint_ENG : " + FloatToStr(PID.TurningPoint_ENG[m_NowBIT]));
			LogEqp->AddLog("[T/L] m_NowBIT : " + IntToStr(m_NowBIT) );
			TLCOMM[m_HeadNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", FormatFloat("0", m_RunSensor), pHigh);

			JData->Inc();
		}
		break;

		case 6 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "1"  || HWCommon->Simulation )
			{
				MeaStableTime = Now() - MeaStableTime_Stamp;
				LogEqp->AddLog("[T/L] No." + HeadName + " ... STABLE TIME : " + FormatDateTime("SS:ZZZ",MeaStableTime));

				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 7 :
		{
			// Sequence를 끝내지 않고 Safty 상태 감시하기 위해서.
			if( TLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "0" )
			{
				m_Safty_Chk = false;
			}
			else if( TLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "1" || HWCommon->Simulation )
			{
				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 8 :
			LogEqp->AddLog("TL Measure finished");
			JData->Stop();
		break;

		case 100 :
		{
			TLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
			TLCOMM[m_HeadNum-1]->Set_Value("SET_MODE", "1", pHigh);         // Auto Mode로 변경
			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", 0, pHigh);

			HWEngine->OnOff[mIOName] = ioOff;
			RUN_MODE = RUN_NONE;
//			TLCOMM[m_HeadNum-1]->COMM_USE = false;

			if( Code == "" )
			{
//				Code = IntToStr(4050 + m_HeadNum);
			}
//			JData->Alarm(Code);
			JData->Alarm("4051");
		}
		break;
	}
}
//---------------------------------------------------------------------------

double TclsTLSeq::Get_StepENG()
{
	double StepENG  = 0;
	double tmp1 = 0;
	double tmp2 = 0;

	if( m_NowBIT == 0 )
	{
		tmp1 = PID.TurningPoint_ENG[m_NowBIT] - PID.StartENG;
	}
	else
	{
		tmp1 = PID.TurningPoint_ENG[m_NowBIT] - (PID.TurningPoint_ENG[m_NowBIT-1] + PID.Unit);
	}

	tmp2 = tmp1 / PID.StartENG;

	if( tmp2 < 2 )
	{
		StepENG = tmp1 / 2;
	}
	else
	{
		StepENG = PID.StepENG;
	}

	if( StepENG < PID.Unit )
	{
		StepENG = PID.Unit;
	}

	if( m_NowENG + StepENG > PID.TurningPoint_ENG[m_NowBIT] )
	{
		StepENG = PID.TurningPoint_ENG[m_NowBIT] - m_NowENG;
	}

	if( m_NowENG == PID.TurningPoint_ENG[m_NowBIT] )
	{
		StepENG = PID.Unit;
	}

	StepENG = (int)(StepENG / PID.Unit) * PID.Unit;
	return StepENG;
}
//---------------------------------------------------------------------------

void TclsTLSeq::Get_Power(String TYPE)
{
	float tmpPV = 0;

	if(TL_MEACOMM[m_HeadNum-1]->CTRL->Name == "SOLO2")
		tmpPV = StrToFloatDef(TL_MEACOMM[m_HeadNum-1]->Get_Value("PV"),0);
	else
		tmpPV = StrToFloatDef(TL_MEACOMM[m_HeadNum-1]->Get_Value("PV"),0);

	if( TYPE == "BIT" )
	{
		if( StrToFloatDef(TLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) < PID.MaxSensorRange
			&& tmpPV < PID.EndENG + PID.MaxSafeENGRange )
		{
			NOW_STEP = STEP_UP;
		}
		else
		{
			NOW_STEP = STEP_DOWN;
		}
	}
	else if( TYPE == "CAL" )
	{
		if( tmpPV < m_NowENG )
		{
			NOW_STEP = STEP_UP;
		}
		else
		{
			NOW_STEP = STEP_DOWN;
		}
	}

	if( PREV_STEP != NOW_STEP && PREV_STEP != STEP_NONE )
	{
		m_StepPower = m_StepPower / 2;
	}

	if( m_StepPower < 5 )
	{
		m_StepPower = 5;
	}

	switch( NOW_STEP )
	{
		case STEP_UP   : m_NowPower = m_NowPower +  m_StepPower; break;
		case STEP_DOWN : m_NowPower = m_NowPower -  m_StepPower; break;
	}

	if( m_NowPower > PID.EndPower )
	{
		m_NowPower = PID.EndPower;
    }

	PREV_STEP = NOW_STEP;
}
//---------------------------------------------------------------------------

void TclsTLSeq::SaveBitRangeData()
{
	String tmpStr = "";
	String sFileName = "TL_PID_" + IntToStr(m_HeadNum)  + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile* IniFile = new TIniFile(Path);

	for( int i = 0; i < 4; i ++ )
	{
		tmpStr = WL + "_TurningPoint_BIT_" + IntToStr(i);
		IniFile->WriteFloat("TLPID", tmpStr, PID.TurningPoint_ENG[i]);
	}

	delete IniFile;
}
//---------------------------------------------------------------------------
void TclsTLSeq::ReadInfo()
{
	String tmpStr = "";
	String sFileName = "TL_PID_" + IntToStr(m_HeadNum) + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile* IniFile = new TIniFile(Path);

	// JJangse 2018.06.14 : TL Modify
	PID.SafeRange  = IniFile->ReadFloat ("CAL_PID", "SafeRange" , 0  );
	PID.SafeTime   = IniFile->ReadFloat ("CAL_PID", "SafeTime"  , 0  );
	PID.PowerDelay = IniFile->ReadFloat ("CAL_PID", "PowerDelay"  , 0  );
	PID.OutTime	   = IniFile->ReadFloat ("CAL_PID", "OutTime"   , 0  );

	PID.Unit      = IniFile->ReadFloat ("CAL_PID", "Unit"      , 0  );
	PID.StepENG   = IniFile->ReadFloat ("CAL_PID", "StepENG"   , 0  );
	PID.StartENG  = IniFile->ReadFloat ("CAL_PID", "StartENG"  , 0  );
	PID.EndENG    = IniFile->ReadFloat ("CAL_PID", "EndENG"    , 0  );

	PID.MinSafeENGRange = IniFile->ReadFloat ("CAL_PID", "MinSafeENGRange" , 0 );
	PID.MaxSafeENGRange = IniFile->ReadFloat ("CAL_PID", "MaxSafeENGRange" , 0 );

	PID.MaxSensorRange  = IniFile->ReadFloat ("CAL_PID", "MaxSensorRange"  , 0 );

	PID.StartPower = IniFile->ReadInteger("CAL_PID", "StartPower" , 0 );
	PID.EndPower   = IniFile->ReadInteger("CAL_PID", "EndPower" , 0 );
	PID.StepPower  = IniFile->ReadInteger("CAL_PID", "StepPower"  , 0 );

	for( int i = 0; i < 4; i ++ )
	{
		tmpStr = WL + "_TurningPoint_BIT_" + IntToStr(i);
		PID.TurningPoint_ENG[i] = IniFile->ReadFloat("TLPID", tmpStr, 0 );
	}
//	PID[m_HeadNum-1].SafeRange  = IniFile->ReadFloat ("CAL_PID", "SafeRange" , 0  );
//	PID[m_HeadNum-1].SafeTime   = IniFile->ReadFloat ("CAL_PID", "SafeTime"  , 0  );
//	PID[m_HeadNum-1].PowerDelay = IniFile->ReadFloat ("CAL_PID", "PowerDelay"  , 0  );
//	PID[m_HeadNum-1].OutTime	   = IniFile->ReadFloat ("CAL_PID", "OutTime"   , 0  );
//
//	PID[m_HeadNum-1].Unit      = IniFile->ReadFloat ("CAL_PID", "Unit"      , 0  );
//	PID[m_HeadNum-1].StepENG   = IniFile->ReadFloat ("CAL_PID", "StepENG"   , 0  );
//	PID[m_HeadNum-1].StartENG  = IniFile->ReadFloat ("CAL_PID", "StartENG"  , 0  );
//	PID[m_HeadNum-1].EndENG    = IniFile->ReadFloat ("CAL_PID", "EndENG"    , 0  );
//
//	PID[m_HeadNum-1].MinSafeENGRange = IniFile->ReadFloat ("CAL_PID", "MinSafeENGRange" , 0 );
//	PID[m_HeadNum-1].MaxSafeENGRange = IniFile->ReadFloat ("CAL_PID", "MaxSafeENGRange" , 0 );
//
//	PID[m_HeadNum-1].MaxSensorRange  = IniFile->ReadFloat ("CAL_PID", "MaxSensorRange"  , 0 );
//
//	PID[m_HeadNum-1].StartPower = IniFile->ReadInteger("CAL_PID", "StartPower" , 0 );
//	PID[m_HeadNum-1].EndPower   = IniFile->ReadInteger("CAL_PID", "EndPower" , 0 );
//	PID[m_HeadNum-1].StepPower  = IniFile->ReadInteger("CAL_PID", "StepPower"  , 0 );
//
//	for( int i = 0; i < 4; i ++ )
//	{
//		tmpStr = WL + "_TurningPoint_BIT_" + IntToStr(i);
//		PID[m_HeadNum-1].TurningPoint_ENG[i] = IniFile->ReadFloat("TLPID", tmpStr, 0 );
//	}
	//-------------------------------------------------------------------

	iPowl 		= IniFile->ReadInteger("CAL_PID" , "PowerLevel" , 0);
	iSafeCnt    = IniFile->ReadInteger("CAL_PID" , "SafeCount"  , 0);

	delete IniFile;
}
//---------------------------------------------------------------------------

void TclsTLSeq::InitData()
{
	for( int i = 0 ; i < TL_DataList->Count; i++ )
	{
		S_TL_Data* tmp = (S_TL_Data*) TL_DataList->Items[i];
		delete tmp;
	}
	TL_DataList->Clear();
}

void TclsTLSeq::Add_Data(S_TL_Data* tmpData)
{
	TL_DataList->Add((void*)tmpData);
}

S_TL_Data*  TclsTLSeq::Get_Data(int Index)
{
	S_TL_Data* tmpData;

	tmpData = (S_TL_Data*)TL_DataList->Items[Index];

	return tmpData;
}
//---------------------------------------------------------------------------

void TclsTLSeq::File_Save()
{
	String sFileName = HeadName + "_TL_CAL_DATA_" + WL + ".csv";
	String sData="";
	String sENGData[4] = {"",};

	TStringList* stList = new TStringList();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\TL\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		stList->SaveToFile(Path);
	}
	else DeleteFile(Path);

	String tmp = "ENERGY, BIT, SENSOR,";
	stList->Add(tmp);

	for( int i = 0; i < TL_DataList->Count; i++ )
	{
		S_TL_Data* tmpData;
		tmpData = Get_Data(i);

		sENGData[0] = tmpData->Energy;
		sENGData[1]	= IntToStr(tmpData->Bit);
		sENGData[2] = FormatFloat("0.000", tmpData->Sensor);

		String tmp2 = sENGData[0] + "," + sENGData[1] + "," + sENGData[2] + ",";
    	stList->Add(tmp2);
	}

	stList->SaveToFile(Path);

	// List clear
	InitData();

	delete stList;
}
//---------------------------------------------------------------------------
bool TclsTLSeq::Get_MID_ENGData(String WL, double SetENG)
{
	String sFileName = HeadName + "_TL_CAL_DATA_" + WL + ".csv";
	TStringList* stList = new TStringList();

	S_TL_Data* tmp1 = new S_TL_Data;
	S_TL_Data* tmp2 = new S_TL_Data;

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\TL\\" + sFileName;

	double Reverse_Gradient_Sensor = 0;

	//------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
	TStringList *tmpData = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;
	
	tmpSeparators << ',';
	//------------------------------------------------------------------

	if( FileExists(Path) == false )
	{
		LogEqp->AddLog(sFileName + " file not found");
		return false;
	}

	stList->LoadFromFile(Path);

	for( int i = 1; i < stList->Count; i++ )   // SetENG와 가장 가까운  큰값 구함
	{
        tmpData->Clear();
		ExtractStrings(tmpSeparators, tmpWhiteSpace, stList->Strings[i].c_str(), tmpData);

		if( StrToFloatDef(tmpData->Strings[0],0) == SetENG )
		{
			m_RunSensor = StrToFloatDef(tmpData->Strings[2],0);

			delete tmp1;
			delete tmp2;
			delete stList;
			delete tmpData;
			return true;
		}
		else if( StrToFloatDef(tmpData->Strings[0],0) > SetENG )
		{
			tmp1->Energy = StrToFloatDef(tmpData->Strings[0],0);
			tmp1->Sensor = StrToFloatDef(tmpData->Strings[2],0);

			i = stList->Count; // for문 종료 조건
		}
		else if( i == stList->Count-1 && StrToFloatDef(tmpData->Strings[1],0) < SetENG )
		{
			delete tmp1;
			delete tmp2;
			delete stList;
			delete tmpData;
			return false;
		}
	}

	for( int i = stList->Count-1; i > 0; i-- ) // SetENG와 가장 가까운  작은 값 구함
	{
		tmpData->Clear();
		stList->Strings[i] = Trim(stList->Strings[i]);
		ExtractStrings(tmpSeparators, tmpWhiteSpace, stList->Strings[i].c_str(), tmpData);

		if( StrToFloatDef(tmpData->Strings[0],0) < SetENG )
		{
			tmp2->Energy = StrToFloatDef(tmpData->Strings[0],0);
			tmp2->Sensor = StrToFloatDef(tmpData->Strings[2],0);

			i = 0; // for문 종료 조건
		}
		else if( i == 1 && StrToFloatDef(tmpData->Strings[0],0) > SetENG )
		{
			delete tmp1;
			delete tmp2;
			delete stList;
			delete tmpData;
			return false;
		}
	}
	// 중간값 구함
	Reverse_Gradient_Sensor = ( tmp2->Sensor - tmp1->Sensor ) / ( tmp2->Energy - tmp1->Energy );

	m_RunSensor = ( Reverse_Gradient_Sensor * ( SetENG - tmp1->Energy ) ) + tmp1->Sensor;

	delete tmp1;
	delete tmp2;
	delete stList;
	delete tmpData;
	return true;

	/*
	' ******************** 직선의 방정식 ********************
	' 두점을 알고 임의의 한점을 구한다.
	' Y = mX + n 의 일차 방정식 으로부터 유도되어
	'
	'           Y2 - Y1
	' Y - Y1 = --------- ( X - X1 ) 이므로
	'           X2 - X1
	'
	'구하고자 하는 Y 값은
	'
	'
	'     (  Y2 - Y1             )
	' Y = ( --------- ( X - X1 ) ) + Y1     이다.
	'     (  X2 - X1             )
	'
	' Y = 구하고자하는 Sensor 값
	' X = 도달하려는 Value(SetENG)( 휘도값등 ex. 1000 nit)
	'
	'                 (  Second_Sensor  -  First_Sensor                             )
	' Output_Sensor = ( -------------------------------- ( SetENG - First_Value   ) )  + First_Sensor
	'                 (  Second_Value   -  First_Value                              )
	'
	Reverse_Gradient_Sensor = (Second_Sensor - First_Sensor) / (Second_Value - First_Value)
	Output_Sensor = (Reverse_Gradient_Sensor * (SetENG - First_Value)) + First_Sensor
	*/
}
//---------------------------------------------------------------------------

String TclsTLSeq::Get_ProcessState()
{
	String tmp = "";

	if( RUN_MODE == RUN_NONE )
	{
		tmp = "";
	}
	if( RUN_MODE == RUN_CAL )
	{
		if( m_NowENG == 0 )
		{
			tmp = "BIT_RANGE_SEARCH";
		}
		else
		{
			tmp = FormatFloat("0.0",m_NowENG);
        }
	}
	if( RUN_MODE == RUN_MEA )
	{
		tmp = FormatFloat("0.0",m_NowENG);
	}

	return tmp;
}
//---------------------------------------------------------------------------

void TclsTLSeq::AllOffIO()
{
//	String ioname = "HEAD1_TL_WHITE";
//	HWEngine->OnOff["HEAD1_TL_WHITE"] = ioOff;
//	HWEngine->OnOff["HEAD2_TL_WHITE"] = ioOff;
//	HWEngine->OnOff["HEAD3_TL_WHITE"] = ioOff;
//	HWEngine->OnOff["HEAD4_TL_WHITE"] = ioOff;
	String ioname = "";
	for( int i = 0; i < MAX_TL; i++ )
	{
		ioname = "HEAD" + IntToStr(i+1) + "_TL_W";
		HWEngine->OnOff[ioname] = ioOff;
		ioname = "HEAD" + IntToStr(i+1) + "_TL_R";
		HWEngine->OnOff[ioname] = ioOff;
		ioname = "HEAD" + IntToStr(i+1) + "_TL_G";
		HWEngine->OnOff[ioname] = ioOff;
		ioname = "HEAD" + IntToStr(i+1) + "_TL_B";
		HWEngine->OnOff[ioname] = ioOff;
	}
}
//---------------------------------------------------------------------------

float TclsTLSeq::GetNowLux()
{
	// Kevin auo tmp
	return 0;
}
//---------------------------------------------------------------------------

float TclsTLSeq::Get_EngToLux(float TLEng)
{
//	String TLWL  = m_WL;
	String TLWL = "WHITE";

	String sFileName = "";

	if     ( TLWL == "625"   ) sFileName = "HEAD1_TL_625_MAPDATA.ini";
	else if( TLWL == "525"   ) sFileName = "HEAD1_TL_525_MAPDATA.ini";
	else if( TLWL == "450"   ) sFileName = "HEAD1_TL_450_MAPDATA.ini";
	else if( TLWL == "WHITE" ) sFileName = "TL_WHITE_MAPDATA.ini";

	int nPos =0;

	//ENG TO LUX 사용시 ENG, LUX 변수는 이름이랑 달리 LUX, ENG 값 들어감. 헷갈리지 않게 참고 할것
	double ENG_1 = 0.0;
	double ENG_2 = 0.0;
	double LUX_1 = 0.0;
	double LUX_2 = 0.0;

	double Reverse_Gradient_Value = 0.0;
	double Output_ENG = 0.0;

	String sData="";
	double sENGData_1[2];
	double sENGData_2[2];

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " File not found", mtError, TMsgDlgButtons() << mbOK, 0);
		return false;
	}

	TStringList* stList = new TStringList();

	for( int a = 0; a < 2; a++ )
	{
		sENGData_1[a] = 0.0;
		sENGData_2[a] = 0.0;
	}

	stList->LoadFromFile(Path);

	for( int i = stList->Count-1; i > 0; i-- )   // SetENG와 가장 가까운 작은값 구함
	{
		sData = stList->Strings[i].Trim();

		for( int cnt = 0; cnt < 2; cnt++ )
		{
			nPos = sData.Pos(",");

			if(nPos > 0)
			{
				if( cnt == 0 ) { sENGData_1[0] = StrToFloatDef(sData.SubString(1, nPos -1),0.0); }
				else           { sENGData_1[1] = StrToFloatDef(sData.SubString(1, nPos -1),0.0); }
				sData.Delete(1, nPos);
			}

			if( StrToFloatDef(sENGData_1[0], 0.0) == TLEng && cnt == 1 )
			{
            	// 일치하는  Data 찾으면 함수 종료
				ENG_1 = StrToFloatDef(sENGData_1[1], 0.0);
				LUX_1 = StrToFloatDef(sENGData_1[0], 0.0);

				//Output_LUX = LUX_1;
				Output_ENG = ENG_1;

				delete stList;
				return Output_ENG;
			}

			// file에서 일치하는 Data 찾으면 함수 종료 못찾으면
			// 위, 아래 가장 가까운 수치 찾아 임의의 값 계산
			if( StrToFloatDef(sENGData_1[0], 0.0) < TLEng && cnt == 1 )
			{
				i = 0;	// for문 종료를 위해

				ENG_1 = StrToFloatDef(sENGData_1[1], 0.0);
				LUX_1 = StrToFloatDef(sENGData_1[0], 0.0);
			}

		}
	}

	for( int i = 1; i < stList->Count; i++)    // TLEng랑 가장 가까운 큰값 구함
	{
		sData = stList->Strings[i].Trim();

		for( int cnt = 0; cnt < 2; cnt++)
		{
			nPos = sData.Pos(",");

			if(nPos > 0)
			{
				if( cnt == 0 ) { sENGData_2[0] = StrToFloatDef(sData.SubString(1, nPos -1),0.0); }
				else           { sENGData_2[1] = StrToFloatDef(sData.SubString(1, nPos -1),0.0); }
				sData.Delete(1, nPos);
			}

			if( StrToFloatDef(sENGData_2[0], 0.0) > TLEng && cnt == 1 )
			{
				i = stList->Count;	// for문 종료를 위해

				ENG_2 = StrToFloatDef(sENGData_2[1], 0.0);
				LUX_2 = StrToFloatDef(sENGData_2[0], 0.0);
			}
		}
	}
	// 중간값 구함
	Reverse_Gradient_Value = ( ( ENG_2 - ENG_1 ) / (LUX_2 - LUX_1 ));
	Output_ENG = ( Reverse_Gradient_Value * ( TLEng - LUX_1 ) ) + ENG_1;

	delete stList;

	return Output_ENG;
}
//---------------------------------------------------------------------------

float TclsTLSeq::Get_LuxToNit(float TLEng)
{
//	String TLWL  = m_WL;
	String TLWL = "WHITE";

	String sFileName = "";

	if     ( TLWL == "625"   ) sFileName = "HEAD1_TL_625_MAPDATA.ini";
	else if( TLWL == "525"   ) sFileName = "HEAD1_TL_525_MAPDATA.ini";
	else if( TLWL == "450"   ) sFileName = "HEAD1_TL_450_MAPDATA.ini";
	else if( TLWL == "WHITE" ) sFileName = "TL_WHITE_MAPDATA.ini";

	int nPos =0;

	double ENG_1 = 0.0;
	double ENG_2 = 0.0;
	double LUX_1 = 0.0;
	double LUX_2 = 0.0;

	double Reverse_Gradient_Value = 0.0;
	double Output_LUX = 0.0;

	String sData="";
	double sENGData_1[2];
	double sENGData_2[2];

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " File not found", mtError, TMsgDlgButtons() << mbOK, 0);
		return false;
	}

	TStringList* stList = new TStringList();

	for( int a = 0; a < 2; a++ )
	{
		sENGData_1[a] = 0.0;
		sENGData_2[a] = 0.0;
	}

	stList->LoadFromFile(Path);

	for( int i = stList->Count-1; i > 0; i-- )   // SetENG와 가장 가까운 작은값 구함
	{
		sData = stList->Strings[i].Trim();

		for( int cnt = 0; cnt < 2; cnt++ )
		{
			nPos = sData.Pos(",");

			if(nPos > 0)
			{
				if( cnt == 0 ) { sENGData_1[0] = StrToFloatDef(sData.SubString(1, nPos -1),0.0); }
				else           { sENGData_1[1] = StrToFloatDef(sData.SubString(1, nPos -1),0.0); }
				sData.Delete(1, nPos);
			}

			if( StrToFloatDef(sENGData_1[1], 0.0) == TLEng && cnt == 1 )
			{
            	// 일치하는  Data 찾으면 함수 종료
				ENG_1 = StrToFloatDef(sENGData_1[0], 0.0);
				LUX_1 = StrToFloatDef(sENGData_1[1], 0.0);

				//Output_LUX = LUX_1;
				Output_LUX = ENG_1;

				delete stList;
				return Output_LUX;
			}

			// file에서 일치하는 Data 찾으면 함수 종료 못찾으면
			// 위, 아래 가장 가까운 수치 찾아 임의의 값 계산
			if( StrToFloatDef(sENGData_1[1], 0.0) < TLEng && cnt == 1 )
			{
				i = 0;	// for문 종료를 위해

				ENG_1 = StrToFloatDef(sENGData_1[0], 0.0);
				LUX_1 = StrToFloatDef(sENGData_1[1], 0.0);
			}

		}
	}

	for( int i = 1; i < stList->Count; i++)    // TLEng랑 가장 가까운 큰값 구함
	{
		sData = stList->Strings[i].Trim();

		for( int cnt = 0; cnt < 2; cnt++)
		{
			nPos = sData.Pos(",");

			if(nPos > 0)
			{
				if( cnt == 0 ) { sENGData_2[0] = StrToFloatDef(sData.SubString(1, nPos -1),0.0); }
				else           { sENGData_2[1] = StrToFloatDef(sData.SubString(1, nPos -1),0.0); }
				sData.Delete(1, nPos);
			}

			if( StrToFloatDef(sENGData_2[1], 0.0) > TLEng && cnt == 1 )
			{
				i = stList->Count;	// for문 종료를 위해

				ENG_2 = StrToFloatDef(sENGData_2[0], 0.0);
				LUX_2 = StrToFloatDef(sENGData_2[1], 0.0);
			}
		}
	}
	// 중간값 구함
	Reverse_Gradient_Value = ( ( ENG_2 - ENG_1 ) / (LUX_2 - LUX_1 ));
	Output_LUX = ( Reverse_Gradient_Value * ( TLEng - LUX_1 ) ) + ENG_1;

	delete stList;

	return Output_LUX;
}
//---------------------------------------------------------------------------

void TclsTLSeq::TLBITReadInfo()
{
	String tmpStr = "";
//	String sFileName = "TL_PID.ini";
	String sFileName = "TL_PID_" + IntToStr(m_HeadNum) + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile* IniFile = new TIniFile(Path);

	s_TL.RED_MIN_NIT 	= IniFile->ReadString("TLPID", "625_TurningPoint_BIT_0", 0 );
	s_TL.RED_MAX_NIT 	= IniFile->ReadString("TLPID", "625_TurningPoint_BIT_3", 0 );
	s_TL.GREEN_MIN_NIT 	= IniFile->ReadString("TLPID", "525_TurningPoint_BIT_0", 0 );
	s_TL.GREEN_MAX_NIT 	= IniFile->ReadString("TLPID", "525_TurningPoint_BIT_3", 0 );
	s_TL.BLUE_MIN_NIT 	= IniFile->ReadString("TLPID", "450_TurningPoint_BIT_0", 0 );
	s_TL.BLUE_MAX_NIT 	= IniFile->ReadString("TLPID", "450_TurningPoint_BIT_3", 0 );
	s_TL.WHITE_MIN_NIT 	= IniFile->ReadString("TLPID", "WHITE_TurningPoint_BIT_0", 0 );
	s_TL.WHITE_MAX_NIT 	= IniFile->ReadString("TLPID", "WHITE_TurningPoint_BIT_3", 0 );

	s_TL.RED_LUX_MIN	= IniFile->ReadFloat("MAX_LUX", "RED_LUX_MIN", 100 );
	s_TL.RED_LUX_MAX	= IniFile->ReadFloat("MAX_LUX", "RED_LUX_MAX", 100 );
	s_TL.GREEN_LUX_MIN	= IniFile->ReadFloat("MAX_LUX", "GREEN_LUX_MIN", 100 );
	s_TL.GREEN_LUX_MAX	= IniFile->ReadFloat("MAX_LUX", "GREEN_LUX_MAX", 100 );
	s_TL.BLUE_LUX_MIN	= IniFile->ReadFloat("MAX_LUX", "BLUE_LUX_MIN", 100 );
	s_TL.BLUE_LUX_MAX	= IniFile->ReadFloat("MAX_LUX", "BLUE_LUX_MAX", 100 );
	s_TL.WHITE_LUX_MIN	= IniFile->ReadFloat("MAX_LUX", "WHITE_LUX_MIN", 100 );
	s_TL.WHITE_LUX_MAX	= IniFile->ReadFloat("MAX_LUX", "WHITE_LUX_MAX", 100 );

	delete IniFile;
}
//---------------------------------------------------------------------------

void TclsTLSeq::InitTLBoard()
{
//	for( int i = 0; i < MAX_TL; i++ )
	{
		TLCOMM[m_HeadNum-1]->Set_Value("SET_SAFTY_RANGE", "1", pHigh);
		TLCOMM[m_HeadNum-1]->Set_Value("SET_ADC_READ_IVL", "0", pHigh);
		TLCOMM[m_HeadNum-1]->Set_Value("SET_MAX_POWER", "65535", pHigh);
	}
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// JJangse 2018.06.14 : TL Modify
void _fastcall TclsTLSeq::TL_Start(_JobData* JData)
{
	String tmpJobName = "";

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[TclsTLSeq][" + HeadName + "_TLMEA]............... start");

			MeaStableTime_Stamp = Now();

			ReadInfo();

//jeonjaehoon 20211005 : Lux를 Nit로 표현(SDC QD)
//			// Lux 사용시 Energy를 Lux로 변환
//			if( RUN_TYPE == e_RUN_LUX )
//			{
//				LogEqp->AddLog("[T/L] RUN_TYPE=e_RUN_LUX");
//				LogEqp->AddLog("[T/L] m_NowENG = " + FloatToStr(m_NowENG));
//				//Real ==> Lux(T10)->Eng(SOLO2-in EQP) Change
//				//Calibration  : SOLO2 Used... , Path:_CalData\\TL\\ FL_TL_CAL_DATA_XXX.csv
//				//Mapping Data : T10 Used...   , Path:Ini\\Device\\TL\\ FL_TL_XXX_MAPDATA.ini
////				m_NowENG = Get_EngToLux(m_NowENG);
////				LogEqp->AddLog("[T/L] Get_EngToLux:m_NowENG = " + FloatToStr(m_NowENG));
//			}
			if( RUN_TYPE == e_RUN_NIT ) // NIT 값을 입력하여 LUX값을 찾은 후 켬
			{
				LogEqp->AddLog("[T/L] RUN_TYPE=e_RUN_NIT");
				LogEqp->AddLog("[T/L] NIT = " + FloatToStr(m_NowENG));
				TL_NowNit[m_HeadNum-1] = m_NowENG;
				m_NowENG = Get_EngToLux(m_NowENG);
				LogEqp->AddLog("[T/L] LUX = " + FloatToStr(m_NowENG));
			}
			else if( RUN_TYPE == e_RUN_LUX )
			{
				LogEqp->AddLog("[T/L] RUN_TYPE=e_RUN_LUX");
				LogEqp->AddLog("[T/L] m_NowENG = " + FloatToStr(m_NowENG));
				TL_NowNit[m_HeadNum-1] = Get_EngToLux(m_NowENG);
			}


			RUN_MODE = RUN_MEA;

			if( TLCOMM[m_HeadNum-1]->Get_Value("MODE") != "AUTO_MODE" )
			{
				TLCOMM[m_HeadNum-1]->Set_Value("SET_MODE", "1", pHigh);
			}
			TLCOMM[m_HeadNum-1]->COMM_USE = true;
			m_Safty_Chk = false;

			m_NowBIT = 0;

//            HWEngine->OnOff[mIOName] = ioOn;

			JData->SetTimeOut(PID.OutTime);

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[m_HeadNum-1]->Get_Value("MODE") == "AUTO_MODE" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
        }
		break;

		case 2 :
		{
			if( Get_MID_ENGData(m_WL, m_NowENG) == true )
			{
				JData->Inc();
			}
			else
			{
				JData->Seq = 100;
			}
		}
		break;

		case 3 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			TLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);

			JData->Inc();
		}
		break;

		case 4 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "0" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
		}
		break;

		case 5 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
				break;
			}

			LogEqp->AddLog("[T/L][" + HeadName + "] m_NowENG : " + FloatToStr(m_NowENG) + ",TurningPoint_ENG : " + FloatToStr(PID.TurningPoint_ENG[m_NowBIT]));
			LogEqp->AddLog("[T/L][" + HeadName + "] m_NowBIT : " + IntToStr(m_NowBIT) );
			TLCOMM[m_HeadNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", FormatFloat("0", m_RunSensor), pHigh);

			JData->Inc();
		}
		break;

		case 6 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "1"  || HWCommon->Simulation )
			{
				MeaStableTime = Now() - MeaStableTime_Stamp;

				LogEqp->AddLog("[T/L] No." + HeadName + " ... STABLE TIME : " + FormatDateTime("SS:ZZZ",MeaStableTime));

				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 7 :
		{
			// Sequence를 끝내지 않고 Safty 상태 감시하기 위해서.
			if( TLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "0" )
			{
				m_Safty_Chk = false;
			}
			else if( TLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "1" || HWCommon->Simulation )
			{
				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 8 :
			LogEqp->AddLog("[TclsTLSeq][" + HeadName + "_TLMEA]............... finish");
			JData->Stop();
		break;

		case 100 :
		{
			TLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
			TLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", 0, pHigh);

			RUN_MODE = RUN_NONE;

//			TLCOMM[HEAD1]->COMM_USE = false;
            HWEngine->OnOff[mIOName] = ioOff;
			JData->Alarm("4051");
		}
		break;
	}
}
//---------------------------------------------------------------------------
void _fastcall TclsTLSeq::FL_TLMEA(_JobData* JData)
{
	String tmpJobName = "";
	String sHeadName = "FL";
	int	   nHeadNum = 1;

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[TclsTLSeq][FL_TLMEA]............... start");

			MeaStableTime_Stamp = Now();

			ReadInfo();

			// Lux 사용시 Energy를 Lux로 변환
			if( RUN_TYPE == e_RUN_LUX )
			{
				LogEqp->AddLog("[T/L] RUN_TYPE=e_RUN_LUX");
				LogEqp->AddLog("[T/L] m_NowENG = " + FloatToStr(m_NowENG));
				//Real ==> Lux(T10)->Eng(SOLO2-in EQP) Change
				//Calibration  : SOLO2 Used... , Path:_CalData\\TL\\ FL_TL_CAL_DATA_XXX.csv
				//Mapping Data : T10 Used...   , Path:Ini\\Device\\TL\\ FL_TL_XXX_MAPDATA.ini
//				m_NowENG = Get_EngToLux(m_NowENG);
//				LogEqp->AddLog("[T/L] Get_EngToLux:m_NowENG = " + FloatToStr(m_NowENG));
			}

			RUN_MODE = RUN_MEA;

			if( TLCOMM[FL_HEAD]->Get_Value("MODE") != "AUTO_MODE" )
			{
				TLCOMM[FL_HEAD]->Set_Value("SET_MODE", "1", pHigh);
			}
			TLCOMM[FL_HEAD]->COMM_USE = true;
			m_Safty_Chk = false;

			m_NowBIT = 0;

			JData->SetTimeOut(PID.OutTime);

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[FL_HEAD]->Get_Value("MODE") == "AUTO_MODE" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
		}
		break;

		case 2 :
		{
			if( Get_MID_ENGData(m_WL, m_NowENG) == true )
			{
				JData->Inc();
			}
			else
			{
				JData->Seq = 100;
			}
		}
		break;

		case 3 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			TLCOMM[FL_HEAD]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);

			JData->Inc();
		}
		break;

		case 4 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[FL_HEAD]->Get_Value("SAFTY_BIT") == "0" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
		}
		break;

		case 5 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
				break;
			}

			LogEqp->AddLog("[T/L] m_NowENG : " + FloatToStr(m_NowENG) + ",TurningPoint_ENG : " + FloatToStr(PID.TurningPoint_ENG[m_NowBIT]));
			LogEqp->AddLog("[T/L] m_NowBIT : " + IntToStr(m_NowBIT) );
			TLCOMM[FL_HEAD]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[FL_HEAD]->Set_Value("SET_TARGET_SENSOR", FormatFloat("0", m_RunSensor), pHigh);

			JData->Inc();
		}
		break;

		case 6 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[FL_HEAD]->Get_Value("SAFTY_BIT") == "1"  || HWCommon->Simulation )
			{
				MeaStableTime = Now() - MeaStableTime_Stamp;
				LogEqp->AddLog("[T/L] No." + sHeadName + " ... STABLE TIME : " + FormatDateTime("SS:ZZZ",MeaStableTime));

				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 7 :
		{
			// Sequence를 끝내지 않고 Safty 상태 감시하기 위해서.
			if( TLCOMM[FL_HEAD]->Get_Value("SAFTY_BIT") == "0" )
			{
				m_Safty_Chk = false;
			}
			else if( TLCOMM[FL_HEAD]->Get_Value("SAFTY_BIT") == "1" || HWCommon->Simulation )
			{
				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 8 :
			LogEqp->AddLog("[TclsTLSeq][FL_TLMEA]............... finish");
			JData->Stop();
		break;

		case 100 :
		{
			TLCOMM[FL_HEAD]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
			TLCOMM[FL_HEAD]->Set_Value("SET_POWER", 0, pHigh);

			RUN_MODE = RUN_NONE;

//			TLCOMM[HEAD1]->COMM_USE = false;

			JData->Alarm("4051");
		}
		break;
	}
}
//---------------------------------------------------------------------------


void _fastcall TclsTLSeq::FR_TLMEA(_JobData* JData)
{
	String tmpJobName = "";
	String sHeadName = "FR";
	int	   nHeadNum = 2;

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[TclsTLSeq][FR_TLMEA]............... start");

			MeaStableTime_Stamp = Now();

			ReadInfo();

			// Lux 사용시 Energy를 Lux로 변환
			if( RUN_TYPE == e_RUN_LUX )
			{
				LogEqp->AddLog("[T/L] RUN_TYPE=e_RUN_LUX");
				LogEqp->AddLog("[T/L] m_NowENG = " + FloatToStr(m_NowENG));
				//Real ==> Lux(T10)->Eng(SOLO2-in EQP) Change
				//Calibration  : SOLO2 Used... , Path:_CalData\\TL\\ FL_TL_CAL_DATA_XXX.csv
				//Mapping Data : T10 Used...   , Path:Ini\\Device\\TL\\ FL_TL_XXX_MAPDATA.ini
//				m_NowENG = Get_EngToLux(m_NowENG);
//				LogEqp->AddLog("[T/L] Get_EngToLux:m_NowENG = " + FloatToStr(m_NowENG));
			}

			RUN_MODE = RUN_MEA;

			if( TLCOMM[FR_HEAD]->Get_Value("MODE") != "AUTO_MODE" )
			{
				TLCOMM[FR_HEAD]->Set_Value("SET_MODE", "1", pHigh);
			}
			TLCOMM[FR_HEAD]->COMM_USE = true;
			m_Safty_Chk = false;

			m_NowBIT = 0;

			JData->SetTimeOut(PID.OutTime);

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[FR_HEAD]->Get_Value("MODE") == "AUTO_MODE" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
		}
		break;

		case 2 :
		{
			if( Get_MID_ENGData(m_WL, m_NowENG) == true )
			{
				JData->Inc();
			}
			else
			{
				JData->Seq = 100;
			}
		}
		break;

		case 3 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			TLCOMM[FR_HEAD]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);

			JData->Inc();
		}
		break;

		case 4 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[FR_HEAD]->Get_Value("SAFTY_BIT") == "0" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
		}
		break;

		case 5 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
				break;
			}

			LogEqp->AddLog("[T/L] m_NowENG : " + FloatToStr(m_NowENG) + ",TurningPoint_ENG : " + FloatToStr(PID.TurningPoint_ENG[m_NowBIT]));
			LogEqp->AddLog("[T/L] m_NowBIT : " + IntToStr(m_NowBIT) );
			TLCOMM[FR_HEAD]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[FR_HEAD]->Set_Value("SET_TARGET_SENSOR", FormatFloat("0", m_RunSensor), pHigh);

			JData->Inc();
		}
		break;

		case 6 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[FR_HEAD]->Get_Value("SAFTY_BIT") == "1"  || HWCommon->Simulation )
			{
				MeaStableTime = Now() - MeaStableTime_Stamp;
				LogEqp->AddLog("[T/L] No." + sHeadName + " ... STABLE TIME : " + FormatDateTime("SS:ZZZ",MeaStableTime));

				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 7 :
		{
			// Sequence를 끝내지 않고 Safty 상태 감시하기 위해서.
			if( TLCOMM[FR_HEAD]->Get_Value("SAFTY_BIT") == "0" )
			{
				m_Safty_Chk = false;
			}
			else if( TLCOMM[FR_HEAD]->Get_Value("SAFTY_BIT") == "1" || HWCommon->Simulation )
			{
				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 8 :
			LogEqp->AddLog("[TclsTLSeq][FR_TLMEA]............... finish");
			JData->Stop();
		break;

		case 100 :
		{
			TLCOMM[FR_HEAD]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
			TLCOMM[FR_HEAD]->Set_Value("SET_POWER", 0, pHigh);

			RUN_MODE = RUN_NONE;

//			TLCOMM[HEAD2_HEAD]->COMM_USE = false;

			JData->Alarm("4051");
		}
		break;
	}
}
//---------------------------------------------------------------------------
void _fastcall TclsTLSeq::RL_TLMEA(_JobData* JData)
{
	String tmpJobName = "";
	String sHeadName = "RL";
	int	   nHeadNum = 3;

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[TclsTLSeq][RL_TLMEA]............... start");

			MeaStableTime_Stamp = Now();

			ReadInfo();

			// Lux 사용시 Energy를 Lux로 변환
			if( RUN_TYPE == e_RUN_LUX )
			{
				LogEqp->AddLog("[T/L] RUN_TYPE=e_RUN_LUX");
				LogEqp->AddLog("[T/L] m_NowENG = " + FloatToStr(m_NowENG));
				//Real ==> Lux(T10)->Eng(SOLO2-in EQP) Change
				//Calibration  : SOLO2 Used... , Path:_CalData\\TL\\ FL_TL_CAL_DATA_XXX.csv
				//Mapping Data : T10 Used...   , Path:Ini\\Device\\TL\\ FL_TL_XXX_MAPDATA.ini
//				m_NowENG = Get_EngToLux(m_NowENG);
//				LogEqp->AddLog("[T/L] Get_EngToLux:m_NowENG = " + FloatToStr(m_NowENG));
			}

			RUN_MODE = RUN_MEA;

			if( TLCOMM[RL_HEAD]->Get_Value("MODE") != "AUTO_MODE" )
			{
				TLCOMM[RL_HEAD]->Set_Value("SET_MODE", "1", pHigh);
			}
			TLCOMM[RL_HEAD]->COMM_USE = true;
			m_Safty_Chk = false;

			m_NowBIT = 0;

			JData->SetTimeOut(PID.OutTime);

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[RL_HEAD]->Get_Value("MODE") == "AUTO_MODE" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
        }
		break;

		case 2 :
		{
			if( Get_MID_ENGData(m_WL, m_NowENG) == true )
			{
				JData->Inc();
			}
			else
			{
				JData->Seq = 100;
            }
		}
		break;

		case 3 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			TLCOMM[RL_HEAD]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);

			JData->Inc();
		}
		break;

		case 4 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[RL_HEAD]->Get_Value("SAFTY_BIT") == "0" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
		}
		break;

		case 5 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
				break;
			}

			LogEqp->AddLog("[T/L] m_NowENG : " + FloatToStr(m_NowENG) + ",TurningPoint_ENG : " + FloatToStr(PID.TurningPoint_ENG[m_NowBIT]));
			LogEqp->AddLog("[T/L] m_NowBIT : " + IntToStr(m_NowBIT) );
			TLCOMM[RL_HEAD]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[RL_HEAD]->Set_Value("SET_TARGET_SENSOR", FormatFloat("0", m_RunSensor), pHigh);

			JData->Inc();
		}
		break;

		case 6 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[RL_HEAD]->Get_Value("SAFTY_BIT") == "1"  || HWCommon->Simulation )
			{
				MeaStableTime = Now() - MeaStableTime_Stamp;
				LogEqp->AddLog("[T/L] No." + sHeadName + " ... STABLE TIME : " + FormatDateTime("SS:ZZZ",MeaStableTime));

				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 7 :
		{
			// Sequence를 끝내지 않고 Safty 상태 감시하기 위해서.
			if( TLCOMM[RL_HEAD]->Get_Value("SAFTY_BIT") == "0" )
			{
				m_Safty_Chk = false;
			}
			else if( TLCOMM[RL_HEAD]->Get_Value("SAFTY_BIT") == "1" || HWCommon->Simulation )
			{
				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 8 :
			LogEqp->AddLog("[TclsTLSeq][RL_TLMEA]............... finish");
			JData->Stop();
		break;

		case 100 :
		{
			TLCOMM[RL_HEAD]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
			TLCOMM[RL_HEAD]->Set_Value("SET_POWER", 0, pHigh);

			RUN_MODE = RUN_NONE;

//			TLCOMM[HEAD3]->COMM_USE = false;

			JData->Alarm("4051");
		}
		break;
	}
}
//---------------------------------------------------------------------------
void _fastcall TclsTLSeq::RR_TLMEA(_JobData* JData)
{
	String tmpJobName = "";
	String sHeadName = "RR";
	int	   nHeadNum = 4;

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[TclsTLSeq][RR_TLMEA]............... start");

			MeaStableTime_Stamp = Now();

			ReadInfo();

			// Lux 사용시 Energy를 Lux로 변환
			if( RUN_TYPE == e_RUN_LUX )
			{
				LogEqp->AddLog("[T/L] RUN_TYPE=e_RUN_LUX");
				LogEqp->AddLog("[T/L] m_NowENG = " + FloatToStr(m_NowENG));
				//Real ==> Lux(T10)->Eng(SOLO2-in EQP) Change
				//Calibration  : SOLO2 Used... , Path:_CalData\\TL\\ FL_TL_CAL_DATA_XXX.csv
				//Mapping Data : T10 Used...   , Path:Ini\\Device\\TL\\ FL_TL_XXX_MAPDATA.ini
//				m_NowENG = Get_EngToLux(m_NowENG);
//				LogEqp->AddLog("[T/L] Get_EngToLux:m_NowENG = " + FloatToStr(m_NowENG));
			}

			RUN_MODE = RUN_MEA;

			if( TLCOMM[RR_HEAD]->Get_Value("MODE") != "AUTO_MODE" )
			{
				TLCOMM[RR_HEAD]->Set_Value("SET_MODE", "1", pHigh);
            }
			TLCOMM[RR_HEAD]->COMM_USE = true;
			m_Safty_Chk = false;

			m_NowBIT = 0;

			JData->SetTimeOut(PID.OutTime);

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[RR_HEAD]->Get_Value("MODE") == "AUTO_MODE" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
        }
		break;

		case 2 :
		{
			if( Get_MID_ENGData(m_WL, m_NowENG) == true )
			{
				JData->Inc();
			}
			else
			{
				JData->Seq = 100;
            }
		}
		break;

		case 3 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			TLCOMM[RR_HEAD]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);

			JData->Inc();
		}
		break;

		case 4 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[RR_HEAD]->Get_Value("SAFTY_BIT") == "0" )
			{
				JData->Inc();
			}

			if( HWCommon->Simulation ) JData->Inc();
		}
		break;

		case 5 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
				break;
			}

			LogEqp->AddLog("[T/L] m_NowENG : " + FloatToStr(m_NowENG) + ",TurningPoint_ENG : " + FloatToStr(PID.TurningPoint_ENG[m_NowBIT]));
			LogEqp->AddLog("[T/L] m_NowBIT : " + IntToStr(m_NowBIT) );
			TLCOMM[RR_HEAD]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[RR_HEAD]->Set_Value("SET_TARGET_SENSOR", FormatFloat("0", m_RunSensor), pHigh);

			JData->Inc();
		}
		break;

		case 6 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}

			if( TLCOMM[RR_HEAD]->Get_Value("SAFTY_BIT") == "1"  || HWCommon->Simulation )
			{
				MeaStableTime = Now() - MeaStableTime_Stamp;
				LogEqp->AddLog("[T/L] No." + sHeadName + " ... STABLE TIME : " + FormatDateTime("SS:ZZZ",MeaStableTime));

				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 7 :
		{
			// Sequence를 끝내지 않고 Safty 상태 감시하기 위해서.
			if( TLCOMM[RR_HEAD]->Get_Value("SAFTY_BIT") == "0" )
			{
				m_Safty_Chk = false;
			}
			else if( TLCOMM[RR_HEAD]->Get_Value("SAFTY_BIT") == "1" || HWCommon->Simulation )
			{
				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 8 :
			LogEqp->AddLog("[TclsTLSeq][RR_TLMEA]............... finish");
			JData->Stop();
		break;

		case 100 :
		{
			TLCOMM[RR_HEAD]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
			TLCOMM[RR_HEAD]->Set_Value("SET_POWER", 0, pHigh);

			RUN_MODE = RUN_NONE;

//			TLCOMM[HEAD4_HEAD]->COMM_USE = false;

			JData->Alarm("4051");
		}
		break;
	}
}
//---------------------------------------------------------------------------
void _fastcall TclsTLSeq::FL_TLMEASTOP(_JobData* JData)
{
	switch( JData->Seq )
	{
		case 0 :
			JobDataList->Stop("FL_TLMEA");
			JData->Inc();
		break;

		case 1 :
			TLCOMM[FL_HEAD]->Set_Value("SET_MODE", "1", pHigh);         // Auto Mode로 변경
			TLCOMM[FL_HEAD]->Set_Value("SET_TARGET_SENSOR", 0, pHigh);  // Target Sensor값을 0으로 변경하여 동작 종료.
			TLCOMM[FL_HEAD]->Set_Value("SET_POWER", 0, pHigh);

			RUN_MODE  = RUN_NONE;

			TL_NowNit[0] = 0;
			LogEqp->AddLog("[T/L] No.FL... stop");
			JData->Stop();
		break;
	}
}
//---------------------------------------------------------------------------
void _fastcall TclsTLSeq::FR_TLMEASTOP(_JobData* JData)
{
	switch( JData->Seq )
	{
		case 0 :
			JobDataList->Stop("FR_TLMEA");
			JData->Inc();
		break;

		case 1 :
			TLCOMM[FR_HEAD]->Set_Value("SET_MODE", "1", pHigh);         // Auto Mode로 변경
			TLCOMM[FR_HEAD]->Set_Value("SET_TARGET_SENSOR", 0, pHigh);  // Target Sensor값을 0으로 변경하여 동작 종료.
			TLCOMM[FR_HEAD]->Set_Value("SET_POWER", 0, pHigh);

			RUN_MODE  = RUN_NONE;

			TL_NowNit[1] = 0;
			LogEqp->AddLog("[T/L] No.FR... stop");
			JData->Stop();
		break;
	}
}
//---------------------------------------------------------------------------
void _fastcall TclsTLSeq::RL_TLMEASTOP(_JobData* JData)
{
	switch( JData->Seq )
	{
		case 0 :
			JobDataList->Stop("RL_TLMEA");
			JData->Inc();
		break;

		case 1 :
			TLCOMM[RL_HEAD]->Set_Value("SET_MODE", "1", pHigh);         // Auto Mode로 변경
			TLCOMM[RL_HEAD]->Set_Value("SET_TARGET_SENSOR", 0, pHigh);  // Target Sensor값을 0으로 변경하여 동작 종료.
			TLCOMM[RL_HEAD]->Set_Value("SET_POWER", 0, pHigh);

			RUN_MODE  = RUN_NONE;

			TL_NowNit[2] = 0;
			LogEqp->AddLog("[T/L] No.RL... stop");
			JData->Stop();
		break;
	}
}
//---------------------------------------------------------------------------
void _fastcall TclsTLSeq::RR_TLMEASTOP(_JobData* JData)
{
	switch( JData->Seq )
	{
		case 0 :
			JobDataList->Stop("RR_TLMEA");
			JData->Inc();
		break;

		case 1 :
			TLCOMM[RR_HEAD]->Set_Value("SET_MODE", "1", pHigh);         // Auto Mode로 변경
			TLCOMM[RR_HEAD]->Set_Value("SET_TARGET_SENSOR", 0, pHigh);  // Target Sensor값을 0으로 변경하여 동작 종료.
			TLCOMM[RR_HEAD]->Set_Value("SET_POWER", 0, pHigh);

			RUN_MODE  = RUN_NONE;

			TL_NowNit[3] = 0;
			LogEqp->AddLog("[T/L] No.RR... stop");
			JData->Stop();
		break;
	}
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------


