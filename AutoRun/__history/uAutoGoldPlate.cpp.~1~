//---------------------------------------------------------------------------
// JJangse 2018.07.12 : GoldPlate
#pragma hdrstop

#include "uAutoGoldPlate.h"

#include "uLogCommon.h"
#include "uHWEngineObject.h"
#include "uDMCIMComm.h"

#include "uXMLPosData.h"
#include "uXMLGoldPlate.h"
#include "uXMLSpeedData.h"
#include "uXMLRunData.h"

#include "uAutoStage.h"
#include "uAutoLinear.h"
#include "uAutoTester.h"

#include <IBUtils.hpp>
#include <memory>
//---------------------------------------------------------------------------
#pragma package(smart_init)

_AutoGoldPlate *AutoGoldPlate;
//---------------------------------------------------------------------------

_AutoGoldPlate::_AutoGoldPlate()
{
	JobDataList->Add("GoldPlate", jbl10, &GoldPlate);
	JobDataList->AddVariable("GoldPlate",  "Tester", "");
}

//---------------------------------------------------------------------------

_AutoGoldPlate::~_AutoGoldPlate()
{

}
//---------------------------------------------------------------------------

void _fastcall _AutoGoldPlate::GoldPlate(_JobData *Data)
{
	String Code = "";

	if (AutoStage->CheckRobotArmIn(Code) == true)
	{
		LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Robot arm check..NG")   ;
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
//		AutoLinear->LinearPowerOff(); 	// JJangse 2018.06.28 : AmpFault Error
		LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Robot arm check..NG")   ;
	}

	String sTesterUsed = Data->Variable["Tester"];

	switch(Data->Seq)
	{
		case 0 :
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Start -------------");
			Data->Seq++;
		break;

		case 1 :
			GoldPlateData->SetDefaultPath = "DATASECTION|GOLDPLATE";

			// Kevin Modify : Tip Cleaning Enable / Disable Ãß°¡
			if( GoldPlateData->Value["Enabled"]["Value"] == "1" )
			{
				LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Enabled -------------");
				DMCIMComm->GlassData["PPID"] = "SELF_CHECK_AUTORUN";
				LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] PPID : GOLDPLATED");
				Data->Seq++;
			}
			else
			{
				LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Disabled -------------");
				Data->Seq = 100;
			}
		break;

		case 2 :
			if ( AutoLinear->CheckProbeCardContact(Code) == true )
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] probe card separate..NG")    ;
				break;
			}
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] probe card separate..ok")    ;

			if (AutoStage->CheckRobotArmIn(Code) == true)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Robot arm check..NG")   ;
				break;
			}
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Robot arm check..ok")   ;

			if (AutoStage->CheckMoveSafe(Code) == false)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Lift/Align/Guide pin..NG") ;
				break;
			}
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Lift/Align/Guide pin..ok") ;
			Data->Seq = 10;
		break;


		case 10 :
			FLCount = StrToIntDef(GoldPlateData->Value["Front left contact"]["Value"] , 0)  ;
			FRCount = StrToIntDef(GoldPlateData->Value["Front right contact"]["Value"], 0)  ;
			RLCount = StrToIntDef(GoldPlateData->Value["Rear left contact"]["Value"]  , 0)  ;
			RRCount = StrToIntDef(GoldPlateData->Value["Rear right contact"]["Value"] , 0)  ;
			MaxContact = StrToIntDef(GoldPlateData->Value["Max Contact"]["Value"] , 0)  ;
			CleaningCount = StrToIntDef(GoldPlateData->Value["Contact Count"]["Value"] , 0)  ;

			// Kevin add 2014.11.05 : Pin LRA (진동 )
