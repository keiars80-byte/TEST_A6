//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uHWEngineObject.h"
#include "uHWCommon.h"
#include "uHWEngineSimul.h"

#include "uLogCommon.h"

#include "uAutoLinear.h"  // Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
#include "uCommon.h"      // Kevin Add 2016.03.15 : Do not allow to open door when shutter open.

//---------------------------------------------------------------------------
#pragma package(smart_init)

_HWEngine *HWEngine;

__fastcall _HWEngine::_HWEngine()
{
	ClearAllHW();

	IOList = new _IOList();

	Motor  = new TMotor ();
	Linear = new TLinear();

	if( !HWCommon->Simulation )
	{
		Motor->Open();
		Linear->Open();
		IOList->Open(HWCommon->IOReset);
	}

	HWEngineSimul = new _HWEngineSimul;

}
//---------------------------------------------------------------------------

__fastcall _HWEngine::~_HWEngine()
{
	ClearAllHW();

	delete HWCommon;

	HWEngine = NULL;
}
//---------------------------------------------------------------------------

void _HWEngine::ClearAllHW()
{
	if( IOList 		  ) delete IOList;
	if( Motor  		  ) delete Motor;
	if( Linear 		  ) delete Linear;
	if( HWEngineSimul ) delete HWEngineSimul;

	IOList        = NULL;
	Motor         = NULL;
	Linear        = NULL;
	HWEngineSimul = NULL;
}
//---------------------------------------------------------------------------

void _HWEngine::SetIOOpen(bool bReset)
{
	IOList->Open(bReset);
}
//---------------------------------------------------------------------------

_IOOnOff _HWEngine::GetOnOff(String IOName)
{
	if( GetIOExist(IOName) == true )
	{
		if( HWCommon->Simulation ) return HWEngineSimul->ONOFF[IOName];

		return IOList->GetOnOff(IOName);
	}
	else
	{
		String sLog = "[Exception] " + IOName + " does not exist";
		LogException->AddLog(sLog);
		return ioOff;
	}
}
//---------------------------------------------------------------------------

void _HWEngine::SetOnOff(String IOName, _IOOnOff OnOff)
{
	if( GetIOExist(IOName) == true )
	{
		if( HWCommon->Simulation )
		{
			HWEngineSimul->ONOFF[IOName] = OnOff;
			return;
		}

		IOList->SetOnOff(IOName, OnOff);
	}
	else
	{
		String sLog = "[Exception] " + IOName + " does not exist";
		LogException->AddLog(sLog);
	}
}
//---------------------------------------------------------------------------

bool _HWEngine::GetIOExist(String IOName)
{
	return IOList->GetIOExist(IOName);
}
//---------------------------------------------------------------------------

float _HWEngine::GetReadLP(String Name)
{
	if( !HWEngineSimul ) return 0;
	if( HWCommon->Simulation ) return HWEngineSimul->LP[Name];

	if( Motor->FindMotor(Name) != NULL )
			return Motor->Readlp[Name];
	else if( Linear->FindLinear(Name) != NULL )
			return Linear->Readlp[Name];
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);

	return 0;
}
//---------------------------------------------------------------------------

void _HWEngine::SetMove(String Name, float newpos)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->Move[Name] = newpos;
		return;
	}

	if( Motor->FindMotor(Name) != NULL )
		Motor->Move(Name, newpos);
	else if( Linear->FindLinear(Name) != NULL )
		Linear-> Move(Name, newpos);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

bool    _HWEngine::GetIsMoving(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->IsMoving[Name];

	if( Motor->FindMotor(Name) != NULL )
		return Motor->IsMoving[Name];
	else if( Linear->FindLinear(Name) != NULL )
		return Linear->IsMoving[Name];
//		else
//			LogException->AddLog("[NOTFOUND] " + Name);

	return false;
}
//---------------------------------------------------------------------------

bool _HWEngine::IsMovingAll()
{
	bool bMoving = false;

	TStringList* tmpList  = new TStringList;
	tmpList->Clear();

	Motor->GetMotorList(tmpList);
	Linear->GetLinearList(tmpList);

	for( int i = 0; i < tmpList->Count; i++ )
	{
		String tmpName = tmpList->Strings[i];
		if( GetIsMoving(tmpName) == true )
		{
			bMoving = true;
			break;
		}
	}

	delete tmpList;
	tmpList  = NULL;

	return bMoving;
}
//---------------------------------------------------------------------------

void    _HWEngine::SetSpeed(String Name, float Speed)
{
	// Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
	//jeonjaehoon 20200212 : tmp 평탄도 준비
	if( Linear->FindLinear(Name) != NULL || Name == "STAGE_INDEX" )
	{
		String sCode = "";
		if( AutoLinear->CheckDoorOpen(sCode) == false ) Speed = Speed * (DoorOpenSpeed/100);
	}

	if( HWCommon->Simulation )
	{
		HWEngineSimul->Speed[Name] = Speed;
		return;
	}

	if( Motor->FindMotor(Name) != NULL )
	{
		Motor-> Speed[Name] = Speed;
	}
	else if( Linear->FindLinear(Name) != NULL )
	{
		Linear->Speed[Name] = Speed;
	}
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

void   _HWEngine::CMovePositive(String Name)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->CMoveP[Name]= true;
		return;
    }

	if( Motor->FindMotor(Name) != NULL )
		Motor->CMoveP(Name);
	else if( Linear->FindLinear(Name) != NULL )
		Linear->CMoveP(Name);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

