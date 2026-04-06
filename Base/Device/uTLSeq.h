//---------------------------------------------------------------------------

#ifndef uTLSeqH
#define uTLSeqH
//---------------------------------------------------------------------------

#include "uBLSeq.h"

enum E_RUN_TYPE { e_RUN_ENG, e_RUN_LUX, e_RUN_NIT };

struct S_TL_Data
{
	int    HeadID;
	String WaveLength;
	String IOName;

	double Energy;
	int    Bit;
	double Sensor;
};

//---------------------------------------------------------------------------

class TclsTLSeq
{
	// ReadInfo()에서 읽어들일 변수 선언
	private :

		void   SaveBitRangeData();
		void   ReadInfo();

	private :

		int  m_HeadNum;
		String HeadName;
		String mIOName;

		//
		int iSafeCnt;
		int iPowl;
		bool m_Safty_Chk;
		String  m_WL;
		String  s_WL;

		E_RUN_MODE RUN_MODE;

		double m_NowENG;
		double m_RunSensor;

		int    m_StepPower;
		int    m_NowPower;

		int    m_NowBIT;

		E_PID_STEP NOW_STEP;
		E_PID_STEP PREV_STEP;

		S_TL_Data* Data;
		TList* TL_DataList;

		// JJangse 2018.06.14 : TL Modify
		S_PID PID;
//		S_PID PID[MAX_TL];

		TDateTime MeaStableTime_Stamp;
		TDateTime MeaStableTime;


	private :

		void __fastcall Calibration_Sequence(_JobData* JData);
		void __fastcall Measurement_Sequence(_JobData* JData);

		void __fastcall BitRange_Search(_JobData* JData);
		void __fastcall TL_Stop(_JobData* JData);

		void   Get_Power(String TYPE);
		double Get_StepENG();

		void        Add_Data(S_TL_Data* tmpData);
		S_TL_Data*  Get_Data(int Index);
		void        InitData();

		bool   Get_MID_ENGData(String WL, double SetENG);

		String Get_ProcessState();

		void   File_Save();
		void InitTLBoard();

		// JJangse 2018.06.14 : TL Modify
		void _fastcall FL_TLMEA(_JobData* JData);
		void _fastcall FR_TLMEA(_JobData* JData);
		void _fastcall RL_TLMEA(_JobData* JData);
		void _fastcall RR_TLMEA(_JobData* JData);

		void _fastcall FL_TLMEASTOP(_JobData* JData);
		void _fastcall FR_TLMEASTOP(_JobData* JData);
		void _fastcall RL_TLMEASTOP(_JobData* JData);
		void _fastcall RR_TLMEASTOP(_JobData* JData);
		//----------------------------------

		//jeonjaehoon 20180831 : TL Modify
		void _fastcall TL_Start(_JobData* JData);

	public :

		__fastcall TclsTLSeq(int Head);
		__fastcall ~TclsTLSeq();

		 E_RUN_TYPE RUN_TYPE;

		void AllOffIO();
        void TLBITReadInfo();

		float GetNowLux();

		float Get_EngToLux(float TLEng);
		float Get_LuxToNit(float TLEng);

		__property int    HEAD_ID    = { read = m_HeadNum, write = m_HeadNum };
		__property String WL         = { read = m_WL     , write = m_WL };

		__property double NOW_ENG    = { read = m_NowENG , write = m_NowENG };

		__property double START_ENG  = { read = PID.StartENG };
		__property double END_ENG    = { read = PID.EndENG   };
		__property String IO_NAME    = { read = mIOName  , write = mIOName };

		__property bool   SAFTY_CHK  = { read = m_Safty_Chk  };

		__property E_RUN_MODE  MODE  = { read = RUN_MODE     };

		__property String PROCESS_STATE = { read = Get_ProcessState };

};
//---------------------------------------------------------------------------
extern TclsTLSeq* TLSeq[MAX_TL];
#endif
