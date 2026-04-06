//---------------------------------------------------------------------------

#ifndef uMotorMcx314H
#define uMotorMcx314H
//---------------------------------------------------------------------------
#include "clsMcx314Register.h"
#include "uMotorMcx314Parameter.h"
//---------------------------------------------------------------------------

#define D0  0x0001
#define D1  0x0002
#define D2  0x0004
#define D3  0x0008
#define D4  0x0010
#define D5  0x0020
#define D6  0x0040
#define D7  0x0080

#define D8  0x0100
#define D9  0x0200
#define D10 0x0400
#define D11 0x0800

#define D12 0x1000
#define D13 0x2000
#define D14 0x4000
#define D15 0x8000


// Register Define

//Drive Command ---------------------------------------------------------------
#define IDRIVE_P    0x20   // + 방향 정량 drive
#define IDRIVE_N    0x21   // - 방향 정량 drive

#define CDRIVE_P    0x22   // + 방향 연속 drive
#define CDRIVE_N    0x23   // - 방향 연속 drive

#define GRD_STOP    0x26   // 감속 정지
#define IMD_STOP    0x27   // 즉시정지

#define DRIVE_HOLD  0x24
#define DRIVE_FREE  0x25
//END Drive Command -----------------------------------------------------------

//Data Write Command ----------------------------------------------------------
#define SET_R             0x0   // RANGE
#define SET_K             0x1   // 가가속도
#define SET_A             0x2   // 가속도
#define SET_D             0x3   // 감속도
#define SET_SV            0x4   // 초기속도
#define SET_V             0x5   // 속도
#define SET_P             0x6   // PULSE
#define SET_DP            0x7   // Manual 감속점
#define SET_C             0x8   // 원호 중심점
#define SET_LP            0x9   // 논리 카운터 설정
#define SET_EP            0xA   // Encoder Counter 설정
#define SET_CP            0xB   // COMP + Register
#define SET_CM            0xC   // COMP + Register

#define SET_A0            0xD   // 가속 Counter OffSEt
#define SET_NOP           0xF   // 축교환
//END Data Write Command ------------------------------------------------------

//Data Write Command ----------------------------------------------------------
#define GET_LP             0x10     // 논리 위치 Counter
#define GET_EP             0x11     // 실위치 COUNTER
#define GET_CV             0x12     // 현재 Drive 속도
#define GET_CA             0x13     // 현재 가감속도
//END Data Write Command ------------------------------------------------------

// Motor Status Define --------------------------------------------------------
#define STOP_LMTP           0x01    // + Limit에 의해 정지
#define STOP_LMTM           0x02    // - Limit에 의해 정지
#define STOP_ALARM          0x04    // Alaram에 의해 정지
#define STOP_EMG            0x08    // EMG에 의해 정지

#define DRIVE_ASND          0x01    // 가속 중
#define DRIVE_CNST          0x02    // 정속 중
#define DRIVE_DSND          0x04    // 감속 중
// END Motor Status Define ----------------------------------------------------

// Motor 보간명령 -------------------------------------------------------------
#define BOGAN_2AXIS         0x30
#define BOGAN_3AXIS         0x31
#define BOGAN_CW_CIRCLE     0x32
#define BOGAN_CCW_CIRCLE    0x33

// Motor 보간명령 끝 ----------------------------------------------------------


// Define Const ---------------------------------------------------------------
#define MAX_SPEED 8000
#define MAX_RANGE 8000000

#define ON          1
#define OFF         0

#define AXIS_1      0x01
#define AXIS_2      0x02
#define AXIS_3      0x04
#define AXIS_4      0x08
#define AXIS_ALL    0x0F
//End Define Const-------------------------------------------------------------

// Define Home 관련------------------------------------------------------------
//Home 알고리즘
// 1 . Negative로 Home센서가 감지될 때 까지 진행     HOME_START
// 2 . Positive로 Home이 감지되지 않을 때 까지 진행  HOME_ING_P
// 3 . Negative로 Home센서가 감지될 때 까지 진행     HOME_ING_N
// 4 . Pos값을 0으로 초기화                          HOME_END

