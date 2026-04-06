//---------------------------------------------------------------------------


#pragma hdrstop

#include "uAutoTipCleaning.h"

#include "uLogCommon.h"
#include "uHWEngineObject.h"

#include "uXMLPosData.h"
#include "uXMLTipCleaning.h"
#include "uXMLSpeedData.h"

#include "uAutoStage.h"
#include "uAutoLinear.h"

#include <IBUtils.hpp>

//---------------------------------------------------------------------------

#pragma package(smart_init)

_AutoTipCleaning *AutoTipCleaning;
//---------------------------------------------------------------------------

_AutoTipCleaning::_AutoTipCleaning()
{
	JobDataList->Add("TipCleaning"         , jbl10     , &TipCleaning);
	JobDataList->AddVariable("TipCleaning",  "FORCE"   , false       );
	JobDataList->AddVariable("TipCleaning",  "PIN_LRA" , false       );   // Kevin add 2014.11.05 : Pin LRA (Áøµ¿ )

	JobDataList->Add("TipCleaning_2"         , jbl10     , &TipCleaning);
	JobDataList->AddVariable("TipCleaning_2",  "FORCE"   , false       );
	JobDataList->AddVariable("TipCleaning_2",  "PIN_LRA" , false       );   // Kevin add 2014.11.05 : Pin LRA (Áøµ¿ )

	JobDataList->Add("CameraReadyTipCleaning"          , jbl10    , &CameraReadyTipCleaning);

	JobDataList->Add("CameraReadyTipCleaning_2"          , jbl10    , &CameraReadyTipCleaning_2);

	TipHistory = new TStringList();
}
//---------------------------------------------------------------------------