void   _HWEngine::CMoveNegative(String Name)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->CMoveN[Name]= true;
		return;
	}

	if( Motor->FindMotor(Name) != NULL )
		Motor->CMoveN(Name);
	else if( Linear->FindLinear(Name) != NULL )
		Linear->CMoveN(Name);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

void    _HWEngine::SetStartSpeed(String Name, float Speed)
{
	if( HWCommon->Simulation )
	{
		return;
	}

	if( Motor->FindMotor(Name) != NULL )
		Motor->StartSpeed[Name] = Speed;
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

void   _HWEngine::EdgeSet(String Name, int IONo, bool Enable)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->EdgeOpen[Name][IONo] = Enable;
		return;
    }

	if( Motor->FindMotor(Name) != NULL )
		Motor->EdgeSet(Name, IONo, Enable);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

bool   _HWEngine::EdgeGet(String Name, int IONo)
{
	if( HWCommon->Simulation ) return HWEngineSimul->EdgeOpen[Name][IONo];

	if( Motor->FindMotor(Name) != NULL )
		return Motor->EdgeGet(Name, IONo);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);

	return false;
}
//---------------------------------------------------------------------------

// Kevin 2015.10.02 Add : Index Motor Hardware limit
bool _HWEngine::GetMotorEMG(String Name)
{
	if( Motor->FindMotor(Name) != NULL )
		return Motor->GetMotorEMG(Name);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);

	return false;
}
//---------------------------------------------------------------------------

void _HWEngine::StartHoming(String Name)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->StartHome[Name] = true;
		return;
	}

	if( Motor->FindMotor(Name) != NULL )
	{
		Motor->StartHome(Name);
	}
}
//---------------------------------------------------------------------------

bool  _HWEngine::IsHome(WideString Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->IsHome[Name];

	if( Motor->FindMotor(Name) != NULL )
	{
		if (Motor->Home[Name] == homEnd )return ioOn;
		else return ioOff;
	}
	else if( Linear->FindLinear(Name) != NULL )
	{
		return Linear->IsHome(Name);
	}
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);

	return ioOff;
}
//---------------------------------------------------------------------------

String  _HWEngine::Command(String Command)
{
	if( HWCommon->Simulation )
	{
		return "";
	}

	String result = Linear->Command(Command);
	return result;
}
//---------------------------------------------------------------------------

void   _HWEngine::Stop(WideString Name)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->Stop[Name] = true;
        return;
    }

	if( Motor->FindMotor(Name) != NULL )
		Motor->Stop(Name)  ;
	else if( Linear->FindLinear(Name) != NULL )
		Linear->Stop(Name);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

void    _HWEngine::SetAccTime(String Name, float Speed)
{
	if( HWCommon->Simulation )
	{
		return;
	}
	if( Motor->FindMotor(Name) != NULL )
		Motor-> AccTime [Name] = Speed;
	else if( Linear->FindLinear(Name) != NULL )
		Linear-> AccTime [Name] = Speed;
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

bool    _HWEngine::GetLimitPositive(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->LimitP[Name];
	return Motor->PositiveLimitOn[Name];
}
//---------------------------------------------------------------------------

bool    _HWEngine::GetLimitNegative(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->LimitN[Name];
	return Motor->NegativeLimitOn[Name];
}
//---------------------------------------------------------------------------

float  _HWEngine::GetReadEP(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->LP[Name];

	if( Motor->FindMotor(Name) != NULL )
		return Motor->Readep[Name];
	else if( Linear->FindLinear(Name) != NULL )
		return Linear->Readlp[Name];
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);

	return 0;
}
//---------------------------------------------------------------------------

void _HWEngine::SetLP(WideString Name, float newPos)
{
	if( HWCommon->Simulation )
	{
		return;
	}

	if( Motor->FindMotor(Name) != NULL )
		Motor->lp(Name, newPos);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

void _HWEngine:: SetEP(WideString Name, float newPos)
{
	if( HWCommon->Simulation )
	{
		return;
	}

	if( Motor->FindMotor(Name) != NULL )
		Motor->ep(Name, newPos);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

void _HWEngine::AllStop()
{
	TStringList* tmpList = new TStringList;
	tmpList->Clear();

	Motor->GetMotorList(tmpList);
	Linear->GetLinearList(tmpList);

	for( int i = 0; i < tmpList->Count; i++ )
	{
		String tmpName = tmpList->Strings[i];
		Stop(tmpName);
	}

	delete tmpList;
	tmpList  = NULL;
}
//---------------------------------------------------------------------------

void _HWEngine::HomeExecute()
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->HomeSequence();
		return;
	}
	Motor->HomeSequence();
}
//---------------------------------------------------------------------------

void _HWEngine::LoadData()
{
	IOList->LoadData();
	Motor ->LoadData();
	Linear->LoadData();
}
//---------------------------------------------------------------------------

