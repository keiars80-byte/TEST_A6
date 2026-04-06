//---------------------------------------------------------------------------

#ifndef uTCSeqH
#define uTCSeqH
//---------------------------------------------------------------------------
#include "uThrScheduler.h"
#include "clsDevice_Manager.h"
//---------------------------------------------------------------------------
struct S_TEMP_CAL_DATA
{
	double TC_TEMP;
	double THERMOMETER_TEMP;
};

class TclsTCSeq
{
	private :

		int    m_TC_Num;
		String m_Type;
		bool   m_Safty_Chk;

		double m_TargetTemp;

		E_RUN_MODE RUN_MODE;

		double m_Alram_Limit_Temp;
		double m_Ambient_Temp;
		double m_Safe_Temp_Range;

		double m_Max_Temp;
		double m_Min_Temp;

		double m_Chiller_Temp;

		double m_Now_Offset_Temp;
		double m_Stable_Time; 	             // Calibration 안정화 시간

		double m_First_Temp; 				 // Offset Temp를 계산하기 위한 변수
		double m_Second_Temp;                // Offset Temp를 계산하기 위한 변수

		double m_Start_Time;                 // 시작시간
        bool   m_bTempChk;
		TStringList* TEMPList;

		S_TEMP_CAL_DATA*  Data;

		TDateTime MeaStableTime_Stamp;
		TDateTime MeaStableTime;

	private :

		bool   Get_MID_TEMPData(double SetTemp);

		double Get_Process_Temp();

		void Add_TEMPData(String Data);

		void File_Save();

		void ReadInfo();

		bool StopChillerCheck();

		void __fastcall Peltier_Start_Temp(_JobData* JData);
		void __fastcall Peltier_Stop_Temp (_JobData* JData);
		void __fastcall Peltier_Calibration_Start(_JobData* JData);

		void __fastcall HotChuck_Start_Temp(_JobData* JData);
		void __fastcall HotChuck_Stop_Temp (_JobData* JData);
		void __fastcall HotChuck_Calibration_Start(_JobData* JData);

		void __fastcall Record_TC(_JobData* JData);

		void __fastcall Emergency_TC_OFF(_JobData* JData);
        void __fastcall BL_Cooling_Check(_JobData* JData);
	private :

		bool Alarm_Limit_Temp_Flag;
		void __fastcall InterLock_Limit_Temp(_JobData* JData);
		
	public :

		__fastcall TclsTCSeq(int TCNum);
		__fastcall ~TclsTCSeq();

		__property double TargetTemp   = { read = m_TargetTemp , write = m_TargetTemp };

		__property double Process_Temp = { read = Get_Process_Temp };

		__property double Max_Temp     = { read = m_Max_Temp       };
		__property double Min_Temp     = { read = m_Min_Temp       };

		__property double Ambient_Temp = { read = m_Ambient_Temp   };

		__property String CHUCK_TYPE   = { read = m_Type           };

		__property bool   SAFTY_CHK    = { read = m_Safty_Chk      };
		__property E_RUN_MODE  MODE    = { read = RUN_MODE         };
};
//---------------------------------------------------------------------------
//extern TclsTCSeq* TCSeq[MAX_TC];
#endif
