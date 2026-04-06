//---------------------------------------------------------------------------


#include "uAutoGlassAlign.h"

#include "uCommon.h"
#include "uLogCommon.h"
#include "uHWCommon.h"
#include "uHWEngineObject.h"

#include "uXMLRunData.h"
#include "uXMLPosData.h"
#include "uXMLAlignData.h"
#include "uXMLETCData.h"

#include "uAutoLinear.h"
#include "uAutoStage.h"
#include "uAutoVision.h"
#include "uAutoMeasure.h"

#include "uDMCIMComm.h"
#include "uXMLOptionData.h"
#include "dm_MCC.h"

#pragma hdrstop

//---------------------------------------------------------------------------
#pragma package(smart_init)

_AutoGlassAlign *AutoGlassAlign;

_AutoGlassAlign::_AutoGlassAlign()
{
	JobDataList->Add("GlassAlignType1"         	, jbl10      , &GlassAlignType1);
	JobDataList->AddVariable("GlassAlignType1"    ,  "AlignRecipe"	, "");
	JobDataList->AddVariable("GlassAlignType1"    ,  "IMGSAVE"		, "");
	JobDataList->AddVariable("GlassAlignType1"    ,  "VISIONRECIPE"	, "");
	JobDataList->AddVariable("GlassAlignType1"    ,  "IMGFILEPATH"	, "");
	JobDataList->AddVariable("GlassAlignType1"    ,  "AlignType", "");

	JobDataList->Add("GlassAlignType2"         	, jbl10      , &GlassAlignType2);
	JobDataList->AddVariable("GlassAlignType2"    ,  "AlignRecipe"	, "");
	JobDataList->AddVariable("GlassAlignType2"    ,  "IMGSAVE"		, "");
	JobDataList->AddVariable("GlassAlignType2"    ,  "VISIONRECIPE"	, "");
	JobDataList->AddVariable("GlassAlignType2"    ,  "IMGFILEPATH"	, "");
	JobDataList->AddVariable("GlassAlignType2"    ,  "AlignType", "");


	JobDataList->Add("FLAreaSearch"            	, jbl10      , &FLAreaSearch);

	JobDataList->Add("HeadPinAirBlow"			, jbl10		, &HeadPinAirBlow);
	JobDataList->AddVariable("HeadPinAirBlow"    ,  "RepeatCnt"	, "0");
	JobDataList->AddVariable("HeadPinAirBlow"    ,  "RCount"	, "1");
	JobDataList->AddVariable("HeadPinAirBlow"    ,  "GlassCnt"	, "0");
	JobDataList->AddVariable("HeadPinAirBlow"    ,  "GCount"	, "1");
	JobDataList->AddVariable("HeadPinAirBlow"    ,  "RunTime"	, "3");

	AlignFinished = false;

	SearchAreaList = new TList;
    LoadSeachArea();

	FLSearchIndex = 0;
	RLSearchIndex = 0;
	AlignTry = 0;
	AlignType = "";

	CRAlign = new TCriticalSection;
}
//---------------------------------------------------------------------------

bool  _AutoGlassAlign::SearchOffset(int Index, float &XOffset, float &YOffset)
{
	try
	{
	    CRAlign->Enter();
	    if (SearchAreaList->Count <= Index)	return false;
	    _SearchAreaPos *tmp = (_SearchAreaPos *) SearchAreaList->Items[Index] ;

	    XOffset = tmp->XOffset;
		YOffset = tmp->YOffset;

		LogEqp->AddLog("[SearchOffset] Index : " + IntToStr(Index) + ", XOffset : " + FloatToStr(XOffset) + ", YOffset : " + FloatToStr(YOffset) );
	}
	__finally
	{
		CRAlign->Leave();
	}
	return true;
}
//---------------------------------------------------------------------------

_AutoGlassAlign::~_AutoGlassAlign()
{
	for (int i = 0; i < SearchAreaList->Count ; i++)
    {
		_SearchAreaPos *tmp = (_SearchAreaPos *) SearchAreaList->Items[i] ;
		delete tmp;
	}

	delete CRAlign;

	SearchAreaList->Clear();
	delete SearchAreaList;
}
//---------------------------------------------------------------------------

bool _AutoGlassAlign::CheckAlignRecipe(String Name)
{
    Name = Trim(Name);
    if (Name == "")
    {
        LogEqp->AddLog("Align recipe name error  : " + Name);
        return false;
    }

    if ( FileExists("Align\\" + Name ) == false)
    {
        LogEqp->AddLog("Align recipe not found  : " + Name);
        return false;
    }

	LogEqp->AddLog("Align recipe found  : " + Name);

    return true;
}
//---------------------------------------------------------------------------

float _AutoGlassAlign::GetStageAnglePos()
{
	float pos;

	if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" ) // OCTA CST
	{
		if( AlignType == "A" )
		{
			pos = StrToFloatDef(AlignData->GetAttribute("DATASECTION|GENERAL", "STAGE_A","Index_Position"),0);
		}
		else if( AlignType == "B" )
		{
			pos = StrToFloatDef(AlignData->GetAttribute("DATASECTION|GENERAL", "STAGE_B","Index_Position"),0);
		}
	}
	else
	{
		pos = StrToFloatDef(AlignData->GetAttribute("DATASECTION|GENERAL", "STAGE","Index_Position"),0);
	}

	return pos;
}
//---------------------------------------------------------------------------

float _AutoGlassAlign::GetThetaAnglePos()
{
	float pos;

	if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" ) // OCTA CST
	{
		if( AlignType == "A" )
		{
			pos = StrToFloatDef(AlignData->GetAttribute("DATASECTION|GENERAL", "STAGE_A","Theta_Position"),0);
		}
		else if( AlignType == "B" )
		{
			pos = StrToFloatDef(AlignData->GetAttribute("DATASECTION|GENERAL", "STAGE_B","Theta_Position"),0);
		}
	}
	else
	{
		pos = StrToFloatDef(AlignData->GetAttribute("DATASECTION|GENERAL", "STAGE","Theta_Position"),0);
	}

	return pos;
}
//---------------------------------------------------------------------------

