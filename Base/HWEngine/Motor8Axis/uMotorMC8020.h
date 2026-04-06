//---------------------------------------------------------------------------

#ifndef uMotorMC8020H
#define uMotorMC8020H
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

class TMotorMC8020
{
private :
	TThreadList* LstMotor;
	DynamicArray <bool> OpenCardList;


private :
	 void Clear();

public :
	void Open();
	void LoadData();
	__fastcall TMotorMC8020();
	__fastcall ~TMotorMC8020();

	void  Stop(String Name)  ;
	void  IStop(String Name) ;



	TMotorMcx314Parameter* FindMotor(String Name);
	bool Init(TMotorMcx314Parameter *Mcx314Para);

    float __fastcall GetAccTime(String Name);                // Positive Limit
    void  __fastcall PutAccTime(String Name, float accTime); // Positive Limit
    float __fastcall GetDecTime(String Name);                // Positive Limit
    void  __fastcall PutDecTime(String Name, float decTime); // Positive Limit


    float __fastcall GetReadlp(String Name);                 // ReadOnly // 모터의 위치값 Read
    float __fastcall GetReadep(String Name);                 // ReadOnly // 모터의 위치값 Read
	bool  __fastcall GetIsMoving(String Name);               // ReadOnly // 모터의 이동 체크

    float __fastcall GetSpeed(String Name);             // Positive Limit
    void  __fastcall PutSpeed(String Name, float Speed); // Positive Limit


	String __fastcall GetReadlpFormat(String Name);     // ReadOnly // 모터의 위치값 Read
	String __fastcall GetReadepFormat(String Name);     // ReadOnly // 모터의 위치값 Read

	void  lp(String Name, float pos);
	void  ep(String Name, float pos);

	_LimitMode __fastcall GetLimit(String Name)           ;
	void __fastcall PutLimit(String Name, _LimitMode Mode) ;

	void Move(String Name, float position)      ;
	void MoveI(String Name, float position)      ;

	void GetMotorList(TStringList* motorlist);

	void  CMoveP(String Name)  ;
	void  CMoveN(String Name)  ;

	float __fastcall GetStartSpeed(String Name);
	void __fastcall PutStartSpeed(String Name, float Speed) ;

	bool __fastcall GetEnabled(String Name); // Kevin add : to check enable status.

	void __fastcall  PutHome(String Name, _Home Mode);
	_Home __fastcall GetHome(String Name);           //

// property
	__property _LimitMode LimitMode[String Name]   = { read = GetLimit, write = PutLimit };


    bool __fastcall GetPositiveLimitOn(String Name);
	bool __fastcall GetNegativeLimitOn(String Name);

	__property float AccTime[String Name]            = { read = GetAccTime     , write = PutAccTime };
	__property float DecTime[String Name]            = { read = GetDecTime     , write = PutDecTime };

	__property float Readlp[String Name]             = { read = GetReadlp                             };
	__property String ReadlpFormat[String Name]      = { read = GetReadlpFormat                     };
	__property String ReadepFormat[String Name]      = { read = GetReadepFormat                     };
	__property float Readep[String Name]             = { read = GetReadep                           };
	__property bool  IsMoving[String Name]           = { read = GetIsMoving                         };

	__property float Speed[String Name]              = { read = GetSpeed       , write = PutSpeed   };
//	__property _Home Home[String Name]               = { read = GetHome        , write = PutHome    };
//	__property _BoganStatus BoganStatus[int Index] = { read = GetBoganStatus                        };

	__property bool PositiveLimitOn[String Name] = { read = GetPositiveLimitOn                      };
	__property bool NegativeLimitOn[String Name] = { read = GetNegativeLimitOn                      };

	__property float StartSpeed[String Name]     = { read = GetStartSpeed       , write = PutStartSpeed   };

	__property bool  Enabled[String Name]        = { read = GetEnabled };// Kevin add : to check enable status.
	__property _Home Home[String Name]               = { read = GetHome        , write = PutHome    };

	void HomeSequence()  ;
	void  HomeSearchSensor2(String Name);
    long stemp, etemp;

	void StartHome(String Name) ;

	void  EdgeSet(String Name, int IONo, bool enable);
	bool  EdgeGet(String Name, int IONo);


	void MotorInit(String Name);


};

extern TMotorMC8020 *MotorMC8020;

#endif

