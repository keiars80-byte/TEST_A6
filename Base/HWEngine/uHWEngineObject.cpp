//---------------------------------------------------------------------------

#include <vcl.h>
#include <IniFiles.hpp>
#include <memory>

#pragma hdrstop

#include "uHWEngineObject.h"
#include "uHWCommon.h"
#include "uHWEngineSimul.h"

#include "uLogCommon.h"

#include "uMotorMC8020.h"   // 4Axis -> 8Axis JH.CHO
#include "uXMLPosData.h"
#include "uXMLRunData.h"


#include "uCK3M.h"
#include "uCK3MDriver.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

_HWEngine *HWEngine;

__fastcall _HWEngine::_HWEngine()
{
	ClearAllHW();

	String Path = ExtractFilePath(Application->ExeName) + "Setup.ini";

	std::unique_ptr<TIniFile>IniFile(new TIniFile(Path));

	CK3MEnable = IniFile->ReadBool("SYSTEM", "CK3M", false);
	UMACEnable = IniFile->ReadBool("SYSTEM", "UMAC", false);

	IOList = new _IOList();

	Motor = new TMotor();
	// Linear = new TLinear();
	if (CK3MEnable == true)
		CK3M = new TCK3M;
	else
		CK3M = NULL;
	if (UMACEnable == true)
		Linear = new TLinear();
	else
		Linear = NULL;

	MotorMC8020 = new TMotorMC8020(); // 4Axis -> 8Axis JH.CHO

	if( !HWCommon->Simulation )
	{
		if (CK3M    != NULL) CK3M->Open() ;
		if (Linear  != NULL) Linear->Open() ;
		if(IOList != NULL) IOList->Open(HWCommon->IOReset);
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

	if (IOList)
		delete IOList;
	if (Motor)
		delete Motor;
	if (Linear)
		delete Linear;
	if (HWEngineSimul)
		delete HWEngineSimul;
	if (MotorMC8020)
		delete MotorMC8020; // 4Axis -> 8Axis JH.CHO
	if (CK3M)
		delete CK3M; // 4Axis -> 8Axis JH.CHO

	IOList = NULL;
	Motor = NULL;
	Linear = NULL;
	HWEngineSimul = NULL;
	MotorMC8020 = NULL; // 4Axis -> 8Axis JH.CHO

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
		// 2015.09.11 Door Interlock
//		if( IOName == "Y045" || IOName == "Y044")
//		{
//			if( GetOnOff("SHUTTER_PULL_CHECK") == ioOff )
//			{
//				MessageDlg("Shutter Check. Please Pull Shutter.", mtError, TMsgDlgButtons() << mbOK, 0);
//				return;
//            }
//        }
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

	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
			return Linear->Readlp[Name];
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			return CK3M->Readlp[Name];
	}

	if (Motor->FindMotor(Name) != NULL)
		return Motor->Readlp[Name];
	else if (MotorMC8020->FindMotor(Name) != NULL) // 4Axis -> 8Axis JH.CHO
			return MotorMC8020->Readlp[Name];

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
    // tmp
	// JJangse 2018.07.11 : Auto Positive Limit Setting (Camera,Porbe,Card_XY,Theta)
//	bool ret = MotorMoveSaftyCheck(Name, newpos);
//	String msg = "";
//	if( ret == false )
//	{
//		msg = Name + " Position is Greate than Positive limit Position.";
//		MessageDlg(msg, mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
	//------------------------------------------------------------

	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
				Linear->Move(Name, newpos);
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			CK3M->Move(Name, newpos);
	}


	if (Motor->FindMotor(Name) != NULL)
		Motor->Move(Name, newpos);
	else if (MotorMC8020->FindMotor(Name) != NULL)
		MotorMC8020->Move(Name, newpos);
}
//---------------------------------------------------------------------------

bool    _HWEngine::GetIsMoving(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->IsMoving[Name];


	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
			return Linear->IsMoving[Name];
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			return CK3M->IsMoving[Name];
	}

	if (Motor->FindMotor(Name) != NULL)
		return Motor->IsMoving[Name];
	else if (MotorMC8020->FindMotor(Name) != NULL)
		return MotorMC8020->IsMoving[Name];
	// else
	// LogException->AddLog("[NOTFOUND] " + Name);

	return false;
}
//---------------------------------------------------------------------------