//				if( TipCleaningData->Value["PIN_LRA"]["Value"] == "True" ) PIN_LRA = true;
//				else                                                       PIN_LRA = false;
//				LRATime       = StrToIntDef(TipCleaningData->Value["PIN_LRA"]["Time"],1);
//				LRAIntensity  = StrToIntDef(TipCleaningData->Value["PIN_LRA"]["Intensity"],1);

			FLRun = false;
			FRRun = false;
			RLRun = false;
			RRRun = false;

			if (FLCount >= MaxContact) FLRun = true;
			if (FRCount >= MaxContact) FRRun = true;
			if (RLCount >= MaxContact) RLRun = true;
			if (RRCount >= MaxContact) RRRun = true;

			if (Data->Variable["FORCE"] == "TRUE")
			{
				FLRun = true;
				FRRun = true;
				RLRun = true;
				RRRun = true;

				LogEqp->AddLog("[CHECK] Golde Plate force ON");
			}
			if (FLRun == true || FRRun == true || RLRun == true || RRRun == true)
			{
				Data->Inc();
				LogEqp->AddLog("[CHECK] Gold Plate start");
			}
			else
			{
				LogEqp->AddLog("[CHECK] Gold Plate skip");
				Data->Seq = 100;
			}


		break;

		case 11 :
			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloatDef(GoldPlateData->Value["Stage"]["Theta"],0);
			JobDataList->Start("MoveThetaMotor");

			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloatDef(GoldPlateData->Value["Stage"]["Index"],0);
			JobDataList->Start("MoveIndexMotor");

			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Move Theta/Index Motor Move Start");
			Data->Seq++;
		break;

		case 12 :
			if (JobDataList->GetState("MoveThetaMotor") != jbsNone ) break;
			if (JobDataList->GetState("MoveIndexMotor") != jbsNone ) break;

			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Move Theta/Index Motor Move Finish");
			Data->Seq++;
		break;

		case 13 :
            if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
            JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Linear Safety Position Move");
			Data->Seq++;
		break;

		case 14 :
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			if (HWEngine->IsMovingAll() == true) break;
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Linear Safety Position Move Finish");

			JobDataList->Start("FRTipMotorDefault");
			JobDataList->Start("RRTipMotorDefault");
			Data->Seq++;
		break;

		case 15 :
			if (JobDataList->GetState("FRTipMotorDefault") != jbsNone ) break;
			if (JobDataList->GetState("RRTipMotorDefault") != jbsNone ) break;

			RanDomValue = RandomInteger(3000,3000);
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] RanDomValue : " + IntToStr(RanDomValue) );

			//Front Gantry
			JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(StrToFloat(GoldPlateData->Value["Front left head"]["X_Position"]) + RanDomValue);
			JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(StrToFloat(GoldPlateData->Value["Front right head"]["X_Position"]) + RanDomValue);
			JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(StrToFloat(GoldPlateData->Value["Front left head"]["Y_Position"]) + RanDomValue);
			JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(StrToFloat(GoldPlateData->Value["Rear left head"]["X_Position"]) + RanDomValue);
			JobDataList->Variable["MoveLinearAll"]["RR"] = FloatToStr(StrToFloat(GoldPlateData->Value["Rear right head"]["X_Position"]) + RanDomValue);
			JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(StrToFloat(GoldPlateData->Value["Rear left head"]["Y_Position"]) + RanDomValue);
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Front Linear Position Move");
			JobDataList->Start("MoveLinearAll");
			Data->Seq++;
		break;

		case 16 :
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			if (HWEngine->IsMovingAll() == true) break;
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Front Linear Position Move Finish");

			if (JobDataList->GetState("FLContact") != jbsNone ) break;
			if (JobDataList->GetState("FRContact") != jbsNone ) break;
			if (JobDataList->GetState("RLContact") != jbsNone ) break;
			if (JobDataList->GetState("RRContact") != jbsNone ) break;

			JobDataList->Start("FLContact");
			JobDataList->Start("FRContact");
			JobDataList->Start("RLContact");
			JobDataList->Start("RRContact");
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] FL, FR, RL, RR Contact Start");
			Data->Seq++;
		break;

		case 17 :
			if (JobDataList->GetState("FLContact") != jbsNone ) break;
			if (JobDataList->GetState("FRContact") != jbsNone ) break;
			if (JobDataList->GetState("RLContact") != jbsNone ) break;
			if (JobDataList->GetState("RRContact") != jbsNone ) break;
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] FL, FR, RL, RR Contact Finish");

			if( sTesterUsed == "TRUE" )
			{
				TesterDummy();
				JobDataList->Start("TCPIP_TesterGOLDPLATED");
				Data->Seq++;
			}
			else
			{
				Data->Seq = 30;
			}
		break;

		case 20 :
			if (JobDataList->GetState("TCPIP_TesterGOLDPLATED") != jbsNone ) break;
			Data->Seq++;
		break;

		case 21 :
			Data->Seq = 30;
		break;

		case 30 :
			JobDataList->Start("FLReady");
			JobDataList->Start("FRReady");
			JobDataList->Start("RLReady");
			JobDataList->Start("RRReady");
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] FL, FR, RL, RR  Ready Position Move Start");
			Data->Seq = 40;
		break;

		case 50 :
			if (JobDataList->GetState("FLReady") != jbsNone ) break;
			if (JobDataList->GetState("FRReady") != jbsNone ) break;
			if (JobDataList->GetState("RLReady") != jbsNone ) break;
			if (JobDataList->GetState("RRReady") != jbsNone ) break;
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] FL, FR, RL, RR Ready Position Move Finish");

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Linear Safety Position Move1");

			Data->Seq++;
		break;

		case 51 :
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			if (HWEngine->IsMovingAll() == true) break;
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] Linear Safety Position Move1 Finish");
			Data->Seq = 60;
		break;

		case 60 :
			Data->Seq++;
		break;

		case 61 :
			Data->Seq++;
		break;

		case 62 :
			Data->Seq = 100;
		break;

		case 100:
			LogEqp->AddLog("[_AutoGoldPlate][GoldPlate] finished -------------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _AutoGoldPlate::TesterDummy()
{
	String sPath = ExtractFilePath(Application->ExeName) + "Data\\GoldPlateDummyGlassData.dat";
	std::auto_ptr <TStringList> stList(new TStringList);
	std::auto_ptr <TStringList> stListSub(new TStringList);
	stList->Clear();
	stList->LoadFromFile(sPath);
	stListSub->Clear();
	stListSub->StrictDelimiter = true;

	for( int i = 0; i < stList->Count; i++ )
	{
		stListSub->CommaText = stList->Strings[i];
		DMCIMComm->GlassData[stListSub->Strings[0]] = stListSub->Strings[1];
	}

//	AutoTester->UseFLHead = true;
//	AutoTester->UseFRHead = true;
//	AutoTester->UseRLHead = true;
//	AutoTester->UseRRHead = true;
	RunData->RunData["MEAFL"]["GROUP"] = "1";
	RunData->RunData["MEAFR"]["GROUP"] = "2";
	RunData->RunData["MEARL"]["GROUP"] = "3";
	RunData->RunData["MEARR"]["GROUP"] = "4";
	RunData->RunData["MEAFL"]["SUBSITE"] = "9999";
	RunData->RunData["MEAFR"]["SUBSITE"] = "9999";
	RunData->RunData["MEARL"]["SUBSITE"] = "9999";
	RunData->RunData["MEARR"]["SUBSITE"] = "9999";
}
//---------------------------------------------------------------------------

