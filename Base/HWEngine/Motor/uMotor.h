//---------------------------------------------------------------------------

#ifndef uMotorH
#define uMotorH
//---------------------------------------------------------------------------
#include "uMotorMcx314.h"


#define EDGE_TEG  0
#define EDGE_REAL 1

#define Tolerance    0.0005 // Stepping Motor의 위치에 대한 허용 오차값

enum _MotorIO {mioNo1, mioNo2, mioNo3, mioNo4};
//---------------------------------------------------------------------------

enum _BoganStatus { bogNone     = 0x00, bogDrive = 0x01, bogNext = 0x02 };

enum _StopStatus  { stoSucc     = 0x00, stoAlarm = 0x01   , stoEmg  = 0x02,
                    stoDrive    = 0x40,
					stoHWPLimit = 0x10, stoHWNLimit = 0x20,
					stoSWPLimit = 0x40, stoSWNLimit = 0x80
                  };

//---------------------------------------------------------------------------
class TMotor
{
private :
	TThreadList* LstMotor;


private :
	 void Clear();

	_LimitMode  __fastcall GetLimit(String Name);                  // Positive Limit
	void  __fastcall PutLimit(String Name, _LimitMode Mode);       // Positive Limit
	float __fastcall GetPCom(String Name);                         // Positive Limit 위치
    void  __fastcall PutPCom(String Name, float ComPos);           // Positive Limit 위치
	float __fastcall GetNCom(String Name);                         // Negative Limit 위치
    void  __fastcall PutNCom(String Name, float ComPos);           // Negative Limit 위치
    bool  __fastcall GetSCurve(String Name);                       // Full S Curve 사용여부
    void  __fastcall PutSCurve(String Name, bool OnOff);           // Full S Curve 사용여부
    float __fastcall GetDecPos(String Name);                       // Full S Curve 사용여부
    void  __fastcall PutDecPos(String Name, float Position);       // Full S Curve 사용여부

    _DecMode  __fastcall GetDecMode(String Name);           // Positive Limit
    void  __fastcall PutDecMode(String Name, _DecMode Mode); // Positive Limit

    float __fastcall GetAccTime(String Name);                // Positive Limit
    void  __fastcall PutAccTime(String Name, float accTime); // Positive Limit
    float __fastcall GetDecTime(String Name);                // Positive Limit
    void  __fastcall PutDecTime(String Name, float decTime); // Positive Limit
    float __fastcall GetReadlp(String Name);                 // ReadOnly // 모터의 위치값 Read
    float __fastcall GetReadep(String Name);                 // ReadOnly // 모터의 위치값 Read

    bool  __fastcall GetIsMoving(String Name);               // ReadOnly // 모터의 이동 체크
    int __fastcall GetStopStatus(String Name);

    float __fastcall GetSpeed(String Name);             // Positive Limit
    void  __fastcall PutSpeed(String Name, float Speed); // Positive Limit
    _Home __fastcall GetHome(String Name);           //
    void __fastcall  PutHome(String Name, _Home Mode);
    String __fastcall GetReadlpFormat(String Name);     // ReadOnly // 모터의 위치값 Read
    String __fastcall GetReadepFormat(String Name);     // ReadOnly // 모터의 위치값 Read

    int __fastcall GetBoganStatus(int Index);

    bool __fastcall GetPositiveLimitOn(String Name);
    bool __fastcall GetNegativeLimitOn(String Name);

    // 2012-06-11 JHCHo
    float __fastcall GetStartSpeed(String Name);
	void  __fastcall PutStartSpeed(String Name, float Speed);

	bool __fastcall GetEnabled(String Name); // Kevin add : to check enable status.

public :
	void  Move(String Name, float position);
    void  MoveI(String Name, float position);
	void  InitAll();                              // 전체 Motor 초기화
	void  lp(String Name, float pos);
	void  ep(String Name, float pos);

    void  Stop(String Name);
    void  IStop(String Name);
    void  CMoveP(String Name);
    void  CMoveN(String Name);