// Kevin Center Coordinate
void _fastcall _AutoGlassAlign::GlassAlignType1(_JobData *Data)
{
	String Code;

	switch(Data->Seq)
    {
		case 0:
			if (AutoVision->Connected == false )
			{
				if( HWCommon->Simulation == false && HWCommon->VisionPass == false )
				{
					Data->Alarm("3013");
					break;
				}
			}

			// Kevin add : check glass exist
			if (AutoStage->CheckGlassExist() == false)
    		{
				Data->Alarm("2230");
				LogEqp->AddLog("[CHECK] Glass exist check .. NG");
				break;
			}

			LogEqp->AddLog("");
			LogEqp->AddLog("[START] Glass Align - Type 1");

			RunData->RunData["RUN"]["EXECUTE"] = "Glass align - Type 1";

//			if(OptionData->GetOptionBool("PIN IONIZER") == false) JobDataList->Start("IonizerOn");
			JobDataList->Start("FFUOn");
			JobDataList->Start("ShutterClose");
			JobDataList->Start("IlluminatorOn");
			JobDataList->Start("MachineLampOff");
			Data->Inc();
			break;

		case 1:
			Data->Seq = 2;

			FLSearchFlag == false;
			FLSearchIndex = 0;
			flxOffset = 0;
			flyOffset = 0;
			break;

		case 2 :
        	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
        	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
        	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
        	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
        	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
        	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");
			Data->Inc();
		break;

		case 3 :

			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			Data->Seq = 10;
		break;

		case 10:
//			if(OptionData->GetOptionBool("PIN IONIZER") == false) if( JobDataList->GetState("IonizerOn"     ) != jbsNone ) break;
			if( JobDataList->GetState("FFUOn"         ) != jbsNone ) break;
			if( JobDataList->GetState("ShutterClose"  ) != jbsNone ) break;
			if( JobDataList->GetState("IlluminatorOn" ) != jbsNone ) break;
			if( JobDataList->GetState("MachineLampOff") != jbsNone ) break;

			// 모든 동작 정지
//			JobDataList->AllStopExceptName("GlassAlignType1", jbl10);

			if (CheckAlignRecipe(Data->Variable["AlignRecipe"] ) == false)
			{
				Data->Alarm("2050");
				break;
			}

			AlignData->Open("Align\\"  + Data->Variable["AlignRecipe"]);
			Data->Seq = 11;
		break;

		case 11:
            if (AutoLinear->CheckProbeCardContact(Code) == true)
            {
                Data->Alarm(Code);
                LogEqp->AddLog("[CHECK] Edge sensor check .. NG");
                break;
            }
            LogEqp->AddLog("[CHECK] Edge sensor check .. OK");

			if (AutoStage->CheckClampDown(Code) == false)
			{
                Data->Alarm(Code);
                LogEqp->AddLog("[CHECK] Clamp down check .. NG");
                break;
            }

			LogEqp->AddLog("[CHECK] Clamp check .. OK");

            if (AutoStage->CheckLiftDown(Code) == false)
            {
                Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Lift pin down check .. NG");
                break;
            }
			if (AutoStage->CheckTestingPos(Code) == false)
            {
                Data->Alarm(Code);
                LogEqp->AddLog("[CHECK] Stage work position check .. NG");
                break;
            }

            LogEqp->AddLog("[CHECK] Stage work position check .. OK");

            Data->Inc();
            break;

		case 12 :
			ThetaValue = GetThetaAlign();
//			AlignJudge = StrToFloat ( AlignData->Value["GENERAL"]["Align judge"]["X_Position"]);
			AlignJudge = StrToFloat ( AlignData->GetAttribute("DATASECTION|GENERAL","Align judge", "X_Position") );
			AlignAngle = StrToFloat ( AlignData->GetAttribute("DATASECTION|GENERAL","Stage Angle", "X_Position") );

			// Shinsw 20240723 MCC Modify : Theta Move.
			if( AlignAngle == 0 )
			{
				ThetaAngle = "0";
			}
			else if( AlignAngle == 1 )
			{
				ThetaAngle = "90";
			}
			else if( AlignAngle == 2 )
			{
				ThetaAngle = "180";
			}
			else if( AlignAngle == 1 )
			{
				ThetaAngle = "270";
			}

			Data->Inc();
			break;

		case 13 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");
			Data->Inc();
		break;

		case 14 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			Data->Inc();
		break;

		case 15 :
			JobDataList->Start("PreAlign");

			Data->Inc();
		break;

		case 16 :
			if( JobDataList->GetState("PreAlign") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("PreAlign") != jbsNone ) break;
			Data->Seq = 50;
		break;

		case 50 :
			if( JobDataList->GetState("RecipeLoad") == false )
			{
				String Recipe = Data->Variable["VISIONRECIPE"];
				
				if (Recipe != "")
				{
					JobDataList->Variable["RecipeLoad"]["Name"] = Recipe ;
					JobDataList->Start("RecipeLoad");
				}

				Data->Inc();
			}
		break;

        case 51:
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") == jbsNone )
			{
				Data->Inc();
				break;
			}
		break;

		case 52 :
//			FLAlignPosX = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark", "X_Position")  );
//			FLAlignPosY = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark", "Y_Position") );

			if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" )
			{
				if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
				{
					FLAlignPosX = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark_A", "X_Position") );
					FLAlignPosY = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark_A", "Y_Position") );
				}
				else if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "B" )
				{
					FLAlignPosX = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark_B", "X_Position") );
					FLAlignPosY = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark_B", "Y_Position") );
				}
			}
			else
			{
				FLAlignPosX = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark", "X_Position") );
				FLAlignPosY = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark", "Y_Position") );
			}

			AlignType = JobDataList->Variable["GlassAlignType1"]["AlignType"];

			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = GetStageAnglePos();
			JobDataList->Start("MoveIndexMotor");

			Data->Inc();
			break;

		case 53 :
			if( JobDataList->GetState("MoveIndexMotor") == jbsError )
			{
				Data->Error();
				break;
			}

			if (JobDataList->GetState("MoveIndexMotor")      != jbsNone ) break;

			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = GetThetaAnglePos();

			JobDataList->Start("MoveThetaMotor");
			Data->Inc();

			LogEqp->AddLog("[CMD] Index Move : " + FormatFloat("0.0",GetStageAnglePos()));
			LogEqp->AddLog("[CMD] Theta Move : " + FormatFloat("0.0",GetThetaAnglePos()));
			break;

		case 54 :
			if( JobDataList->GetState("MoveThetaMotor") == jbsError )
			{
				Data->Error();
				break;
			}
			if (JobDataList->GetState("MoveThetaMotor")      != jbsNone ) break;
			Data->Seq = 100;

			SaveMCCLog("STG_ALIGN_360","START");
			SaveMCCLog("HEAD1_STAGE_ALIGN_POS_MOV","START");

			break;

		case 55 :
			if (JobDataList->GetState("MoveThetaMotor")      != jbsNone ) break;

			// Shinsw 20240723 MCC Modify : Theta Move.
			SaveMCCLog("STG_THETA_MOV_" + ThetaAngle,"END");
//			SaveMCCLog("STG_THETA_MOVE","END");

			Data->Seq = 100;
			break;

		case 100:
			{
				JobDataList->Variable["MoveLinearAll"]["FL"] = FLAlignPosX;
				JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FG"] = FLAlignPosY;
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
				JobDataList->Start("MoveLinearAll");

				Data->Seq++;
			}
            break;

		case 101:
			if( JobDataList->GetState("MoveIndexMotor") == jbsError ||
				JobDataList->GetState("MoveThetaMotor") == jbsError )
			{
				Data->Error();
				break;
			}

			if (JobDataList->GetState("MoveLinearAll")  != jbsNone ) break;
			if (JobDataList->GetState("MoveIndexMotor") != jbsNone ) break;
			if (JobDataList->GetState("MoveThetaMotor") != jbsNone ) break;

			if (HWEngine->IsMovingAll( ) == true) break;

			SaveMCCLog("HEAD1_STAGE_ALIGN_POS_MOV","END");

			JobDataList->Start("FLAutoFocus");

            Data->Inc();
			break;

        case 102:
			if (JobDataList->GetState("FLAutoFocus")    == jbsRun ) break;

			// vision search
            JobDataList->Start("FLAlignMarkSearch");

			Data->Inc();
            break;

        case 103:
			{
				if (JobDataList->GetState("FLAlignMarkSearch")   == jbsRun ) break;

                float flx = JobDataList->Variable ["FLAlignMarkSearch"]["XOffset"] ;
                float fly = JobDataList->Variable ["FLAlignMarkSearch"]["YOffset"] ;
				bool  succ = JobDataList->Variable ["FLAlignMarkSearch"]["RETURN"] ;

				if( succ == true )
				{
                    Data->Seq = 104;
					FLAlignPosX = HWEngine->ReadLP["FRONT_LEFT_HEAD"]   +  flx;
					FLAlignPosY = HWEngine->ReadLP["FRONT_GANTRY"]      +  fly;

                }
                else
				{
                    Data->Seq = 130;
				}
            }
			break;

        case 104:
			Data->Seq = 150;
            break;

		case 130:
            // align mark search
            if (JobDataList->GetState("FLAreaSearch") != jbsNone ) break;
			JobDataList->Start("FLAreaSearch");
            Data->Inc();
            break;

		case 131:
			if (JobDataList->GetState("FLAreaSearch") == jbsError )
			{
				Data->Error();
				break;
			}
			if (JobDataList->GetState("FLAreaSearch") != jbsNone ) break;

			Data->Seq = 103;
            break;

		case 150:
			{
				if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

				float flx = FLAlignPosX;
				float fg  = 0;

				if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" )
				{
					if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
					{
						fg =  FLAlignPosY + StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_A", "Y_Position") );
					}
					else if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "B" )
					{
						fg =  FLAlignPosY + StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_B", "Y_Position") );
					}
				}
				else
				{
					fg =  FLAlignPosY + StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second", "Y_Position") );
				}

				JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(flx);
				JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(fg);
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
                JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
                JobDataList->Start("MoveLinearAll");
				Data->Inc();
            }
			break;

        case 151:
			if (JobDataList->GetState("MoveLinearAll")  != jbsNone ) break;
            if (JobDataList->GetState("MoveIndexMotor") != jbsNone ) break;
			if (JobDataList->GetState("FLAutoFocus")    == jbsRun ) break;

			JobDataList->Start("FLAutoFocus");


            Data->Inc();
            break;

        case 152:
			if (JobDataList->GetState("FLAutoFocus")         == jbsRun ) break;
			if (JobDataList->GetState("FLAlignMarkSearch")   == jbsRun ) break;

			// vision search
			JobDataList->Start("FLAlignMarkSearch");

			Data->Inc();
            break;

        case 153:
			{
				VisionDiff = 0;
				if (JobDataList->GetState("FLAlignMarkSearch")   == jbsRun ) break;
				float flx = JobDataList->Variable ["FLAlignMarkSearch"]["XOffset"] ;
				float fly = JobDataList->Variable ["FLAlignMarkSearch"]["YOffset"] ;
				bool  succ = JobDataList->Variable ["FLAlignMarkSearch"]["RETURN"] ;

				if (succ == true )
				{
					VisionDiff = HWEngine->ReadLP["FRONT_LEFT_HEAD"] + flx - FLAlignPosX;
					String YPos = FloatToStr(HWEngine->ReadLP["FRONT_GANTRY"] + fly - FLAlignPosY);

					if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" )
					{
						if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
						{
							AlignData->SetAttribute("DATASECTION|GENERAL","FL Second_A", "Y_Position", YPos);
						}
						else if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "B" )
						{
							AlignData->SetAttribute("DATASECTION|GENERAL","FL Second_B", "Y_Position", YPos);
						}
					}
					else
					{
						AlignData->SetAttribute("DATASECTION|GENERAL","FL Second", "Y_Position", YPos);
					}
//					AlignData->SetAttribute("DATASECTION|GENERAL","FL Second", "Y_Position", YPos);

					Data->Seq = 154;
				}
				else
				{
					Data->Seq = 180;
				}
			}
			break;

		case 154:
            Data->Seq = 200;
            break;

        case 180:
            // align mark search
            if (JobDataList->GetState("FLAreaSearch") != jbsNone ) break;
            JobDataList->Start("FLAreaSearch");
            Data->Inc();
            break;

        case 181:
			if (JobDataList->GetState("FLAreaSearch") == jbsError )
			{
				Data->Error();
				break;
			}
			if (JobDataList->GetState("FLAreaSearch") != jbsNone ) break;

            Data->Seq = 153;
			break;

		case 200:
			// stage move

			// Shinsw 20240723 MCC Modify : Theta Move.
			SaveMCCLog("STG_THETA_MOV_" + ThetaAngle,"START");
//			SaveMCCLog("STG_THETA_MOVE","START");

			if( JobDataList->GetState("MoveThetaMotor") == jbsRun ) break;

			if (abs(VisionDiff) > AlignJudge )
			{
				ThetaValue = GetThetaAlign();
				JobDataList->Variable["MoveThetaMotor"]["NewPos"] = HWEngine->ReadLP["STAGE_THETA"] + VisionDiff * ThetaValue;
				JobDataList->Start("MoveThetaMotor");

				Data->Seq = 55;
			}
			else
			{
				Data->Seq = 250;
				SaveMCCLog("STG_ALIGN_360","END");
			}
		break;

		case 250 :
		{
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			float flx = 0;

			if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" )
			{
				if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
				{
					flx = FLAlignPosX + StrToFloat(AlignData->GetAttribute("DATASECTION|GENERAL","FL Third_A", "X_Position"));
				}
				else if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "B" )
				{
					flx = FLAlignPosX + StrToFloat(AlignData->GetAttribute("DATASECTION|GENERAL","FL Third_B", "X_Position"));
				}
			}
			else
			{
				flx = FLAlignPosX + StrToFloat(AlignData->GetAttribute("DATASECTION|GENERAL","FL Third", "X_Position"));
			}

			float fg =  FLAlignPosY;

			JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(flx);
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(fg);
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			Data->Inc();
		}
		break;

		case 251 :
			if( JobDataList->GetState("MoveLinearAll")  == jbsError )
			{
				Data->Error();
				break;
			}
			if (JobDataList->GetState("MoveLinearAll")  != jbsNone ) break;
			if (JobDataList->GetState("FLAutoFocus")    == jbsRun ) break;

			JobDataList->Start("FLAutoFocus");
			Data->Inc();
		break;

		case 252 :
			if (JobDataList->GetState("FLAutoFocus")    == jbsRun ) break;

			JobDataList->Start("FLAlignMarkSearch");
			Data->Inc();
		break;

		case 253 :
		{
			if (JobDataList->GetState("FLAlignMarkSearch")    == jbsRun ) break;

			float flx = JobDataList->Variable ["FLAlignMarkSearch"]["XOffset"] ;
			bool  succ = JobDataList->Variable ["FLAlignMarkSearch"]["RETURN"] ;


			if( succ == false )
			{
				Data->Alarm("3011");
				break;
			}

			if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" )
			{
				if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
				{
					AlignData->SetAttribute("DATASECTION|GENERAL","FL Third_A", "Y_Position",  FloatToStr(HWEngine->ReadLP["FRONT_LEFT_HEAD"] + flx - FLAlignPosX) );
				}
				else if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "B" )
				{
					AlignData->SetAttribute("DATASECTION|GENERAL","FL Third_B", "Y_Position",  FloatToStr(HWEngine->ReadLP["FRONT_LEFT_HEAD"] + flx - FLAlignPosX) );
				}
			}
			else
			{
				AlignData->SetAttribute("DATASECTION|GENERAL","FL Third", "Y_Position",  FloatToStr(HWEngine->ReadLP["FRONT_LEFT_HEAD"] + flx - FLAlignPosX) );
			}
