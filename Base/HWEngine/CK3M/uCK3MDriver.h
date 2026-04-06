// ---------------------------------------------------------------------------

#ifndef uLinearDriverH
#define uLinearDriverH
// ---------------------------------------------------------------------------
// #include "PowerPmacRuntime.h"
#include "PowerPmacDef.h"
#include "PowerPmac.h"

// ---------------------------------------------------------------------------

#define PMACID          0
#define PCO_CTSTOMM     1/10000
// jhkim : 2005-0808 È®ÀÎ¿ä¸Á
#define PCO_MMTOCTS     10000

#define PCO_MAXSPEED    300
#define PCO_CTSTOANGLE  8600000

#define PCO_CTSTOUM     1/10
#define PCO_UMTOCTS     10

// ---------------------------------------------------------------------------
class TCK3MDriver {
private:
	int OpenDeviceID;
	String IPAddress;

public:
	__fastcall TCK3MDriver();
	__fastcall ~TCK3MDriver();

	void Move(int Index, int pos);
	String retStrMove(int dwDevice, int Axis, float pos);
	void MoveR(int dwDevice, int Index, float pos);

	void Stop(int Index);

	bool Open(int dwNumber);
	bool Close(int dwDevice);

	void Speed(int Index, float Speed);
	void swNLimit( int Index, float pos);
	void swPLimit( int Index, float pos);

	void AccTime(int Index, int acTime);
	String Command(AnsiString pcmd);
	String ReadlpFormat(int Index);
	float Readlp(int Index);
	float ReadCts(int Index);
	void CMoveP(int Index);
	void CMoveN(int Index);
	String retStrCMoveP(int dwDevice, int Index);
	String retStrCMoveN(int dwDevice, int Index);

	/* Axis Status */
	bool IsHome( int Index);
	bool OnSwPLimit( int Index);
	bool OnSwNLimit( int Index);

	/* Coordinate */
	bool IsRunning(int dwDevice, int nCoordinate);
	bool OnRunningError(int dwDevice, int nCoordinate);
	bool OnAmpFaultError(int dwDevice, int nCoordinate);

	void ExeMotion(int dwDevice, int nCoordinate, int MotionPlg);
	void ExeMotion(int dwDevice, int nCoordinate, int QVar, float Pos,
		int MotionPlg);
	bool ChkHome(int Index);

	float CtsToMM(float cts);
	float MMToCts(float cts);
	float CtsToUM(float cts);
	float UMToCts(float cts);

	bool IsPLCRun();
	void EncoderFollow(int dwDevice, int Index, int OnOff);
	bool OnError(int dwDevice, int Index);
	bool AmpFault(int Index);
	bool FollowingError(int Index);
	bool OpenLoop(int Index);
	float GetSpeed(int Index);
	float GetPosError(int Index); //cglim 20220923

	// 2005.02.11   , JHCho
	String ReadlpAngle(int dwDevice, int Index);
	float AngleToCts(float Angle);
	float CtsToAngle(float cts);
	// 2005.6.22 jkpark
	void SaveLog(String tmp);
	void SaveLog(int Index, String tmp);
	bool Inposition(int Index);

	String GetMotorStatus(AnsiString pcmd) ;
	DWORD LoadSystem();

};

// ---------------------------------------------------------------------------
extern TCK3MDriver *CK3MDriver;
// ---------------------------------------------------------------------------
#endif
