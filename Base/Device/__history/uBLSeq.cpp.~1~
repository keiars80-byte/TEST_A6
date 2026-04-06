//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uBLSeq.h"

#include <memory>         // INI Files
#include <IniFiles.hpp>
#include <math.h>
#include <Math.hpp>

#include "uAutoStage.h"
#include "uAutoLinear.h"
#include "uAutoGlassAlign.h"

#include "uCommon.h"
#include "uLogCommon.h"
#include "uHWCommon.h"
#include "uHWEngineObject.h"

#include "uXMLRunData.h"
#include "uXMLSpeedData.h"
#include "uXMLPosData.h"
#include "uXMLEtcData.h"

#include "uBLComm.h"
#include "uBLMeacomm.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsBLSeq* BLSeq;
//---------------------------------------------------------------------------

__fastcall TclsBLSeq::TclsBLSeq()
{
	m_HeadNum  = 1;
	mBitChange = -1;

	UniData = NULL;

	BLCR = new TCriticalSection;

	ReadInfo();

	m_Safty_Chk = false;

	RUN_MODE  = RUN_NONE;

	NOW_STEP  = STEP_NONE;
	PREV_STEP = STEP_NONE;

	m_SelectBLMEA = 1;
	m_SelectIllumi = 0;

	for(int i = 0; i < MAX_BL; i++)
	{
		BL_MEA[i] = new TclsBLMea(i+1);
	}

	String tmpJobName = "";

	tmpJobName = "BL_BitRangeSearch";
	JobDataList->Add(tmpJobName, jbl10, &BitRange_Search);	//Default Calibration ÇÒ¶§ »ç¿ë(SDC¿¡¼­´Â »ç¿ë¾ÈÇÔ)
	tmpJobName = "BL_CAL_DEFAULT";
	JobDataList->Add(tmpJobName, jbl10, &Calibration_Sequence);	//Default Calibration ÇÒ¶§ »ç¿ë(SDC¿¡¼­´Â »ç¿ë¾ÈÇÔ)


	tmpJobName = "BLMEA_DEFAULT";
	JobDataList->Add(tmpJobName, jbl10, &Measurement_Sequence);
	tmpJobName = "BL_STOP_DEFAULT";
	JobDataList->Add(tmpJobName, jbl10, &BL_Stop);

    tmpJobName = "BL_Calibration";
	JobDataList->Add(tmpJobName, jbl10, &Point_Calibataion_SEQ);

	tmpJobName = "BLMea_Verification";
	JobDataList->Add(tmpJobName, jbl10, &BLMEA_VERIFICATION);

	tmpJobName = "BLMea_UniformityTest";
	JobDataList->Add(tmpJobName, jbl10, &BLMEA_UniformityTest);

	tmpJobName = "BL_Make_MapData";
	JobDataList->Add(tmpJobName, jbl10, &Make_MapData);

	JobDataList->Add("FL_BLMEA", jbl10, &FL_MEA);
	JobDataList->Add("FR_BLMEA", jbl10, &FR_MEA);
	JobDataList->Add("RL_BLMEA", jbl10, &RL_MEA);
	JobDataList->Add("RR_BLMEA", jbl10, &RR_MEA);

	JobDataList->Add("FL_BLMEASTOP", jbl10, &FL_MEASTOP);
	JobDataList->Add("FR_BLMEASTOP", jbl10, &FR_MEASTOP);
	JobDataList->Add("RL_BLMEASTOP", jbl10, &RL_MEASTOP);
	JobDataList->Add("RR_BLMEASTOP", jbl10, &RR_MEASTOP);

	BL_DataList   = NULL;
	BLCalDataList = NULL;
	BL_Data       = NULL;
	MapDataList_1 = NULL;
	MapDataList_2 = NULL;

	T10_MapDataList_1 = NULL;
	T10_MapDataList_2 = NULL;

	BL_DataList    = new TList;
	BLCalDataList  = new TList;
	MeaVerichkData = new TList;
	MapDataList_1  = new TList;
	MapDataList_2  = new TList;

	T10_MapDataList_1  = new TList;
	T10_MapDataList_2  = new TList;

	UniMeaData     = new TStringList;

	SensorAvr = new TStringList;
	EnergyAvr = new TStringList;

	BL_CALDATA    = new S_BLCAL_DATA;

	MapDataLoad();
	IllumiMapDataLoad();

	// Kevin Add 2015.10.21 : BL Board Init
	InitBLBoard();
}
//---------------------------------------------------------------------------

__fastcall TclsBLSeq::~TclsBLSeq()
{
	if( m_IOName != "" ) HWEngine->OnOff[m_IOName] = ioOff;

	Init_Data();
	BLCalDataInit();
	MapDataInit();

	if( BL_DataList    ) delete BL_DataList;
	if( BLCalDataList  ) delete BLCalDataList;

	if( MeaVerichkData ) delete MeaVerichkData;
	if( MapDataList_1  ) delete MapDataList_1;
	if( MapDataList_2  ) delete MapDataList_2;

	if( T10_MapDataList_1 ) delete T10_MapDataList_1;
	if( T10_MapDataList_2 ) delete T10_MapDataList_2;

	if( BL_CALDATA    ) delete BL_CALDATA;

	if( UniMeaData ) delete UniMeaData;
	if( SensorAvr  ) delete SensorAvr;
	if( EnergyAvr  ) delete EnergyAvr;

	RUN_MODE = RUN_NONE;

	for(int i = 0; i < MAX_BL; i++)
	{
		delete BL_MEA[i];
	}

	if( BLCR ) delete BLCR;

	BLSeq = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TclsBLSeq::BL_Stop(_JobData* JData)
{
	String tmpJobName = "";

	m_Safty_Chk = false;

	tmpJobName = "BL_BitRangeSearch";
	JobDataList->Stop(tmpJobName);

	tmpJobName = "BL_CAL_DEFAULT";
	JobDataList->Stop(tmpJobName);

	tmpJobName = "BL_Make_MapData";
	JobDataList->Stop(tmpJobName);

	tmpJobName = "BLMEA_DEFAULT";
	JobDataList->Stop(tmpJobName);

    tmpJobName = "BL_Calibration";
    JobDataList->Stop(tmpJobName);

	tmpJobName = "BLMea_Verification";
	JobDataList->Stop(tmpJobName);

	tmpJobName = "BLMea_UniformityTest";
	JobDataList->Stop(tmpJobName);

	JobDataList->Start("ALWAYS_COMM_LIGHT");

	JobDataList->Start("FL_BLMEASTOP");
	JobDataList->Start("FR_BLMEASTOP");
	JobDataList->Start("RL_BLMEASTOP");
	JobDataList->Start("RR_BLMEASTOP");

	BLCOMM[m_HeadNum-1]->Set_Value("SET_MODE", "0", pHigh);         // Auto Mode·Î º¯°æ
	BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);        // Target Sensor°ªÀ» 0À¸·Î º¯°æÇÏ¿© µ¿ÀÛ Á¾·á.

	//if( m_IOName != "" ) HWEngine->OnOff[m_IOName] = ioOff;
	AllOffIO();

	// Kevin Fix 2015.01.05 : B/L Calibration memory leak fix
	Init_Data();

	RUN_MODE  = RUN_NONE;

	JData->Stop();
}
//---------------------------------------------------------------------------

void __fastcall TclsBLSeq::BitRange_Search(_JobData* JData)
{
	double tmpValue = 0;
	double tmpSafeSnrRange = 0;

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[B/L] ... search bit_range start");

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
			BLCOMM[m_HeadNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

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

			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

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

			if( fabs(StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) - PID.MaxSensorRange) <=  tmpSafeSnrRange )
			{
				JData->SetTimeOut(PID.PowerDelay);
				JData->Inc();
			}
			else if( (PID.EndENG <= StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0))
					&& (PID.EndENG + PID.MaxSafeENGRange >= StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0)) )
			{
				JData->SetTimeOut(PID.PowerDelay);
				JData->Inc();
			}
			else if( PID.EndPower == m_NowPower )
			{
				JData->SetTimeOut(PID.PowerDelay);
				JData->Inc();
            }
			else
			{
				JData->Seq = 4;
			}
			SensorAvr->Clear();
		}
		break;

		case 7 :
		{
			tmpSafeSnrRange = PID.MaxSensorRange * 0.01;

			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
			{
				tmpValue = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0), StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
			}
			else
			{
				tmpValue = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
			}

			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 8 :
		{
			tmpSafeSnrRange = PID.MaxSensorRange * 0.01;

			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
			{
				tmpValue = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0), StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
			}
			else
			{
				tmpValue = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
			}

			if( fabs(StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) - PID.MaxSensorRange) <= tmpSafeSnrRange )
			{
				JData->Inc();
			}
			else if( PID.EndENG <= tmpValue && PID.EndENG + PID.MaxSafeENGRange >= tmpValue )
			{
				JData->Inc();
			}
			else if( PID.EndPower == m_NowPower )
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
			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
			{
				tmpValue = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0), StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
			}
			else
			{
				tmpValue = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
			}

			tmpValue = (int)(tmpValue / PID.Unit) * PID.Unit;

			if( m_NowBIT == 3 && tmpValue < PID.EndENG )
			{
				LogEqp->AddLog("[B/L] ... cannot reach to maximum unit.[ERROR]");
				JData->Seq = 99;
				break;
			}

			PID.TurningPoint_ENG[m_NowBIT] = tmpValue;

			switch( m_NowBIT )
			{
				case 0 : LogEqp->AddLog("[B/L] ... search bit_range(LOW) - success");   break;
				case 1 : LogEqp->AddLog("[B/L] ... search bit_range(MID) - success");   break;
				case 2 : LogEqp->AddLog("[B/L] ... search bit_range(HIGH1) - success"); break;
				case 3 : LogEqp->AddLog("[B/L] ... search bit_range(HIGH2) - success"); break;
			}

			if( tmpValue >= PID.EndENG )
			{
				for( int i = m_NowBIT+1; i < 4; i++ )
				{
					switch( i )
					{
						case 1 : LogEqp->AddLog("[B/L] ... search bit_range(MID) - success");   break;
						case 2 : LogEqp->AddLog("[B/L] ... search bit_range(HIGH1) - success"); break;
						case 3 : LogEqp->AddLog("[B/L] ... search bit_range(HIGH2) - success"); break;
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
			SaveBitRangeData("DEF_CAL");

			JData->Seq = 100;
		}
		break;

		case 99 :   // Alarm Seq
		{
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);
			HWEngine->OnOff[m_IOName] = ioOff;

			RUN_MODE = RUN_NONE;

			JData->Alarm("4002");
			JobDataList->Start("ALWAYS_COMM_LIGHT");
        }
		break;

		case 100 :
		{
			NOW_STEP  = STEP_NONE;
			PREV_STEP = STEP_NONE;

			m_NowPower  = PID.StartPower;
			m_NowBIT = 0;

			LogEqp->AddLog("[B/L] ... search bit_range finished");
			JData->Stop();
		}
		break;
	}
}
//---------------------------------------------------------------------------

double TclsBLSeq::Get_SersorAvr()
{
	double tmpAvr = 0.0;

	for( int i = 0; i < SensorAvr->Count; i++ )
	{
		tmpAvr += StrToFloatDef(SensorAvr->Strings[i],0);
	}

	tmpAvr /= SensorAvr->Count;

	return tmpAvr;
}
//---------------------------------------------------------------------------

double TclsBLSeq::Get_EnergyAvr()
{
	double tmpAvr = 0.0;

	for( int i = 0; i < EnergyAvr->Count; i++ )
	{
		tmpAvr += StrToFloatDef(EnergyAvr->Strings[i],0);
	}

	tmpAvr /= EnergyAvr->Count;

	return tmpAvr;
}
//---------------------------------------------------------------------------

