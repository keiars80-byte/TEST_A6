//---------------------------------------------------------------------------

#ifndef uHWEngineSimulH
#define uHWEngineSimulH
//---------------------------------------------------------------------------

#include "uIOList.h"
#include "uMotor.h" // MCX-314 Board Control (Motor Control Board) Class
#include "uMotorMC8020.h" // MCX-314 Board Control (Motor Control Board) Class
#include "uLinear.h"

#include "uJobDataList.h"

//---------------------------------------------------------------------------

struct S_SIMUL_IO
{
	String Label;
	String Name;
	_IOOnOff OnOff;
};

struct S_SIMUL_MOTOR
{
	String Name;
	int    HomeSeq;
	_Home  HomeState;

	float  V;

	bool   IsMoving;

	float  LP;
	float  StartP;
	float  TargetP;

	bool   LimitN;
	bool   LimitP;

	bool   SetEdge[4];
	bool   GetEdge[4];

	int    MovingSeq;
	double MovingStartTime;
	double EdgeSetTime;
};

//---------------------------------------------------------------------------

class _HWEngineSimul
{
private :
	TThreadList* IO;
	TThreadList* MOTOR;
	TThreadList* MOTOR8020;

private :
	void     LoadData();

	_IOOnOff GetOnOff(String Name);
	void     SetOnOff(String Name, _IOOnOff OnOff);

	float    GetLP(String Name);

	void     SetLimitN(String Name, bool OnOff);
	bool     GetLimitN(String Name);
	void     SetLimitP(String Name, bool OnOff);
	bool     GetLimitP(String Name);

	void     SetEdgeOpen(String Name, int IONo, bool OnOff);
	bool     GetEdgeOpen(String Name, int IONo);

	void     SetStartHome(String Name, bool OnOff);
	bool     GetIsHome(String Name);
	void     HomeSearch(String Name);

	void     SetMove(String Name, float Pos);
	void     SetStop(String Name, bool OnOff);
	bool     GetIsMoving(String Name);
	void     SetSpeed(String Name, float Speed);

	void     SetCMoveN(String Name, bool OnOff);
	void     SetCMoveP(String Name, bool OnOff);


	void     Moving(String Name);
	void     EdgeCheck(String Name, int IONo);

	S_SIMUL_IO*    FindIO(String Name);
	S_SIMUL_MOTOR* FindMotor(String Name);
	S_SIMUL_MOTOR* FindMotor8020(String Name);

	void __fastcall MotorMovingScenario(_JobData* Data);


public :
	__fastcall _HWEngineSimul();
	__fastcall ~_HWEngineSimul();

	void           HomeSequence();
//	void _fastcall MotorMovingScenario();

	__property _IOOnOff ONOFF[String]         = { read  = GetOnOff    , write = SetOnOff    };

	__property bool     LimitN[String]        = { read  = GetLimitN   , write = SetLimitN   };
	__property bool     LimitP[String]        = { read  = GetLimitP   , write = SetLimitP   };
	__property bool     EdgeOpen[String][int] = { read  = GetEdgeOpen , write = SetEdgeOpen };

	__property float    LP[String]            = { read  = GetLP        };
	__property float    Move[String]          = { write = SetMove      };
	__property float    Speed[String]         = { write = SetSpeed     };
	__property bool     Stop[String]          = { write = SetStop      };
	__property bool     StartHome[String]     = { write = SetStartHome };
	__property bool     IsMoving[String]      = { read  = GetIsMoving  };
	__property bool     IsHome[String]        = { read  = GetIsHome    };

	__property bool     CMoveN[String]        = { write = SetCMoveN    };
	__property bool     CMoveP[String]        = { write = SetCMoveP    };


};
//---------------------------------------------------------------------------
extern _HWEngineSimul* HWEngineSimul;
#endif