bool _HWEngine::IsMovingAll()
{	bool bMoving = false;

	TStringList* tmpList = new TStringList;
	tmpList->Clear();

	Motor->GetMotorList(tmpList);
//	Linear->GetLinearList(tmpList);
//	CK3M->GetLinearList(tmpList);

	if (Linear != NULL)
	{
		Linear->GetLinearList(tmpList);
	}

	if (CK3M != NULL)
	{
		 CK3M->GetLinearList(tmpList);
	}

	MotorMC8020->GetMotorList(tmpList);

	for (int i = 0; i < tmpList->Count; i++) {
		String tmpName = tmpList->Strings[i];
		if (GetIsMoving(tmpName) == true) {
			bMoving = true;
			break;
		}
	}

	delete tmpList;
	tmpList = NULL;

	return bMoving;
}
//---------------------------------------------------------------------------

void    _HWEngine::SetSpeed(String Name, float Speed)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->Speed[Name] = Speed;
		return;
    }
	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
			Linear->Speed[Name] = Speed;
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			CK3M->Speed[Name] = Speed;
	}


	if (Motor->FindMotor(Name) != NULL)
		Motor->Speed[Name] = Speed;
	else if (MotorMC8020->FindMotor(Name) != NULL) {
		MotorMC8020->Speed[Name] = Speed;
	}
}
//---------------------------------------------------------------------------

void   _HWEngine::CMovePositive(String Name)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->CMoveP[Name]= true;
		return;
    }

	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
		Linear->CMoveP(Name);
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
		CK3M->CMoveP(Name);

	}


	if (Motor->FindMotor(Name) != NULL)
		Motor->CMoveP(Name);
	else if (MotorMC8020->FindMotor(Name) != NULL)
		MotorMC8020->CMoveP(Name);
}
//---------------------------------------------------------------------------

void   _HWEngine::CMoveNegative(String Name)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->CMoveN[Name]= true;
		return;
	}

	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
			Linear->CMoveN(Name);
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			CK3M->CMoveN(Name);
	}


	if (Motor->FindMotor(Name) != NULL)
		Motor->CMoveN(Name);
	else if (MotorMC8020->FindMotor(Name) != NULL)
		MotorMC8020->CMoveN(Name);
	// else
}
//---------------------------------------------------------------------------

void    _HWEngine::SetStartSpeed(String Name, float Speed)
{
	if( HWCommon->Simulation )
	{
		return;
	}

	if (Motor->FindMotor(Name) != NULL)
		Motor->StartSpeed[Name] = Speed;
	if (MotorMC8020->FindMotor(Name) != NULL)
		MotorMC8020->StartSpeed[Name] = Speed;

}
//---------------------------------------------------------------------------

void   _HWEngine::EdgeSet(String Name, int IONo, bool Enable)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->EdgeOpen[Name][IONo] = Enable;
		return;
    }

	if (Motor->FindMotor(Name) != NULL)
		Motor->EdgeSet(Name, IONo, Enable);
	if (MotorMC8020->FindMotor(Name) != NULL)
		return MotorMC8020->EdgeSet(Name, IONo, Enable);
}
//---------------------------------------------------------------------------

bool   _HWEngine::EdgeGet(String Name, int IONo)
{
	if( HWCommon->Simulation ) return HWEngineSimul->EdgeOpen[Name][IONo];
	if (Motor->FindMotor(Name) != NULL)
		return Motor->EdgeGet(Name, IONo);
	if (MotorMC8020->FindMotor(Name) != NULL)
		return MotorMC8020->EdgeGet(Name, IONo);
	// else
	// LogException->AddLog("[NOTFOUND] " + Name);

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

	if (Motor->FindMotor(Name) != NULL) {
		Motor->StartHome(Name);
	}

	if (MotorMC8020->FindMotor(Name) != NULL) {
		MotorMC8020->StartHome(Name);
	}

}
//---------------------------------------------------------------------------

