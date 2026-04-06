//---------------------------------------------------------------------------

#ifndef uLinearDriverH
#define uLinearDriverH
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------

#define PMACID          0
#define PCO_CTSTOMM     1/10000
//jhkim : 2005-0808 È®ÀÎ¿ä¸Á
#define PCO_MMTOCTS     10000

#define PCO_MAXSPEED    300
#define PCO_CTSTOANGLE  8600000

#define PCO_CTSTOUM     1/10
#define PCO_UMTOCTS     10
//---------------------------------------------------------------------------
class TLinearDriver
{
public :
	__fastcall TLinearDriver();
	__fastcall ~TLinearDriver();

    void Move(int dwDevice, int Index, float pos);
    String retStrMove(int dwDevice, int Axis, float pos);
	void MoveR(int dwDevice, int Index, float pos);

    void Stop(int dwDevice, int Index);

	bool Open(int dwNumber);
	bool Close(int dwDevice);


    void Speed(int dwDevice, int Index, float Speed);
    void swNLimit(int dwDevice, int Index, float pos);
    void swPLimit(int dwDevice, int Index, float pos);

	void AccTime(int dwDevice, int Index, float acTime);
	String Command(int dwDevice, String pcmd);
    String ReadlpFormat(int dwDevice, int Index);
	float  Readlp(int dwDevice, int Index);
    float  ReadCts(int dwDevice, int Index);
    void CMoveP(int dwDevice, int Index);
    void CMoveN(int dwDevice, int Index);
    String retStrCMoveP(int dwDevice, int Index);
    String retStrCMoveN(int dwDevice, int Index);

    /* Axis Status */
    bool IsHome(int dwDevice, int Index);
    bool OnSwPLimit(int dwDevice, int Index);
    bool OnSwNLimit(int dwDevice, int Index);

    /* Coordinate  */
    bool IsRunning(int dwDevice, int nCoordinate);
    bool OnRunningError(int dwDevice, int nCoordinate);
    bool OnAmpFaultError(int dwDevice, int nCoordinate);

    void ExeMotion(int dwDevice, int nCoordinate, int MotionPlg);
    void ExeMotion(int dwDevice, int nCoordinate, int QVar, float Pos, int MotionPlg);
    bool ChkHome(int dwDevice, int Index);

    float CtsToMM(float cts);
    float MMToCts(float cts);
    float CtsToUM(float cts);
    float UMToCts(float cts);

    bool IsPLCRun(int dwDevice);
    void EncoderFollow(int dwDevice, int Index, int OnOff);
    bool OnError(int dwDevice, int Index);
    bool AmpFault(int dwDevice, int Index)      ;
	bool FollowingError(int dwDevice, int Index);
    bool OpenLoop(int dwDevice, int Index)      ;
    float GetSpeed(int dwDevice, int Index);

    // 2005.02.11   , JHCho
	String ReadlpAngle(int dwDevice, int Index);
	float AngleToCts(float Angle);
    float CtsToAngle(float cts)  ;
    // 2005.6.22 jkpark
    void SaveLog(String tmp);
    void SaveLog(int Index, String tmp);
	bool Inposition(int dwDevice, int Index);
	bool DesiredVelocity(int dwDevice, int Index);

};
//---------------------------------------------------------------------------
extern TLinearDriver *LinearDriver;
//---------------------------------------------------------------------------
#endif
