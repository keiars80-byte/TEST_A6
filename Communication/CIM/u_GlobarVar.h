//---------------------------------------------------------------------------

#ifndef u_GlobarVarH
#define u_GlobarVarH
#include <vcl.h>

const double DEF_ONE_HOUR = 0.041666666666666666666666666666667; // 1시간
const double DEF_ONE_MIN  = 0.000694444444444444444444444444444; // 1분
const double DEF_ONE_SEC  = 1.157407407407e-5;//1초
const double DEF_ONE_MILI = 1.1574074074074074074074074074074e-8;//1milisecond

//Space 를 반드시 붙여야 함 0x2053 word type땜시롱
const String MACHINE_START     = "S ";
const String MACHINE_STOP      = "O ";
const String MACHINE_PAUSE     = "P ";
const String MACHINE_RESUME    = "R ";
const String MACHINE_AUTO      = "A ";
const String MACHINE_MANUAL    = "M ";
const String MACHINE_RESET     = "E ";

// eip 관련 2019-06-22 jhcho------------
const String EQ_UPPER_ROOT  = "PD_01_02_01_toUpper";
const String EQ_UPPER_N1    = "ToUpperHS";
const String EQ_CONTACT_N1  = "ContactStateSignal";
const String EQ_CONTACT_N2  = "ContactPointState";

const String EQ_LOWER_ROOT  = "PD_01_02_01_toLower";
const String EQ_LOWER_N1    = "ToLowerHS";

const String RT_UPPER_ROOT  = "CS_01_01_01_toUpper";
const String RT_UPPER_N1    = "ToUpperHS";

const String RT_LOWER_ROOT  = "CS_01_01_01_toLower";
const String RT_LOWER_N1    = "ToLowerHS";

const String EQ_PREVIEW     = "PD_01_02_01_Preview";
const String RT_PREVIEW     = "CS_01_01_01_Preview";

const String HS_INFOR_N1    = "HSInformation";
const String DATA_N1        = "GlassData";
const String DATA_ASCII     = "ASCII";
const String DATA_INT       = "INT";
// -----------------------------------

const int MapsSection   = 0;
const int MapsPart      = 1;
const int MapsItem      = 2;
const int MapsDataType  = 3;
const int MapsStartAddr = 4;
const int MapsAddress   = 5;
const int MapsSize      = 6;
const int MapsRemark    = 7;
const int IDX_ALIVE     = 10;
const int IDX_EMG       = 11;
const int IDX_NET_READY = 12;
/*---------------------------------------------------------------------------
  Define Indexer control
//---------------------------------------------------------------------------*/
#define PORTNO_01         1
#define PORTNO_02         2
/*
  #define PORT_NONE         ""
  #define PORT_IDLE         "ID"
  #define PORT_WAIT         "WT"
  #define PORT_EMPTY        "EM"
  #define PORT_RESERVED     "RS"
  #define PORT_PAUSE        "PS"
  #define PORT_BUSY         "BS"
  #define PORT_ABORTED      "AB"
  #define PORT_CANCELED     "CN"
  #define PORT_COMPLETED    "CM"
  #define PORT_ERROR        "ER"
  #define PORT_NOTUSED      "NU"
  #define PORT_READY        "RD"
*/

#define CMD_START  0
#define CMD_STOP   1
#define CMD_PAUSE  2
#define CMD_RESUME 3
#define CMD_AUTO   4
#define CMD_MANUAL 5
#define CMD_RESET  6


#define  PORT_NONE        ''+''
#define  PORT_IDLE        'I'+'D'
#define  PORT_WAIT        'W'+'T'
#define  PORT_EMPTY       'E'+'M'
#define  PORT_RESERVED    'R'+'S'
#define  PORT_PAUSE       'P'+'S'
#define  PORT_BUSY        'B'+'S'
#define  PORT_ABORTED     'A'+'B'
#define  PORT_CANCELED    'C'+'N'
#define  PORT_COMPLETED   'C'+'M'
#define  PORT_ERROR       'E'+'R'
#define  PORT_NOTUSED     'N'+'U'
#define  PORT_READY       'R'+'D'

#define tPORT_NONE        0
#define tPORT_IDLE        1
#define tPORT_WAIT        2
#define tPORT_EMPTY       3
#define tPORT_RESERVED    4
#define tPORT_PAUSE       5
#define tPORT_BUSY        6
#define tPORT_ABORTED     7
#define tPORT_CANCELED    8
#define tPORT_COMPLETED   9
#define tPORT_ERROR       10
#define tPORT_NOTUSED     11
#define tPORT_READY       12

#define PROCE_None        0
#define PROCE_Initial     1
#define PROCE_Idle        2
#define PROCE_Setup       3
#define PROCE_Ready       4
#define PROCE_Executing   5
#define PROCE_Pause       6