//			AlignData->SetAttribute("DATASECTION|GENERAL","FL Third","X_Position", FloatToStr(HWEngine->ReadLP["FRONT_LEFT_HEAD"] + flx - FLAlignPosX) );

			Data->Inc();
		}
		break;

		case 254 :
		{
			// Center Point 설정
			float CenterDisY = 0.0;
			float CenterDisX = 0.0;

			if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
			{
				CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_A", "Y_Position") / 2;
				CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third_A" , "X_Position") / 2;
			}
			else if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "B" )
			{
				CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_B", "Y_Position") / 2;
				CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third_B" , "X_Position") / 2;
			}
			else if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "WHOLE" )
			{
				CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second", "Y_Position") / 2;
				CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third" , "X_Position") / 2;
			}

			// Kevin Add 2016.01.06 : Auto Angle Offset
			//________________________________________
			EtcData->SetDefaultPath = "DATASECTION|NAVI";
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )
			{
				CenterDisX = FLAlignPosX + CenterDisX;
				CenterDisY = FLAlignPosY + CenterDisY;

				if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "WHOLE" )
				{
					s_StageNavi.Stage_BaseX = CenterDisX;
					s_StageNavi.Stage_BaseY = CenterDisY;
				}
				else
				{
					// 2017.02.25 DongBin Glass Align Type Add
					if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
					{
						s_StageNavi.Glass_BaseX_A_0 = CenterDisX;
						s_StageNavi.Glass_BaseY_A_0 = CenterDisY;
					}
					else
					{
						s_StageNavi.Glass_BaseX_B_0 = CenterDisX;
						s_StageNavi.Glass_BaseY_B_0 = CenterDisY;
                    }
                }

				EtcData->Value["Stage Base"]["X"] = s_StageNavi.Stage_BaseX;
				EtcData->Value["Stage Base"]["Y"] = s_StageNavi.Stage_BaseY;
				EtcData->Value["Glass Base_A_0"]["X"] = s_StageNavi.Glass_BaseX_A_0;
				EtcData->Value["Glass Base_A_0"]["Y"] = s_StageNavi.Glass_BaseY_A_0;
				EtcData->Value["Glass Base_B_0"]["X"] = s_StageNavi.Glass_BaseX_B_0;
				EtcData->Value["Glass Base_B_0"]["Y"] = s_StageNavi.Glass_BaseY_B_0;

			}
			else if( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )
			{
				CenterDisX = FLAlignPosX + CenterDisX;
				CenterDisY = FLAlignPosY + CenterDisY;

				EtcData->Value["Angle 90 Offset"]["X"] = CenterDisX - s_StageNavi.Stage_BaseX;
				EtcData->Value["Angle 90 Offset"]["Y"] = CenterDisY - s_StageNavi.Stage_BaseY;

				// 2017.02.25 DongBin Glass Align Type Add
				if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "WHOLE" )
				{
					s_StageNavi.Stage_BaseX = CenterDisX;
					s_StageNavi.Stage_BaseY = CenterDisY;
				}
				else
				{
					if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
					{
						s_StageNavi.Glass_BaseX_A_90 =  CenterDisX;
						s_StageNavi.Glass_BaseY_A_90 =  CenterDisY;
					}
					else
					{
						s_StageNavi.Glass_BaseX_B_90 =  CenterDisX;
						s_StageNavi.Glass_BaseY_B_90 =  CenterDisY;
					}
				}

				EtcData->Value["Stage Base"]["X"] = s_StageNavi.Stage_BaseX;
				EtcData->Value["Stage Base"]["Y"] = s_StageNavi.Stage_BaseY;
				EtcData->Value["Glass Base_A_90"]["X"] = s_StageNavi.Glass_BaseX_A_90;
				EtcData->Value["Glass Base_A_90"]["Y"] = s_StageNavi.Glass_BaseY_A_90;
				EtcData->Value["Glass Base_B_90"]["X"] = s_StageNavi.Glass_BaseX_B_90;
				EtcData->Value["Glass Base_B_90"]["Y"] = s_StageNavi.Glass_BaseY_B_90;
			}
			else if( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )
			{
				CenterDisX = FLAlignPosX + CenterDisX;
				CenterDisY = FLAlignPosY + CenterDisY;

				EtcData->Value["Angle 180 Offset"]["X"] = CenterDisX - s_StageNavi.Stage_BaseX;
				EtcData->Value["Angle 180 Offset"]["Y"] = CenterDisY - s_StageNavi.Stage_BaseY;

				// 2017.02.25 DongBin Glass Align Type Add
				if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "WHOLE" )
				{
					s_StageNavi.Stage_BaseX = CenterDisX;
					s_StageNavi.Stage_BaseY = CenterDisY;
				}
				else
				{
					if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
					{
						s_StageNavi.Glass_BaseX_A_180 =  CenterDisX;
						s_StageNavi.Glass_BaseY_A_180 =  CenterDisY;
					}
					else
					{
						s_StageNavi.Glass_BaseX_B_180 =  CenterDisX;
						s_StageNavi.Glass_BaseY_B_180 =  CenterDisY;
					}
				}

				EtcData->Value["Stage Base"]["X"] = s_StageNavi.Stage_BaseX;
				EtcData->Value["Stage Base"]["Y"] = s_StageNavi.Stage_BaseY;
				EtcData->Value["Glass Base_A_180"]["X"] = s_StageNavi.Glass_BaseX_A_180;
				EtcData->Value["Glass Base_A_180"]["Y"] = s_StageNavi.Glass_BaseY_A_180;
				EtcData->Value["Glass Base_B_180"]["X"] = s_StageNavi.Glass_BaseX_B_180;
				EtcData->Value["Glass Base_B_180"]["Y"] = s_StageNavi.Glass_BaseY_B_180;

				LogEqp->AddLog("Glass_BaseX_A_180 : " + FloatToStr(s_StageNavi.Glass_BaseX_A_180) + " Glass_BaseY_A_180 : " + FloatToStr(s_StageNavi.Glass_BaseY_A_180) );
				LogEqp->AddLog("Glass_BaseX_B_180 : " + FloatToStr(s_StageNavi.Glass_BaseX_B_180) + " Glass_BaseY_B_180 : " + FloatToStr(s_StageNavi.Glass_BaseY_B_180) );
			}
			else if( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )
			{
				CenterDisX = FLAlignPosX + CenterDisX;
				CenterDisY = FLAlignPosY + CenterDisY;

				EtcData->Value["Angle 270 Offset"]["X"] = CenterDisX - s_StageNavi.Stage_BaseX;
				EtcData->Value["Angle 270 Offset"]["Y"] = CenterDisY - s_StageNavi.Stage_BaseY;

				// 2017.02.25 DongBin Glass Align Type Add
				if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "WHOLE" )
				{
					s_StageNavi.Stage_BaseX = CenterDisX;
					s_StageNavi.Stage_BaseY = CenterDisY;
				}
				else
				{
					if( JobDataList->Variable["GlassAlignType1"]["AlignType"] == "A" )
					{
						s_StageNavi.Glass_BaseX_A_270 =  CenterDisX;
						s_StageNavi.Glass_BaseY_A_270 =  CenterDisY;
					}
					else
					{
						s_StageNavi.Glass_BaseX_B_270 =  CenterDisX;
						s_StageNavi.Glass_BaseY_B_270 =  CenterDisY;
					}
				}

				EtcData->Value["Stage Base"]["X"] = s_StageNavi.Stage_BaseX;
				EtcData->Value["Stage Base"]["Y"] = s_StageNavi.Stage_BaseY;
				EtcData->Value["Glass Base_A_270"]["X"] = s_StageNavi.Glass_BaseX_A_270;
				EtcData->Value["Glass Base_A_270"]["Y"] = s_StageNavi.Glass_BaseY_A_270;
				EtcData->Value["Glass Base_B_270"]["X"] = s_StageNavi.Glass_BaseX_B_270;
				EtcData->Value["Glass Base_B_270"]["Y"] = s_StageNavi.Glass_BaseY_B_270;
			}
			//________________________________________

			if( PosData->Value["ETC"]["Glass Align Head Compensation"]["Value"] == "TRUE" )
				Data->Inc();
			else
				Data->Seq = 270;
		}
		break;

		case 255 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = FLAlignPosX + s_StageNavi.FR_OffsetX;
			JobDataList->Variable["MoveLinearAll"]["FG"] = FLAlignPosY + s_StageNavi.FR_OffsetY;
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			Data->Inc();
		break;

		case 256 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone  ) break;

			Data->Seq = 258;
		break;

		case 258 :
			JobDataList->Start("FRReady");
			Data->Inc();
		break;

		case 259 :
			if (JobDataList->GetState("FRReady")    == jbsRun ) break;
			JobDataList->Start("FRAutoFocus");
			Data->Inc();
		break;

		case 260 :
			if (JobDataList->GetState("FRAutoFocus")    == jbsRun ) break;
			JobDataList->Start("FRAlignMarkSearch");

			Data->Inc();
		break;

		case 261 :
		{
			if (JobDataList->GetState("FRAlignMarkSearch")    == jbsRun ) break;

			float frx = JobDataList->Variable ["FRAlignMarkSearch"]["XOffset"] ;
			float fry = JobDataList->Variable ["FRAlignMarkSearch"]["YOffset"] ;
			bool  succ = JobDataList->Variable ["FRAlignMarkSearch"]["RETURN"] ;

			if( succ == false )
			{
				Data->Alarm("3011");
				break;
			}

			// Front right Head Offset 설정
			EtcData->SetDefaultPath = "DATASECTION|NAVI";
			EtcData->Value["FROFFSET"]["X"] = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] + frx - FLAlignPosX;
			EtcData->Value["FROFFSET"]["Y"] = HWEngine->ReadLP["FRONT_GANTRY"] + fry - FLAlignPosY;

			Data->Inc();
		}
		break;

		case 262 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = FLAlignPosX + s_StageNavi.RL_OffsetX;
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = FLAlignPosY + s_StageNavi.RL_OffsetY;
			JobDataList->Start("MoveLinearAll");

			Data->Inc();
		break;

		case 263 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone  ) break;

			JobDataList->Start("RLAutoFocus");
			Data->Inc();
		break;

		case 264 :
			if (JobDataList->GetState("RLAutoFocus")    == jbsRun ) break;
			JobDataList->Start("RLAlignMarkSearch");

			Data->Inc();
		break;

		case 265 :
		{
			if (JobDataList->GetState("RLAlignMarkSearch")    == jbsRun ) break;

			float rlx = JobDataList->Variable ["RLAlignMarkSearch"]["XOffset"] ;
			float rly = JobDataList->Variable ["RLAlignMarkSearch"]["YOffset"] ;
			bool  succ = JobDataList->Variable ["RLAlignMarkSearch"]["RETURN"] ;

			if( succ == false )
			{
				Data->Alarm("3011");
				break;
			}

			// Rear left Head Offset 설정
			EtcData->SetDefaultPath = "DATASECTION|NAVI";
			EtcData->Value["RLOFFSET"]["X"] = HWEngine->ReadLP["REAR_LEFT_HEAD"] + rlx - FLAlignPosX;
			EtcData->Value["RLOFFSET"]["Y"] = HWEngine->ReadLP["REAR_GANTRY"] + rly - FLAlignPosY;
			Data->Inc();
		}
		break;

		case 266 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = FLAlignPosX + s_StageNavi.RR_OffsetX;
			JobDataList->Variable["MoveLinearAll"]["RG"] = FLAlignPosY + s_StageNavi.RR_OffsetY;
			JobDataList->Start("MoveLinearAll");

			Data->Inc();
		break;

		case 267 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone  ) break;

			JobDataList->Start("RRAutoFocus");
			Data->Inc();
		break;

		case 268 :
			if (JobDataList->GetState("RRAutoFocus")    == jbsRun ) break;
			JobDataList->Start("RRAlignMarkSearch");

			Data->Inc();
		break;

		case 269 :
		{
			if (JobDataList->GetState("RRAlignMarkSearch")    == jbsRun ) break;

			float rrx = JobDataList->Variable ["RRAlignMarkSearch"]["XOffset"] ;
			float rry = JobDataList->Variable ["RRAlignMarkSearch"]["YOffset"] ;
			bool  succ = JobDataList->Variable ["RRAlignMarkSearch"]["RETURN"] ;

			if( succ == false )
			{
				Data->Alarm("3011");
				break;
			}

			// Rear right Head Offset 설정
			EtcData->SetDefaultPath = "DATASECTION|NAVI";
			EtcData->Value["RROFFSET"]["X"] = HWEngine->ReadLP["REAR_RIGHT_HEAD"] + rrx - FLAlignPosX;
			EtcData->Value["RROFFSET"]["Y"] = HWEngine->ReadLP["REAR_GANTRY"] + rry - FLAlignPosY;

			EtcData->Save();

			Data->Seq++;
		}
		break;

		case 270 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			Data->Inc();
		break;

		case 271 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone  ) break;

			Data->Seq = 300;
		break;

		case 300:
		{
			// Center Point 설정
			float CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second", "Y_Position") / 2;
			float CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third" , "X_Position") / 2;

			s_StageNavi.Stage_BaseX = FLAlignPosX + CenterDisX;
			s_StageNavi.Stage_BaseY = FLAlignPosY + CenterDisY;

			LogEqp->AddLog("[END] Glass Align - Type 1");
			Data->Stop();
			AlignFinished = true;
        }
			break;
    }
}

