//---------------------------------------------------------------------------

#ifndef uCommonH
#define uCommonH
//---------------------------------------------------------------------------

#include <ComCtrls.hpp>

#include <gl\gl.h>
#include <gl\glu.h>
#include <gl\glaux.h>
#include "clsDevice_Manager.h"

enum AR_SEQ { Mode_None, Mode_Loading, Mode_Unloading, Mode_Exchange, Mode_Align, Mode_Check, Mode_Recovery, Mode_UnloadRecovery, Mode_VCR, Mode_TFDC};
enum GLASSTYPE{ Not_Exist, One_HalfGlass, Two_HalfGlass, Full_Glass, TwoGlass, Ok_Exist };
enum EQP_TYPE	{ Mode_2Head, Mode_4Head, Mode_6Head	};
extern	EQP_TYPE EqpType;

extern AR_SEQ RunMode;

enum PROC_STS { eProcStart=1, eProcEnd, eProcAbort };

// 180411 fixed by james
extern int g_nMcChangeMode;	// Machine Mode Change Request [flase: not Use, true: Use]
extern bool g_bYESFAB;		// if here is YES Fab [YES Fab: true, Out of YES: false]
//

extern void InitMDIChildForm(TForm *frm) ;
extern void InitPageIndex(TForm  *frm);
extern AnsiString OpenDialog(AnsiString Path, AnsiString Filter);
extern AnsiString SaveDialog(AnsiString Path, AnsiString Filter);

extern void             rot(float* nx, float* ny, float tx, float ty, float cx, float cy, float q);
extern AUX_RGBImageRec  *LoadBMP(wchar_t* Filename);

const int FINAL_STEP				= 7777;

extern AnsiString ClampLog;

const String CNT_CommaPos  = ",";

const double ONE_MILI = 1.1574074074074074074074074074074e-8; // 1 milisecond
const double ONE_SEC = ONE_MILI * 1000.; // 1 second
const double ONE_MINUTE = ONE_SEC * 60.;
const double ONE_HOUR = ONE_MINUTE * 60.;
const double ONE_DAY = ONE_HOUR * 24.;

template<class Ty>
void swap(Ty& left, Ty& right)
{
	Variant tmp = left;
	left = right;
	right = tmp;
};

// Kevin Add 2016.03.15 : Door Open Speed Control.
extern float DoorOpenSpeed;

// Kevin add : New Message Dialog window
extern int MessageDlgNew(String Msg, TMsgDlgType Type, TMsgDlgButtons Btns, int HelpCtx);

#define MAX_SDPOS 600
#define MAX_HEAD  4

#define FL_HEAD 0
#define FR_HEAD 1
#define RL_HEAD 2
#define RR_HEAD 3
#define FC_HEAD 4
#define RC_HEAD 5

#define PI 3.14159

#define PIN_COUNT 12

struct S_PositiveLimit
{
	float Cmr[MAX_HEAD];
	float Prb[MAX_HEAD];
	float CardX[MAX_HEAD];
	float CardY[MAX_HEAD];
	float Theta;
};
extern S_PositiveLimit sPLimit;


struct S_STAGE_DEVICE_POS
{
	String name;
	String Type;
	String IO;

	float posx;
	float posy;

	float sizex;
	float sizey;

	String GlassShape;
};

struct _UserData
{
    String Name;
	String Level;
};

struct _ElapseTime
{
	TDateTime Time;
	bool	  Enabled;
};

struct _ElapseTimeList
{
	_ElapseTime Measure;
	_ElapseTime Loading;

	_ElapseTime Glass;
	_ElapseTime Lot;
};


extern _UserData UserData;
extern _ElapseTimeList ElapseTimeList;

struct S_VIEW_RGB
{
	float R;
	float G;
	float B;

	float R_TS;
	float G_TS;
	float B_TS;
};

struct S_TEG_POS
{
	String TegName;
	double PosX;
	double PosY;
	String BLUse;
	String HCUse;
	String HCType;
	String BLIO;
	String PNLID;
	bool   Select;
	bool   RunReady;
	bool   RunDone;
	bool   RunMeawaite;
};

struct S_NAVI_LINEAR_POS
{
	float x;
	float y;
};

struct S_ACTIVE_POS
{
	double StartX;
	double StartY;
	double EndX;
	double EndY;
};

struct S_STAGENAVI
{
	// Stage Base Size
	double Stage_BaseX;
	double Stage_BaseY;

    // Glass Base Size
	double Glass_BaseX;
	double Glass_BaseY;

	// Glass Base Size
	double Glass_BaseX_A_0;
	double Glass_BaseY_A_0;

	double Glass_BaseX_A_90;
	double Glass_BaseY_A_90;

