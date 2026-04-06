//---------------------------------------------------------------------------

#ifndef uAutoStageH
#define uAutoStageH

#include "uJobDataList.h"

//---------------------------------------------------------------------------
/**
	@brief Auto 동작중 stage 관련 부분
*/
enum _CLAMPTYPE { UP , DOWN, GUIDE_PUSH, ALIGN_PUSH, GUIDE_PULL, ALIGN_PULL, LDDOWN, UDUP};

class _AutoStage
{

private :
	String Name;
	double mdTactTimeStamp;
	bool m_bGlsExist;




private :
	/**
		@brief guide up 동작 함수
	*/

	void _fastcall ClampUp(_JobData *Data);

	void _fastcall UDClampUp(_JobData *Data);
	/**
		@brief guide down 동작 함수
	*/

	void _fastcall ClampDown(_JobData *Data);

	void _fastcall LDClampDown(_JobData *Data);
	/**
		@brief guide push 동작 함수
	*/

	void _fastcall GuidePush(_JobData *Data);
	/**
		@brief guide pull 동작 함수
	*/
	void _fastcall GuidePull(_JobData *Data);

	/**
		@brief align pin  push 동작 함수
	*/
	void _fastcall AlignPush(_JobData *Data);

	/**
		@brief align pin  pull 동작 함수
	*/
	void _fastcall AlignPull(_JobData *Data);

	/**
		@brief Stage 를 glass loading/unloading 위치까지 이동시키는 함수
		@see  MoveToLoadingPos
	*/

	void _fastcall MoveToLoadingPos(_JobData *Data);

	/**
		@brief Stage 를 glass 측정 위치까지 이동시키는 함수
		@see  MoveToLoadingPos

	*/
	void _fastcall MoveToTestingPos(_JobData *Data);

	/**
		@brief shutter open
	*/

	void _fastcall ShutterOpen(_JobData *Data);

	/**
		@brief shutter close
	*/

	void _fastcall ShutterClose(_JobData *Data);

	/**
		@brief prealign 함수
		@see  GuideUp, GuideDown ,GuidePush ,GuidePull, AlignerUp, AlignerDown ,AlignerPush ,AlignerPull
	*/
    void _fastcall PreAlign(_JobData *Data);

	/**
		@brief prealign 함수  Lift Up에 필요
		@see  GuideUp, GuideDown ,GuidePush ,GuidePull, AlignerUp, AlignerDown ,AlignerPush ,AlignerPull
	*/
	void _fastcall PreAlign2(_JobData *Data);

	void _fastcall PreAlign_Manual(_JobData *Data);


	void _fastcall ClampUp_Manual(_JobData *Data);
	void _fastcall GuidePush_Manual(_JobData *Data);
	void _fastcall AlignPush_Manual(_JobData *Data);
	bool CheckClampUp_Manual(String &Code);
	bool CheckGuidePush_Manual(String &Code);
	bool CheckAlignPush_Manual(String &Code);


	/**
		@brief Stage index motor 를 지정한 위치까지 이동 , servo on 동작 포함.
	*/
	void _fastcall MoveIndexMotor(_JobData *Data);
	void _fastcall MoveThetaMotor(_JobData *Data);

	void _fastcall RepeatIndexMotor(_JobData *Data);//jeonjaehoon 20200325 : repeat test

	/**
		@brief Vacuum on
	*/

	void _fastcall VacuumOn(_JobData *Data);
	void _fastcall VacuumOn_2(_JobData *Data);
	/**
		@brief Vacuum off
	*/

	void _fastcall VacuumOff(_JobData *Data);

	void _fastcall VacuumDestroyOn(_JobData *Data);
	void _fastcall VacuumDestroyOff(_JobData *Data);

	/**
		@brief Air blow
	*/

	void _fastcall VacuumBlowOn(_JobData *Data);


	void _fastcall VacuumBlowOff(_JobData *Data);

	/**
		@brief Servo on
		@see MoveIndexMotor
	*/
	void _fastcall ServoOn(_JobData *Data);