void _fastcall _AutoGlassAlign::GlassAlignType2(_JobData *Data)
{
	String Code = "";
	String Path = "";
	String VisionRecipe = "";

	float flx = 0;
	float fly = 0;
	float rlx = 0;
	float rly = 0;
	float SecondDistance = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (AutoVision->Connected == false )
			{
				if( HWCommon->Simulation == false && HWCommon->VisionPass == false )
				{
					Data->Alarm("3013");
					break;
				}
			}

			// JHCho 2024/04/11 ToDo List
			if( HWCommon->Simulation == true )
			{
//				LogEqp->AddLog("[END] Glass Align - Type 2");
//				AlignFinished = true;
//				Data->Stop();
//				break;
			}


			// Kevin add : check glass exist
			if (AutoStage->CheckGlassExist() == false)
			{
				Data->Alarm("2230");
				LogEqp->AddLog("[CHECK] Glass exist check .. NG");
				break;
			}

			RunData->RunData["RUN"]["EXECUTE"] = "Glass align - Type 2";

//			if(OptionData->GetOptionBool("PIN IONIZER") == false) JobDataList->Start("IonizerOn");
			JobDataList->Start("FFUOn");

			// Shinsw 20240723 MCC Modify : Shutter Log 한번 더 찍힘.
			if( HWEngine->OnOff["SHUTTER_CLOSE_CHECK"] == ioOff )
			{
				JobDataList->Start("ShutterClose");
			}

			JobDataList->Start("IlluminatorOn");
			JobDataList->Start("MachineLampOff");

			Path = "Align\\" + Data->Variable["AlignRecipe"];
			AlignData->Open(Path);

			LogEqp->AddLog("");
			LogEqp->AddLog("[START] Glass Align - Type 2");
            SaveMCCLog("ALIGN_PROCESS","START");
			// Kevin Modify 2014.04.07 : Vision Two head align - Area search error
			FLSearchIndex = 0;
			RLSearchIndex = 0;
			flxOffset = 0;
			flyOffset = 0;
			rlxOffset = 0;
			rlyOffset = 0;
			AlignType = JobDataList->Variable["GlassAlignType2"]["AlignType"];
			AlignRetryCnt = 1;
			AlignTryCnt = 1;
			Data->Inc();
		break;

		case 1 :
//			if(OptionData->GetOptionBool("PIN IONIZER") == false)
//			{
//				if( JobDataList->GetState("IonizerOn"     ) != jbsNone )
//				{
//					break;
//				}
//			}
			if( JobDataList->GetState("FFUOn"         ) != jbsNone )
			{
				break;
			}
			if( JobDataList->GetState("ShutterClose"  ) != jbsNone )
			{
				break;
			}
			if( JobDataList->GetState("IlluminatorOn" ) != jbsNone )
			{
				break;
			}
			if( JobDataList->GetState("MachineLampOff") != jbsNone )
			{
				break;
            }

			if (AutoLinear->CheckProbeCardContact(Code) == true)
    		{
				Data->Alarm(Code);
    			LogEqp->AddLog("[CHECK] Edge sensor check .. NG");
				break;
    		}
    		LogEqp->AddLog("[CHECK] Edge sensor check .. OK");

    		if (AutoStage->CheckClampDown(Code) == false)
			{
				LogEqp->AddLog("[CHECK] Clamp down check .. NG");
				Data->Alarm(Code);
				break;
			}
			LogEqp->AddLog("[CHECK] Clamp down check .. OK");


    		if (AutoStage->CheckLiftDown(Code) == false)
    		{
				Data->Alarm(Code);
    			LogEqp->AddLog("[CHECK] Lift pin down check .. NG");
				break;
    		}

    		if (AutoStage->CheckTestingPos(Code) == false)
    		{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Stage work position check .. NG");
				break;
    		}
    		LogEqp->AddLog("[CHECK] Stage work position check .. OK");

			if (AutoStage->CheckGlassExist() == false)
			{
				Data->Alarm("2230");
				LogEqp->AddLog("[CHECK] Glass exist check .. NG");
				break;
			}
			LogEqp->AddLog("[CHECK] Glass exist check .. OK");

			//Shinbh 20200915	:	[Modify] Pin Push/Pull Motor Init GlassAlign
			HWEngine->Move["FRONT_LEFT_PUSHPULL"]  = StrToFloat(PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Prober pin avoid", "Value"));
			HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = StrToFloat(PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Prober pin avoid", "Value"));
			HWEngine->Move["REAR_LEFT_PUSHPULL"]   = StrToFloat(PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Prober pin avoid", "Value"));
			HWEngine->Move["REAR_RIGHT_PUSHPULL"]  = StrToFloat(PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Prober pin avoid", "Value"));

			Data->Inc();
		break;

		case 2 :   //100
			//Shinbh 20200915	:	[Modify] Pin Push/Pull Motor Init GlassAlign
			if( HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true ) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_PUSHPULL"] == true ) break;
			if( HWEngine->IsMoving["REAR_LEFT_PUSHPULL"] == true ) break;
			if( HWEngine->IsMoving["REAR_RIGHT_PUSHPULL"] == true ) break;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");
			Data->Inc();
		break;

		case 3 :
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

            SaveMCCLog("STG_ALIGN_POS_MOV_","START");
			Data->Seq++;
		break;

		// 2018.12.27 Add Head Pin Air Blow Function
		// Shinsw 2025.06.24 : MakeLoadReadyPos로 위치변경(TactTime)
		case 4 :  //102
		{
//			if( PosData->Value["ETC"]["HeadPinAirBlow"]["Value"] == "TRUE" )
//			{
//				JobDataList->Variable["HeadPinAirBlow"]["RepeatCnt"] =
//					PosData->Value["ETC"]["HeadPinAirBlowRepCnt"]["Value"];
//				JobDataList->Variable["HeadPinAirBlow"]["GlassCnt"] =
//					PosData->Value["ETC"]["HeadPinAirBlowGlsCnt"]["Value"];
//				JobDataList->Variable["HeadPinAirBlow"]["RunTime"] =
//					PosData->Value["ETC"]["HeadPinAirBlowRunTime"]["Value"];
//
//				JobDataList->Start("HeadPinAirBlow");
//				Data->Seq++;
//				LogEqp->AddLog("[GlassAlignType2] Head Pin Air Blow Start.");
//				break;
//			}

			Data->Seq = 6;
		}
		break;

		case 5 : //103
		{
			if( JobDataList->GetState("HeadPinAirBlow") == jbsRun )
			{
				break;
			}
			LogEqp->AddLog("[GlassAlignType2] Head Pin Air Blow Finished.");
			Data->Seq++;
		}
		break;

		case 6 :
			ThetaValue = GetThetaAlign();

			//AlignJudge = StrToFloat ( AlignData->Value["GENERAL"]["Align judge"]["X_Position"]);

			AlignJudge = StrToFloat ( AlignData->GetAttribute("DATASECTION|GENERAL","Align judge", "X_Position") );

			// Shinsw 20240723 MCC Modify : Theta Move.
			AlignAngle = StrToFloat ( AlignData->GetAttribute("DATASECTION|GENERAL","Stage Angle", "X_Position") );

			if( AlignAngle == 0 )
			{
				ThetaAngle = "0";
			}
			else if( AlignAngle == 1 )
			{
				ThetaAngle = "90";
			}
			else if( AlignAngle == 2 )
			{
				ThetaAngle = "180";
			}
			else if( AlignAngle == 3 )
			{
				ThetaAngle = "270";
			}

			VisionRecipe = Data->Variable["VISIONRECIPE"];

			if (VisionRecipe != "")
			{
    			JobDataList->Variable["RecipeLoad"]["Name"] = VisionRecipe ;
				JobDataList->Start("RecipeLoad");
			}


    		Data->Inc();
		break;

		case 7 :
			//Shinbh 20200915	:	[Modify] Pin Push/Pull Motor Init GlassAlign
//			if (JobDataList->GetState("MoveToFirstPosition") != jbsNone) break;
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") == jbsNone )
			{
				Data->Inc();
				break;
			}
		break;

		case 8 : //4
			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = GetStageAnglePos();
			JobDataList->Start("MoveIndexMotor");

			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = GetThetaAnglePos();
			JobDataList->Start("MoveThetaMotor");

			LogEqp->AddLog("[CMD] Index Move : " + FormatFloat("0.0",GetStageAnglePos()));
			LogEqp->AddLog("[CMD] Theta Move : " + FormatFloat("0.0",GetThetaAnglePos()));

			// Shinsw 20240723 MCC Modify : Theta Angle Move.
			SaveMCCLog("STG_THETA_MOV_" + ThetaAngle,"START");
			Data->Inc();
		break;

		case 9 :
			if (JobDataList->GetState("MoveIndexMotor")      != jbsNone ) break;
			if( JobDataList->GetState("MoveThetaMotor")		 != jbsNone ) break;
			JobDataList->Start("ServoOff");

			// Shinsw 20240723 MCC Modify : Theta Move.
			SaveMCCLog("STG_THETA_MOV_" + ThetaAngle,"END");
    		Data->Inc();
		break;

		case 10 :
			if (JobDataList->GetState("ServoOff")      != jbsNone ) break;

			AlignFocusSkip = false;

			if( AutoStage->PreAlignFinished == false )
			{
				LogEqp->AddLog("[CHECK] Pre-Align not yet");
				JobDataList->Start("PreAlign");
			}

			Data->Inc();
		break;

		case 11 :
			if (JobDataList->GetState("PreAlign") == jbsError )
			{
				Data->Error();
				break;
			}
			if (JobDataList->GetState("PreAlign") != jbsNone ) break;

			Data->Inc();
		break;

		case 12 :
			SaveMCCLog("FL_ALIGN_POS_MOV_X_","START");
			SaveMCCLog("RL_ALIGN_POS_MOV_X_","START");
			SaveMCCLog("FG_ALIGN_POS_MOV_Y_","START");
			SaveMCCLog("RG_ALIGN_POS_MOV_Y_","START");

			if( AlignData->GetAttribute("DATASECTION|GENERAL","Align Offset","USE") == "TRUE" )
			{
				double pos = StrToFloatDef(AlignData->GetAttribute("DATASECTION|GENERAL","Align Offset","FLRLX"),0);

				if( pos != 0 ) RLOffsetX = pos;
				else           RLOffsetX = s_StageNavi.RL_OffsetX;

            }
			else
			{
				RLOffsetX = s_StageNavi.RL_OffsetX;
            }
			RLOffsetY = s_StageNavi.RL_OffsetY;

//            if( Data->Variable["AlignType"] == "A" )   //Shinbh 20190311	:	[Modify]Align Type for 2head Align
			if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" )
			{
				if( JobDataList->Variable["GlassAlignType2"]["AlignType"] == "A" )
				{
					SecondDistance =  StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_A", "Y_Position") );

					FLAlignPosX = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark_A", "X_Position")  );
					FLAlignPosY = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark_A", "Y_Position") );
				}
				else if( JobDataList->Variable["GlassAlignType2"]["AlignType"] == "B" )
				{
					SecondDistance =  StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_B", "Y_Position") );

					FLAlignPosX = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark_B", "X_Position")  );
					FLAlignPosY = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark_B", "Y_Position") );
				}
			}
			else
			{
				SecondDistance =  StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second", "Y_Position") );

				FLAlignPosX = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark", "X_Position")  );
				FLAlignPosY = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark", "Y_Position") );
			}

			RLAlignPosX =  FLAlignPosX + RLOffsetX;
			RLAlignPosY =  FLAlignPosY + RLOffsetY + SecondDistance;

			JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(FLAlignPosX);
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(FLAlignPosY);
			JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(RLAlignPosX);
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(RLAlignPosY);
			JobDataList->Start("MoveLinearAll");

			FLSearchFlag = false;
			RLSearchFlag = false;

			FLX_Mov_Flag = false;
			RLX_Mov_Flag = false;
			FLY_Mov_Flag = false;
			RLY_Mov_Flag = false;
            MovingFlag = false;
			Data->Seq ++;
		break;

		case 13 :
			if( HWEngine->IsMovingAll() == false && MovingFlag == false)	break;

			MovingFlag = true;
			if( HWEngine->IsMoving["FRONT_LEFT_HEAD"] == false && FLX_Mov_Flag == false )
			{
				FLX_Mov_Flag = true;
				SaveMCCLog("FL_ALIGN_POS_MOV_X_","END");
			}
			if( HWEngine->IsMoving["REAR_LEFT_HEAD"] == false && RLX_Mov_Flag == false )
			{
				RLX_Mov_Flag = true;
				SaveMCCLog("RL_ALIGN_POS_MOV_X_","END");
			}
			if( HWEngine->IsMoving["FRONT_GANTRY"] == false && FLY_Mov_Flag == false )
			{
				FLY_Mov_Flag = true;
				SaveMCCLog("FG_ALIGN_POS_MOV_Y_","END");
			}
			if( HWEngine->IsMoving["REAR_GANTRY"] == false && RLY_Mov_Flag == false )
			{
				RLY_Mov_Flag = true;
				SaveMCCLog("RG_ALIGN_POS_MOV_Y_","END");
			}

			if (JobDataList->GetState("MoveLinearAll")   == jbsRun ) break;

			SaveMCCLog("STG_ALIGN_POS_MOV_","END");
			Data->Seq = 17;
		break;

		case 14 :

			if (JobDataList->GetState("FLAlignMarkSearch")   == jbsRun ) break;
			if( JobDataList->GetState("RLAlignMarkSearch")   == jbsRun ) break;

			if (FLSearchFlag == false)
    		{
    			JobDataList->Start("FLAlignMarkSearch");
    		}
    		if (RLSearchFlag == false)
			{
    			JobDataList->Start("RLAlignMarkSearch");
			}
    		Data->Inc();
		break;

		case 15 :
			if (JobDataList->GetState("FLAlignMarkSearch")   == jbsRun ) break;
			if( JobDataList->GetState("RLAlignMarkSearch")   == jbsRun ) break;

    		Data->Inc();
		break;

		case 16 :
			if (JobDataList->GetState("MoveLinearAllSubSite")        == jbsRun ) break;

			if (FLSearchFlag == false)
			{
				flx = JobDataList->Variable ["FLAlignMarkSearch"]["XOffset"] ;
				fly = JobDataList->Variable ["FLAlignMarkSearch"]["YOffset"] ;
				FLSearchFlag = JobDataList->Variable ["FLAlignMarkSearch"]["RETURN"] ;
				LogEqp->AddLog("flx : " + FloatToStr(flx) + ", fly : " + FloatToStr(fly) + ", FLSearchFlag : " + BoolToStr(FLSearchFlag) );
			}

			if (RLSearchFlag == false)
			{
				rlx = JobDataList->Variable ["RLAlignMarkSearch"]["XOffset"] ;
				rly = JobDataList->Variable ["RLAlignMarkSearch"]["YOffset"] ;
				RLSearchFlag = JobDataList->Variable ["RLAlignMarkSearch"]["RETURN"] ;
				LogEqp->AddLog("rlx : " + FloatToStr(rlx) + ", rly : " + FloatToStr(rly) + ", RLSearchFlag : " + BoolToStr(RLSearchFlag) );
			}

    		JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = HWEngine->ReadLP["FRONT_LEFT_HEAD"] + flx;
			JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = HWEngine->ReadLP["FRONT_GANTRY"] + fly;
			JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = HWEngine->ReadLP["REAR_LEFT_HEAD"] + rlx ;
			JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = HWEngine->ReadLP["REAR_GANTRY"] + rly;
    		JobDataList->Start("MoveLinearAllSubSite");

			FLSearchFlag = false;
			RLSearchFlag = false;
			Data->Inc();
		break;

		case 17 :
			if (JobDataList->GetState("MoveLinearAll")        == jbsRun ) break;
			if (JobDataList->GetState("MoveLinearAllSubSite") == jbsRun ) break;

			JobDataList->Start("FLReady");
			JobDataList->Start("RLReady");

			Data->Inc();
		break;

		case 18 :
			if( JobDataList->GetState("FLReady") != jbsNone ) break;
			if( JobDataList->GetState("RLReady") != jbsNone ) break;

			if( HWEngine->IsMovingAll() == true ) break;
    		Data->Inc();
		break;

		case 19 :
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			if (JobDataList->GetState("MoveLinearAllSubSite") != jbsNone ) break;

			SaveMCCLog("ALIGN_","START");
			SaveMCCLog("ALIGN_MARK_SEARCH_","START");

			if (AlignFocusSkip == false )
			{
				JobDataList->Start("FLAutoFocus");
				JobDataList->Start("RLAutoFocus");
				Data->Inc();
				break;
			}
			Data->Seq = 21;
		break;

		case 20 :
			if( JobDataList->GetState("FLAutoFocus") == jbsRun ) break;
			if( JobDataList->GetState("RLAutoFocus") == jbsRun ) break;

			if( UpperCase(JobDataList->Variable ["GlassAlignType2"]["IMGSAVE"]) == "TRUE" )
			{
				String FLImgName = "";
				FLImgName = Data->Variable["IMGFILEPATH"];
				FLImgName = FLImgName + "_ALIGN_" + "FL";

				FLImgPath 	= "";
				FLImgFName 	= "";
				String strGlassID = RunData->RunData["GLASS"]["GLASSID"]; //DMCIMComm->GlassData["H_PANELID_A"];
				FLImgPath = "FL\\ALIGN\\";
				FLImgFName = RunData->RunData["GLASS"]["GLASSID"]; //DMCIMComm->GlassData["H_PANELID_A"];
				//-------------------------------------------------

				String RLImgName = "";
				RLImgName = Data->Variable["IMGFILEPATH"];
				RLImgName = RLImgName + "_ALIGN_" + "RL";

				// JJangse 2018.07.04 : Image FTP->NETDrive Change
				RLImgPath = "";
				RLImgFName = "";
				RLImgPath = "RL\\ALIGN\\";
				RLImgFName = RunData->RunData["GLASS"]["GLASSID"]; //DMCIMComm->GlassData["H_PANELID_A"];
				//-------------------------------------------------

				JobDataList->Variable["FLSaveImage"]["IMGNAME"] = FLImgName;
    			JobDataList->Start("FLSaveImage");
				LogEqp->AddLog("[CMD] FL Align image save");

				JobDataList->Variable["RLSaveImage"]["IMGNAME"] = RLImgName;
				JobDataList->Start("RLSaveImage");
				LogEqp->AddLog("[CMD] RL Align image save");

				// JJangse 20180720 : FTP Used
				if( PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE" )
				{
					AutoMeasure->AddFTPSendFile(FLImgName);
					AutoMeasure->AddFTPSendFile(RLImgName);
				}
			}
			Data->Inc();
		break;

		case 21 :
			if( JobDataList->GetState("FLAlignMarkSearch")   == jbsRun ) break;
			if( JobDataList->GetState("RLAlignMarkSearch")   == jbsRun ) break;
			if( JobDataList->GetState("FLSaveImage")         == jbsRun ) break;
			if( JobDataList->GetState("RLSaveImage")         == jbsRun ) break;

			// JJangse 2018.07.04 : Image FTP->NETDrive Change
			if( PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE" )
			{
				// JJangse 20180720 : FTP Used
//				LogEqp->AddLog("FTP Used = TRUE (Image Copy)");
//				FileCopy(FLImgPath, FLImgFName);
//				FileCopy(RLImgPath, RLImgFName);
				AutoMeasure->FTPUpload_Start();
			}
			//---------------------------------------------------------

			if (FLSearchFlag == false)
			{
				JobDataList->Start("FLAlignMarkSearch");
			}
			if (RLSearchFlag == false)
			{
				JobDataList->Start("RLAlignMarkSearch");
			}
			Data->Inc();
		break;

		case 22 :
			if( JobDataList->GetState("FLAlignMarkSearch") == jbsRun ) break;
			if( JobDataList->GetState("RLAlignMarkSearch") == jbsRun ) break;

			if (FLSearchFlag == false)
			{
				flx = JobDataList->Variable ["FLAlignMarkSearch"]["XOffset"] ;
				fly = JobDataList->Variable ["FLAlignMarkSearch"]["YOffset"] ;
				FLSearchFlag = JobDataList->Variable ["FLAlignMarkSearch"]["RETURN"] ;
			}

			if (RLSearchFlag == false)
			{
				rlx = JobDataList->Variable ["RLAlignMarkSearch"]["XOffset"] ;
				rly = JobDataList->Variable ["RLAlignMarkSearch"]["YOffset"] ;
				RLSearchFlag = JobDataList->Variable ["RLAlignMarkSearch"]["RETURN"] ;
			}

			if (FLSearchFlag == true &&  RLSearchFlag == true)
			{
				FLAlignPosX 	= HWEngine->ReadLP["FRONT_LEFT_HEAD"]   +  flx;
				FLAlignPosY 	= HWEngine->ReadLP["FRONT_GANTRY"]      +  fly;
				RLAlignPosX 	= HWEngine->ReadLP["REAR_LEFT_HEAD"]    +  rlx;
				RLAlignPosY 	= HWEngine->ReadLP["REAR_GANTRY"]       +  rly;

				VisionDiff = RLAlignPosX - FLAlignPosX - RLOffsetX;
				AlignFocusSkip = true;
				Data->Seq = 27;
				break;
			}
			Data->Inc();
		break;

		case 23 :
			// Kevin Modify 2014.04.07 : Vision Two head align - Area search error
			if( SearchOffset(FLSearchIndex, flxOffset, flyOffset) == false )
			{
				Data->Alarm("2052");
				break;
			}

			// Kevin Modify 2014.04.07 : Vision Two head align - Area search error
			if( SearchOffset(RLSearchIndex, rlxOffset, rlyOffset) == false )
			{
				Data->Alarm("2052");
				break;
			}

			FLSearchIndex++;
			RLSearchIndex++;
			Data->Inc();
		break;

		case 24 :
			if (JobDataList->GetState("MoveLinearAllSubSite") != jbsNone ) break;

			// Shinsw 2024.09.03 : offset move add.
			if (FLSearchFlag == false )
			{
				JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = FLAlignPosX + flxOffset;
				JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = FLAlignPosY + flyOffset;
			}
			else
			{
				JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = FLAlignPosX;
				JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = FLAlignPosY;
			}

			if (RLSearchFlag == false )
			{
				JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = RLAlignPosX + rlxOffset ;
				JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = RLAlignPosY + rlyOffset;
			}
			else
			{
				JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = RLAlignPosX;
				JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = RLAlignPosY;
			}
			JobDataList->Start("MoveLinearAllSubSite");

			Data->Inc();
		break;

		case 25 :
			if (JobDataList->GetState("MoveLinearAllSubSite") != jbsNone ) break;

			if (JobDataList->GetState("FLAutoFocus")    == jbsRun ) break;
			if (JobDataList->GetState("RLAutoFocus")    == jbsRun ) break;

			if (AlignFocusSkip == false )
			{
				if (FLSearchFlag == false)
				{
					JobDataList->Start("FLAutoFocus");
				}
				if (RLSearchFlag == false)
				{
					JobDataList->Start("RLAutoFocus");
				}
			}
			Data->Inc();
		break;

		case 26 :
			if( JobDataList->GetState("FLAutoFocus") == jbsRun ) break;
			if( JobDataList->GetState("RLAutoFocus") == jbsRun ) break;

			if( JobDataList->GetState("FLAlignMarkSearch") == jbsRun ) break;
			if( JobDataList->GetState("RLAlignMarkSearch") == jbsRun ) break;

			if (FLSearchFlag == false)
			{
				JobDataList->Start("FLAlignMarkSearch");
			}
			if (RLSearchFlag == false)
			{
				JobDataList->Start("RLAlignMarkSearch");
			}
			Data->Seq = 22;
		break;

		case 27 :

			SaveMCCLog("ALIGN_MARK_SEARCH_","END");

			SaveMCCLog("STG_ALIGN_MOV_","START");

			if( JobDataList->GetState("MoveThetaMotor") == jbsRun ) break;

			if (abs(VisionDiff) > AlignJudge )
    		{
				JobDataList->Variable["MoveThetaMotor"]["NewPos"] = HWEngine->ReadLP["STAGE_THETA"] + VisionDiff * ThetaValue;
				JobDataList->Start("MoveThetaMotor");
				Data->Inc();
				Data->Seq = 224;
//				Data->Seq = 98;
			}
			else
			{
				EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
				if( EtcData->Value["LINEAR SQUARENESS"]["Value"] == "TRUE")
				{
					Data->Seq = 98;    //Linear squareness Check
				}
				else
				{
					Data->Seq = 225;   //Linear squareness Pass
				}
				SaveMCCLog("STG_ALIGN_MOV_","END");
				SaveMCCLog("ALIGN_","END");
			}
		break;

		case 98 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = HWEngine->ReadLP["FRONT_GANTRY"];
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = HWEngine->ReadLP["REAR_GANTRY"];//"AVOID";
			JobDataList->Start("MoveLinearAll");

			Data->Inc();
		break;

		case 99 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone  ) break;

			Data->Inc();
		break;

		case 100 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = FLAlignPosX + s_StageNavi.FR_OffsetX;
//			JobDataList->Variable["MoveLinearAll"]["FG"] = FLAlignPosY + s_StageNavi.FR_OffsetY;
			JobDataList->Variable["MoveLinearAll"]["FG"] = HWEngine->ReadLP["FRONT_GANTRY"];
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = RLAlignPosX + s_StageNavi.RR_OffsetX;//"AVOID";
//			JobDataList->Variable["MoveLinearAll"]["RG"] = RLAlignPosY + s_StageNavi.RR_OffsetY;//"AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = HWEngine->ReadLP["REAR_GANTRY"];
			JobDataList->Start("MoveLinearAll");

			Data->Inc();
		break;

		case 101 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone  ) break;

			Data->Inc();
		break;

		case 102 :
			JobDataList->Start("FRReady");
			JobDataList->Start("RRReady");
			Data->Inc();
		break;

		case 103 :
			if (JobDataList->GetState("FRReady")    == jbsRun ) break;
//			JobDataList->Start("FRAutoFocus");
//			JobDataList->Start("RRAutoFocus");
			Data->Inc();
		break;

		case 104 :
			if (JobDataList->GetState("FRAutoFocus")    == jbsRun ) break;
			JobDataList->Start("FRAlignMarkSearch");
			JobDataList->Start("RRAlignMarkSearch");
			Data->Inc();
		break;

		case 105 :
		{
			if (JobDataList->GetState("FRAlignMarkSearch")    == jbsRun ) break;
			if (JobDataList->GetState("RRAlignMarkSearch")    == jbsRun ) break;

			float frx = JobDataList->Variable ["FRAlignMarkSearch"]["XOffset"] ;
			float fry = JobDataList->Variable ["FRAlignMarkSearch"]["YOffset"] ;
			bool  succ = JobDataList->Variable ["FRAlignMarkSearch"]["RETURN"] ;

			if( succ == false )
			{
				LogVision->AddLog("[FRAlignMarkSearch] Search Fail" );
				Data->Alarm("3011");
				break;
			}

			float rrx = JobDataList->Variable ["RRAlignMarkSearch"]["XOffset"] ;
			float rry = JobDataList->Variable ["RRAlignMarkSearch"]["YOffset"] ;
			succ 	  = JobDataList->Variable ["RRAlignMarkSearch"]["RETURN"] ;

			if( succ == false )
			{
				LogVision->AddLog("[RRAlignMarkSearch] Search Fail" );
				Data->Alarm("3011");
				break;
			}

			String sLogA = "[ALIGN_RESULT][FR_X,RR_X] " + FormatFloat("0.00",frx) + "," + FormatFloat("0.00",rrx);
			String sLogB = "[ALIGN_RESULT][FR_Y,RR_Y] " + FormatFloat("0.00",fry) + "," + FormatFloat("0.00",rry);
			LogEqp->AddLog( sLogA );
			LogEqp->AddLog( sLogB );

			Data->Seq = 225;
		}
		break;

		case 224 :
			if( JobDataList->GetState("MoveThetaMotor") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveThetaMotor") != jbsNone ) break;
			FLSearchFlag = false;
			RLSearchFlag = false;
			Data->Seq = 14;
			SaveMCCLog("STG_ALIGN_MOV_","END");
			SaveMCCLog("ALIGN_","END");
			AlignTryCnt++;
		break;

		case 225 :
		{
//			String offset1 = "X"+ FormatFloat("0.0",RLAlignPosX - HWEngine->ReadLP["REAR_LEFT_HEAD"]) + "Y" + FormatFloat("0.0",RLAlignPosY - HWEngine->ReadLP["REAR_GANTRY"]);
//			String offset2 = "X"+ FormatFloat("0.0",FLAlignPosX - HWEngine->ReadLP["FRONT_LEFT_HEAD"]) + "Y" + FormatFloat("0.0",FLAlignPosY - HWEngine->ReadLP["FRONT_GANTRY"]);

			String offset1 = FormatFloat("0.0",FLAlignPosX - HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
			String offset2 = FormatFloat("0.0",FLAlignPosY - HWEngine->ReadLP["FRONT_GANTRY"]);

			RunData->RunData["GLASS"]["ALIGN_OFFSET1"] = offset1;
			RunData->RunData["GLASS"]["ALIGN_OFFSET2"] = offset2;

			_IOOnOff chk = HWEngine->OnOff["LAMP_ON"];

			if( chk == ioOn ) RunData->RunData["GLASS"]["ROOMLIGHT"] = "1";
			else              RunData->RunData["GLASS"]["ROOMLIGHT"] = "0";

			// Shinsw 20250402 : Stage Base Change.
            ChangeStageBase();

			// Center Point 설정
//			float CenterDisY = 0;
//			float CenterDisX = 0;
////
//			if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" )
//			{
//				if( JobDataList->Variable["GlassAlignType2"]["AlignType"] == "A" )
//				{
//					CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_A", "Y_Position") / 2;
//					CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third_A" , "X_Position") / 2;
//
//					LogEqp->AddLog("[Before Align] Stage_BaseX = " + FloatToStr(s_StageNavi.Glass_BaseX_A_180) );
//					LogEqp->AddLog("[Before Align] Stage_BaseY = " + FloatToStr(s_StageNavi.Glass_BaseY_A_180) );
//
////					s_StageNavi.Stage_BaseX = FLAlignPosX + CenterDisX;
////					s_StageNavi.Stage_BaseY = FLAlignPosY + CenterDisY;
//
//					s_StageNavi.Glass_BaseX_A_180 = FLAlignPosX + CenterDisX;
//					s_StageNavi.Glass_BaseY_A_180 = FLAlignPosY + CenterDisY;
//
//					LogEqp->AddLog("[After Align] Stage_BaseX = " + FloatToStr(s_StageNavi.Glass_BaseX_A_180) );
//					LogEqp->AddLog("[After Align] Stage_BaseY = " + FloatToStr(s_StageNavi.Glass_BaseY_A_180) );
//				}
//				else if( JobDataList->Variable["GlassAlignType2"]["AlignType"] == "B" )
//				{
//					CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_B", "Y_Position") / 2;
//					CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third_B" , "X_Position") / 2;
//				}
//			}
//			else
//			{
//				CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second", "Y_Position") / 2;
//				CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third" , "X_Position") / 2;
//
//				LogEqp->AddLog("[Before Align] Stage_BaseX = " + FloatToStr(s_StageNavi.Stage_BaseX) );
//				LogEqp->AddLog("[Before Align] Stage_BaseY = " + FloatToStr(s_StageNavi.Stage_BaseY) );
//
//				s_StageNavi.Stage_BaseX = FLAlignPosX + CenterDisX;
//				s_StageNavi.Stage_BaseY = FLAlignPosY + CenterDisY;
//
//				LogEqp->AddLog("[After Align] Stage_BaseX = " + FloatToStr(s_StageNavi.Stage_BaseX) );
//				LogEqp->AddLog("[After Align] Stage_BaseY = " + FloatToStr(s_StageNavi.Stage_BaseY) );
//			}

			HWEngine->Move["FRONT_LEFT_PUSHPULL"]  = StrToFloat(PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Prober pin position", "Value"));
			HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = StrToFloat(PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Prober pin position", "Value"));
			HWEngine->Move["REAR_LEFT_PUSHPULL"]   = StrToFloat(PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Prober pin position", "Value"));
			HWEngine->Move["REAR_RIGHT_PUSHPULL"]  = StrToFloat(PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Prober pin position", "Value"));

			LogEqp->AddLog("[END] Glass Align - Type 2");
			AlignFinished = true;
			Data->Stop();

			SaveMCCLog("ALIGN_OK","START");
			SaveMCCLog("ALIGN_OK","END");
			SaveMCCLog("ALIGN_PROCESS","END");
		}
		break;
	}
}
//----------------------------------------------------------------------------

float _AutoGlassAlign::GetThetaAlign()
{
	float pos;

	int Angle = StrToInt(AlignData-> GetAttribute("DATASECTION|GENERAL","Stage Angle", "X_Position"));

	switch(Angle)
	{
		case 0 :
			pos = StrToFloat(PosData->Value["THETA_POS"]["Align 0"]["Value"]);
			break;
		case 1 :
			pos = StrToFloat(PosData->Value["THETA_POS"]["Align 90"]["Value"]);
			break;
		case 2 :
			pos = StrToFloat(PosData->Value["THETA_POS"]["Align 180"]["Value"]);
			break;
		case 3 :
			pos = StrToFloat(PosData->Value["THETA_POS"]["Align 270"]["Value"]);
			break;
	}

	return pos;
}
//------------------------------------------------------------------------------

// Kevin Center Coordinate
//------------------------------------------------------------------------------
float _AutoGlassAlign::GetFLCenterX()
{
	// Shinbh 20191211	:	[add] Glass Type Select
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if ( glass == One_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_A_0;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_A_90;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_A_180;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_A_270;

	}
	else if( glass == Two_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_B_0;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_B_90;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_B_180;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_B_270;
	}
	else if( glass == TwoGlass )
	{
		if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A")
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_A_0;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_A_90;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_A_180;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_A_270;
		}
		else
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_B_0;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_B_90;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_B_180;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_B_270;
        }
	}
	else
	{
    	return s_StageNavi.Stage_BaseX;
    }
}
//------------------------------------------------------------------------------

float _AutoGlassAlign::GetFLCenterY()
{
// Shinbh 20191211	:	[add] Glass Type Select
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if ( glass == One_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_A_0;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_A_90;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_A_180;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_A_270;
	}
	else if( glass == Two_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_B_0;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_B_90;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_B_180;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_B_270;
	}
	else if( glass == TwoGlass )
	{
		if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A")
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_A_0;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_A_90;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_A_180;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_A_270;
		}
		else
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_B_0;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_B_90;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_B_180;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_B_270;
        }
	}
	else
	{
    	return s_StageNavi.Stage_BaseY;
    }
}
//------------------------------------------------------------------------------

float _AutoGlassAlign::GetFRCenterX()
{
// Shinbh 20191211	:	[add] Glass Type Select
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if ( glass == One_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_A_0 + s_StageNavi.FR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_A_90 + s_StageNavi.FR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_A_180 + s_StageNavi.FR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_A_270 + s_StageNavi.FR_OffsetX;
	}
	else if( glass == Two_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_B_0 + s_StageNavi.FR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_B_90 + s_StageNavi.FR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_B_180 + s_StageNavi.FR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_B_270 + s_StageNavi.FR_OffsetX;
	}
	else if( glass == TwoGlass )
	{
		if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A")
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_A_0 + s_StageNavi.FR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_A_90 + s_StageNavi.FR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_A_180 + s_StageNavi.FR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_A_270 + s_StageNavi.FR_OffsetX;
		}
		else
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_B_0 + s_StageNavi.FR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_B_90 + s_StageNavi.FR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_B_180 + s_StageNavi.FR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_B_270 + s_StageNavi.FR_OffsetX;
		}
	}
	else
	{
		return s_StageNavi.Stage_BaseX + s_StageNavi.FR_OffsetX;
	}
	return s_StageNavi.Stage_BaseX + s_StageNavi.FR_OffsetX;
}
float _AutoGlassAlign::GetFRCenterY()
{
// Shinbh 20191211	:	[add] Glass Type Select
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if ( glass == One_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_A_0 + s_StageNavi.FR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_A_90 + s_StageNavi.FR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_A_180 + s_StageNavi.FR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_A_270 + s_StageNavi.FR_OffsetY;
	}
	else if( glass == Two_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_B_0 + s_StageNavi.FR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_B_90 + s_StageNavi.FR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_B_180 + s_StageNavi.FR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_B_270 + s_StageNavi.FR_OffsetY;
	}
	else if( glass == TwoGlass )
	{
		if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A")
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_A_0 + s_StageNavi.FR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_A_90 + s_StageNavi.FR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_A_180 + s_StageNavi.FR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_A_270 + s_StageNavi.FR_OffsetY;
		}
		else
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_B_0 + s_StageNavi.FR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_B_90 + s_StageNavi.FR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_B_180 + s_StageNavi.FR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_B_270 + s_StageNavi.FR_OffsetY;
		}
	}
	else
	{
    	return s_StageNavi.Stage_BaseY + s_StageNavi.FR_OffsetY;
    }
}
//------------------------------------------------------------------------------

float _AutoGlassAlign::GetRLCenterX()
{
// Shinbh 20191211	:	[add] Glass Type Select
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if ( glass == One_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )			return s_StageNavi.Glass_BaseX_A_0   + s_StageNavi.RL_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_A_90  + s_StageNavi.RL_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_A_180 + s_StageNavi.RL_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_A_270 + s_StageNavi.RL_OffsetX;
	}
	else if( glass == Two_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )			return s_StageNavi.Glass_BaseX_B_0   + s_StageNavi.RL_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_B_90  + s_StageNavi.RL_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_B_180 + s_StageNavi.RL_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_B_270 + s_StageNavi.RL_OffsetX;
	}
	else if( glass == TwoGlass )
	{
		if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A")
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )			return s_StageNavi.Glass_BaseX_A_0   + s_StageNavi.RL_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_A_90  + s_StageNavi.RL_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_A_180 + s_StageNavi.RL_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_A_270 + s_StageNavi.RL_OffsetX;
		}
		else
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )			return s_StageNavi.Glass_BaseX_B_0   + s_StageNavi.RL_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_B_90  + s_StageNavi.RL_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_B_180 + s_StageNavi.RL_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_B_270 + s_StageNavi.RL_OffsetX;
        }
	}
	else
	{
		return s_StageNavi.Stage_BaseX + s_StageNavi.RL_OffsetX;
	}
}
float _AutoGlassAlign::GetRLCenterY()
{
// Shinbh 20191211	:	[add] Glass Type Select
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if ( glass == One_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_A_0 + s_StageNavi.RL_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_A_90 + s_StageNavi.RL_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_A_180 + s_StageNavi.RL_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_A_270 + s_StageNavi.RL_OffsetY;
	}
	else if( glass == Two_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_B_0 + s_StageNavi.RL_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_B_90 + s_StageNavi.RL_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_B_180 + s_StageNavi.RL_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_B_270 + s_StageNavi.RL_OffsetY;
	}
	else if( glass == TwoGlass )
	{
		if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A")
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_A_0 + s_StageNavi.RL_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_A_90 + s_StageNavi.RL_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_A_180 + s_StageNavi.RL_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_A_270 + s_StageNavi.RL_OffsetY;
		}
		else
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_B_0 + s_StageNavi.RL_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_B_90 + s_StageNavi.RL_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_B_180 + s_StageNavi.RL_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_B_270 + s_StageNavi.RL_OffsetY;
		}
	}
	else
	{
		return s_StageNavi.Stage_BaseY + s_StageNavi.RL_OffsetY;
	}
}
//------------------------------------------------------------------------------

