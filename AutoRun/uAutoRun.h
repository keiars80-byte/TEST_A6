//---------------------------------------------------------------------------

#ifndef uAutoRunH
#define uAutoRunH
//---------------------------------------------------------------------------
#include "uJobDataList.h"
//---------------------------------------------------------------------------

class _AutoRun
{
	private :
		void _fastcall AutoRunSeq(_JobData* Data);
		void _fastcall ModeLoading(_JobData* Data);
		void _fastcall ModeUnloading(_JobData* Data);
		void _fastcall ModeExchange(_JobData* Data);
		void _fastcall ModeAlign(_JobData* Data);
		void _fastcall ModeVCR(_JobData* Data);
		void _fastcall ModeRecovery(_JobData* Data);
		void _fastcall ModeUnloadRecovery(_JobData* Data);

		void _fastcall UnloadTimeout(_JobData* Data);

        //HEEHO : 20210507 : TESTER FDC
		void _fastcall ModeTFDC(_JobData* Data);

//		void SetGlassInfo(String Type);
		bool DummyCheck(String GlassID);           // Shinbh 2000820 	:	[Add] Glass ID DummyGlass Skip

	public :

		_AutoRun();
		~_AutoRun();

		int ProcessTrackingData;
		String m_PPIDNum;            //분판 구분 변수
		String GlassType;
        void SetGlassInfo(String Type);
		void MachineStatusSend();

		void CIMKInterlockCheck();		//jeonjaehoon 20171212 : CIM Interlock add

		int MMGCount;

		bool RecovyModeFlag ;

};
//---------------------------------------------------------------------------
extern _AutoRun* AutoRun;
//---------------------------------------------------------------------------
#endif