#define ROBOT_None        0
#define ROBOT_Idle        1
#define ROBOT_Wait        2
#define ROBOT_Busy        3
#define ROBOT_Complete    4
#define ROBOT_Abnormal    5
#define ROBOT_Error       6

//---------- MOVE DATA DEFINE ---------------
#define COURSE_PORT       0x50
#define COURSE_STAGE      0x53
#define COURSE_BUFFER     0x42
#define COURSE_INITIAL    0x49
#define COURSE_NOTUSED    0x4E
#define COURSE_EXCHANG    0x58
#define COURSE_WAITPOS    0x57
#define COURSE_TESTPORT   0x54
#define COURSE_TESTST     0x74

//  #define PORT_01           0x31
//  #define PORT_02           0x32
#define PORT_ALL          0x54
#define DELIMITER         0x20

#define STEP_GET          0x47//wait pos
#define STEP_MOVE         0x4D
#define STEP_LAY          0x4C
#define STEP_ROTATE       0x52
//--------------------------------------------
#define TIME_1            0 //T1 ~T13
#define ROBOT_POSPORT1    'P'+'1'
#define ROBOT_POSPORT2    'P'+'2'
#define ROBOT_POSSTAGE    'S'+'1'
#define ROBOT_POSMOVING   'M'+'V'//Robot is moving
#define LowerArm          1
#define UpperArm          2
//------------------------ arm position value -------------------------------
#define Stretch_Up_Moving     0x1
#define Stretch_Up_Complete   0x2
#define Stretch_Down_Moving   0x4
#define Stretch_Donw_Complete 0x8
#define Stretching            0x10
#define Stretch_Complete      0x20
#define Folding               0x40
#define Fold_Complete         0x80
#define POS_ERROR             0x0
//------------------------ Refuse code  -------------------------------
#define RepeTition            0x5452
#define WorkDisable           0x4457
#define DataOmission          0x4F44

/*---------------------------------------------------------------------------
  INI Struct Type
//---------------------------------------------------------------------------*/

typedef struct TTIME_CHECK
{
    int TIME_VALUE;
    TDateTime TIME_SUM;
    TDateTime NowTime;
} TIME_CHK;

struct TINI_VALUE
{
    TIME_CHK T1;
    TIME_CHK T2;
    TIME_CHK T3;
    TIME_CHK T4;
    TIME_CHK T5;
    TIME_CHK T6;
    TIME_CHK T7;
    TIME_CHK T8;
    TIME_CHK T9;
    TIME_CHK T10;
    TIME_CHK T11;
    TIME_CHK T12;
    TIME_CHK T13;
    TIME_CHK T14;
    TIME_CHK T15;
};

struct TGLASS_DATA
{
    //T7.2
    String   H_PANELID          ;  //6   String   //String HPanelID     ;
    String   E_PANELID          ;  //6   String   //String EPanelID     ;
    String   PROCESSID          ;  //10  String   //String BatchID      ;
    String   PRODUCTID          ;  //10  String   //String ProdType     ;
    String   STEPID             ;  //6   String   //String ProdKind     ;
    String   BATCHID            ;  //6   String   //String DeviceID     ;
    String   PROD_TYPE          ;  //1   String   //String StepID       ;
    String   PROD_KIND          ;  //1   String   //String PPID         ;
    String   PPID               ;  //8   String   //WORD Thickness    ;
    String   FLOWID             ;  //2   String   //String InsFlag      ;
    short    PANEL_SIZE[2]      ;  //2   U2       //WORD PanelSize[4]    ;
    short    THICKNESS          ;  //1   U2       //String PanelPosition;
    String   COMP_COUNT         ;  //1   U2       //String Count1       ;
    short    PANEL_STATE        ;  //1   U2       //String Count2       ;
    String   READING_FLAG       ;  //1   String   //unsigned char Grade[6]        ;
    String   INS_FLAG           ;  //1   String   //String Comment      ;
    String   PANEL_POSITION     ;  //1   String   //WORD CompSize[2]    ;
    String   JUDGEMENT          ;  //2   String   //String ReadingFlag  ;
    String   CODE               ;  //2   String   //WORD PanelState   ;
    short    FLOW_HISTORY[14]   ;  //14  U1       //String Judgement    ;
    short    UNIQUEID[4]        ;  //2   U1       //String Code         ;
    String   COUNT1             ;  //1   String   //unsigned char RunLine[20]      ;
    String   COUNT2             ;  //1   String   //unsigned char UniqueID[4]     ;
    short    GRADE[4]           ;  //4   BOOL     //String PairHPanelID ;
    String   MULTI_USE          ;  //10  String   //String PairEPanelID ;
    short    GlassDataBitSignal ;  //2   BOOL     //unsigned char PairGrade[6]    ;
    String   PAIR_H_PANELID     ;  //6   String   //unsigned char PairUniqueID[4] ;
    String   PAIR_E_PANELID     ;  //6   String   //String FlowRecive   ;
    String   PAIR_PRODUCTID     ;  //10  String   //String BitSignal    ;
    short    PAIR_GRADE         ;  //4   BOOL     //String CSIF;
    short    FLOW_GROUP[10]     ;  //10  BOOL     //String AS;
	String   DBR_RECIPE         ;  //2   String   //String APS;
	String	 LOTID				;
	String 	 GST_TIME			;
    String   Reserved           ;  //8   X
	String   Refer_Data         ;  //2   X
	String 	 SLOTID				;