// SDC ¿¡¼­ »ç¿ë ¾ÈÇÔ
void _fastcall TclsBLSeq::Calibration_Sequence(_JobData* JData)
{
	String ioname = "";

	double tmpSafeRange = 0;
	double tmpNowPV     = 0;
	double tmpSensor = 0;

	// Kevin 2013.04.08 : Calibration½Ã Åë½Å ¼Óµµ¸¦ ¸ÂÃß±â À§ÇØ¼­ Ãß°¡.
	// GLRÀÇ °æ¿ì ¿©·¯°³ÀÇ Back Light¿¡¼­ µ¿½Ã¿¡ Read Command°¡ ³ª°¡±â¶§¹®¿¡ Åë½ÅÀÌ ´À¸®¹Ç·Î
	// ÀÌ¸¦ Á¤Áö ½ÃÄÑ³õ°í, CalibrationÇÒ Back Light Command¸¸ ³ª°¡µµ·Ï ¼öÁ¤
	if( COMPORT->MSG_COUNT[ BLCOMM[m_HeadNum-1]->CTRL->PortName ] == 0 )
	{
		BLCOMM[m_HeadNum-1]->AlwaysCommand();
		if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
		{
			BL_MEACOMM[SELECT_MEA-1]->AlwaysCommand();
		}
	}

	if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "D3298F" &&
		COMPORT->MSG_COUNT[BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName] == 0 )
	{
		BL_MEACOMM[SELECT_MEA-1]->AlwaysCommand();
	}

	switch( JData->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[B/L] Default ... calibration start");


			// Kevin 2013.04.08 : Calibration½Ã Åë½Å ¼Óµµ¸¦ ¸ÂÃß±â À§ÇØ¼­ Ãß°¡.
			// GLRÀÇ °æ¿ì ¿©·¯°³ÀÇ Back Light¿¡¼­ µ¿½Ã¿¡ Read Command°¡ ³ª°¡±â¶§¹®¿¡ Åë½ÅÀÌ ´À¸®¹Ç·Î
			// ÀÌ¸¦ Á¤Áö ½ÃÄÑ³õ°í, CalibrationÇÒ Back Light Command¸¸ ³ª°¡µµ·Ï ¼öÁ¤
			JobDataList->Stop("ALWAYS_COMM_LIGHT");

			// Kevin Fix 2015.01.05 : B/L Calibration memory leak fix
			Init_Data();
//			MapDataLoad();

			HWEngine->OnOff["LAMP_ON"] = ioOff;

			ReadInfo();

			RUN_MODE   = RUN_CAL;

			NOW_STEP  = STEP_NONE;
			PREV_STEP = STEP_NONE;

			BLCOMM[m_HeadNum-1]->COMM_USE  = true;
			BL_MEACOMM[SELECT_MEA-1]->COMM_USE  = true;

			m_NowPower = PID.StartPower;
			m_NowENG   = 0;

			ioname = m_IOName;
			m_IOName = "";
			m_IOName = m_IOName + "H" + IntToStr(m_HeadNum) + "_B" + ioname;

			HWEngine->OnOff[m_IOName] = ioOn;
			JData->Inc();
		}
		break;

		case 1 :
		{
			BLCOMM[m_HeadNum-1]->Set_Value("SET_MODE" , "0", pHigh);
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);

			JData->Inc();
		}
		break;

		case 2 :
		{
			if( BLCOMM[m_HeadNum-1]->Get_Value("MODE") == "MANUAL_MODE" )
			{
				JobDataList->Start("ServoOff");
				JobDataList->Start("LiftDisable");
				JData->Inc();
			}
		}
		break;

		case 3 :
			if( JobDataList->GetState("ServoOff")     != jbsNone ) break;
			if( JobDataList->GetState("LiftDisable")     != jbsNone ) break;

			JData->Inc();
		break;

		case 4 :
		{
			// BitRange_Search() ÀÛ¾÷ ½ÃÀÛ
			JobDataList->Start("BL_BitRangeSearch");

			JData->Inc();
		}
		break;

		case 5 :
		{
			// BitRange_Search() ÀÛ¾÷ÀÌ ¿Ï·áµÇ¸é ´ÙÀ½ Sequence·Î ÀÌµ¿
			if( JobDataList->GetState("BL_BitRangeSearch") == jbsNone )
			{
				m_NowENG    = PID.StartENG;
				JData->Inc();
			}
			else if( JobDataList->GetState("BL_BitRangeSearch") == jbsError )
			{
				// Kevin 2013.04.08 : Calibration½Ã Åë½Å ¼Óµµ¸¦ ¸ÂÃß±â À§ÇØ¼­ Ãß°¡.
				// GLRÀÇ °æ¿ì ¿©·¯°³ÀÇ Back Light¿¡¼­ µ¿½Ã¿¡ Read Command°¡ ³ª°¡±â¶§¹®¿¡ Åë½ÅÀÌ ´À¸®¹Ç·Î
				// ÀÌ¸¦ Á¤Áö ½ÃÄÑ³õ°í, CalibrationÇÒ Back Light Command¸¸ ³ª°¡µµ·Ï ¼öÁ¤
				JobDataList->Start("ALWAYS_COMM_LIGHT");
				JData->Error();
				break;
			}
		}
		break;

		case 6 :
		{
			m_StepPower = PID.StepPower;

			if( m_NowENG > PID.TurningPoint_ENG[m_NowBIT] )
			{
				m_NowBIT++;
				break;
			}

			BLCOMM[m_HeadNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

			JData->SetTimeOut(PID.PowerDelay*2);

			JData->Inc();
		}
		break;

		case 7 :
		{
			if( JData->CheckTimeOut() == true )
			{
				if( StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("BIT"),0) == m_NowBIT )
				{
					JData->Inc();
				}
			}
		}
		break;

		case 8 :
		{
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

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
		{
			tmpSafeRange = m_NowENG * PID.SafeRange * 0.01;

			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
			{
				tmpNowPV = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0), StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
			}
			else
			{
				tmpNowPV = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
			}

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
				JData->Seq = 8;
			}

			SensorAvr->Clear();
		}
		break;

		case 11 :
		{
			tmpSafeRange = m_NowENG * PID.SafeRange * 0.01;

			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
			{
				tmpNowPV = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0), StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
			}
			else
			{
				tmpNowPV = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
			}

			if( tmpNowPV >= (m_NowENG - tmpSafeRange) && tmpNowPV <= (m_NowENG + tmpSafeRange) )
			{
			    tmpSensor = StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0);
				SensorAvr->Add(FloatToStr(tmpSensor));
			}

			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 12 :
		{
			tmpSafeRange = m_NowENG * PID.SafeRange * 0.01;

			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
			{
				tmpNowPV = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0), StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
			}
			else
			{
				tmpNowPV = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
			}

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
				tmpSensor = StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0);
				SensorAvr->Add(FloatToStr(tmpSensor));
				JData->Inc();
			}
			else
			{
				Get_Power("CAL");
				JData->Seq = 8;
				break;
			}
		}
		break;

		case 13 :
		{
			LogEqp->AddLog("[B/L] Default ... calibration(" + FloatToStr(m_NowENG) + ") - success");

			BL_Data = new S_BL_Data;

			BL_Data->Bit    = m_NowBIT;
			BL_Data->Energy = m_NowENG;
			BL_Data->Sensor = Get_SersorAvr(); //StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0);

			// add to Data List
			Add_Data(BL_Data);

			JData->Inc();
        }
		break;

		case 14 :
		{
			if( m_NowENG < PID.EndENG )
			{
				m_NowENG = m_NowENG + Get_StepENG();
				JData->Seq = 6;
			}
			else
			{
				JData->Inc();
            }
        }
		break;

		case 15 :
		{
			// Save to file
			File_Save();

			JData->Seq = 100;
		}
		break;

		case 100 :
		{
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);

			HWEngine->OnOff[m_IOName] = ioOff;

			RUN_MODE = RUN_NONE;

			// Kevin 2013.04.08 : Calibration½Ã Åë½Å ¼Óµµ¸¦ ¸ÂÃß±â À§ÇØ¼­ Ãß°¡.
			// GLRÀÇ °æ¿ì ¿©·¯°³ÀÇ Back Light¿¡¼­ µ¿½Ã¿¡ Read Command°¡ ³ª°¡±â¶§¹®¿¡ Åë½ÅÀÌ ´À¸®¹Ç·Î
			// ÀÌ¸¦ Á¤Áö ½ÃÄÑ³õ°í, CalibrationÇÒ Back Light Command¸¸ ³ª°¡µµ·Ï ¼öÁ¤
			JobDataList->Start("ALWAYS_COMM_LIGHT");

			LogEqp->AddLog("[B/L] Default ... calibration finished");
			JData->Stop();
		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::Measurement_Sequence(_JobData* JData)
{
	String tmpJobName = "";
	String ioname = "";

	switch( JData->Seq )
	{
		case 0 :
		{
        	LogEqp->AddLog("****** [uBLSeq] - [Measurement_Sequence] [START] ******");
			ReadInfo();	// BL_PID.ini ÆÄÀÏ Read

			if( Get_MID_ENGData(m_NowENG) == false )	// BL_DEFAULT_CAL_DATA.csv ÆÄÀÏ Read
			{
				JData->Seq = 99;
				break;
			}

			RUN_MODE = RUN_MEA;

            if( m_NowENG >= 2000 )
			{
				BLCOMM[m_HeadNum-1]->Set_Value("SET_SAFTY_RANGE", "1", pHigh);
			}
			else if( m_NowENG < 2000 && m_NowENG > 900 )
			{
				BLCOMM[m_HeadNum-1]->Set_Value("SET_SAFTY_RANGE", "3", pHigh);
			}
			else
			{
				BLCOMM[m_HeadNum-1]->Set_Value("SET_SAFTY_RANGE", "10", pHigh);
			}

			BLCOMM[m_HeadNum-1]->Set_Value("SET_MODE", "1", pHigh);

			BLCOMM[m_HeadNum-1]->COMM_USE = true;

			m_Safty_Chk = false;

			ioname = m_IOName;
			m_IOName = "";
			m_IOName = m_IOName + "H" + IntToStr(m_HeadNum) + "_B" + ioname;

			HWEngine->OnOff[m_IOName] = ioOn;

			HWEngine->OnOff["LAMP_ON"] = ioOff;

			m_NowBIT = 0;

			JData->SetTimeOut(PID.OutTime);

			JData->Inc();
		}
		break;

		case 1 :
		{
			JData->Inc();
		}
		break;

		case 2 :
		{
			if( JData->CheckTimeOut() == true )
			{
				JData->Seq = 100;
				break;
			}
			if( BLCOMM[m_HeadNum-1]->Get_Value("MODE") == "AUTO_MODE" )
//          if( BLCOMM[m_HeadNum-1]->Get_Value("MODE") == "SENSOR_MODE" )
			{
				JData->Inc();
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

			BLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);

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

			if( BLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "0" )
			{
				JData->Inc();
			}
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

			m_RunSensor = m_RunSensor;
			BLCOMM[m_HeadNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
			BLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", FormatFloat("0", m_RunSensor), pHigh);

			TimeStamp_Mea = GetCurrentTime();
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
			if( GetCurrentTime() - TimeStamp_Mea > 2000 )
			{
				if( BLCOMM[m_HeadNum-1]->Get_Value("BIT") != IntToStr(m_NowBIT) )
				{
					JData->Seq--;
					break;
				}
			if( BLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "1" )
			{
				m_Safty_Chk = true;
				JData->Inc();
			}
			}

		}
		break;

		case 7 :
		{
			// Sequence¸¦ ³¡³»Áö ¾Ê°í Safty »óÅÂ °¨½ÃÇÏ±â À§ÇØ¼­.
			if( BLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "0" )
			{
				if( JData->CheckTimeOut() == true )
				{
					JData->Seq = 100;
					break;
				}

				m_Safty_Chk = false;
			}
			else if( BLCOMM[m_HeadNum-1]->Get_Value("SAFTY_BIT") == "1" )
			{
				m_Safty_Chk = true;
			}
		}
		break;

		case 99 :
		{
			BLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);

			HWEngine->OnOff[m_IOName] = ioOff;

			RUN_MODE = RUN_NONE;

			JData->Alarm("4003");
		}
		break;

		case 100 :
		{
			BLCOMM[m_HeadNum-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
			HWEngine->OnOff[m_IOName] = ioOff;

			RUN_MODE = RUN_NONE;
			JData->Alarm("4001");
		}
		break;
	}
}
//---------------------------------------------------------------------------

double TclsBLSeq::Get_StepENG()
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

void TclsBLSeq::Get_Power(String TYPE)
{
	double NowPV;

	if( TYPE == "BIT" )
	{
		if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
		{
    		NowPV = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0),StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
    	}
    	else
    	{
    		NowPV = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
    	}

		if( StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) <= PID.MaxSensorRange
			&& NowPV < PID.EndENG + PID.MaxSafeENGRange )
		{
			NOW_STEP = STEP_UP;
		}
		else
		{
			NOW_STEP = STEP_DOWN;
		}
	}
	else if( TYPE == "MAP_CAL" )
	{
		NOW_STEP = STEP_UP;
	}
	else if( TYPE == "CAL" )
	{
		if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
		{
			NowPV = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0),StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
		}
		else
		{
			NowPV = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
		}

		if( NowPV < m_NowENG )
		{
			NOW_STEP = STEP_UP;
		}
		else
		{
			NOW_STEP = STEP_DOWN;
		}
	}
	else if( TYPE == "POINT_CAL" )
	{
		NowPV = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0),StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));

		if( NowPV < m_NowENG )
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
		PowerCount = 0;
		m_StepPower = m_StepPower / 4;
	}

	if( PREV_STEP == NOW_STEP )
	{
		PowerCount++;

		if( PowerCount > 3 )
		{
			PowerCount = 0;
			m_StepPower = m_StepPower * 2;
        }
    }

	if( m_StepPower < PID.MinStepPower )
	{
		m_StepPower = PID.MinStepPower;
	}

	if( m_StepPower > PID.MaxStepPower )
	{
		m_StepPower = PID.MaxStepPower;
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

void TclsBLSeq::SaveBitRangeData(String Type)
{
	String tmpStr = "";
	String sFileName = "BL_PID.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\BL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	String tmpSection = "";
	if( Type == "DEF_CAL" )
	{
		tmpSection = "CAL_PID";
		for( int i = 0; i < 4; i ++ )
    	{
    		tmpStr = "TurningPoint_BIT_" + IntToStr(i);
    		IniFile->WriteFloat(tmpSection, tmpStr, PID.TurningPoint_ENG[i]);
    	}
	}
}
//---------------------------------------------------------------------------

void TclsBLSeq::ReadInfo()
{
	String tmpStr = "";
	String sFileName = "BL_PID.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\BL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	PID.SafeRange   = IniFile->ReadFloat ("CAL_PID", "SafeRange"  , 0  );
	PID.SafeTime    = IniFile->ReadFloat ("CAL_PID", "SafeTime"   , 0  );
	PID.PowerDelay  = IniFile->ReadFloat ("CAL_PID", "PowerDelay" , 0  );
	PID.OutTime	    = IniFile->ReadFloat ("CAL_PID", "OutTime"    , 0  );

	PID.Unit      = IniFile->ReadFloat ("CAL_PID", "Unit"      , 0  );
	PID.StepENG   = IniFile->ReadFloat ("CAL_PID", "StepENG"   , 0  );
	PID.StartENG  = IniFile->ReadFloat ("CAL_PID", "StartENG"  , 0  );
	PID.EndENG    = IniFile->ReadFloat ("CAL_PID", "EndENG"    , 0  );

	PID.MinSafeENGRange = IniFile->ReadFloat ("CAL_PID", "MinSafeENGRange" , 0 );
	PID.MaxSafeENGRange = IniFile->ReadFloat ("CAL_PID", "MaxSafeENGRange" , 0 );

	PID.MinSensorRnage  = IniFile->ReadFloat ("CAL_PID", "MinSensorRange"  , 0 );
	PID.MaxSensorRange  = IniFile->ReadFloat ("CAL_PID", "MaxSensorRange"  , 0 );

	PID.HeadSensorOffset_1 = IniFile->ReadFloat ("CAL_PID", "HeadSensorOffset_1"  , 0 );
	PID.HeadSensorOffset_1_Small = IniFile->ReadFloat ("CAL_PID", "HeadSensorOffset_1_Small"  , 0 );
	PID.HeadSensorOffset_2 = IniFile->ReadFloat ("CAL_PID", "HeadSensorOffset_2"  , 0 );
	PID.HeadSensorOffset_2_Small = IniFile->ReadFloat ("CAL_PID", "HeadSensorOffset_2_Small"  , 0 );

	PID.T10HeadSensorOffset_1 = IniFile->ReadFloat ("CAL_PID", "T10HeadSensorOffset_1"  , 0 );
	PID.T10HeadSensorOffset_2 = IniFile->ReadFloat ("CAL_PID", "T10HeadSensorOffset_2"  , 0 );

	PID.StartPower = IniFile->ReadInteger("CAL_PID", "StartPower" , 0 );
	PID.EndPower   = IniFile->ReadInteger("CAL_PID", "EndPower" , 0 );
	PID.StepPower  = IniFile->ReadInteger("CAL_PID", "StepPower"  , 0 );
	PID.MinStepPower  = IniFile->ReadInteger("CAL_PID", "MinStepPower"  , 0 );
	PID.MaxStepPower  = IniFile->ReadInteger("CAL_PID", "MaxStepPower"  , 0 );

	PID.PowerLevel = IniFile->ReadInteger("CAL_PID", "PowerLevel"  , 0 );
	PID.SafeCount  = IniFile->ReadInteger("CAL_PID", "SafeCount"  , 0 );


	for( int i = 0; i < 4; i ++ )
	{
		tmpStr = "TurningPoint_BIT_" + IntToStr(i);
		PID.TurningPoint_ENG[i] = IniFile->ReadFloat("CAL_PID", tmpStr, 0 );
	}

//  for( int i = 0; i < 4; i ++ )
//	{
//		tmpStr = "TurningPoint_BIT_" + IntToStr(i);
//		PID.TurningPoint_ENG[i] = IniFile->ReadFloat("MAP_PID", tmpStr, 0 );
//	}
}
//---------------------------------------------------------------------------

void TclsBLSeq::Add_Data(S_BL_Data* tmpData)
{
	BL_DataList->Add((void*)tmpData);
}
//---------------------------------------------------------------------------

S_BL_Data*  TclsBLSeq::Get_Data(int Index)
{
	S_BL_Data* tmpData;

	tmpData = (S_BL_Data*)BL_DataList->Items[Index];

	return tmpData;
}
//---------------------------------------------------------------------------

void TclsBLSeq::Init_Data()
{
	S_BL_Data* tmpData;

	for( int i = 0; i < BL_DataList->Count; i++ )
	{
		tmpData = (S_BL_Data*)BL_DataList->Items[i];
		delete tmpData;
	}
	BL_DataList->Clear();
}
//---------------------------------------------------------------------------

void TclsBLSeq::BLCalDataInit()
{
	while(  BLCalDataList->Count )
	{
		delete (S_BLCAL_DATA*)BLCalDataList->Items[0];
		BLCalDataList->Delete(0);
	}

	 BLCalDataList->Clear();
}
//---------------------------------------------------------------------------

void TclsBLSeq::File_Save()
{
	String sFileName = "BL_DEFAULT_CAL_DATA.csv";
	String sData="";
	String sENGData[3] = {"",};

	TStringList* stList = new TStringList();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\";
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
		sENGData[2] = FormatFloat("0", tmpData->Sensor);

		String tmp2 = sENGData[0] + "," + sENGData[1] + "," + sENGData[2] + ",";
    	stList->Add(tmp2);
	}

	stList->SaveToFile(Path);

	// List clear
	// Kevin Fix 2015.01.05 : B/L Calibration memory leak fix
	Init_Data();

	delete stList;
}
//--------------------------------------------------------------------------

