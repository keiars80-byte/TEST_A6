//---------------------------------------------------------------------------

#ifndef uMotorMC8082DriverH
#define uMotorMC8082DriverH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include "uMotorMcx314Parameter.h"
#include <memory>

#define MC8020_MAX_SPEED 8000
#define MC8020_MAX_RANGE 8000000
//---------------------------------------------------------------------------
class TMotorMC8020Driver
{
private :
	TThreadList* LstMotor;
	DynamicArray <bool> OpenCardList;


private :
	 void Clear();

//	_LimitMode  __fastcall GetLimit(String Name);                  // Positive Limit
//	void  __fastcall PutLimit(String Name, _LimitMode Mode);       // Positive Limit
//	float __fastcall GetPCom(String Name);                         // Positive Limit 위치
//    void  __fastcall PutPCom(String Name, float ComPos);           // Positive Limit 위치
//	float __fastcall GetNCom(String Name);                         // Negative Limit 위치
//    void  __fastcall PutNCom(String Name, float ComPos);           // Negative Limit 위치
//    bool  __fastcall GetSCurve(String Name);                       // Full S Curve 사용여부
//    void  __fastcall PutSCurve(String Name, bool OnOff);           // Full S Curve 사용여부
//    float __fastcall GetDecPos(String Name);                       // Full S Curve 사용여부
//    void  __fastcall PutDecPos(String Name, float Position);       // Full S Curve 사용여부
//
//    _DecMode  __fastcall GetDecMode(String Name);           // Positive Limit
//    void  __fastcall PutDecMode(String Name, _DecMode Mode); // Positive Limit
//
//    float __fastcall GetAccTime(String Name);                // Positive Limit
//    void  __fastcall PutAccTime(String Name, float accTime); // Positive Limit
//    float __fastcall GetDecTime(String Name);                // Positive Limit
//    void  __fastcall PutDecTime(String Name, float decTime); // Positive Limit
//    float __fastcall GetReadlp(String Name);                 // ReadOnly // 모터의 위치값 Read
//    float __fastcall GetReadep(String Name);                 // ReadOnly // 모터의 위치값 Read
//
//    bool  __fastcall GetIsMoving(String Name);               // ReadOnly // 모터의 이동 체크
//    int __fastcall GetStopStatus(String Name);
//
//    float __fastcall GetSpeed(String Name);             // Positive Limit
//    void  __fastcall PutSpeed(String Name, float Speed); // Positive Limit
//    _Home __fastcall GetHome(String Name);           //
//    void __fastcall  PutHome(String Name, _Home Mode);
//    String __fastcall GetReadlpFormat(String Name);     // ReadOnly // 모터의 위치값 Read
//    String __fastcall GetReadepFormat(String Name);     // ReadOnly // 모터의 위치값 Read
//
//    int __fastcall GetBoganStatus(int Index);
//
//    bool __fastcall GetPositiveLimitOn(String Name);
//    bool __fastcall GetNegativeLimitOn(String Name);
//
//    // 2012-06-11 JHCHo
//    float __fastcall GetStartSpeed(String Name);
//	void  __fastcall PutStartSpeed(String Name, float Speed);
//
//	bool __fastcall GetEnabled(String Name); // Kevin add : to check enable status.
//
//public :
//	void  Move(String Name, float position);
//    void  MoveI(String Name, float position);
//	void  InitAll();                              // 전체 Motor 초기화
//	void  lp(String Name, float pos);
//	void  ep(String Name, float pos);
//
//    void  Stop(String Name);
//    void  IStop(String Name);
//    void  CMoveP(String Name);
//    void  CMoveN(String Name);
//
//    void  HomeSearchEncoder(String Name);
//    void  HomeSearchSensor (String Name);
//    void  HomeSearchSensor2(String Name);
//    void  HomeSearchSensor3(String Name);
//    void  HomeSearchSensor4(String Name);
//
//	void  EdgeSet(String Name, int IONo, bool enable);
//	bool  EdgeGet(String Name, int IONo);
//
//	// Kevin 2015.10.02 Add : Index Motor Hardware limit
//	bool  GetMotorEMG(String Name);
//
//	void BoganAxis(int Axis1, int Axis2, bool Mode);            // 2축보간
//    void BoganAxis(int Axis1, int Axis2, int Axis3, bool Mode);
//    void BoganMove(int Axis1, int Axis2, float Pos1, float Pos2);
//    void BoganMove(int Axis1, int Axis2, int Axis3, float Pos1, float Pos2, float Pos3);
//	void Circle(int Axis1, int Axis2, float CX, float CY, float EndX, float EndY, int TW);
//
//	int  Count();
//	byte In0(int Index);
//    void Backup() ;
//    void Restore();
//    void Reset(String Name);
//    void AllStop();
//
//    bool  IsMovingAll() ;
//
//    bool  GetMotorIO(String Name, _MotorIO InputNo);
//
//	float GetMaxV(String Name);
//
//    long stemp, etemp;
//	void StartHome(String Name);
//    void LoadData();
//	void HomeSequence();
//
//    // Property
//	__property _LimitMode LimitMode[String Name]   = { read = GetLimit, write = PutLimit };
//
//	__property float PositiveCom[String Name] = { read = GetPCom, write = PutPCom };
//	__property float NegativeCom[String Name] = { read = GetNCom, write = PutNCom };
//
//	/* 주의 : Full S Curve만 지원, 부분 S Curve는 별도 코딩할것 */
//	__property bool  SCurve[String Name]             = { read = GetSCurve      , write = PutSCurve  };
//	__property float DecPosition[String Name]        = { read = GetDecPos      , write = PutDecPos  };
//	__property _DecMode DecMode[String Name]         = { read = GetDecMode     , write = PutDecMode };
//	__property float AccTime[String Name]            = { read = GetAccTime     , write = PutAccTime };
//	__property float DecTime[String Name]            = { read = GetDecTime     , write = PutDecTime };
//	__property float Readlp[String Name]             = { read = GetReadlp                             };
//	__property String ReadlpFormat[String Name]      = { read = GetReadlpFormat                     };
//	__property String ReadepFormat[String Name]      = { read = GetReadepFormat                     };
//	__property float Readep[String Name]             = { read = GetReadep                           };
//	__property bool  IsMoving[String Name]           = { read = GetIsMoving                         };
//	__property _StopStatus StopStatus[String Name]   = { read = GetStopStatus                       };
//	__property float Speed[String Name]              = { read = GetSpeed       , write = PutSpeed   };
//	__property _Home Home[String Name]               = { read = GetHome        , write = PutHome    };
//	__property _BoganStatus BoganStatus[int Index] = { read = GetBoganStatus                        };
//
//	__property bool PositiveLimitOn[String Name] = { read = GetPositiveLimitOn                      };
//	__property bool NegativeLimitOn[String Name] = { read = GetNegativeLimitOn                      };
//
//	__property float StartSpeed[String Name]     = { read = GetStartSpeed       , write = PutStartSpeed   };
//
//	__property bool  Enabled[String Name]        = { read = GetEnabled };// Kevin add : to check enable status.
//
//
//public :
//	__fastcall TMotor();
//	__fastcall ~TMotor();
//
//	void LoadMotorData();
//	void SaveMotorData();
//	void Open();
//
//	void GetMotorList(TStringList* motorlist);
//	TMotorMcx314Parameter* FindMotor(String Name);

public :
	__fastcall TMotorMC8020Driver();
	__fastcall ~TMotorMC8020Driver();

