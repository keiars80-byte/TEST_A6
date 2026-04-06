//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uTLSeq.h"

#include <math.h>
#include <IniFiles.hpp>

#include "uLogCommon.h"
#include "uHWEngineObject.h"

#include "uTLComm.h"
#include "uTLMeacomm.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsTLSeq* TLSeq[MAX_TL];

__fastcall TclsTLSeq::TclsTLSeq(int TLNum)
{
	m_TLNum  = TLNum;

	ReadInfo();

	m_Safty_Chk = false;

	RUN_MODE  = RUN_NONE;

	NOW_STEP  = STEP_NONE;
	PREV_STEP = STEP_NONE;

    String tmpJobName = "";
	tmpJobName = "TL_BitRangeSearch_" + IntToStr(TLNum);
	thScheduler->AddJob(tmpJobName, jbl10, &BitRange_Search, 0);
	tmpJobName = "TL_Calibration_" + IntToStr(TLNum);
	thScheduler->AddJob(tmpJobName, jbl10, &Calibration_Sequence, 0);
	tmpJobName = "TL_Measurement_" + IntToStr(TLNum);
	thScheduler->AddJob(tmpJobName, jbl10, &Measurement_Sequence, 0);
	tmpJobName = "TL_Stop_" + IntToStr(TLNum);
	thScheduler->AddJob(tmpJobName, jbl10, &TL_Stop, 0);

	tmpJobName = "TL_Record_" + IntToStr(TLNum);
	thScheduler->AddJob(tmpJobName, jbl10, &Record_TL, 0);

	BL_DataList = NULL;
	Data        = NULL;

	BL_DataList = new TList;
}

__fastcall TclsTLSeq::~TclsTLSeq()
{
	HWEngine->SetOnOff(PID.IO_Name,ioOff);
	
	if( BL_DataList ) delete BL_DataList;
	if( Data        ) delete Data;
	
	RUN_MODE = RUN_NONE;

	TLSeq[m_TLNum-1] = NULL;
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
				tmpJobName = "TL_BitRangeSearch_" + IntToStr(m_TLNum);
				thScheduler->JobStop(tmpJobName);
				tmpJobName = "TL_Calibration_" + IntToStr(m_TLNum);
				thScheduler->JobStop(tmpJobName);
			}
        	else if( RUN_MODE == RUN_MEA )
        	{
				tmpJobName = "TL_Measurement_" + IntToStr(m_TLNum);
				thScheduler->JobStop(tmpJobName);

				if( DataSystem->Value["Record"]["Enable"] == true )
				{
					tmpJobName = "TL_Record_" + IntToStr(m_TLNum);
					thScheduler->JobStop(tmpJobName);
				}
			}

			JData->Inc();
		}
		break;

		case 1 :
		{
			TLCOMM[m_TLNum-1]->Set_Value("SET_MODE", "1", pHigh);         // Auto Mode로 변경
        	TLCOMM[m_TLNum-1]->Set_Value("SET_TARGET_SENSOR", 0, pHigh);  // Target Sensor값을 0으로 변경하여 동작 종료.
//        	TLCOMM[m_TLNum-1]->COMM_USE = false;                          // 통신 종료

			HWEngine->SetOnOff(PID.IO_Name,ioOff);

        	RUN_MODE  = RUN_NONE;

			LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... stop");
			JData->Stop();
        }
		break;
	}
}

