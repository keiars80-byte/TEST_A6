
/*--------------------------------------------------------
    JHCho : 2003-02-07 , 조준회
    mcx314 Class Library Ver 2.0
--------------------------------------------------------*/
union  mcxWR0
{

    unsigned int Data;

    struct
    {
        unsigned bCommand   : 6; // Command
        unsigned reserved1  : 2; // Reserved
        unsigned bAxis      : 4; // Axis Define
        unsigned rserved2   : 3;
        unsigned bReset     : 1;

    } Write;
} ;

union  mcxWR1
{

    unsigned int Data;

    struct
    {
        unsigned bIn1L   : 1;  // Stop입력신호 사용 , 1 = 사용
        unsigned bIn1E   : 1;  // 0 : Low Stop, 1 : Hi Stop
        unsigned bIn2L   : 1;  // Stop입력신호 사용 , 1 = 사용
        unsigned bIn2E   : 1;  // 0 : Low Stop, 1 : Hi Stop
        unsigned bIn3L   : 1;  // Stop입력신호 사용 , 1 = 사용
        unsigned bIn3E   : 1;  // 0 : Low Stop, 1 : Hi Stop
        unsigned bIn4L   : 1;  // Stop입력신호 사용 , 1 = 사용
        unsigned bIn4E   : 1;  // 0 : Low Stop, 1 : Hi Stop
        unsigned bInt    : 1;  // Interrupt 발생
        unsigned bPulseGeComN   : 1;  // Pulse <= Counter
        unsigned bPulseGComN    : 1;  // Pulse < Counter
        unsigned bPulseLeComP   : 1;  // Pulse >= Counter
        unsigned bPulseLComP    : 1;  // Pulse > Counter
        unsigned bCEnd     : 1;     // 정속주행중 pulse 종료
        unsigned bCSTA     : 1;     // 정속지역에서 Pluse 출력 개시
        unsigned bDEnd     : 1;     // 주행 종료
    } Write;
} ;

union  mcxWR2
{

    unsigned int Data;

    struct
    {
        unsigned bSwLimitP      : 1;    // S/W Limit Positive
        unsigned bSwLimitN      : 1;    // S/W Limit Negative
        unsigned bHwLimitMode   : 1;    // 0 : 즉시정자, 1 : 감속Stop
        unsigned bHwLimitLevelP : 1;    // 0 : Active, 1 : Hi Active
        unsigned bHwLimitLevelN : 1;    // 0 : Active, 1 : Hi Active
        unsigned bSwComMode     : 1;    // 0 : 논리Position , 1 : 실제Position
        unsigned bPulseMode     : 1;    // 0 : 독립 2펄스 , 1 : 1:1 펄스 방식
        unsigned bPulseLevel    : 1;    // 0 : 정논리 , 1 : 부논리
        unsigned bDirLevel      : 1;    // 출력 신호의 논리 레벨설정
        unsigned bPinMode       : 1;    // Encoder 신호 0 : 2상,1 : Up/Down 펄스
        unsigned bPin           : 2;    // 2상 펄스의 분주비
        unsigned bAlarmLevel    : 1;    // 0 : Low Active , 1 : Hi Active
        unsigned bAlarm         : 1;    // 0 : Alarm 사용 , 1 : Alarm 사용안함
        unsigned bInPosLevel    : 1;    // 0 : Low Active , 1 : Hi Active
        unsigned bInPos         : 1;    // 0 : 무효 , 1 : 유효

    } Write;
} ;

union  mcxWR3
{

    unsigned int Data;

    struct
    {
        unsigned bMANLD          : 1;    // 감속모드 0: 자동, 1: manual
        unsigned bDSENSE         : 1;    // 0 : 감속 = 가속 , 1: 별도 감속
        unsigned bSACC           : 1;    // 0 : 직선 가감속, 1 : S가감속사용,
        unsigned bEXOP           : 2;    // 0 : Active, 1 : Hi Active
        unsigned bOUTSL          : 1;    // 0 : 범용출력 , 1 : Drive 상태출력
        unsigned bOUT4           : 1;    // 범용출력 Out
        unsigned bOUT5           : 1;    // Drive상태 출력시 주의
        unsigned bOUT6           : 1;    //
        unsigned bOUT7           : 1;    //
        unsigned bReserved       : 4;    // 사용안함

    } Write;
} ;

union  mcxWR4
{

    unsigned int Data;

    struct
    {
        unsigned bXOUT1           : 1;
        unsigned bXOUT2           : 1;
        unsigned bXOUT3           : 1;
        unsigned bXOUT4           : 1;

        unsigned bYOUT1           : 1;
        unsigned bYOUT2           : 1;
        unsigned bYOUT3           : 1;
        unsigned bYOUT4           : 1;

        unsigned bZOUT1           : 1;
        unsigned bZOUT2           : 1;
        unsigned bZOUT3           : 1;
        unsigned bZOUT4           : 1;

        unsigned bUOUT1           : 1;
        unsigned bUOUT2           : 1;
        unsigned bUOUT3           : 1;
        unsigned bUOUT4           : 1;
    } Write;
} ;


union  mcxWR5
{

    unsigned int Data;

    struct
    {
        unsigned bAxis1  : 2;
        unsigned bAxis2  : 2;
        unsigned bAxis3  : 2;
        unsigned bBlank1 : 2;
        unsigned bLSPD   : 2;
        unsigned bBlank2 : 1;
        unsigned bCMPLS  : 2;
        unsigned bBlank3 : 1;
        unsigned bBPINT  : 2;
    } Write;
} ;


union  mcxRR0
{