_AutoTipCleaning::~_AutoTipCleaning()
{
	if( NULL != TipHistory )
	{
		delete TipHistory;
		TipHistory = NULL;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTipCleaning::CameraReadyTipCleaning(_JobData *Data)
{
	int Speed = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("Camera Ready for Tip cleaning Start -------------");
			Data->Inc();
		break;

		case 1 :
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_CAMERA"]   = Speed;
			HWEngine->Speed["FRONT_RIGHT_CAMERA"]  = Speed;
			HWEngine->Speed["REAR_LEFT_CAMERA"]    = Speed;
			HWEngine->Speed["REAR_RIGHT_CAMERA"]   = Speed;
			Data->Inc();
		break;

		case 2 :
			HWEngine->Move["FRONT_LEFT_CAMERA"]  = StrToFloat(TipCleaningData->Value["Front left head"]["Camera"]);
			HWEngine->Move["FRONT_RIGHT_CAMERA"] = StrToFloat(TipCleaningData->Value["Front right head"]["Camera"]);
			HWEngine->Move["REAR_LEFT_CAMERA"]   = StrToFloat(TipCleaningData->Value["Rear left head"]["Camera"]);
			HWEngine->Move["REAR_RIGHT_CAMERA"]  = StrToFloat(TipCleaningData->Value["Rear right head"]["Camera"]);
			LogEqp->AddLog("[CMD] FL camera move : " + TipCleaningData->Value["Front left head"]["Camera"]);
			LogEqp->AddLog("[CMD] FR camera move : " + TipCleaningData->Value["Front right head"]["Camera"]);
			LogEqp->AddLog("[CMD] RL camera move : " + TipCleaningData->Value["Rear left head"]["Camera"]);
			LogEqp->AddLog("[CMD] RR camera move : " + TipCleaningData->Value["Rear right head"]["Camera"]);
			Data->Inc();
		break;

		case 3 :
			if( HWEngine->IsMoving["FRONT_LEFT_CAMERA"] ) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] ) break;
			if( HWEngine->IsMoving["REAR_LEFT_CAMERA"] ) break;
			if( HWEngine->IsMoving["REAR_RIGHT_CAMERA"] ) break;

			Data->Seq = 10;
		break;

		case 10 :
			Data->Stop();
			LogEqp->AddLog("Camera Ready for Tip cleaning Finished -------------");
		break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTipCleaning::CameraReadyTipCleaning_2(_JobData *Data)
{
	int Speed = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("Camera Ready for Tip cleaning 2 Start -------------");
			Data->Inc();
		break;

		case 1 :
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_CAMERA"]   = Speed;
			HWEngine->Speed["FRONT_RIGHT_CAMERA"]  = Speed;
			HWEngine->Speed["REAR_LEFT_CAMERA"]    = Speed;
			HWEngine->Speed["REAR_RIGHT_CAMERA"]   = Speed;
			Data->Inc();
		break;

		case 2 :
			HWEngine->Move["FRONT_LEFT_CAMERA"]  = StrToFloat(TipCleaningData->Value["Front left head_2"]["Camera"]);
			HWEngine->Move["FRONT_RIGHT_CAMERA"] = StrToFloat(TipCleaningData->Value["Front right head_2"]["Camera"]);
			HWEngine->Move["REAR_LEFT_CAMERA"]   = StrToFloat(TipCleaningData->Value["Rear left head_2"]["Camera"]);
			HWEngine->Move["REAR_RIGHT_CAMERA"]  = StrToFloat(TipCleaningData->Value["Rear right head_2"]["Camera"]);
			LogEqp->AddLog("[CMD] FL camera move : " + TipCleaningData->Value["Front left head_2"]["Camera"]);
			LogEqp->AddLog("[CMD] FR camera move : " + TipCleaningData->Value["Front right head_2"]["Camera"]);
			LogEqp->AddLog("[CMD] RL camera move : " + TipCleaningData->Value["Rear left head_2"]["Camera"]);
			LogEqp->AddLog("[CMD] RR camera move : " + TipCleaningData->Value["Rear right head_2"]["Camera"]);
			Data->Inc();
		break;

		case 3 :
			if( HWEngine->IsMoving["FRONT_LEFT_CAMERA"] ) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] ) break;
			if( HWEngine->IsMoving["REAR_LEFT_CAMERA"] ) break;
			if( HWEngine->IsMoving["REAR_RIGHT_CAMERA"] ) break;

			Data->Seq = 10;
		break;

		case 10 :
			Data->Stop();
			LogEqp->AddLog("Camera Ready for Tip cleaning 2 Finished -------------");
		break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTipCleaning::TipCleaning(_JobData *Data)
{
	String Code 	= "";
	String path 	= "";
	String sFName 	= "";

	switch(Data->Seq)
    {
		case 0 :
			TipCleaningData->SetDefaultPath = "DATASECTION|TIPCLEANING";   // Kevin Modify : TipCleaning Error modify

			// Kevin Modify : Tip Cleaning Enable / Disable 추가
			if( TipCleaningData->Value["Enabled"]["Value"] == "1" )
			{
				LogEqp->AddLog("");
				LogEqp->AddLog("Tip cleaning 1 Start -------------");
				Data->Seq    = 10;
				ContactCount = 0;

				if( TipHistory != NULL )
				{
					String msg = "";
					msg = FormatDateTime("[yyyy-mm-dd hh:mm:ss:zz]",Now()) + " Tip Cleaning 시작";
					TipHistory->Add(msg);

					if( TipHistory->Count > 10 ){
						 TipHistory->Delete(0);
					}

					// Shinsw Tmp : 경로 Ini 파일로 변경 예정
					path = "D:\\OLED_A6DCT01Y_DCTU-MAIN\\";
					sFName = path + "TipHistory.log";
					if( true != FileExists(sFName))
					{
						ForceDirectories(path);
						LogEqp->AddLog("[TipCleaning] Created directory : " + path);
                    }
					TipHistory->SaveToFile(sFName);
				}
			}
			else
			{
				LogEqp->AddLog("Tip Cleanning Disabled.");
				Data->Seq = 900;
			}
			break;

		case 10 :
			Data->Inc();
			ContactCount = 1;
			break;

		case 11:
			FLCount 		= StrToIntDef(TipCleaningData->Value["Front left contact" ]["Value"] , 0);
			FRCount 		= StrToIntDef(TipCleaningData->Value["Front right contact"]["Value"] , 0);
			RLCount 		= StrToIntDef(TipCleaningData->Value["Rear left contact"  ]["Value"] , 0);
			RRCount 		= StrToIntDef(TipCleaningData->Value["Rear right contact" ]["Value"] , 0);
			MaxContact 		= StrToIntDef(TipCleaningData->Value["Max Contact"		  ]["Value"] , 0);
			CleaningCount 	= StrToIntDef(TipCleaningData->Value["Contact Count"	  ]["Value"] , 0);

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

				LogEqp->AddLog("[CHECK] Tip cleaning force ON");
			}
			if (FLRun == true || FRRun == true || RLRun == true || RRRun == true)
			{
				Data->Inc();
				LogEqp->AddLog("[CHECK] Tip cleaning start");
			}
			else
			{
				LogEqp->AddLog("[CHECK] Tip cleaning skip");
				Data->Seq = 900;
			}
			break;

		case 12 :
			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloatDef(TipCleaningData->Value["Stage"]["Index"],0);
			JobDataList->Start("MoveIndexMotor");

			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloatDef(TipCleaningData->Value["Stage"]["Theta"],0);
			JobDataList->Start("MoveThetaMotor");

			Data->Seq++;
        break;

       case 13 :
             if (JobDataList->GetState("MoveIndexMotor") != jbsNone ) break;
             if (JobDataList->GetState("MoveThetaMotor") != jbsNone ) break;
             Data->Seq++;
        break;

        case 14 :
		{
			Code = "";
			if (AutoLinear->CheckProbeCardContact(Code) == true)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] probe card separate..NG")    ;
				break;
			}

			LogEqp->AddLog("[CHECK] probe card separate..ok")    ;

			Code = "";
			if (AutoStage->CheckRobotArmIn(Code) == true)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Robot arm check..NG")   ;
				break;
			}

			LogEqp->AddLog("[CHECK] Robot arm check..ok")   ;

			Code = "";
			if (AutoStage->CheckMoveSafe(Code) == false)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Lift/Align/Guide pin..NG") ;

				break;
			}
			LogEqp->AddLog("[CHECK] Lift/Align/Guide pin..ok") ;

			Data->Seq = 100;
		}
		break;

        case 100:
            if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
            JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			JobDataList->Start("CameraReadyTipCleaning");

			Data->Seq++;
			break;

		case 101:
		{
			if (JobDataList->GetState("CameraReadyTipCleaning") != jbsNone ) break;
			if (JobDataList->GetState("MoveLinearAll") 			!= jbsNone ) break;

			if (HWEngine->IsMovingAll() == true) break;

			TipCleaningData->SetDefaultPath = "DATASECTION|TIPCLEANING";

			int XRANGE = StrToInt(TipCleaningData->Value["RECIPE"]["XRANGE"]);
			int YRANGE = StrToInt(TipCleaningData->Value["RECIPE"]["YRANGE"]);
			int XSTEP = StrToInt(TipCleaningData->Value["RECIPE"]["XSTEP"]);
			int YSTEP = StrToInt(TipCleaningData->Value["RECIPE"]["YSTEP"]);
			int XIDX = StrToInt(TipCleaningData->Value["RECIPE"]["XIDX"]);
			int YIDX = StrToInt(TipCleaningData->Value["RECIPE"]["YIDX"]);
			int CYCLE_CNT = StrToInt(TipCleaningData->Value["RECIPE"]["CYCLE_CNT"]);



			float ypos = YSTEP * YIDX;

			if( ypos > YRANGE )
			{
//				XIDX = 0;
				XIDX++;
				YIDX = 0;
				ypos = 0;
			}
			else
			{
				YIDX++;
            }

			float xpos = XSTEP * XIDX;

			if( xpos > XRANGE )
			{
				CYCLE_CNT++;
				XIDX = 0;
				xpos = 0;
			}

			TipCleaningData->Value["RECIPE"]["XIDX"] = IntToStr(XIDX);
			TipCleaningData->Value["RECIPE"]["YIDX"] = IntToStr(YIDX);
			TipCleaningData->Value["RECIPE"]["CYCLE_CNT"] = IntToStr(CYCLE_CNT);
			TipCleaningData->Save();

			LogEqp->AddLog("[TIP_CLEANING] XIDX : " + IntToStr(XIDX));
			LogEqp->AddLog("[TIP_CLEANING] YIDX : " + IntToStr(YIDX));
			LogEqp->AddLog("[TIP_CLEANING] CYCLE_CNT : " + IntToStr(CYCLE_CNT));
			LogEqp->AddLog("[TIP_CLEANING] STEP * XIDX POS : " + FloatToStr(xpos));
			LogEqp->AddLog("[TIP_CLEANING] STEP * YIDX POS : " + FloatToStr(ypos));

			// Kevin add 2014.11.19 : Probe Card push/pull move to default position.
			JobDataList->Start("FLTipMotorDefault");
			JobDataList->Start("FRTipMotorDefault");
			JobDataList->Start("RLTipMotorDefault");
			JobDataList->Start("RRTipMotorDefault");



			JobDataList->Variable["MoveLinearAll"]["FL"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Front left head"]["X_Position"]) + xpos);
			JobDataList->Variable["MoveLinearAll"]["FR"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Front right head"]["X_Position"]) + xpos);
			JobDataList->Variable["MoveLinearAll"]["FG"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Front left head"]["Y_Position"]) + ypos);

			JobDataList->Variable["MoveLinearAll"]["RL"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Rear left head"]["X_Position"]) + xpos);
			JobDataList->Variable["MoveLinearAll"]["RR"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Rear right head"]["X_Position"]) + xpos);
			JobDataList->Variable["MoveLinearAll"]["RG"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Rear left head"]["Y_Position"]) + ypos);

			JobDataList->Start("MoveLinearAll");

			Data->Seq++;
		}
		break;

		case 102:
			// Kevin add 2014.11.19 : Probe Card push/pull move to default position.
			if (JobDataList->GetState("FLTipMotorDefault") != jbsNone ) break;
			if (JobDataList->GetState("FRTipMotorDefault") != jbsNone ) break;
			if (JobDataList->GetState("RLTipMotorDefault") != jbsNone ) break;
			if (JobDataList->GetState("RRTipMotorDefault") != jbsNone ) break;

			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			if (JobDataList->GetState("FLContact") != jbsNone ) break;
			if (JobDataList->GetState("FRContact") != jbsNone ) break;
			if (JobDataList->GetState("RLContact") != jbsNone ) break;
			if (JobDataList->GetState("RRContact") != jbsNone ) break;

			JobDataList->Start("FLContact");
			JobDataList->Start("FRContact");
			JobDataList->Start("RLContact");
			JobDataList->Start("RRContact");

            Data->Seq++;
			break;

        case 103:
			if (JobDataList->GetState("FLContact") != jbsNone ) break;
			if (JobDataList->GetState("FRContact") != jbsNone ) break;
			if (JobDataList->GetState("RLContact") != jbsNone ) break;
			if (JobDataList->GetState("RRContact") != jbsNone ) break;

			// Kevin add 2014.11.05 : Pin LRA (진동 )
//			if( PIN_LRA == true )
//			{
//				JobDataList->Variable["FLPinLRA"]["Time"]      = LRATime;
//				JobDataList->Variable["FLPinLRA"]["Intensity"] = LRAIntensity;
//				JobDataList->Start("FLPinLRA");
//
//				JobDataList->Variable["FRPinLRA"]["Time"]      = LRATime;
//				JobDataList->Variable["FRPinLRA"]["Intensity"] = LRAIntensity;
//				JobDataList->Start("FRPinLRA");
//
//				JobDataList->Variable["RLPinLRA"]["Time"]      = LRATime;
//				JobDataList->Variable["RLPinLRA"]["Intensity"] = LRAIntensity;
//				JobDataList->Start("RLPinLRA");
//
//				JobDataList->Variable["RRPinLRA"]["Time"]      = LRATime;
//				JobDataList->Variable["RRPinLRA"]["Intensity"] = LRAIntensity;
//				JobDataList->Start("RRPinLRA");
//			}

			Data->Seq++;
			break;

		case 104:
			// Kevin add 2014.11.05 : Pin LRA (진동 )
//			if( JobDataList->GetState("FLPinLRA") != jbsNone ) break;
//			if( JobDataList->GetState("FRPinLRA") != jbsNone ) break;
//			if( JobDataList->GetState("RLPinLRA") != jbsNone ) break;
//			if( JobDataList->GetState("RRPinLRA") != jbsNone ) break;

			JobDataList->Start("AllProbeCardUpReady");
			Data->Inc();
			break;

        case 105:
			if (JobDataList->GetState("AllProbeCardUpReady") != jbsNone ) break;

			LogEqp->AddLog("[CHECK] Tip Cleaning : (" + IntToStr(ContactCount) + " / "  + IntToStr(CleaningCount) + ")");
			if (ContactCount >= CleaningCount)
            {
                Data->Seq = 106;
            }
            else
            {
                Data->Seq = 101;
				ContactCount++;
            }
            break;

        case 106:
            if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
            JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			Data->Inc();
			break;

        case 107:
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
            Data->Inc();
            break;

		case 108:
			// Kevin Modify : Tip Cleaning Enable / Disable 추가
			TipCleaningData->Value["Front left contact"]["Value"] = 0;
			LogEqp->AddLog("[CMD] FL tip contact counter reset") ;

			TipCleaningData->Value["Front right contact"]["Value"] = 0;
			LogEqp->AddLog("[CMD] FR tip contact counter reset") ;

			TipCleaningData->Value["Rear left contact"]["Value"] = 0;
			LogEqp->AddLog("[CMD] RL tip contact counter reset") ;

			TipCleaningData->Value["Rear right contact"]["Value"] = 0;
			LogEqp->AddLog("[CMD] RR tip contact counter reset") ;

			TipCleaningData->Save();
			Data->Seq = 900;
			break;

		case 900:
			Data->Variable["FORCE"] = "FALSE";
			// Kevin Modify : Tip Cleaning Enable / Disable 추가
			LogEqp->AddLog("Tip cleaning 1 finished -------------");
//			JobDataList->Start("TipCleaning_2");
			Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoTipCleaning::TipCleaning_2(_JobData *Data)
{
	String Code 	= "";
	String path 	= "";
	String sFName 	= "";

	switch(Data->Seq)
    {
		case 0 :
			TipCleaningData->SetDefaultPath = "DATASECTION|TIPCLEANING";   // Kevin Modify : TipCleaning Error modify

			// Kevin Modify : Tip Cleaning Enable / Disable 추가
			if( TipCleaningData->Value["Enabled_2"]["Value"] == "1" )
			{
				LogEqp->AddLog("");
				LogEqp->AddLog("Tip cleaning 2 Start -------------");
				Data->Seq    = 10;
				ContactCount = 0;

				if( TipHistory != NULL )
				{
					String msg = "";
					msg = FormatDateTime("[yyyy-mm-dd hh:mm:ss:zz]",Now()) + " Tip Cleaning 2 시작";
					TipHistory->Add(msg);

					if( TipHistory->Count > 10 ){
						 TipHistory->Delete(0);
					}

					// Shinsw Tmp : 경로 Ini 파일로 변경 예정
					path = "D:\\OLED_A6DCT01Y_DCTU-MAIN\\ProberLog\\";
					sFName = path + "TipHistory.log";
					if( true != FileExists(sFName))
					{
						ForceDirectories(path);
						LogEqp->AddLog("[TipCleaning] Created directory : " + path);
					}
					TipHistory->SaveToFile(sFName);
				}
			}
			else
			{
				LogEqp->AddLog("Tip Cleanning 2 Disabled.");
				Data->Seq = 900;
			}
			break;

		case 10 :
			Data->Inc();
			ContactCount = 1;
			break;

		case 11:
			FLCount 		= StrToIntDef(TipCleaningData->Value["Front left contact_2" ]["Value"] , 0);
			FRCount 		= StrToIntDef(TipCleaningData->Value["Front right contact_2"]["Value"] , 0);
			RLCount 		= StrToIntDef(TipCleaningData->Value["Rear left contact_2"  ]["Value"] , 0);
			RRCount 		= StrToIntDef(TipCleaningData->Value["Rear right contact_2" ]["Value"] , 0);
			MaxContact 		= StrToIntDef(TipCleaningData->Value["Max Contact_2"		  ]["Value"] , 0);
			CleaningCount 	= StrToIntDef(TipCleaningData->Value["Contact Count_2"	  ]["Value"] , 0);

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

				LogEqp->AddLog("[CHECK] Tip cleaning force ON");
			}
			if (FLRun == true || FRRun == true || RLRun == true || RRRun == true)
			{
				Data->Inc();
				LogEqp->AddLog("[CHECK] Tip cleaning start");
			}
			else
			{
				LogEqp->AddLog("[CHECK] Tip cleaning skip");
				Data->Seq = 900;
			}
			break;

		case 12 :
			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloatDef(TipCleaningData->Value["Stage"]["Index"],0);
			JobDataList->Start("MoveIndexMotor");

			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloatDef(TipCleaningData->Value["Stage"]["Theta"],0);
			JobDataList->Start("MoveThetaMotor");

			Data->Seq++;
        break;

       case 13 :
             if (JobDataList->GetState("MoveIndexMotor") != jbsNone ) break;
             if (JobDataList->GetState("MoveThetaMotor") != jbsNone ) break;
             Data->Seq++;
        break;

        case 14 :
		{
			Code = "";
			if (AutoLinear->CheckProbeCardContact(Code) == true)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] probe card separate..NG")    ;
				break;
			}

			LogEqp->AddLog("[CHECK] probe card separate..ok")    ;

			Code = "";
			if (AutoStage->CheckRobotArmIn(Code) == true)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Robot arm check..NG")   ;
				break;
			}

			LogEqp->AddLog("[CHECK] Robot arm check..ok")   ;

			Code = "";
			if (AutoStage->CheckMoveSafe(Code) == false)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Lift/Align/Guide pin..NG") ;

				break;
			}
			LogEqp->AddLog("[CHECK] Lift/Align/Guide pin..ok") ;

			Data->Seq = 100;
		}
		break;

        case 100:
            if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
            JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			JobDataList->Start("CameraReadyTipCleaning_2");

			Data->Seq++;
			break;

		case 101:
		{
			if (JobDataList->GetState("CameraReadyTipCleaning_2") != jbsNone ) break;
			if (JobDataList->GetState("MoveLinearAll") 			!= jbsNone ) break;

			if (HWEngine->IsMovingAll() == true) break;

			TipCleaningData->SetDefaultPath = "DATASECTION|TIPCLEANING";

			int XRANGE = StrToInt(TipCleaningData->Value["RECIPE"]["XRANGE"]);
			int YRANGE = StrToInt(TipCleaningData->Value["RECIPE"]["YRANGE"]);
			int XSTEP = StrToInt(TipCleaningData->Value["RECIPE"]["XSTEP"]);
			int YSTEP = StrToInt(TipCleaningData->Value["RECIPE"]["YSTEP"]);
			int XIDX = StrToInt(TipCleaningData->Value["RECIPE"]["XIDX"]);
			int YIDX = StrToInt(TipCleaningData->Value["RECIPE"]["YIDX"]);
			int CYCLE_CNT = StrToInt(TipCleaningData->Value["RECIPE"]["CYCLE_CNT"]);

			float ypos = YSTEP * YIDX;

			if( ypos > YRANGE )
			{
				XIDX = 0;
				XIDX++;
				ypos = 0;
			}

			float xpos = XSTEP * XIDX;

			if( xpos > XRANGE )
			{
				CYCLE_CNT++;
				XIDX = 0;
				xpos = 0;
			}

			TipCleaningData->Value["RECIPE"]["XIDX"] = IntToStr(XIDX);
			TipCleaningData->Value["RECIPE"]["YIDX"] = IntToStr(YIDX);
			TipCleaningData->Value["RECIPE"]["CYCLE_CNT"] = IntToStr(CYCLE_CNT);
			TipCleaningData->Save();

			LogEqp->AddLog("[TIP_CLEANING 2] XIDX : " + IntToStr(XIDX));
			LogEqp->AddLog("[TIP_CLEANING 2] YIDX : " + IntToStr(YIDX));
			LogEqp->AddLog("[TIP_CLEANING 2] CYCLE_CNT : " + IntToStr(CYCLE_CNT));
			LogEqp->AddLog("[TIP_CLEANING 2] STEP * XIDX POS : " + FloatToStr(xpos));
			LogEqp->AddLog("[TIP_CLEANING 2] STEP * YIDX POS : " + FloatToStr(ypos));

			// Kevin add 2014.11.19 : Probe Card push/pull move to default position.
			JobDataList->Start("FLTipMotorDefault");
			JobDataList->Start("FRTipMotorDefault");
			JobDataList->Start("RLTipMotorDefault");
			JobDataList->Start("RRTipMotorDefault");



			JobDataList->Variable["MoveLinearAll"]["FL"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Front left head_2"]["X_Position"]) + xpos);
			JobDataList->Variable["MoveLinearAll"]["FR"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Front right head_2"]["X_Position"]) + xpos);
			JobDataList->Variable["MoveLinearAll"]["FG"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Front left head_2"]["Y_Position"]) + ypos);

			JobDataList->Variable["MoveLinearAll"]["RL"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Rear left head_2"]["X_Position"]) + xpos);
			JobDataList->Variable["MoveLinearAll"]["RR"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Rear right head_2"]["X_Position"]) + xpos);
			JobDataList->Variable["MoveLinearAll"]["RG"]
				= FloatToStr(StrToFloat(TipCleaningData->Value["Rear left head_2"]["Y_Position"]) + ypos);

			JobDataList->Start("MoveLinearAll");

			Data->Seq++;
		}
		break;

		case 102:
			// Kevin add 2014.11.19 : Probe Card push/pull move to default position.
			if (JobDataList->GetState("FLTipMotorDefault") != jbsNone ) break;
			if (JobDataList->GetState("FRTipMotorDefault") != jbsNone ) break;
			if (JobDataList->GetState("RLTipMotorDefault") != jbsNone ) break;
			if (JobDataList->GetState("RRTipMotorDefault") != jbsNone ) break;

			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			if (JobDataList->GetState("FLContact") != jbsNone ) break;
			if (JobDataList->GetState("FRContact") != jbsNone ) break;
			if (JobDataList->GetState("RLContact") != jbsNone ) break;
			if (JobDataList->GetState("RRContact") != jbsNone ) break;

			JobDataList->Start("FLContact");
			JobDataList->Start("FRContact");
			JobDataList->Start("RLContact");
			JobDataList->Start("RRContact");

            Data->Seq++;
			break;

        case 103:
			if (JobDataList->GetState("FLContact") != jbsNone ) break;
			if (JobDataList->GetState("FRContact") != jbsNone ) break;
			if (JobDataList->GetState("RLContact") != jbsNone ) break;
			if (JobDataList->GetState("RRContact") != jbsNone ) break;

			// Kevin add 2014.11.05 : Pin LRA (진동 )
//			if( PIN_LRA == true )
//			{
//				JobDataList->Variable["FLPinLRA"]["Time"]      = LRATime;
//				JobDataList->Variable["FLPinLRA"]["Intensity"] = LRAIntensity;
//				JobDataList->Start("FLPinLRA");
//
//				JobDataList->Variable["FRPinLRA"]["Time"]      = LRATime;
//				JobDataList->Variable["FRPinLRA"]["Intensity"] = LRAIntensity;
//				JobDataList->Start("FRPinLRA");
//
//				JobDataList->Variable["RLPinLRA"]["Time"]      = LRATime;
//				JobDataList->Variable["RLPinLRA"]["Intensity"] = LRAIntensity;
//				JobDataList->Start("RLPinLRA");
//
//				JobDataList->Variable["RRPinLRA"]["Time"]      = LRATime;
//				JobDataList->Variable["RRPinLRA"]["Intensity"] = LRAIntensity;
//				JobDataList->Start("RRPinLRA");
//			}

			Data->Seq++;
			break;

		case 104:
			// Kevin add 2014.11.05 : Pin LRA (진동 )
//			if( JobDataList->GetState("FLPinLRA") != jbsNone ) break;
//			if( JobDataList->GetState("FRPinLRA") != jbsNone ) break;
//			if( JobDataList->GetState("RLPinLRA") != jbsNone ) break;
//			if( JobDataList->GetState("RRPinLRA") != jbsNone ) break;

			JobDataList->Start("AllProbeCardUpReady");
			Data->Inc();
			break;

        case 105:
			if (JobDataList->GetState("AllProbeCardUpReady") != jbsNone ) break;

			LogEqp->AddLog("[CHECK] Tip Cleaning 2 : (" + IntToStr(ContactCount) + " / "  + IntToStr(CleaningCount) + ")");
			if (ContactCount >= CleaningCount)
            {
                Data->Seq = 106;
            }
            else
            {
                Data->Seq = 101;
				ContactCount++;
            }
            break;

        case 106:
            if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
            JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			Data->Inc();
			break;

        case 107:
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
            Data->Inc();
            break;

		case 108:
			// Kevin Modify : Tip Cleaning Enable / Disable 추가
			TipCleaningData->Value["Front left contact_2"]["Value"] = 0;
			LogEqp->AddLog("[CMD] FL tip contact counter reset") ;

			TipCleaningData->Value["Front right contact_2"]["Value"] = 0;
			LogEqp->AddLog("[CMD] FR tip contact counter reset") ;

			TipCleaningData->Value["Rear left contact_2"]["Value"] = 0;
			LogEqp->AddLog("[CMD] RL tip contact counter reset") ;

			TipCleaningData->Value["Rear right contact_2"]["Value"] = 0;
			LogEqp->AddLog("[CMD] RR tip contact counter reset") ;

			TipCleaningData->Save();
			Data->Seq = 900;
			break;

		case 900:
			Data->Variable["FORCE"] = "FALSE";
			// Kevin Modify : Tip Cleaning Enable / Disable 추가
			LogEqp->AddLog("Tip cleaning 2 finished -------------");
			Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