void __fastcall TclsTLSeq::BitRange_Search(_JobData* JData)
{
	String tmpJobName   = "TL_Calibration_" + IntToStr(m_TLNum);

	double tmpValue = 0;
	double tmpSafeSnrRange = 0;

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... search bit_range start");

			m_NowBIT = 0;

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
			TLCOMM[m_TLNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[m_TLNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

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

			TLCOMM[m_TLNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

			JData->SetTimeOut(PID.PowerDelay);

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
			tmpSafeSnrRange = PID.MaxSensorRange * 0.01;

			if( fabs(StrToFloatDef(TLCOMM[m_TLNum-1]->Get_Value("SENSOR"),0) - PID.MaxSensorRange) <=  tmpSafeSnrRange )
			{
				JData->SetTimeOut(PID.SafeTime);
				JData->Inc();
			}
			else if( (PID.EndENG <= StrToFloatDef(TL_MEACOMM[m_TLNum-1]->Get_Value("PV"),0))
					&& (PID.EndENG + PID.MaxSafeENGRange >= StrToFloatDef(TL_MEACOMM[m_TLNum-1]->Get_Value("PV"),0)) )
			{
				JData->SetTimeOut(PID.SafeTime);
				JData->Inc();
            }
			else if( PID.EndPower == m_NowPower )
			{
				JData->SetTimeOut(PID.SafeTime);
				JData->Inc();
            }
			else
			{
				JData->Jump(4);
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
			tmpSafeSnrRange = PID.MaxSensorRange * 0.01;

			if( fabs(StrToFloatDef(TLCOMM[m_TLNum-1]->Get_Value("SENSOR"),0) - PID.MaxSensorRange) <=  tmpSafeSnrRange )
			{
				JData->Inc();
			}
			else if( (PID.EndENG <= StrToFloatDef(TL_MEACOMM[m_TLNum-1]->Get_Value("PV"),0))
					&& (PID.EndENG + PID.MaxSafeENGRange >= StrToFloatDef(TL_MEACOMM[m_TLNum-1]->Get_Value("PV"),0)) )
			{
				JData->Inc();
			}
			else if( PID.EndPower == m_NowPower )
			{
				JData->Inc();
			}
			else
			{
				JData->Jump(4);
			}
		}
		break;

		case 9 :
		{
			tmpValue = StrToFloatDef(TL_MEACOMM[m_TLNum-1]->Get_Value("PV"),0);
			tmpValue = (int)(tmpValue / PID.Unit) * PID.Unit;

			if( m_NowBIT == 3 && tmpValue < PID.EndENG )
			{
				LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... cannot reach to maximum unit.[ERROR]");
				JData->Jump(99);
				break;
			}

			PID.TurningPoint_ENG[m_NowBIT] = tmpValue;

			switch( m_NowBIT )
			{
				case 0 : LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... search bit_range(LOW) - success");   break;
				case 1 : LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... search bit_range(MID) - success");   break;
				case 2 : LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... search bit_range(HIGH1) - success"); break;
				case 3 : LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... search bit_range(HIGH2) - success"); break;
			}

			if( tmpValue >= PID.EndENG )
			{
				for( int i = m_NowBIT+1; i < 4; i++ )
				{
					switch( i )
					{
						case 1 : LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... search bit_range(MID) - success");   break;
						case 2 : LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... search bit_range(HIGH1) - success"); break;
						case 3 : LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... search bit_range(HIGH2) - success"); break;
					}
					PID.TurningPoint_ENG[i] = tmpValue;
				}

				JData->Inc();
			}
			else
			{      				
				Get_Power("BIT");
                m_NowBIT++;
				JData->Jump(1);
			}
		}
		break;

		case 10 :
		{
			SaveBitRangeData();

			JData->Jump(100);
		}
		break;

		case 99 :   // Alarm Seq
		{
			TLCOMM[m_TLNum-1]->Set_Value("SET_POWER", "0", pHigh);
			HWEngine->SetOnOff(PID.IO_Name,ioOff);

			RUN_MODE = RUN_NONE;

//			TLCOMM[m_TLNum-1]->COMM_USE = false;

			JData->Alarm("4004");
        }
		break;

		case 100 :
		{
			NOW_STEP  = STEP_NONE;
			PREV_STEP = STEP_NONE;

			m_NowPower  = PID.StartPower;
			m_NowBIT = 0;

        	LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... search bit_range finished");
			JData->Stop();
		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsTLSeq::Calibration_Sequence(_JobData* JData)
{
	String tmpJobName   = "TL_BitRangeSearch_" + IntToStr(m_TLNum);

	double tmpSafeRange = 0;
	double tmpNowPV     = 0;

	// Kevin 2013.04.08 : Calibration시 통신 속도를 맞추기 위해서 추가.
	// GLR의 경우 여러개의 Top Light에서 동시에 Read Command가 나가기때문에 통신이 느리므로
	// 이를 정지 시켜놓고, Calibration할 Top Light Command만 나가도록 수정
	if( COMPORT->MSG_COUNT[TLCOMM[m_TLNum-1]->CTRL->PortName] == 0 )
	{
		TLCOMM[m_TLNum-1]->AlwaysCommand();
	}

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... calibration start");

			// Kevin 2013.04.08 : Calibration시 통신 속도를 맞추기 위해서 추가.
			// GLR의 경우 여러개의 Top Light에서 동시에 Read Command가 나가기때문에 통신이 느리므로
			// 이를 정지 시켜놓고, Calibration할 Top Light Command만 나가도록 수정
			thScheduler->JobStop("ALWAYS_COMM_LIGHT");
			
			ReadInfo();

			RUN_MODE   = RUN_CAL;

			NOW_STEP  = STEP_NONE;
			PREV_STEP = STEP_NONE;

			TLCOMM[m_TLNum-1]->COMM_USE  = true;

			DEVICE_MNG->MEA_NAME = TL_MEACOMM[m_TLNum-1]->CTRL->Name;
			thScheduler->JobStart("ALWAYS_MEACOMM");

			if(TL_MEACOMM[m_TLNum-1]->CTRL->Name == "SOLO2")
			{
				 TL_MEACOMM[m_TLNum-1]->Set_Value("SET_WL",IntToStr(TL_MEACOMM[m_TLNum-1]->CTRL->WaveLen) ,pHigh);
			}

			m_NowPower = PID.StartPower;
			m_NowENG   = 0;

			HWEngine->SetOnOff(PID.IO_Name,ioOn);

			JData->Inc();
		}
		break;

		case 1 :
		{
			TLCOMM[m_TLNum-1]->Set_Value("SET_MODE" , "0", pHigh);
			TLCOMM[m_TLNum-1]->Set_Value("SET_POWER", "0", pHigh);

			JData->Inc();
		}
		break;

		case 2 :
		{
			if( TLCOMM[m_TLNum-1]->Get_Value("MODE") == "MANUAL_MODE" )
			{
				JData->Inc();
            }
        }
		break;

		case 3 :
		{
			// BitRange_Search() 작업 시작
			thScheduler->JobStart(tmpJobName);

			JData->Inc();
		}
		break;

		case 4 :
		{
			// BitRange_Search() 작업이 완료되면 다음 Sequence로 이동
			if( thScheduler->JobState(tmpJobName) == jbsNone )
			{
                m_NowENG    = PID.StartENG;
				JData->Inc();
			}
			else if( thScheduler->JobState(tmpJobName) == jbsError )
			{
				// Kevin 2013.04.08 : Calibration시 통신 속도를 맞추기 위해서 추가.
				// GLR의 경우 여러개의 Top Light에서 동시에 Read Command가 나가기때문에 통신이 느리므로
				// 이를 정지 시켜놓고, Calibration할 Top Light Command만 나가도록 수정
				thScheduler->JobStart("ALWAYS_COMM_LIGHT");
				JData->Error();
			}
		}
		break;

		case 5 :
		{
			m_StepPower = PID.StepPower;

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
            }

			TLCOMM[m_TLNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[m_TLNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

			JData->SetTimeOut(PID.PowerDelay*2);

			JData->Inc();
		}
		break;

		case 6 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 7 :
		{
			TLCOMM[m_TLNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

			JData->SetTimeOut(PID.PowerDelay);

			JData->Inc();        
        }
		break;

		case 8 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 9 :
		{
			tmpSafeRange = m_NowENG * PID.SafeRange * 0.01;
			tmpNowPV     = StrToFloatDef(TL_MEACOMM[m_TLNum-1]->Get_Value("PV"),0);

			if( tmpSafeRange < PID.MinSafeENGRange )
			{
				tmpSafeRange = PID.MinSafeENGRange;
			}
			else if( tmpSafeRange > PID.MaxSafeENGRange )
			{
				tmpSafeRange = PID.MaxSafeENGRange;
			}

			if( tmpNowPV >= (m_NowENG - tmpSafeRange) && tmpNowPV <= (m_NowENG + tmpSafeRange) )
			{
				JData->SetTimeOut(PID.SafeTime);
				JData->Inc();
			}
			else
			{
				Get_Power("CAL");
				JData->Jump(7);
            }
		}
		break;

		case 10 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 11 :
		{
			tmpSafeRange = m_NowENG * PID.SafeRange * 0.01;
			tmpNowPV     = StrToFloatDef(TL_MEACOMM[m_TLNum-1]->Get_Value("PV"),0);

			if( tmpSafeRange < PID.MinSafeENGRange )
			{
				tmpSafeRange = PID.MinSafeENGRange;
			}
			else if( tmpSafeRange > PID.MaxSafeENGRange )
			{
				tmpSafeRange = PID.MaxSafeENGRange;
			}

			if( tmpNowPV >= (m_NowENG - tmpSafeRange) && tmpNowPV <= (m_NowENG + tmpSafeRange) )
			{
				JData->Inc();
			}
			else
			{
				Get_Power("CAL");
				JData->Jump(7);
			}
		}
		break;

		case 12 :
		{
			LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... calibration(" + FloatToStr(m_NowENG) + ") - success");

			Data = new S_BL_Data;

			Data->Bit    = m_NowBIT;
			Data->Energy = m_NowENG;
			Data->Sensor = StrToFloatDef(TLCOMM[m_TLNum-1]->Get_Value("SENSOR"),0);

			// add to Data List
			Add_Data(Data);

			JData->Inc();
        }
		break;

		case 13 :
		{
			if( m_NowENG < PID.EndENG )
			{
				m_NowENG = m_NowENG + Get_StepENG();
				JData->Jump(5);
			}
			else
			{
				JData->Inc();
            }
        }
		break;

		case 14 :
		{
			// Save to file
			File_Save();

			JData->Jump(100);
		}
		break;

		case 100 :
		{
			TLCOMM[m_TLNum-1]->Set_Value("SET_POWER", IntToStr(0), pHigh);

			HWEngine->SetOnOff(PID.IO_Name,ioOn);

			RUN_MODE = RUN_NONE;

			// Kevin 2013.04.08 : Calibration시 통신 속도를 맞추기 위해서 추가.
			// GLR의 경우 여러개의 Top Light에서 동시에 Read Command가 나가기때문에 통신이 느리므로
			// 이를 정지 시켜놓고, Calibration할 Top Light Command만 나가도록 수정
			thScheduler->JobStart("ALWAYS_COMM_LIGHT");

        	LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "... calibration finished");
			JData->Stop();
		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsTLSeq::Measurement_Sequence(_JobData* JData)
{
	String tmpJobName = "";
	
	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + "	Set : " + FloatToStr(m_NowENG) + " ... start");

			if( DataSystem->Value["Record"]["Enable"] == true )
			{
				tmpJobName = "TL_Record_" + IntToStr(m_TLNum);
				thScheduler->JobStart(tmpJobName);
			}

			MeaStableTime_Stamp = Now();

			ReadInfo();

			RUN_MODE = RUN_MEA;

			if( TLCOMM[m_TLNum-1]->Get_Value("MODE") != "AUTO_MODE" )
			{
				TLCOMM[m_TLNum-1]->Set_Value("SET_MODE", "1", pHigh);
            }
			TLCOMM[m_TLNum-1]->COMM_USE = true;
			m_Safty_Chk = false;

			HWEngine->SetOnOff(PID.IO_Name,ioOn);

			m_NowBIT = 0;

			JData->SetTimeOut(PID.OutTime);

			JData->Inc();
		}
		break;

		case 1 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Jump(100);
				break;
			}
			
			if( TLCOMM[m_TLNum-1]->Get_Value("MODE") == "AUTO_MODE" )
			{
				JData->Inc();
			}
        }
		break;

		case 2 :
		{
			if( Get_MID_ENGData(m_NowENG) == true )
			{
				JData->Inc();
			}
			else
			{
				// Jam();
				JData->Jump(100);
            }
		}
		break;

		case 3 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Jump(100);
				break;
			}

			TLCOMM[m_TLNum-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
//			if(FrmTL->FamTL1->IllumiFlag)
//			{
//				HWEngine->SetOnOff(PID.IO_Name,ioOn);
//			}

			HWEngine->SetOnOff(PID.IO_Name,ioOn);

			JData->Inc();
		}
		break;

		case 4 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Jump(100);
				break;
			}

			if( TLCOMM[m_TLNum-1]->Get_Value("SAFTY_BIT") == "0" )
			{
				JData->Inc();
			}
		}
		break;

		case 5 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Jump(100);
				break;
			}

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
				break;
			}
				
			TLCOMM[m_TLNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			TLCOMM[m_TLNum-1]->Set_Value("SET_TARGET_SENSOR", FormatFloat("0", m_RunSensor), pHigh);

			JData->Inc();
		}
		break;

		case 6 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Jump(100);
				break;
			}

			if( TLCOMM[m_TLNum-1]->Get_Value("SAFTY_BIT") == "1" )
			{
				MeaStableTime = Now() - MeaStableTime_Stamp;
				LogEqp->AddLog("[T/L] No." + IntToStr(m_TLNum) + " ... STABLE TIME : " + FormatDateTime("SS:ZZZ",MeaStableTime));

				m_Safty_Chk = true;
				JData->Inc();
			}
		}
		break;

		case 7 :
		{
			// Sequence를 끝내지 않고 Safty 상태 감시하기 위해서.
			if( TLCOMM[m_TLNum-1]->Get_Value("SAFTY_BIT") == "0" )
			{
				m_Safty_Chk = false;
			}
			else if( TLCOMM[m_TLNum-1]->Get_Value("SAFTY_BIT") == "1" )
			{
				m_Safty_Chk = true;
			}
		}
		break;

		case 100 :
		{
			TLCOMM[m_TLNum-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
			
			HWEngine->SetOnOff(PID.IO_Name,ioOff);

			RUN_MODE = RUN_NONE;

//			TLCOMM[m_TLNum-1]->COMM_USE = false;

			JData->Alarm("4003");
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
	if( TYPE == "BIT" )
	{
		if( StrToFloatDef(TLCOMM[m_TLNum-1]->Get_Value("SENSOR"),0) < PID.MaxSensorRange
			&& StrToFloatDef(TL_MEACOMM[m_TLNum-1]->Get_Value("PV"),0) < PID.EndENG + PID.MaxSafeENGRange )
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
		if( StrToFloatDef(TL_MEACOMM[m_TLNum-1]->Get_Value("PV"),0) < m_NowENG )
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
	String sFileName = "TL_PID_" + IntToStr(m_TLNum) + ".ini";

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
		tmpStr = "TurningPoint_BIT_" + IntToStr(i);
		IniFile->WriteFloat("TLPID", tmpStr, PID.TurningPoint_ENG[i]);
	}

	delete IniFile;
}
//---------------------------------------------------------------------------

void TclsTLSeq::ReadInfo()
{
	String tmpStr = "";
	String sFileName = "TL_PID_" + IntToStr(m_TLNum) + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\TL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile* IniFile = new TIniFile(Path);
	
	PID.IO_Name   = IniFile->ReadString("TLPID", "IO_Name"   , "" );

	PID.SafeRange  = IniFile->ReadFloat ("TLPID", "SafeRange" , 0  );
	PID.SafeTime   = IniFile->ReadFloat ("TLPID", "SafeTime"  , 0  );
	PID.PowerDelay = IniFile->ReadFloat ("TLPID", "PowerDelay"  , 0  );
	PID.OutTime	   = IniFile->ReadFloat ("TLPID", "OutTime"   , 0  );

	PID.Unit      = IniFile->ReadFloat ("TLPID", "Unit"      , 0  );
	PID.StepENG   = IniFile->ReadFloat ("TLPID", "StepENG"   , 0  );
	PID.StartENG  = IniFile->ReadFloat ("TLPID", "StartENG"  , 0  );
	PID.EndENG    = IniFile->ReadFloat ("TLPID", "EndENG"    , 0  );

	PID.MinSafeENGRange = IniFile->ReadFloat ("TLPID", "MinSafeENGRange" , 0 );
	PID.MaxSafeENGRange = IniFile->ReadFloat ("TLPID", "MaxSafeENGRange" , 0 );

	PID.MaxSensorRange  = IniFile->ReadFloat ("TLPID", "MaxSensorRange"  , 0 );

	PID.StartPower = IniFile->ReadInteger("TLPID", "StartPower" , 0 );
	PID.EndPower   = IniFile->ReadInteger("TLPID", "EndPower" , 0 );
	PID.StepPower  = IniFile->ReadInteger("TLPID", "StepPower"  , 0 );

	for( int i = 0; i < 4; i ++ )
	{
		tmpStr = "TurningPoint_BIT_" + IntToStr(i);
		PID.TurningPoint_ENG[i] = IniFile->ReadFloat("TLPID", tmpStr, 0 );
	}

	delete IniFile;
}
//---------------------------------------------------------------------------

void TclsTLSeq::Add_Data(S_BL_Data* tmpData)
{
	BL_DataList->Add((void*)tmpData);
}

S_BL_Data*  TclsTLSeq::Get_Data(int Index)
{
	S_BL_Data* tmpData;

	tmpData = (S_BL_Data*)BL_DataList->Items[Index];

	return tmpData;
}
//---------------------------------------------------------------------------

void TclsTLSeq::File_Save()
{
	String sFileName = "TL_CAL_DATA_" + IntToStr(m_TLNum) + ".csv";
	String sData="";
	String sENGData[4] = {"",};

	TStringList* stList = new TStringList();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\Device\\TL\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		stList->SaveToFile(Path);
	}
	else DeleteFile(Path);

	String tmp = "ENERGY, BIT, SENSOR,";
	stList->Add(tmp);

	for( int i = 0; i < BL_DataList->Count; i++ )
	{
		S_BL_Data* tmpData;
		tmpData = Get_Data(i);

		sENGData[0] = tmpData->Energy;
		sENGData[1]	= IntToStr(tmpData->Bit);
		sENGData[2] = FormatFloat("0.000", tmpData->Sensor);

		String tmp2 = sENGData[0] + "," + sENGData[1] + "," + sENGData[2] + ",";
    	stList->Add(tmp2);
	}

	stList->SaveToFile(Path);

    // List clear
	BL_DataList->Clear();

	delete stList;
}
//---------------------------------------------------------------------------

bool TclsTLSeq::Get_MID_ENGData(double SetENG)
{
	String sFileName = "TL_CAL_DATA_" + IntToStr(m_TLNum) + ".csv";
	TStringList* stList = new TStringList();

	S_BL_Data* tmp1 = new S_BL_Data;
	S_BL_Data* tmp2 = new S_BL_Data;

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\Device\\TL\\" + sFileName;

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

void __fastcall TclsTLSeq::Record_TL(_JobData* JData)
{
	String tmpStr = "";

	switch( JData->Seq )
	{
		case 0 :
			JData->SetTimeOut(DataSystem->Value["Record"]["Interval"]);
			JData->Inc();
		break;

		case 1 :
			if( JData->CheckTimeOut() == true )
			{
    			tmpStr = "[T/L] No." + IntToStr(m_TLNum)
    					+ " : Target = " + FormatFloat("0",m_RunSensor)
						+ " ,  Present = " + StrToIntDef(TLCOMM[m_TLNum-1]->Get_Value("SENSOR"),0);
    			LogRecord->FileName = "TopLight_" + IntToStr(m_TLNum) + ".log";
    			LogRecord->AddLog(tmpStr);
				JData->Dec();
            }
		break;
    }
}
//---------------------------------------------------------------------------
