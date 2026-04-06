//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uHWEngineObject.h"
#include "uHWCommon.h"
#include "uHWEngineSimul.h"

#include "uLogCommon.h"

#include "uAutoLinear.h"  // Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
#include "uCommon.h"      // Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
#include "uXMLPosData.h"
#include "uXMLRunData.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

_HWEngine *HWEngine;

__fastcall _HWEngine::_HWEngine()
{
	ClearAllHW();

	IOList = new _IOList();

	Motor  = new TMotor ();
	MotorMC8020  = new TMotorMC8020 ();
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
	if( MotorMC8020 )  delete MotorMC8020;

	IOList        = NULL;
	Motor         = NULL;
	MotorMC8020  = NULL;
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
	if( HWCommon->Simulation ) return HWEngineSimul->LP[Name];

	if( Motor->FindMotor(Name) != NULL )
			return Motor->Readlp[Name];
	else if( MotorMC8020->FindMotor(Name) != NULL )
			return MotorMC8020->Readlp[Name];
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

	// JJangse 2018.07.11 : Auto Positive Limit Setting (Camera,Porbe,Card_XY,Theta)
	bool ret = MotorMoveSaftyCheck(Name, newpos);
	String msg = "";
	if( ret == false )
	{
		msg = Name + " Position is Greate than Positive limit Position.";
		MessageDlg(msg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	//------------------------------------------------------------

	if( Motor->FindMotor(Name) != NULL )
		Motor->Move(Name, newpos);
	else if( MotorMC8020->FindMotor(Name) != NULL )
		MotorMC8020->Move(Name, newpos);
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
		return MotorMC8020->IsMoving[Name];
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
	MotorMC8020->GetMotorList(tmpList);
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
	{
		MotorMC8020-> Speed[Name] = Speed;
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
		MotorMC8020->CMoveP(Name);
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
		MotorMC8020->CMoveN(Name);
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
		MotorMC8020->StartSpeed[Name] = Speed;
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
		MotorMC8020->EdgeSet(Name, IONo, Enable);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

bool   _HWEngine::EdgeGet(String Name, int IONo)
{
	if( HWCommon->Simulation ) return HWEngineSimul->EdgeOpen[Name][IONo];

	if( Motor->FindMotor(Name) != NULL )
		return Motor->EdgeGet(Name, IONo);
	else if( MotorMC8020->FindMotor(Name) != NULL )
		return MotorMC8020->EdgeGet(Name, IONo);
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
	{
		MotorMC8020->StartHome(Name);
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
	{
		if (MotorMC8020->Home[Name] == homEnd )return ioOn;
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
		MotorMC8020->Stop(Name)  ;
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
		MotorMC8020-> AccTime [Name] = Speed;
	else if( Linear->FindLinear(Name) != NULL )
		Linear-> AccTime [Name] = Speed;
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

bool    _HWEngine::GetLimitPositive(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->LimitP[Name];
	if( MotorMC8020->FindMotor(Name) != NULL )
	{
		return MotorMC8020->PositiveLimitOn[Name];
	}
	else
	{
		return Motor->PositiveLimitOn[Name];
	}
}
//---------------------------------------------------------------------------

bool    _HWEngine::GetLimitNegative(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->LimitN[Name];
//	return Motor->NegativeLimitOn[Name];
	if( MotorMC8020->FindMotor(Name) != NULL )
	{
		return MotorMC8020->NegativeLimitOn[Name];
	}
	else
	{
		return Motor->NegativeLimitOn[Name];
	}
}
//---------------------------------------------------------------------------

float  _HWEngine::GetReadEP(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->LP[Name];

	if( Motor->FindMotor(Name) != NULL )
		return Motor->Readep[Name];
	else if( MotorMC8020->FindMotor(Name) != NULL )
		return MotorMC8020->Readep[Name];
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
		MotorMC8020->lp(Name, newPos);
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
	else if( MotorMC8020->FindMotor(Name) != NULL )
		MotorMC8020->ep(Name, newPos);
//	else
//		LogException->AddLog("[NOTFOUND] " + Name);
}
//---------------------------------------------------------------------------

void _HWEngine::AllStop()
{
	TStringList* tmpList = new TStringList;
	tmpList->Clear();

	Motor->GetMotorList(tmpList);
	MotorMC8020->GetMotorList(tmpList);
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
	MotorMC8020->HomeSequence();
}
//---------------------------------------------------------------------------

void _HWEngine::LoadData()
{
	IOList->LoadData();
	Motor ->LoadData();
	MotorMC8020 ->LoadData();
	Linear->LoadData();
}
//---------------------------------------------------------------------------
// JJangse 2018.07.11 : Auto Positive Limit Setting (Camera,Porbe,Card_XY,Theta)
bool _HWEngine::MotorMoveSaftyCheck(String MotorType, float Pos)
{
	bool ret = true;

	float PrbPLimitPos 		= 0.0;
	float CmrPLimitPos 		= 0.0;
	float CardXPLimitPos 	= 0.0;
	float CardYPLimitPos 	= 0.0;
	float ThetaPLimitPos 	= 0.0;
	float LiftPLimitPos 	= 0.0;

	if( RunData->RunData["RUN"]["INIT"] != "INIT" )
	{
		LogEqp->AddLog("Not yet initialized - MotorMoveSaftyCheck");
		return ret;
	}

	if( MotorType == "FRONT_LEFT_PROBER" )			{	PrbPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FLPrbPLimit"]);		}
	else if( MotorType == "FRONT_RIGHT_PROBER" )	{	PrbPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FRPrbPLimit"]);		}
	else if( MotorType == "REAR_LEFT_PROBER" )		{	PrbPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["RLPrbPLimit"]);		}
	else if( MotorType == "REAR_RIGHT_PROBER" )		{	PrbPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["RRPrbPLimit"]);		}
	else if( MotorType == "FRONT_LEFT_CAMERA" )		{	CmrPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FLCmrPLimit"]);		}
	else if( MotorType == "FRONT_RIGHT_CAMERA" )	{	CmrPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FRCmrPLimit"]);		}
	else if( MotorType == "REAR_LEFT_CAMERA" )		{	CmrPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["RLCmrPLimit"]);		}
	else if( MotorType == "REAR_RIGHT_CAMERA" )		{	CmrPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["RRCmrPLimit"]);		}
	else if( MotorType == "FRONT_LEFT_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FLCard"]["PrbCardXLimit"]);	}
	else if( MotorType == "FRONT_LEFT_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FLCard"]["PrbCardYLimit"]);	}
	else if( MotorType == "FRONT_CENTER_X" )		{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FCCard"]["PrbCardXLimit"]);	}
	else if( MotorType == "FRONT_CENTER_Y" )		{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FCCard"]["PrbCardYLimit"]);	}
	else if( MotorType == "FRONT_RIGHT_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FRCard"]["PrbCardXLimit"]);	}
	else if( MotorType == "FRONT_RIGHT_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FRCard"]["PrbCardYLimit"]);	}
	else if( MotorType == "REAR_LEFT_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RLCard"]["PrbCardXLimit"]);	}
	else if( MotorType == "REAR_LEFT_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RLCard"]["PrbCardYLimit"]);	}
	else if( MotorType == "REAR_CENTER_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RCCard"]["PrbCardXLimit"]);	}
	else if( MotorType == "REAR_CENTER_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RCCard"]["PrbCardYLimit"]);	}
	else if( MotorType == "REAR_RIGHT_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RRCard"]["PrbCardXLimit"]);	}
	else if( MotorType == "REAR_RIGHT_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RRCard"]["PrbCardYLimit"]);	}
	else if( MotorType == "STAGE_THETA" )			{	ThetaPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["Theta"]["ThetaPLimit"]);		}
	else if( MotorType == "LIFT_1" )				{	LiftPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["Lift"]["LiftPLimit"]);		}
	else if( MotorType == "LIFT_2" )				{	LiftPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["Lift"]["LiftPLimit"]);		}

	if( MotorType == "FRONT_LEFT_PROBER" || MotorType == "FRONT_RIGHT_PROBER" ||
		MotorType == "REAR_LEFT_PROBER"  || MotorType == "REAR_RIGHT_PROBER" )
	{
		if( Pos > PrbPLimitPos )
		{
			LogEqp->AddLog("Probe Position is Greate than Positive limit Position");
			ret = false;
		}
	}
	else if( MotorType == "FRONT_LEFT_CAMERA" || MotorType == "FRONT_RIGHT_CAMERA" ||
			 MotorType == "REAR_LEFT_CAMERA"  || MotorType == "REAR_RIGHT_CAMERA" )
	{
		if( Pos > CmrPLimitPos )
		{
			LogEqp->AddLog("Camera Position is Greate than Positive limit Position");
			ret = false;
		}
	}
	else if( MotorType == "FRONT_LEFT_X" || MotorType == "FRONT_CENTER_X" || MotorType == "FRONT_RIGHT_X" ||
			 MotorType == "REAR_LEFT_X"  || MotorType == "REAR_CENTER_X" || MotorType == "REAR_RIGHT_X" )
	{
		if( Pos > CardXPLimitPos )
		{
			LogEqp->AddLog("Card X Position is Greate than Positive limit Position");
			ret = false;
		}
	}
	else if( MotorType == "FRONT_LEFT_Y" || MotorType == "FRONT_CENTER_Y" || MotorType == "FRONT_RIGHT_Y" ||
			 MotorType == "REAR_LEFT_Y"  || MotorType == "REAR_CENTER_Y" || MotorType == "REAR_RIGHT_Y" )
	{
		if( Pos > CardYPLimitPos )
		{
			LogEqp->AddLog("Card Y Position is Greate than Positive limit Position");
			ret = false;
		}
	}
	else if( MotorType == "STAGE_THETA" )
	{
		if( Pos > ThetaPLimitPos )
		{
			LogEqp->AddLog("Theta Position is Greate than Positive limit Position");
			ret = false;
		}
	}
	else if( MotorType == "LIFT_1" || MotorType == "LIFT_2" )
	{
		if( Pos > LiftPLimitPos )
		{
			LogEqp->AddLog("Lift Position is Greate than Positive limit Position");
			ret = false;
		}
	}

	return ret;
}
//---------------------------------------------------------------------------

