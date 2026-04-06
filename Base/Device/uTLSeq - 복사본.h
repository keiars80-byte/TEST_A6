//---------------------------------------------------------------------------

#ifndef uTLSeqH
#define uTLSeqH
//---------------------------------------------------------------------------

#include "uBLSeq.h"

//---------------------------------------------------------------------------

class TclsTLSeq
{
	// ReadInfo()에서 읽어들일 변수 선언
	private :

		void   SaveBitRangeData();
		void   ReadInfo();

	private :

		int  m_TLNum;

		bool m_Safty_Chk;

		E_RUN_MODE RUN_MODE;

		double m_NowENG;
		double m_RunSensor;

		int    m_StepPower;
		int    m_NowPower;

		int    m_NowBIT;

		E_PID_STEP NOW_STEP;
		E_PID_STEP PREV_STEP;

		S_BL_Data* Data;
		TList* BL_DataList;

		S_PID PID;

		TDateTime MeaStableTime_Stamp;
		TDateTime MeaStableTime;

	private :

		void __fastcall Calibration_Sequence(_JobData* JData);
		void __fastcall Measurement_Sequence(_JobData* JData);

		void __fastcall BitRange_Search(_JobData* JData);
		void __fastcall TL_Stop(_JobData* JData);

		void __fastcall Record_TL(_JobData* JData);

		void   Get_Power(String TYPE);
		double Get_StepENG();

		void        Add_Data(S_BL_Data* tmpData);
		S_BL_Data*  Get_Data(int Index);

		bool   Get_MID_ENGData(double SetENG);

		String Get_ProcessState();

		void   File_Save();

	public :

		__fastcall TclsTLSeq(int TLNum);
		__fastcall ~TclsTLSeq();

		__property double NOW_ENG    = { read = m_NowENG , write = m_NowENG };

		__property double START_ENG  = { read = PID.StartENG };
		__property double END_ENG    = { read = PID.EndENG   };
		__property String IO_NAME    = { read = PID.IO_Name  };

		__property bool   SAFTY_CHK  = { read = m_Safty_Chk  };

		__property E_RUN_MODE  MODE  = { read = RUN_MODE     };

		__property String PROCESS_STATE = { read = Get_ProcessState };

};
//---------------------------------------------------------------------------
//extern TclsTLSeq* TLSeq[MAX_TL];
#endif