bool  _HWEngine::IsHome(WideString Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->IsHome[Name];
	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
			return Linear->IsHome(Name);
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			return CK3M->IsHome(Name);
	}


	if (Motor->FindMotor(Name) != NULL) {
#if defined(_WIN64)
		if (Motor->Home[Name] == (0x80))
			return ioOn;
#else
		if (Motor->Home[Name] == homEnd)
			return ioOn;
#endif
		else
			return ioOff;
	}

	else if (MotorMC8020->FindMotor(Name) != NULL) {
		if (MotorMC8020->Home[Name] == homEnd)
			return ioOn;
		else
			return ioOff;
	}
	// else
	// LogException->AddLog("[NOTFOUND] " + Name);

	return ioOff;
}
//---------------------------------------------------------------------------

String  _HWEngine::Command(String Command)
{
	if( HWCommon->Simulation )
	{
		return "";
	}

	String result ;
	if (CK3MEnable)
	{
		result = CK3M->Command(Command);
	}

	if (UMACEnable)
	{
		result = Linear->Command(Command);
	}



	return result;
}
//---------------------------------------------------------------------------

String _HWEngine::CK3MCommand(String Command) {
	if (HWCommon->Simulation) {
		return "";
	}

	String result = CK3M->Command(Command);
	return result;
}

String _HWEngine::Command(String Name, String Command) {


	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
			return Linear->Command(Command);
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			return CK3M->Command(Command);

	}

}


void   _HWEngine::Stop(WideString Name)
{
	if( HWCommon->Simulation )
	{
		HWEngineSimul->Stop[Name] = true;
        return;
    }

	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
			Linear->Stop(Name);
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			CK3M->Stop(Name);

	}


	if (Motor->FindMotor(Name) != NULL)
		Motor->Stop(Name);
	else if (MotorMC8020->FindMotor(Name) != NULL)
		MotorMC8020->Stop(Name);
}
//---------------------------------------------------------------------------

void    _HWEngine::SetAccTime(String Name, float Speed)
{
	if( HWCommon->Simulation )
	{
		return;
	}
	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
			Linear->AccTime[Name] = Speed;
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			CK3M->AccTime[Name] = Speed;

	}

	if (Motor->FindMotor(Name) != NULL)
		Motor->AccTime[Name] = Speed;
	else if (MotorMC8020->FindMotor(Name) != NULL)
		MotorMC8020->AccTime[Name] = Speed;
}
//---------------------------------------------------------------------------

bool    _HWEngine::GetLimitPositive(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->LimitP[Name];
	if (MotorMC8020->FindMotor(Name) != NULL) {
		return MotorMC8020->PositiveLimitOn[Name];
	}
	else {
		return Motor->PositiveLimitOn[Name];
	}
}
//---------------------------------------------------------------------------

bool    _HWEngine::GetLimitNegative(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->LimitN[Name];
	if (MotorMC8020->FindMotor(Name) != NULL) {
		return MotorMC8020->NegativeLimitOn[Name];
	}
	else {
		return Motor->NegativeLimitOn[Name];
	}
}
//---------------------------------------------------------------------------

float  _HWEngine::GetReadEP(String Name)
{
	if( HWCommon->Simulation ) return HWEngineSimul->LP[Name];

	if (Linear != NULL)
	{
		if (Linear->FindLinear(Name) != NULL)
			return Linear->Readlp[Name];
	}

	if (CK3M != NULL)
	{
		if (CK3M->FindLinear(Name) != NULL)
			return CK3M->Readlp[Name];

	}

	if (Motor->FindMotor(Name) != NULL)
		return Motor->Readep[Name];
	else if (MotorMC8020->FindMotor(Name) != NULL)
		return MotorMC8020->Readep[Name];
	// else
	// LogException->AddLog("[NOTFOUND] " + Name);

	return 0;
}
//---------------------------------------------------------------------------

void _HWEngine::SetLP(WideString Name, float newPos)
{
	if( HWCommon->Simulation )
	{
		return;
	}

	if (Motor->FindMotor(Name) != NULL)
		Motor->lp(Name, newPos);
	else if (MotorMC8020->FindMotor(Name) != NULL)
		return MotorMC8020->lp(Name, newPos);
}
//---------------------------------------------------------------------------

void _HWEngine:: SetEP(WideString Name, float newPos)
{
	if( HWCommon->Simulation )
	{
		return;
	}

	if (Motor->FindMotor(Name) != NULL)
		Motor->ep(Name, newPos);
	else if (MotorMC8020->FindMotor(Name) != NULL)
		return MotorMC8020->ep(Name, newPos);
	// else
}
//---------------------------------------------------------------------------