#define HOME_START  0
#define HOME_ING_P  1
#define HOME_ING_N  2
#define HOME_ENDING 3
#define HOME_END    4

// End Home 관련 -------------------------------------------------------------

//---------------------------------------------------------------------------
// WR2 Mode Register Define
//---------------------------------------------------------------------------
// D0 : + 방향의 S/W Limit 사용     1 = 유효    , 0 = 무효
// D1 : - 방향의 S/W Limit 사용     1 = 유효    , 0 = 무효
// D2 : H/W Limit 시 정지방법       0 = 즉시정지, 1 = 감속정지
// D5 : S/W Limit의 비교위치 선택   0 = Logical Position , 1 = Encoder Position

//---------------------------------------------------------------------------
// WR3 Mode Register
//---------------------------------------------------------------------------
// D0 : 감속을 자동 or 수동 선택        1 : manual 감속     ,  0 : 자동감속
// D1 : 감속도 사용여부                 1 : 개별 감속도 사용 , 0 : 가속도의 값 사용
// D2 : S 가감속 사용여부               1 : S가 가감속      ,  0 : 직선 가감속
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// 상수 Description
// R  : Range                              K : 가가속도
// A  : 가속도                             D : 감속도 설정
// SV : 처음속도                           V : Drive 속도결정
// V  : Drive 속도 결정
//---------------------------------------------------------------------------

typedef byte (__stdcall *INB)(long Port);
typedef unsigned int (__stdcall *INW)(long Port);
typedef void (__stdcall *OUTW)(long Port, unsigned int byt);
typedef void (__stdcall *OUTB)(long Port, byte byt);

//---------------------------------------------------------------------------
class TMotorMcx314Driver
{
private :
	HANDLE hDriver;

	INB InB;
	INW InW;
	OUTW OutW;
	OUTB OutB;

private :
	void Load();
	void Free();

	unsigned int InWPCI(int Bdno,long Port);
	void OutWPCI(int Bdno,unsigned short Port, unsigned int byte);
	byte InBPCI(int Bdno,long Port);
	void OutBPCI(int Bdno,long Port, unsigned int byte);

	// 설정에 사용할 상수계산-----------------------------------------------
	float Get_Mag(float PPS)                ; // 배율을 구한다.
	float Get_R(float MAG)                  ; // 계산식에 사용할 R 결정
	float Get_K(float ppsPsec2, float MAG)   ; // 계산식에 사용할 K 결정
	float Get_AD(float ppsPsec, float MAG)   ; // 계산식에 사용할 A or D결정
	float Get_SV(float pps, float MAG)       ; // SV(초기속도)를 계산한다.
	float Get_V(float pps, float MAG)        ; // V(속도)를 계산한다.

	// 가감속 설정 파라미터중 가감속(A), 가가속도(K)를 구하는 함수들이다.
	float Get_Ac_FullS(float V, float acTimesec );          // 완전 S 가감속시 A
	float Get_Ac_FullS(float V, float SV, float acTimesec );
	float Get_AcAc_FullS(float ppsPsec, float acTimesec ) ; // 완전 S 가감속시 K
	float Get_Ac_PartS(float V, float acTimesec );          // 부분 S 가감속시 A
	float Get_AcAc_PartS(float ppsPsec, float acTimesec ) ; // 부분 S 가감속시 K
	float Get_Ac_Line(float V, float SV, float acTimesec ) ; // 직선 가감속시 A


public :
	__fastcall TMotorMcx314Driver();
	__fastcall ~TMotorMcx314Driver();

	bool Init(TMotorMcx314Parameter *Mcx314Para);
	bool CloseCard(TMotorMcx314Parameter *Mcx314Para);

	void wreg1(TMotorMcx314Parameter *Mcx314Para, int wdata );
	void wreg2(TMotorMcx314Parameter *Mcx314Para, int wdata );
	void wreg3(TMotorMcx314Parameter *Mcx314Para, int wdata );

