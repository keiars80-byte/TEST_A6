//---------------------------------------------------------------------------

#ifndef uAutoLinearH
#define uAutoLinearH
//---------------------------------------------------------------------------
#include "uJobDataList.h"
//---------------------------------------------------------------------------

enum _MoveAction  {mvaNone, mvaDontMove, mvaPosition};

struct _LinMovePos
{
	float FLX,FRX,FY;
	float RLX,RRX,RY;
};

struct _LinFollow
{
	float Head[10];

	_LinFollow()
	{
		for( int i = 0; i < 10; i++ )
		{
			Head[i] = 0;
		}
	};
};

struct _LinSpeed
{
	String s_Head[10];
	_LinSpeed()
	{
		for( int i =0; i<10 ; i++)
		{
			s_Head[i]=0;
		}
	};
};

// Kevin Add : Linear Distance
struct S_LinDistance
{
	float FL;
	float FR;
	float FG;
	float RL;
	float RR;
	float RG;
};

//---------------------------------------------------------------------------

class _AutoLinear
{
    private :

		String m_gid, m_lid;
		int m_RepeatCnt;
		_LinMovePos LinMovePos;

		bool ODTFlag; // Kevin add 2014.11.12 : ODT time add( 순간정전시 반복 체크 시간 추가 )
		bool DCP_POWERFlag;

		int m_ResetCount;

		// 180509 Tester Communication Modify
		String sLotCode;
		//

    private :

		void _fastcall GetLinearMovePos  (_JobData *Data, _LinMovePos &Pos);
//		void PowerAllOff();
		void _fastcall PowerAllOff(_JobData *Data);

       	bool CheckEMGOn(String &Code);
    	bool LinearMoveCheck(_JobData *Data, String &Code);
		bool LinearMoveCheck(_JobData *Data, String &Code, _LinMovePos &LinPos);

		// Kevin Add : Linear Distance
		void  __fastcall LinearDistanceCalculation(_JobData *Data);
		void  __fastcall LinearDistanceLoad();
		float __fastcall MicroMToKM(float Value);

		// JJangse 2018.06.30 : Linear AmpError
		void LinearPowerOff();

	private :

		void _fastcall MoveLinearAll(_JobData *Data);
		void  _fastcall MoveLinearAllSubSite(_JobData *Data);

		void _fastcall AllProbeCardUpSeparate(_JobData *Data);
		void _fastcall AllProbeCardUpReady(_JobData *Data);

		void _fastcall FLFocusReady(_JobData *Data);
		void _fastcall FRFocusReady(_JobData *Data);
		void _fastcall RLFocusReady(_JobData *Data);
		void _fastcall RRFocusReady(_JobData *Data);

		void _fastcall FLContact(_JobData *Data);
		void _fastcall FRContact(_JobData *Data);
		void _fastcall RLContact(_JobData *Data);
		void _fastcall RRContact(_JobData *Data);

		void _fastcall FLContactReady(_JobData *Data);
		void _fastcall FRContactReady(_JobData *Data);
		void _fastcall RLContactReady(_JobData *Data);
		void _fastcall RRContactReady(_JobData *Data);

		void _fastcall FLSeparate(_JobData *Data);
		void _fastcall FRSeparate(_JobData *Data);
		void _fastcall RLSeparate(_JobData *Data);
		void _fastcall RRSeparate(_JobData *Data);

		void _fastcall FLReady(_JobData *Data);
		void _fastcall FRReady(_JobData *Data);
		void _fastcall RLReady(_JobData *Data);
		void _fastcall RRReady(_JobData *Data);

		void _fastcall FRTipMotorDefault(_JobData *Data);
		void _fastcall RRTipMotorDefault(_JobData *Data);

		void _fastcall EMGCheck(_JobData *Data);
		void _fastcall ProgramStartPowerOnInit(_JobData *Data);
		void _fastcall PowerOnInit(_JobData *Data);
		void _fastcall PowerOffInit(_JobData *Data);
		void _fastcall SemiAutoRun(_JobData *Data);
		void _fastcall NaviCalculation(_JobData *Data);
		void _fastcall NaviCalculationDev(_JobData *Data);
		void _fastcall AmpCheck(_JobData *Data) ;

		void _fastcall BuzzerTowerAlarm(_JobData *Data);
		void _fastcall BuzzerTowerMaint(_JobData *Data);
		void _fastcall BuzzerTowerIdle(_JobData *Data);
		void _fastcall BuzzerTowerRun(_JobData *Data);
		void _fastcall BuzzerTowerPause(_JobData *Data);
		void _fastcall BuzzerTowerCIMMessage(_JobData *Data);
		// JJangse 2019.05.23 : Warning Buzzer Modify
		void _fastcall BuzzerTowerWaring(_JobData *Data);

		// 180506 fixed by JJangse
		void _fastcall BuzzerTowerOnline(_JobData *Data);
		void _fastcall BuzzerTowerOffline(_JobData *Data);

		void _fastcall LinearReset(_JobData *Data);    //jeonjaehoon 20171115 : Linear amp Reset
        void  _fastcall ResetLinearPLC(_JobData *Data);
		void  _fastcall ResetEMG(_JobData *Data);

		void  _fastcall ResetAlarm(_JobData *Data);

		void __fastcall SetIO(String sIOName, int nSet);

	public  :
		_AutoLinear();
		~_AutoLinear();

		// Kevin Add : Linear Distance
		S_LinDistance s_LinDistance;
		S_LinDistance s_LinDistance_Old;

		bool CheckFLContact();
		bool CheckFRContact();
		bool CheckRLContact();
		bool CheckRRContact();

		bool CheckFLHeadSafty();
		bool CheckFRHeadSafty();
		bool CheckRLHeadSafty();
		bool CheckRRHeadSafty();

		// Kevin modify 2014.04.03 : Loading / Unloading Position change
		bool CheckGantryLoadingSafty();

    	/**
    		@brief probe card 가 contact 상태인지 확인
			@return Code alarm code 반환
    	*/
    	bool CheckProbeCardContact(String &Code);
    	bool CheckProbeCardPLimit(String &Code);

		bool HomeCheck();
		void FollowCheck();
		void SpeedCheck();      //Shinbh	20200819	:	Linear Speed Check
		bool ChkTypeStr(Variant var);

		_LinFollow LinFollow;
		_LinSpeed LinSpeed; 	//Shinbh	20200819	:	Linear Speed Check

		String SplashMsg;
		String AmpAlarm();

		String AmpAlarmOpenloop();
		String AmpAlarmfollowing();
		String AmpAlarmAmpfault();

		bool CheckDoorOpen(String &Code);

		bool IsMovingLinear();

		bool RuningPowerOn_Flag;		//Shinbh 20200716	:	RuningPowerOn Flag  (for EMSInterlock Check)

		void CheckLinearPosition();     //Shinbh 20200819	:	Linear Position Check (FDC)

		__property int REPEAT_COUNT = { read = m_RepeatCnt };
		__property int SET_IO[String] = { write = SetIO };

};
extern _AutoLinear *AutoLinear;
#endif
