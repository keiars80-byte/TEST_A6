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
	float FCX,RCX;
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
	float FC;
	float FR;
	float FG;
	float RL;
	float RC;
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
		int m_OpenloopReCount;
		int m_followingReCount;
		int m_AmpfaultReCount;
		int m_I2TReCount;	// JJangse 2018.11.02 : I2T pewin32pro error check


		String sCmrName;


    private :

		void _fastcall GetLinearMovePos  (_JobData *Data, _LinMovePos &Pos);

       	bool CheckEMGOn(String &Code);
    	bool LinearMoveCheck(_JobData *Data, String &Code);
		bool LinearMoveCheck(_JobData *Data, String &Code, _LinMovePos &LinPos);

		// Kevin Add : Linear Distance
		void  __fastcall LinearDistanceCalculation(_JobData *Data);
		void  __fastcall LinearDistanceLoad();
		float __fastcall MicroMToKM(float Value);


	private :

		void _fastcall MoveLinearAll(_JobData *Data);
		void  _fastcall MoveLinearAllSubSite(_JobData *Data);

		void _fastcall AllProbeCardUpSeparate(_JobData *Data);
		void _fastcall AllProbeCardUpReady(_JobData *Data);

		void _fastcall FLFocusReady(_JobData *Data);
		void _fastcall FCFocusReady(_JobData *Data);
		void _fastcall FRFocusReady(_JobData *Data);
		void _fastcall RLFocusReady(_JobData *Data);
		void _fastcall RCFocusReady(_JobData *Data);
		void _fastcall RRFocusReady(_JobData *Data);

		void _fastcall FLContact(_JobData *Data);
		void _fastcall FCContact(_JobData *Data);
		void _fastcall FRContact(_JobData *Data);
		void _fastcall RLContact(_JobData *Data);
		void _fastcall RCContact(_JobData *Data);
		void _fastcall RRContact(_JobData *Data);

		//leejk add:pin pressure
//		void _fastcall PINPRESSUREFLContact(_JobData *Data);
//		void _fastcall PINPRESSUREFCContact(_JobData *Data);
//		void _fastcall PINPRESSUREFRContact(_JobData *Data);
//		void _fastcall PINPRESSURERLContact(_JobData *Data);
//		void _fastcall PINPRESSURERCContact(_JobData *Data);
//		void _fastcall PINPRESSURERRContact(_JobData *Data);

		void _fastcall FLContactReady(_JobData *Data);
		void _fastcall FCContactReady(_JobData *Data);
		void _fastcall FRContactReady(_JobData *Data);
		void _fastcall RLContactReady(_JobData *Data);
		void _fastcall RCContactReady(_JobData *Data);
		void _fastcall RRContactReady(_JobData *Data);

		void _fastcall FLSeparate(_JobData *Data);
		void _fastcall FCSeparate(_JobData *Data);
		void _fastcall FRSeparate(_JobData *Data);
		void _fastcall RLSeparate(_JobData *Data);
		void _fastcall RCSeparate(_JobData *Data);
		void _fastcall RRSeparate(_JobData *Data);

		void _fastcall FLReady(_JobData *Data);
		void _fastcall FCReady(_JobData *Data);
		void _fastcall FRReady(_JobData *Data);
		void _fastcall RLReady(_JobData *Data);
		void _fastcall RCReady(_JobData *Data);
		void _fastcall RRReady(_JobData *Data);

		void _fastcall FLTipMotorDefault(_JobData *Data);
		void _fastcall FCTipMotorDefault(_JobData *Data);
		void _fastcall FRTipMotorDefault(_JobData *Data);
		void _fastcall RLTipMotorDefault(_JobData *Data);
		void _fastcall RCTipMotorDefault(_JobData *Data);
		void _fastcall RRTipMotorDefault(_JobData *Data);

		void _fastcall FLTipMotorAvoid(_JobData *Data);
		void _fastcall FRTipMotorAvoid(_JobData *Data);
		void _fastcall RLTipMotorAvoid(_JobData *Data);
		void _fastcall RRTipMotorAvoid(_JobData *Data);

		// JJangse 2018.10.17 : Pin Avoid For Search
		void _fastcall FLTipMotorPosMove(_JobData *Data);
		void _fastcall FCTipMotorPosMove(_JobData *Data);
		void _fastcall FRTipMotorPosMove(_JobData *Data);
		void _fastcall RLTipMotorPosMove(_JobData *Data);
		void _fastcall RCTipMotorPosMove(_JobData *Data);
		void _fastcall RRTipMotorPosMove(_JobData *Data);
		//

		void _fastcall EMGCheck(_JobData *Data);
		void _fastcall PowerOnInit(_JobData *Data);
		void _fastcall PowerOffInit(_JobData *Data);
		void _fastcall SemiAutoRun(_JobData *Data);
		void _fastcall NaviCalculation(_JobData *Data);
		void _fastcall NaviCalculationDev(_JobData *Data);
		void _fastcall AmpCheck(_JobData *Data) ;

		void _fastcall BuzzerTowerAlarm(_JobData *Data);
		void _fastcall BuzzerTowerWarning(_JobData *Data);
		void _fastcall BuzzerTowerOnline(_JobData *Data);
		void _fastcall BuzzerTowerOffline(_JobData *Data);
		void _fastcall BuzzerTowerMaint(_JobData *Data);
		void _fastcall BuzzerTowerIdle(_JobData *Data);
		void _fastcall BuzzerTowerRun(_JobData *Data);
		void _fastcall BuzzerTowerPause(_JobData *Data);
		void _fastcall BuzzerTowerCIMMessage(_JobData *Data);

		void _fastcall LinearReset(_JobData *Data);    //jeonjaehoon 20171115 : Linear amp Reset

		void _fastcall FLHeadAngleChange(_JobData *Data);
		void _fastcall FCHeadAngleChange(_JobData *Data);
		void _fastcall FRHeadAngleChange(_JobData *Data);
		void _fastcall RLHeadAngleChange(_JobData *Data);
		void _fastcall RCHeadAngleChange(_JobData *Data);
		void _fastcall RRHeadAngleChange(_JobData *Data);
		void _fastcall ALLHeadAngleChange(_JobData *Data);

		void _fastcall FLHeadAngleInit(_JobData *Data);
		void _fastcall FCHeadAngleInit(_JobData *Data);
		void _fastcall FRHeadAngleInit(_JobData *Data);
		void _fastcall RLHeadAngleInit(_JobData *Data);
		void _fastcall RCHeadAngleInit(_JobData *Data);
		void _fastcall RRHeadAngleInit(_JobData *Data);


		void _fastcall HeadAngleChangeAllTest(_JobData *Data); // jhcho

		// JJangse 2018.07.11 : Auto Positive Limit Setting (Camera,Porbe,Card_XY,Theta)
		void _fastcall AutoPLimitSetting(_JobData *Data);
		void _fastcall SteppingMotorStepOut(_JobData *Data);
		String SteppingMotorStepOutCheck();
		//----------------------------------------------------------------------

