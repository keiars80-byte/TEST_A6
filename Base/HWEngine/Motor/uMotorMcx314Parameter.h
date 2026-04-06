//---------------------------------------------------------------------------

#ifndef uMotorMcx314ParameterH
#define uMotorMcx314ParameterH
//---------------------------------------------------------------------------

enum _DrvMode    { drvNone = 0x00, drvLine   = 0x01, drvFullS  = 0x02,
                   drvSubS = 0x04
                 };

enum _Coordinate { cooNone = 0x00, cooPulse  = 0x01, cooMM     = 0x02,
                   cooInch = 0x04, cooRadian = 0x08, cooMicron = 0x10
                 };

enum _DecMode    { decNone   = 0x00, decEqual = 0x01, decIndividual = 0x02,
                   decManual = 0x04
                 };                                         // 가감속 모드 - 생각중

enum _LimitMode  { limNone = 0x00, limPositive = 0x01, limNegative = 0x02};

enum _Home       { homNone  = 0x00, homPrepare = 0x01, homError  = 0x02,
                   homStep1 = 0x11, homeStep2  = 0x12, homeStep3 = 0x14, homeStep4 = 0x18,
                   homEnd   = 0x80, homIng     = 0x10
                 };

enum _Axis       { axis_1  = 0x01 , axis_2 = 0x02, axis_3 = 0x04, axis_4 = 0x08 };

enum _BoganAxis  { bogAxis1 = 0x00, bogAxis2 = 0x01, bogAxis3 = 0x02, bogAxis4 = 0x03 };

enum _BoardType  { brdISA = 0, brdPCI = 1, brdNone = -1 };

// JJangse 2018.06.18 : ProbePin XY Limit On/Off Change
enum _HLimitType { HLimitModeOff = 0, HLimitModeOn = 1 };
enum _PulseMode  { PulseModeOff = 0, PulseModeOn = 1};
//----------------------------------------------------

enum _EdgeType { edgeNone = 0, edgeX = 1, edgeY = 2 };


class TMotorMcx314Parameter
{
private :


public :
	// Mode  설정
	_DrvMode      DrvMode;     ///< 직선,S가감속 모드
	_Coordinate   Coordinate;  ///< 좌표계
    _DecMode      DecMode;     ///< 감속 모드
    _LimitMode    LimitMode;   ///< Limit 사용여부
	_Home         Home;
	_BoardType    BoardType;
	_HLimitType	  HLimitType;	// JJangse 2018.06.18 : ProbePin XY Limit On/Off Change
	_EdgeType     EdgeType;
	_PulseMode	  PulseMode;
    // Axis Parameter
	String Name;               ///< Axis Name
    long   Addr;               ///< Address
	_Axis  Axis;               ///< Axis
	int    IcNo;
	float  PulsePCoordinate;   ///< Pulse / Coordinate
	float  EncoderPCoordinate;

    float  DecPos;             ///< Manual 감속 위치
    float  ComP;               ///< Positive Limit Position
    float  ComN;               ///< Negative Limit Position
    float  AccTime, DecTime;   ///< 가감속 설정값

    float  SV;
    float  V;
    float  MaxV;
    float  MaxSV;

    float  HomeV;
    float  HomeAcc;
    float  HomeSV;

    float  tmpV;
    float  tmpAcc;
    float  tmpSV;
    float  tmpDec;

    bool   DataBackup;

    float  JogV;
    float  JogVHigh;
	float  JogVLow;

    float  PreHomeV;

    int    HomeSEQ;
    int    RealEdgeSensor;
	int    TegEdgeSensor;

	String PositionFormat;

	bool   Enabled; // Kevin add : to check enable status.


public :

	TMotorMcx314Parameter();
	~TMotorMcx314Parameter();

    // Pulse를 사용단위에 맞도록 변환 하는 함수
	float PulseToMM(long  pulse);        ///< Pulse를 mm으로 변환
    long  MMToPulse(float mm);           ///< mm를 Pulse로 변환

    float PulseToMicron(long  pulse);    ///< Pulse를 mm으로 변환
    long  MicronToPulse(float mm);       ///< mm를 Pulse로 변환

    float EncoderToMM(long  pulse);      ///< Pulse를 mm으로 변환
    long  MMToEncoder(float mm);         ///< mm를 Pulse로 변환

    float EncoderToMicron(long  pulse);  ///< Pulse를 mm으로 변환
    long  MicronToEncoder(float mm);     ///< mm를 Pulse로 변환

    float PulseToInch(long pulse);       ///< Pulse를 inch으로 변환
    long  InchToPulse(float inch);       ///< inch를 Pulse로 변환
    float PulseToRadian(long pulse);     ///< Pulse를 각도로 변환
    float EncoderToRadian(long pulse);   ///< Pulse를 각도로 변환
    long  RadianToEncoder(float Radian); ///< 각도를 Pulse로 변환

    long  RadianToPulse(float Radian);   ///< 각도를 Pulse로 변환
    float PulseToCoordinate(long pos);   ///< Pulse를 지정된 좌표계로 변환
    float EncoderToCoordinate(long pos);
    long  CoordinateToPulse(float pos);  ///< 좌표계의 위치값을 Pulse로 변환
    int   BoganAxis();
    void  Backup();
    void  Restore();


};
//---------------------------------------------------------------------------
#endif