float _AutoGlassAlign::GetRRCenterX()
{
// Shinbh 20191211	:	[add] Glass Type Select
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if ( glass == One_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_A_0 + s_StageNavi.RR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_A_90 + s_StageNavi.RR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_A_180 + s_StageNavi.RR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_A_270 + s_StageNavi.RR_OffsetX;
	}
	else if( glass == Two_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_B_0 + s_StageNavi.RR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_B_90 + s_StageNavi.RR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_B_180 + s_StageNavi.RR_OffsetX;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_B_270 + s_StageNavi.RR_OffsetX;
	}
	else if( glass == TwoGlass )
	{
		if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A")
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_A_0 + s_StageNavi.RR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_A_90 + s_StageNavi.RR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_A_180 + s_StageNavi.RR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_A_270 + s_StageNavi.RR_OffsetX;
		}
		else
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseX_B_0 + s_StageNavi.RR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseX_B_90 + s_StageNavi.RR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseX_B_180 + s_StageNavi.RR_OffsetX;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseX_B_270 + s_StageNavi.RR_OffsetX;
		}
	}
	else
	{
		return s_StageNavi.Stage_BaseX + s_StageNavi.RR_OffsetX;
	}
}
float _AutoGlassAlign::GetRRCenterY()
{
// Shinbh 20191211	:	[add] Glass Type Select
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if ( glass == One_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_A_0 + s_StageNavi.RR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_A_90 + s_StageNavi.RR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_A_180 + s_StageNavi.RR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_A_270 + s_StageNavi.RR_OffsetY;
	}
	else if( glass == Two_HalfGlass )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_B_0 + s_StageNavi.RR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_B_90 + s_StageNavi.RR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_B_180 + s_StageNavi.RR_OffsetY;
		else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_B_270 + s_StageNavi.RR_OffsetY;
	}
	else if( glass == TwoGlass )
	{
		if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A")
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_A_0 + s_StageNavi.RR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_A_90 + s_StageNavi.RR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_A_180 + s_StageNavi.RR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_A_270 + s_StageNavi.RR_OffsetY;
		}
		else
		{
			if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )	return s_StageNavi.Glass_BaseY_B_0 + s_StageNavi.RR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )	return s_StageNavi.Glass_BaseY_B_90 + s_StageNavi.RR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	return s_StageNavi.Glass_BaseY_B_180 + s_StageNavi.RR_OffsetY;
			else if ( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	return s_StageNavi.Glass_BaseY_B_270 + s_StageNavi.RR_OffsetY;
        }
	}
	else
	{
		return s_StageNavi.Stage_BaseY + s_StageNavi.RR_OffsetY;
    }
}
//------------------------------------------------------------------------------