void TclsBLSeq::PointCal_Save()
{
	String sFileName = BL_CALDATA->recipename + ".csv";
	String sData="";
	String sENGData[7] = {"",};

	TStringList* stList = new TStringList();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		stList->SaveToFile(Path);
	}
	else DeleteFile(Path);

	String tmp = "HEAD ID, IO NAME, ENERGY, GROUP NAME, PAD NAME, BIT, SENSOR,";
	stList->Add(tmp);

	for( int i = 0; i < BL_DataList->Count; i++ )
	{
		S_BL_Data* tmpData;
		tmpData = Get_Data(i);

		sENGData[0] = IntToStr(tmpData->HeadID);
		sENGData[1] = tmpData->IOName;
		sENGData[2] = tmpData->Energy;
		sENGData[3] = tmpData->GroupName;
		sENGData[4] = tmpData->PadName;
		sENGData[5]	= IntToStr(tmpData->Bit);
		sENGData[6] = FormatFloat("0", tmpData->Sensor);

		String tmp2 = sENGData[0] + "," + sENGData[1] + "," + sENGData[2] + "," + sENGData[3] + "," + sENGData[4] + "," + sENGData[5] + "," + sENGData[6] + ",";
		stList->Add(tmp2);
	}

	stList->SaveToFile(Path);

    // List clear
	BL_DataList->Clear();

	delete stList;
}
//---------------------------------------------------------------------------

void TclsBLSeq::MeaVeriDataSave(int io)
{
	String sFileName = "MeaVeriCheck_" + FormatDateTime("YYMMDD_HHNNSS", Now()) + ".csv";
	String sData = "";

	TStringList* stList = new TStringList();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		stList->SaveToFile(Path);
	}
	else DeleteFile(Path);

	String tmpStr = "";

	for( int j = 0; j < 7; j++ )
	{
		tmpStr = "";
		switch( j )
		{
			case 0 : tmpStr = "BL No,"; break;
			case 1 : tmpStr = "NIT,"; break;
			case 2 : tmpStr = "MEA,"; break;
			case 3 : tmpStr = "Sensor,"; break;
			case 4 : tmpStr = "Power,"; break;
			case 5 : tmpStr = "Bit,"; break;
			case 6 : tmpStr = "StableTime,"; break;
		}

		for( int i = 0; i < MeaVerichkData->Count; i++ )
		{

			S_MEA_VERICHK_DATA* tmpData;
			tmpData = (S_MEA_VERICHK_DATA*)MeaVerichkData->Items[i];
			String tmpStr2 = "";

			switch( j )
			{
				case 0 : tmpStr2 = tmpData->BLNo             + ","; break;
				case 1 : tmpStr2 = IntToStr(tmpData->Nit)    + ","; break;
				case 2 : tmpStr2 = IntToStr(tmpData->Mea)    + ","; break;
				case 3 : tmpStr2 = IntToStr(tmpData->Sensor) + ","; break;
				case 4 : tmpStr2 = IntToStr(tmpData->Power)  + ","; break;
				case 5 : tmpStr2 = IntToStr(tmpData->Bit)    + ","; break;
				case 6 : tmpStr2 = tmpData->StableTime       + ","; break;
			}

			tmpStr += tmpStr2;
		}
		stList->Add(tmpStr);
	}

	stList->SaveToFile(Path);
	delete stList;
}
//---------------------------------------------------------------------------