	double Glass_BaseX_A_180;
	double Glass_BaseY_A_180;

	double Glass_BaseX_A_270;
	double Glass_BaseY_A_270;

	// Glass Base Size
	double Glass_BaseX_B_0;
	double Glass_BaseY_B_0;

	double Glass_BaseX_B_90;
	double Glass_BaseY_B_90;

	double Glass_BaseX_B_180;
	double Glass_BaseY_B_180;

	double Glass_BaseX_B_270;
	double Glass_BaseY_B_270;

//	double Linear_OffsetX;
//	double Linear_OffsetY;

	double FL_OffsetX;
	double FL_OffsetY;
	double FR_OffsetX;
	double FR_OffsetY;
	double RL_OffsetX;
	double RL_OffsetY;
	double RR_OffsetX;
	double RR_OffsetY;

	S_STAGE_DEVICE_POS SD_Pos[MAX_SDPOS];
	S_NAVI_LINEAR_POS  Linear[MAX_HEAD];

	double Stage_Rotation;

	S_VIEW_RGB   BL_RGB[MAX_SDPOS];
	TList*       GlassTegPos;
	TList*       RecipeTegPos;

	bool VISIBLE_BL_CAL_SENSOR;
};

struct S_RUNNING_TIME
{
	TDateTime running_time_UpStamp;
	TDateTime running_time_DownStamp;
	TDateTime running_time_G_PushStamp;
	TDateTime running_time_A_PushStamp;
	TDateTime running_time_G_PullStamp;
	TDateTime running_time_A_PullStamp;
	TDateTime running_time_Lift;
	TDateTime running_time_Lift_Total;
	TDateTime running_time_StageStamp;
	TDateTime running_time_ShutterStamp;
	TDateTime running_time_STG_Loading;
	TDateTime running_time_STG_UnLoading;
	TDateTime running_time_STG_PreAlign;

	String LiftUp_Time[5];
	String LiftDown_Time[5];

	String Clamp_Up[14];
	String Clamp_Down[14];
	String Clamp_Push[14];
	String Clamp_Pull[14];
	String Guide_Push[6];
	String Guide_Pull[6];
	String Align_Push[8];
	String Align_Pull[8];

};

struct S_IONVALUE
{
	int Connect[10];
	int OverTime[10];
	int Alarm[10];
	int RunTime[10];

	String COMState[10];

};
//jeonjaehoon 20161109 : 실행파일 빌드된 날짜로 version 관리(SDC 요청)
struct S_Version
{
	String EQPVersion;
	String TESTERVersion;	//jeonjaehoon 20161209 : Tester Version FDC Upload(삼성요청)
	int EQP_TYPE;
};
//jeonjaehoon 20180528 : TopLight add
struct S_TL
{
	String NowPV;

	String RED_MIN_NIT;
	String RED_MAX_NIT;
	String GREEN_MIN_NIT;
	String GREEN_MAX_NIT;
	String BLUE_MIN_NIT;
	String BLUE_MAX_NIT;
	String WHITE_MIN_NIT;
	String WHITE_MAX_NIT;

	double RED_LUX_MIN;
	double RED_LUX_MAX;
	double GREEN_LUX_MIN;
	double GREEN_LUX_MAX;
	double BLUE_LUX_MIN;
	double BLUE_LUX_MAX;
	double WHITE_LUX_MIN;
	double WHITE_LUX_MAX;
};
extern S_TL s_TL;

//HEEHO : 20211102
struct S_PINSEARCH
{
	bool FL[PIN_COUNT];
	bool FR[PIN_COUNT];
	bool RL[PIN_COUNT];
	bool RR[PIN_COUNT];
};

struct S_BLOBRESULT_XY
{
	float X;
	float Y;
	int R;
};

struct S_BLOBRESULT
{
	S_BLOBRESULT_XY FL[PIN_COUNT];
	S_BLOBRESULT_XY FR[PIN_COUNT];
	S_BLOBRESULT_XY RL[PIN_COUNT];
	S_BLOBRESULT_XY RR[PIN_COUNT];

	int FL_OK;
	int FR_OK;
	int RL_OK;
	int RR_OK;
};
//---------------------------------------------------------------------------

extern String CheckVersion();  // Kevin add : Program Version Check
extern S_STAGENAVI s_StageNavi;
extern S_RUNNING_TIME s_Running_time;
extern S_IONVALUE s_IonValue;
extern S_Version Version;
extern S_PINSEARCH		s_PinSearch;
extern S_BLOBRESULT		s_BlobResult;

extern float TL_NowNit[MAX_TL];

//---------------------------------------------------------------------------
#endif