void _HWEngine::AllStop()
{
	TStringList* tmpList = new TStringList;
	tmpList->Clear();


	Motor->GetMotorList(tmpList);
//	Linear->GetLinearList(tmpList);
//	CK3M->GetLinearList(tmpList);

	if (Linear != NULL)
	{
		Linear->GetLinearList(tmpList);
	}

	if (CK3M != NULL)
	{
		 CK3M->GetLinearList(tmpList);
	}

	MotorMC8020->GetMotorList(tmpList);

	for (int i = 0; i < tmpList->Count; i++) {
		String tmpName = tmpList->Strings[i];
		Stop(tmpName);
	}

	delete tmpList;
	tmpList = NULL;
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
	Motor->LoadData();
	if (Linear != NULL) Linear->LoadData();
 	if (CK3M != NULL)	CK3M->LoadData();

	MotorMC8020->LoadData();
}
//--------------------------------------------------------------------------


TMotorMcx314Parameter* _HWEngine::FindMotor(String Name)
{
	TMotorMcx314Parameter *tmpM = Motor->FindMotor(Name);

	if (tmpM != NULL) {
		return tmpM;
	}

	tmpM = MotorMC8020->FindMotor(Name);

	if (tmpM != NULL) {
		return tmpM;
	}

	return NULL;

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

//	if( MotorType == "FRONT_LEFT_PROBER" )			{	PrbPLimitPos = StrToFloat(PosData->Value["FRONT_LEFT_POS"]["Probe card Limit"]["Value"]); }
	if( MotorType == "FRONT_LEFT_PROBER" )			{	PrbPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FLPrbPLimit"]);		}
	else if( MotorType == "FRONT_RIGHT_PROBER" )	{	PrbPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FRPrbPLimit"]);		}
	else if( MotorType == "REAR_LEFT_PROBER" )		{	PrbPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["RLPrbPLimit"]);		}
	else if( MotorType == "REAR_RIGHT_PROBER" )		{	PrbPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["RRPrbPLimit"]);		}
	else if( MotorType == "FRONT_LEFT_CAMERA" )		{	CmrPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FLCmrPLimit"]);		}
	else if( MotorType == "FRONT_RIGHT_CAMERA" )	{	CmrPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FRCmrPLimit"]);		}
	else if( MotorType == "REAR_LEFT_CAMERA" )		{	CmrPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["RLCmrPLimit"]);		}
	else if( MotorType == "REAR_RIGHT_CAMERA" )		{	CmrPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["RRCmrPLimit"]);		}
//	else if( MotorType == "FRONT_LEFT_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FLCard"]["PrbCardXLimit"]);	}
//	else if( MotorType == "FRONT_LEFT_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FLCard"]["PrbCardYLimit"]);	}
//	else if( MotorType == "FRONT_CENTER_X" )		{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FCCard"]["PrbCardXLimit"]);	}
//	else if( MotorType == "FRONT_CENTER_Y" )		{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FCCard"]["PrbCardYLimit"]);	}
//	else if( MotorType == "FRONT_RIGHT_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FRCard"]["PrbCardXLimit"]);	}
//	else if( MotorType == "FRONT_RIGHT_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["FRCard"]["PrbCardYLimit"]);	}
//	else if( MotorType == "REAR_LEFT_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RLCard"]["PrbCardXLimit"]);	}
//	else if( MotorType == "REAR_LEFT_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RLCard"]["PrbCardYLimit"]);	}
//	else if( MotorType == "REAR_CENTER_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RCCard"]["PrbCardXLimit"]);	}
//	else if( MotorType == "REAR_CENTER_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RCCard"]["PrbCardYLimit"]);	}
//	else if( MotorType == "REAR_RIGHT_X" )			{	CardXPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RRCard"]["PrbCardXLimit"]);	}
//	else if( MotorType == "REAR_RIGHT_Y" )			{	CardYPLimitPos = StrToFloat(PosData->Value["APLIMIT"]["RRCard"]["PrbCardYLimit"]);	}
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
//
	return ret;
}
//---------------------------------------------------------------------------