bool TclsBLSeq::Get_MID_ENGData(double SetENG)
{
	String sFileName = "BL_DEFAULT_CAL_DATA.csv";
	TStringList* stList = new TStringList();

	S_BL_Data* tmp1 = new S_BL_Data;
	S_BL_Data* tmp2 = new S_BL_Data;

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\" + sFileName;

	double Reverse_Gradient_Sensor = 0;

	//------------ ÄÞ¸¶(,)·Î ¿¬°áµÇ¾î ÀÖ´Â ¹®ÀåÀ» ºÐ¸® -----------------
	TStringList *tmpData = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;

	tmpSeparators << ',';
	//------------------------------------------------------------------

	if( FileExists(Path) == false )
	{
		LogEqp->AddLog(sFileName + " file not found");
		delete tmp1;
		delete tmp2;
		delete stList;
		delete tmpData;
		return false;
	}

	stList->LoadFromFile(Path);

	for( int i = 1; i < stList->Count; i++ )   // SetENG¿Í °¡Àå °¡±î¿î  Å«°ª ±¸ÇÔ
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

			i = stList->Count; // for¹® Á¾·á Á¶°Ç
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

	for( int i = stList->Count-1; i > 0; i-- ) // SetENG¿Í °¡Àå °¡±î¿î  ÀÛÀº °ª ±¸ÇÔ
	{
		tmpData->Clear();
		stList->Strings[i] = Trim(stList->Strings[i]);
		ExtractStrings(tmpSeparators, tmpWhiteSpace, stList->Strings[i].c_str(), tmpData);

		if( StrToFloatDef(tmpData->Strings[0],0) < SetENG )
		{
			tmp2->Energy = StrToFloatDef(tmpData->Strings[0],0);
			tmp2->Sensor = StrToFloatDef(tmpData->Strings[2],0);

			i = 0; // for¹® Á¾·á Á¶°Ç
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
	// Áß°£°ª ±¸ÇÔ
	Reverse_Gradient_Sensor = ( tmp2->Sensor - tmp1->Sensor ) / ( tmp2->Energy - tmp1->Energy );

	m_RunSensor = ( Reverse_Gradient_Sensor * ( SetENG - tmp1->Energy ) ) + tmp1->Sensor;

	delete tmp1;
	delete tmp2;
	delete stList;
	delete tmpData;
	return true;

	/*
	' ******************** Á÷¼±ÀÇ ¹æÁ¤½Ä ********************
	' µÎÁ¡À» ¾Ë°í ÀÓÀÇÀÇ ÇÑÁ¡À» ±¸ÇÑ´Ù.
	' Y = mX + n ÀÇ ÀÏÂ÷ ¹æÁ¤½Ä À¸·ÎºÎÅÍ À¯µµµÇ¾î
	'
	'           Y2 - Y1
	' Y - Y1 = --------- ( X - X1 ) ÀÌ¹Ç·Î
	'           X2 - X1
	'
	'±¸ÇÏ°íÀÚ ÇÏ´Â Y °ªÀº
	'
	'
	'     (  Y2 - Y1             )
	' Y = ( --------- ( X - X1 ) ) + Y1     ÀÌ´Ù.
	'     (  X2 - X1             )
	'
	' Y = ±¸ÇÏ°íÀÚÇÏ´Â Sensor °ª
	' X = µµ´ÞÇÏ·Á´Â Value(SetENG)( ÈÖµµ°ªµî ex. 1000 nit)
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

void TclsBLSeq::VeriChkInit()
{
	while( MeaVerichkData->Count )
	{
		S_MEA_VERICHK_DATA* tmp = (S_MEA_VERICHK_DATA*)MeaVerichkData->Items[0];
		delete tmp;

		MeaVerichkData->Delete(0);
	}
	MeaVerichkData->Clear();
}
//---------------------------------------------------------------------------

double TclsBLSeq::ConvertRealENG(double ENG)
{
	int    MUL = 1;
	int    Count = 0;

	if( (int)ENG < 100 )
	{
		while( (int)ENG < 100 )
		{
			ENG *= (MUL*10);
			Count++;
		}

		while( Count > 0 )
		{
			Count--;
			MUL = MUL * 10;
		}
		ENG = ENG / MUL;
		ENG = RoundTo(ENG,-1);
		return ENG;
	}
	else if( (int)ENG < 1000 )
	{
		while( (int)ENG < 1000 )
		{
			ENG *= (MUL*10);
			Count++;
		}

		while( Count > 0 )
		{
			Count--;
			MUL = MUL * 10;
		}
		ENG = ENG / MUL;
		ENG = RoundTo(ENG,0);
		return ENG;
	}
	else if( (int)ENG < 10000 )
	{
		while( (int)ENG < 10000 )
		{
			ENG *= (MUL*10);
			Count++;
		}

		while( Count > 0 )
		{
			Count--;
			MUL = MUL * 10;
		}
		ENG = ENG / MUL;
		ENG = RoundTo(ENG,1);
		return ENG;
	}
	else if( (int)ENG < 100000 )
	{
		while( (int)ENG < 100000 )
		{
			ENG *= (MUL*10);
			Count++;
		}

		while( Count > 0 )
		{
			Count--;
			MUL = MUL * 10;
		}
		ENG = ENG / MUL;
		ENG = RoundTo(ENG,1);
		return ENG;
	}
	else
	{
		while( (int)ENG < 1000000 )
		{
			ENG *= (MUL*10);
			Count++;
		}

		while( Count > 0 )
		{
			Count--;
			MUL = MUL * 10;
		}
		ENG = ENG / MUL;
		ENG = RoundTo(ENG,2);
		return ENG;
	}

//	return ENG;
}
//---------------------------------------------------------------------------

double TclsBLSeq::Get_Real_ENG()
{
	BLCR->Enter();

	String sFileName = "BL_DEFAULT_CAL_DATA.csv";
	std::auto_ptr <TStringList > stList(new TStringList);

	std::auto_ptr <S_BL_Data > tmp1(new S_BL_Data);
	std::auto_ptr <S_BL_Data > tmp2(new S_BL_Data);

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\" + sFileName;

	double Run_ENG = 0;
	double Reverse_Gradient_ENG = 0;

	int count = 0;

	//------------ ÄÞ¸¶(,)·Î ¿¬°áµÇ¾î ÀÖ´Â ¹®ÀåÀ» ºÐ¸® -----------------
	std::auto_ptr <TStringList > tmpData(new TStringList);
	tmpData->StrictDelimiter = true;
	tmpData->Delimiter = ',';
	//------------------------------------------------------------------

	if( FileExists(Path) == false )
	{
		LogEqp->AddLog(sFileName + " file not found");
		return false;
	}

	stList->LoadFromFile(Path);

	bool find = false;

	for( int i = 1; i < stList->Count; i++ )   // SetENG¿Í °¡Àå °¡±î¿î  Å«°ª ±¸ÇÔ
	{
		tmpData->Clear();
		tmpData->DelimitedText = stList->Strings[i];

		if( StrToFloatDef(tmpData->Strings[1],0) == m_NowBIT )
		{
			count++;

			if( count == 1 )
			{
				tmp1->Energy = StrToFloatDef(tmpData->Strings[0],0);
				tmp1->Bit = StrToFloatDef(tmpData->Strings[1],0);
				tmp1->Sensor = StrToFloatDef(tmpData->Strings[2],0);
			}
			else if( count == 2 )
			{
				tmp2->Energy = StrToFloatDef(tmpData->Strings[0],0);
				tmp2->Bit = StrToFloatDef(tmpData->Strings[1],0);
				tmp2->Sensor = StrToFloatDef(tmpData->Strings[2],0);
				find = true;
			}
		}
	}

	if( find == false )
	{
		return NULL;
	}

	double tmpSensor = ( tmp2->Sensor - tmp1->Sensor );
	double tmpEnergy = ( tmp2->Energy - tmp1->Energy );

//	if( tmpSensor == 0 ) return NULL;
//	if( tmpEnergy == 0 ) return NULL;

	Reverse_Gradient_ENG = tmpEnergy / tmpSensor;

	Run_ENG              = ( Reverse_Gradient_ENG * ( StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) - tmp1->Sensor ) ) + tmp1->Energy;

	Run_ENG = fabs(ConvertRealENG(Run_ENG));

	BLCR->Leave();
	return Run_ENG;
}
//---------------------------------------------------------------------------

// Kevin Add 2014.08.09 : Head Sensor Map data ¸ÅÄª ¹æ½Ä º¯°æÀ¸·Î ÀÎÇØ ÇÁ·Î±×·¥ º¯°æ
double TclsBLSeq::Get_RealMapData(double Sensor, int Bit)
{
	try
	{
		float Reverse_Gradient_ENG = 0;
		double Run_ENG = 0;
		bool Find1 = false;
		bool Find2 = false;

		S_BL_Data* tmp;
		S_BL_Data* tmp1 = new S_BL_Data;
		S_BL_Data* tmp2 = new S_BL_Data;

		tmp1->Bit = 0;
		tmp1->Energy = 0;
		tmp1->Sensor = 0;

		tmp2->Bit = 0;
		tmp2->Energy = 0;
		tmp2->Sensor = 0;

		float nxs,nxe,nys,nye;
		float offsetLX = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_L"    ),0);
		float offsetLY = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_L"    ),0);

		float offsetRX = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"    ),0);
		float offsetRY = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"    ),0);

		TList* tmpMapList = NULL;
		float HeadSensorOffset = 0;

		if( SELECT_MEA == 2 )
		{
			tmpMapList = MapDataList_1;
			HeadSensorOffset = PID.HeadSensorOffset_1;
			// Kevin add 2015.12.22 : to compensate B/L Head Sensor for light color difference(CSOT T3)
			//***************************
			for( int iSD = 0; iSD < MAX_SDPOS; iSD++ )
			{
				rot(&nxs,&nys, s_StageNavi.SD_Pos[iSD].posx - offsetLX - s_StageNavi.SD_Pos[iSD].sizex/2, s_StageNavi.SD_Pos[iSD].posy - offsetLY - s_StageNavi.SD_Pos[iSD].sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);
				rot(&nxe,&nye, s_StageNavi.SD_Pos[iSD].posx - offsetLX + s_StageNavi.SD_Pos[iSD].sizex/2, s_StageNavi.SD_Pos[iSD].posy - offsetLY + s_StageNavi.SD_Pos[iSD].sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);

				if( nxs > nxe ) swap(nxs, nxe);
				if( nys > nye ) swap(nys, nye);

				if( s_StageNavi.Linear[RL_HEAD].x > nxs && s_StageNavi.Linear[RL_HEAD].x < nxe &&
					s_StageNavi.Linear[RL_HEAD].y > nys && s_StageNavi.Linear[RL_HEAD].y < nye )

				{
					String sName = "BL_" + IntToStr(iSD+1);
					int SizeX = StrToIntDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",sName, "SizeX"),0);
					int SizeY = StrToIntDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",sName, "SizeY"),0);

					if( SizeX == 50000 && SizeY == 50000 )
					{
						HeadSensorOffset = PID.HeadSensorOffset_1_Small;
					}
					break;
				}
			}
			//***************************
		}
		else if( SELECT_MEA == 1 )
		{
			tmpMapList = MapDataList_2;
			HeadSensorOffset = PID.HeadSensorOffset_2;
			// Kevin add 2015.12.22 : to compensate B/L Head Sensor for light color difference(CSOT T3)
			//***************************
			for( int iSD = 0; iSD < MAX_SDPOS; iSD++ )
			{
				rot(&nxs,&nys, s_StageNavi.SD_Pos[iSD].posx - offsetRX - s_StageNavi.SD_Pos[iSD].sizex/2, s_StageNavi.SD_Pos[iSD].posy - offsetRY - s_StageNavi.SD_Pos[iSD].sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);
				rot(&nxe,&nye, s_StageNavi.SD_Pos[iSD].posx - offsetRX + s_StageNavi.SD_Pos[iSD].sizex/2, s_StageNavi.SD_Pos[iSD].posy - offsetRY + s_StageNavi.SD_Pos[iSD].sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);

				if( nxs > nxe ) swap(nxs, nxe);
				if( nys > nye ) swap(nys, nye);

//				if( s_StageNavi.Linear[RR_HEAD].x > nxs && s_StageNavi.Linear[RR_HEAD].x < nxe &&
//					s_StageNavi.Linear[RR_HEAD].y > nys && s_StageNavi.Linear[RR_HEAD].y < nye )
				if( s_StageNavi.Linear[FR_HEAD].x > nxs && s_StageNavi.Linear[FR_HEAD].x < nxe &&
					s_StageNavi.Linear[FR_HEAD].y > nys && s_StageNavi.Linear[FR_HEAD].y < nye )

				{
					String sName = "BL_" + IntToStr(iSD+1);
					int SizeX = StrToIntDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",sName, "SizeX"),0);
					int SizeY = StrToIntDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",sName, "SizeY"),0);

					if( SizeX == 50000 && SizeY == 50000 )
					{
						HeadSensorOffset = PID.HeadSensorOffset_2_Small;
					}
					break;
				}
			}
			//***************************
		}

//		String sName = "BL_" + IO_NAME;
//		int SizeX = StrToIntDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",sName, "SizeX"),0);
//		int SizeY = StrToIntDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",sName, "SizeY"),0);

		for( int i = 0; i < tmpMapList->Count; i++ )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î ÀÛÀº°ª ±¸ÇÔ
		{
			tmp = (S_BL_Data*) tmpMapList->Items[i];
//			if( Bit == 0 && Sensor < tmp->Sensor )
			if( i == 0 && Bit == 0 && Sensor < tmp->Sensor )
			{
				delete tmp1;
				delete tmp2;
				return 0;
			}

			if( tmp->Bit == Bit && tmp->Sensor > Sensor )
			{
				Find1 = true;
				tmp1->Energy = tmp->Energy * HeadSensorOffset;
				tmp1->Bit    = tmp->Bit;
				tmp1->Sensor = tmp->Sensor;
				i = tmpMapList->Count;
			}
		}

		for( int i = tmpMapList->Count-1; i > 0; i-- )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î Å«°ª ±¸ÇÔ
		{
			tmp = (S_BL_Data*) tmpMapList->Items[i];
			if( tmp->Bit == Bit && tmp->Sensor < Sensor )
			{
				Find2 = true;
				tmp2->Energy = tmp->Energy * HeadSensorOffset;
				tmp2->Bit    = tmp->Bit;
				tmp2->Sensor = tmp->Sensor;
				i = 0;
			}
		}

		// Kevin add 2015.02.06 : to cover Empty MapData for B/L
		if( Find1 == false )
		{
			int Count = 0;
			for( int i = tmpMapList->Count-1; i > 0; i-- )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î ÀÛÀº°ª ±¸ÇÔ
			{
				tmp = (S_BL_Data*) tmpMapList->Items[i];

    			if( tmp->Bit == Bit && tmp->Sensor < Sensor )
				{
					Count++;
					if( Count == 2 )
					{
						tmp1->Energy = tmp->Energy * HeadSensorOffset;
						tmp1->Bit    = tmp->Bit;
						tmp1->Sensor = tmp->Sensor;
						i = 0;
					}
				}
			}
		}
		if( Find2 == false )
		{
			int Count = 0;
			for( int i = 0; i < tmpMapList->Count; i++ )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î ÀÛÀº°ª ±¸ÇÔ
			{
				tmp = (S_BL_Data*) tmpMapList->Items[i];
				if( i == 0 && Bit == 0 && Sensor < tmp->Sensor )
    			{
					delete tmp1;
    				delete tmp2;
					return 0;
    			}

    			if( tmp->Bit == Bit && tmp->Sensor > Sensor )
				{
					Count++;
					if( Count == 2 )
					{
						tmp2->Energy = tmp->Energy * HeadSensorOffset;
						tmp2->Bit    = tmp->Bit;
						tmp2->Sensor = tmp->Sensor;
						i = tmpMapList->Count;
					}
				}
			}
        }
		if( tmp2->Energy <= 50 || tmp1->Energy <= 50 )
		{
			delete tmp1;
			delete tmp2;
	    	return 0;
		}

	    Reverse_Gradient_ENG = ( tmp2->Energy - tmp1->Energy ) / ( tmp2->Sensor - tmp1->Sensor );

		Run_ENG              = ( Reverse_Gradient_ENG * ( StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0) - tmp1->Sensor ) ) + tmp1->Energy;

		delete tmp1;
		delete tmp2;
		Run_ENG = fabs(ConvertRealENG(Run_ENG));
		return Run_ENG;
	}
	catch(...)
	{
        return 0;
    }
}
//---------------------------------------------------------------------------

// Kevin Add 2014.08.09 : Head Sensor Map data ¸ÅÄª ¹æ½Ä º¯°æÀ¸·Î ÀÎÇØ ÇÁ·Î±×·¥ º¯°æ
bool TclsBLSeq::Get_TargetMapData(double SetENG)
{
	S_BL_Data* tmp;
	S_BL_Data* tmp1 = new S_BL_Data;
	S_BL_Data* tmp2 = new S_BL_Data;

	double Reverse_Gradient_Sensor = 0;

	TList* tmpMapList = NULL;
	float HeadSensorOffset = 0;
	if( SELECT_MEA == 1 ) 
	{
		tmpMapList = MapDataList_1;
		HeadSensorOffset = PID.HeadSensorOffset_1;
	}
	else if( SELECT_MEA == 2 ) 
	{
		tmpMapList = MapDataList_2;
		HeadSensorOffset = PID.HeadSensorOffset_2;
	}

	for( int i = 0; i < tmpMapList->Count; i++ )   // SetENG¿Í °¡Àå °¡±î¿î  Å«°ª ±¸ÇÔ
	{
		tmp = (S_BL_Data*) tmpMapList->Items[i];

		if( tmp->Energy == SetENG )
		{
			m_RunSensor = tmp->Sensor;
			delete tmp1;
			delete tmp2;
			return true;
		}
		else if( tmp->Energy > SetENG )
		{
			tmp1->Energy = tmp->Energy * HeadSensorOffset;
			tmp1->Sensor = tmp->Sensor;

			i = tmpMapList->Count; // for¹® Á¾·á Á¶°Ç
		}
		else if( i == tmpMapList->Count && tmp->Energy < SetENG )
		{
			delete tmp1;
			delete tmp2;
			return false;
		}
	}

	for( int i = tmpMapList->Count-1; i > 0; i-- ) // SetENG¿Í °¡Àå °¡±î¿î  ÀÛÀº °ª ±¸ÇÔ
	{
		tmp = (S_BL_Data*) tmpMapList->Items[i];

		if( tmp->Energy < SetENG )
		{
			tmp2->Energy = tmp->Energy * HeadSensorOffset;
			tmp2->Sensor = tmp->Sensor;

			i = 0; // for¹® Á¾·á Á¶°Ç
		}
		else if( i == 0 && tmp->Energy > SetENG )
		{
			delete tmp1;
			delete tmp2;
			return false;
		}
	}
	// Áß°£°ª ±¸ÇÔ
	try
	{
	    Reverse_Gradient_Sensor = ( tmp2->Sensor - tmp1->Sensor ) / ( tmp2->Energy - tmp1->Energy );

		m_RunSensor = ( Reverse_Gradient_Sensor * ( SetENG - tmp1->Energy ) ) + tmp1->Sensor;
	}
	catch(...)
	{

    }

	delete tmp1;
	delete tmp2;
	return true;
}
//---------------------------------------------------------------------------

void TclsBLSeq::MapDataInit()
{
	S_BL_Data* tmpData;
	for( int i = 0; i < MapDataList_1->Count; i++ )
	{
		tmpData = (S_BL_Data*) MapDataList_1->Items[i];
		delete tmpData;
	}
	MapDataList_1->Clear();

	for( int i = 0; i < MapDataList_2->Count; i++ )
	{
		tmpData = (S_BL_Data*) MapDataList_2->Items[i];
		delete tmpData;
	}
	MapDataList_2->Clear();
}
//---------------------------------------------------------------------------

bool TclsBLSeq::MapDataLoad()
{
	MapDataInit();

	String sFileName = "MapData_1.csv";
	TStringList* stList = new TStringList();
	TStringList* SubList = new TStringList();
	SubList->StrictDelimiter = true;
	SubList->Delimiter = ',';

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		delete stList;
		delete SubList;
		return false;
	}

	stList->LoadFromFile(Path);

	for( int i = 1; i < stList->Count; i++ )
	{
		SubList->DelimitedText = stList->Strings[i];

		S_BL_Data* tmpData = new S_BL_Data;

		tmpData->Energy = StrToFloat(SubList->Strings[0]);
		tmpData->Sensor = StrToFloat(SubList->Strings[1]);
		tmpData->Bit    = StrToInt(SubList->Strings[2]);

		MapDataList_1->Add((void*)tmpData);
	}

	stList->Clear();
	SubList->Clear();

	sFileName = "MapData_2.csv";
	Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		delete stList;
		delete SubList;
		return false;
	}

	stList->LoadFromFile(Path);

	for( int i = 1; i < stList->Count; i++ )
	{
		SubList->DelimitedText = stList->Strings[i];

		S_BL_Data* tmpData = new S_BL_Data;

		tmpData->Energy = StrToFloat(SubList->Strings[0]);
		tmpData->Sensor = StrToFloat(SubList->Strings[1]);
		tmpData->Bit    = StrToInt(SubList->Strings[2]);

		MapDataList_2->Add((void*)tmpData);
	}
	
	delete stList;   	
	delete SubList;
	return true;
}
//---------------------------------------------------------------------------

void TclsBLSeq::MapDataSave()
{
	String sFileName = "MapData_" + IntToStr(SELECT_MEA) + ".csv";
	String sData="";
	String sENGData[3] = {"",};

	TStringList* stList = new TStringList();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		stList->SaveToFile(Path);
	}
	else DeleteFile(Path);

	String tmp = "ENERGY, SENSOR, BIT,";
	stList->Add(tmp);

	for( int i = 0; i < BL_DataList->Count; i++ )
	{
		S_BL_Data* tmpData;
		tmpData = Get_Data(i);

		sENGData[0] = tmpData->Energy;
		sENGData[1] = FormatFloat("0", tmpData->Sensor);
		sENGData[2]	= IntToStr(tmpData->Bit);

		String tmp2 = sENGData[0] + "," + sENGData[1] + "," + sENGData[2] + ",";
    	stList->Add(tmp2);
	}

	stList->SaveToFile(Path);

    // List clear
	// Kevin Fix 2015.01.05 : B/L Calibration memory leak fix
	Init_Data();

	MapDataLoad();

	delete stList;
}
//---------------------------------------------------------------------------

String TclsBLSeq::Get_ProcessState()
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

void __fastcall TclsBLSeq::Make_MapData(_JobData* JData)
{
	String tmpJobName = "";
	String tmpLog = "";
	String ioname = "";

	double tmpSafeRange, tmpNowPV;

	float Speed, zpos;

	// Kevin 2013.04.08 : Calibration½Ã Åë½Å ¼Óµµ¸¦ ¸ÂÃß±â À§ÇØ¼­ Ãß°¡.
	// GLRÀÇ °æ¿ì ¿©·¯°³ÀÇ Back Light¿¡¼­ µ¿½Ã¿¡ Read Command°¡ ³ª°¡±â¶§¹®¿¡ Åë½ÅÀÌ ´À¸®¹Ç·Î
	// ÀÌ¸¦ Á¤Áö ½ÃÄÑ³õ°í, CalibrationÇÒ Back Light Command¸¸ ³ª°¡µµ·Ï ¼öÁ¤
	if( COMPORT->MSG_COUNT[BLCOMM[m_HeadNum-1]->CTRL->PortName] == 0 )
	{
		BLCOMM[m_HeadNum-1]->AlwaysCommand();

		if( BL_MEACOMM[SELECT_MEA-1]->CTRL->Name == "YLC101" )
		{
			BL_MEACOMM[SELECT_MEA-1]->AlwaysCommand();
		}
	}

	switch( JData->Seq )
	{
		case 0 :
			LogEqp->AddLog("[B/L] Map Data Calibration... start");

			// Kevin Fix 2015.01.05 : B/L Calibration memory leak fix
        	Init_Data();

			ReadInfo();

			BLSeq->NOW_ENG = 0;

			RUN_MODE   = RUN_CAL;

			NOW_STEP  = STEP_NONE;
			PREV_STEP = STEP_NONE;

			JobDataList->Stop("ALWAYS_COMM_LIGHT");

			BLCOMM[m_HeadNum-1]->COMM_USE = true;
			BL_MEACOMM[SELECT_MEA-1]->COMM_USE  = true;
			HWEngine->OnOff["LAMP_ON"] = ioOff;

			ioname = m_IOName;
			m_IOName = "";
			m_IOName = m_IOName + "H" + IntToStr(m_HeadNum) + "_B" + ioname;

			HWEngine->OnOff[m_IOName] = ioOn;

			m_NowBIT = 0;
			m_NowENG = 0;
			m_NowPower = PID.StartPower;

			JData->Inc();
		break;

		case 1 :
			JData->Inc();
		break;

		case 2 :
			JData->Inc();
		break;

		case 3 :
			BL_MEACOMM[SELECT_MEA-1]->Set_Value("SET_MODE", "2", pHigh);

			JobDataList->Start("ServoOff");
			JobDataList->Start("LiftDisable");
			JData->Inc();
		break;

		case 4 :
			if( JobDataList->GetState("ServoOff")     != jbsNone ) break;
			if( JobDataList->GetState("LiftDisable")     != jbsNone ) break;

			if( BL_MEACOMM[SELECT_MEA-1]->Get_Value("MODE") != "SENSOR_MODE" ) break;

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			zpos = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "ProbePosZ"),0);

			if( SELECT_MEA == 1 )
			{
				HWEngine->Speed["REAR_LEFT_PROBER"] = Speed;
				HWEngine->Move["REAR_LEFT_PROBER"] = zpos;
			}
			else if( SELECT_MEA == 2 )
			{
				HWEngine->Speed["REAR_RIGHT_PROBER"] = Speed;
				HWEngine->Move["REAR_RIGHT_PROBER"] = zpos;
            }


            LogEqp->AddLog("[BLCAL] Z Pos Move : " + FormatFloat("0.00",zpos));

			JData->Inc();
		break;

		case 5 :
			if( HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;
			JData->Inc();
		break;

		case 6 :
			JData->Inc();
		break;

		case 7 :
			m_NowENG    = PID.StartENG;
			m_NowBIT    = 0;
			m_NowPower  = PID.StartPower;
			JData->Inc();
		break;

		case 8 :
			m_StepPower = PID.StepPower;

			BLCOMM[m_HeadNum-1]->Set_Value("SET_BIT"  , IntToStr(m_NowBIT)  , pHigh);
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

			JData->SetTimeOut(PID.PowerDelay * 2);

			JData->Inc();
		break;

		case 9 :
		{
			if( !JData->CheckTimeOut() ) break;

			if( StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("BIT"),0) != m_NowBIT )
			{
				JData->Seq--;
				break;
			}
			if( StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) > PID.MaxSensorRange )
			{
				m_NowBIT++;
				JData->Seq--;
				break;
			}
			JData->Inc();
		}
		break;

		case 10 :
		{
			JData->SetTimeOut(PID.SafeTime);

			JData->Inc();
			SensorAvr->Clear();
			EnergyAvr->Clear();
		}
		break;

		case 11 :
		{
			tmpNowPV = REAL_ENG;

			SensorAvr->Add(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"));
			EnergyAvr->Add(FloatToStr(tmpNowPV));

			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 12 :
		{
			JData->Inc();
		}
		break;

		case 13 :
		{
			JData->Inc();
		}
		break;

		case 14 :
		{
			String sEnergy = FormatFloat("0.0",Get_EnergyAvr());
			LogEqp->AddLog("[B/L] Map Data ... calibration(" + sEnergy + ") - success");

			BL_Data         = new S_BL_Data;

			BL_Data->Bit    = StrToFloat(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"));
			BL_Data->Energy = StrToFloat(sEnergy);
			BL_Data->Sensor = Get_SersorAvr();

			// add to Data List
			Add_Data(BL_Data);

			JData->Inc();
        }
		break;

		case 15 :
		{
			tmpNowPV = Get_EnergyAvr();
			if( tmpNowPV < PID.EndENG )
			{
				Get_Power("MAP_CAL");
				JData->Seq = 8;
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
			MapDataSave();

			JData->Seq = 100;
		}
		break;

		case 100 :
		{
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);

			HWEngine->OnOff[m_IOName] = ioOff;

			RUN_MODE = RUN_NONE;

			// Kevin 2013.04.08 : Calibration½Ã Åë½Å ¼Óµµ¸¦ ¸ÂÃß±â À§ÇØ¼­ Ãß°¡.
			// GLRÀÇ °æ¿ì ¿©·¯°³ÀÇ Back Light¿¡¼­ µ¿½Ã¿¡ Read Command°¡ ³ª°¡±â¶§¹®¿¡ Åë½ÅÀÌ ´À¸®¹Ç·Î
			// ÀÌ¸¦ Á¤Áö ½ÃÄÑ³õ°í, CalibrationÇÒ Back Light Command¸¸ ³ª°¡µµ·Ï ¼öÁ¤
			JobDataList->Start("ALWAYS_COMM_LIGHT");

			LogEqp->AddLog("[B/L] Map Data ... calibration finished");
			JData->Stop();
		}
		break;
	}
}
//----------------------------------------------------------------------------

// Kevin Add 2014.08.09 : Head Sensor Map data ¸ÅÄª ¹æ½Ä º¯°æÀ¸·Î ÀÎÇØ ÇÁ·Î±×·¥ º¯°æ
void __fastcall TclsBLSeq::Point_Calibataion_SEQ(_JobData* JData)
{
	double tmpSafeRange = 0;
	double tmpNowPV     = 0;

	float Speed = 0.0;
	float zpos = 0.0;

	String Code = "";
	String ioname = "";
	String sProbeMotor = "";

	S_BLCAL_DATA* tmpCalData;

	if( COMPORT->MSG_COUNT[ BLCOMM[m_HeadNum-1]->CTRL->PortName ] == 0 )
	{
		BLCOMM[m_HeadNum-1]->AlwaysCommand();
		if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
		{
			BL_MEACOMM[SELECT_MEA-1]->AlwaysCommand();
		}
	}

	if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "D3298F" &&
		COMPORT->MSG_COUNT[BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName] == 0 )
	{
		BL_MEACOMM[SELECT_MEA-1]->AlwaysCommand();
	}

	switch( JData->Seq )
	{
		case 0 :
		{
        	LogEqp->AddLog("******* [uBLSeq]-[Point_Calibataion_SEQ] [START] ********");

			LogEqp->AddLog("[B/L] Calibration ... start");

			s_StageNavi.VISIBLE_BL_CAL_SENSOR = true;

			JobDataList->Start("FL_BLMEASTOP");
			JobDataList->Start("FR_BLMEASTOP");
			JobDataList->Start("RL_BLMEASTOP");
			JobDataList->Start("RR_BLMEASTOP");

			// Kevin Fix 2015.01.05 : B/L Calibration memory leak fix
			Init_Data();

			if( BLCalGrid )
			{
				adsBLCal = (TAdvStringGrid *) BLCalGrid;
			}
			else
			{
            	adsBLCal = NULL;
            }

            if( adsBLCal != NULL )
            {
				for(int i = 1 ; i <= BLCalDataList->Count; i++ )
			    {
			    	adsBLCal->RowColor[i] = clWindow;
				}
			}
			JData->Inc();
		}
		break;

		case 1 :
			if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				JData->Alarm("1003");
				LogEqp->AddLog("[CHECK] Auto Run Mode .. NG");
				break;
			}

			if (AutoLinear->CheckProbeCardContact(Code) == true)
			{
				JData->Alarm(Code);
				LogEqp->AddLog("[CHECK] Edge sensor check .. NG");
				break;
			}
			LogEqp->AddLog("[CHECK] Edge sensor check .. OK");

			if (AutoStage->CheckClampDown(Code) == false)
			{
				LogEqp->AddLog("[CHECK] Clamp down check .. NG");
    			JData->Alarm(Code);
    			break;
    		}
    		LogEqp->AddLog("[CHECK] Clamp down check .. OK");


			if (AutoStage->CheckLiftDown(Code) == false)
    		{
				JData->Alarm(Code);
    			LogEqp->AddLog("[CHECK] Lift pin down check .. NG");
    			break;
    		}

    		if (AutoStage->CheckTestingPos(Code) == false)
    		{
				JData->Alarm(Code);
    			LogEqp->AddLog("[CHECK] Stage work position check .. NG");
    			break;
    		}
    		LogEqp->AddLog("[CHECK] Stage work position check .. OK");

			//ÀÓ½Ã
//			HEEHO : TEST
//			if (AutoStage->CheckGlassNotExist() == false)
//    		{
//				JData->Alarm("2231");
//    			LogEqp->AddLog("[CHECK] Glass not exist check .. NG");
//				break;
//    		}
			LogEqp->AddLog("[CHECK] Glass exist check .. OK");
    		JData->Seq++;
		break;

		case 2 :
			m_NowBIT = 0;
			m_NowPower = PID.StartPower;
			m_CalIndex = 0;

			JobDataList->Stop("ALWAYS_COMM_LIGHT");

			JobDataList->Start("MachineLampOff");

			ReadInfo();
            LogEqp->AddLog("[B/L] - [Seq2] - PID_Para_Read");

			m_PreIOName = "";

			RUN_MODE   = RUN_CAL;
			NOW_STEP   = STEP_NONE;
			PREV_STEP  = STEP_NONE;
			BL_MEACOMM[SELECT_MEA-1]->COMM_USE  = true;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";

			JobDataList->Start("MoveLinearAll");
            LogEqp->AddLog("[B/L] - [Seq2] - Linear Motor Safety Position Move Start");

			JData->Inc();
		break;

		case 3 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				JData->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
            LogEqp->AddLog("[B/L] - [Seq3] - Linear Motor Safety Position Move Complete");

			if( m_CalIndex < BLCalDataList->Count )
			{
				JobDataList->Start("IonizerOff");
				JobDataList->Start("MachineLampOff");
				JobDataList->Start("IlluminatorOff");
				JobDataList->Start("FFUOff");

				tmpCalData = (S_BLCAL_DATA*)BLCalDataList->Items[m_CalIndex];

				JobDataList->Variable["MoveIndexMotor"]["NewPos"] = tmpCalData->Index;
				JobDataList->Start("MoveIndexMotor");
				LogEqp->AddLog("[B/L] - [Seq3] - Index Motor Position Move Start");

				JobDataList->Variable["MoveThetaMotor"]["NewPos"] = tmpCalData->Theta;
				JobDataList->Start("MoveThetaMotor");

				JData->Seq++;
				break;
			}
			else
			{
				JData->Seq = 100;
    		}
		break;

		case 4 :
			if (JobDataList->GetState("MoveIndexMotor")      != jbsNone ) break;
            LogEqp->AddLog("[B/L] - [Seq4] - Index Motor Position Move Complete.");

			if( JobDataList->GetState("MoveThetaMotor")		 != jbsNone ) break;

			JobDataList->Start("MeasureAllOff");

			JData->Inc();
		break;

		case 5 :
			if (JobDataList->GetState("MeasureAllOff")      != jbsNone ) break;

			JData->Inc();
		break;

		case 6 :
			BL_CALDATA = (S_BLCAL_DATA*)BLCalDataList->Items[m_CalIndex];

			if( adsBLCal != NULL ) adsBLCal->RowColor[m_CalIndex+1] = clBlue;

			//jeonjaehoon 20200128 : BL Measure Head Change modify
//			if( BL_CALDATA->posx <= 0 ) SELECT_MEA = 1;
//			else                        SELECT_MEA = 2;
			if( BL_CALDATA->posx <= 0 ) SELECT_MEA = 2;
			else                        SELECT_MEA = 1;


			m_HeadNum = BL_CALDATA->HeadID;
			m_NowENG  = BL_CALDATA->nit;

			m_IOName = "H" + IntToStr(BL_CALDATA->HeadID) + "_B" + BL_CALDATA->ioname;

			if( m_PreIOName != m_IOName )
			{
				m_PreIOName = m_IOName;
				m_NowPower = PID.StartPower;
			}

			BLCOMM[m_HeadNum-1]->COMM_USE  = true;
            LogEqp->AddLog("[B/L] - [Seq6] - BL IO ON : " + m_IOName);

			HWEngine->OnOff[m_IOName] = ioOn;

			JData->Inc();
		break;

		case 7 :
		{
			float PosX = 0;
			float PosY = 0;
			//jeonjaehoon 20200128 : BL Measure Head Change modify
//			if( SELECT_MEA == 1 )
//			{
//				PosX = BL_CALDATA->posx + AutoGlassAlign->RLCenterX - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_L"    ),0);
//				PosY = BL_CALDATA->posy + AutoGlassAlign->RLCenterY - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_L"    ),0);
//			}
//			else if( SELECT_MEA == 2 )
//			{
//				PosX = BL_CALDATA->posx + AutoGlassAlign->RRCenterX - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"    ),0);
//				PosY = BL_CALDATA->posy + AutoGlassAlign->RRCenterY - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"    ),0);
//			}
//			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
//			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
//			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
//			if( SELECT_MEA == 1 )
//			{
//				JobDataList->Variable["MoveLinearAll"]["RL"] = PosX;
//				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
//			}
//			else if( SELECT_MEA == 2 )
//			{
//				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
//				JobDataList->Variable["MoveLinearAll"]["RR"] = PosX;
//            }
//			JobDataList->Variable["MoveLinearAll"]["RG"] = PosY;
			if( SELECT_MEA == 2 )
			{
				PosX = BL_CALDATA->posx + AutoGlassAlign->RLCenterX - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_L"    ),0);
				PosY = BL_CALDATA->posy + AutoGlassAlign->RLCenterY - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_L"    ),0);
			}
			else if( SELECT_MEA == 1 )
			{
				PosX = BL_CALDATA->posx + AutoGlassAlign->FRCenterX - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"    ),0);
				PosY = BL_CALDATA->posy + AutoGlassAlign->FRCenterY - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"    ),0);
			}
			if( SELECT_MEA == 2 )
			{
				JobDataList->Variable["MoveLinearAll"]["RL"] = PosX;
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = PosY;
				JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			}
			else if( SELECT_MEA == 1 )
			{
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FR"] = PosX;
				JobDataList->Variable["MoveLinearAll"]["FG"] = PosY;
			}

			LogEqp->AddLog("[B/L] - [Seq7] - Linear Motor BL Position Move Start");

			JobDataList->Start("MoveLinearAll");

			JData->Seq++;
		}
		break;

		case 8 :
		{
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
            LogEqp->AddLog("[B/L] - [Seq8] - Linear Motor BL Position Move Complete.");

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			zpos = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "ProbePosZ"),0);

			//jeonjaehoon 20200128 : BL Measure Head Change modify
//			if( SELECT_MEA == 1 )
//			{
//				sProbeMotor = "REAR_LEFT_PROBER";
//			}
//			else if( SELECT_MEA == 2 )
//			{
//				sProbeMotor = "REAR_RIGHT_PROBER";
//			}
			if( SELECT_MEA == 2 )
			{
				sProbeMotor = "REAR_LEFT_PROBER";
			}
			else if( SELECT_MEA == 1 )
			{
				sProbeMotor = "FRONT_RIGHT_PROBER";
			}

			HWEngine->Speed[sProbeMotor] = Speed;
			HWEngine->Move [sProbeMotor] = zpos;

			LogEqp->AddLog("[BLCAL] Z Pos Move : " + FormatFloat("0.00",zpos));

			JData->Inc();
		}
		break;

		case 9 :
			if( HWEngine->IsMoving["FRONT_LEFT_PROBER" ] == true ) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["REAR_LEFT_PROBER"  ] == true ) break;
			if( HWEngine->IsMoving["REAR_RIGHT_PROBER" ] == true ) break;

			if (AutoLinear->CheckProbeCardContact(Code) == true)
			{
				JData->Alarm(Code);
				LogEqp->AddLog("[CHECK] Edge sensor check .. NG");
				break;
			}
			if( AutoLinear->CheckProbeCardPLimit(Code) == true )
			{
				JData->Alarm(Code);
				LogEqp->AddLog("[CHECK] Probe Card P-Limit is ON .. NG");
				break;
			}

			LogEqp->AddLog("[BLCAL] Group Name : " + BL_CALDATA->gname + " - Calibration start");
			LogEqp->AddLog("[BLCAL] Nit        : " + FormatFloat("0.0",BL_CALDATA->nit) );
			LogEqp->AddLog("[BLCAL] X Pos      : " + FormatFloat("0.0",BL_CALDATA->posx) );
			LogEqp->AddLog("[BLCAL] Y Pos      : " + FormatFloat("0.0",BL_CALDATA->posy) );

    		JData->Seq++;
		break;

		case 10 :
		{
			if( Get_TargetMapData(BL_CALDATA->nit) == false )
			{
				JData->Seq = 99;
				break;
			}

			m_NowBIT = 0;
		// Calibration ÇÒ µð¹ÙÀÌ½º¸¦ ÀÏ´Ü ÃÊ±âÈ­ ½ÃÅ²´Ù.
			BLCOMM[m_HeadNum-1]->Set_Value("SET_MODE" , "0", pHigh);
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);
			BLCOMM[m_HeadNum-1]->Set_Value("SET_BIT",   IntToStr(m_NowBIT), pHigh);
			LogEqp->AddLog("[B/L] - [Seq10] - SET_MODE (Manual mode change. - Head)");

		// »ó´ÜºÎ ¼¾¼­¸¦ Sensor Mode·Î º¯°æ ½ÃÅ²´Ù.
			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
			{
				BL_MEACOMM[SELECT_MEA-1]->Set_Value("SET_MODE", "2", pHigh); // Sensor Mode
				LogEqp->AddLog("[B/L] - [Seq10] - SET_MODE (Sensor mode change. - NIT Meter)");
			}
			JData->Inc();
			JData->SetTimeOut(10);
		}
		break;

		case 11 :
		{
			if( HWCommon->Simulation == true )
			{
				JData->Inc();
				break;
			}
			if( JData->CheckTimeOut() == false ) break;

//			BLCOMM[m_HeadNum-1]->Set_Value("GET_MODE", "", pHigh);

			if( BLCOMM[m_HeadNum-1]->Get_Value("MODE") == "MANUAL_MODE" )
			{
				m_StepPower = PID.StepPower;
				JData->Inc();
			}
//			else
//			{
//				JData->SetTimeOut(500);
//			}
		}
		break;

		case 12 :
		{
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", IntToStr(m_NowPower), pHigh);

			JData->SetTimeOut(PID.PowerDelay);

			JData->Inc();
		}
		break;

		case 13 :
		{
//			if( COMPORT->MSG_COUNT[ BLCOMM[m_HeadNum-1]->CTRL->PortName ] == 0 )
//			{
//				BLCOMM[m_HeadNum-1]->Set_Value("GET_PV", "", pHigh);
//				BL_MEACOMM[SELECT_MEA-1]->Set_Value("GET_SENSOR", "", pHigh);
//				BL_MEACOMM[SELECT_MEA-1]->Set_Value("GET_BIT", "", pHigh);
//			}
//
//			if( BL_MEACOMM[SELECT_MEA-1]->Get_Status() != stsGood ) break;

			if( JData->CheckTimeOut() == true )
			{
				if( HWCommon->Simulation == true )
				{
					JData->Inc();
					break;
				}
				if( m_NowBIT !=  BLCOMM[m_HeadNum-1]->Get_Value("BIT") )
				{
					BLCOMM[m_HeadNum-1]->Set_Value("SET_BIT", IntToStr(m_NowBIT), pHigh);
					JData->SetTimeOut(PID.PowerDelay*2);
					break;
				}
				if( StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0) > PID.MaxSensorRange )
				{
					m_NowBIT++;
					JData->SetTimeOut(PID.PowerDelay*2);
					break;
				}

				JData->Inc();
//				JData->SetDelay(500);
			}
		}
		break;

		case 14 :
		{
//			if( JData->CheckDelay() == false ) break;
//
//			if( COMPORT->MSG_COUNT[ BLCOMM[m_HeadNum-1]->CTRL->PortName ] == 0 )
//			{
//				BLCOMM[m_HeadNum-1]->Set_Value("GET_PV", "", pHigh);
//				BL_MEACOMM[SELECT_MEA-1]->Set_Value("GET_SENSOR", "", pHigh);
//				BL_MEACOMM[SELECT_MEA-1]->Set_Value("GET_BIT", "", pHigh);
//				JData->SetDelay(500);
//			}

			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
			{
				tmpNowPV     = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0),StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
			}
			else if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "D3298F" )
			{
				tmpNowPV     = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
            }

			tmpSafeRange = m_NowENG * PID.SafeRange * 0.01;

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
				JData->SetTimeOut(PID.SafeTime);
				SensorAvr->Clear();
				EnergyAvr->Clear();
				JData->Inc();
				break;
			}

			if( tmpNowPV >= (m_NowENG - tmpSafeRange) && tmpNowPV <= (m_NowENG + tmpSafeRange) )
			{
				JData->SetTimeOut(PID.SafeTime);
				SensorAvr->Clear();
				EnergyAvr->Clear();
				JData->Inc();
				break;
			}
			else
			{
				Get_Power("POINT_CAL");
				JData->Seq = 12;
			}
		}
		break;

		case 15 :
		{
			if( COMPORT->MSG_COUNT[ BLCOMM[m_HeadNum-1]->CTRL->PortName ] == 0 )
			{
				BLCOMM[m_HeadNum-1]->Set_Value("GET_PV", "", pHigh);
				BL_MEACOMM[SELECT_MEA-1]->Set_Value("GET_PV", "", pHigh);
			}

			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
			{
				tmpNowPV     = Get_RealMapData(StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0),StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0));
			}
			else if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "D3298F" )
			{
				tmpNowPV     = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
            }

			tmpSafeRange = m_NowENG * PID.SafeRange * 0.01;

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
				SensorAvr->Add(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"));
				EnergyAvr->Add(FloatToStr(tmpNowPV));
			}
			else if( HWCommon->Simulation == true )
			{
				SensorAvr->Add(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"));
				EnergyAvr->Add(FloatToStr(tmpNowPV));
			}
			else
			{
				Get_Power("POINT_CAL");
				SensorAvr->Clear();
				EnergyAvr->Clear();
				JData->Seq = 12;
				break;
			}

			if( JData->CheckTimeOut() == true )
			{
				JData->Inc();
			}
		}
		break;

		case 16 :
		// ¸ÅÄªÀÌ µÇ¸é ÇØ´ç°ªÀ» addFile·Î ÀÏ´Ü List¿¡ ÀúÀåÇÏÀÚ
		{
			BL_Data = new S_BL_Data;

			LogEqp->AddLog("[BLCAL] Group Name : " + BL_CALDATA->gname + " - Calibration end");

			BL_Data->GroupName = BL_CALDATA->gname;
			BL_Data->PadName = BL_CALDATA->pname;
			BL_Data->HeadID  = m_HeadNum;
			BL_Data->IOName  = BL_CALDATA->ioname;
			BL_Data->Bit    = m_NowBIT;
			BL_Data->Energy = m_NowENG;
			BL_Data->Sensor = Get_SersorAvr();//StrToFloatDef(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"),0);
			// add to Data List
			Add_Data(BL_Data);

			m_CalIndex++;

			if( adsBLCal != NULL ) adsBLCal->RowColor[m_CalIndex] = clLime;

			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);
			HWEngine->OnOff[m_IOName] = ioOff;

			if( m_CalIndex < BLCalDataList->Count )
			{
				JData->Seq = 6;
				break;
			}

			JData->Inc();
		}
		break;

		case 17 :
		// ´Ù ÀúÀåÀÌ µÇ¸é Calibration ÆÄÀÏ¿¡ ÀúÀåÈÄ Á¾·á.
		{
			PointCal_Save();
			JData->Seq = 100;
		}
		break;

		case 99 :
		{
			BLCOMM[m_HeadNum-1]->Set_Value("SET_POWER", "0", pHigh);
			HWEngine->OnOff[m_IOName] = ioOff;

			RUN_MODE = RUN_NONE;

			s_StageNavi.VISIBLE_BL_CAL_SENSOR = false;

			JobDataList->Start("ALWAYS_COMM_LIGHT");

			JData->Alarm("4000");
		}
		break;

		case 100 :
		{
			HWEngine->OnOff[m_IOName] = ioOff;

			RUN_MODE = RUN_NONE;

			// Kevin 2013.04.08 : Calibration½Ã Åë½Å ¼Óµµ¸¦ ¸ÂÃß±â À§ÇØ¼­ Ãß°¡.
			// GLRÀÇ °æ¿ì ¿©·¯°³ÀÇ Back Light¿¡¼­ µ¿½Ã¿¡ Read Command°¡ ³ª°¡±â¶§¹®¿¡ Åë½ÅÀÌ ´À¸®¹Ç·Î
			// ÀÌ¸¦ Á¤Áö ½ÃÄÑ³õ°í, CalibrationÇÒ Back Light Command¸¸ ³ª°¡µµ·Ï ¼öÁ¤
			JobDataList->Start("ALWAYS_COMM_LIGHT");

			s_StageNavi.VISIBLE_BL_CAL_SENSOR = false;

			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";

			JobDataList->Start("MoveLinearAll");

			JData->Seq = 200;
		}
		break;

		case 200 :
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			LogEqp->AddLog("[B/L] Calibration finished");
			LogEqp->AddLog("******* [uBLSeq]-[Point_Calibataion_SEQ] [END] ********");
			JData->Stop();
		break;
	}
}
//--------------------------------------------------------------------------

void _fastcall TclsBLSeq::FL_MEA(_JobData* JData)
{
	static int idx;
	String ioname;

	switch( JData->Seq )
	{
		case 0:
			// Kevin Modify 2015.07.10 : CSOT T3 TEG 1,2È£±â Â÷ÀÌ¶§¹®¿¡ IO Á¸Àç À¯¹« È®ÀÎ ÄÚµå »ðÀÔ
			if( HWEngine->IOExist["FL_TS_POWER"] == false )
			{
				JData->Stop();
				return;
			}

			LogEqp->AddLog("******* [uBLSeq]-[FL_MEA] [START] ********");

//			MapDataLoad();

			idx = 0;

			JobDataList->Start("MeasureAllOff");

			BLCOMM[FL_HEAD]->Set_Value("SET_POW_LEVEL", IntToStr(PID.PowerLevel), pHigh);
			BLCOMM[FL_HEAD]->Set_Value("SET_SAFE_COUNT", IntToStr(PID.SafeCount), pHigh);

			BL_MEA[FL_HEAD]->SAFTY_CHK = false;

			JData->SetTimeOut(PID.OutTime);
			JData->Inc();
		break;

		case 1:

			if( JData->CheckTimeOut() == true )
			{
				JData->Alarm("4001");
				break;
			}

			if( BL_MEA[FL_HEAD]->SAFTY_CHK == true )
			{
				JData->Inc();
			}
			BL_MEA[FL_HEAD]->Point_Measurement_SEQ(idx);
		break;

		case 2 :
        	LogEqp->AddLog("******* [uBLSeq]-[FL_MEA] [END] ********");

			JData->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::FR_MEA(_JobData* JData)
{
	static int idx;

	switch( JData->Seq )
	{
		case 0:
			if( HWEngine->IOExist["FL_TS_POWER"] == false )
			{
				JData->Stop();
				return;
			}

			LogEqp->AddLog("******* [uBLSeq]-[FR_MEA] [START] ********");

//			MapDataLoad();

			idx = 0;

			JobDataList->Start("MeasureAllOff");

			BLCOMM[FR_HEAD]->Set_Value("SET_POW_LEVEL", IntToStr(PID.PowerLevel), pHigh);
			BLCOMM[FR_HEAD]->Set_Value("SET_SAFE_COUNT", IntToStr(PID.SafeCount), pHigh);

			BL_MEA[FR_HEAD]->SAFTY_CHK = false;

			JData->SetTimeOut(PID.OutTime);
			JData->Inc();
		break;

		case 1:

			if( JData->CheckTimeOut() == true )
			{
				JData->Alarm("4003");
				break;
			}

			if( BL_MEA[FR_HEAD]->SAFTY_CHK == true )
			{
				JData->Inc();
			}
			BL_MEA[FR_HEAD]->Point_Measurement_SEQ(idx);
		break;

		case 2 :
			LogEqp->AddLog("******* [uBLSeq]-[FR_MEA] [END] ********");

			JData->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::RL_MEA(_JobData* JData)
{
	static int idx;

	switch( JData->Seq )
	{
		case 0:
			if( HWEngine->IOExist["FL_TS_POWER"] == false )
			{
				JData->Stop();
				return;
			}

			LogEqp->AddLog("******* [uBLSeq]-[RL_MEA] [START] ********");

//			MapDataLoad();

			JobDataList->Start("MeasureAllOff");

			idx = 0;

			BLCOMM[RL_HEAD]->Set_Value("SET_POW_LEVEL", IntToStr(PID.PowerLevel), pHigh);
			BLCOMM[RL_HEAD]->Set_Value("SET_SAFE_COUNT", IntToStr(PID.SafeCount), pHigh);

			BL_MEA[RL_HEAD]->SAFTY_CHK = false;

			JData->SetTimeOut(PID.OutTime);
			JData->Inc();
		break;

		case 1:

			if( JData->CheckTimeOut() == true )
			{
				JData->Alarm("4004");
				break;
			}

			if( BL_MEA[RL_HEAD]->SAFTY_CHK == true )
			{
				JData->Inc();
			}
			BL_MEA[RL_HEAD]->Point_Measurement_SEQ(idx);
		break;

		case 2 :
			LogEqp->AddLog("******* [uBLSeq]-[RL_MEA] [END] ********");
			JData->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::RR_MEA(_JobData* JData)
{
	static int idx;

	switch( JData->Seq )
	{
		case 0:
			if( HWEngine->IOExist["FL_TS_POWER"] == false )
			{
				JData->Stop();
				return;
			}

			LogEqp->AddLog("******* [uBLSeq]-[RR_MEA] [START] ********");

//			MapDataLoad();

			JobDataList->Start("MeasureAllOff");

			idx = 0;

			BLCOMM[RR_HEAD]->Set_Value("SET_POW_LEVEL", IntToStr(PID.PowerLevel), pHigh);
			BLCOMM[RR_HEAD]->Set_Value("SET_SAFE_COUNT", IntToStr(PID.SafeCount), pHigh);

			BL_MEA[RR_HEAD]->SAFTY_CHK = false;

			JData->SetTimeOut(PID.OutTime);
			JData->Inc();
		break;

		case 1:

			if( JData->CheckTimeOut() == true )
			{
				JData->Alarm("4006");
				break;
			}

			if( BL_MEA[RR_HEAD]->SAFTY_CHK == true )
			{
				JData->Inc();
			}
			BL_MEA[RR_HEAD]->Point_Measurement_SEQ(idx);
		break;

		case 2 :
			LogEqp->AddLog("******* [uBLSeq]-[RR_MEA] [END] ********");
			JData->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::FL_MEASTOP(_JobData* JData)
{
	// Kevin Modify 2015.07.10 : CSOT T3 TEG 1,2È£±â Â÷ÀÌ¶§¹®¿¡ IO Á¸Àç À¯¹« È®ÀÎ ÄÚµå »ðÀÔ
	if( HWEngine->IOExist["FL_TS_POWER"] == false )
	{
		JData->Stop();
		return;
	}

	JobDataList->Stop("FL_BLMEA");
	BL_MEA[FL_HEAD]->BLStop();
	JData->Stop();
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::FR_MEASTOP(_JobData* JData)
{
    // Kevin Modify 2015.07.10 : CSOT T3 TEG 1,2È£±â Â÷ÀÌ¶§¹®¿¡ IO Á¸Àç À¯¹« È®ÀÎ ÄÚµå »ðÀÔ
	if( HWEngine->IOExist["FL_TS_POWER"] == false )
	{
		JData->Stop();
		return;
	}

	JobDataList->Stop("FR_BLMEA");
	BL_MEA[FR_HEAD]->BLStop();
	JData->Stop();
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::RL_MEASTOP(_JobData* JData)
{
    // Kevin Modify 2015.07.10 : CSOT T3 TEG 1,2È£±â Â÷ÀÌ¶§¹®¿¡ IO Á¸Àç À¯¹« È®ÀÎ ÄÚµå »ðÀÔ
	if( HWEngine->IOExist["FL_TS_POWER"] == false )
	{
		JData->Stop();
		return;
	}

	JobDataList->Stop("RL_BLMEA");
	BL_MEA[RL_HEAD]->BLStop();
	JData->Stop();
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::RR_MEASTOP(_JobData* JData)
{
    // Kevin Modify 2015.07.10 : CSOT T3 TEG 1,2È£±â Â÷ÀÌ¶§¹®¿¡ IO Á¸Àç À¯¹« È®ÀÎ ÄÚµå »ðÀÔ
	if( HWEngine->IOExist["FL_TS_POWER"] == false )
	{
		JData->Stop();
		return;
	}

	JobDataList->Stop("RR_BLMEA");
	BL_MEA[RR_HEAD]->BLStop();
	JData->Stop();
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::BLMEA_VERIFICATION(_JobData* JData)
{
	String tmpJobName = "";
	String ioname = "";
	String tmpLog = "";
	String sProbeMotor = "";

	S_BLCAL_DATA* tmpCalData;

	if( COMPORT->MSG_COUNT[ BLCOMM[m_HeadNum-1]->CTRL->PortName ] == 0 )
	{
		BLCOMM[m_HeadNum-1]->AlwaysCommand();
		if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
		{
			BL_MEACOMM[SELECT_MEA-1]->AlwaysCommand();
		}
	}

	if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "D3298F" &&
		COMPORT->MSG_COUNT[BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName] == 0 )
	{
		BL_MEACOMM[SELECT_MEA-1]->AlwaysCommand();
	}

	switch( JData->Seq )
	{

		case 0 :
            LogEqp->AddLog("******* [uBLSeq]-[BLMEA_VERIFICATION] [START] ********");

			m_CalIndex = 0;
			VeriChkInit();

			JobDataList->Stop("ALWAYS_COMM_LIGHT");
			JobDataList->Start("IonizerOff");
			JobDataList->Start("MachineLampOff");
			JobDataList->Start("IlluminatorOff");
			JobDataList->Start("FFUOff");


			s_StageNavi.VISIBLE_BL_CAL_SENSOR = true;

			tmpCalData = (S_BLCAL_DATA*)BLCalDataList->Items[m_CalIndex];

			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = tmpCalData->Index;
			JobDataList->Start("MoveIndexMotor");

			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = tmpCalData->Theta;
			JobDataList->Start("MoveThetaMotor");

			JData->Seq++;
		break;

		case 1 :
			if (JobDataList->GetState("MoveIndexMotor")      != jbsNone ) break;
			if( JobDataList->GetState("MoveThetaMotor")		 != jbsNone ) break;

			JobDataList->Start("ServoOff");
			JobDataList->Start("LiftDisable");
			JData->Seq++;
		break;

		case 2 :
			if (JobDataList->GetState("ServoOff")      != jbsNone ) break;
			if (JobDataList->GetState("LiftDisable")      != jbsNone ) break;

			JData->Inc();
		break;

		case 3 :
			if( JobDataList->GetState("FL_BLMEASTOP") != jbsNone ) break;
			if( JobDataList->GetState("FR_BLMEASTOP") != jbsNone ) break;
			if( JobDataList->GetState("RL_BLMEASTOP") != jbsNone ) break;
			if( JobDataList->GetState("RR_BLMEASTOP") != jbsNone ) break;

			BL_CALDATA = (S_BLCAL_DATA*)BLCalDataList->Items[m_CalIndex];

			m_HeadNum = BL_CALDATA->HeadID;
			BL_MEA[m_HeadNum-1]->RECIPE_NAME = BL_CALDATA->recipename;
			BLSeq->BL_MEA[m_HeadNum-1]->GROUPNAME   = BL_CALDATA->gname;
			BLSeq->BL_MEA[m_HeadNum-1]->PAD_NAME    = BL_CALDATA->pname;
			BLSeq->BL_MEA[m_HeadNum-1]->IO_NAME     = BL_CALDATA->ioname;

			BLSeq->BL_MEA[m_HeadNum-1]->MEA_ENG   = BL_CALDATA->nit;

			if( BL_CALDATA->posx < 0 ) SELECT_MEA = 1;
			else                       SELECT_MEA = 2;

			JData->Inc();
		break;

		case 4 :
		{
			float PosX = 0;
			float PosY = 0;
			if( SELECT_MEA == 1 )
			{
				PosX = BL_CALDATA->posx + AutoGlassAlign->RLCenterX - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_L"    ),0);
				PosY = BL_CALDATA->posy + AutoGlassAlign->RLCenterY - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_L"    ),0);
			}
			else if( SELECT_MEA == 2 )
			{
				PosX = BL_CALDATA->posx + AutoGlassAlign->RRCenterX - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"    ),0);
				PosY = BL_CALDATA->posy + AutoGlassAlign->RRCenterY - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"    ),0);
			}
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			if( SELECT_MEA == 1 )
			{
				JobDataList->Variable["MoveLinearAll"]["RL"] = PosX;
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			}
			else if( SELECT_MEA == 2 )
			{
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = PosX;
            }
			JobDataList->Variable["MoveLinearAll"]["RG"] = PosY;

			JobDataList->Start("MoveLinearAll");

			switch( m_HeadNum )
			{
				case 1 : JobDataList->Start("FL_BLMEA"); break;
				case 2 : JobDataList->Start("FR_BLMEA"); break;
				case 3 : JobDataList->Start("RL_BLMEA"); break;
				case 4 : JobDataList->Start("RR_BLMEA"); break;
            }

			JData->Inc();
		}
		break;

		case 5 :
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			if( SELECT_MEA == 1 ) sProbeMotor = "REAR_LEFT_PROBER";
			else if( SELECT_MEA == 2 ) sProbeMotor = "REAR_RIGHT_PROBER";
			HWEngine->Speed[sProbeMotor] = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Move[sProbeMotor] = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "ProbePosZ"),0);

			JData->Inc();
		break;

		case 6 :
		{
			if( HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			JData->Inc();
		}
		break;

		case 7 :
		{
			String sJobName = "";
			switch( m_HeadNum )
			{
				case 1 : sJobName = "FL_BLMEA"; break;
				case 2 : sJobName = "FR_BLMEA"; break;
				case 3 : sJobName = "RL_BLMEA"; break;
				case 4 : sJobName = "RR_BLMEA"; break;
			}

			if( JobDataList->GetState(sJobName) == jbsError )
			{
				JData->Error();
				break;
			}

			if( JobDataList->GetState(sJobName) != jbsNone ) break;

			JData->SetTimeOut(1000);
			JData->Seq++;
		}
		break;

		case 8 :
			if( JData->CheckTimeOut() == false ) break;

			MEA_VERICHK_DATA = new S_MEA_VERICHK_DATA;

			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->Name == "YLC101" )
			{
				double tmp = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0);
				int    bit = StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0);

				double ret = BLSeq->MAP_DATA[tmp][bit];
				MEA_VERICHK_DATA->Mea = (int)ret;
			}
			else if( BL_MEACOMM[SELECT_MEA-1]->CTRL->Name == "D3298F" )
			{
				double ret = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);

				MEA_VERICHK_DATA->Mea = (int)ret;
			}

			MEA_VERICHK_DATA->BLNo   = BL_MEA[m_HeadNum-1]->IO_NAME;
			MEA_VERICHK_DATA->Nit    = BL_MEA[m_HeadNum-1]->MEA_ENG;
			MEA_VERICHK_DATA->Bit    = StrToInt(BLCOMM[m_HeadNum-1]->Get_Value("BIT"));
			MEA_VERICHK_DATA->Power  = StrToInt(BLCOMM[m_HeadNum-1]->Get_Value("POWER"));
			MEA_VERICHK_DATA->Sensor = StrToInt(BLCOMM[m_HeadNum-1]->Get_Value("SENSOR"));
			MEA_VERICHK_DATA->StableTime = BL_MEA[m_HeadNum-1]->STABLE_TIME;

			tmpLog = "[B/L] VERI_REAL_NIT : " + IntToStr(MEA_VERICHK_DATA->Mea);
			LogEqp->AddLog(tmpLog);
			MeaVerichkData->Add((void*)MEA_VERICHK_DATA);

			JData->Seq++;
		break;

		case 9 :
		{
			m_CalIndex++;

			String sJobName = "";
			switch( m_HeadNum )
			{
				case 1 : sJobName = "FL_BLMEASTOP"; break;
				case 2 : sJobName = "FR_BLMEASTOP"; break;
				case 3 : sJobName = "RL_BLMEASTOP"; break;
				case 4 : sJobName = "RR_BLMEASTOP"; break;
			}

			JobDataList->Start(sJobName);

			if( m_CalIndex < BLCalDataList->Count )
			{
				JData->Seq = 3;
				break;
			}

			MeaVeriDataSave(0);
			JData->Seq = 100;
		}
		break;

		case 99 :
		{
			RUN_MODE = RUN_NONE;

			JobDataList->Start("ALWAYS_COMM_LIGHT");
			JData->Alarm("4003");

			s_StageNavi.VISIBLE_BL_CAL_SENSOR = false;
		}
		break;

		case 100 :
		{
        	LogEqp->AddLog("******* [uBLSeq]-[BLMEA_VERIFICATION] [END] ********");

			RUN_MODE = RUN_NONE;
			JobDataList->Start("ALWAYS_COMM_LIGHT");
			JData->Stop();

			s_StageNavi.VISIBLE_BL_CAL_SENSOR = false;
		}
		break;
    }
}
//---------------------------------------------------------------------------

void TclsBLSeq::AllOffIO()
{
	String ioname = "";

	for( int i = 0; i < MAX_BL; i++ )
	{
		for( int j = 0; j < MAX_BL_IO_NUM; j++ )
		{
			ioname = "H" + IntToStr(i+1) + "_B" + IntToStr(j+1);
			if( HWEngine->IOExist[ioname] == true ) HWEngine->OnOff[ioname] = ioOff;
		}
	}
}
//---------------------------------------------------------------------------

void TclsBLSeq::HeadIOOff(int headnum)
{
	String ioname = "";
	for( int j = 0; j < MAX_BL_IO_NUM; j++ )
	{
		ioname = "H" + IntToStr(headnum) + "_B" + IntToStr(j+1);
		HWEngine->OnOff[ioname] = ioOff;
	}
}
//---------------------------------------------------------------------------

void _fastcall TclsBLSeq::BLMEA_UniformityTest(_JobData* JData)
{
	String tmpJobName = "";
	String ioname = "";
	String tmpLog = "";
	String sProbeMotor = "";

	S_BLCAL_DATA* tmpCalData;

	if( COMPORT->MSG_COUNT[ BLCOMM[m_HeadNum-1]->CTRL->PortName ] == 0 )
	{
		BLCOMM[m_HeadNum-1]->AlwaysCommand();
		if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "YLC101" )
		{
			BL_MEACOMM[SELECT_MEA-1]->AlwaysCommand();
		}
	}

	if( BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName == "D3298F" &&
		COMPORT->MSG_COUNT[BL_MEACOMM[SELECT_MEA-1]->CTRL->PortName] == 0 )
	{
		BL_MEACOMM[SELECT_MEA-1]->AlwaysCommand();
	}

	switch( JData->Seq )
	{

		case 0 :
		{
			LogEqp->AddLog("******* [uBLSeq]-[BLMEA_UniformityTest] [START] ********");

			if( UniData == NULL )
			{
			    String sFileName = "BL_PID.ini";

			    String Path = ExtractFilePath(Application->ExeName);
				Path = Path + "Ini\\Device\\BL\\" + sFileName;

				UniData = new TIniFile(Path);
			}

			s_StageNavi.VISIBLE_BL_CAL_SENSOR = true;

			m_CalIndex = 0;
			m_UniIndex = 0;

			UniMeaData->Clear();

			JobDataList->Stop("ALWAYS_COMM_LIGHT");
			JobDataList->Start("IonizerOff");
			JobDataList->Start("MachineLampOff");
			JobDataList->Start("IlluminatorOff");
			JobDataList->Start("FFUOff");

			tmpCalData = (S_BLCAL_DATA*)BLCalDataList->Items[m_CalIndex];

			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = tmpCalData->Index;
			JobDataList->Start("MoveIndexMotor");

			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = tmpCalData->Theta;
			JobDataList->Start("MoveThetaMotor");

			JData->Seq++;
		}
		break;

		case 1 :
			if (JobDataList->GetState("MoveIndexMotor")      != jbsNone ) break;
			if( JobDataList->GetState("MoveThetaMotor")		 != jbsNone ) break;

			JobDataList->Start("ServoOff");
			JobDataList->Start("LiftDisable");
			JData->Seq++;
		break;

		case 2 :
			if (JobDataList->GetState("ServoOff")      != jbsNone ) break;
			if (JobDataList->GetState("LiftDisable")      != jbsNone ) break;

			JData->Inc();
		break;

		case 3 :
			if( JobDataList->GetState("FL_BLMEASTOP") != jbsNone ) break;
			if( JobDataList->GetState("FR_BLMEASTOP") != jbsNone ) break;
			if( JobDataList->GetState("RL_BLMEASTOP") != jbsNone ) break;
			if( JobDataList->GetState("RR_BLMEASTOP") != jbsNone ) break;

			BL_CALDATA = (S_BLCAL_DATA*)BLCalDataList->Items[m_CalIndex];

			m_HeadNum = BL_CALDATA->HeadID;
			BL_MEA[m_HeadNum-1]->RECIPE_NAME = BL_CALDATA->recipename;
			BLSeq->BL_MEA[m_HeadNum-1]->GROUPNAME   = BL_CALDATA->gname;
			BLSeq->BL_MEA[m_HeadNum-1]->PAD_NAME    = BL_CALDATA->pname;
			BLSeq->BL_MEA[m_HeadNum-1]->IO_NAME     = BL_CALDATA->ioname;

			BLSeq->BL_MEA[m_HeadNum-1]->MEA_ENG   = BL_CALDATA->nit;

			if( BL_CALDATA->posx < 0 ) SELECT_MEA = 1;
			else                       SELECT_MEA = 2;

			switch( m_HeadNum )
			{
				case 1 : JobDataList->Start("FL_BLMEA"); break;
				case 2 : JobDataList->Start("FR_BLMEA"); break;
				case 3 : JobDataList->Start("RL_BLMEA"); break;
				case 4 : JobDataList->Start("RR_BLMEA"); break;
			}
			JData->Inc();
		break;

		case 4 :
			JData->Seq++;
		break;

		case 5 :
		{
			float CenterPosX = 0;
			float CenterPosY = 0;
			if( SELECT_MEA == 1 )
			{
				CenterPosX = BL_CALDATA->posx + AutoGlassAlign->RLCenterX - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_L"    ),0);
				CenterPosY = BL_CALDATA->posy + AutoGlassAlign->RLCenterY - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_L"    ),0);
			}
			else if( SELECT_MEA == 2 )
			{
				CenterPosX = BL_CALDATA->posx + AutoGlassAlign->RRCenterX - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"    ),0);
				CenterPosY = BL_CALDATA->posy + AutoGlassAlign->RRCenterY - StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"    ),0);
			}

			String sName = "BL_" + IntToStr(m_CalIndex+1);
			int SizeX = StrToIntDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",sName, "SizeX"),0);
			int SizeY = StrToIntDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",sName, "SizeY"),0);

			String sSection = "UniformityPosition_" + FloatToStr((SizeX*0.001)) + "_" + FloatToStr((SizeY*0.001));

			m_UniMax = UniData->ReadInteger (sSection, "MAX"  , 0  );

			String sNowUniPos = UniData->ReadString (sSection, IntToStr(m_UniIndex+1)  , "0,0"  );
			TStringList* tmpList = new TStringList;
			tmpList->CommaText = sNowUniPos;
			float NowUniPosX = CenterPosX + StrToFloat(tmpList->Strings[0]);
			float NowUniPosY = CenterPosY + StrToFloat(tmpList->Strings[1]);

			tmpList->Clear();
			delete tmpList;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			if( SELECT_MEA == 1 )
			{
				JobDataList->Variable["MoveLinearAll"]["RL"] = NowUniPosX;
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			}
			else if( SELECT_MEA == 2 )
			{
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = NowUniPosX;
            }
			JobDataList->Variable["MoveLinearAll"]["RG"] = NowUniPosY;
			JobDataList->Start("MoveLinearAll");

			JData->Inc();
		}
		break;

		case 6 :
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			if( SELECT_MEA == 1 ) sProbeMotor = "REAR_LEFT_PROBER";
			else if( SELECT_MEA == 2 ) sProbeMotor = "REAR_RIGHT_PROBER";

			HWEngine->Speed[sProbeMotor] = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Move[sProbeMotor] = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "ProbePosZ"),0);

			JData->Inc();
		break;

		case 7 :
		{
			if( HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
			if( HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			String sJobName = "";
			switch( m_HeadNum )
			{
				case 1 : sJobName = "FL_BLMEA"; break;
				case 2 : sJobName = "FR_BLMEA"; break;
				case 3 : sJobName = "RL_BLMEA"; break;
				case 4 : sJobName = "RR_BLMEA"; break;
			}

			if( JobDataList->GetState(sJobName) == jbsError )
			{
				JData->Error();
				break;
			}

			if( JobDataList->GetState(sJobName) != jbsNone ) break;

			JData->SetTimeOut(1000);
			JData->Inc();
		}
		break;

		case 8 :
		{
			if( JData->CheckTimeOut() == false ) break;

			double ret = 0;

			if( BL_MEACOMM[SELECT_MEA-1]->CTRL->Name == "YLC101" )
			{
				double tmp = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("SENSOR"),0);
				int    bit = StrToIntDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("BIT"),0);

				ret = BLSeq->MAP_DATA[tmp][bit];
			}
			else if( BL_MEACOMM[SELECT_MEA-1]->CTRL->Name == "D3298F" )
			{
				ret = StrToFloatDef(BL_MEACOMM[SELECT_MEA-1]->Get_Value("PV"),0);
			}

			UniMeaData->Add(IntToStr((int)ret));

			tmpLog = "[B/L " + BLSeq->BL_MEA[m_HeadNum-1]->IO_NAME + "] Uniformity " + IntToStr(m_UniIndex+1) + " : " + IntToStr((int)ret);
			LogEqp->AddLog(tmpLog);

			m_UniIndex++;
			if( m_UniIndex == m_UniMax )
			{
				JData->Seq++;
			}
			else
			{
				JData->Seq = 5;
			}
		}
		break;

		case 9 :
		{
			UniformityDataSave(IntToStr(m_CalIndex+1));
			m_CalIndex++;

			String sJobName = "";
			switch( m_HeadNum )
			{
				case 1 : sJobName = "FL_BLMEASTOP"; break;
				case 2 : sJobName = "FR_BLMEASTOP"; break;
				case 3 : sJobName = "RL_BLMEASTOP"; break;
				case 4 : sJobName = "RR_BLMEASTOP"; break;
			}

			JobDataList->Start(sJobName);

			if( m_CalIndex < BLCalDataList->Count )
			{
				m_UniIndex = 0;
				JData->Seq = 3;
				break;
			}

			JData->Seq = 100;
		}
		break;

		case 99 :
		{
			RUN_MODE = RUN_NONE;

			JobDataList->Start("ALWAYS_COMM_LIGHT");
			JData->Alarm("4003");

			s_StageNavi.VISIBLE_BL_CAL_SENSOR = false;
		}
		break;

		case 100 :
		{
			LogEqp->AddLog("******* [uBLSeq]-[BLMEA_UniformityTest] [END] ********");

			delete UniData;
			UniData = NULL;
			RUN_MODE = RUN_NONE;
			JobDataList->Start("ALWAYS_COMM_LIGHT");
			JData->Stop();

			s_StageNavi.VISIBLE_BL_CAL_SENSOR = false;
		}
		break;
	}
}
//---------------------------------------------------------------------------

void TclsBLSeq::UniformityDataSave(String BLNo)
{     
	String sFileName = "Uniformity_" + BLNo + ".csv";
	String sENGData[5] = {"",};

	TStringList* stList = new TStringList();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\Uniformity\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		stList->SaveToFile(Path);
	}
	else DeleteFile(Path);

	int j = 1;
	for( int i = 0; i < UniMeaData->Count; i++ )   // Max Uniformity count
	{
		sENGData[j-1]	= UniMeaData->Strings[i];

		if( UniMeaData->Count == 25 )
		{
			if( j % 5  == 0 )    // j % col count
			{
				String tmp2 = sENGData[0] + "," + sENGData[1] + "," + sENGData[2] + "," + sENGData[3] + "," + sENGData[4];
				stList->Add(tmp2);
				j = 0;
			}
		}
		else if( UniMeaData->Count == 9 )
		{
			if( j % 3  == 0 )    // j % col count
			{
				String tmp2 = sENGData[0] + "," + sENGData[1] + "," + sENGData[2];
				stList->Add(tmp2);
				j = 0;
			}
		}
		j++;
	}

	UniMeaData->Clear();

	stList->SaveToFile(Path);
	delete stList;
}
//---------------------------------------------------------------------------

// Kevin Add 2015.10.21 : BL Board Init
void TclsBLSeq::InitBLBoard()
{
	for( int i = 0; i < MAX_BL; i++ )
	{
		BLCOMM[i]->Set_Value("SET_SAFTY_RANGE", "1", pHigh);
		BLCOMM[i]->Set_Value("SET_ADC_READ_IVL", "0", pHigh);

		BLCOMM[i]->Set_Value("SET_MAX_POWER", "65535", pHigh);
	}
}
//---------------------------------------------------------------------------
//jeonjaehoon 20200310 : illuminance meter insert
double TclsBLSeq::Get_IllumiRealMapData(double Sensor, int Bit)
{
	try
	{
		float Reverse_Gradient_ENG = 0;
		double Run_ENG = 0;
		bool Find1 = false;
		bool Find2 = false;

		S_BL_Data* tmp;
		S_BL_Data* tmp1 = new S_BL_Data;
		S_BL_Data* tmp2 = new S_BL_Data;

		tmp1->Bit = 0;
		tmp1->Energy = 0;
		tmp1->Sensor = 0;

		tmp2->Bit = 0;
		tmp2->Energy = 0;
		tmp2->Sensor = 0;

		TList* tmpMapList = NULL;
		float HeadSensorOffset = 0;

		if( m_SelectIllumi == 0 )
		{
//			m_nSelectIllumi = true;
			tmpMapList = T10_MapDataList_1;
			HeadSensorOffset = PID.T10HeadSensorOffset_1;
		}
		else if( m_SelectIllumi == 1 )
		{
//			m_nSelectIllumi = false;
			tmpMapList = T10_MapDataList_2;
			HeadSensorOffset = PID.T10HeadSensorOffset_2;
		}

		for( int i = 0; i < tmpMapList->Count; i++ )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î ÀÛÀº°ª ±¸ÇÔ
		{
			tmp = (S_BL_Data*) tmpMapList->Items[i];
			if( i == 0 && Bit == 0 && Sensor < tmp->Sensor )
			{
				delete tmp1;
				delete tmp2;
				return 0;
			}

			if( tmp->Bit == Bit && tmp->Sensor > Sensor )
			{
				Find1 = true;
				tmp1->Energy = tmp->Energy * HeadSensorOffset;
				tmp1->Bit    = tmp->Bit;
				tmp1->Sensor = tmp->Sensor;
				i = tmpMapList->Count;
			}
		}

		for( int i = tmpMapList->Count-1; i > 0; i-- )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î Å«°ª ±¸ÇÔ
		{
			tmp = (S_BL_Data*) tmpMapList->Items[i];
			if( tmp->Bit == Bit && tmp->Sensor < Sensor )
			{
				Find2 = true;
				tmp2->Energy = tmp->Energy * HeadSensorOffset;
				tmp2->Bit    = tmp->Bit;
				tmp2->Sensor = tmp->Sensor;
				i = 0;
			}
		}

		if( Find1 == false )
		{
			int Count = 0;
			for( int i = tmpMapList->Count-1; i > 0; i-- )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î ÀÛÀº°ª ±¸ÇÔ
			{
				tmp = (S_BL_Data*) tmpMapList->Items[i];

    			if( tmp->Bit == Bit && tmp->Sensor < Sensor )
				{
					Count++;
					if( Count == 2 )
					{
						tmp1->Energy = tmp->Energy * HeadSensorOffset;
						tmp1->Bit    = tmp->Bit;
						tmp1->Sensor = tmp->Sensor;
						i = 0;
					}
				}
			}
		}
		if( Find2 == false )
		{
			int Count = 0;
			for( int i = 0; i < tmpMapList->Count; i++ )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î ÀÛÀº°ª ±¸ÇÔ
			{
				tmp = (S_BL_Data*) tmpMapList->Items[i];
				if( i == 0 && Bit == 0 && Sensor < tmp->Sensor )
    			{
					delete tmp1;
    				delete tmp2;
					return 0;
    			}

    			if( tmp->Bit == Bit && tmp->Sensor > Sensor )
				{
					Count++;
					if( Count == 2 )
					{
						tmp2->Energy = tmp->Energy * HeadSensorOffset;
						tmp2->Bit    = tmp->Bit;
						tmp2->Sensor = tmp->Sensor;
						i = tmpMapList->Count;
					}
				}
			}
        }
//		if( tmp2->Energy <= 50 || tmp1->Energy <= 50 )
//		{
//			delete tmp1;
//			delete tmp2;
//	    	return 0;
//		}

	    Reverse_Gradient_ENG = ( tmp2->Energy - tmp1->Energy ) / ( tmp2->Sensor - tmp1->Sensor );

		Run_ENG              = ( Reverse_Gradient_ENG * ( StrToFloatDef(BL_MEACOMM[m_SelectIllumi]->Get_Value("SENSOR"),0) - tmp1->Sensor ) ) + tmp1->Energy;

//		if( m_SelectIllumi == 0 )
//		{
//			m_SelectIllumi = 1;
//		}
//		else
//		{
//			m_SelectIllumi = 0;
//		}

		delete tmp1;
		delete tmp2;
		Run_ENG = fabs(ConvertRealENG(Run_ENG));
		return Run_ENG;
	}
	catch(...)
	{
        return 0;
    }
}
//---------------------------------------------------------------------------

bool TclsBLSeq::IllumiMapDataLoad()
{
	IllumiMapDataInit();

	String sFileName = "T10_MapData_1.csv";
	TStringList* stList = new TStringList();
	TStringList* SubList = new TStringList();
	SubList->StrictDelimiter = true;
	SubList->Delimiter = ',';

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		delete stList;
		delete SubList;
		return false;
	}

	stList->LoadFromFile(Path);

	for( int i = 1; i < stList->Count; i++ )
	{
		SubList->DelimitedText = stList->Strings[i];

		S_BL_Data* tmpData = new S_BL_Data;

		tmpData->Energy = StrToFloat(SubList->Strings[0]);
		tmpData->Sensor = StrToFloat(SubList->Strings[1]);
		tmpData->Bit    = StrToInt(SubList->Strings[2]);

		T10_MapDataList_1->Add((void*)tmpData);
	}

	stList->Clear();
	SubList->Clear();

	sFileName = "T10_MapData_2.csv";
	Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\";
	ForceDirectories(Path);
	Path += sFileName;

	if( FileExists(Path) == false )
	{
		delete stList;
		delete SubList;
		return false;
	}

	stList->LoadFromFile(Path);

	for( int i = 1; i < stList->Count; i++ )
	{
		SubList->DelimitedText = stList->Strings[i];

		S_BL_Data* tmpData = new S_BL_Data;

		tmpData->Energy = StrToFloat(SubList->Strings[0]);
		tmpData->Sensor = StrToFloat(SubList->Strings[1]);
		tmpData->Bit    = StrToInt(SubList->Strings[2]);

		T10_MapDataList_2->Add((void*)tmpData);
	}

	delete stList;
	delete SubList;
	return true;
}
//---------------------------------------------------------------------------

void TclsBLSeq::IllumiMapDataInit()
{
	S_BL_Data* tmpData;
	for( int i = 0; i < T10_MapDataList_1->Count; i++ )
	{
		tmpData = (S_BL_Data*) T10_MapDataList_1->Items[i];
		delete tmpData;
	}
	T10_MapDataList_1->Clear();

	for( int i = 0; i < T10_MapDataList_2->Count; i++ )
	{
		tmpData = (S_BL_Data*) T10_MapDataList_2->Items[i];
		delete tmpData;
	}
	T10_MapDataList_2->Clear();
}
//---------------------------------------------------------------------------
