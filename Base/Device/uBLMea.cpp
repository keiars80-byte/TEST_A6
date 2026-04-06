//---------------------------------------------------------------------------

#pragma hdrstop

#include "uBLMea.h"

#include "uLogCommon.h"
#include "uHWCommon.h"
#include "uHWEngineObject.h"

#include "uBLComm.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

__fastcall TclsBLMea::TclsBLMea(int idx)
{
	m_HeadID = idx;
	switch( m_HeadID )
	{
		case 1 : HeadName = "FL"; break;
		case 2 : HeadName = "FR"; break;
		case 3 : HeadName = "RL"; break;
		case 4 : HeadName = "RR"; break;
	}
}
__fastcall TclsBLMea::~TclsBLMea()
{

}
//---------------------------------------------------------------------------

void __fastcall TclsBLMea::BLStop()
{
	m_Safty_Chk = false;
	if( m_IOName != "" )
	{
		HWEngine->OnOff[m_IOName] = ioOff;
	}
	BLCOMM[m_HeadID-1]->COMM_USE = true;
	BLCOMM[m_HeadID-1]->Set_Value("SET_MODE","0",pHigh);
	BLCOMM[m_HeadID-1]->Set_Value("SET_POWER","0",pHigh);

	String tmpStr = "[B/L] " + HeadName + " Head Stop";

	m_IOName = "";
	LogEqp->AddLog(tmpStr);
}
//---------------------------------------------------------------------------

bool TclsBLMea::Get_MID_ENGData_Point(int Head, String IOName, double SetENG, String GroupName, String PadName)
{
	String sFileName =  m_RecipeName + ".csv";
	TStringList* stList = new TStringList();

	S_BL_Data* tmp1 = new S_BL_Data;

	bool ret = false;

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "_CalData\\BL\\" + sFileName;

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
		delete stList;
		delete tmpData;
		return false;
	}

	stList->LoadFromFile(Path);

	for( int i = 1; i < stList->Count; i++ )
	{
		tmpData->Clear();
		ExtractStrings(tmpSeparators, tmpWhiteSpace, stList->Strings[i].c_str(), tmpData);


		if( StrToFloatDef(tmpData->Strings[0],0) == Head   &&
			tmpData->Strings[1] == IOName                  &&
			StrToFloatDef(tmpData->Strings[2],0) == SetENG &&
			tmpData->Strings[3] == GroupName               &&
			tmpData->Strings[4] == PadName                    )
		{
			tmp1->Bit    = StrToFloatDef(tmpData->Strings[5],0);
			tmp1->Sensor = StrToFloatDef(tmpData->Strings[6],0);
			ret = true;
			break;
		}
	}

	m_RunSensor = tmp1->Sensor;
	m_RunBit = tmp1->Bit;

	delete tmp1;
	delete stList;
	delete tmpData;

	return ret;
}
//---------------------------------------------------------------------------

void __fastcall TclsBLMea::Point_Measurement_SEQ(int &Seq)
{
	String tmpJobName = "";
	String ioname = "";

	switch( Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("******* [uBLMea]-[Point_Measurement_SEQ] [START] ********");
			LogEqp->AddLog("[B/L] H" + IntToStr(m_HeadID) + "_B" + m_IOName + "	 Set : " + FloatToStr(m_MeaEng) + " ... start");

			m_Safty_Chk = false;

			if( Get_MID_ENGData_Point( m_HeadID, m_IOName, m_MeaEng, m_GroupName, m_PadName ) == false )
			{
				ioname = m_IOName;
				m_IOName = "";
			    m_IOName = m_IOName + "H" + IntToStr(m_HeadID) + "_B" + ioname;

				m_Safty_Chk = false;
				Seq = 100;
				break;
			}

			ioname = m_IOName;
			m_IOName = "";
			m_IOName = m_IOName + "H" + IntToStr(m_HeadID) + "_B" + ioname;

			MeaStableTime_Stamp = Now();

			BLCOMM[m_HeadID-1]->Set_Value("SET_MODE", "1", pHigh);  // Auto Mode

			BLCOMM[m_HeadID-1]->COMM_USE = true;

			HWEngine->OnOff[m_IOName] = ioOn;

			Seq++;
		}
		break;

		case 1 :
		{
			if( BLCOMM[m_HeadID-1]->Get_Value("MODE") == "AUTO_MODE" )
			{
				Seq++;
			}

			// Kevin Simulation Mode
			if( HWCommon->Simulation == true ) Seq++;
		}
		break;

		case 2 :
		{
			BLCOMM[m_HeadID-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);

			Seq++;
		}
		break;

		case 3 :
		{
			if( BLCOMM[m_HeadID-1]->Get_Value("SAFTY_BIT") == "0" )
			{
				LogEqp->AddLog("[B/L] " + m_IOName + "	 Set BIT : " + FloatToStr(m_RunBit));
				BLCOMM[m_HeadID-1]->Set_Value("SET_BIT", IntToStr(m_RunBit), pHigh);
				Seq++;
			}

			// Kevin Simulation Mode
			if( HWCommon->Simulation == true ) Seq++;
		}
		break;

		case 4 :
		{
			if( BLCOMM[m_HeadID-1]->Get_Value("BIT") == m_RunBit )
			{
			    LogEqp->AddLog("[B/L] " + m_IOName + "	 Set Sensor : " + FloatToStr(m_RunSensor));
				BLCOMM[m_HeadID-1]->Set_Value("SET_TARGET_SENSOR", FormatFloat("0", m_RunSensor), pHigh);
				Seq++;
			}

			// Kevin Simulation Mode
			if( HWCommon->Simulation == true ) Seq++;
		}
		break;

		case 5 :
		{
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true )
			{
				LogEqp->AddLog("[B/L] Head No." + IntToStr(m_HeadID) + " ... STABLE TIME : " + FormatDateTime("SS:ZZZ",Now() - MeaStableTime_Stamp));
				m_Safty_Chk = true;
				Seq++;
				break;
			}

			if( BLCOMM[m_HeadID-1]->Get_Value("SAFTY_BIT") == "1" )
			{
				m_StableTime = "";
				m_StableTime = FormatDateTime("SS",Now() - MeaStableTime_Stamp) + ".";
				m_StableTime += FormatDateTime("ZZZ",Now() - MeaStableTime_Stamp) + " Sec";

				LogEqp->AddLog("[B/L] " + m_IOName + "	 Set Power : " + BLCOMM[m_HeadID-1]->Get_Value("POWER"));
				LogEqp->AddLog("[B/L] Head No." + IntToStr(m_HeadID) + " ... STABLE TIME : " + m_StableTime );

				m_Safty_Chk = true;
				Seq++;
			}
		}
		break;

		case 6 :

		break;

		case 100 :
		{
			BLCOMM[m_HeadID-1]->Set_Value("SET_TARGET_SENSOR", "0", pHigh);
			HWEngine->OnOff[m_IOName] = ioOff;
		}
		break;
    }
}
//---------------------------------------------------------------------------
