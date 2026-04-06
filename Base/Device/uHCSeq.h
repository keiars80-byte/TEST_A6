//---------------------------------------------------------------------------

#ifndef uHCSeqH
#define uHCSeqH
//---------------------------------------------------------------------------
#include "clsDevice_Manager.h"
//---------------------------------------------------------------------------

struct S_STREAM_CAL_DATA
{
	double COIL_TEMP;
	double THERMOMETER_TEMP;
	double STABLE_TIME;
};
//---------------------------------------------------------------------------

class TclsHCSeq
{
	private :
		int Index;
		String HeadName;

		bool   m_Safty_Chk;

		double m_TargetTemp;

		E_RUN_MODE RUN_MODE;

		double m_Alram_Limit_Temp;
		double m_Ambient_Temp;
		double m_Safe_Temp_Range;

		double	m_Coil_Max_Temp;
		double  m_Coil_Min_Temp;

		double m_Stage_Min_Temp;
		double m_Stage_Max_Temp;

		double m_Start_Time;
		double m_StopSafeTime;

		S_STREAM_CAL_DATA*  CalData;

		double CalNowTemp;

		TDateTime MeaStableTime_Stamp;
		TDateTime MeaStableTime;

		String m_HC_Type;


	private :
		bool   Get_MID_TEMPData(double SetTemp);

		double Get_Process_Temp();

		void   ReadInfo();

		void __fastcall Start_Temp(_JobData* JData);
		void __fastcall Stop_Temp (_JobData* JData);


	private :
		bool m_Alarm_Limit_Temp_Flag;
		void __fastcall InterLock_Limit_Temp(_JobData* JData);

		// Kevin Add 2015.01.05 : Air Flow Limit Check
		bool m_Alarm_Air_Flow_Limit_Flag;
		void __fastcall InterLock_Air_Flow_Limit(_JobData* JData);


	public :
		__fastcall TclsHCSeq(int idx);
		__fastcall ~TclsHCSeq();

		__property double TargetTemp      = { read = m_TargetTemp , write = m_TargetTemp };
		__property double Process_Temp    = { read = Get_Process_Temp    };
		__property double Ambient_Temp    = { read = m_Ambient_Temp      };
		__property String HCType          = { read = m_HC_Type    , write = m_HC_Type    };

		__property double Stage_Max_Temp  = { read = m_Stage_Max_Temp    };
		__property double Stage_Min_Temp  = { read = m_Stage_Min_Temp    };
		__property double Coil_Max_Temp   = { read = m_Coil_Max_Temp     };
		__property double Coil_Min_Temp   = { read = m_Coil_Min_Temp     };

		__property bool   SAFTY_CHK       = { read = m_Safty_Chk         };
		__property E_RUN_MODE  MODE       = { read = RUN_MODE            };


};
//---------------------------------------------------------------------------
extern TclsHCSeq* HCSeq[MAX_HC];
//---------------------------------------------------------------------------
#endif