	void Open();
	void LoadData();
	bool Init(TMotorMcx314Parameter *Mcx314Para);

	long readlp(TMotorMcx314Parameter *Mcx314Para) ;
	long readep(TMotorMcx314Parameter *Mcx314Para);
	bool IsMoving(TMotorMcx314Parameter *Mcx314Para);
	void speed(TMotorMcx314Parameter *Mcx314Para, long wdata);
	void startv(TMotorMcx314Parameter *Mcx314Para, long wdata);
	void acc(TMotorMcx314Parameter *Mcx314Para, int wdata)	;
	void compp(TMotorMcx314Parameter *Mcx314Para, long wdata) ;
	void compn(TMotorMcx314Parameter *Mcx314Para, long wdata)  ;
	void lp(TMotorMcx314Parameter *Mcx314Para, long wdata)  ;
	void ep(TMotorMcx314Parameter *Mcx314Para, long wdata)  ;
	void dec(TMotorMcx314Parameter *Mcx314Para, int wdata);
	void range(TMotorMcx314Parameter *Mcx314Para, long wdata);
	void move_pulse(TMotorMcx314Parameter *Mcx314Para, long pos);
	void movei_pulse(TMotorMcx314Parameter *Mcx314Para, long pos);
	void stop(TMotorMcx314Parameter *Mcx314Para);
	void istop(TMotorMcx314Parameter *Mcx314Para);
	void CMoveP(TMotorMcx314Parameter *Mcx314Para);
	void CMoveN(TMotorMcx314Parameter *Mcx314Para);



	void SetParameter(TMotorMcx314Parameter *Mcx314Para);

	float Get_Mag(float MaxSpeed);
	float Get_K(float ppsPsec2, float MAG) ;
	float Get_Ac_Line(float V, float SV, float acTimesec );
	float Get_AD(float ppsPsec, float MAG);

	float Get_R(float MAG) ;
	void accofst(TMotorMcx314Parameter *Mcx314Para, long wdata);
	void acac(TMotorMcx314Parameter *Mcx314Para, int wdata);

	float Get_Ac_FullS(float V, float acTimesec ) ;
	float Get_Ac_FullS(float V, float SV, float acTimesec );
	float Get_AcAc_FullS(float ppsPsec, float acTimesec );
	TMotorMcx314Parameter* FindMotor(String Name);

	void Open(int No);

	void setWR1(TMotorMcx314Parameter *Mcx314Para);
	void setWR2(TMotorMcx314Parameter *Mcx314Para);
	void setWR3(TMotorMcx314Parameter *Mcx314Para);


	void wreg1(TMotorMcx314Parameter *Mcx314Para, int wdata );
	void wreg2(TMotorMcx314Parameter *Mcx314Para, int wdata );
	void wreg3(TMotorMcx314Parameter *Mcx314Para, int wdata );

	WORD rreg0(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg1(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg2(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg3(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg4(TMotorMcx314Parameter *Mcx314Para);
	WORD rreg5(TMotorMcx314Parameter *Mcx314Para);

	void SelectAxis( TMotorMcx314Parameter *Mcx314Para )   ;
	void SelectAxis( TMotorMcx314Parameter *Mcx314Para, int op) ;



};

#define ON          1
#define OFF         0

#define SET_NOP           0xF   // 축교환
//---------------------------------------------------------------------------
extern TMotorMC8020Driver  *MotorMC8020Driver;
//---------------------------------------------------------------------------
#endif