//		void _fastcall AutoScalePositionMove(_JobData *Data);

	public  :
		_AutoLinear();
		~_AutoLinear();

		// Kevin Add : Linear Distance
		S_LinDistance s_LinDistance;
		S_LinDistance s_LinDistance_Old;

		bool CheckFLContact();
		bool CheckFCContact();
		bool CheckFRContact();
		bool CheckRLContact();
		bool CheckRCContact();
		bool CheckRRContact();

		bool CheckFLHeadSafty();
		bool CheckFCHeadSafty();
		bool CheckFRHeadSafty();
		bool CheckRLHeadSafty();
		bool CheckRCHeadSafty();
		bool CheckRRHeadSafty();

		// JJangse 2018.08.13 : APC Data Report
		String CheckPositiveLimit(String CheckItem);
		String CheckNegativeLimit(String CheckItem);
		String CheckPrbNLimit(String CheckItem);
		String CheckPrbPLimit(String CheckItem);
		String CheckHeadTurn(String CheckItem);
		bool CheckEMO(String &Code);
		//----------------------------------------------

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

		void LinearPowerOff();	// JJangse 2018.06.28 : AmpFault Error

		bool ChkTypeStr(Variant var);
		void PowerAllOff();

		_LinFollow LinFollow;
		_LinSpeed LinSpeed;

		String SplashMsg;
		String AmpAlarm();
		String AmpAlarmRecheck();

		String AmpAlarmOpenloop();
		String AmpAlarmfollowing();
		String AmpAlarmAmpfault();
		String Pewin32ProI2TCheck();	// JJangse 2018.11.02 : I2T pewin32pro error check

		String sDate;
		String sTime;
		String sFilePath;

		bool CheckDoorOpen(String &Code);

		bool IsMovingLinear();
		void CheckLinearPosition();
		void SpeedCheck();

		bool RuningPowerOn_Flag;		//Shinbh 20200716	:	RuningPowerOn Flag  (for EMSInterlock Check)

		String GetHeadAngle( int iHead );

		__property int REPEAT_COUNT = { read = m_RepeatCnt };


};
extern _AutoLinear *AutoLinear;
#endif