	/**
		@brief Servo off
		@see MoveIndexMotor
	*/
	void _fastcall ServoOff(_JobData *Data);

	void _fastcall GlassTransfer_After_Manual(_JobData *Data);

	/**
		@brief Lift up 동작 함수
	*/
	void _fastcall LiftUp(_JobData *Data);

	/**
		@brief Lift down 동작 함수
	*/
	void _fastcall LiftDown(_JobData *Data);

	/**
		@brief Lift Disable 동작 함수
	*/
	void _fastcall LiftDisable(_JobData *Data);

	/**
		@brief Lift Enable 동작 함수
	*/
	void _fastcall LiftEnable(_JobData *Data);

	void _fastcall LiftInit(_JobData *Data);

	void _fastcall MakeLoadReadyPos(_JobData *Data);
	void _fastcall MakeRunReadyPos(_JobData *Data);
	void _fastcall LiftMove(_JobData *Data);

	void _fastcall IonizerOn(_JobData* Data);
	void _fastcall IonizerOff(_JobData* Data);

	void _fastcall FFUOn(_JobData *Data);
	void _fastcall FFUOff(_JobData *Data);

	void _fastcall MachineLampOn(_JobData *Data);
	void _fastcall MachineLampOff(_JobData *Data);

	void _fastcall DoorLockFreeOn(_JobData *Data);
	void _fastcall DoorLockFreeOff(_JobData *Data);

	void _fastcall MaintModeChange(_JobData *Data);
	void _fastcall AutoModeChange(_JobData *Data);

	void _fastcall LightCurtainMuting_On(_JobData *Data);     					//Shinbh	20230418	:	[add] Light Curtain Muting Seq
	void _fastcall LightCurtainMuting_Off(_JobData *Data);	// Shinsw 2024.06.26 : [add] Light Curtain Muting Off Seq

	// Kevin Add 2015.01.14 : Sensor check add
	void _fastcall ChkCDA(_JobData* Data);
	void _fastcall ChkVAC(_JobData* Data);
	void _fastcall ChkVIS(_JobData* Data);
	void _fastcall ChkION(_JobData* Data);
	void _fastcall ChkISOLATOR(_JobData* Data);
	// Kevin Add 2015.07.09 : FFU check add
	void _fastcall ChkFFU(_JobData* Data);

	// Shinsw 2024.06.28 : Ionizer Interlock Alarm add.
	void _fastcall CheckIonizerInterlock(_JobData *Data);

	// Shinsw 2024.09.05 : CST Type 기준으로 Clamp Down
	void _fastcall ClampDown_Half(_JobData *Data);

	void _fastcall ClampStateCheck();

public :
	bool PreAlignFinished;


public  :
	_AutoStage();
	~_AutoStage();


public  :

	/**
		@brief linear 나 Stage index 가 이동 가능한 상태인지 확인,  lift,guide,aling pin up 상태 체크
		@return Code alarm code 반환
	*/

	bool CheckMoveSafe(String &Code);

	/**
		@brief robot arm sensor 확인
		@return Code alarm code 반환
	*/

	bool CheckRobotArmIn(String &Code);
 	bool CheckRobotArmIn();

	/**
		@brief Stage 에 Glass 가 있는지 확인
	*/

	int CheckGlassType();

	bool CheckGlassExist();
	bool CheckGlassExist_LiftUp();
	/**
		@brief Stage 에 Glass 가 있는지 없는지
	*/
	bool CheckGlassNotExist();
	bool CheckGlassNoExist_LiftUp();

	/**
		@brief Glass Slding
	*/
	bool CheckSldingGlass(String &Code);

	/**
		@brief Gide pin up check
		@return Code alarm code 반환		
	*/

	bool CheckClampUp(String &Code);

	/**
		@brief Gide pin down check
		@return Code alarm code 반환
	*/
	bool CheckClampDown(String &Code);

	/**
		@brief Gide pin push check
		@return Code alarm code 반환
	*/
	bool CheckGuidePush(String &Code);

