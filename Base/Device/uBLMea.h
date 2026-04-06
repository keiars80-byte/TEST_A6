//---------------------------------------------------------------------------

#ifndef uBLMeaH
#define uBLMeaH
//---------------------------------------------------------------------------
#include "uJobDataList.h"
//---------------------------------------------------------------------------

struct S_BL_Data
{
	String GroupName;
	String PadName;

	int    HeadID;
	String IOName;

	double Energy;
	int    Bit;
	double Sensor;
};

//---------------------------------------------------------------------------
class TclsBLMea
{

private :

		TDateTime MeaStableTime_Stamp;
		TDateTime MeaStableTime;

		String HeadName;
		double m_MeaEng;
		int m_HeadID;

		bool m_Safty_Chk;
		String m_RecipeName;
		String m_IOName;
		String m_GroupName;
		String m_PadName;

		int    m_RunSensor;
		int    m_RunBit;

		String m_StableTime;


private :

	bool   Get_MID_ENGData_Point(int Head, String IOName, double SetENG, String GroupName, String PadName);


public :

	__fastcall TclsBLMea(int idx);
	__fastcall ~TclsBLMea();

	void __fastcall Point_Measurement_SEQ(int &Seq);
	void __fastcall BLStop();

	__property String RECIPE_NAME 	= { write = m_RecipeName, read = m_RecipeName };
	__property String IO_NAME		= { write = m_IOName	, read = m_IOName };
	__property double MEA_ENG 		= { write = m_MeaEng	, read = m_MeaEng };
	__property String GROUPNAME		= { write = m_GroupName	, read = m_GroupName };
	__property String PAD_NAME		= { write = m_PadName  	, read = m_PadName   };
	__property bool   SAFTY_CHK     = { read = m_Safty_Chk  , write = m_Safty_Chk };
	__property String STABLE_TIME   = { read = m_StableTime , write = m_StableTime };


};
#endif