    unsigned int Data;

    struct
    {
        unsigned bXDrv           : 1;    // 드라이브 상태 표기 0, 종료, 1 Drive
        unsigned bYDrv           : 1;    //
        unsigned bZDrv           : 1;    //
        unsigned bUDrv           : 1;    //

        unsigned bXErr           : 1;    // Error 상태
        unsigned bYErr           : 1;    //
        unsigned bZErr           : 1;    //
        unsigned bUErr           : 1;    //

        unsigned bIDrv           : 1;    // 보간 상태 1 = 보간
        unsigned bCNext          : 1;    // 다음 보간명령 기입 가능 상태
        unsigned bZone           : 2;    // 원호보간 상태
        unsigned bBPSC           : 2;    // 비트패턴 보간의 Stack Counter
        unsigned bReserved       : 1;

    } Read;
} ;

union  mcxRR1
{

    unsigned int Data;

    struct
    {
        unsigned bCMPP           : 1;    // 드라이브 상태 표기 0, 종료, 1 Drive
        unsigned bCMPM           : 1;    //
        unsigned bASND           : 1;    // 1 = 가속드라이브중
        unsigned bCNST           : 1;    // 1 = 정속드라이브중
        unsigned bDSND           : 1;    // 1 = 감속드라이브중
        unsigned bAASND          : 1;    // S가감속중에 가가속중
        unsigned bACNST          : 1;    // S가감속중에 가/감속도 정속
        unsigned bADSND          : 1;    // S가감속중에 가감속중
        unsigned bIN1            : 1;    // 1 : 외부 Stop 신호에 의해 Stop
        unsigned bIN2            : 1;    //
        unsigned bIN3            : 1;    //
        unsigned bIN4            : 1;    //
        unsigned bLMTP           : 1;    // 1 : Positive Limit
        unsigned bLMTN           : 1;    // 1 : Negative Limit
        unsigned bALARM          : 1;    // 1 : Servo Alarm
        unsigned bEMG            : 1;    // 1 : Negative Limit
    } Read;
} ;

union  mcxRR2
{

    unsigned int Data;

    struct
    {
        unsigned bSLMTP           : 1;    // 1 = S/W Limit On
        unsigned bSLMTN           : 1;    //
        unsigned bHLMTP           : 1;    // 1 = H/W Limit On
        unsigned bHLMTN           : 1;    //
        unsigned bALARM           : 1;    // 1 = Alarm On
        unsigned bEMG             : 1;    // 1 = EMG On
    } Read;
} ;

union  mcxRR3
{

    unsigned int Data;

    struct
    {
        unsigned bPULSE           : 1;    // 1 = S/W Limit On
        unsigned bPulseGeComN     : 1;    //
        unsigned bPulseLComN      : 1;    // 1 = H/W Limit On
        unsigned bPulseLComP      : 1;    //
        unsigned bPulseGeComP     : 1;    // 1 = Alarm On
        unsigned bCEND            : 1;    // 정속지역으로 Pulse 출력 종료
        unsigned bCSTA            : 1;    // 정속지역으로 Pulse 출력 개시
        unsigned bDEND            : 1;    // Drive 종료
    } Read;
} ;

//zzangmin modify
union  mcxRR4
{
    unsigned int Data;
    struct
    {
        unsigned bXIN0           : 1;    // 1 = 범용입력
        unsigned bXIN1           : 1;    // 1 = 범용입력
        unsigned bXIN2           : 1;    // 1 = 범용입력
        unsigned bXIN3           : 1;    // 1 = 범용입력
        unsigned bXExP           : 1;    // 1 = 범용입력
        unsigned bXExN           : 1;    // 1 = 범용입력
        unsigned bXInP           : 1;    // 1 = 범용입력
        unsigned bXALM           : 1;    // 1 = 범용입력
        unsigned bYIN0           : 1;    // 1 = 범용입력
        unsigned bYIN1           : 1;    // 1 = 범용입력
        unsigned bYIN2           : 1;    // 1 = 범용입력 // edge 1
        unsigned bYIN3           : 1;    // 1 = 범용입력 // edge teg
        unsigned bYExP           : 1;    // 1 = 범용입력
        unsigned bYExN           : 1;    // 1 = 범용입력
        unsigned bYInP           : 1;    // 1 = 범용입력
        unsigned bYALM           : 1;    // 1 = 범용입력
    } Read;
} ;

//zzangmin modify
union  mcxRR5
{
    unsigned int Data;
    struct
    {
        unsigned bZIN0           : 1;    // 1 = 범용입력
        unsigned bZIN1           : 1;    // 1 = 범용입력
        unsigned bZIN2           : 1;    // 1 = 범용입력
        unsigned bZIN3           : 1;    // 1 = 범용입력
        unsigned bZExP           : 1;    // 1 = 범용입력
        unsigned bZExN           : 1;    // 1 = 범용입력
        unsigned bZInP           : 1;    // 1 = 범용입력
        unsigned bZALM           : 1;    // 1 = 범용입력
        unsigned bUIN0           : 1;    // 1 = 범용입력
        unsigned bUIN1           : 1;    // 1 = 범용입력
        unsigned bUIN2           : 1;    // 1 = 범용입력 // edge 1
        unsigned bUIN3           : 1;    // 1 = 범용입력 // edge teg
        unsigned bUExP           : 1;    // 1 = 범용입력
        unsigned bUExN           : 1;    // 1 = 범용입력
        unsigned bUInP           : 1;    // 1 = 범용입력
        unsigned bUALM           : 1;    // 1 = 범용입력
    } Read;
} ;