void _fastcall _AutoGlassAlign::FLAreaSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[FL Area Search] ... Start");

			FLSearchIndex = 0;
			flxOffset = 0;
			flyOffset = 0;

			AreaSearchOriginX = HWEngine->ReadLP["FRONT_LEFT_HEAD"];
			AreaSearchOriginY = HWEngine->ReadLP["FRONT_GANTRY"];

			Data->Inc();
		break;

		case 1 :
			if( JobDataList->GetState("FLAlignMarkSearch") == jbsRun ) break;

			FLSearchFlag = JobDataList->Variable ["FLAlignMarkSearch"]["RETURN"] ;

			if( FLSearchFlag == true )
			{
				Data->Seq = 100;
				break;
			}

			Data->Inc();
		break;

		case 2 :
			// Kevin Modify 2014.04.08 : Vision One head align - Area search error
			if( SearchOffset(FLSearchIndex, flxOffset, flyOffset) == false )
			{
				Data->Alarm("2052");
				break;
    		}

			FLSearchIndex++;
			Data->Inc();
		break;

		case 3 :
			if (JobDataList->GetState("MoveLinearAllSubSite") != jbsNone ) break;

			// Kevin Modify 2014.04.08 : Vision One head align - Area search error
			if( FLSearchFlag == false )
			{
				JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = AreaSearchOriginX + flxOffset;
				JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = AreaSearchOriginY + flyOffset;
			}
			else
			{
				JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = FLAlignPosX;
				JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = FLAlignPosY;
			}
			JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = "AVOID";

			JobDataList->Start("MoveLinearAllSubSite");
			Data->Inc();
		break;

		case 4 :
			if (JobDataList->GetState("MoveLinearAllSubSite") != jbsNone ) break;

			Data->Inc();
		break;

		case 5 :
			if( JobDataList->GetState("FLAlignMarkSearch") == jbsRun ) break;

			if (FLSearchFlag == false)
			{
				JobDataList->Start("FLAlignMarkSearch");
    		}
			Data->Seq = 1;
		break;

		case 100 :
			LogEqp->AddLog("[FL Area Search] ... Stop");
			Data->Stop();
		break;
	}
}
//----------------------------------------------------------------------------