    void  HomeSearchEncoder(String Name);
    void  HomeSearchSensor (String Name);
    void  HomeSearchSensor2(String Name);
    void  HomeSearchSensor3(String Name);
    void  HomeSearchSensor4(String Name);

	void  EdgeSet(String Name, int IONo, bool enable);
	bool  EdgeGet(String Name, int IONo);

	// JJangse 2018.06.18 : ProbePin XY Limit On/Off Change
	void  EdgeSet(int Index, bool Value);
    bool  EdgeGet(int Index);


	// Kevin 2015.10.02 Add : Index Motor Hardware limit
	bool  GetMotorEMG(String Name);

	void BoganAxis(int Axis1, int Axis2, bool Mode);            // 2축보간
    void BoganAxis(int Axis1, int Axis2, int Axis3, bool Mode);
    void BoganMove(int Axis1, int Axis2, float Pos1, float Pos2);
    void BoganMove(int Axis1, int Axis2, int Axis3, float Pos1, float Pos2, float Pos3);
	void Circle(int Axis1, int Axis2, float CX, float CY, float EndX, float EndY, int TW);

	int  Count();
	byte In0(int Index);
    void Backup() ;
    void Restore();
    void Reset(String Name);
    void AllStop();

    bool  IsMovingAll() ;

    bool  GetMotorIO(String Name, _MotorIO InputNo);

	float GetMaxV(String Name);

    long stemp, etemp;
	void StartHome(String Name);
    void LoadData();
	void HomeSequence();

    // Property
	__property _LimitMode LimitMode[String Name]   = { read = GetLimit, write = PutLimit };

	__property float PositiveCom[String Name] = { read = GetPCom, write = PutPCom };
	__property float NegativeCom[String Name] = { read = GetNCom, write = PutNCom };

	/* 주의 : Full S Curve만 지원, 부분 S Curve는 별도 코딩할것 */
	__property bool  SCurve[String Name]             = { read = GetSCurve      , write = PutSCurve  };
	__property float DecPosition[String Name]        = { read = GetDecPos      , write = PutDecPos  };
	__property _DecMode DecMode[String Name]         = { read = GetDecMode     , write = PutDecMode };
	__property float AccTime[String Name]            = { read = GetAccTime     , write = PutAccTime };
	__property float DecTime[String Name]            = { read = GetDecTime     , write = PutDecTime };
	__property float Readlp[String Name]             = { read = GetReadlp                             };
	__property String ReadlpFormat[String Name]      = { read = GetReadlpFormat                     };
	__property String ReadepFormat[String Name]      = { read = GetReadepFormat                     };
	__property float Readep[String Name]             = { read = GetReadep                           };
	__property bool  IsMoving[String Name]           = { read = GetIsMoving                         };
	__property _StopStatus StopStatus[String Name]   = { read = GetStopStatus                       };
	__property float Speed[String Name]              = { read = GetSpeed       , write = PutSpeed   };
	__property _Home Home[String Name]               = { read = GetHome        , write = PutHome    };
	__property _BoganStatus BoganStatus[int Index] = { read = GetBoganStatus                        };

	__property bool PositiveLimitOn[String Name] = { read = GetPositiveLimitOn                      };
	__property bool NegativeLimitOn[String Name] = { read = GetNegativeLimitOn                      };

	__property float StartSpeed[String Name]     = { read = GetStartSpeed       , write = PutStartSpeed   };

	__property bool  Enabled[String Name]        = { read = GetEnabled };// Kevin add : to check enable status.


public :
	__fastcall TMotor();
	__fastcall ~TMotor();

	void LoadMotorData();
	void SaveMotorData();
	void Open();

	void GetMotorList(TStringList* motorlist);
	TMotorMcx314Parameter* FindMotor(String Name);


};
//---------------------------------------------------------------------------
extern TMotor  *Motor;
//---------------------------------------------------------------------------
#endif