	WORD rreg0(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg1(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg2(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg3(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg4(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg5(TMotorMcx314Parameter *Mcx314Para);

	void setWR1(TMotorMcx314Parameter *Mcx314Para);
	void setWR2(TMotorMcx314Parameter *Mcx314Para);
	void setWR3(TMotorMcx314Parameter *Mcx314Para);
	void SetParameter(TMotorMcx314Parameter *Mcx314Para);

	void command(TMotorMcx314Parameter *Mcx314Para, int cmd )     ;
	void command(TMotorMcx314Parameter *Mcx314Para, int axis, int cmd ) ;
	void range(TMotorMcx314Parameter *Mcx314Para, long wdata )   ;  // Range 설정
	void acac( TMotorMcx314Parameter *Mcx314Para, int wdata )     ;  // 가가속도
	void acc( TMotorMcx314Parameter *Mcx314Para, int wdata )      ;  // 가감속도
	void dec( TMotorMcx314Parameter *Mcx314Para, int wdata )      ;  // 감속도
	void startv( TMotorMcx314Parameter *Mcx314Para, int wdata )   ;  // 초기속도
	void speed( TMotorMcx314Parameter *Mcx314Para, int wdata )     ;  // 속도설정
	void pulse( TMotorMcx314Parameter *Mcx314Para, long pos )     ;  // Pulse
	void decp( TMotorMcx314Parameter *Mcx314Para, long wdata )    ;  // Manual 감속설정
	void center( TMotorMcx314Parameter *Mcx314Para, long wdata )  ;  // 원호중심점 설정
	void lp( TMotorMcx314Parameter *Mcx314Para, long wdata )      ;  // 논리적 위치
	void ep( TMotorMcx314Parameter *Mcx314Para, long wdata )      ;  // 실제위치
	void compp( TMotorMcx314Parameter *Mcx314Para, long wdata )   ;  // com+ 설정
	void compm( TMotorMcx314Parameter *Mcx314Para, long wdata )   ;  // com- 설정
	void accofst( TMotorMcx314Parameter *Mcx314Para, long wdata ) ;  // 가속 counter Offset
	long readlp( TMotorMcx314Parameter *Mcx314Para )              ;  // Read 논리 위치
	long readep( TMotorMcx314Parameter *Mcx314Para )              ;  // Read 실제 위치
	void next_wait( TMotorMcx314Parameter *Mcx314Para)            ;  // ?
	void bp_wait( long ADR, int axis )              ;  // 보간 drvie wait ?
	void SelectAxis(TMotorMcx314Parameter *Mcx314Para)           ;  // 축선택
	void SelectAxis(TMotorMcx314Parameter *Mcx314Para, int op)    ;
	bool IsMoving(TMotorMcx314Parameter *Mcx314Para)               ;
	void move_pulse(TMotorMcx314Parameter *Mcx314Para, long pulse) ;
	void movei_pulse(TMotorMcx314Parameter *Mcx314Para, long pulse);
	void drive_hold(TMotorMcx314Parameter *Mcx314Para)             ; // Motor를 Hold
	void drive_free(TMotorMcx314Parameter *Mcx314Para)             ; // Hold된 Motor를 Free
	void stop(TMotorMcx314Parameter *Mcx314Para);
	void istop(TMotorMcx314Parameter *Mcx314Para);

	// 보간명령 ------------------------------------------------------------
	void BoganAxis(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, bool Mode );            // 2축보간
	void BoganAxis(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, TMotorMcx314Parameter *Mcx314Para3, bool Mode);
	void moveb(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, long pos1, long pos2);
	void moveb(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, TMotorMcx314Parameter *Mcx314Para3, long pos1, long pos2, long pos3);
	void circle(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, long centerx, long centery, long endx, long endy , int TW);
	void Reset(TMotorMcx314Parameter *Mcx314Para);
	byte IOIn(TMotorMcx314Parameter *Mcx314Para);


};
//---------------------------------------------------------------------------
extern TMotorMcx314Driver* Mcx314Driver;
#endif