void _fastcall _AutoGlassAlign::HeadPinAirBlow(_JobData *Data)
{
	// Head Pin Air Blow
	int nRepCnt  = Data->Variable["RepeatCnt"];
	int nRCount  = Data->Variable["RCount"];
	int nGlsCnt  = Data->Variable["GlassCnt"];
	int nGCount  = Data->Variable["GCount"];
	int nRunTime = Data->Variable["RunTime"];

	// User Setting Glass Count
	if( nGlsCnt <= 0 )
	{
		Data->Variable["GCount"] = 1;
		Data->Stop();
		return;
	}

	if( nGCount < nGlsCnt )
	{
		Data->Variable["GCount"] = (nGCount +1);
		Data->Stop();
		return;
	}

	// User Setting Repeat Count
	if( nRepCnt <= 0 )
	{
		Data->Variable["RCount"] = 1;
		Data->Stop();
		return;
	}

	switch( Data->Seq )
	{
	 case 0 :
	 {
//		if( HWEngine->IOExist["FL_HEATING_SOL"] == true )	HWEngine->OnOff["FL_HEATING_SOL"]  = ioOn;
//		if( HWEngine->IOExist["FR_HEATING_SOL"] == true )	HWEngine->OnOff["FR_HEATING_SOL"]  = ioOn;
//		if( HWEngine->IOExist["RL_HEATING_SOL"] == true )	HWEngine->OnOff["RL_HEATING_SOL"]  = ioOn;
//		if( HWEngine->IOExist["RR_HEATING_SOL"] == true )	HWEngine->OnOff["RR_HEATING_SOL"]  = ioOn;

		if( HWEngine->IOExist["FRONT_PIN_BLOW"] == true )	HWEngine->OnOff["FRONT_PIN_BLOW"]  = ioOn;
		if( HWEngine->IOExist["REAR_PIN_BLOW"] 	== true )	HWEngine->OnOff["REAR_PIN_BLOW"]   = ioOn;

		if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"]   = ioOn;
		if( HWEngine->IOExist["HEAD_AIR_BLOW_1"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_1"] = ioOn;
		if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOn;

		Data->SetTimeOut(nRunTime);
		LogEqp->AddLog("[HeadPinAirBlow] ... Start");
		Data->Seq++;
	 }
	 break;

	 case 1 :
	 {
		if( Data->CheckTimeOut() == false )
		{
			break;
		}

//		if( HWEngine->IOExist["FL_HEATING_SOL"] == true )	HWEngine->OnOff["FL_HEATING_SOL"]  = ioOff;
//		if( HWEngine->IOExist["FR_HEATING_SOL"] == true )	HWEngine->OnOff["FR_HEATING_SOL"]  = ioOff;
//		if( HWEngine->IOExist["RL_HEATING_SOL"] == true )	HWEngine->OnOff["RL_HEATING_SOL"]  = ioOff;
//		if( HWEngine->IOExist["RR_HEATING_SOL"] == true )	HWEngine->OnOff["RR_HEATING_SOL"]  = ioOff;

		if( HWEngine->IOExist["FRONT_PIN_BLOW"] == true )	HWEngine->OnOff["FRONT_PIN_BLOW"]  = ioOff;
		if( HWEngine->IOExist["REAR_PIN_BLOW"] 	== true )	HWEngine->OnOff["REAR_PIN_BLOW"]   = ioOff;

		if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"]   = ioOff;
		if( HWEngine->IOExist["HEAD_AIR_BLOW_1"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_1"] = ioOff;
		if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOff;

		Data->SetTimeOut(500);
		LogEqp->AddLog("[HeadPinAirBlow] ... Stop");
		Data->Seq++;
	 }
	 break;

	 case 2 :
	 {
	 	if( Data->CheckTimeOut() == false )
		{
			break;
		}

		if( nRCount < nRepCnt )
		{
			Data->Variable["RCount"] = (nRCount +1);
			Data->Seq = 0;
			break;
		}

		Data->Seq++;
	 }
	 break;

	 case 3 :
	 {
		Data->Variable["GCount"] = 1;
		Data->Variable["RCount"] = 1;
		Data->Stop();
	 }
	 break;
	}
}
//----------------------------------------------------------------------------

void _AutoGlassAlign::LoadSeachArea()
{

	TStringList *LoadFile = new TStringList;
    String Path = ExtractFilePath(Application->ExeName);
    LoadFile->LoadFromFile(Path + "Data\\SearchArea.dat");

	for (int i = 0; i < LoadFile->Count ; i++)
    {
        String tmp = LoadFile->Strings[i];
        int pos = tmp.Pos(',');
        _SearchAreaPos *tmpOffset = new _SearchAreaPos;
        String Sub1 = tmp.SubString(1, pos - 1);
		String Sub2 = tmp.SubString(pos + 1, tmp.Length());

        tmpOffset->XOffset = StrToFloat(Sub1);
        tmpOffset->YOffset = StrToFloat(Sub2);
		SearchAreaList->Add(tmpOffset);
	}

    delete LoadFile;
}
//----------------------------------------------------------------------------

void _AutoGlassAlign::LoadAlignData(String RecipeName)
{
	AlignData->Open("Align\\"  + RecipeName);

	FLAlignPosX = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark", "X_Position"));
	FLAlignPosY = StrToFloat(AlignData-> GetAttribute("DATASECTION|GENERAL","FL Align Mark", "Y_Position"));

}
//---------------------------------------------------------------------------
// JJangse 2018.07.04 : Image FTP->NETDrive Change
void _AutoGlassAlign::FileCopy(String ImagePath, String ImageFileName)
{
	LogEqp->AddLog("[_AutoGlassAlign][FileCopy]---START");
	LogEqp->AddLog("ImagePath : " + ImagePath + ", ImageFileName : " + ImageFileName);


//	String sPath = ExtractFilePath(Application->ExeName) + "INI\\FTPConfig.ini";
//	TIniFile *IniFile = new TIniFile(sPath);
//	String mFtpRemotePath = IniFile->ReadString("FTP","REMOTE_PATH","FTP");
//	String mDrive = IniFile->ReadString("FTP","DRIVE","H:");
//	delete IniFile;

	String sVImageDrive = PosData->Value["ETC"]["Vision Image Connect"]["Drive"];
	String sFTPImageDrive = PosData->Value["ETC"]["FTP Connect"]["Drive"];

	String Src = sVImageDrive + "\\" + ImagePath + ImageFileName + ".jpg";
	String Dest = sFTPImageDrive + "\\" + ImagePath + ImageFileName + ".jpg";

	String Dest1 = sFTPImageDrive + "\\" + ImagePath;
	if (DirectoryExists(Dest1) == false)
	{
		ForceDirectories(Dest1);
	}

	LogEqp->AddLog("Src : " + Src + ", Dest : " + Dest);

	bool ret = CopyFile(Src.c_str() , Dest.c_str()  , false);

	if (ret == false)
	{
		LogEqp->AddLog("Image Data Copy Fail..");
	}
	else
	{
		LogEqp->AddLog("Image Data Copy Succ..");
	}

	LogEqp->AddLog("[_AutoGlassAlign][FileCopy]---END");
}
//---------------------------------------------------------------------------

void _AutoGlassAlign::ChangeStageBase()
{
	// Center Point 설정
	float CenterDisY = 0;
	float CenterDisX = 0;

	// Shinsw 20240723 MCC Modify : Theta Move.
	AlignAngle = StrToFloat ( AlignData->GetAttribute("DATASECTION|GENERAL","Stage Angle", "X_Position") );

	if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" )
	{
		if( JobDataList->Variable["GlassAlignType2"]["AlignType"] == "A" )
		{
			CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_A", "Y_Position") / 2;
			CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third_A" , "X_Position") / 2;

			if( AlignAngle == 0 )
			{
				LogEqp->AddLog("[Before Align] Glass_BaseX_A_0 = " + FloatToStr(s_StageNavi.Glass_BaseX_A_0) );
				LogEqp->AddLog("[Before Align] Glass_BaseY_A_0 = " + FloatToStr(s_StageNavi.Glass_BaseY_A_0) );

				s_StageNavi.Glass_BaseX_A_0 = FLAlignPosX + CenterDisX;
				s_StageNavi.Glass_BaseY_A_0 = FLAlignPosY + CenterDisY;

				LogEqp->AddLog("[After Align] Glass_BaseX_A_0 = " + FloatToStr(s_StageNavi.Glass_BaseX_A_0) );
				LogEqp->AddLog("[After Align] Glass_BaseY_A_0 = " + FloatToStr(s_StageNavi.Glass_BaseY_A_0) );
			}
			else if( AlignAngle == 1 )
			{
				LogEqp->AddLog("[Before Align] Glass_BaseX_A_90 = " + FloatToStr(s_StageNavi.Glass_BaseX_A_90) );
				LogEqp->AddLog("[Before Align] Glass_BaseY_A_90 = " + FloatToStr(s_StageNavi.Glass_BaseY_A_90) );

				s_StageNavi.Glass_BaseX_A_90 = FLAlignPosX + CenterDisX;
				s_StageNavi.Glass_BaseY_A_90 = FLAlignPosY + CenterDisY;

				LogEqp->AddLog("[After Align] Glass_BaseX_A_90 = " + FloatToStr(s_StageNavi.Glass_BaseX_A_90) );
				LogEqp->AddLog("[After Align] Glass_BaseY_A_90 = " + FloatToStr(s_StageNavi.Glass_BaseY_A_90) );
			}
			else if( AlignAngle == 2 )
			{
				LogEqp->AddLog("[Before Align] Glass_BaseX_A_180 = " + FloatToStr(s_StageNavi.Glass_BaseX_A_180) );
				LogEqp->AddLog("[Before Align] Glass_BaseY_A_180 = " + FloatToStr(s_StageNavi.Glass_BaseY_A_180) );

				s_StageNavi.Glass_BaseX_A_180 = FLAlignPosX + CenterDisX;
				s_StageNavi.Glass_BaseY_A_180 = FLAlignPosY + CenterDisY;

				LogEqp->AddLog("[After Align] Glass_BaseX_A_180 = " + FloatToStr(s_StageNavi.Glass_BaseX_A_180) );
				LogEqp->AddLog("[After Align] Glass_BaseY_A_180 = " + FloatToStr(s_StageNavi.Glass_BaseY_A_180) );
			}
			else if( AlignAngle == 3 )
			{
				LogEqp->AddLog("[Before Align] Glass_BaseX_A_270 = " + FloatToStr(s_StageNavi.Glass_BaseX_A_270) );
				LogEqp->AddLog("[Before Align] Glass_BaseY_A_270 = " + FloatToStr(s_StageNavi.Glass_BaseY_A_270) );

				s_StageNavi.Glass_BaseX_A_270 = FLAlignPosX + CenterDisX;
				s_StageNavi.Glass_BaseY_A_270 = FLAlignPosY + CenterDisY;

				LogEqp->AddLog("[After Align] Glass_BaseX_A_270 = " + FloatToStr(s_StageNavi.Glass_BaseX_A_270) );
				LogEqp->AddLog("[After Align] Glass_BaseY_A_270 = " + FloatToStr(s_StageNavi.Glass_BaseY_A_270) );
			}
		}
		else if( JobDataList->Variable["GlassAlignType2"]["AlignType"] == "B" )
		{
			CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second_B", "Y_Position") / 2;
			CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third_B" , "X_Position") / 2;

			if( AlignAngle == 0 )
			{
				LogEqp->AddLog("[Before Align] Glass_BaseX_B_0 = " + FloatToStr(s_StageNavi.Glass_BaseX_B_0) );
				LogEqp->AddLog("[Before Align] Glass_BaseY_B_0 = " + FloatToStr(s_StageNavi.Glass_BaseY_B_0) );

				s_StageNavi.Glass_BaseX_B_0 = FLAlignPosX + CenterDisX;
				s_StageNavi.Glass_BaseY_B_0 = FLAlignPosY + CenterDisY;

				LogEqp->AddLog("[After Align] Glass_BaseX_B_0 = " + FloatToStr(s_StageNavi.Glass_BaseX_B_0) );
				LogEqp->AddLog("[After Align] Glass_BaseY_B_0 = " + FloatToStr(s_StageNavi.Glass_BaseY_B_0) );
			}
			else if( AlignAngle == 1 )
			{
				LogEqp->AddLog("[Before Align] Glass_BaseX_B_90 = " + FloatToStr(s_StageNavi.Glass_BaseX_B_90) );
				LogEqp->AddLog("[Before Align] Glass_BaseY_B_90 = " + FloatToStr(s_StageNavi.Glass_BaseY_B_90) );

				s_StageNavi.Glass_BaseX_B_90 = FLAlignPosX + CenterDisX;
				s_StageNavi.Glass_BaseY_B_90 = FLAlignPosY + CenterDisY;

				LogEqp->AddLog("[After Align] Glass_BaseX_B_90 = " + FloatToStr(s_StageNavi.Glass_BaseX_B_90) );
				LogEqp->AddLog("[After Align] Glass_BaseY_B_90 = " + FloatToStr(s_StageNavi.Glass_BaseY_B_90) );
			}
			else if( AlignAngle == 2 )
			{
				LogEqp->AddLog("[Before Align] Glass_BaseX_B_180 = " + FloatToStr(s_StageNavi.Glass_BaseX_B_180) );
				LogEqp->AddLog("[Before Align] Glass_BaseY_B_180 = " + FloatToStr(s_StageNavi.Glass_BaseY_B_180) );

				s_StageNavi.Glass_BaseX_B_180 = FLAlignPosX + CenterDisX;
				s_StageNavi.Glass_BaseY_B_180 = FLAlignPosY + CenterDisY;

				LogEqp->AddLog("[After Align] Glass_BaseX_B_180 = " + FloatToStr(s_StageNavi.Glass_BaseX_B_180) );
				LogEqp->AddLog("[After Align] Glass_BaseY_B_180 = " + FloatToStr(s_StageNavi.Glass_BaseY_B_180) );
			}
			else if( AlignAngle == 3 )
			{
				LogEqp->AddLog("[Before Align] Glass_BaseX_B_270 = " + FloatToStr(s_StageNavi.Glass_BaseX_B_270) );
				LogEqp->AddLog("[Before Align] Glass_BaseY_B_270 = " + FloatToStr(s_StageNavi.Glass_BaseY_B_270) );

				s_StageNavi.Glass_BaseX_B_270 = FLAlignPosX + CenterDisX;
				s_StageNavi.Glass_BaseY_B_270 = FLAlignPosY + CenterDisY;

				LogEqp->AddLog("[After Align] Glass_BaseX_B_270 = " + FloatToStr(s_StageNavi.Glass_BaseX_B_270) );
				LogEqp->AddLog("[After Align] Glass_BaseY_B_270 = " + FloatToStr(s_StageNavi.Glass_BaseY_B_270) );
			}
		}
	}
	else
	{
		CenterDisY = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Second", "Y_Position") / 2;
		CenterDisX = AlignData-> GetAttribute("DATASECTION|GENERAL","FL Third" , "X_Position") / 2;

		LogEqp->AddLog("[Before Align] Stage_BaseX = " + FloatToStr(s_StageNavi.Stage_BaseX) );
		LogEqp->AddLog("[Before Align] Stage_BaseY = " + FloatToStr(s_StageNavi.Stage_BaseY) );

		s_StageNavi.Stage_BaseX = FLAlignPosX + CenterDisX;
		s_StageNavi.Stage_BaseY = FLAlignPosY + CenterDisY;

		LogEqp->AddLog("[After Align] Stage_BaseX = " + FloatToStr(s_StageNavi.Stage_BaseX) );
		LogEqp->AddLog("[After Align] Stage_BaseY = " + FloatToStr(s_StageNavi.Stage_BaseY) );
	}
}
//---------------------------------------------------------------------------