	/**
		@brief Gide pin pull check
		@return Code alarm code 반환
	*/
	bool CheckGuidePull(String &Code);

	/**
		@brief Aligner push check
		@return Code alarm code 반환
	*/
	bool CheckAlignPush(String &Code);

	/**
		@brief Aligner pull check
		@return Code alarm code 반환
	*/
	bool CheckAlignPull(String &Code);

	/**
		@brief lift up check
		@return Code alarm code 반환
	*/
	bool CheckLiftUp(String &Code);

	/**
		@brief lift down check
		@return Code alarm code 반환
	*/
	bool CheckLiftDown(String &Code);

	bool CheckLiftEnable();

	bool CheckServoOn();
	bool CheckServoOff();

	/**
		@brief Stage 가 test position 에 있는지 확인
		@return Code alarm code 반환
	*/

	bool CheckTestingPos(String &Code);

	/**
		@brief Stage 가 Loading position 에 있는지 확인
		@return Code alarm code 반환
	*/
	bool CheckLoadingPos(String &Code);
	bool CheckLoadingReadyPos(String &Code);
	/**
		@brief Shutter close 상태 확인
		@return Code alarm code 반환
	*/
	bool CheckShutterClose(String &Code) ;

	/**
		@brief Shutter open 상태 확인
		@return Code alarm code 반환
	*/
	bool CheckShutterOpen(String &Code)  ;

	bool CheckVacuumOn(String &Code);
	bool CheckVacuumDestroy(String &Code);
	bool CheckVacuumOff(String &Code);
	bool CheckVacuumBlow(String &Code);

	bool CheckIonizerOn();

	// Kevin Add 2015.01.14 : Sensor check add
	bool CheckCDALimit(String &Code);
	bool CheckVACLimit(String &Code);
	bool CheckVISLimit(String &Code);
	bool CheckIONLimit(String &Code);

	// Kevin Add 2016.10.06 : Add Stage Pin Ionizer Alarm
	bool CheckIonizerCondition(String &Code); // Normal Close
	bool CheckIonizerIonLevel(String &Code);  // Normal Close
	bool CheckIonizerAlarm(String &Code);     // Normal Close

	bool CheckISOLATORLimit(String &Code);
	// Kevin Add 2015.07.09 : FFU check add
	bool CheckFFUAlarm(String &Code);

	
	/**
		@brief 6개의 glass check sensor 를 이용해서 glass 가 깨진 상태인지 확인
		@return Code alarm code 반환
	*/

	bool CheckGlassCrackUp(String &Code) ;
	bool CheckGlassCrackDown(String &Code);
	
	bool CheckStagePush(String &Code);
	bool CheckStagePull(String &Code);

	bool CheckLinearSafePos1(String &Code);
	bool CheckLinearSafePos2(String &Code);

	bool CheckRearGantry(String &Code);

	bool __fastcall CheckSaftyToMoveHead();  // Kevin add : to check Probe Pin position Safty

	bool IsMovingStage();

	void saveMCCLog(String ioName, String startMsg, String endMsg, bool &flag, bool &overallFlag, String &runningTime, TDateTime startTime);
	bool Clamp_Monitoring(_CLAMPTYPE Type);

	String MCC_Msg;

	_CLAMPTYPE  CLAMPTYPE;

	bool Guide_Flag[4];
	bool Guide_Half_Flag[4];
	bool Align_Flag[4];
	bool Align_Half_Flag[4];
	bool Guide_Push_Flag[4];
	bool Guide_Half_Push_Flag[4];
	bool Align_Push_Flag[4];
	bool Align_Half_Push_Flag[4];
	bool Guide_Pull_Flag[4];
	bool Guide_Half_Pull_Flag[4];
	bool Align_Pull_Flag[4];
	bool Align_Half_Pull_Flag[4];
};
//---------------------------------------------------------------------------
extern _AutoStage *AutoStage;
//---------------------------------------------------------------------------
#endif