    // t8B
    String PANEL_SIZE_B;
    String THICKNESS_B;
    String PANEL_STATE_B;
    String FLOW_HISTORY_B;
    String UNIQUEID_B;
    String GRADE_B;
    String GlassDataBitSignal_B;
    String PAIR_GRADE_B  ;
    String FLOW_GROUP_B ;
    String COMP_COUNT_B ;


};

struct TContact_data
{
    bool Abnormal               ;
    bool Arm                    ;
    bool TypeStage              ;
    bool Empty                  ;
    bool Idle                   ;
    bool Busy                   ;
    bool Pin_Up                 ;
    bool Pin_Down               ;
    bool Centering_Close        ;
    bool Centering_Open         ;
    bool Door_Open              ;
    bool Door_Close             ;
    bool Manual_Operation       ;
    bool Body_Moving            ; //stage가 loading position으로 가면 ON
    bool Glass_Check_Sensor_On  ;
    bool Reserved               ;
};
struct TContact_point
{
    TContact_data Upper;
    TContact_data Lower;
};

struct TConfigValue
{
    String FILE_ROOT;
    String LOCAL_TYPE;
    //반송 TEST
    int     RETURN_COUNT;
    int     RETURN_TOT;
    int     RETURN_RUN;
    String  RETURN_START_TIME;
    String  RETURN_END_TIME;
    String  MANAGE_COMMENT;
    String  EIP_ADDRESS;

};
struct TRData
{
    //Section,                 Part,         Item,  DataType,Start Address,Address,Size,Remarks
    //   1                        2           3                4  5   6    7
    //Reference Status Item,Cst Chucking,Cst Chuking Port #01,LB,0x0,0x180,1,
    String Section      ;
    String Part         ;
    String Item         ;
    String DataType     ;

    short  StartAddress ;
    short  Address      ;
    short  Size         ;

    String Remark       ;
};

struct TAlarmData
{
    int     AlarmCode;
    int     Alarmid;
    String  AlarmDesc;
    bool    AlarmEvent;
};

extern TConfigValue   mC;
extern TRData         RDataTemp;
extern TRData         RData[1024];
extern TINI_VALUE     INI_VALUE;
extern TGLASS_DATA    GLASS_DATA;
extern TContact_data  Contact_Data;
extern TContact_data  Contact_Temp ;
extern TAlarmData     AlarmData;

//extern TMACHINE_CMD   MACHINE_CMD;

//************* GPIB INI *********************
struct S_GPIB
{
    int GPIB_TYPE; // 0 : Agilent, 1 : Keithley // abysmaleye 11.05.06 : GPIB Type 추가
    int GPIB_DELAY;
    String GPIB_Board_Name;
    int GPIB_Board_Idx;
    int GPIB_Primary_Idx;
    int GPIB_Second_Idx;
    String GPIB_Time_Out;
    int GPIB_EOT_Mode;
    int GPIB_EOS_Mode;
    int GPIB_RETRY;
    String TRecipe;

    int GPIB_REMEASCNT;  // JJangse 13.04.09 : Tester Re measure 추가

    String Common_Dir_Path; // abysmaleye 11.07.28 : Tester 공유 폴더 Path

    // abysmaleye 12.01.18 : Reconnect_NetworkDrive 추가
    String Tester_IP;
    String Network_Drive;
    String Network_Drive_Path;

    String Recipe_Drive;
    String Recipe_Drive_Path;

    bool Tester_FTP_Upload_Succ_Flag;//jeonjaehoon 20170714 : Tester FTP Upload fail 시 FDC로 보고(김경수대리요청)

    // T8
    String m_ModuleID;
    String m_Code;
    String m_ModuleType;

	String GPD_PATH;
};

struct _GPIBCMD
{
    int MEA_TYPE; //MEA TYPE : 0=Not Retest, 1=Retest

    bool READY; // Ready status check

    //"START","END","NONE","ERROR"
    String SRQ_TST;
    String SRQ_LST;
    String SRQ_GST;
    String SRQ_MEA;
    String SRQ_GED;
    String SRQ_LED;

};

extern _GPIBCMD         GPIBCMD;
extern S_GPIB           s_GPIB;
#endif

