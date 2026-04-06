//---------------------------------------------------------------------------

#ifndef uHWEngineObjectH
#define uHWEngineObjectH
//---------------------------------------------------------------------------
#include "uIOList.h"
#include "uMotor.h"
#include "uLinear.h"
//---------------------------------------------------------------------------
class _HWEngine
{
private :
	// Common Function
	void ClearAllHW();

	// IO Function
	_IOOnOff GetOnOff(String IOName);
	void     SetOnOff(String IOName, _IOOnOff OnOff);
	_IOType  GetIOType(String IOName);
	bool     GetIOExist(String IOName);

	// Motor Function
	float   GetReadLP(String Name);
	float   GetReadEP(String Name);
	void    SetMove(String Name, float newpos);
	bool    GetIsMoving(String Name);
	void    SetSpeed(String Name, float Speed);
	float   GetSpeed(String Name) { return 0;};        // Kevin tmp 수정해야할 부분.
	void    SetStartSpeed(String Name, float Speed);
	void    SetAccTime(String Name, float Speed);

	// Motor & Linear Common Function
	bool    GetLimitPositive(String Name);
	bool    GetLimitNegative(String Name);

	void    SetIOOpen(bool bReset);

	// JJangse 2018.07.11 : Auto Positive Limit Setting (Camera,Porbe,Card_XY,Theta)
	bool MotorMoveSaftyCheck(String MotorType, float Pos);

public :
	// IO Function

	// IO Property
	__property _IOOnOff OnOff[String IOName]      = { read = GetOnOff, write = SetOnOff };
	__property _IOType  IOType[String IOName]     = { read = GetIOType                  };
	__property bool     IOExist[String IOName]    = { read = GetIOExist                 };

	// Motor Function
	void    HomeExecute();
	void    StartHoming(String Name);
	void    EdgeSet(String Name, int IONo, bool Enable);
	bool    EdgeGet(String Name, int IONo);
	void    SetLP(WideString Name, float newPos);
	void    SetEP(WideString Name, float newPos);

	// Motor & Linear Function
	void    CMovePositive(String Name);
	void    CMoveNegative(String Name);
	bool    IsHome(WideString Name);
	void    Stop(WideString Name);
	void    AllStop();
	bool    IsMovingAll();

	// Linear Function
	String  Command(String Command);

	String CK3MCommand(String Command);

	String Command(String Name, String Command);

	// Motor & Linear Property
	__property float ReadLP[String Name]        = { read  = GetReadLP};
	__property float ReadEP[String Name]        = { read  = GetReadEP};
	__property float Move[String Name]          = { write = SetMove};

	__property bool  IsMoving[String Name]      = { read  = GetIsMoving};

	__property float Speed[String Name]         = { write = SetSpeed};
	__property float StartSpeed[String Name]    = { write = SetStartSpeed};
	__property float AccTime[String Name]       = { write = SetAccTime};

	__property bool  LimitOnNegative[String Name] = {read  = GetLimitNegative};
	__property bool  LimitOnPositive[String Name] = {read  = GetLimitPositive};

	__property bool  IOOpen                       = { write = SetIOOpen };


	TMotorMcx314Parameter* FindMotor(String Name);


public :
	__fastcall _HWEngine();
	__fastcall ~_HWEngine();

	void LoadData();

	bool CK3MEnable ;
	bool UMACEnable ;


};
//---------------------------------------------------------------------------
extern _HWEngine *HWEngine;
#endif
