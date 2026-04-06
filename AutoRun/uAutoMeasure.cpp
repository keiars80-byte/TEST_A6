//---------------------------------------------------------------------------

#include <vcl.h>
#include <tlhelp32.h>
#pragma hdrstop

#include "uAutoMeasure.h"

#include "uAutoStage.h"
#include "uAutoGlassAlign.h"
#include "uAutoLinear.h"
#include "uAutoVision.h"
#include "uAutoTester.h"
#include "uAutoRun.h"

#include "uDMFTP2.h"
#include "uCommon.h"
#include "uLogCommon.h"
#include "uHWEngineObject.h"
#include "uHWCommon.h"

#include "uXMLRunData.h"
#include "uXMLPosData.h"
#include "uXMLSpeedData.h"
#include "uXMLPPID_4Head2.h"
#include "uXMLOptionData.h"
#include "uXMLTimeData.h"
#include "uXMLETCData.h"
#include "uXMLAlarmDataList.h"

#include "uBLSeq.h"
#include "uHCSeq.h"
#include "uTLSeq.h"
#include "uVCRComm.h"

#include "uDMCIMComm.h"

#include "uFrmMain.h"
#include "dm_FDC.h"
#include "dm_MCC.h"
#include "clsPinBlobMng.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

_AutoMeasure *AutoMeasure;

_AutoMeasure::_AutoMeasure()
{
	JobDataList->Add("MeasureRun"         	, jbl10        		, &MeasureRun);
	JobDataList->AddVariable("MeasureRun"	, "Tester"			, 0);
	JobDataList->AddVariable("MeasureRun"	, "ContactSkip"		, 0);
	JobDataList->AddVariable("MeasureRun"	, "GLASSID"			, 0);
	JobDataList->AddVariable("MeasureRun"	, "OPERID"			, 0);
	JobDataList->AddVariable("MeasureRun"	, "IMGFILEPATH"		, 0);

	JobDataList->Add("MeasureAllOff"        , jbl10      		, &MeasureAllOff);

	JobDataList->Add("FLSeparateSubSite"    , jbl10      		, &FLSeparateSubSite);
	JobDataList->Add("FRSeparateSubSite"    , jbl10      		, &FRSeparateSubSite);
	JobDataList->Add("RLSeparateSubSite"    , jbl10      		, &RLSeparateSubSite);
	JobDataList->Add("RRSeparateSubSite"    , jbl10      		, &RRSeparateSubSite);

	JobDataList->Add("AllSearch"        	, jbl10       		, &AllSearch  );
	JobDataList->Add("SubSiteMove"        	, jbl10     		, &SubSiteMove);

	JobDataList->Add("GroupMove"        	, jbl10     		, &GroupMove);
	JobDataList->AddVariable("GroupMove"	, "Axis"			, 0);
	JobDataList->AddVariable("GroupMove"	, "GroupPosX"		, 0);
	JobDataList->AddVariable("GroupMove"	, "GroupPosY"		, 0);

	JobDataList->Add("VCRRun"         		, jbl10     		, &VCRRun );
	JobDataList->Add("VCRRead"        		, jbl10     		, &VCRRead);

	JobDataList->Add("MeasureDark"        	, jbl10     		, &MeasureDark);
	JobDataList->AddVariable("MeasureDark"	, "Tester"			, 0);
	JobDataList->Add("MeasureBL"   		  	, jbl10     		, &MeasureBL);
	JobDataList->AddVariable("MeasureBL"	, "Tester"			, 0);
	JobDataList->Add("MeasureTemp"        	, jbl10     		, &MeasureTemp);
	JobDataList->AddVariable("MeasureTemp"	, "Tester"			, 0);
	JobDataList->Add("MeasureMulti"       	, jbl10     		, &MeasureMulti);
	JobDataList->AddVariable("MeasureMulti"	, "Tester"			, 0);
	JobDataList->Add("MeasureTL"         	, jbl10             , &MeasureTL);
	JobDataList->AddVariable("MeasureTL"	, "Tester"			, 0);

	JobDataList->Add("GroupSearch"       	, jbl10     		, &GroupSearch);


	JobDataList->Add("B8_VCR_ReadingFail"   , jbl10     		, &B8_VCR_ReadingFail);
	JobDataList->Add("B8_VCR_Mismatch"      , jbl10     		, &B8_VCR_Mismatch);
	//jeonjaehoon 20180109 : VCR modify (key in mode : reading ok, host id <-> reading ID mismatch )
	JobDataList->Add("VCR_KeyIn_Mismatch"   , jbl10     		, &VCR_KeyIn_Mismatch);

	JobDataList->Add("FTP_ImageUpload"       , jbl1     , &FTP_ImageUpload);
	JobDataList->Start("FTP_ImageUpload");

	BLValueList 		= new TStringList;
	TempValueList		= new TStringList;
	TLValueList         = new TStringList;

	SourceImage 		= new TStringList;
	TargetImage 		= new TStringList;
	SaveImagePath 		= new TStringList;


	m_nSubsiteNowContactCount = 0;

	m_bContactLog = false;

	MeasureStartTime = "";
}
//---------------------------------------------------------------------------

_AutoMeasure::~_AutoMeasure()
{
	delete   BLValueList ;
	delete   TempValueList;
	delete   TLValueList;
}
//---------------------------------------------------------------------------

void _AutoMeasure::CheckMeasurePoint()
{
    String Group, Enabled;

    String tmpLog;
	LogEqp->AddLog("Measure Point ---------------");

    Group   = PPID->Recipe["Name"];

	tmpLog.sprintf(L"Measure Point : %s " , Group);
	LogEqp->AddLog(tmpLog);

	Group   = PPID->Recipe["FL"];
	Enabled = PPID->Recipe["FL_CHECK"];
	tmpLog.sprintf(L"Front Left Head : [%s] - %s", Group.c_str(), Enabled.c_str());
	LogEqp->AddLog(tmpLog);
	RunData->RunData["MEA1"]["GROUP"] = Group;
	MeasureData.FLGroupNo = StrToIntDef(Group,0);

	Group   = PPID->Recipe["FR"];
	Enabled = PPID->Recipe["FR_CHECK"];
	tmpLog.sprintf(L"Front Right Head : [%s] - %s", Group.c_str(), Enabled.c_str());
	LogEqp->AddLog(tmpLog);
	RunData->RunData["MEA2"]["GROUP"] = Group;
	MeasureData.FRGroupNo = StrToIntDef(Group,0);


	Group   = PPID->Recipe["RL"];
	Enabled = PPID->Recipe["RL_CHECK"];
	tmpLog.sprintf(L"Rear Left Head : [%s] - %s", Group.c_str(), Enabled.c_str());
	LogEqp->AddLog(tmpLog);
	RunData->RunData["MEA3"]["GROUP"] = Group;
	MeasureData.RLGroupNo = StrToIntDef(Group,0);

	Group   = PPID->Recipe["RR"];
	Enabled = PPID->Recipe["RR_CHECK"];
	tmpLog.sprintf(L"Rear Right Head : [%s] - %s", Group.c_str(), Enabled.c_str());
	LogEqp->AddLog(tmpLog);
	RunData->RunData["MEA4"]["GROUP"] = Group;
	MeasureData.RRGroupNo = StrToIntDef(Group,0);

    LogEqp->AddLog("-----------------------------");
}
//---------------------------------------------------------------------------

void _AutoMeasure::SetVisionOffset()
{
	if( MeasureData.FLUse == true )
	{
		flGroupX = flGroupX + AutoVision->XPos[cmrFL];
		String Log;
		Log.sprintf(L"FL Group Mark X Vision Offset : %f", AutoVision->XPos[cmrFL]);
		LogEqp->AddLog(Log);
		FDC_DATA.FL_GRP_SEARCH_OFFSET_X = AutoVision->XPos[cmrFL];
	}
	if( MeasureData.FRUse == true )
	{
		frGroupX = frGroupX + AutoVision->XPos[cmrFR];
		String Log;
		Log.sprintf(L"FR Group Mark X Vision Offset : %f", AutoVision->XPos[cmrFR]);
		LogEqp->AddLog(Log);
		FDC_DATA.FR_GRP_SEARCH_OFFSET_X = AutoVision->XPos[cmrFR];
	}
	if( MeasureData.RLUse == true )
	{
		rlGroupX = rlGroupX + AutoVision->XPos[cmrRL];
		String Log;
		Log.sprintf(L"RL Group Mark X Vision Offset : %f", AutoVision->XPos[cmrRL]);
		LogEqp->AddLog(Log);
		FDC_DATA.RL_GRP_SEARCH_OFFSET_X = AutoVision->XPos[cmrRL];
	}
	if( MeasureData.RRUse == true )
	{
		rrGroupX = rrGroupX + AutoVision->XPos[cmrRR];
		String Log;
		Log.sprintf(L"RR Group Mark X Vision Offset : %f", AutoVision->XPos[cmrRR]);
		LogEqp->AddLog(Log);
		FDC_DATA.RR_GRP_SEARCH_OFFSET_X = AutoVision->XPos[cmrRR];
	}

	if( MeasureData.FLUse == true )
	{
		frontY = frontY + AutoVision->YPos[cmrFL] ;
		String Log;
		Log.sprintf(L"FL Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrFL]);
		// Shinsw tmp
		if( MeasureData.FRUse == true ) Log.sprintf(L"FR Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrFR]);
		LogEqp->AddLog(Log);
		FDC_DATA.FL_GRP_SEARCH_OFFSET_Y = AutoVision->YPos[cmrFL];
	}
	else if( MeasureData.FRUse == true )
	{
		frontY = frontY + AutoVision->YPos[cmrFR] ;
		String Log;
		Log.sprintf(L"FR Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrFR]);
		LogEqp->AddLog(Log);
		FDC_DATA.FR_GRP_SEARCH_OFFSET_Y = AutoVision->YPos[cmrFR];
	}

	if( MeasureData.RLUse == true )
	{
		rearY = rearY + AutoVision->YPos[cmrRL] ;
		String Log;
		Log.sprintf(L"RL Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrRL]);
		// Shinsw tmp
		if( MeasureData.RRUse == true ) Log.sprintf(L"RR Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrRR]);
		LogEqp->AddLog(Log);
		FDC_DATA.RL_GRP_SEARCH_OFFSET_Y = AutoVision->YPos[cmrRL];
	}
	else if( MeasureData.RRUse == true )
	{
		rearY = rearY + AutoVision->YPos[cmrRR] ;
		String Log;
		Log.sprintf(L"RR Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrRR]);
		LogEqp->AddLog(Log);
		FDC_DATA.RR_GRP_SEARCH_OFFSET_Y = AutoVision->YPos[cmrRR];
	}
}
//---------------------------------------------------------------------------
// JJangse 2018.07.07: Search Fail Skip Function Modify
void _AutoMeasure::SetVisionOffset1()
{
	if( MeasureData.FLUse == true )
	{
		//AutoVision->XPos[cmrFL] = 0.0;
		flGroupX = flGroupX + AutoVision->XPos[cmrFL];
		String Log;
		Log.sprintf(L"FL Group Mark X Vision Offset : %f", AutoVision->XPos[cmrFL]);
		LogEqp->AddLog(Log);
	}
	if( MeasureData.FRUse == true )
	{
		//AutoVision->XPos[cmrFR] = 0.0;
		frGroupX = frGroupX + AutoVision->XPos[cmrFR];
		String Log;
		Log.sprintf(L"FR Group Mark X Vision Offset : %f", AutoVision->XPos[cmrFR]);
		LogEqp->AddLog(Log);
	}
	if( MeasureData.RLUse == true )
	{
		//AutoVision->XPos[cmrRL] = 0.0;
		rlGroupX = rlGroupX + AutoVision->XPos[cmrRL];
		String Log;
		Log.sprintf(L"RL Group Mark X Vision Offset : %f", AutoVision->XPos[cmrRL]);
		LogEqp->AddLog(Log);
	}
	if( MeasureData.RRUse == true )
	{
		//AutoVision->XPos[cmrRR] = 0.0;
		rrGroupX = rrGroupX + AutoVision->XPos[cmrRR];
		String Log;
		Log.sprintf(L"RR Group Mark X Vision Offset : %f", AutoVision->XPos[cmrRR]);
		LogEqp->AddLog(Log);
	}

	if( MeasureData.FLUse == true )
	{
		//AutoVision->YPos[cmrFL] = 0.0;
		frontY = frontY + AutoVision->YPos[cmrFL] ;
		String Log;
		Log.sprintf(L"FL Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrFL]);
		LogEqp->AddLog(Log);
	}
	else if( MeasureData.FRUse == true )
	{
		//AutoVision->YPos[cmrFR] = 0.0;
		frontY = frontY + AutoVision->YPos[cmrFR] ;
		String Log;
		Log.sprintf(L"FR Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrFR]);
		LogEqp->AddLog(Log);
	}

	if( MeasureData.RLUse == true )
	{
		//AutoVision->YPos[cmrRL] = 0.0;
		rearY = rearY + AutoVision->YPos[cmrRL] ;
		String Log;
		Log.sprintf(L"RL Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrRL]);
		LogEqp->AddLog(Log);
	}
	else if( MeasureData.RRUse == true )
	{
		//AutoVision->YPos[cmrRR] = 0.0;
		rearY = rearY + AutoVision->YPos[cmrRR] ;
		String Log;
		Log.sprintf(L"RR Group Mark Y Vision Offset : %f", AutoVision->YPos[cmrRR]);
		LogEqp->AddLog(Log);
	}
}
//---------------------------------------------------------------------------

void _AutoMeasure::m_fnRunDataClear(int nHeadNo)
{
	switch( nHeadNo )
	{
		case 0 : // Front Left
		{
			RunData->RunData["MEA1"]["GROUP"] = "";
			RunData->RunData["MEA1"]["SUBSITE"] = "";
			RunData->RunData["MEA1"]["PANELID"] = "";
			RunData->RunData["MEA1"]["TYPE"]    = "";
			RunData->RunData["MEA1"]["X"] = "";
			RunData->RunData["MEA1"]["Y"] = "";
        }
		break;

		case 1 : // Front Right
		{
			RunData->RunData["MEA2"]["GROUP"] = "";
			RunData->RunData["MEA2"]["SUBSITE"] = "";
			RunData->RunData["MEA2"]["PANELID"] = "";
			RunData->RunData["MEA2"]["TYPE"]    = "";
			RunData->RunData["MEA2"]["X"] = "";
			RunData->RunData["MEA2"]["Y"] = "";
        }
		break;

		case 2 : // Rear Left
		{
			RunData->RunData["MEA3"]["GROUP"] = "";
			RunData->RunData["MEA3"]["SUBSITE"] = "";
			RunData->RunData["MEA3"]["PANELID"] = "";
			RunData->RunData["MEA3"]["TYPE"]    = "";
			RunData->RunData["MEA3"]["X"] = "";
			RunData->RunData["MEA3"]["Y"] = "";
        }
		break;

		case 3 : // Rear Right
		{
			RunData->RunData["MEA4"]["GROUP"] = "";
			RunData->RunData["MEA4"]["SUBSITE"] = "";
			RunData->RunData["MEA4"]["PANELID"] = "";
			RunData->RunData["MEA4"]["TYPE"]    = "";
			RunData->RunData["MEA4"]["X"] = "";
			RunData->RunData["MEA4"]["Y"] = "";
        }
		break;
    }
}

void _fastcall _AutoMeasure::MeasureRun(_JobData *Data)
{
	String Code = "";
	String name = "";

	String EQID        	= "";
	String PanelID     	= "";
	String GroupID	   	= "";
	String GlassID		= "";
	String OperID		= "";
	String Date 	   	= "";
	String Time        	= "";

	String ImgName     	= "";
	String ImgNameLog  	= "";
	String SubName     	= "";
	String ImgFileHead 	= "";
	String ImgFileName 	= "";
	String FilePath		= "";

	String BLIO, strIONo;

	bool blExist = false;
	int TimeOut = 0;
	float flover, frover, rlover, rrover;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("");
			LogEqp->AddLog("[START] Measure ------------");

			JobDataList->Start("MeasureAllOff");
//			JobDataList->Start("IlluminatorOn");
			JobDataList->Start("MachineLampOff");
			//BLAllOff();

			RunData->RunData["RUN"]["EXECUTE"] = "Measure";
			ProcessingCnt = 0;
			SubSitecnt = 1;

			//HEEHO : 20240414 : SKIP GLASS EXIST FOR TEST
			// Kevin add : check glass exist
//			if (AutoStage->CheckGlassExist() == false)
//			{
//				Data->Alarm("2230");
//				LogEqp->AddLog("[CHECK] Glass exist check .. NG");
//				break;
//			}

			if( AutoStage->CheckShutterClose(Code) == false )
			{
				JobDataList->Start("ShutterClose");
			}

			// 180506 fixed by JJangse
			if( PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE" )
			{
				m_bFTPUsed = true;
			}
			else
			{
				m_bFTPUsed = false;
            }
			//------------------------------
			if( AutoRun->MMGCount == 1 )	MeasureStartTime = FormatDateTime("YYYYMMDD-HHNN",Now());
			AutoTester->sMEA_RETY_DATA.Init();
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("ShutterClose") != jbsNone ) break;
			if( JobDataList->GetState("MeasureAllOff") != jbsNone ) break;

			PPID->InitMeasurePoint();
			JobDataList->Variable["RecipeLoad"]["Name"] =  PPID->GetAttribute("DATASECTION|GENERAL|VISION", "Vision recipe", "Value");
			JobDataList->Start("RecipeLoad");

			if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "TRUE" )
			{
				LogEqp->AddLog("[_AutoMeasure][MeasureRun] CONTINUE_MEA=TRUE");
				int MCount = StrToIntDef(RunData->RunData["RUN"]["CURRENT_MCNT"],0);
				LogEqp->AddLog("[_AutoMeasure][MeasureRun] MCount : " + IntToStr(MCount) );

				for(int i = 0; i < MCount; i++)
				{
					if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			        {
						SetNaviTEGStatus(PPID->Recipe["FL"], "RunDone");
						ProcessingCnt++;
					}
					if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
					{
						SetNaviTEGStatus(PPID->Recipe["FR"], "RunDone");
						ProcessingCnt++;
					}
					if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
					{
						SetNaviTEGStatus(PPID->Recipe["RL"], "RunDone");
						ProcessingCnt++;
					}
					if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
					{
						SetNaviTEGStatus(PPID->Recipe["RR"], "RunDone");
						ProcessingCnt++;
					}
					if( PPID->NextMesurePoint() == false )
					{
						RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
						RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(0);
						RunData->RunData["RUN"]["CURRENT_SCNT"] = IntToStr(0);
						RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(0);
						RunData->RunData["RUN"]["CURRENT_DCNT"] = "";

						String ppid = PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "MMG recipe", "Value");
						RunData->RunData["RUN"]["MMG_PPID"] = ppid;
						Data->Seq = FINAL_STEP;
                    }
				}
			}
			else
			{
				LogEqp->AddLog("[_AutoMeasure][MeasureRun] CONTINUE_MEA=FALSE");
				RunData->RunData["RUN"]["CURRENT_DCNT"] = "";
				RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(0);
				RunData->RunData["RUN"]["CURRENT_SCNT"] = IntToStr(0);
				RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(0);
				RunData->Save();
			}

			// shinsw tmp
			if( m_bFTPUsed == true && AutoRun->MMGCount == 1 && RunData->RunData["RUN"]["CONTINUE_MEA"] == "FALSE" )
			{
				MakeImageFile("DIR","",DIR_CHECK.Cmd,DIR_CHECK.Spath,DIR_CHECK.Tpath,DIR_CHECK.TFpath);
				dmFTP2->DirCheckAndRename(DIR_CHECK.Tpath);
            }

			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			if( PPID->CheckExist() == false )
			{
				Data->Seq = 401;
				break;
			}
//jeonjaehoon 20211116 : ????????이게 왜 들어가 있음????
//			for( int i =0; i < MAX_HEAD; i++ )
//			{
//				SUB_OPTION[i].blnit = StrToFloatDef(PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Back light", "Value"),0);
//				SUB_OPTION[i].tstemp= StrToFloatDef(PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Thermo stream temp", "Value"),0);
//			}
			CheckMeasurePoint();
			SaveMCCLog("PROCESSING_","START");
			Data->Seq++;
		break;

		case 3 :
			IonizerControl(ioOn);
			JobDataList->Start("IlluminatorOn");

			GRetryCnt = 0;

			MeasureData.FLUse = false;
			MeasureData.FRUse = false;
			MeasureData.RLUse = false;
			MeasureData.RRUse = false;

			RunData->RunData["MEA1"]["GROUP"] = "";
			RunData->RunData["MEA2"]["GROUP"] = "";
			RunData->RunData["MEA3"]["GROUP"] = "";
			RunData->RunData["MEA4"]["GROUP"] = "";

			RunData->RunData["MEA1"]["PANELID"] = "";
			RunData->RunData["MEA2"]["PANELID"] = "";
			RunData->RunData["MEA3"]["PANELID"] = "";
			RunData->RunData["MEA4"]["PANELID"] = "";

			flGroupX_Defect = 0;
			flGroupY_Defect = 0;
			frGroupX_Defect = 0;
			frGroupY_Defect = 0;
			rlGroupX_Defect = 0;
			rlGroupY_Defect = 0;
			rrGroupX_Defect = 0;
			rrGroupY_Defect = 0;

			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			{
				MeasureData.FLUse = true;
				RunData->RunData["MEA1"]["GROUP"] = PPID->Recipe["FL"];
				RunData->RunData["MEA1"]["PANELID"] = PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["FL"], "PANEL_ID");
				flGroupX_Defect = StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["FL"], "X_Position"),0);
				flGroupY_Defect = StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["FL"], "Y_Position"),0);
			}
			if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
			{
				MeasureData.FRUse = true;
				RunData->RunData["MEA2"]["GROUP"] = PPID->Recipe["FR"];
				RunData->RunData["MEA2"]["PANELID"] = PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["FR"], "PANEL_ID");
				frGroupX_Defect = StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["FR"], "X_Position"),0);
				frGroupY_Defect = StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["FR"], "Y_Position"),0);
			}
			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
			{
				MeasureData.RLUse = true;
				RunData->RunData["MEA3"]["GROUP"] = PPID->Recipe["RL"];
				RunData->RunData["MEA3"]["PANELID"] = PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["RL"], "PANEL_ID");
				rlGroupX_Defect = StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["RL"], "X_Position"),0);
				rlGroupY_Defect = StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["RL"], "Y_Position"),0);
			}
			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
			{
				MeasureData.RRUse = true;
				RunData->RunData["MEA4"]["GROUP"] = PPID->Recipe["RR"];
				RunData->RunData["MEA4"]["PANELID"] = PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["RR"], "PANEL_ID");
				rrGroupX_Defect = StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["RR"], "X_Position"),0);
				rrGroupY_Defect = StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|POSITION", PPID->Recipe["RR"], "Y_Position"),0);
			}

			if( MeasureData.FLUse == false && MeasureData.FRUse == false &&
				MeasureData.RLUse == false && MeasureData.RRUse == false )
			{
				Data->Seq = 401;
				break;
			}

			flGroupX = PPID->FLGroupPosX() ;
			frGroupX = PPID->FRGroupPosX() ;
			rlGroupX = PPID->RLGroupPosX() ;
			rrGroupX = PPID->RRGroupPosX() ;

			flGroupY = PPID->FLGroupPosY() ;
			frGroupY = PPID->FRGroupPosY() ;
			rlGroupY = PPID->RLGroupPosY() ;
			rrGroupY = PPID->RRGroupPosY() ;

			if( AutoLinear->ChkTypeStr(flGroupX) == true )
    		{
				if( flGroupX == "ERROR" )
    			{
					Data->Alarm("6001");
					LogEqp->AddLog("[ERROR] AutoLinear->ChkTypeStr(flGroupX)");
					break;
    			}
    		}
			if( AutoLinear->ChkTypeStr(flGroupY) == true )
			{
    			if( flGroupY == "ERROR" )
    			{
					Data->Alarm("6001");
					LogEqp->AddLog("[ERROR] AutoLinear->ChkTypeStr(flGroupY)");
					break;
    			}
			}
			if( AutoLinear->ChkTypeStr(frGroupX) == true )
    		{
				if( frGroupX == "ERROR" )
				{
					Data->Alarm("6001");
					LogEqp->AddLog("[ERROR] AutoLinear->ChkTypeStr(frGroupX)");
					break;
    			}
    		}
			if( AutoLinear->ChkTypeStr(frGroupY) == true )
			{
				if( frGroupY == "ERROR" )
				{
					Data->Alarm("6001");
					LogEqp->AddLog("[ERROR] AutoLinear->ChkTypeStr(frGroupY)");
					break;
    			}
    		}
			if( AutoLinear->ChkTypeStr(rlGroupX) == true )
			{
				if( rlGroupX == "ERROR" )
				{
					Data->Alarm("6001");
					LogEqp->AddLog("[ERROR] AutoLinear->ChkTypeStr(rlGroupX)");
					break;
				}
			}
			if( AutoLinear->ChkTypeStr(rlGroupY) == true )
			{
				if( rlGroupY == "ERROR" )
				{
					Data->Alarm("6001");
					LogEqp->AddLog("[ERROR] AutoLinear->ChkTypeStr(rlGroupY)");
					break;
				}
			}
			if( AutoLinear->ChkTypeStr(rrGroupX) == true )
    		{
				if( rrGroupX == "ERROR" )
    			{
					Data->Alarm("6001");
					LogEqp->AddLog("[ERROR] AutoLinear->ChkTypeStr(rrGroupX)");
					break;
    			}
			}
			if( AutoLinear->ChkTypeStr(rrGroupY) == true )
			{
    			if( rrGroupY == "ERROR" )
				{
					Data->Alarm("6001");
					LogEqp->AddLog("[ERROR] AutoLinear->ChkTypeStr(rrGroupY)");
					break;
    			}
    		}

			if (MeasureData.FLUse == true)	{	frontY   = flGroupY;	}
			else                            {	frontY   = frGroupY;	}
			if (MeasureData.RLUse == true)	{	rearY    = rlGroupY;	}
			else                            {	rearY    = rrGroupY;	}

    		if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Focus map", "Value") == "True")
    		{
    			LogEqp->AddLog("[CHECK] Focus map enabled.");
    			String tmp = "";
				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
    			{
    				HWEngine->Move["FRONT_LEFT_CAMERA"]  = StrToFloat(PPID->Recipe["FLF"]);
					LogEqp->AddLog("FL focus map : " + PPID->Recipe["FLF"]);
				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
    			{
    				HWEngine->Move["FRONT_RIGHT_CAMERA"] = StrToFloat(PPID->Recipe["FRF"]);
    				LogEqp->AddLog("FR focus map : " + PPID->Recipe["FRF"]);
    			}
    			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
    			{
    				HWEngine->Move["REAR_LEFT_CAMERA"]   = StrToFloat(PPID->Recipe["RLF"]);
    				LogEqp->AddLog("RL focus map : " + PPID->Recipe["RLF"]);
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
    			{
    				HWEngine->Move["REAR_RIGHT_CAMERA"]  = StrToFloat(PPID->Recipe["RRF"]);
					LogEqp->AddLog("RR focus map : " + PPID->Recipe["RRF"]);
    			}
			}

			if( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Group search", "Value") == "True" )
			{
				JobDataList->Variable["MoveLinearAll"]["FL"] = flGroupX;
				JobDataList->Variable["MoveLinearAll"]["FR"] = frGroupX;
				JobDataList->Variable["MoveLinearAll"]["FG"] = frontY;
				JobDataList->Variable["MoveLinearAll"]["RL"] = rlGroupX;
				JobDataList->Variable["MoveLinearAll"]["RR"] = rrGroupX;
				JobDataList->Variable["MoveLinearAll"]["RG"] = rearY;
				JobDataList->Start("MoveLinearAll");

				SaveMCCLog("MEASUREMENT_POINT_MOV_","START");
				SaveMCCLog("FL_MOV_X_","START");
				SaveMCCLog("FR_MOV_X_","START");
				SaveMCCLog("RL_MOV_X_","START");
				SaveMCCLog("RR_MOV_X_","START");
				SaveMCCLog("FG_MOV_Y_","START");
				SaveMCCLog("RG_MOV_Y_","START");
				FLX_Mov_Flag = false;
				FRX_Mov_Flag = false;
				RLX_Mov_Flag = false;
				RRX_Mov_Flag = false;
				FLY_Mov_Flag = false;
				RLY_Mov_Flag = false;
				MovingFlag = false;
    			Data->Seq++;
				break;
			}

			Data->Seq = 9;
		break;

		case 4 :
			if( HWEngine->IsMovingAll() == false && MovingFlag == false)	break;
			MovingFlag = true;
			if( HWEngine->IsMoving["FRONT_LEFT_HEAD"] == false && FLX_Mov_Flag == false )
			{
				FLX_Mov_Flag = true;
				SaveMCCLog("FL_MOV_X_","END");
			}
			if( HWEngine->IsMoving["FRONT_RIGHT_HEAD"] == false && FRX_Mov_Flag == false )
			{
				FRX_Mov_Flag = true;
				SaveMCCLog("FR_MOV_X_","END");
			}
			if( HWEngine->IsMoving["REAR_LEFT_HEAD"] == false && RLX_Mov_Flag == false )
			{
				RLX_Mov_Flag = true;
				SaveMCCLog("RL_MOV_X_","END");
			}
			if( HWEngine->IsMoving["REAR_RIGHT_HEAD"] == false && RRX_Mov_Flag == false )
			{
				RRX_Mov_Flag = true;
				SaveMCCLog("RR_MOV_X_","END");
			}
			if( HWEngine->IsMoving["FRONT_GANTRY"] == false && FLY_Mov_Flag == false )
			{
				FLY_Mov_Flag = true;
				SaveMCCLog("FG_MOV_Y_","END");
			}
			if( HWEngine->IsMoving["REAR_GANTRY"] == false && RLY_Mov_Flag == false )
			{
				RLY_Mov_Flag = true;
				SaveMCCLog("RG_MOV_Y_","END");
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			if( JobDataList->GetState("IlluminatorOn") != jbsNone ) break;
			if( HWEngine->IsMovingAll() == true ) break;
			JobDataList->Stop("FLAutoFocus");
			JobDataList->Stop("FRAutoFocus");
			JobDataList->Stop("RLAutoFocus");
			JobDataList->Stop("RRAutoFocus");
			LogEqp->AddLog("All Head AutoFocus Job Stop");

    		if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Auto focus", "Value") == "True")
			{
    			LogEqp->AddLog("[CHECK] Auto focus enabled.");
				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")	{	JobDataList->Start("FLAutoFocus");	}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")	{	JobDataList->Start("FRAutoFocus");	}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")	{	JobDataList->Start("RLAutoFocus");	}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")	{	JobDataList->Start("RRAutoFocus");	}
			}
			SaveMCCLog("FL_CAM_Z_MOV_","START");
			SaveMCCLog("FR_CAM_Z_MOV_","START");
			SaveMCCLog("RL_CAM_Z_MOV_","START");
			SaveMCCLog("RR_CAM_Z_MOV_","START");

			JobDataList->Stop("FLGroupSearch");
			JobDataList->Stop("FRGroupSearch");
			JobDataList->Stop("RLGroupSearch");
			JobDataList->Stop("RRGroupSearch");
			LogEqp->AddLog("All Head GroupSearch Job Stop");

			Data->Seq++;
		break;

		case 5 :
			if( JobDataList->GetState("FLAutoFocus") != jbsNone ) break;
			if( JobDataList->GetState("FRAutoFocus") != jbsNone ) break;
			if( JobDataList->GetState("RLAutoFocus") != jbsNone ) break;
			if( JobDataList->GetState("RRAutoFocus") != jbsNone ) break;
			if( HWEngine->IsMovingAll() == true ) break;

			// JJangse 2018.07.07: Search Fail Skip Function Modify
			MeasureData.SearchFailSkipContact 	= false;
			MeasureData.FLContact				= false;
			MeasureData.FRContact				= false;
			MeasureData.RLContact				= false;
			MeasureData.RRContact				= false;
			//
			FL_CAM_Z_Flag = false;
			FR_CAM_Z_Flag = false;
			RL_CAM_Z_Flag = false;
			RR_CAM_Z_Flag = false;

			if( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Group search", "Value") == "True" )
			{
    			LogEqp->AddLog("[CHECK]Group search enabled");
				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")	{	JobDataList->Start("FLGroupSearch");	}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")	{	JobDataList->Start("FRGroupSearch");	}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")	{	JobDataList->Start("RLGroupSearch");	}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")	{	JobDataList->Start("RRGroupSearch");	}
				Data->Seq++;
				break;
			}

			Data->Seq = Data->Seq + 4;
		break;

		case 6 :
			// Kevin Modify 2016.03.14 : Program Malfunction Fix after Vision Search Fail
			if( JobDataList->GetState("FLGroupSearch") == jbsNone && FL_CAM_Z_Flag == false )
			{
                FL_CAM_Z_Flag = true;
             	SaveMCCLog("FL_CAM_Z_MOV_","END");
			}
			if( JobDataList->GetState("FRGroupSearch") == jbsNone && FR_CAM_Z_Flag == false )
			{
				FR_CAM_Z_Flag = true;
				SaveMCCLog("FR_CAM_Z_MOV_","END");
			}
			if( JobDataList->GetState("RLGroupSearch") == jbsNone && RL_CAM_Z_Flag == false )
			{
				RL_CAM_Z_Flag = true;
				SaveMCCLog("RL_CAM_Z_MOV_","END");
			}
			if( JobDataList->GetState("RRGroupSearch") == jbsNone && RR_CAM_Z_Flag == false )
			{
				RR_CAM_Z_Flag = true;
             	SaveMCCLog("RR_CAM_Z_MOV_","END");
            }
			if( JobDataList->GetState("FRGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("RLGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("RRGroupSearch") == jbsRun ) break;

			if( JobDataList->GetState("FLGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("FRGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("RLGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("RRGroupSearch") == jbsRun ) break;

			if( JobDataList->GetState("FLGroupSearch") == jbsError ||
				JobDataList->GetState("FRGroupSearch") == jbsError ||
				JobDataList->GetState("RLGroupSearch") == jbsError ||
				JobDataList->GetState("RRGroupSearch") == jbsError )
			{
				EtcData->SetDefaultPath = "DATASECTION|ETC";
				String tmpcnt = EtcData->Value["TEG Retry Count"]["Value"];

				GRetryCnt++;

				// JJangse 2018.07.07: Search Fail Skip Function Modify
			    MeasureData.SearchFailSkipContact 	= false;
				MeasureData.FLContact				= false;
			    MeasureData.FRContact				= false;
			    MeasureData.RLContact				= false;
				MeasureData.RRContact				= false;
				//

				if( GRetryCnt >= StrToIntDef(tmpcnt,0) )
				{
					// Kevin Add : Search fail skip
					if( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Search fail skip", "Value") != "True" )
					{
						LogEqp->AddLog("Group Search Fail Occur - Search fail Skip = No");

						String AlarmCode = "3017";

						if		( JobDataList->GetState("FLGroupSearch") == jbsError )	{	AlarmCode = "3052";		}
						else if	( JobDataList->GetState("FRGroupSearch") == jbsError )	{	AlarmCode = "3054";		}
						else if	( JobDataList->GetState("RLGroupSearch") == jbsError )  {  	AlarmCode = "3055";		}
						else if	( JobDataList->GetState("RRGroupSearch") == jbsError )	{  	AlarmCode = "3057";	    }

						Data->Alarm(AlarmCode);
						break;
					}
					else	// JJangse 2018.07.07: Search Fail Skip Function Modify
					{
						LogEqp->AddLog("Group Search Fail Occur - Search fail Skip X");
						GRetryCnt = 0;
						SetVisionOffset1();
						YMotorMove();

						if( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Search fail skip Contact Use", "Value") != "True" )
						{
							MeasureData.SearchFailSkipContact = true;
							LogEqp->AddLog("Search fail skip Contact Use X - MeasureData.SearchFailSkipContact = true");
						}
						else
						{
							MeasureData.SearchFailSkipContact = false;
							LogEqp->AddLog("Search fail skip Contact Use O - MeasureData.SearchFailSkipContact = false");

							if( JobDataList->GetState("FLGroupSearch") != jbsError )
							{
								MeasureData.FLContact = false;
								LogEqp->AddLog("FLGroupSearch!=Error : MeasureData.FLContact = true");
							}
							else if(JobDataList->GetState("FLGroupSearch") == jbsError )
							{
								MeasureData.FLContact = true;
							}

							if( JobDataList->GetState("FRGroupSearch") != jbsError )
							{
								MeasureData.FRContact = false;
								LogEqp->AddLog("FRGroupSearch!=Error : MeasureData.FRContact = true");
							}
							else if(JobDataList->GetState("FRGroupSearch") == jbsError )
							{
								MeasureData.FRContact = true;
							}

							if( JobDataList->GetState("RLGroupSearch") != jbsError )
							{
								MeasureData.RLContact = false;
								LogEqp->AddLog("RLGroupSearch!=Error : MeasureData.RLContact = true");
							}
							else if(JobDataList->GetState("RLGroupSearch") == jbsError )
							{
								MeasureData.RLContact = true;
							}

							if( JobDataList->GetState("RRGroupSearch") != jbsError )
							{
								MeasureData.RRContact = false;
								LogEqp->AddLog("RRGroupSearch!=Error : MeasureData.RRContact = true");
							}
							else if(JobDataList->GetState("RRGroupSearch") == jbsError )
							{
								MeasureData.RRContact = true;
                            }
						}

						Data->Seq++;
						break;
                    }
				}
				else
				{
					Data->Seq = 4;
					break;
				}
			}

			GRetryCnt = 0;
			SetVisionOffset();
			YMotorMove();

			Data->Seq++;
		break;

		case 7 :
			if( HWEngine->IsMovingAll() == true ) break;
			// james 2018.07.10 Group Mark Image Save
			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True" &&
				PosData->Value["ETC"]["IMG_SAVE_G"]["Value"] == "TRUE" )
			{
				LogEqp->AddLog("[CHECK] Image save enabled");

				FL_IMAGE.Init();
				FR_IMAGE.Init();
				RL_IMAGE.Init();
				RR_IMAGE.Init();

				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
				{
					MakeImageFile("FL","G",FL_IMAGE.Cmd,FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					LogEqp->AddLog("FLGPImageFilePath : " + FL_IMAGE.Spath + ", FLGPImageFileName : " + FL_IMAGE.TFpath );

					JobDataList->Variable["FLSaveImage"]["IMGNAME"] = FL_IMAGE.Cmd;
					JobDataList->Start("FLSaveImage");
					LogEqp->AddLog("[CMD] FL Group mark image save");

				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
				{
					MakeImageFile("FR","G",FR_IMAGE.Cmd,FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					LogEqp->AddLog("FRGPImageFilePath : " + FR_IMAGE.Spath + ", FRGPImageFileName : " + FR_IMAGE.TFpath );

					JobDataList->Variable["FRSaveImage"]["IMGNAME"] = FR_IMAGE.Cmd;
					JobDataList->Start("FRSaveImage");
					LogEqp->AddLog("[CMD] FR Group mark image save");
					//
				}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
				{
					MakeImageFile("RL","G",RL_IMAGE.Cmd,RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					LogEqp->AddLog("RLGPImageFilePath : " + RL_IMAGE.Spath + ", RLGPImageFileName : " + RL_IMAGE.TFpath );

					JobDataList->Variable["RLSaveImage"]["IMGNAME"] = RL_IMAGE.Cmd;
					JobDataList->Start("RLSaveImage");
					LogEqp->AddLog("[CMD] RL Group mark image save");
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
				{
					MakeImageFile("RR","G",RR_IMAGE.Cmd,RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
					LogEqp->AddLog("RRGPImageFilePath : " + RR_IMAGE.Spath + ", RRGPImageFileName : " + RR_IMAGE.TFpath );

					JobDataList->Variable["RRSaveImage"]["IMGNAME"] = RR_IMAGE.Cmd;
					JobDataList->Start("RRSaveImage");
					LogEqp->AddLog("[CMD] RR Group mark image save");
				}
			}

			SaveMCCLog("MEASUREMENT_POINT_MOV_","END");
			Data->Seq++;
		break;

		case 8 :
			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True")
			{
				if ( JobDataList->GetState("FLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("FRSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RRSaveImage") == jbsRun ) break;

				if( m_bFTPUsed == true )
				{
					if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
				}
			}

			Data->Seq++;
		break;

		case 9 :
			if( AutoTester->sMEA_RETY_DATA.MeaRetryFlag == false ) PPID->InitSubSitePoint(PPID->Recipe["SUBSITE"]) ;
			m_bContactLog = true;

			//PAUSE & RESUME
			if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "TRUE" )
			{
				LogEqp->AddLog("[_AutoMeasure][MeasureRun] CONTINUE_MEA=TRUE");
				int SCount = StrToIntDef(RunData->RunData["RUN"]["CURRENT_SCNT"],0);
				LogEqp->AddLog("[_AutoMeasure][MeasureRun] SCount : " + IntToStr(SCount) );

				for(int i = 0; i < SCount; i++)
				{
					PPID->NextSubSite();
				}
				RunData->Save();
			}
			Data->Seq++;
		break;

		case 10 :
			RunData->RunData["MEA1"]["SUBSITE"] = "";
    		RunData->RunData["MEA2"]["SUBSITE"] = "";
    		RunData->RunData["MEA3"]["SUBSITE"] = "";
			RunData->RunData["MEA4"]["SUBSITE"] = "";
			RunData->RunData["MEA1"]["TYPE"]    = "";
			RunData->RunData["MEA2"]["TYPE"]    = "";
			RunData->RunData["MEA3"]["TYPE"]    = "";
			RunData->RunData["MEA4"]["TYPE"]    = "";
			RunData->RunData["MEA1"]["X"] = "";
			RunData->RunData["MEA1"]["Y"] = "";
			RunData->RunData["MEA2"]["X"] = "";
			RunData->RunData["MEA2"]["Y"] = "";
			RunData->RunData["MEA3"]["X"] = "";
			RunData->RunData["MEA3"]["Y"] = "";
			RunData->RunData["MEA4"]["X"] = "";
			RunData->RunData["MEA4"]["Y"] = "";
			RunData->RunData["MEA1"]["SUBSITEFILENAME"]    = "";
			RunData->RunData["MEA2"]["SUBSITEFILENAME"]    = "";
			RunData->RunData["MEA3"]["SUBSITEFILENAME"]    = "";
			RunData->RunData["MEA4"]["SUBSITEFILENAME"]    = "";

			if (UpperCase(PPID->SubSite["CHECK"]) 	== "TRUE" ||
				UpperCase(PPID->SubSite["BL"]) 		== "TRUE" ||
				UpperCase(PPID->SubSite["TEMP"]) 	== "TRUE" ||
				UpperCase(PPID->SubSite["TL"]) 		== "TRUE" ||
				UpperCase(PPID->SubSite["MULTI"]) 	== "TRUE" )
			{
				String tmpSubSiteName = PPID->SubSite["Name"];
				String tmpSubSiteType = PPID->SubSite["MEA_TYPE"];
				String tmpSubSiteFileName = PPID->Recipe["SUBSITE"];

				if (MeasureData.FLUse == true)
				{
					RunData->RunData["MEA1"]["SUBSITE"] = tmpSubSiteName  ;
					RunData->RunData["MEA1"]["TYPE"]    = tmpSubSiteType;
					RunData->RunData["MEA1"]["SUBSITEFILENAME"] = tmpSubSiteFileName;
				}
				if (MeasureData.FRUse == true)
				{
					RunData->RunData["MEA2"]["SUBSITE"] = tmpSubSiteName  ;
					RunData->RunData["MEA2"]["TYPE"]    = tmpSubSiteType;
					RunData->RunData["MEA2"]["SUBSITEFILENAME"] = tmpSubSiteFileName;
				}
				if (MeasureData.RLUse == true)
				{
					RunData->RunData["MEA3"]["SUBSITE"] = tmpSubSiteName  ;
					RunData->RunData["MEA3"]["TYPE"]    = tmpSubSiteType;
					RunData->RunData["MEA3"]["SUBSITEFILENAME"] = tmpSubSiteFileName;
				}
				if (MeasureData.RRUse == true)
				{
					RunData->RunData["MEA4"]["SUBSITE"] = tmpSubSiteName  ;
					RunData->RunData["MEA4"]["TYPE"]    = tmpSubSiteType;
					RunData->RunData["MEA4"]["SUBSITEFILENAME"] = tmpSubSiteFileName;
				}

				AutoTester->subsiteType = UpperCase(PPID->Recipe["SUBSITE"]);
				LogEqp->AddLog("SubSite Name : [ " + tmpSubSiteName + " ]");
    		}
			else
			{
				Data->Seq = 400;
    			break;
    		}

			JobDataList->Start("IlluminatorOn");
//    		JobDataList->Start("FFUOn");
    		IonizerControl(ioOn);
    		JobDataList->Start("MachineLampOff");

			SubSiteX = PPID->SubSite["X_Pos"];
			SubSiteY = PPID->SubSite["Y_Pos"];

			flSubSiteX = flGroupX;
			flSubSiteY = frontY;

			frSubSiteX = frGroupX;
			flSubSiteY = frontY;

			rlSubSiteX = rlGroupX;
			rlSubSiteY = rearY;

			rrSubSiteX = rrGroupX;
			rlSubSiteY = rearY;

			SetGlassOriginPos( 0 , 0,"MEA1", "" );
			SetGlassOriginPos( 0 , 0,"MEA2", "" );
			SetGlassOriginPos( 0 , 0,"MEA3", "" );
			SetGlassOriginPos( 0 , 0,"MEA4", "" );

			AutoTester->sMEA_DATA.Init();

			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			{
				flSubSiteX = flGroupX + SubSiteX ;
				flSubSiteY = frontY + SubSiteY ;

				if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
				{
					if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
					{
						LogEqp->AddLog("[PROBE_CORR] FL_BEFORE_X   = " + FormatFloat("0.0",(float)flSubSiteX));
						if( PinBlobMng->OnlyLog == false ) flSubSiteX += PinBlobMng->FL_OFFSET.X;
						LogEqp->AddLog("[PROBE_CORR] FL_AFTER_X    = " + FormatFloat("0.0",(float)flSubSiteX));
						LogEqp->AddLog("[PROBE_CORR] FL_OFFSET_X   = " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.X));
					}
				}

				SetGlassOriginPos( PPID->Recipe["FLX"] , PPID->Recipe["FLY"],"MEA1", PPID->Recipe["FL"] );

				double tmpx = flGroupX_Defect + SubSiteX;
				double tmpy = flGroupY_Defect + SubSiteY;

				int angle = StrToIntDef(PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Stage angle", "Value"),0);

				ConvertDefectPos(tmpx, tmpy,angle);

				float def_posx=StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|GLASS_COORDINATE", PPID->Recipe["FL"], "X_Position"),0);
				float def_posy=StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|GLASS_COORDINATE", PPID->Recipe["FL"], "Y_Position"),0);

				AutoTester->sMEA_DATA.Item 			= RunData->RunData["MEA1"]["TYPE"];
				AutoTester->sMEA_DATA.FL_Use 		= "1";
				AutoTester->sMEA_DATA.FL_SubSite 	= RunData->RunData["MEA1"]["SUBSITE"];
				AutoTester->sMEA_DATA.FL_GroupName 	= RunData->RunData["MEA1"]["GROUP"];
				AutoTester->sMEA_DATA.FL_OrgPosX 	= FormatFloat("0.0",tmpx);
				AutoTester->sMEA_DATA.FL_OrgPosY 	= FormatFloat("0.0",tmpy);
				AutoTester->sMEA_DATA.FL_DefPosX 	= FormatFloat("0.0",def_posx);
				AutoTester->sMEA_DATA.FL_DefPosY 	= FormatFloat("0.0",def_posy);
			}

			if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
    		{
    			frSubSiteX = frGroupX + SubSiteX ;
				flSubSiteY = frontY + SubSiteY ;

				if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
				{
					if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
					{
						LogEqp->AddLog("[PROBE_CORR] FR_BEFORE_X    = " + FormatFloat("0.0",(float)frSubSiteX));
						if( PinBlobMng->OnlyLog == false ) frSubSiteX += PinBlobMng->FR_OFFSET.X;
						LogEqp->AddLog("[PROBE_CORR] FR_AFTER_X    = " + FormatFloat("0.0",(float)frSubSiteX));
						LogEqp->AddLog("[PROBE_CORR] FR_OFFSET_X = " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.X));
					}
				}

				SetGlassOriginPos( PPID->Recipe["FRX"] , PPID->Recipe["FRY"],"MEA2", PPID->Recipe["FR"] );

				double tmpx = frGroupX_Defect + SubSiteX;
				double tmpy = frGroupY_Defect + SubSiteY;

				int angle = StrToIntDef(PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Stage angle", "Value"),0);

				ConvertDefectPos(tmpx, tmpy, angle);

				float def_posx=StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|GLASS_COORDINATE", PPID->Recipe["FR"], "X_Position"),0);
				float def_posy=StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|GLASS_COORDINATE", PPID->Recipe["FR"], "Y_Position"),0);

				AutoTester->sMEA_DATA.Item 			= RunData->RunData["MEA2"]["TYPE"] ;
				AutoTester->sMEA_DATA.FR_Use 		= "1";
				AutoTester->sMEA_DATA.FR_SubSite 	= RunData->RunData["MEA2"]["SUBSITE"];
				AutoTester->sMEA_DATA.FR_GroupName 	= RunData->RunData["MEA2"]["GROUP"];
				AutoTester->sMEA_DATA.FR_OrgPosX 	= FormatFloat("0.0",tmpx);
				AutoTester->sMEA_DATA.FR_OrgPosY 	= FormatFloat("0.0",tmpy);
				AutoTester->sMEA_DATA.FR_DefPosX 	= FormatFloat("0.0",def_posx);
				AutoTester->sMEA_DATA.FR_DefPosY 	= FormatFloat("0.0",def_posy);
			}

			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
			{
				rlSubSiteX = rlGroupX + SubSiteX ;
				rlSubSiteY = rearY + SubSiteY ;

				if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
				{
					if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
					{
						LogEqp->AddLog("[PROBE_CORR] RL_BEFORE_X    = " + FormatFloat("0.0",(float)rlSubSiteX));
						if( PinBlobMng->OnlyLog == false ) rlSubSiteX += PinBlobMng->RL_OFFSET.X;
						LogEqp->AddLog("[PROBE_CORR] RL_AFTER_X    = " + FormatFloat("0.0",(float)rlSubSiteX));
						LogEqp->AddLog("[PROBE_CORR] RL_OFFSET_X = " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.X));

					}
				}

				SetGlassOriginPos( PPID->Recipe["RLX"] , PPID->Recipe["RLY"],"MEA3", PPID->Recipe["RL"] );

				double tmpx = rlGroupX_Defect + SubSiteX;
				double tmpy = rlGroupY_Defect + SubSiteY;

				int angle = StrToIntDef(PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Stage angle", "Value"),0);

				ConvertDefectPos(tmpx, tmpy, angle);

				float def_posx=StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|GLASS_COORDINATE", PPID->Recipe["RL"], "X_Position"),0);
				float def_posy=StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|GLASS_COORDINATE", PPID->Recipe["RL"], "Y_Position"),0);

				AutoTester->sMEA_DATA.Item 			= RunData->RunData["MEA3"]["TYPE"] ;
				AutoTester->sMEA_DATA.RL_Use 		= "1";
				AutoTester->sMEA_DATA.RL_SubSite 	= RunData->RunData["MEA3"]["SUBSITE"];
				AutoTester->sMEA_DATA.RL_GroupName 	= RunData->RunData["MEA3"]["GROUP"];
				AutoTester->sMEA_DATA.RL_OrgPosX 	= FormatFloat("0.0",tmpx);
				AutoTester->sMEA_DATA.RL_OrgPosY 	= FormatFloat("0.0",tmpy);
				AutoTester->sMEA_DATA.RL_DefPosX 	= FormatFloat("0.0",def_posx);
				AutoTester->sMEA_DATA.RL_DefPosY 	= FormatFloat("0.0",def_posy);
			}

			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
			{
				rrSubSiteX = rrGroupX + SubSiteX ;
				rlSubSiteY = rearY + SubSiteY ;

				if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
				{
					if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
					{
						LogEqp->AddLog("[PROBE_CORR] RR_BEFORE_X    = " + FormatFloat("0.0",(float)rrSubSiteX));
						if( PinBlobMng->OnlyLog == false ) rrSubSiteX += PinBlobMng->RR_OFFSET.X;
						LogEqp->AddLog("[PROBE_CORR] RR_AFTER_X    = " + FormatFloat("0.0",(float)rrSubSiteX));
						LogEqp->AddLog("[PROBE_CORR] RR_OFFSET_X = " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.X));
					}
				}

				SetGlassOriginPos( PPID->Recipe["RRX"] , PPID->Recipe["RRY"] ,"MEA4", PPID->Recipe["RR"] );

				double tmpx = rrGroupX_Defect + SubSiteX;
				double tmpy = rrGroupY_Defect + SubSiteY;

				int angle = StrToIntDef(PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Stage angle", "Value"),0);

				ConvertDefectPos(tmpx, tmpy, angle);

				float def_posx=StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|GLASS_COORDINATE", PPID->Recipe["RR"], "X_Position"),0);
				float def_posy=StrToFloatDef(PPID->GetAttribute("DATASECTION|GROUP|GLASS_COORDINATE", PPID->Recipe["RR"], "Y_Position"),0);

				AutoTester->sMEA_DATA.Item 			= RunData->RunData["MEA4"]["TYPE"] ;
				AutoTester->sMEA_DATA.RR_Use 		= "1";
				AutoTester->sMEA_DATA.RR_SubSite 	= RunData->RunData["MEA4"]["SUBSITE"];
				AutoTester->sMEA_DATA.RR_GroupName 	= RunData->RunData["MEA4"]["GROUP"];
				AutoTester->sMEA_DATA.RR_OrgPosX 	= FormatFloat("0.0",tmpx);
				AutoTester->sMEA_DATA.RR_OrgPosY 	= FormatFloat("0.0",tmpy);
				AutoTester->sMEA_DATA.RR_DefPosX 	= FormatFloat("0.0",def_posx);
				AutoTester->sMEA_DATA.RR_DefPosY 	= FormatFloat("0.0",def_posy);
			}

			if( AutoRun->MMGCount == 1 )  AutoTester->sMEA_DATA.MMG_USE = "M1";
			else                          AutoTester->sMEA_DATA.MMG_USE = "M2";

            SaveMCCLog("SUB_PROCESSING_","START");
			if( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Group search", "Value") == "False" )
    		{
				JobDataList->Variable["MoveLinearAll"]["FL"] = flSubSiteX;
				JobDataList->Variable["MoveLinearAll"]["FR"] = frSubSiteX;
				JobDataList->Variable["MoveLinearAll"]["FG"] = flSubSiteY;
				JobDataList->Variable["MoveLinearAll"]["RL"] = rlSubSiteX;
				JobDataList->Variable["MoveLinearAll"]["RR"] = rrSubSiteX;
				JobDataList->Variable["MoveLinearAll"]["RG"] = rlSubSiteY;
    			JobDataList->Start("MoveLinearAll");

				YMotorMove();
    		}
			else
    		{
				JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = flSubSiteX;
				JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = frSubSiteX;
				JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = flSubSiteY;
				JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = rlSubSiteX;
				JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = rrSubSiteX;
				JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = rlSubSiteY;
				JobDataList->Start("MoveLinearAllSubSite");
			}
			SaveMCCLog("SUB_FL_MOV_X_","START");
			SaveMCCLog("SUB_FR_MOV_X_","START");
			SaveMCCLog("SUB_RL_MOV_X_","START");
			SaveMCCLog("SUB_RR_MOV_X_","START");
			SaveMCCLog("SUB_FG_MOV_Y_","START");
			SaveMCCLog("SUB_RG_MOV_Y_","START");

			FLX_Mov_Flag = false;
			FRX_Mov_Flag = false;
			RLX_Mov_Flag = false;
			RRX_Mov_Flag = false;
			FLY_Mov_Flag = false;
			RLY_Mov_Flag = false;
            MovingFlag = false;
			Data->Seq++;
		break;

		case 11 :
			if( HWEngine->IsMovingAll() == false && MovingFlag == false)	break;
			MovingFlag = true;
            if( HWEngine->IsMoving["FRONT_LEFT_HEAD"] == false && FLX_Mov_Flag == false )
			{
				FLX_Mov_Flag = true;
				SaveMCCLog("SUB_FL_MOV_X_","END");
			}
			if( HWEngine->IsMoving["FRONT_RIGHT_HEAD"] == false && FRX_Mov_Flag == false )
			{
				FRX_Mov_Flag = true;
				SaveMCCLog("SUB_FR_MOV_X_","END");
			}
			if( HWEngine->IsMoving["REAR_LEFT_HEAD"] == false && RLX_Mov_Flag == false )
			{
				RLX_Mov_Flag = true;
				SaveMCCLog("SUB_RL_MOV_X_","END");
			}
			if( HWEngine->IsMoving["REAR_RIGHT_HEAD"] == false && RRX_Mov_Flag == false )
			{
				RRX_Mov_Flag = true;
				SaveMCCLog("SUB_RR_MOV_X_","END");
			}
			if( HWEngine->IsMoving["FRONT_GANTRY"] == false && FLY_Mov_Flag == false )
			{
				FLY_Mov_Flag = true;
				SaveMCCLog("SUB_FG_MOV_Y_","END");
			}
			if( HWEngine->IsMoving["REAR_GANTRY"] == false && RLY_Mov_Flag == false )
			{
				RLY_Mov_Flag = true;
				SaveMCCLog("SUB_RG_MOV_Y_","END");
            }
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			if ( JobDataList->GetState("MoveLinearAllSubSite") != jbsNone ) break;


			if( HWEngine->IsMovingAll() == true ) break;

			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Pad search", "Value") == "True")
    		{
    			LogEqp->AddLog("[CHECK] PAD search enabled");
    			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
					JobDataList->Start("FLPadSearch");

				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
					JobDataList->Start("FRPadSearch");

    			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
					JobDataList->Start("RLPadSearch");

				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
    				JobDataList->Start("RRPadSearch");
    			Data->Seq++;
    		}
			else
    		{
				Data->Seq = 600;
    		}
		break;

		case 12 :
			if( JobDataList->GetState("FLPadSearch") != jbsNone ) break;
			if( JobDataList->GetState("FRPadSearch") != jbsNone ) break;
			if( JobDataList->GetState("RLPadSearch") != jbsNone ) break;
			if( JobDataList->GetState("RRPadSearch") != jbsNone ) break;

			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
    		{
				flSubSiteX += AutoVision->XPos[cmrFL];
			}

    		if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
    		{
				frSubSiteX += AutoVision->XPos[cmrFR];
    		}

    		if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
    		{
				rlSubSiteX += AutoVision->XPos[cmrRL];
			}

			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
    		{
				rrSubSiteX += AutoVision->XPos[cmrRR];
			}

			JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = flSubSiteX;
			JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = frSubSiteX;
			JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = flSubSiteY;
			JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = rlSubSiteX;
			JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = rrSubSiteX;
    		JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = rlSubSiteY;
    		JobDataList->Start("MoveLinearAllSubSite");

			Data->Seq++;
		break;

		case 13 :
			if( JobDataList->GetState("MoveLinearAllSubSite") != jbsNone ) break;
//			Data->Seq = 600;
			Data->Seq = 500;
		break;

		case 500 :
			if ( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True"
			  && PosData->Value["ETC"]["IMG_SAVE_P"]["Value"] == "TRUE" )
			{
				LogEqp->AddLog("[CHECK] Before Contact Image save enabled");

				FL_IMAGE.Init();
				FR_IMAGE.Init();
				RL_IMAGE.Init();
				RR_IMAGE.Init();

				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
				{
					MakeImageFile("FL","P",FL_IMAGE.Cmd,FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					LogEqp->AddLog("FLGPImageFilePath : " + FL_IMAGE.Spath + ", FLGPImageFileName : " + FL_IMAGE.TFpath );

					JobDataList->Variable["FLSaveImage"]["IMGNAME"] = FL_IMAGE.Cmd;
					JobDataList->Start("FLSaveImage");
					LogEqp->AddLog("[CMD] FL Before Contact image save");

				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
				{
					MakeImageFile("FR","P",FR_IMAGE.Cmd,FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					LogEqp->AddLog("FRGPImageFilePath : " + FR_IMAGE.Spath + ", FRGPImageFileName : " + FR_IMAGE.TFpath );

					JobDataList->Variable["FRSaveImage"]["IMGNAME"] = FR_IMAGE.Cmd;
					JobDataList->Start("FRSaveImage");
					LogEqp->AddLog("[CMD] FR Before Contact image save");
					//
				}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
				{
					MakeImageFile("RL","P",RL_IMAGE.Cmd,RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					LogEqp->AddLog("RLGPImageFilePath : " + RL_IMAGE.Spath + ", RLGPImageFileName : " + RL_IMAGE.TFpath );

					JobDataList->Variable["RLSaveImage"]["IMGNAME"] = RL_IMAGE.Cmd;
					JobDataList->Start("RLSaveImage");
					LogEqp->AddLog("[CMD] RL Before Contact image save");
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
				{
					MakeImageFile("RR","P",RR_IMAGE.Cmd,RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
					LogEqp->AddLog("RRGPImageFilePath : " + RR_IMAGE.Spath + ", RRGPImageFileName : " + RR_IMAGE.TFpath );

					JobDataList->Variable["RRSaveImage"]["IMGNAME"] = RR_IMAGE.Cmd;
					JobDataList->Start("RRSaveImage");
					LogEqp->AddLog("[CMD] RR Before Contact image save");
				}
			}
			Data->Seq++;
		break;

		case 501 :
			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True")
			{
				if ( JobDataList->GetState("FLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("FRSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RRSaveImage") == jbsRun ) break;

				if( m_bFTPUsed == true )
				{
					if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
				}
			}
			Data->Seq = 600;
		break;

		case 600 :
			// james 2018.07.10 Group Mark Image Save
			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True" &&
				PosData->Value["ETC"]["IMG_SAVE_B"]["Value"] == "TRUE" )
			{
				LogEqp->AddLog("[CHECK] Image save enabled");

				FL_IMAGE.Init();
				FR_IMAGE.Init();
				RL_IMAGE.Init();
				RR_IMAGE.Init();

				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
				{
					MakeImageFile("FL","B",FL_IMAGE.Cmd,FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					LogEqp->AddLog("FLGPImageFilePath : " + FL_IMAGE.Spath + ", FLGPImageFileName : " + FL_IMAGE.TFpath );

					JobDataList->Variable["FLSaveImage"]["IMGNAME"] = FL_IMAGE.Cmd;
					JobDataList->Start("FLSaveImage");
					LogEqp->AddLog("[CMD] FL Group mark image save");

				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
				{
					MakeImageFile("FR","B",FR_IMAGE.Cmd,FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					LogEqp->AddLog("FRGPImageFilePath : " + FR_IMAGE.Spath + ", FRGPImageFileName : " + FR_IMAGE.TFpath );

					JobDataList->Variable["FRSaveImage"]["IMGNAME"] = FR_IMAGE.Cmd;
					JobDataList->Start("FRSaveImage");
					LogEqp->AddLog("[CMD] FR Group mark image save");
					//
				}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
				{
					MakeImageFile("RL","B",RL_IMAGE.Cmd,RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					LogEqp->AddLog("RLGPImageFilePath : " + RL_IMAGE.Spath + ", RLGPImageFileName : " + RL_IMAGE.TFpath );

					JobDataList->Variable["RLSaveImage"]["IMGNAME"] = RL_IMAGE.Cmd;
					JobDataList->Start("RLSaveImage");
					LogEqp->AddLog("[CMD] RL Group mark image save");
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
				{
					MakeImageFile("RR","B",RR_IMAGE.Cmd,RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
					LogEqp->AddLog("RRGPImageFilePath : " + RR_IMAGE.Spath + ", RRGPImageFileName : " + RR_IMAGE.TFpath );

					JobDataList->Variable["RRSaveImage"]["IMGNAME"] = RR_IMAGE.Cmd;
					JobDataList->Start("RRSaveImage");
					LogEqp->AddLog("[CMD] RR Group mark image save");
				}
			}
			Data->Seq++;
		break;

		case 601 :
			if ( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True"
			  && PosData->Value["ETC"]["BLOB_USE"]["Value"] == "TRUE" )
			{
				if ( JobDataList->GetState("FLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("FRSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RRSaveImage") == jbsRun ) break;

				if( m_bFTPUsed == true )
				{
					if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
				}
			}
			Data->Seq++;
		break;

		case 602 :
		{
			//HEEHO : 20211102 :
			int Blob_ContactCount = StrToIntDef((PosData->Value["ETC"]["BLOB_CONTACT_COUNT"]["Value"]),0);

			if( PinBlobMng->ContactCount_Now >= Blob_ContactCount )
			{
				PinBlobMng->BlobRun = true;
			}
			else
			{
				PinBlobMng->BlobRun = false;
			}

			if( PosData->Value["ETC"]["BLOB_USE"]["Value"] == "TRUE" && PinBlobMng->BlobRun  == true )
			{
				LogEqp->AddLog("[CHECK] Blob Image Source save enabled");

				FLPinPos = HWEngine->ReadLP["FRONT_LEFT_PUSHPULL"];
				FRPinPos = HWEngine->ReadLP["FRONT_RIGHT_PUSHPULL"];
				RLPinPos = HWEngine->ReadLP["REAR_LEFT_PUSHPULL"];
				RRPinPos = HWEngine->ReadLP["REAR_RIGHT_PUSHPULL"];

				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
				{
					JobDataList->Start("FLTipMotorAvoid");
					LogEqp->AddLog("[CMD] FLTipMotorAvoid");
				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
				{
					JobDataList->Start("FRTipMotorAvoid");
					LogEqp->AddLog("[CMD] FRTipMotorAvoid");
				}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
				{
					JobDataList->Start("RLTipMotorAvoid");
					LogEqp->AddLog("[CMD] RLTipMotorAvoid");
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
				{
					JobDataList->Start("RRTipMotorAvoid");
					LogEqp->AddLog("[CMD] RRTipMotorAvoid");
				}

				Data->Seq++;
			}
			else
			{
                Data->Seq = 14;
            }
		}
		break;

		case 603 :
			if ( JobDataList->GetState("FLTipMotorAvoid") == jbsRun ) break;
			if ( JobDataList->GetState("FRTipMotorAvoid") == jbsRun ) break;
			if ( JobDataList->GetState("RLTipMotorAvoid") == jbsRun ) break;
			if ( JobDataList->GetState("RRTipMotorAvoid") == jbsRun ) break;

			Data->Seq++;
		break;

		case 604 :
		{
			LogEqp->AddLog("[CHECK] Blob Image Source save enabled");

			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			{
				JobDataList->Variable["FLSaveImageB"]["TYPE"] = "S";
				JobDataList->Start("FLSaveImageB");
				LogEqp->AddLog("[CMD] FL Blob image Source save");
			}
			if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
			{
				JobDataList->Variable["FRSaveImageB"]["TYPE"] = "S";
				JobDataList->Start("FRSaveImageB");
				LogEqp->AddLog("[CMD] FR Blob image Source save");
			}
			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
			{
				JobDataList->Variable["RLSaveImageB"]["TYPE"] = "S";
				JobDataList->Start("RLSaveImageB");
				LogEqp->AddLog("[CMD] RL Blob image Source save");
			}
			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
			{
				JobDataList->Variable["RRSaveImageB"]["TYPE"] = "S";
				JobDataList->Start("RRSaveImageB");
				LogEqp->AddLog("[CMD] RR Blob image Source save");
			}
			Data->Seq++;
		}
		break;

		case 605 :
			if ( JobDataList->GetState("FLSaveImageB") == jbsRun ) break;
			if ( JobDataList->GetState("FRSaveImageB") == jbsRun ) break;
			if ( JobDataList->GetState("RLSaveImageB") == jbsRun ) break;
			if ( JobDataList->GetState("RRSaveImageB") == jbsRun ) break;
			Data->SetTimeOut(500);
			Data->Seq++;
		break;

		case 606 :
			if(Data->CheckTimeOut() == false ) break;

//			YMotorMove();
			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			{
				if( HWEngine->EdgeGet("FRONT_LEFT_PROBER" , 3) == true )
				{
					Data->Alarm("2060");
					break;
				}

				if (HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true) break;

				HWEngine->Move["FRONT_LEFT_PUSHPULL"] = FLPinPos;

				LogEqp->AddLog("[CMD] FLTipMotorDefault");
			}
			if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
			{
				if( HWEngine->EdgeGet("FRONT_RIGHT_PROBER" , 3) == true )
				{
					Data->Alarm("2062");
					break;
				}

				if (HWEngine->IsMoving["FRONT_RIGHT_PUSHPULL"] == true) break;

				HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = FRPinPos;
				LogEqp->AddLog("[CMD] FRTipMotorDefault");
			}
			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
			{
				if( HWEngine->EdgeGet("REAR_LEFT_PROBER" , 3) == true )
				{
					Data->Alarm("2063");
					break;
				}

				if (HWEngine->IsMoving["REAR_LEFT_PUSHPULL"] == true) break;

				HWEngine->Move["REAR_LEFT_PUSHPULL"] = RLPinPos;
				LogEqp->AddLog("[CMD] RLTipMotorDefault");
			}
			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
			{
				if( HWEngine->EdgeGet("REAR_RIGHT_PROBER" , 3) == true )
				{
					Data->Alarm("2065");
					break;
				}

				if (HWEngine->IsMoving["REAR_RIGHT_PUSHPULL"] == true) break;

				HWEngine->Move["REAR_RIGHT_PUSHPULL"] = RRPinPos;
				LogEqp->AddLog("[CMD] RRTipMotorDefault");
			}
			Data->Seq++;
		break;

		case 607 :
			if( HWEngine->IsMovingAll() == true ) break;

//			if ( JobDataList->GetState("FLTipMotorDefault") == jbsRun ) break;
//			if ( JobDataList->GetState("FRTipMotorDefault") == jbsRun ) break;
//			if ( JobDataList->GetState("RLTipMotorDefault") == jbsRun ) break;
//			if ( JobDataList->GetState("RRTipMotorDefault") == jbsRun ) break;
			Data->Seq = 14;
		break;

		case 14 :

			if( HWCommon->CIMGlassSimulation == false )
			{
			    if (RunData->RunData["RUN"]["MODE"] == "AUTO" )
				{
					if( HWCommon->VisionPass == true )
					{
						MeasureData.ContactSkip = true;
					}
					else MeasureData.ContactSkip = false;
				}
				else
				{
			    	if (UpperCase(Data->Variable["ContactSkip"]) == "TRUE")
			    	{
						MeasureData.ContactSkip = true;
					}
					else
					{
						MeasureData.ContactSkip = false;
			    	}
				}
			}
			else
			{
				if( HWCommon->Simulation == true ) MeasureData.ContactSkip = false;
				else                               MeasureData.ContactSkip = true;
			}

			IonizerControl(ioOff);
			if( PosData->Value["ETC"]["EFUOption"]["Value"] == "ONOFF" )
			{
				JobDataList->Start("FFUOff");
			}

			// JJangse 2018.07.07: Search Fail Skip Function Modify
//			if (MeasureData.ContactSkip == false)
			if (MeasureData.ContactSkip == false || MeasureData.SearchFailSkipContact == true )
			{
                if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
				{
					//if(	MeasureData.SearchFailSkipContact == false && MeasureData.FLContact == false )
					if(	MeasureData.FLContact == true )
					{
						MeasureData.FLUse = false;
						if( m_bContactLog == true )	{	GroupSearchFailFileMake("FL",PPID->Recipe["FL"]);	}
//						m_fnRunDataClear(0);
						LogEqp->AddLog("FL SearchFailSkipContact = false, FLContact = false, MeasureData.FLUse = false (Contact X)");
					}
					else
					{
						JobDataList->Start("FLContact");
						SaveMCCLog("SUB_FL_PIN_Z_MOV_DN_","START");
//						SaveMCCLog("SUB_FL_PIN_Z_MOV_DN_","END");

					}
				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
				{
					//if(	MeasureData.SearchFailSkipContact == false && MeasureData.FRContact == false )
					if(	MeasureData.FRContact == true )
					{
						MeasureData.FRUse = false;
						if( m_bContactLog == true )	{	GroupSearchFailFileMake("FR",PPID->Recipe["FR"]);	}
//						m_fnRunDataClear(1);
						LogEqp->AddLog("FR SearchFailSkipContact = false, FRContact = false, MeasureData.FRUse = false (Contact X)");
					}
					else
					{
						JobDataList->Start("FRContact");
						SaveMCCLog("SUB_FR_PIN_Z_MOV_DN_","START");
//						SaveMCCLog("SUB_FR_PIN_Z_MOV_DN_","END");
					}
				}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
				{
					//if(	MeasureData.SearchFailSkipContact == false && MeasureData.RLContact == false )
					if(	MeasureData.RLContact == true )
					{
						MeasureData.RLUse = false;
						if( m_bContactLog == true )	{	GroupSearchFailFileMake("RL",PPID->Recipe["RL"]);	}
//						m_fnRunDataClear(2);
						LogEqp->AddLog("RL SearchFailSkipContact = false, RLContact = false, MeasureData.RLUse = false (Contact X)");
					}
					else
					{
						JobDataList->Start("RLContact");
						SaveMCCLog("SUB_RL_PIN_Z_MOV_DN_","START");
//						SaveMCCLog("SUB_RL_PIN_Z_MOV_DN_","END");
					}
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
				{
					//if(	MeasureData.SearchFailSkipContact == false && MeasureData.RRContact == false )
					if(	MeasureData.RRContact == true )
					{
						MeasureData.RRUse = false;
						if( m_bContactLog == true )	{	GroupSearchFailFileMake("RR",PPID->Recipe["RR"]);	}
//						m_fnRunDataClear(3);
						LogEqp->AddLog("RR SearchFailSkipContact = false, RRContact = false, MeasureData.RRUse = false (Contact X)");
					}
					else
					{
						JobDataList->Start("RRContact");
						SaveMCCLog("SUB_RR_PIN_Z_MOV_DN_","START");
//						SaveMCCLog("SUB_RR_PIN_Z_MOV_DN_","END");
					}
				}
				//

//    			IonizerControl(ioOff);
//				JobDataList->Start("FFUOff");

				// 180612 added by james
				TimeOut = StrToIntDef(TimeData->Value["TIMEOUT"]["Semi Pin Contact Time Out"]["Value"],0 );
				Data->SetTimeOut(TimeOut);
				//

				ElapseTimeList.Measure.Enabled = true;
				ElapseTimeList.Measure.Time = Now();
			}
			else
			{
				LogEqp->AddLog("[CHECK] Contact skip enabled");
			}
			Data->Seq++;
		break;

		case 15 :
			// 180612 added by james
			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			{
				if( JobDataList->GetState("FLContact") != jbsNone )
				{
					if( Data->CheckTimeOut() == true )
					{
						Data->Alarm("4101");
						LogEqp->AddLog("FL Pin Contact Timeout");
						Data->Seq = FINAL_STEP;
					}
					break;
				}
			}
			if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
            {
				if( JobDataList->GetState("FRContact") != jbsNone )
				{
					if( Data->CheckTimeOut() == true )
					{
						Data->Alarm("4201");
						LogEqp->AddLog("FR Pin Contact Timeout");
						Data->Seq = FINAL_STEP;
					}
					break;
				}
			}
			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
			{
				if( JobDataList->GetState("RLContact") != jbsNone )
				{
					if( Data->CheckTimeOut() == true )
					{
						Data->Alarm("4301");
						LogEqp->AddLog("RL Pin Contact Timeout");
						Data->Seq = FINAL_STEP;
					}
					break;
				}
			}
			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
			{
				if( JobDataList->GetState("RRContact") != jbsNone )
				{
					if( Data->CheckTimeOut() == true )
					{
						Data->Alarm("4401");
						LogEqp->AddLog("RR Pin Contact Timeout");
						Data->Seq = FINAL_STEP;
					}
					break;
				}
			}
			//

			// Kevin Modify : Contact Skip Error ( Contact Skip시 Override와 SubSite Separate 생략해야함 )
			// JJangse 2018.07.07: Search Fail Skip Function Modify
//			if (MeasureData.ContactSkip == false)
			if (MeasureData.ContactSkip == false || MeasureData.SearchFailSkipContact == true )
			{
				flover = StrToFloat(PPID->GetAttribute("DATASECTION|GENERAL|OVERRIDE" , "FL override", "Value") );
				frover = StrToFloat(PPID->GetAttribute("DATASECTION|GENERAL|OVERRIDE" , "FR override", "Value") );
				rlover = StrToFloat(PPID->GetAttribute("DATASECTION|GENERAL|OVERRIDE" , "RL override", "Value") );
				rrover = StrToFloat(PPID->GetAttribute("DATASECTION|GENERAL|OVERRIDE" , "RR override", "Value") );

				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
				{
					if(	MeasureData.SearchFailSkipContact == false && MeasureData.FLContact == false )
					{
						LogEqp->AddLog("FL SearchFailSkipContact = false, FLContact = false (Override X)");
					}
					else
					{
						flover = HWEngine->ReadLP["FRONT_LEFT_PROBER"] + flover;
						HWEngine->Move["FRONT_LEFT_PROBER"]  = flover ;
						LogEqp->AddLog("[CMD] FL contact overrride : " + FormatFloat("0.0", flover));
					}
					SaveMCCLog("SUB_FL_PIN_Z_MOV_DN_","END");
				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
				{
					if(	MeasureData.SearchFailSkipContact == false && MeasureData.FRContact == false )
					{
						LogEqp->AddLog("FR SearchFailSkipContact = false, FRContact = false (Override X)");
					}
					else
					{
					    frover = HWEngine->ReadLP["FRONT_RIGHT_PROBER"] + frover;
					    HWEngine->Move["FRONT_RIGHT_PROBER"]  = frover;
					    LogEqp->AddLog("[CMD] FR contact overrride : " + FormatFloat("0.0", frover));
					}
					SaveMCCLog("SUB_FR_PIN_Z_MOV_DN_","END");
				}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
				{
					if(	MeasureData.SearchFailSkipContact == false && MeasureData.RLContact == false )
					{
						LogEqp->AddLog("RL SearchFailSkipContact = false, RLContact = false (Override X)");
					}
					else
					{
						rlover = HWEngine->ReadLP["REAR_LEFT_PROBER"] + rlover;
						HWEngine->Move["REAR_LEFT_PROBER"]  = rlover;
						LogEqp->AddLog("[CMD] RL contact overrride : " + FormatFloat("0.0", rlover));
					}
					SaveMCCLog("SUB_RL_PIN_Z_MOV_DN_","END");
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
				{
					if(	MeasureData.SearchFailSkipContact == false && MeasureData.RRContact == false )
					{
						LogEqp->AddLog("RR SearchFailSkipContact = false, RRContact = false (Override X)");
					}
					else
					{
						rrover = HWEngine->ReadLP["REAR_RIGHT_PROBER"] + rrover;
						HWEngine->Move["REAR_RIGHT_PROBER"]  = rrover;
						LogEqp->AddLog("[CMD] RR contact overrride : " + FormatFloat("0.0", rrover));
					}
					SaveMCCLog("SUB_RR_PIN_Z_MOV_DN_","END");
				}
			}

			if( PosData->Value["ETC"]["BLOB_USE"]["Value"] == "TRUE" )
			{
				PinBlobMng->ContactCount_Now++;
           		PinBlobMng->ContactSave();
			}
			Data->Seq++;
		break;

		case 16 :
			if (HWEngine->IsMovingAll() == true) break;
			//jeonjaehoon 20190508 : Contact repeat count add
			if( PPID->SubSite["Contact_Count"] == "" || PPID->SubSite["Contact_Count"] == "0" )
			{
				Data->Seq = 610;
			}
			else
			{
				if( m_nSubsiteNowContactCount >= StrToInt(PPID->SubSite["Contact_Count"]) )
				{
					m_nSubsiteNowContactCount = 0;
					Data->Seq = 610;
				}
				else
				{
					m_nSubsiteNowContactCount++;
					Data->Seq = 350;
                }

            }
		break;

		case 610 :
			// james 2018.07.10 Group Mark Image Save
			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True" &&
				PosData->Value["ETC"]["IMG_SAVE_C"]["Value"] == "TRUE" )
			{
				LogEqp->AddLog("[CHECK] Image save enabled");

				FL_IMAGE.Init();
				FR_IMAGE.Init();
				RL_IMAGE.Init();
				RR_IMAGE.Init();

				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
				{
					MakeImageFile("FL","C",FL_IMAGE.Cmd,FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					LogEqp->AddLog("FLGPImageFilePath : " + FL_IMAGE.Spath + ", FLGPImageFileName : " + FL_IMAGE.TFpath );

					JobDataList->Variable["FLSaveImage"]["IMGNAME"] = FL_IMAGE.Cmd;
					JobDataList->Start("FLSaveImage");
					LogEqp->AddLog("[CMD] FL Contact image save");
				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
				{
					MakeImageFile("FR","C",FR_IMAGE.Cmd,FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					LogEqp->AddLog("FRGPImageFilePath : " + FR_IMAGE.Spath + ", FRGPImageFileName : " + FR_IMAGE.TFpath );

					JobDataList->Variable["FRSaveImage"]["IMGNAME"] = FR_IMAGE.Cmd;
					JobDataList->Start("FRSaveImage");
					LogEqp->AddLog("[CMD] FR Contact image save");
				}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
				{
					MakeImageFile("RL","C",RL_IMAGE.Cmd,RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					LogEqp->AddLog("RLGPImageFilePath : " + RL_IMAGE.Spath + ", RLGPImageFileName : " + RL_IMAGE.TFpath );

					JobDataList->Variable["RLSaveImage"]["IMGNAME"] = RL_IMAGE.Cmd;
					JobDataList->Start("RLSaveImage");
					LogEqp->AddLog("[CMD] RL Contact image save");
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
				{
					MakeImageFile("RR","C",RR_IMAGE.Cmd,RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
					LogEqp->AddLog("RRGPImageFilePath : " + RR_IMAGE.Spath + ", RRGPImageFileName : " + RR_IMAGE.TFpath );

					JobDataList->Variable["RRSaveImage"]["IMGNAME"] = RR_IMAGE.Cmd;
					JobDataList->Start("RRSaveImage");
					LogEqp->AddLog("[CMD] RR Contact image save");
				}
			}
			//
			Data->Seq++;
		break;

		case 611 :
			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True")
			{
				if ( JobDataList->GetState("FLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("FRSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RRSaveImage") == jbsRun ) break;

				if( m_bFTPUsed == true )
				{
					if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
				}
			}
			Data->Seq = 18;
		break;

		case 18 :

			if (OptionData->GetOptionBool("Vision Illuminator IO") == true)
			{
				JobDataList->Start("IlluminatorOff");
				JobDataList->Start("VCRIlluminatorOff");
				LogEqp->AddLog("[CMD] Vision Illuminator OFF");

				TimeOut = StrToInt(TimeData->Value["DELAY"]["Illuminator off"]["Value"] );
				Data->SetTimeOut(TimeOut);
			}
			else
			{
				LogEqp->AddLog("[CMD] Vision Illuminator Off - SKIP");
			}

			Data->Seq++;
		break;

		case 19 :
		{
			if ( JobDataList->GetState("IlluminatorOff") != jbsNone ) break;
			if (Data->CheckTimeOut() == false) break;

			Data->Seq = 48;
		}
		break;

		case 48 :
			if (RunData->RunData["RUN"]["MODE"] == "AUTO" || Data->Variable["Tester"] == "TRUE")
			{
				if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "TRUE" )
				{
					//JobDataList->Start("TCPIP_TesterRST");
				}
			}
			Data->Seq++;
		break;

		case 49 :
			if (RunData->RunData["RUN"]["MODE"] == "AUTO" || Data->Variable["Tester"] == "TRUE")
			{
				if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "TRUE" )
				{
					if( JobDataList->GetState("TCPIP_TesterRST") == jbsNone ) Data->Seq++;
				}
				else
				{
                    Data->Seq++;
                }
			}
			else
			{
				Data->Seq++;
            }
		break;

		// 6/26/2014 JHCho
		case 50 :
			JobDataList->Stop("MeasureDark");
			JobDataList->Stop("MeasureBL");
			JobDataList->Stop("MeasureTemp");
			JobDataList->Stop("MeasureMulti");
			JobDataList->Stop("MeasureTL");

			JobDataList->Variable["MeasureDark"]["Tester"]  = Data->Variable["Tester"];
			JobDataList->Variable["MeasureBL"]["Tester"]    = Data->Variable["Tester"];
			JobDataList->Variable["MeasureTemp"]["Tester"]  = Data->Variable["Tester"];
			JobDataList->Variable["MeasureMulti"]["Tester"] = Data->Variable["Tester"];
			JobDataList->Variable["MeasureTL"]["Tester"]    = Data->Variable["Tester"];

			if (RunData->RunData["RUN"]["MODE"] == "AUTO" || Data->Variable["Tester"] == "TRUE")
			{
				if( MeasureData.FLUse == true )
				{
    				SetNaviTEGStatus(RunData->RunData["MEA1"]["GROUP"], "RunMeawaite");
				}
				if( MeasureData.FRUse == true )
				{
					SetNaviTEGStatus(RunData->RunData["MEA2"]["GROUP"], "RunMeawaite");
				}
				if( MeasureData.RLUse == true )
				{
					SetNaviTEGStatus(RunData->RunData["MEA3"]["GROUP"], "RunMeawaite");
				}
				if( MeasureData.RRUse == true )
				{
					SetNaviTEGStatus(RunData->RunData["MEA4"]["GROUP"], "RunMeawaite");
				}
			}
			Data->Seq++;
			break;

		case 51 :

			if ( JobDataList->GetState("MeasureDark")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureBL")    == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTemp")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureMulti") == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTL")    == jbsRun ) break;
			if( PPID->SubSite["CHECK"] == "True" )
			{
				if( RunData->RunData["RUN"]["CONTINUE_MEA"] != "TRUE" )
				{
					RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(StrToIntDef(RunData->RunData["RUN"]["REMEACNT"],0) + 1);
					JobDataList->Start("MeasureDark");
					RunData->RunData["RUN"]["CURRENT_DCNT"] = "DARK";
				}
				else if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "TRUE" && (RunData->RunData["RUN"]["CURRENT_DCTN"] == "" || RunData->RunData["RUN"]["CURRENT_DCNT"] == "DARK") )
				{
					JobDataList->Start("MeasureDark");
					RunData->RunData["RUN"]["CURRENT_DCNT"] = "DARK";
					RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
				}
				RunData->Save();
				SaveMCCLog("SUB_MEASUREMENT_","START");
			}
			Data->Seq++;
			break;

		case 52:
			if ( JobDataList->GetState("MeasureDark")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureBL")    == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTemp")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureMulti") == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTL")    == jbsRun ) break;

			//Only Dark
			if( AutoTester->sMEA_RETY_DATA.MeaRetryFlag == true )
			{
				Data->Seq = 300;
				break;
			}

//			if( PPID->SubSite["BL"] == "True" )
//			{
//				if( RunData->RunData["RUN"]["CONTINUE_MEA"] != "TRUE" )
//				{
//					RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(StrToIntDef(RunData->RunData["RUN"]["REMEACNT"],0) + 1);
//					JobDataList->Start("MeasureBL");
//					RunData->RunData["RUN"]["CURRENT_DCNT"] = "BL";
//				}
//				else if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "TRUE" && RunData->RunData["RUN"]["CURRENT_DCNT"] == "BL" )
//				{
//					JobDataList->Start("MeasureDark");
//					RunData->RunData["RUN"]["CURRENT_DCNT"] = "BL";
//					RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
//				}
//				RunData->Save();
//			}
			if( PPID->SubSite["TL"] == "True" )
			{
				if( RunData->RunData["RUN"]["CONTINUE_MEA"] != "TRUE" )
				{
					RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(StrToIntDef(RunData->RunData["RUN"]["REMEACNT"],0) + 1);
					JobDataList->Start("MeasureTL");
					RunData->RunData["RUN"]["CURRENT_DCNT"] = "TL";
				}
				else if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "TRUE" && RunData->RunData["RUN"]["CURRENT_DCNT"] == "TL" )
				{
					JobDataList->Start("MeasureTL");
					RunData->RunData["RUN"]["CURRENT_DCNT"] = "TL";
					RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
				}
				RunData->Save();
			}
			Data->Seq++;
			break;

		case 53:
			if ( JobDataList->GetState("MeasureDark")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureBL")    == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTemp")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureMulti") == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTL")    == jbsRun ) break;
			if( PPID->SubSite["TEMP"] == "True" )
			{
				if( RunData->RunData["RUN"]["CONTINUE_MEA"] != "TRUE" )
				{
					RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(StrToIntDef(RunData->RunData["RUN"]["REMEACNT"],0) + 1);
					JobDataList->Start("MeasureTemp");
					RunData->RunData["RUN"]["CURRENT_DCNT"] = "TEMP";
				}
				else if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "TRUE" && RunData->RunData["RUN"]["CURRENT_DCNT"] == "TEMP" )
				{
					JobDataList->Start("MeasureTemp");
					RunData->RunData["RUN"]["CURRENT_DCNT"] = "TEMP";
					RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
				}
				RunData->Save();
			}
			Data->Seq++;
			break;

		case 54:
			if ( JobDataList->GetState("MeasureDark")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureBL")    == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTemp")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureMulti") == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTL")    == jbsRun ) break;
			if( PPID->SubSite["MULTI"] == "True" )
			{
				if( RunData->RunData["RUN"]["CONTINUE_MEA"] != "TRUE" )
				{
					RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(StrToIntDef(RunData->RunData["RUN"]["REMEACNT"],0) + 1);
					JobDataList->Start("MeasureMulti");
					RunData->RunData["RUN"]["CURRENT_DCNT"] = "MULTI";
				}
				else if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "TRUE" && RunData->RunData["RUN"]["CURRENT_DCNT"] == "MULTI" )
				{
					JobDataList->Start("MeasureMulti");
					RunData->RunData["RUN"]["CURRENT_DCNT"] = "MULTI";
					RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
				}
				RunData->Save();
			}
			Data->Seq++;
			break;
		case 55 :
			if ( JobDataList->GetState("MeasureDark")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureBL")    == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTemp")  == jbsRun ) break;
			if ( JobDataList->GetState("MeasureMulti") == jbsRun ) break;
			if ( JobDataList->GetState("MeasureTL")    == jbsRun ) break;
			RunData->RunData["RUN"]["CURRENT_DCNT"] = "";
			RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
			RunData->Save();
			SaveMCCLog("SUB_MEASUREMENT_","END");
			Data->Seq = 300;  //goto separate
			break;

		case 300 :
			// Kevin Modify : Contact Skip Error ( Contact Skip시 Override와 SubSite Separate 생략해야함 )

			if( MeasureData.FLUse == true )
			{
				SetNaviTEGStatus(RunData->RunData["MEA1"]["GROUP"], "RunDone");
			}
			if( MeasureData.FRUse == true )
			{
				SetNaviTEGStatus(RunData->RunData["MEA2"]["GROUP"], "RunDone");
			}
			if( MeasureData.RLUse == true )
			{
				SetNaviTEGStatus(RunData->RunData["MEA3"]["GROUP"], "RunDone");
			}
			if( MeasureData.RRUse == true )
			{
				SetNaviTEGStatus(RunData->RunData["MEA4"]["GROUP"], "RunDone");
			}

			if( MeasureData.ContactSkip == false )
			{
				// Kevin add 2014.11.05 : SeparateSubSite, Separate remove when auto probing
				if (MeasureData.FLUse) JobDataList->Start("FLReady");
				if (MeasureData.FRUse) JobDataList->Start("FRReady");
				if (MeasureData.RLUse) JobDataList->Start("RLReady");
				if (MeasureData.RRUse) JobDataList->Start("RRReady");
			}
			SaveMCCLog("SUB_FL_PIN_Z_MOV_UP_","START");
			SaveMCCLog("SUB_FR_PIN_Z_MOV_UP_","START");
			SaveMCCLog("SUB_RL_PIN_Z_MOV_UP_","START");
			SaveMCCLog("SUB_RR_PIN_Z_MOV_UP_","START");

			FL_PIN_Z_Flag = false;
			FR_PIN_Z_Flag = false;
			RL_PIN_Z_Flag = false;
            RR_PIN_Z_Flag = false;
			JobDataList->Start("IlluminatorOn");
			Data->Seq++;
		break;

		case 301 :
			// Kevin add 2014.11.05 : SeparateSubSite, Separate remove when auto probing
			if (JobDataList->GetState("FLReady") == jbsNone && FL_PIN_Z_Flag == false )
			{
				FL_PIN_Z_Flag = true;
             	SaveMCCLog("SUB_FL_PIN_Z_MOV_UP_","END");
			}
			if (JobDataList->GetState("FRReady") == jbsNone && FR_PIN_Z_Flag == false )
			{
				FR_PIN_Z_Flag = true;
				SaveMCCLog("SUB_FR_PIN_Z_MOV_UP_","END");
			}
			if (JobDataList->GetState("RLReady") == jbsNone && RL_PIN_Z_Flag == false )
			{
				RL_PIN_Z_Flag = true;
				SaveMCCLog("SUB_RL_PIN_Z_MOV_UP_","END");
			}
			if (JobDataList->GetState("RRReady") == jbsNone && RR_PIN_Z_Flag == false )
			{
				RR_PIN_Z_Flag = true;
             	SaveMCCLog("SUB_RR_PIN_Z_MOV_UP_","END");
            }
			if (JobDataList->GetState("FRReady") != jbsNone) break;
			if (JobDataList->GetState("RLReady") != jbsNone) break;
			if (JobDataList->GetState("RRReady") != jbsNone) break;
			if (JobDataList->GetState("FLReady") != jbsNone) break;

			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True")
			{
				Data->SetTimeOut(1000);
			}
			Data->Seq++;
		break;

		case 302 :
			// james 2018.07.10 Group Mark Image Save
			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True" &&
				PosData->Value["ETC"]["IMG_SAVE_S"]["Value"] == "TRUE" )
			{
				LogEqp->AddLog("[CHECK] Image save enabled");

				FL_IMAGE.Init();
				FR_IMAGE.Init();
				RL_IMAGE.Init();
				RR_IMAGE.Init();

				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
				{
					MakeImageFile("FL","S",FL_IMAGE.Cmd,FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					LogEqp->AddLog("FLGPImageFilePath : " + FL_IMAGE.Spath + ", FLGPImageFileName : " + FL_IMAGE.TFpath );

					JobDataList->Variable["FLSaveImage"]["IMGNAME"] = FL_IMAGE.Cmd;
					JobDataList->Start("FLSaveImage");
					LogEqp->AddLog("[CMD] FL Group mark image save");

				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
				{
					MakeImageFile("FR","S",FR_IMAGE.Cmd,FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					LogEqp->AddLog("FRGPImageFilePath : " + FR_IMAGE.Spath + ", FRGPImageFileName : " + FR_IMAGE.TFpath );

					JobDataList->Variable["FRSaveImage"]["IMGNAME"] = FR_IMAGE.Cmd;
					JobDataList->Start("FRSaveImage");
					LogEqp->AddLog("[CMD] FR Group mark image save");
					//
				}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
				{
					MakeImageFile("RL","S",RL_IMAGE.Cmd,RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					LogEqp->AddLog("RLGPImageFilePath : " + RL_IMAGE.Spath + ", RLGPImageFileName : " + RL_IMAGE.TFpath );

					JobDataList->Variable["RLSaveImage"]["IMGNAME"] = RL_IMAGE.Cmd;
					JobDataList->Start("RLSaveImage");
					LogEqp->AddLog("[CMD] RL Group mark image save");
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
				{
					MakeImageFile("RR","S",RR_IMAGE.Cmd,RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
					LogEqp->AddLog("RRGPImageFilePath : " + RR_IMAGE.Spath + ", RRGPImageFileName : " + RR_IMAGE.TFpath );

					JobDataList->Variable["RRSaveImage"]["IMGNAME"] = RR_IMAGE.Cmd;
					JobDataList->Start("RRSaveImage");
					LogEqp->AddLog("[CMD] RR Group mark image save");
				}
			}
			Data->Seq++;
		break;

		case 303 :
			if (PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True")
			{
				if ( JobDataList->GetState("FLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("FRSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RLSaveImage") == jbsRun ) break;
				if ( JobDataList->GetState("RRSaveImage") == jbsRun ) break;

				if( m_bFTPUsed == true )
				{
					if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FL_IMAGE.Spath,FL_IMAGE.Tpath,FL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(FR_IMAGE.Spath,FR_IMAGE.Tpath,FR_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RL_IMAGE.Spath,RL_IMAGE.Tpath,RL_IMAGE.TFpath);
					if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
						dmFTP2->FileUpload_NAS(RR_IMAGE.Spath,RR_IMAGE.Tpath,RR_IMAGE.TFpath);
				}
			}
			Data->Seq++;
		break;

		case 304 :
		{
			if( RunData->RunData["RUN"]["MODE"] != "AUTO" )
			{
				Data->Seq = 390;
				break;
			}

			if( PosData->Value["ETC"]["BLOB_USE"]["Value"] == "TRUE" && PinBlobMng->BlobRun  == true )
			{
				LogEqp->AddLog("[CHECK] Blob Image Source save enabled");

				FLPinPos = HWEngine->ReadLP["FRONT_LEFT_PUSHPULL"];
				FRPinPos = HWEngine->ReadLP["FRONT_RIGHT_PUSHPULL"];
				RLPinPos = HWEngine->ReadLP["REAR_LEFT_PUSHPULL"];
				RRPinPos = HWEngine->ReadLP["REAR_RIGHT_PUSHPULL"];

				if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
				{
					JobDataList->Start("FLTipMotorAvoid");
					LogEqp->AddLog("[CMD] FLTipMotorAvoid");
				}
				if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
				{
					JobDataList->Start("FRTipMotorAvoid");
					LogEqp->AddLog("[CMD] FRTipMotorAvoid");
				}
				if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
				{
					JobDataList->Start("RLTipMotorAvoid");
					LogEqp->AddLog("[CMD] RLTipMotorAvoid");
				}
				if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
				{
					JobDataList->Start("RRTipMotorAvoid");
					LogEqp->AddLog("[CMD] RRTipMotorAvoid");
				}

				Data->Seq++;
			}
			else
			{
                Data->Seq = 390;
			}
		}
		break;

		case 305 :
			if ( JobDataList->GetState("FLTipMotorAvoid") == jbsRun ) break;
			if ( JobDataList->GetState("FRTipMotorAvoid") == jbsRun ) break;
			if ( JobDataList->GetState("RLTipMotorAvoid") == jbsRun ) break;
			if ( JobDataList->GetState("RRTipMotorAvoid") == jbsRun ) break;
			Data->Seq++;
		break;

		case 306 :
		{
			LogEqp->AddLog("[CHECK] Blob Image Source save enabled");

			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			{
				JobDataList->Variable["FLSaveImageB"]["TYPE"] = "T";
				JobDataList->Start("FLSaveImageB");
				LogEqp->AddLog("[CMD] FL Blob image Target save");
			}
			if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
			{
				JobDataList->Variable["FRSaveImageB"]["TYPE"] = "T";
				JobDataList->Start("FRSaveImageB");
				LogEqp->AddLog("[CMD] FR Blob image Target save");
			}
			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
			{
				JobDataList->Variable["RLSaveImageB"]["TYPE"] = "T";
				JobDataList->Start("RLSaveImageB");
				LogEqp->AddLog("[CMD] RL Blob image Target save");
			}
			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
			{
				JobDataList->Variable["RRSaveImageB"]["TYPE"] = "T";
				JobDataList->Start("RRSaveImageB");
				LogEqp->AddLog("[CMD] RR Blob image Target save");
			}
			Data->Seq++;
		}
		break;

		case 307 :
			if ( JobDataList->GetState("FLSaveImageB") == jbsRun ) break;
			if ( JobDataList->GetState("FRSaveImageB") == jbsRun ) break;
			if ( JobDataList->GetState("RLSaveImageB") == jbsRun ) break;
			if ( JobDataList->GetState("RRSaveImageB") == jbsRun ) break;
			Data->SetTimeOut(500);
			Data->Seq++;
		break;

		case 308 :
			if(Data->CheckTimeOut() == false ) break;

			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			{
				JobDataList->Start("FLSetBlobImage");
				LogEqp->AddLog("[CMD] FL Blob Run");
			}
			if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
			{
				JobDataList->Start("FRSetBlobImage");
				LogEqp->AddLog("[CMD] FR Blob Run save");
			}
			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
			{
				JobDataList->Start("RLSetBlobImage");
				LogEqp->AddLog("[CMD] RL Blob Run save");
			}
			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
			{
				JobDataList->Start("RRSetBlobImage");
				LogEqp->AddLog("[CMD] RR Blob Run save");
			}
			Data->Seq++;
		break;

		case 309 :
		{
			if ( JobDataList->GetState("FLSetBlobImage") == jbsRun ) break;
			if ( JobDataList->GetState("FRSetBlobImage") == jbsRun ) break;
			if ( JobDataList->GetState("RLSetBlobImage") == jbsRun ) break;
			if ( JobDataList->GetState("RRSetBlobImage") == jbsRun ) break;
			PinBlobMng->BlobRun = false;
			PinBlobMng->ContactCount_Now = 0;
			PinBlobMng->ContactSave();

			double CXOffset_Front = StrToFloatDef(PosData->Value["ETC"]["BLOB_CX_OFFSET_FRONT"]["Value"],0);
			double CYOffset_Front = StrToFloatDef(PosData->Value["ETC"]["BLOB_CY_OFFSET_FRONT"]["Value"],0);

			double CXOffset_Rear = StrToFloatDef(PosData->Value["ETC"]["BLOB_CX_OFFSET_REAR"]["Value"],0);
			double CYOffset_Rear = StrToFloatDef(PosData->Value["ETC"]["BLOB_CY_OFFSET_REAR"]["Value"],0);


			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			{
				if( s_BlobResult.FL_OK > 9 && s_BlobResult.FL[5].R == 0 )
				{
					LogEqp->AddLog("[PROBE_CORR] FL BLOB FAIL");
				}
				else
				{
					LogEqp->AddLog("[PROBE_CORR] FL_OFFXET.X  = " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.X));
					LogEqp->AddLog("[PROBE_CORR] FL_OFFXET.Y  = " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.Y));

					PinBlobMng->FL_OFFSET.X = (PinBlobMng->FL_OFFSET.X) - s_BlobResult.FL[5].X + CXOffset_Front;
					PinBlobMng->FL_OFFSET.Y = (PinBlobMng->FL_OFFSET.Y) - s_BlobResult.FL[5].Y + CYOffset_Front;

					if( PinBlobMng->FL_OFFSET.X > PinBlobMng->MAX_OFFSET_X )
					{
						LogEqp->AddLog("[PROBE_CORR] MAX_OFFSET_X     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_X));
						LogEqp->AddLog("[PROBE_CORR] FL OFFSET X OVER : " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.X));
						PinBlobMng->FL_OFFSET.X = PinBlobMng->MAX_OFFSET_X;
					}
					else if( PinBlobMng->FL_OFFSET.X < PinBlobMng->MAX_OFFSET_X * -1 )
					{
						LogEqp->AddLog("[PROBE_CORR] MIN_OFFSET_X     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_X*-1));
						LogEqp->AddLog("[PROBE_CORR] FL OFFSET X OVER : " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.X));
						PinBlobMng->FL_OFFSET.X = PinBlobMng->MAX_OFFSET_X * -1;
					}

					if( PinBlobMng->FL_OFFSET.Y > PinBlobMng->MAX_OFFSET_Y )
					{
						LogEqp->AddLog("[PROBE_CORR] MAX_OFFSET_Y     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_Y));
						LogEqp->AddLog("[PROBE_CORR] FL OFFSET Y OVER : " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.Y));
						PinBlobMng->FL_OFFSET.Y = PinBlobMng->MAX_OFFSET_Y;
					}
					else if( PinBlobMng->FL_OFFSET.Y < PinBlobMng->MAX_OFFSET_Y * -1 )
					{
						LogEqp->AddLog("[PROBE_CORR] MIN_OFFSET_Y     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_Y*-1));
						LogEqp->AddLog("[PROBE_CORR] FL OFFSET Y OVER : " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.Y));
						PinBlobMng->FL_OFFSET.Y = PinBlobMng->MAX_OFFSET_Y * -1;
					}

					LogEqp->AddLog("[PROBE_CORR] FL PIN[5].X = " + FormatFloat("0.0",s_BlobResult.FL[5].X));
					LogEqp->AddLog("[PROBE_CORR] FL PIN[5].Y = " + FormatFloat("0.0",s_BlobResult.FL[5].Y));
					LogEqp->AddLog("[PROBE_CORR] CXOffset = " + FormatFloat("0.0",CXOffset_Front));
					LogEqp->AddLog("[PROBE_CORR] CYOffset = " + FormatFloat("0.0",CYOffset_Front));
					LogEqp->AddLog("[PROBE_CORR] FL_OFFXET.X - FL[5].X + CXOffset = " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.X));
					LogEqp->AddLog("[PROBE_CORR] FL_OFFXET.Y - FL[5].Y + CYOffset = " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.Y));

				}
			}
			if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
			{
				if( s_BlobResult.FR_OK > 9 && s_BlobResult.FR[5].R == 0 )
				{
					LogEqp->AddLog("[PROBE_CORR] FR BLOB FAIL");
				}
				else
				{
					LogEqp->AddLog("[PROBE_CORR] FR_OFFXET.X  = " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.X));
					LogEqp->AddLog("[PROBE_CORR] FR_OFFXET.Y  = " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.Y));

					PinBlobMng->FR_OFFSET.X = (PinBlobMng->FR_OFFSET.X) - s_BlobResult.FR[5].X + CXOffset_Front;
					PinBlobMng->FR_OFFSET.Y = (PinBlobMng->FR_OFFSET.Y) - s_BlobResult.FR[5].Y + CYOffset_Front;

					if( PinBlobMng->FR_OFFSET.X > PinBlobMng->MAX_OFFSET_X )
					{
						LogEqp->AddLog("[PROBE_CORR] MAX_OFFSET_X     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_X));
						LogEqp->AddLog("[PROBE_CORR] FR OFFSET X OVER : " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.X));
						PinBlobMng->FR_OFFSET.X = PinBlobMng->MAX_OFFSET_X;
					}
					else if( PinBlobMng->FR_OFFSET.X < PinBlobMng->MAX_OFFSET_X * -1 )
					{
						LogEqp->AddLog("[PROBE_CORR] MIN_OFFSET_X     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_X*-1));
						LogEqp->AddLog("[PROBE_CORR] FR OFFSET X OVER : " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.X));
						PinBlobMng->FR_OFFSET.X = PinBlobMng->MAX_OFFSET_X * -1;
					}

					if( PinBlobMng->FR_OFFSET.Y > PinBlobMng->MAX_OFFSET_Y )
					{
						LogEqp->AddLog("[PROBE_CORR] MAX_OFFSET_Y     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_Y));
						LogEqp->AddLog("[PROBE_CORR] FR OFFSET Y OVER : " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.Y));
						PinBlobMng->FR_OFFSET.Y = PinBlobMng->MAX_OFFSET_Y;
					}
					else if( PinBlobMng->FR_OFFSET.Y < PinBlobMng->MAX_OFFSET_Y * -1 )
					{
						LogEqp->AddLog("[PROBE_CORR] MIN_OFFSET_Y     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_Y*-1));
						LogEqp->AddLog("[PROBE_CORR] FR OFFSET Y OVER : " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.Y));
						PinBlobMng->FR_OFFSET.Y = PinBlobMng->MAX_OFFSET_Y * -1;
					}

					LogEqp->AddLog("[PROBE_CORR] FR PIN[5].Y = " + FormatFloat("0.0",s_BlobResult.FR[5].X));
					LogEqp->AddLog("[PROBE_CORR] FR PIN[5].Y = " + FormatFloat("0.0",s_BlobResult.FR[5].Y));
					LogEqp->AddLog("[PROBE_CORR] CXOffset = " + FormatFloat("0.0",CXOffset_Front));
					LogEqp->AddLog("[PROBE_CORR] CYOffset = " + FormatFloat("0.0",CYOffset_Front));
					LogEqp->AddLog("[PROBE_CORR] FR_OFFXET.X - FR[5].X + CXOffset = " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.X));
					LogEqp->AddLog("[PROBE_CORR] FR_OFFXET.Y - FR[5].Y + CYOffset = " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.Y));
				}
			}

			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
			{
				if( s_BlobResult.RL_OK > 9 && s_BlobResult.RL[5].R == 0 )
				{
					LogEqp->AddLog("[PROBE_CORR] RL BLOB FAIL");
				}
				else
				{
					LogEqp->AddLog("[PROBE_CORR] RL_OFFXET.X  = " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.X));
					LogEqp->AddLog("[PROBE_CORR] RL_OFFXET.Y  = " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.Y));

					PinBlobMng->RL_OFFSET.X = (PinBlobMng->RL_OFFSET.X) - s_BlobResult.RL[5].X + CXOffset_Rear;
					PinBlobMng->RL_OFFSET.Y = (PinBlobMng->RL_OFFSET.Y) - s_BlobResult.RL[5].Y + CYOffset_Rear;

					if( PinBlobMng->RL_OFFSET.X > PinBlobMng->MAX_OFFSET_X )
					{
						LogEqp->AddLog("[PROBE_CORR] MAX_OFFSET_X     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_X));
						LogEqp->AddLog("[PROBE_CORR] RL OFFSET X OVER : " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.X));
						PinBlobMng->RL_OFFSET.X = PinBlobMng->MAX_OFFSET_X;
					}
					else if( PinBlobMng->RL_OFFSET.X < PinBlobMng->MAX_OFFSET_X * -1 )
					{
						LogEqp->AddLog("[PROBE_CORR] MIN_OFFSET_X     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_X*-1));
						LogEqp->AddLog("[PROBE_CORR] RL OFFSET X OVER : " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.X));
						PinBlobMng->RL_OFFSET.X = PinBlobMng->MAX_OFFSET_X * -1;
					}

					if( PinBlobMng->RL_OFFSET.Y > PinBlobMng->MAX_OFFSET_Y )
					{
						LogEqp->AddLog("[PROBE_CORR] MAX_OFFSET_Y     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_Y));
						LogEqp->AddLog("[PROBE_CORR] RL OFFSET Y OVER : " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.Y));
						PinBlobMng->RL_OFFSET.Y = PinBlobMng->MAX_OFFSET_Y;
					}
					else if( PinBlobMng->RL_OFFSET.Y < PinBlobMng->MAX_OFFSET_Y * -1 )
					{
						LogEqp->AddLog("[PROBE_CORR] MIN_OFFSET_Y     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_Y*-1));
						LogEqp->AddLog("[PROBE_CORR] RL OFFSET Y OVER : " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.Y));
						PinBlobMng->RL_OFFSET.Y = PinBlobMng->MAX_OFFSET_Y * -1;
					}

					LogEqp->AddLog("[PROBE_CORR] RL PIN[5].Y = " + FormatFloat("0.0",s_BlobResult.RL[5].X));
					LogEqp->AddLog("[PROBE_CORR] RL PIN[5].Y = " + FormatFloat("0.0",s_BlobResult.RL[5].Y));
					LogEqp->AddLog("[PROBE_CORR] CXOffset = " + FormatFloat("0.0",CXOffset_Rear));
					LogEqp->AddLog("[PROBE_CORR] CYOffset = " + FormatFloat("0.0",CYOffset_Rear));
					LogEqp->AddLog("[PROBE_CORR] RL_OFFXET.X - RL[5].X + CXOffset = " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.X));
					LogEqp->AddLog("[PROBE_CORR] RL_OFFXET.Y - RL[5].Y + CYOffset = " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.Y));
				}
			}

			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
			{
				if( s_BlobResult.RR_OK > 9 && s_BlobResult.RR[5].R == 0 )
				{
					LogEqp->AddLog("[PROBE_CORR] RR BLOB FAIL");
				}
				else
				{
					LogEqp->AddLog("[PROBE_CORR] RR_OFFXET.X  = " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.X));
					LogEqp->AddLog("[PROBE_CORR] RR_OFFXET.Y  = " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.Y));

					PinBlobMng->RR_OFFSET.X = (PinBlobMng->RR_OFFSET.X) - s_BlobResult.RR[5].X + CXOffset_Rear;
					PinBlobMng->RR_OFFSET.Y = (PinBlobMng->RR_OFFSET.Y) - s_BlobResult.RR[5].Y + CYOffset_Rear;

					if( PinBlobMng->RR_OFFSET.X > PinBlobMng->MAX_OFFSET_X )
					{
						LogEqp->AddLog("[PROBE_CORR] MAX_OFFSET_X     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_X));
						LogEqp->AddLog("[PROBE_CORR] RR OFFSET X OVER : " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.X));
						PinBlobMng->RR_OFFSET.X = PinBlobMng->MAX_OFFSET_X;
					}
					else if( PinBlobMng->RR_OFFSET.X < PinBlobMng->MAX_OFFSET_X * -1 )
					{
						LogEqp->AddLog("[PROBE_CORR] MIN_OFFSET_X     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_X*-1));
						LogEqp->AddLog("[PROBE_CORR] RR OFFSET X OVER : " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.X));
						PinBlobMng->RR_OFFSET.X = PinBlobMng->MAX_OFFSET_X * -1;
					}

					if( PinBlobMng->RR_OFFSET.Y > PinBlobMng->MAX_OFFSET_Y )
					{
						LogEqp->AddLog("[PROBE_CORR] MAX_OFFSET_Y     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_Y));
						LogEqp->AddLog("[PROBE_CORR] RR OFFSET Y OVER : " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.Y));
						PinBlobMng->RR_OFFSET.Y = PinBlobMng->MAX_OFFSET_Y;
					}
					else if( PinBlobMng->RR_OFFSET.Y < PinBlobMng->MAX_OFFSET_Y * -1 )
					{
						LogEqp->AddLog("[PROBE_CORR] MIN_OFFSET_Y     : " + FormatFloat("0.0",PinBlobMng->MAX_OFFSET_Y*-1));
						LogEqp->AddLog("[PROBE_CORR] RR OFFSET Y OVER : " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.Y));
						PinBlobMng->RR_OFFSET.Y = PinBlobMng->MAX_OFFSET_Y * -1;
					}

					LogEqp->AddLog("[PROBE_CORR] RR PIN[5].Y = " + FormatFloat("0.0",s_BlobResult.RR[5].X));
					LogEqp->AddLog("[PROBE_CORR] RR PIN[5].Y = " + FormatFloat("0.0",s_BlobResult.RR[5].Y));
					LogEqp->AddLog("[PROBE_CORR] CXOffset = " + FormatFloat("0.0",CXOffset_Rear));
					LogEqp->AddLog("[PROBE_CORR] CYOffset = " + FormatFloat("0.0",CYOffset_Rear));
					LogEqp->AddLog("[PROBE_CORR] RR_OFFXET.X - RR[5].X + CXOffset = " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.X));
					LogEqp->AddLog("[PROBE_CORR] RR_OFFXET.Y - RR[5].Y + CYOffset = " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.Y));
				}
			}
			PinBlobMng->OffsetSave();
			Data->Seq++;
		}
		break;

		case 310 :

			//ProbeCalMove(0);
			YMotorMove();
			/*
			if (UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE")
			{
				if( HWEngine->EdgeGet("FRONT_LEFT_PROBER" , 3) == true )
				{
					Data->Alarm("2060");
					break;
				}

				if (HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true) break;

				HWEngine->Move["FRONT_LEFT_PUSHPULL"] = FLPinPos;

				LogEqp->AddLog("[CMD] FLTipMotorDefault");
			}
			if (UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE")
			{
				if( HWEngine->EdgeGet("FRONT_RIGHT_PROBER" , 3) == true )
				{
					Data->Alarm("2062");
					break;
				}

				if (HWEngine->IsMoving["FRONT_RIGHT_PUSHPULL"] == true) break;

				HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = FRPinPos;
				LogEqp->AddLog("[CMD] FRTipMotorDefault");
			}
			if (UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE")
			{
				if( HWEngine->EdgeGet("REAR_LEFT_PROBER" , 3) == true )
				{
					Data->Alarm("2063");
					break;
				}

				if (HWEngine->IsMoving["REAR_LEFT_PUSHPULL"] == true) break;

				HWEngine->Move["REAR_LEFT_PUSHPULL"] = RLPinPos;
				LogEqp->AddLog("[CMD] RLTipMotorDefault");
			}
			if (UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE")
			{
				if( HWEngine->EdgeGet("REAR_RIGHT_PROBER" , 3) == true )
				{
					Data->Alarm("2065");
					break;
				}

				if (HWEngine->IsMoving["REAR_RIGHT_PUSHPULL"] == true) break;

				HWEngine->Move["REAR_RIGHT_PUSHPULL"] = RRPinPos;
				LogEqp->AddLog("[CMD] RRTipMotorDefault");
			}
			*/
			Data->Seq++;
		break;

		case 311 :
			if( HWEngine->IsMovingAll() == true ) break;
//			if ( JobDataList->GetState("FLTipMotorDefault") == jbsRun ) break;
//			if ( JobDataList->GetState("FRTipMotorDefault") == jbsRun ) break;
//			if ( JobDataList->GetState("RLTipMotorDefault") == jbsRun ) break;
//			if ( JobDataList->GetState("RRTipMotorDefault") == jbsRun ) break;
			Data->Seq = 390;
		break;

		//jeonjaehoon 20190508 : Contact repeat count add
		case 350 :

			if( MeasureData.ContactSkip == false )
			{
				// Kevin add 2014.11.05 : SeparateSubSite, Separate remove when auto probing

				if (MeasureData.FLUse) JobDataList->Start("FLReady");
				if (MeasureData.FRUse) JobDataList->Start("FRReady");
				if (MeasureData.RLUse) JobDataList->Start("RLReady");
				if (MeasureData.RRUse) JobDataList->Start("RRReady");
			}
			Data->Seq++;

		break;
//jeonjaehoon 20190508 : Contact repeat count add
		case 351 :

			if (JobDataList->GetState("FLReady") != jbsNone) break;
			if (JobDataList->GetState("FRReady") != jbsNone) break;
			if (JobDataList->GetState("RLReady") != jbsNone) break;
			if (JobDataList->GetState("RRReady") != jbsNone) break;
			Data->Seq = 13;

		break;

		// Kevin add 2014.11.04 : Blob image Function
		case 390 :
			//Only Dark
			if( AutoTester->sMEA_RETY_DATA.MeaRetryFlag == true )
			{
				Data->Seq = 3;
				break;
			}
			Data->Seq++;
		break;

		// Kevin add 2014.11.04 : Blob image Function
		case 391 :

			Data->Seq = 400;
		break;

		case 400 :
			if (PPID->NextSubSite() == true)
			{
				RunData->RunData["RUN"]["CURRENT_SCNT"] = IntToStr(StrToIntDef(RunData->RunData["RUN"]["CURRENT_SCNT"],0) + 1);
				RunData->Save();
				Data->Seq = 10;
				m_bContactLog = false;
				ElapseTimeList.Measure.Enabled = false;
				if (UpperCase(PPID->SubSite["CHECK"]) 	== "TRUE" ||
					UpperCase(PPID->SubSite["BL"]) 		== "TRUE" ||
					UpperCase(PPID->SubSite["TEMP"]) 	== "TRUE" ||
					UpperCase(PPID->SubSite["TL"]) 		== "TRUE" ||
					UpperCase(PPID->SubSite["MULTI"]) 	== "TRUE" )
				{
					SaveMCCLog("SUB_PROCESSING_","END");
					SubSitecnt++;
				}
			}
			else
			{
				RunData->RunData["MEA1"]["SUBSITE"] = "";
				RunData->RunData["MEA2"]["SUBSITE"] = "";
				RunData->RunData["MEA3"]["SUBSITE"] = "";
				RunData->RunData["MEA4"]["SUBSITE"] = "";
				RunData->RunData["RUN"]["CURRENT_SCNT"] = IntToStr(0);
				RunData->Save();
				SaveMCCLog("SUB_PROCESSING_","END");
				Data->Seq++;
			}
		break;

		case 401 :
			RunData->RunData["MEA1"]["GROUP"] = "";
			RunData->RunData["MEA2"]["GROUP"] = "";
    		RunData->RunData["MEA3"]["GROUP"] = "";
			RunData->RunData["MEA4"]["GROUP"] = "";

			if (PPID->NextMesurePoint() == true)
			{
				RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(StrToIntDef(RunData->RunData["RUN"]["CURRENT_MCNT"],0) + 1);
				RunData->Save();

				// JJangse 2019.02.20 : FTP 별도 프로그램으로 장비에서는 리스트만 만듬
				// JJangse 2019.03.12 : FTP Modify
//				if( m_bFTPUsed == true && dmFTP2->USE == true ) dmFTP2->FTPUpload_Start();
//				ProcessingCnt++;
//				SubSitecnt++;
				Data->Seq = 2;
			}
			else
			{
				RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(0);
				// Kevin add MMG
				String ppid = PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "MMG recipe", "Value");
				RunData->RunData["RUN"]["MMG_PPID"] = ppid;
				Data->Seq = FINAL_STEP;
			}

			if (MeasureData.FLUse) ProcessingCnt++;
			if (MeasureData.FRUse) ProcessingCnt++;
			if (MeasureData.RLUse) ProcessingCnt++;
			if (MeasureData.RRUse) ProcessingCnt++;

			SaveMCCLog("PROCESSING_","END");
		break;

		case FINAL_STEP :
			// JJangse 2019.02.20 : FTP 별도 프로그램으로 장비에서는 리스트만 만듬
			// JJangse 2019.03.12 : FTP Modify
//			if( m_bFTPUsed == true && dmFTP2->USE == true ) dmFTP2->FTPUpload_Start();

			RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(0);
			RunData->RunData["RUN"]["CURRENT_SCNT"] = IntToStr(0);
			RunData->RunData["RUN"]["CURRENT_DCNT"] = "";
			RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(0);
			RunData->Save();
			LogEqp->AddLog("[END] Measure ------------");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::FLSeparateSubSite(_JobData *Data)
{
	String tmpLog = "";

	float Speed = 0;
	float tmpPos = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true) break;

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			tmpPos = HWEngine->ReadLP["FRONT_LEFT_PROBER"] ;
			tmpPos -= StrToFloat(PosData->Value["FRONT_LEFT_POS"]["SubSite Separate Offset"]["Value"]);

			HWEngine->Speed["FRONT_LEFT_PROBER"] = Speed;
			HWEngine->Move["FRONT_LEFT_PROBER"] = tmpPos;

			if( HWEngine->IOExist["FL_HEATING_SOL"] == true )	HWEngine->OnOff["FL_HEATING_SOL"] = ioOff;
			if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"] = ioOff;

			tmpLog.sprintf(L"FL prober separate(SubSite Move) : Speed  = %0.2f, Pos = %0.2f", Speed, tmpPos);
    		LogEqp->AddLog(tmpLog);
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true) break;
    		if (HWEngine->EdgeGet("FRONT_LEFT_PROBER", 3) == true)
    		{
    			Data->Alarm("2060");
    			break;
    		}
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::FRSeparateSubSite(_JobData *Data)
{
	String tmpLog = "";

	float Speed = 0;
	float tmpPos = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true) break;
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			tmpPos    = HWEngine->ReadLP["FRONT_RIGHT_PROBER"] ;
			tmpPos -= StrToFloat(PosData->Value["FRONT_RIGHT_POS"]["SubSite Separate Offset"]["Value"]);

    		HWEngine->Speed["FRONT_RIGHT_PROBER"] = Speed;
			HWEngine->Move["FRONT_RIGHT_PROBER"] = tmpPos;

			if( HWEngine->IOExist["FR_HEATING_SOL"] == true )	HWEngine->OnOff["FR_HEATING_SOL"] = ioOff;
			if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"] = ioOff;

			tmpLog.sprintf(L"FR prober separate(SubSite Move) : Speed  = %0.2f, Pos = %0.2f", Speed, tmpPos);
    		LogEqp->AddLog(tmpLog);
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true) break;
			if (HWEngine->EdgeGet("FRONT_RIGHT_PROBER", 3) == true)
    		{
				Data->Alarm("2062");
				break;
			}
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::RLSeparateSubSite(_JobData *Data)
{
	String tmpLog = "";

	float Speed = 0;
	float tmpPos = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true) break;

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);;
			tmpPos    = HWEngine->ReadLP["REAR_LEFT_PROBER"] ;
			tmpPos -= StrToFloat(PosData->Value["REAR_LEFT_POS"]["SubSite Separate Offset"]["Value"]);

			HWEngine->Speed["REAR_LEFT_PROBER"] = Speed;
			HWEngine->Move["REAR_LEFT_PROBER"] = tmpPos;

			if( HWEngine->IOExist["RL_HEATING_SOL"] == true )	HWEngine->OnOff["RL_HEATING_SOL"] = ioOff;
			if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOff;

			tmpLog.sprintf(L"RL prober separate(SubSite Move) : Speed  = %0.2f, Pos = %0.2f", Speed, tmpPos);
			LogEqp->AddLog(tmpLog);
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true) break;
			if (HWEngine->EdgeGet("REAR_LEFT_PROBER", 3) == true)
			{
				Data->Alarm("2062");
				break;
			}
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::RRSeparateSubSite(_JobData *Data)
{
	String tmpLog = "";

	float Speed = 0;
	float tmpPos = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true) break;
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			tmpPos    = HWEngine->ReadLP["REAR_RIGHT_PROBER"] ;
    		tmpPos 		   -= StrToFloat(PosData->Value["REAR_RIGHT_POS"]["SubSite Separate Offset"]["Value"]);

    		HWEngine->Speed["REAR_RIGHT_PROBER"] = Speed;
			HWEngine->Move["REAR_RIGHT_PROBER"] = tmpPos;

			if( HWEngine->IOExist["RR_HEATING_SOL"] == true )	HWEngine->OnOff["RR_HEATING_SOL"] = ioOff;
			if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOff;

    		tmpLog.sprintf(L"RR prober separate(SubSite Move) : Speed  = %0.2f, Pos = %0.2f", Speed, tmpPos);
			LogEqp->AddLog(tmpLog);
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true) break;
    		if (HWEngine->EdgeGet("REAR_RIGHT_PROBER", 3) == true)
			{
				Data->Alarm("2063");
				break;
			}
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _AutoMeasure::BLAllOff()
{
	JobDataList->Start("FL_BLMEASTOP");
	JobDataList->Start("FR_BLMEASTOP");
	JobDataList->Start("RL_BLMEASTOP");
	JobDataList->Start("RR_BLMEASTOP");
}
//---------------------------------------------------------------------------

void _AutoMeasure::IonizerControl(int OnOff)
{
	if(OptionData->GetOptionBool("PIN IONIZER") == true)
	{
	    if (OnOff == ioOn)
	    {
	    	if (PPID->GetAttribute("DATASECTION|GENERAL|BASIC" , "Ionizer control", "Value") == "2")
	    	{
	    		LogEqp->AddLog("Ionizer off : always off option" ) ;
				JobDataList->Start("IonizerOff");
	    	}
	    	else
	    	{
	    		LogEqp->AddLog("Ionizer On") ;
				JobDataList->Start("IonizerOn");
	    	}
	    }

	    if (OnOff == ioOff)
		{
	    	if (PPID->GetAttribute("DATASECTION|GENERAL|BASIC" , "Ionizer control", "Value") == "1")
	    	{

	    		LogEqp->AddLog("Ionizer on : always on option" ) ;
				JobDataList->Start("IonizerOn");
	    	}
	    	else
	    	{
	    		LogEqp->AddLog("Ionizer Off") ;
	    		JobDataList->Start("IonizerOff");
	    	}
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall _AutoMeasure::AllSearch(_JobData *Data)
{
	switch(Data->Seq)
	{
		case 0 :
		{
			LogEqp->AddLog("");
			LogEqp->AddLog("All search start ----------------");
			Data->Inc();
		}
		break;

		case 1:

			adsMeasure = (TAdvStringGrid *) MeasureGrid;
			Data->Seq = 5;

			// Kevin add : check glass exist
    		if (AutoStage->CheckGlassExist() == false)
			{
				Data->Alarm("2230");
				LogEqp->AddLog("[CHECK] Glass exist check .. NG");
				break;
			}

			JobDataList->Variable["RecipeLoad"]["Name"] =  PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION", "Vision recipe", "Value");
			JobDataList->Start("RecipeLoad");

			SearchRow =1 ;
		break;

		case 5 :
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

            if (SearchRow >= adsMeasure->RowCount)
			{
                Data->Seq = 1000 ;
                break;
			}
            Data->Seq = 10;
            adsMeasure->Options << goRowSelect;
			adsMeasure->Row =  SearchRow;
		break;

		case 10:
			adsMeasure->GetCheckBoxState(3, SearchRow , fls);
			adsMeasure->GetCheckBoxState(8, SearchRow , frs);
			adsMeasure->GetCheckBoxState(13, SearchRow , rls);
			adsMeasure->GetCheckBoxState(18, SearchRow , rrs);

			JobDataList->Start("IlluminatorOn");

			flX = "AVOID" ;
			frX = "AVOID" ;
			fgY = "AVOID" ;
			rlX = "AVOID" ;
			rrX = "AVOID" ;
			rgY = "AVOID" ;


			if (fls == true || frs == true )
			{
				if (frs == true)
				{
					PPIDSetup->GetGroupXY(adsMeasure->Cells[7][SearchRow], XPoint, YPoint) ;
					frX  = XPoint + AutoGlassAlign->FRCenterX ;
					fgY  = YPoint + AutoGlassAlign->FRCenterY ;
				}
				if (fls == true)
				{
					PPIDSetup->GetGroupXY(adsMeasure->Cells[2][SearchRow], XPoint, YPoint) ;
					flX  = XPoint + AutoGlassAlign->FLCenterX;
					fgY  = YPoint + AutoGlassAlign->FLCenterY ;
				}
			}
			if (rls == true || rrs == true )
			{
				if (rrs == true)
				{
					PPIDSetup->GetGroupXY(adsMeasure->Cells[17][SearchRow], XPoint, YPoint) ;
					rrX  = XPoint + AutoGlassAlign->RRCenterX ;
					rgY  = YPoint + AutoGlassAlign->RRCenterY ;
				}
				if (rls == true)
				{
					PPIDSetup->GetGroupXY(adsMeasure->Cells[12][SearchRow], XPoint, YPoint) ;
					rlX  = XPoint + AutoGlassAlign->RLCenterX ;
					rgY  = YPoint + AutoGlassAlign->RLCenterY ;
				}
			}
			Data->Seq++;
		break;

		case 11:
			Data->Seq++;
		break;

		case 12:
            Data->Seq++;
		break;

		case 13:
    		if( HWEngine->IsMovingAll() == true ) break;

			JobDataList->Variable["MoveLinearAll"]["FL"] =  flX;
			JobDataList->Variable["MoveLinearAll"]["FR"] =  frX;
			JobDataList->Variable["MoveLinearAll"]["RL"] =  rlX;
			JobDataList->Variable["MoveLinearAll"]["RR"] =  rrX;
			JobDataList->Variable["MoveLinearAll"]["FG"] =  fgY;
			JobDataList->Variable["MoveLinearAll"]["RG"] =  rgY;
            JobDataList->Start("MoveLinearAll");
            Data->Seq++;
		break;

		case 14:
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
            }
			if (JobDataList->GetState("MoveLinearAll") != jbsNone) break;
			if (JobDataList->GetState("IlluminatorOn") != jbsNone) break;

			if (fls == true)
			{
				JobDataList->Start("FLAutoFocus");
				SaveMCCLog("HEAD1_CAM_Z_MOV_","START");
				SaveMCCLog("HEAD1_CAM_Z_MOV_","END");
			}
			if (frs == true)
			{
				JobDataList->Start("FRAutoFocus");
				SaveMCCLog("HEAD2_CAM_Z_MOV_","START");
				SaveMCCLog("HEAD2_CAM_Z_MOV_","END");
			}
			if (rls == true)
			{
				JobDataList->Start("RLAutoFocus");
				SaveMCCLog("HEAD3_CAM_Z_MOV_","START");
				SaveMCCLog("HEAD3_CAM_Z_MOV_","END");
			}
			if (rrs == true)
			{
				JobDataList->Start("RRAutoFocus");
				SaveMCCLog("HEAD4_CAM_Z_MOV_","START");
				SaveMCCLog("HEAD4_CAM_Z_MOV_","END");
			}

			Data->Seq++;
		break;

		case 15 :
			if( JobDataList->GetState("FLAutoFocus") == jbsRun ) break;
			if( JobDataList->GetState("FRAutoFocus") == jbsRun ) break;
			if( JobDataList->GetState("RLAutoFocus") == jbsRun ) break;
			if( JobDataList->GetState("RRAutoFocus") == jbsRun ) break;

			Data->Seq = 27;
		break;

		case 27 :
			if (fls == true) JobDataList->Start("FLGroupSearch");
			if (frs == true) JobDataList->Start("FRGroupSearch");
			if (rls == true) JobDataList->Start("RLGroupSearch");
			if (rrs == true) JobDataList->Start("RRGroupSearch");

			Data->Seq++;
		break;

		case 28 :
			if( JobDataList->GetState("FLGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("FRGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("RLGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("RRGroupSearch") == jbsRun ) break;

			Data->Seq = 40;
		break;

        case 40 :
				if (fls == true )
                {
					XPoint = flX - AutoGlassAlign->FLCenterX ;
					YPoint = fgY - AutoGlassAlign->FLCenterY ;
					Focus = HWEngine->ReadLP["FRONT_LEFT_CAMERA"];

                    if (AutoVision->Mode[cmrFL] == vmsNone)
                    {
                        XPoint = XPoint + AutoVision->XPos[cmrFL] ;
                        YPoint = YPoint + AutoVision->YPos[cmrFL] ;
						adsMeasure->CellProperties[4][SearchRow]->BrushColor = clWhite;
						adsMeasure->CellProperties[5][SearchRow]->BrushColor = clWhite;

					}
                    else
					{
                        adsMeasure->CellProperties[4][SearchRow]->BrushColor = clYellow;
						adsMeasure->CellProperties[5][SearchRow]->BrushColor = clYellow;
                    }

					adsMeasure->Cells[4][SearchRow] = FormatFloat("0",XPoint);
                    adsMeasure->Cells[5][SearchRow] = FormatFloat("0",YPoint);
					adsMeasure->Cells[6][SearchRow] = FormatFloat("0",Focus);
				}
                else
                {
					//adsMeasure->Cells[4][SearchRow] = "";
					//adsMeasure->Cells[5][SearchRow] = "";
					//adsMeasure->Cells[6][SearchRow] = "";
				}

				if (frs == true )
                {
                    XPoint = frX - AutoGlassAlign->FRCenterX ;
					YPoint = fgY - AutoGlassAlign->FRCenterY ;
                    Focus = HWEngine->ReadLP["FRONT_RIGHT_CAMERA"];

                    if (AutoVision->Mode[cmrFR] == vmsNone)
                    {
                        XPoint = XPoint + AutoVision->XPos[cmrFR] ;
                        YPoint = YPoint + AutoVision->YPos[cmrFR] ;
						adsMeasure->CellProperties[9][SearchRow]->BrushColor = clWhite;
						adsMeasure->CellProperties[10][SearchRow]->BrushColor = clWhite;
					}

					else
					{
						adsMeasure->CellProperties[9][SearchRow]->BrushColor = clYellow;
						adsMeasure->CellProperties[10][SearchRow]->BrushColor = clYellow;
                    }

					adsMeasure->Cells[9][SearchRow] = FormatFloat("0",XPoint);
					adsMeasure->Cells[10][SearchRow] = FormatFloat("0",YPoint);
					adsMeasure->Cells[11][SearchRow] = FormatFloat("0",Focus);
                }
				else
                {
					//adsMeasure->Cells[9][SearchRow]      = "";
					//adsMeasure->Cells[10][SearchRow]      = "" ;
					//adsMeasure->Cells[11][SearchRow]      = "";
                }


                if (rls == true )
                {
					XPoint = rlX - AutoGlassAlign->RLCenterX ;;
					YPoint = rgY - AutoGlassAlign->RLCenterY ;;
					Focus = HWEngine->ReadLP["REAR_LEFT_CAMERA"];

                    if (AutoVision->Mode[cmrRL] == vmsNone)
                    {
                        XPoint = XPoint + AutoVision->XPos[cmrRL] ;
						YPoint = YPoint + AutoVision->YPos[cmrRL] ;
						adsMeasure->CellProperties[14][SearchRow]->BrushColor = clWhite;
						adsMeasure->CellProperties[15][SearchRow]->BrushColor = clWhite;

					}
                    else
                    {
						adsMeasure->CellProperties[14][SearchRow]->BrushColor = clYellow;
						adsMeasure->CellProperties[15][SearchRow]->BrushColor = clYellow;
                    }
					adsMeasure->Cells[14][SearchRow] = FormatFloat("0",XPoint);
					adsMeasure->Cells[15][SearchRow] = FormatFloat("0",YPoint);
					adsMeasure->Cells[16][SearchRow] = FormatFloat("0",Focus);
				}
				else
				{
					//adsMeasure->Cells[14][SearchRow]      = "";
					//adsMeasure->Cells[15][SearchRow]      = "" ;
					//adsMeasure->Cells[16][SearchRow]      = "";
				}

				if (rrs == true )
				{
					XPoint = rrX - AutoGlassAlign->RRCenterX ;;
                    YPoint = rgY - AutoGlassAlign->RRCenterY ;;
                    Focus = HWEngine->ReadLP["REAR_RIGHT_CAMERA"];

                    if (AutoVision->Mode[cmrRR] == vmsNone)
                    {
                        XPoint = XPoint + AutoVision->XPos[cmrRR] ;
						YPoint = YPoint + AutoVision->YPos[cmrRR] ;
						adsMeasure->CellProperties[19][SearchRow]->BrushColor = clWhite;
						adsMeasure->CellProperties[20][SearchRow]->BrushColor = clWhite;

					}
					else
					{
						adsMeasure->CellProperties[19][SearchRow]->BrushColor = clYellow;
						adsMeasure->CellProperties[20][SearchRow]->BrushColor = clYellow;
					}

					adsMeasure->Cells[19][SearchRow] = FormatFloat("0",XPoint);
					adsMeasure->Cells[20][SearchRow] = FormatFloat("0",YPoint);
					adsMeasure->Cells[21][SearchRow] = FormatFloat("0",Focus);
				}
				else
				{
					//adsMeasure->Cells[19][SearchRow]        = "";
					//adsMeasure->Cells[20][SearchRow]        = "" ;
					//adsMeasure->Cells[21][SearchRow]        = "";
				}

				Data->Seq++;
				SearchRow++;
			break;

        case 41:
			Data->Seq = 5;
            break;

		case 1000:
    		if( HWEngine->IsMovingAll() == true ) break;
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");
			Data->Inc();
			break;

		case 1001:
			if (JobDataList->GetState("MoveLinearAll") == jbsRun)   break;
			LogEqp->AddLog("All search finished ----------------");
			Data->Stop();
			adsMeasure->Options >> goRowSelect ;
			adsMeasure->Options << goEditing ;
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::GroupMove(_JobData *Data)
{
	int Axis = Data->Variable["Axis"];

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("Group Move .. start");
			Data->Inc();
		break;

		case 1 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";

			switch( Axis )
			{
				case 0 :
					JobDataList->Variable["MoveLinearAll"]["RL"] = AutoGlassAlign->RLCenterX + Data->Variable["GroupPosX"];
					JobDataList->Variable["MoveLinearAll"]["RG"] = AutoGlassAlign->RLCenterY + Data->Variable["GroupPosY"];
					JobDataList->Start("RLFocusReady");
				break;

				case 1 :
					JobDataList->Variable["MoveLinearAll"]["FL"] = AutoGlassAlign->FLCenterX + Data->Variable["GroupPosX"];
					JobDataList->Variable["MoveLinearAll"]["FG"] = AutoGlassAlign->FLCenterY + Data->Variable["GroupPosY"];
					JobDataList->Start("FLFocusReady");
				break;

				case 2 :
					JobDataList->Variable["MoveLinearAll"]["RR"] = AutoGlassAlign->RRCenterX + Data->Variable["GroupPosX"];
					JobDataList->Variable["MoveLinearAll"]["RG"] = AutoGlassAlign->RRCenterY + Data->Variable["GroupPosY"];
					JobDataList->Start("RRFocusReady");
				break;

				case 3 :
					JobDataList->Variable["MoveLinearAll"]["FR"] = AutoGlassAlign->FRCenterX + Data->Variable["GroupPosX"];
					JobDataList->Variable["MoveLinearAll"]["FG"] = AutoGlassAlign->FRCenterY + Data->Variable["GroupPosY"];
					JobDataList->Start("FRFocusReady");
				break;
			}
			JobDataList->Start("MoveLinearAll") ;
			Data->Inc();
		break;


		case 2:
			if (JobDataList->GetState("MoveLinearAll") == jbsRun ) break;

			if (JobDataList->GetState("FLFocusReady") == jbsRun ) break;
			if (JobDataList->GetState("FRFocusReady") == jbsRun ) break;
			if (JobDataList->GetState("RLFocusReady") == jbsRun ) break;
			if (JobDataList->GetState("RRFocusReady") == jbsRun ) break;

			switch( Axis )
			{
				case 0 :
					JobDataList->Start("RLAutoFocus");
					SaveMCCLog("HEAD3_CAM_Z_MOV_","START");
					SaveMCCLog("HEAD3_CAM_Z_MOV_","END");
				break;

				case 1 :
					JobDataList->Start("FLAutoFocus");
					SaveMCCLog("HEAD1_CAM_Z_MOV_","START");
					SaveMCCLog("HEAD1_CAM_Z_MOV_","END");
				break;

				case 2 :
					JobDataList->Start("RRAutoFocus");
					SaveMCCLog("HEAD4_CAM_Z_MOV_","START");
					SaveMCCLog("HEAD4_CAM_Z_MOV_","END");
				break;

				case 3 :
					JobDataList->Start("FRAutoFocus");
					SaveMCCLog("HEAD2_CAM_Z_MOV_","START");
					SaveMCCLog("HEAD2_CAM_Z_MOV_","END");
				break;
			}

			Data->Inc();
		break;

		case 3:
			if (JobDataList->GetState("FLAutoFocus") == jbsRun ) break;
			if (JobDataList->GetState("FRAutoFocus") == jbsRun ) break;
			if (JobDataList->GetState("RLAutoFocus") == jbsRun ) break;
			if (JobDataList->GetState("RRAutoFocus") == jbsRun ) break;

			switch( Axis )
			{
				case 0 :
					JobDataList->Start("RLGroupSearch");
				break;

				case 1 :
					JobDataList->Start("FLGroupSearch");
				break;

				case 2 :
					JobDataList->Start("RRGroupSearch");
				break;

				case 3 :
					JobDataList->Start("FRGroupSearch");
				break;
			}

			Data->Inc();
		break;

		case 4:
			if (JobDataList->GetState("FLGroupSearch") == jbsRun ) break;
			if (JobDataList->GetState("FRGroupSearch") == jbsRun ) break;
			if (JobDataList->GetState("RLGroupSearch") == jbsRun ) break;
			if (JobDataList->GetState("RRGroupSearch") == jbsRun ) break;

			Data->Inc();
		break;

		case 5:
		{
			float GroupX = Data->Variable["GroupPosX"];
			float GroupY = Data->Variable["GroupPosY"];

			switch( Axis )
			{
				case 0 :
					GroupX +=  AutoVision->XPos[cmrRL] ;
					GroupY +=  AutoVision->YPos[cmrRL] ;
				break;

				case 1 :
					GroupX +=  AutoVision->XPos[cmrFL] ;
					GroupY +=  AutoVision->YPos[cmrFL] ;
				break;

				case 2 :
					GroupX +=  AutoVision->XPos[cmrRR] ;
					GroupY +=  AutoVision->YPos[cmrRR] ;
				break;

				case 3 :
					GroupX +=  AutoVision->XPos[cmrFR] ;
					GroupY +=  AutoVision->YPos[cmrFR] ;
				break;
			}

			Data->Variable["GroupPosX"] = GroupX;
			Data->Variable["GroupPosY"] = GroupY;

			Data->Inc();
		}
		break;

		case 6 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";

			switch( Axis )
			{
				case 0 :
					JobDataList->Variable["MoveLinearAll"]["RL"] = AutoGlassAlign->RLCenterX + Data->Variable["GroupPosX"];
					JobDataList->Variable["MoveLinearAll"]["RG"] = AutoGlassAlign->RLCenterY + Data->Variable["GroupPosY"];
				break;

				case 1 :
					JobDataList->Variable["MoveLinearAll"]["FL"] = AutoGlassAlign->FLCenterX + Data->Variable["GroupPosX"];
					JobDataList->Variable["MoveLinearAll"]["FG"] = AutoGlassAlign->FLCenterY + Data->Variable["GroupPosY"];
				break;

				case 2 :
					JobDataList->Variable["MoveLinearAll"]["RR"] = AutoGlassAlign->RRCenterX + Data->Variable["GroupPosX"];
					JobDataList->Variable["MoveLinearAll"]["RG"] = AutoGlassAlign->RRCenterY + Data->Variable["GroupPosY"];
				break;

				case 3 :
					JobDataList->Variable["MoveLinearAll"]["FR"] = AutoGlassAlign->FRCenterX + Data->Variable["GroupPosX"];
					JobDataList->Variable["MoveLinearAll"]["FG"] = AutoGlassAlign->FRCenterY + Data->Variable["GroupPosY"];
				break;
			}

			JobDataList->Start("MoveLinearAll") ;
			Data->Inc();
		break;

		case 7 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
            }
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			LogEqp->AddLog("Group Move .. end");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::SubSiteMove(_JobData *Data)
{
	switch(Data->Seq)
	{
		case 0:
			Data->Seq = 100;
			JobDataList->Start("IlluminatorOn");

			break;

		case 100:
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";

			switch( SubSiteMoveData.Axis )
			{
				case 0 :
					JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(AutoGlassAlign->RLCenterX + SubSiteMoveData.GroupX);
					JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(AutoGlassAlign->RLCenterY + SubSiteMoveData.GroupY);
					JobDataList->Start("RLFocusReady") ;
				break;

				case 1 :
					JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(AutoGlassAlign->FLCenterX + SubSiteMoveData.GroupX);
					JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(AutoGlassAlign->FLCenterY + SubSiteMoveData.GroupY);
					JobDataList->Start("FLFocusReady") ;
				break;

				case 2 :
					JobDataList->Variable["MoveLinearAll"]["RR"] = FloatToStr(AutoGlassAlign->RRCenterX + SubSiteMoveData.GroupX);
					JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(AutoGlassAlign->RRCenterY + SubSiteMoveData.GroupY);
					JobDataList->Start("RRFocusReady") ;
				break;

				case 3 :
					JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(AutoGlassAlign->FRCenterX + SubSiteMoveData.GroupX);
					JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(AutoGlassAlign->FRCenterY + SubSiteMoveData.GroupY);
					JobDataList->Start("FRFocusReady") ;
				break;
			}

			JobDataList->Start("MoveLinearAll") ;
			Data->Inc();
			break;


		case 101:
			if (JobDataList->GetState("MoveLinearAll") == jbsRun ) break;

			if (JobDataList->GetState("FLFocusReady") == jbsRun ) break;
			if (JobDataList->GetState("FRFocusReady") == jbsRun ) break;
			if (JobDataList->GetState("RLFocusReady") == jbsRun ) break;
			if (JobDataList->GetState("RRFocusReady") == jbsRun ) break;

			switch( SubSiteMoveData.Axis )
			{
				case 0 :
					JobDataList->Start("RLAutoFocus") ;
					SaveMCCLog("HEAD3_CAM_Z_MOV_","START");
					SaveMCCLog("HEAD3_CAM_Z_MOV_","END");
				break;

				case 1 :
					JobDataList->Start("FLAutoFocus") ;
					SaveMCCLog("HEAD1_CAM_Z_MOV_","START");
					SaveMCCLog("HEAD1_CAM_Z_MOV_","END");
				break;

				case 2 :
					JobDataList->Start("RRAutoFocus") ;
					SaveMCCLog("HEAD4_CAM_Z_MOV_","START");
					SaveMCCLog("HEAD4_CAM_Z_MOV_","END");
				break;

				case 3 :
                	JobDataList->Start("FRAutoFocus") ;
					SaveMCCLog("HEAD2_CAM_Z_MOV_","START");
					SaveMCCLog("HEAD2_CAM_Z_MOV_","END");
				break;
			}

			Data->Inc();
			break;

		case 102:
			if (JobDataList->GetState("FLAutoFocus") == jbsRun ) break;
			if (JobDataList->GetState("FRAutoFocus") == jbsRun ) break;
			if (JobDataList->GetState("RLAutoFocus") == jbsRun ) break;
			if (JobDataList->GetState("RRAutoFocus") == jbsRun ) break;

			switch( SubSiteMoveData.Axis )
			{
				case 0 :
					JobDataList->Start("RLGroupSearch") ;
				break;

				case 1 :
					JobDataList->Start("FLGroupSearch") ;
				break;

				case 2 :
					JobDataList->Start("RRGroupSearch") ;
				break;

				case 3 :
					JobDataList->Start("FRGroupSearch") ;
				break;
			}

			Data->Inc();
			break;

		case 103:
			if (JobDataList->GetState("FLGroupSearch") == jbsRun ) break;
			if (JobDataList->GetState("FRGroupSearch") == jbsRun ) break;
			if (JobDataList->GetState("RLGroupSearch") == jbsRun ) break;
			if (JobDataList->GetState("RRGroupSearch") == jbsRun ) break;

			Data->Inc();
			break;

		case 104:
			switch( SubSiteMoveData.Axis )
			{
				case 0 :
					SubSiteMoveData.GroupX +=  AutoVision->XPos[cmrRL] ;
					SubSiteMoveData.GroupY +=  AutoVision->YPos[cmrRL] ;
				break;

				case 1 :
					SubSiteMoveData.GroupX +=  AutoVision->XPos[cmrFL] ;
					SubSiteMoveData.GroupY +=  AutoVision->YPos[cmrFL] ;
				break;

				case 2 :
					SubSiteMoveData.GroupX +=  AutoVision->XPos[cmrRR] ;
					SubSiteMoveData.GroupY +=  AutoVision->YPos[cmrRR] ;
				break;

				case 3 :
					SubSiteMoveData.GroupX +=  AutoVision->XPos[cmrFR] ;
					SubSiteMoveData.GroupY +=  AutoVision->YPos[cmrFR] ;
				break;
			}

			Data->Inc();
			break;

		case 105:
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";

			switch( SubSiteMoveData.Axis )
			{
				case 0 :
					JobDataList->Variable["MoveLinearAll"]["RL"] = AutoGlassAlign->RLCenterX + SubSiteMoveData.GroupX + SubSiteMoveData.SubSiteX;
					JobDataList->Variable["MoveLinearAll"]["RG"] = AutoGlassAlign->RLCenterY + SubSiteMoveData.GroupY + SubSiteMoveData.SubSiteY;
				break;

				case 1 :
					JobDataList->Variable["MoveLinearAll"]["FL"] = AutoGlassAlign->FLCenterX + SubSiteMoveData.GroupX + SubSiteMoveData.SubSiteX;
					JobDataList->Variable["MoveLinearAll"]["FG"] = AutoGlassAlign->FLCenterY + SubSiteMoveData.GroupY + SubSiteMoveData.SubSiteY;
				break;

				case 2 :
					JobDataList->Variable["MoveLinearAll"]["RR"] = AutoGlassAlign->RRCenterX + SubSiteMoveData.GroupX + SubSiteMoveData.SubSiteX;
					JobDataList->Variable["MoveLinearAll"]["RG"] = AutoGlassAlign->RRCenterY + SubSiteMoveData.GroupY + SubSiteMoveData.SubSiteY;
				break;

				case 3 :
					JobDataList->Variable["MoveLinearAll"]["FR"] = AutoGlassAlign->FRCenterX + SubSiteMoveData.GroupX + SubSiteMoveData.SubSiteX;
					JobDataList->Variable["MoveLinearAll"]["FG"] = AutoGlassAlign->FRCenterY + SubSiteMoveData.GroupY + SubSiteMoveData.SubSiteY;
				break;
			}

			JobDataList->Start("MoveLinearAll") ;
			Data->Inc();			
			break;


		case 106:
			if (JobDataList->GetState("MoveLinearAll") == jbsRun ) break;

			// Kevin add 2014.11.19 : Probe Card push/pull move to default position.
			JobDataList->Start("FRTipMotorDefault");
			JobDataList->Start("RRTipMotorDefault");

			if( RunData->RunData["RUN"]["MODE"] != "AUTO" || RunData->RunData["RUN"]["MODE"] != "SEMI-AUTO" )
			{
				switch( SubSiteMoveData.Axis )
				{
					case 0 :
						JobDataList->Start("RLTipMotorDefault");
					break;

					case 1 :
						JobDataList->Start("FLTipMotorDefault");
					break;

					case 2 :
						JobDataList->Start("RRTipMotorDefault");
					break;

					case 3 :
						JobDataList->Start("FRTipMotorDefault");
					break;
				}
			}

			Data->Inc();
			break;

		case 107:
			// Kevin add 2014.11.19 : Probe Card push/pull move to default position.
			if( JobDataList->GetState("FLTipMotorDefault") != jbsNone ) break;
			if( JobDataList->GetState("FRTipMotorDefault") != jbsNone ) break;
			if( JobDataList->GetState("RLTipMotorDefault") != jbsNone ) break;
			if( JobDataList->GetState("RRTipMotorDefault") != jbsNone ) break;

			if (SubSiteMoveData.Contact == false )
			{
				// Kevin Modify : SubSiteMove Seq Number Error
				Data->Seq = 1000;
				break;
			}

			switch( SubSiteMoveData.Axis )
			{
				case 0 :
					JobDataList->Start("RLContact");
					SaveMCCLog("HEAD3_PIN_Z_MOV_DN","START");
					SaveMCCLog("HEAD3_PIN_Z_MOV_DN","END");
				break;

				case 1 :
					JobDataList->Start("FLContact");
					SaveMCCLog("HEAD1_PIN_Z_MOV_DN","START");
					SaveMCCLog("HEAD1_PIN_Z_MOV_DN","END");
				break;

				case 2 :
					JobDataList->Start("RRContact");
					SaveMCCLog("HEAD4_PIN_Z_MOV_DN","START");
					SaveMCCLog("HEAD4_PIN_Z_MOV_DN","END");
				break;

				case 3 :
					JobDataList->Start("FRContact");
					SaveMCCLog("HEAD3_PIN_Z_MOV_DN","START");
					SaveMCCLog("HEAD3_PIN_Z_MOV_DN","END");
				break;
			}

			Data->Inc();

			break;

		case 108:
			if (JobDataList->GetState("FLContact") == jbsRun ) break;
			if (JobDataList->GetState("FRContact") == jbsRun ) break;
			if (JobDataList->GetState("RLContact") == jbsRun ) break;
			if (JobDataList->GetState("RRContact") == jbsRun ) break;
			Data->Inc();
			break;

		case 109:
			Data->Seq = 1000 ;
			break;

		case 1000:
			if (SubSiteMoveData.IlluminatorOff == true )
			{
				IonizerControl(ioOff);
				if( PosData->Value["ETC"]["EFUOption"]["Value"] == "ONOFF" )
				{
					JobDataList->Start("FFUOff");
				}

//				HWEngine->OnOff["VCR_ILLUMINATOR_POWER"] = ioOff;

				if (OptionData->GetOptionBool("Vision Illuminator IO") == true)
				{
					JobDataList->Start("IlluminatorOff");
				}
			}
        	Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _AutoMeasure::YMotorMove()
{
	LogEqp->AddLog("[YMOTOR MOVE]");

	float frPinMotorOffset = 0, rrPinMotorOffset = 0;
	float frPinMotorMoveValue = 0, rrPinMotorMoveValue = 0;
	float flPinMotorReady = 0, rlPinMotorReady = 0, frPinMotorReady = 0,  rrPinMotorReady = 0;
	float FRPinMotorY =0, RRPinMotorY = 0;

	if( MeasureData.FLUse == true )
	{
		if( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Group search", "Value") == "True" )
		{
			frPinMotorOffset = AutoVision->YPos[cmrFR] - AutoVision->YPos[cmrFL];

			LogEqp->AddLog("[PROBE_CORR] frPinMotorOffset = " + FormatFloat("0.0",frPinMotorOffset));
		}
		else
		{
			frPinMotorOffset = frGroupY - flGroupY;
		}

		flPinMotorReady     = PosData->GetPosData("FRONT_LEFT_POS" , "Prober pin position",  "Value");

		if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
		{
			if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
			{
				if( PinBlobMng->OnlyLog == false ) flPinMotorReady += PinBlobMng->FL_OFFSET.Y;
				LogEqp->AddLog("[PROBE_CORR] FL_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.Y));
			}
		}
		LogEqp->AddLog("FL pin push/pull move : " + FormatFloat("0.0",flPinMotorReady));

		HWEngine->Move["FRONT_LEFT_PUSHPULL"] = flPinMotorReady;
	}
	else
	{
		frPinMotorOffset = 0;
		LogEqp->AddLog("[PROBE_CORR] frPinMotorOffset = " + FormatFloat("0.0",frPinMotorOffset));
	}

	if( MeasureData.RLUse == true )
	{
		if( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Group search", "Value") == "True" )
		{
			rrPinMotorOffset = AutoVision->YPos[cmrRR] - AutoVision->YPos[cmrRL];
			LogEqp->AddLog("[PROBE_CORR] rrPinMotorOffset = " + FormatFloat("0.0",rrPinMotorOffset));
		}
		else
		{
			rrPinMotorOffset = rrGroupY - rlGroupY;

		}
		rlPinMotorReady     = PosData->GetPosData("REAR_LEFT_POS" , "Prober pin position",  "Value");

		if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
		{
			if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
			{
				if( PinBlobMng->OnlyLog == false ) rlPinMotorReady += PinBlobMng->RL_OFFSET.Y;
				LogEqp->AddLog("[PROBE_CORR] RL_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.Y));
			}
		}
		LogEqp->AddLog("RL pin push/pull move : " + FormatFloat("0.0",rlPinMotorReady));

		HWEngine->Move["REAR_LEFT_PUSHPULL"] = rlPinMotorReady;
	}
	else
	{
		rrPinMotorOffset = 0;
		LogEqp->AddLog("[PROBE_CORR] rrPinMotorOffset = " + FormatFloat("0.0",rrPinMotorOffset));
	}

	if( MeasureData.FRUse == true )
	{
		frPinMotorMoveValue = PosData->GetPosData("FRONT_RIGHT_POS" , "Pin motor move value", "Value");
		frPinMotorReady     = PosData->GetPosData("FRONT_RIGHT_POS" , "Prober pin position",  "Value");

		FRPinMotorY = frPinMotorReady + frPinMotorOffset * frPinMotorMoveValue ;

		if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
		{
			if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
			{
				if( PinBlobMng->OnlyLog == false ) FRPinMotorY += PinBlobMng->FR_OFFSET.Y;
				LogEqp->AddLog("[PROBE_CORR] FR_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.Y));
			}
		}

		HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = FRPinMotorY;

		LogEqp->AddLog("FR pin push/pull move : " + FormatFloat("0.0",FRPinMotorY));
	}

	if( MeasureData.RRUse == true )
	{
		rrPinMotorMoveValue = PosData->GetPosData("REAR_RIGHT_POS" , "Pin motor move value", "Value");
		rrPinMotorReady     = PosData->GetPosData("REAR_RIGHT_POS" , "Prober pin position",  "Value");

		RRPinMotorY = rrPinMotorReady + rrPinMotorOffset * rrPinMotorMoveValue ;

		if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
		{
			if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
			{
				if( PinBlobMng->OnlyLog == false ) RRPinMotorY += PinBlobMng->RR_OFFSET.Y;
				LogEqp->AddLog("[PROBE_CORR] RR_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.Y));
            }
		}

		HWEngine->Move["REAR_RIGHT_PUSHPULL"] = RRPinMotorY;

		LogEqp->AddLog("RR pin push/pull move : " + FormatFloat("0.0",RRPinMotorY));
	}

	PinBlobMng->FLFR_Y_OFFSET = frPinMotorOffset;
	PinBlobMng->RLRR_Y_OFFSET = rrPinMotorOffset;
}
//---------------------------------------------------------------------------


void _AutoMeasure::ProbeCalMove(int type)
{
	float frPinMotorOffset = 0, rrPinMotorOffset = 0;
	float frPinMotorMoveValue = 0, rrPinMotorMoveValue = 0;
	float flPinMotorReady = 0, rlPinMotorReady = 0, frPinMotorReady = 0,  rrPinMotorReady = 0;
	float FRPinMotorY =0, RRPinMotorY = 0;

	if( MeasureData.FLUse == true )
	{
		if( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Group search", "Value") == "True" )
		{
			frPinMotorOffset = AutoVision->YPos[cmrFR] - AutoVision->YPos[cmrFL];

			LogEqp->AddLog("[PROBE_CORR] frPinMotorOffset = " + FormatFloat("0.0",frPinMotorOffset));
		}
		else
		{
			frPinMotorOffset = frGroupY - flGroupY;
		}

		flPinMotorReady     = PosData->GetPosData("FRONT_LEFT_POS" , "Prober pin position",  "Value");

		if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
		{
			if( PinBlobMng->OnlyLog == false ) flPinMotorReady += PinBlobMng->FL_OFFSET.Y;
		}
		LogEqp->AddLog("[PROBE_CORR] FL_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.Y));
		LogEqp->AddLog("FL pin push/pull move : " + FormatFloat("0.0",flPinMotorReady));

		HWEngine->Move["FRONT_LEFT_PUSHPULL"] = flPinMotorReady;

	}
	else
	{
		frPinMotorOffset = 0;
		LogEqp->AddLog("[PROBE_CORR] frPinMotorOffset = " + FormatFloat("0.0",frPinMotorOffset));
	}

	if( MeasureData.RLUse == true )
	{
		if( PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Group search", "Value") == "True" )
		{
			rrPinMotorOffset = AutoVision->YPos[cmrRR] - AutoVision->YPos[cmrRL];
			LogEqp->AddLog("[PROBE_CORR] rrPinMotorOffset = " + FormatFloat("0.0",rrPinMotorOffset));
		}
		else
		{
			rrPinMotorOffset = rrGroupY - rlGroupY;

		}
		rlPinMotorReady     = PosData->GetPosData("REAR_LEFT_POS" , "Prober pin position",  "Value");

		if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
		{
			if( PinBlobMng->OnlyLog == false ) rlPinMotorReady += PinBlobMng->RL_OFFSET.Y;
		}
		LogEqp->AddLog("[PROBE_CORR] RL_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.Y));
		LogEqp->AddLog("RL pin push/pull move : " + FormatFloat("0.0",rlPinMotorReady));

		HWEngine->Move["REAR_LEFT_PUSHPULL"] = rlPinMotorReady;
	}
	else
	{
		rrPinMotorOffset = 0;
		LogEqp->AddLog("[PROBE_CORR] rrPinMotorOffset = " + FormatFloat("0.0",rrPinMotorOffset));
	}

	if( MeasureData.FRUse == true )
	{
		frPinMotorMoveValue = PosData->GetPosData("FRONT_RIGHT_POS" , "Pin motor move value", "Value");
		frPinMotorReady     = PosData->GetPosData("FRONT_RIGHT_POS" , "Prober pin position",  "Value");

		FRPinMotorY = frPinMotorReady + frPinMotorOffset * frPinMotorMoveValue ;

		if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
		{
			if( PinBlobMng->OnlyLog == false ) FRPinMotorY += PinBlobMng->FR_OFFSET.Y;
		}
		LogEqp->AddLog("[PROBE_CORR] FR_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.Y));

		HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = FRPinMotorY;

		LogEqp->AddLog("FR pin push/pull move : " + FormatFloat("0.0",FRPinMotorY));
	}

	if( MeasureData.RRUse == true )
	{
		rrPinMotorMoveValue = PosData->GetPosData("REAR_RIGHT_POS" , "Pin motor move value", "Value");
		rrPinMotorReady     = PosData->GetPosData("REAR_RIGHT_POS" , "Prober pin position",  "Value");

		RRPinMotorY = rrPinMotorReady + rrPinMotorOffset * rrPinMotorMoveValue ;

		if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
		{
			if( PinBlobMng->OnlyLog == false ) RRPinMotorY += PinBlobMng->RR_OFFSET.Y;
		}
		LogEqp->AddLog("[PROBE_CORR] RR_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.Y));

		HWEngine->Move["REAR_RIGHT_PUSHPULL"] = RRPinMotorY;

		LogEqp->AddLog("RR pin push/pull move : " + FormatFloat("0.0",RRPinMotorY));
	}

	PinBlobMng->FLFR_Y_OFFSET = frPinMotorOffset;
	PinBlobMng->RLRR_Y_OFFSET = rrPinMotorOffset;
}

void _fastcall _AutoMeasure::VCRRead(_JobData *Data)
{
	String VCRID = "";
	E_COMM_STATUS CommStatus = stsNone;
	String sVCRReadValue = "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[CMD] VCR Request");
			HWEngine->OnOff["VCR_ILLUMINATOR_POWER"] = ioOn;

			Data->SetTimeOut(1000);
    		Data->Seq++;
		break;

		case 1 :
			if( Data->CheckTimeOut() == true )
			{
				VCRCOMM[0]->COMM_USE = true;
				VCRCOMM[0]->Set_Value("READ","",pHigh);
				Data->Seq++;
			}
		break;

		case 2 :
			if( VCRCOMM[0]->Get_Status() != stsWaiting )
			{
				Data->Seq++;
				VCRCOMM[0]->COMM_USE = false;
			}
		break;

		case 3 :
			HWEngine->OnOff["VCR_ILLUMINATOR_POWER"] = ioOff;

			CommStatus = VCRCOMM[0]->Get_Status();

			if( CommStatus == stsGood )
			{
				sVCRReadValue = VCRCOMM[0]->Get_Value("READ");
				if( sVCRReadValue == "NG" )
				{
					LogEqp->AddLog("[CHECK] VCR ID read fail");
				}
				else if( sVCRReadValue == "OK" )
				{
					VCRID = VCRCOMM[0]->Get_Value("CODE");
//					RunData->RunData["GLASS"]["VCRID"] = VCRID;
					m_sVCRID = VCRID;
					LogEqp->AddLog("[CHECK] VCR ID read succ : " + VCRID);
				}

				Data->Stop();
			}
			else
			{
				LogEqp->AddLog("[CHECK] VCR Communication fail");
				Data->Error();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::VCRRun(_JobData *Data)
{
	String Code = "";
	String VCRID = "";

	E_COMM_STATUS CommStatus = stsNone;
	String sVCRReadValue = "";

	float thetaPos = 0;
	float indexPos = 0;

	float posx = 0;
	float posy = 0;
	float posz = 0;

	int RetryMax = 0;

	AutoTester->MeasureTime->Stop();

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Glass ID Read ------------");

			VCRMode = PosData->GetAttribute("DATASECTION|VCR", "MODE", "Value");

			if( VCRMode == "2" )
			{
				LogEqp->AddLog("[CHECK] VCR Disable mode ------------");

				RunData->RunData["GLASS"]["VCRID"] = "";
				m_sVCRID = "";
				Data->Seq = 12;
				break;
			}

			VCRRetryCount = 0;
			Data->Seq++;
		break;

		case 1 :
			AutoStage->CheckMoveSafe(Code);

			if( Code != "" )
    		{
    			Data->Alarm(Code);
    			break;
    		}
			Data->Seq++;
		break;

		case 2 :
			if (JobDataList->GetState("MoveIndexMotor")      != jbsNone ) break;

			indexPos = StrToFloatDef(PosData->Value["VCR"]["Position"]["Index"],7);  // Default 270'
			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = indexPos;
			JobDataList->Start("MoveIndexMotor");

			thetaPos = StrToFloatDef(PosData->Value["VCR"]["Position"]["Theta"],7000);
			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = thetaPos;
			JobDataList->Start("MoveThetaMotor");

			LogEqp->AddLog("[CMD] Theta Move : " + FormatFloat("######0.0", thetaPos));
    		Data->Seq++;
		break;

		case 3 :
			if (HWEngine->IsMovingAll() == true) break;
    		if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			posx = StrToFloatDef(PosData->Value["VCR"]["Position"]["X_Position"],0);
			posy = StrToFloatDef(PosData->Value["VCR"]["Position"]["Y_Position"],0);

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(posx);
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(posy);
    		JobDataList->Start("MoveLinearAll");
			Data->Seq++;
		break;

		case 4 :
			if (HWEngine->IsMovingAll() == true) break;
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
            }
			if (JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			posz = StrToFloatDef(PosData->Value["VCR"]["Position"]["Z_Position"],0);

    		HWEngine->Move["REAR_LEFT_PROBER"] = posz;

    		Data->SetTimeOut(300);
    		Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMovingAll() == true) break;

			JobDataList->Start("VCRRead");
			Data->Seq++;
		break;

		case 6 :
			if( JobDataList->GetState("VCRRead") == jbsRun ) break;

			Data->Seq++;
		break;

		case 7 :
			sVCRReadValue = VCRCOMM[0]->Get_Value("READ");

			if( JobDataList->GetState("VCRRead") == jbsError )
			{
				Data->Seq = 8;
				break;
			}
			else if( sVCRReadValue == "NG" )
			{
				Data->Seq = 8;
				break;
			}
			else if( sVCRReadValue == "OK" )
			{
				Data->Seq = 10;
				break;
			}
		break;

		case 8 :
			RetryMax = StrToFloat(PosData->Value["VCR"]["Retry"]["Value"]) ;

			if( VCRRetryCount < RetryMax )
    		{
				Data->Seq = 5;
				VCRRetryCount++;
				LogEqp->AddLog("[CMD] Retry : " + IntToStr(VCRRetryCount))  ;
    		}
			else
			{
				if( PosData->GetAttribute("DATASECTION|VCR", "READ_FAIL_OPTION", "Value") == "1" ) // Key-In
				{
				//
					JobDataList->Start("B8_VCR_ReadingFail");
				}
				else                                                        // Pass
				{
					String sVCRID ="FAIL";// Reading Fail & Pass
					String sResult = "4";
					String sData2 = DMCIMComm->GlassData["H_PANELID"] + "," +
									DMCIMComm->GlassData["CST_SEQNO"] + "," +
									DMCIMComm->GlassData["SLOT_SEQNO"] + ",1," + sResult;

					//DMCIMComm->FireEvent("VCR_EVENT_REPORT",sVCRID,sData2);	// 180402 fixed by james
				}

				Data->Inc();
			}
		break;

		case 9 :
			if( JobDataList->GetState("B8_VCR_ReadingFail") != jbsNone ) break;

			Data->Seq = 11;
		break;

		case 10 :
		{
			String sVCRID =	m_sVCRID;
			String sVCRResult = "";
			String sHostGlassID = DMCIMComm->GlassData["H_PANELID"];
			if( sVCRID == sHostGlassID )// Reading OK  : VCR_RESULT Value ?????
			{
				sVCRResult = "0";
				String sData2 = DMCIMComm->GlassData["H_PANELID"] + "," +
								DMCIMComm->GlassData["CST_SEQNO"] + "," +
								DMCIMComm->GlassData["SLOT_SEQNO"] + ",0," + sVCRResult;

				//DMCIMComm->FireEvent("VCR_EVENT_REPORT",sVCRID,sData2);	// 180402 fixed by james
//				JobDataList->Start("B8_VCR_Mismatch");
			}
			else
			{
				// Reading OK & Mismatch

				//jeonjaehoon 20180109 : VCR modify (key in mode : reading ok, host id <-> reading ID mismatch )
				if( PosData->GetAttribute("DATASECTION|VCR", "READ_FAIL_OPTION", "Value") == "1" ) // Key-In
				{
					JobDataList->Start("VCR_KeyIn_Mismatch");
				}
				else
				{
					String sResult = "1";

					String sData2 = DMCIMComm->GlassData["H_PANELID"] + "," +
									DMCIMComm->GlassData["CST_SEQNO"] + "," +
									DMCIMComm->GlassData["SLOT_SEQNO"] + ",1," + sResult;

					//DMCIMComm->FireEvent("VCR_EVENT_REPORT",sVCRID,sData2);	// 180402 fixed by james
                }
			}
			Data->Inc();
//			KeyInFinished = false;
//    		PostMessage(MainForm->Handle , UM_VCR_KEYIN , 0 , 0);
//    		LogEqp->AddLog("[CHECK] VCR Key in mode")  ;
//    		Data->Seq = 9;
		}
		break;

		case 11 :
//			if( JobDataList->GetState("B8_VCR_Mismatch") != jbsNone ) break;
			//jeonjaehoon 20180118 : VCR modify (VCR_KeyIn_Mismatch & TimeOut)
			if( JobDataList->GetState("VCR_KeyIn_Mismatch") != jbsNone ) break;

			if ( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
    		JobDataList->Start("MoveLinearAll");
			LogEqp->AddLog("[CMD] Linear motor move")  ;
    		Data->Inc();
		break;

		case 12 :
			if ( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
			RunData->Save();
			HWEngine->OnOff["VCR_ILLUMINATOR_POWER"] = ioOff;
    		LogEqp->AddLog("[CMD] VCR illuminator OFF");
			LogEqp->AddLog("[END] VCR Read ------------");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _AutoMeasure::GetBLData(int Head, String gname)
{
	TiXmlElement*  GeneralNode = PPID->GetNode("DATASECTION|GROUP|POSITION");

	SUB_OPTION[Head].bl_use = false;

	GeneralNode = GeneralNode->FirstChildElement() ;
	while (GeneralNode != NULL)
	{
		String BLIO = GeneralNode->Attribute("BLIO");
		if( gname == GeneralNode->Attribute("Name") && BLIO != "")
		{
            String rname = ExtractFileName(PPID->FileName());
			rname =  rname.SubString(0,rname.Pos(".")-1);

			SUB_OPTION[Head].blrname = rname;
			SUB_OPTION[Head].blgname = gname;
			SUB_OPTION[Head].blpname = "1";
			SUB_OPTION[Head].blio = StrToIntDef(GeneralNode->Attribute("BLIO"),0);
			SUB_OPTION[Head].bl_use = true;
			break;
		}

		GeneralNode = GeneralNode->NextSiblingElement();
	}
}
//---------------------------------------------------------------------------

void _AutoMeasure::GetTSData(int Head, String gname)
{
	TiXmlElement*  GeneralNode = PPID->GetNode("DATASECTION|GROUP|POSITION");

	SUB_OPTION[Head].ts_use = false;

	GeneralNode = GeneralNode->FirstChildElement() ;
	while (GeneralNode != NULL)
	{
		if( gname == GeneralNode->Attribute("Name") && GeneralNode->Attribute("TEMP") != "")
		{
			SUB_OPTION[Head].ts_use = true;
			SUB_OPTION[Head].tstype = GeneralNode->Attribute("HCTYPE");
			break;

		}
		GeneralNode = GeneralNode->NextSiblingElement();
	}

}
//---------------------------------------------------------------------------

void _AutoMeasure::SetNaviTEGStatus(String gname, String status)
{
	S_TEG_POS* tegpos;

    int i = 0;

	while( i < s_StageNavi.GlassTegPos->Count )
	{
		tegpos = (S_TEG_POS*)s_StageNavi.GlassTegPos->Items[i];

        if( tegpos->TegName == gname )
        {
            if( status == "RunReady" )
            {
                tegpos->RunReady = true;
                tegpos->RunDone  = false;
                tegpos->RunMeawaite = false;
			}
            else if( status == "RunDone" )
            {
                tegpos->RunReady = false;
				tegpos->RunDone  = true;
                tegpos->RunMeawaite = false;
            }
            else if( status == "RunMeawaite" )
            {
                tegpos->RunReady = false;
				tegpos->RunDone  = false;
                tegpos->RunMeawaite = true;
            }
            break;
        }
        ++i;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::MeasureDark(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			Data->Seq = 100;
			RunData->RunData["MEA1"]["BACKLIGHT"] = "";
			RunData->RunData["MEA2"]["BACKLIGHT"] = "";
			RunData->RunData["MEA3"]["BACKLIGHT"] = "";
			RunData->RunData["MEA4"]["BACKLIGHT"] = "";

			RunData->RunData["MEA1"]["TEMP"] = "";
			RunData->RunData["MEA2"]["TEMP"] = "";
			RunData->RunData["MEA3"]["TEMP"] = "";
			RunData->RunData["MEA4"]["TEMP"] = "";
			break;

		case 100:
			AutoTester->UseHead1 = MeasureData.FLUse;
			AutoTester->UseHead2 = MeasureData.FRUse;
			AutoTester->UseHead3 = MeasureData.RLUse;
			AutoTester->UseHead4 = MeasureData.RRUse;

			AutoTester->MeaType = PPID->SubSite["MEA_TYPE"];
    		AutoTester->MeaType = AutoTester->MeaType.SubString(1, 2);

    		if (RunData->RunData["RUN"]["MODE"] == "AUTO" || Data->Variable["Tester"] == "TRUE")
    		{
//    			if( MeasureData.FLUse == true )
//    			{
//    				SetNaviTEGStatus(RunData->RunData["MEA1"]["GROUP"], "RunMeawaite");
//				}
//    			if( MeasureData.FRUse == true )
//    			{
//    				SetNaviTEGStatus(RunData->RunData["MEA2"]["GROUP"], "RunMeawaite");
//				}
//    			if( MeasureData.RLUse == true )
//    			{
//    				SetNaviTEGStatus(RunData->RunData["MEA3"]["GROUP"], "RunMeawaite");
//    			}
//    			if( MeasureData.RRUse == true )
//    			{
//    				SetNaviTEGStatus(RunData->RunData["MEA4"]["GROUP"], "RunMeawaite");
//    			}

				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterMEA");
				}
				else
				{
					JobDataList->Start("TesterMEA");
				}
    		}
    		Data->Seq++;
			break;

		case 101 :
			if ( JobDataList->GetState("TCPIP_TesterMEA") != jbsNone ) break;
			if ( JobDataList->GetState("TesterMEA") != jbsNone ) break;

//    		if( MeasureData.FLUse == true )
//    		{
//    			SetNaviTEGStatus(RunData->RunData["MEA1"]["GROUP"], "RunDone");
//    		}
//    		if( MeasureData.FRUse == true )
//    		{
//    			SetNaviTEGStatus(RunData->RunData["MEA2"]["GROUP"], "RunDone");
//    		}
//    		if( MeasureData.RLUse == true )
//    		{
//    			SetNaviTEGStatus(RunData->RunData["MEA3"]["GROUP"], "RunDone");
//    		}
//    		if( MeasureData.RRUse == true )
//    		{
//    			SetNaviTEGStatus(RunData->RunData["MEA4"]["GROUP"], "RunDone");
//			}

			Data->Seq =900 ;
			break;

		case 900:
			Data->Stop();
			break;
	}

}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::MeasureBL(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			Data->Seq = 100;
			RunData->RunData["MEA1"]["BACKLIGHT"] = "";
			RunData->RunData["MEA2"]["BACKLIGHT"] = "";
			RunData->RunData["MEA3"]["BACKLIGHT"] = "";
			RunData->RunData["MEA4"]["BACKLIGHT"] = "";

			RunData->RunData["MEA1"]["TEMP"] = "";
			RunData->RunData["MEA2"]["TEMP"] = "";
			RunData->RunData["MEA3"]["TEMP"] = "";
			RunData->RunData["MEA4"]["TEMP"] = "";
			break;

		case 100:
			for( int i = 0; i < MAX_HEAD; i++ )
			{
				SUB_OPTION[i].bl_use = false;
			}

			if( UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE" )
			{
				GetBLData(FL_HEAD, RunData->RunData["MEA1"]["GROUP"]);
			}

			if( UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE" )
			{
				GetBLData(FR_HEAD, RunData->RunData["MEA2"]["GROUP"]);
			}

			if( UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE" )
			{
				GetBLData(RL_HEAD, RunData->RunData["MEA34"]["GROUP"]);
			}

			if( UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE" )
			{
				GetBLData(RR_HEAD, RunData->RunData["MEA4"]["GROUP"]);
			}

			if( PPID->SubSite["BL"] == "True" )
			{
				bool bluse = false;

				for( int i = 0; i < MAX_HEAD; i++ )
				{
					if( SUB_OPTION[i].bl_use == true )
					{
						bluse = true;
					}
				}

				if( bluse == true )
				{
					Data->Seq++;
					break;
				}
				else
				{
					Data->Seq = 900;
				}
			}
			else
			{
				Data->Seq = 900;
			}
			break;

		case 101:

			FLBLUse= false;
			FRBLUse= false;
			RLBLUse= false;
			RRBLUse= false;

			LogEqp->AddLog("Measure BL" );

			BLSeq->RECIPE_NAME = SUB_OPTION[FL_HEAD].blrname;

			if( MeasureData.FLUse == true && SUB_OPTION[FL_HEAD].bl_use )
			{
				BLSeq->BL_MEA[FL_HEAD]->RECIPE_NAME = SUB_OPTION[FL_HEAD].blrname;
				BLSeq->BL_MEA[FL_HEAD]->IO_NAME     = SUB_OPTION[FL_HEAD].blio;
				BLSeq->BL_MEA[FL_HEAD]->MEA_ENG	    = SUB_OPTION[FL_HEAD].blnit;
				BLSeq->BL_MEA[FL_HEAD]->GROUPNAME   = SUB_OPTION[FL_HEAD].blgname;
				BLSeq->BL_MEA[FL_HEAD]->PAD_NAME	= SUB_OPTION[FL_HEAD].blpname;
				FLBLUse = true;
				LogEqp->AddLog("FL BL Enabled");
			}
			if( MeasureData.FRUse == true && SUB_OPTION[FR_HEAD].bl_use )
			{
				BLSeq->BL_MEA[FR_HEAD]->RECIPE_NAME = SUB_OPTION[FR_HEAD].blrname;
				BLSeq->BL_MEA[FR_HEAD]->IO_NAME     = SUB_OPTION[FR_HEAD].blio;
				BLSeq->BL_MEA[FR_HEAD]->MEA_ENG	    = SUB_OPTION[FR_HEAD].blnit;
				BLSeq->BL_MEA[FR_HEAD]->GROUPNAME   = SUB_OPTION[FR_HEAD].blgname;
				BLSeq->BL_MEA[FR_HEAD]->PAD_NAME	= SUB_OPTION[FR_HEAD].blpname;
				LogEqp->AddLog("FR BL Enabled");
				FRBLUse = true;
			}
			if( MeasureData.RLUse == true && SUB_OPTION[RL_HEAD].bl_use )
			{
				BLSeq->BL_MEA[RL_HEAD]->RECIPE_NAME = SUB_OPTION[RL_HEAD].blrname;
				BLSeq->BL_MEA[RL_HEAD]->IO_NAME     = SUB_OPTION[RL_HEAD].blio;
				BLSeq->BL_MEA[RL_HEAD]->MEA_ENG	    = SUB_OPTION[RL_HEAD].blnit;
				BLSeq->BL_MEA[RL_HEAD]->GROUPNAME   = SUB_OPTION[RL_HEAD].blgname;
				BLSeq->BL_MEA[RL_HEAD]->PAD_NAME	= SUB_OPTION[RL_HEAD].blpname;
				LogEqp->AddLog("RL BL Enabled");
				RLBLUse = true;
			}
			if( MeasureData.RRUse == true && SUB_OPTION[RR_HEAD].bl_use )
			{
				BLSeq->BL_MEA[RR_HEAD]->RECIPE_NAME = SUB_OPTION[RR_HEAD].blrname;
				BLSeq->BL_MEA[RR_HEAD]->IO_NAME     = SUB_OPTION[RR_HEAD].blio;
				BLSeq->BL_MEA[RR_HEAD]->MEA_ENG	    = SUB_OPTION[RR_HEAD].blnit;
				BLSeq->BL_MEA[RR_HEAD]->GROUPNAME   = SUB_OPTION[RR_HEAD].blgname;
				BLSeq->BL_MEA[RR_HEAD]->PAD_NAME	= SUB_OPTION[RR_HEAD].blpname;
				LogEqp->AddLog("RR BL Enabled");
				RRBLUse = true;
			}

			PPID->GetBLEnableValue(BLValueList);
			LBTSIndex =0;

			Data->Seq++;
		break;

		case 102 :
		{
			if (LBTSIndex >= BLValueList->Count)
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("BL Seq finished");
				break;
			}

			if (FLBLUse == false && FRBLUse == false && RLBLUse == false && RRBLUse == false)
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("BL unselected ");
				break;
			}

			if (BLValueList->Count <= 0 )
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("BL Value not enabled ");
				break;
			}

			int BLNit = StrToInt(BLValueList->Strings[LBTSIndex]);

			LogEqp->AddLog("BL Value  - No : " + IntToStr(LBTSIndex+1) + " Nit : " + IntToStr(BLNit) );

			if (FLBLUse == true)
			{
				BLSeq->BL_MEA[FL_HEAD]->MEA_ENG	    = BLNit;
				BLSeq->BL_MEA[FL_HEAD]->IO_NAME     = SUB_OPTION[FL_HEAD].blio;

				RunData->RunData["MEA1"]["BACKLIGHT"]  =  BLValueList->Strings[LBTSIndex] ;
				JobDataList->Start("FL_BLMEA");
			}
			if (FRBLUse == true)
			{
				BLSeq->BL_MEA[FR_HEAD]->MEA_ENG	    = BLNit;
				BLSeq->BL_MEA[FR_HEAD]->IO_NAME     = SUB_OPTION[FR_HEAD].blio;
				RunData->RunData["MEA2"]["BACKLIGHT"] = BLValueList->Strings[LBTSIndex]  ;
				JobDataList->Start("FR_BLMEA");
			}
			if (RLBLUse == true)
			{
				BLSeq->BL_MEA[RL_HEAD]->MEA_ENG	    = BLNit;
				BLSeq->BL_MEA[RL_HEAD]->IO_NAME     = SUB_OPTION[RL_HEAD].blio;

				RunData->RunData["MEA3"]["BACKLIGHT"] = BLValueList->Strings[LBTSIndex] ;
				JobDataList->Start("RL_BLMEA");
			}
			if (RRBLUse == true)
			{
				BLSeq->BL_MEA[RR_HEAD]->MEA_ENG	    = BLNit;
				BLSeq->BL_MEA[RR_HEAD]->IO_NAME     = SUB_OPTION[RR_HEAD].blio;
				RunData->RunData["MEA4"]["BACKLIGHT"] = BLValueList->Strings[LBTSIndex] ;
				JobDataList->Start("RR_BLMEA");
			}

			Data->Seq = 200;
			break;
		}

		case 200 :
			if( JobDataList->GetState("FL_BLMEA") != jbsNone ) break;
			if( JobDataList->GetState("FR_BLMEA") != jbsNone ) break;
			if( JobDataList->GetState("RL_BLMEA") != jbsNone ) break;
			if( JobDataList->GetState("RR_BLMEA") != jbsNone ) break;
			Data->Seq++;
			break;

		case 201 :

			AutoTester->UseHead1 = MeasureData.FLUse;
			AutoTester->UseHead2 = MeasureData.FRUse;
			AutoTester->UseHead3 = MeasureData.RLUse;
			AutoTester->UseHead4 = MeasureData.RRUse;

    		AutoTester->MeaType = PPID->SubSite["MEA_TYPE"];
    		AutoTester->MeaType = AutoTester->MeaType.SubString(1, 2);


    		if (RunData->RunData["RUN"]["MODE"] == "AUTO" || Data->Variable["Tester"] == "TRUE")
			{
				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterMEA");
				}
				else
				{
					JobDataList->Start("TesterMEA");
				}
    		}
    		Data->Seq++;
			break;

		case 202 :
			if ( JobDataList->GetState("TCPIP_TesterMEA") != jbsNone ) break;
			if ( JobDataList->GetState("TesterMEA") != jbsNone ) break;

			Data->Seq ++ ;
			break;

		case 203 :
			if( SUB_OPTION[FL_HEAD].bl_use == true )
			{
				 JobDataList->Start("FL_BLMEASTOP");
			}
			if( SUB_OPTION[FR_HEAD].bl_use == true )
			{
				JobDataList->Start("FR_BLMEASTOP");
			}
			if( SUB_OPTION[RL_HEAD].bl_use == true )
			{
				JobDataList->Start("RL_BLMEASTOP");
			}
			if( SUB_OPTION[RR_HEAD].bl_use == true )
			{
				JobDataList->Start("RR_BLMEASTOP");
			}

			RunData->RunData["MEA1"]["BACKLIGHT"]  = "" ;
			RunData->RunData["MEA2"]["BACKLIGHT"]  = "" ;
			RunData->RunData["MEA3"]["BACKLIGHT"]  = "" ;
			RunData->RunData["MEA4"]["BACKLIGHT"]  = "" ;

			Data->Seq++;
			break;

		case 204 :
			 if( JobDataList->GetState("FL_BLMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("FR_BLMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RL_BLMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RR_BLMEASTOP") != jbsNone ) break;

			 LBTSIndex++;
			 Data->Seq = 102;
			break;

		case 900:
			Data->Stop();
			RunData->RunData["MEA1"]["BACKLIGHT"]  = "" ;
			RunData->RunData["MEA2"]["BACKLIGHT"]  = "" ;
			RunData->RunData["MEA3"]["BACKLIGHT"]  = "" ;
			RunData->RunData["MEA4"]["BACKLIGHT"]  = "" ;

			RunData->RunData["RUN"]["MEA TYPE"] = "";

			LogEqp->AddLog("Measure BL - finished" );

			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::MeasureTemp(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			Data->Seq = 100;

			RunData->RunData["MEA1"]["TEMP"] = "";
			RunData->RunData["MEA2"]["TEMP"] = "";
			RunData->RunData["MEA3"]["TEMP"] = "";
			RunData->RunData["MEA4"]["TEMP"] = "";
			RunData->RunData["RUN"]["MEA TYPE"]  =  "TS" ;
			break;

		case 100:
				for( int i =0; i < MAX_HEAD; i++ )
				{
					SUB_OPTION[i].ts_use = false;
				}

				if( UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE" )
				{
					GetTSData(FL_HEAD, RunData->RunData["MEA1"]["GROUP"]);
				}

				if( UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE" )
				{
					GetTSData(FR_HEAD, RunData->RunData["MEA2"]["GROUP"]);
				}

				if( UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE" )
				{
					GetTSData(RL_HEAD, RunData->RunData["MEA3"]["GROUP"]);
				}

				if( UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE" )
				{
					GetTSData(RR_HEAD, RunData->RunData["MEA4"]["GROUP"]);
				}

				if( PPID->SubSite["TEMP"] == "True" )
				{
					bool tsuse = false;

					for( int i = 0; i < MAX_HEAD; i++ )
					{
						if( SUB_OPTION[i].ts_use == true )
						{
							tsuse = true;
						}
					}

					if( tsuse == true )
					{
						Data->Seq++;
						break;
					}
					else
					{
						Data->Seq = 900;
                    }
				}
				else
				{
					Data->Seq = 900;
				}
		break;

		case 101 :
			FLTSUse = false;
			FRTSUse = false;
			RLTSUse = false;
			RRTSUse = false;

			LogEqp->AddLog("Measure Temp" );

			if( MeasureData.FLUse == true && SUB_OPTION[FL_HEAD].ts_use )
			{
				HCSeq[FL_HEAD]->TargetTemp = SUB_OPTION[FL_HEAD].tstemp;
				HCSeq[FL_HEAD]->HCType     = SUB_OPTION[FL_HEAD].tstype;
				FLTSUse = true;
				LogEqp->AddLog("FL TS Enabled");
			}
			if( MeasureData.FRUse == true && SUB_OPTION[FR_HEAD].ts_use )
			{
				HCSeq[FR_HEAD]->TargetTemp = SUB_OPTION[FR_HEAD].tstemp;
				HCSeq[FR_HEAD]->HCType     = SUB_OPTION[FR_HEAD].tstype;
				FRTSUse = true;
				LogEqp->AddLog("FR TS Enabled");
			}
			if( MeasureData.RLUse == true && SUB_OPTION[RL_HEAD].ts_use )
			{
				HCSeq[RL_HEAD]->TargetTemp = SUB_OPTION[RL_HEAD].tstemp;
				HCSeq[RL_HEAD]->HCType     = SUB_OPTION[RL_HEAD].tstype;
				RLTSUse = true;
				LogEqp->AddLog("RL TS Enabled");
			}
			if( MeasureData.RRUse == true && SUB_OPTION[RR_HEAD].ts_use )
			{
				HCSeq[RR_HEAD]->TargetTemp = SUB_OPTION[RR_HEAD].tstemp;
				HCSeq[RR_HEAD]->HCType     = SUB_OPTION[RR_HEAD].tstype;
				RRTSUse = true;
				LogEqp->AddLog("RR TS Enabled");
			}

			Data->Seq++;

			PPID->GetTSEnableValue(TempValueList);
			LBTSIndex =0;

		break;

		case 102:
		{
			if (LBTSIndex >= TempValueList->Count)
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("TS Seq finished");
				break;
			}

			if (FLTSUse == false && FRTSUse == false && RLTSUse == false && RRTSUse == false)
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("TS unselected ");
				break;
			}

			if (TempValueList->Count <= 0 )
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("TS Value int not enabled ");
				break;
			}

			float TempValue = StrToInt(TempValueList->Strings[LBTSIndex]);

			LogEqp->AddLog("Temp Value  - No : " + IntToStr(LBTSIndex+1) + " Temp : " + FloatToStr(TempValue) );

			if (FLTSUse == true)
			{
				HCSeq[FL_HEAD]->TargetTemp = TempValue;

				JobDataList->Start("FL_HCMEA");
				RunData->RunData["MEA1"]["TEMP"]
					= TempValueList->Strings[LBTSIndex] ;

			}
			if (FRTSUse == true)
			{
				HCSeq[FR_HEAD]->TargetTemp = TempValue;

				JobDataList->Start("FR_HCMEA");
				RunData->RunData["MEA2"]["TEMP"]
					= TempValueList->Strings[LBTSIndex] ;

			}
			if (RLTSUse == true)
			{
				HCSeq[RL_HEAD]->TargetTemp = TempValue;

				JobDataList->Start("RL_HCMEA");

				RunData->RunData["MEA3"]["TEMP"]
					= TempValueList->Strings[LBTSIndex];

			}
			if (RRTSUse == true)
			{
				HCSeq[RR_HEAD]->TargetTemp = TempValue;

				JobDataList->Start("RR_HCMEA");
				RunData->RunData["MEA4"]["TEMP"]
					= TempValueList->Strings[LBTSIndex];
			}

			Data->Seq = 200;
			break;
		}
		case 200 :
			if( JobDataList->GetState("FL_HCMEA") != jbsNone ) break;
			if( JobDataList->GetState("FR_HCMEA") != jbsNone ) break;
			if( JobDataList->GetState("RL_HCMEA") != jbsNone ) break;
			if( JobDataList->GetState("RR_HCMEA") != jbsNone ) break;

			Data->Seq++;
		break;


		case 201 :
			Data->Seq++  ;
			break;

		case 202 :
		{
			AutoTester->UseHead1 = MeasureData.FLUse;
			AutoTester->UseHead2 = MeasureData.FRUse;
			AutoTester->UseHead3 = MeasureData.RLUse;
			AutoTester->UseHead4 = MeasureData.RRUse;

			AutoTester->MeaType = PPID->SubSite["MEA_TYPE"];
			AutoTester->MeaType = AutoTester->MeaType.SubString(1, 2);

			String sMeaType = AutoTester->MeaType;
			sMeaType = "5" + IntToStr(LBTSIndex);
//			sMeaType = sMeaType.SubString(4, 5);
			AutoTester->sMEA_DATA.Item = sMeaType;

//			AutoTester->MeaType = AutoTester->MeaType + "_5" + IntToStr(LBTSIndex);
//			AutoTester->MeaType = AutoTester->MeaType.SubString(4, 5);
//			AutoTester->sMEA_DATA.Item = AutoTester->MeaType;

			if (RunData->RunData["RUN"]["MODE"] == "AUTO" || Data->Variable["Tester"] == "TRUE")
			{
				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterMEA");
				}
				else
				{
					JobDataList->Start("TesterMEA");
				}
			}
			Data->Seq++;
			break;
		}

		case 203 :
			if ( JobDataList->GetState("TCPIP_TesterMEA") != jbsNone ) break;
			if ( JobDataList->GetState("TesterMEA") != jbsNone ) break;

			Data->Seq ++ ;
			break;

		case 204 :

			if( PPID->SubSite["TEMP"] == "True" )
			{
				if( SUB_OPTION[FL_HEAD].ts_use == true )
				{
					JobDataList->Start("FL_HCMEASTOP");
				}
				if( SUB_OPTION[FR_HEAD].ts_use == true )
				{
					JobDataList->Start("FR_HCMEASTOP");
				}
				if( SUB_OPTION[RL_HEAD].ts_use == true )
				{
					JobDataList->Start("RL_HCMEASTOP");
				}
				if( SUB_OPTION[RR_HEAD].ts_use == true )
				{
					JobDataList->Start("RR_HCMEASTOP");
				}
				Data->Seq++;
			}
			else
			{
				Data->Seq++;
			}
		break;

		case 205 :
			 if( JobDataList->GetState("FL_HCMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("FR_HCMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RL_HCMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RR_HCMEASTOP") != jbsNone ) break;

			 Data->Seq = 102;
			 LBTSIndex++;
		break;

		case 900:
			Data->Stop();
			RunData->RunData["MEA1"]["TEMP"] = "";
			RunData->RunData["MEA2"]["TEMP"] = "";
			RunData->RunData["MEA3"]["TEMP"] = "";
			RunData->RunData["MEA4"]["TEMP"] = "";
			RunData->RunData["RUN"]["MEA TYPE"]  =  "" ;

			LogEqp->AddLog("Measure Temp - finished" );
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::MeasureMulti(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			Data->Seq = 100;
			RunData->RunData["MEA1"]["TOPLIGHT"] = "";
			RunData->RunData["MEA2"]["TOPLIGHT"] = "";
			RunData->RunData["MEA3"]["TOPLIGHT"] = "";
			RunData->RunData["MEA4"]["TOPLIGHT"] = "";

			RunData->RunData["MEA1"]["TEMP"] = "";
			RunData->RunData["MEA2"]["TEMP"] = "";
			RunData->RunData["MEA3"]["TEMP"] = "";
			RunData->RunData["MEA4"]["TEMP"] = "";

			RunData->RunData["RUN"]["MEA TYPE"]  =  "MULTI" ;
			break;

		case 100:
				for( int i =0; i < MAX_HEAD; i++ )
				{
					SUB_OPTION[i].ts_use = false;
				}

				if( UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE" )
				{
					GetTSData(FL_HEAD, RunData->RunData["MEA1"]["GROUP"]);
				}

				if( UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE" )
    			{
					GetTSData(FR_HEAD, RunData->RunData["MEA2"]["GROUP"]);
				}

				if( UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE" )
				{
					GetTSData(RL_HEAD, RunData->RunData["MEA3"]["GROUP"]);
				}

				if( UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE" )
				{
					GetTSData(RR_HEAD, RunData->RunData["MEA4"]["GROUP"]);
				}

				if( PPID->SubSite["MULTI"] == "True" )
				{
					bool tsuse = false;

					for( int i = 0; i < MAX_HEAD; i++ )
					{
						if( SUB_OPTION[i].ts_use == true )
						{
							tsuse = true;
						}
					}

					if( tsuse == true )
					{
						LBTSIndex =0;
						Data->Seq++;
						break;
					}
					else
					{
						Data->Seq = 900;
                    }
				}
				else
				{
					Data->Seq = 900;
				}
		break;

		case 101:
			PPID->GetMultiEnableValue( TLValueList , TempValueList);
			LBTSIndex =0;
			LogEqp->AddLog("Measure Multi" );
			Data->Seq++;

//			for( int i = 0; i < MAX_HEAD; i++ )
//			{
//				SUB_OPTION[i].tl_use = false;
//			}
//
//			if( UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE" )
//			{
//				GetBLData(FL_HEAD, RunData->RunData["MEA1"]["GROUP"]);
//			}
//
//			if( UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE" )
//			{
//				GetBLData(FR_HEAD, RunData->RunData["MEA2"]["GROUP"]);
//			}
//
//			if( UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE" )
//			{
//				GetBLData(RL_HEAD, RunData->RunData["MEA3"]["GROUP"]);
//			}
//
//			if( UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE" )
//			{
//				GetBLData(RR_HEAD, RunData->RunData["MEA4"]["GROUP"]);
//			}
//
//			if( PPID->SubSite["MULTI"] == "True" )
//			{
//				bool tluse = false;
//
//				for( int i = 0; i < MAX_HEAD; i++ )
//				{
//					if( SUB_OPTION[i].tl_use == true )
//					{
//						tluse = true;
//					}
//				}
//
//				if( tluse == true )
//				{
//					Data->Seq++;
//					PPID->GetMultiEnableValue( TLValueList , TempValueList);
//					LBTSIndex =0;
//          			LogEqp->AddLog("Measure Multi" );
//					break;
//				}
//				else
//				{
//					Data->Seq = 900;
//				}
//			}
//			else
//			{
//				Data->Seq = 900;
//			}
			break;

		case 102 :
		{
			// 둘중 하나라도 안걸리면 종료??????
			if (LBTSIndex >= TLValueList->Count)
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("TL/Temp Seq finished");
				break;
			}

			if (TLValueList->Count <= 0 )
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("TL/Temp Value not enabled ");
				break;
			}

			int TLNit = StrToInt(TLValueList->Strings[LBTSIndex]);
			float TempValue = StrToInt(TempValueList->Strings[LBTSIndex]);

			LogEqp->AddLog("TL Value  - No : " + IntToStr(LBTSIndex+1) + " Nit : " + IntToStr(TLNit) );
			LogEqp->AddLog("Temp Value  - No : " + IntToStr(LBTSIndex+1) + " Temp : " + FloatToStr(TempValue) );


			if( MeasureData.FLUse == true  )
			{
				if ( SUB_OPTION[FL_HEAD].ts_use )
				{
					HCSeq[FL_HEAD]->TargetTemp = TempValue;
					HCSeq[FL_HEAD]->HCType     = SUB_OPTION[FL_HEAD].tstype;
					RunData->RunData["MEA1"]["TEMP"]  =  FloatToStr(TempValue);
					JobDataList->Start("FL_HCMEA");

					TLSeq[FL_HEAD]->RUN_TYPE = e_RUN_NIT;
					TLSeq[FL_HEAD]->NOW_ENG = TLNit;
					TLSeq[FL_HEAD]->WL = "WHITE";

					RunData->RunData["MEA1"]["TOPLIGHT"]  =  IntToStr(TLNit) ;
					JobDataList->Start("FL_TLMEA");
					LogEqp->AddLog("FL TL/TEMP Run");

				}
			}
			if( MeasureData.FRUse == true  )
			{

				if ( SUB_OPTION[FR_HEAD].ts_use )
				{
					HCSeq[FR_HEAD]->TargetTemp = TempValue;
					HCSeq[FR_HEAD]->HCType     = SUB_OPTION[FR_HEAD].tstype;
					RunData->RunData["MEA2"]["TEMP"]  =  FloatToStr(TempValue);
					JobDataList->Start("FR_HCMEA");

					TLSeq[FR_HEAD]->RUN_TYPE = e_RUN_NIT;
					TLSeq[FR_HEAD]->NOW_ENG = TLNit;
					TLSeq[FR_HEAD]->WL = "WHITE";

					RunData->RunData["MEA2"]["TOPLIGHT"]  =  IntToStr(TLNit) ;
					JobDataList->Start("FR_TLMEA");
					LogEqp->AddLog("FR TL/TEMP Run");

                }
			}
			if( MeasureData.RLUse == true  )
			{
				if ( SUB_OPTION[RL_HEAD].ts_use )
				{
					HCSeq[RL_HEAD]->TargetTemp = TempValue;
					HCSeq[RL_HEAD]->HCType     = SUB_OPTION[RL_HEAD].tstype;
					RunData->RunData["MEA3"]["TEMP"]  =  FloatToStr(TempValue);
					JobDataList->Start("RL_HCMEA");

					TLSeq[RL_HEAD]->RUN_TYPE = e_RUN_NIT;
					TLSeq[RL_HEAD]->NOW_ENG = TLNit;
					TLSeq[RL_HEAD]->WL = "WHITE";

					RunData->RunData["MEA3"]["TOPLIGHT"]  =  IntToStr(TLNit) ;
					JobDataList->Start("RL_TLMEA");
					LogEqp->AddLog("RL TL/TEMP Run");

				}
			}
			if( MeasureData.RRUse == true  )
			{
				if ( SUB_OPTION[RR_HEAD].ts_use )
				{
					HCSeq[RR_HEAD]->TargetTemp = TempValue;
					HCSeq[RR_HEAD]->HCType     = SUB_OPTION[RR_HEAD].tstype;
					RunData->RunData["MEA4"]["TEMP"]  =  FloatToStr(TempValue);
					JobDataList->Start("RR_HCMEA");

					TLSeq[RR_HEAD]->RUN_TYPE = e_RUN_NIT;
					TLSeq[RR_HEAD]->NOW_ENG = TLNit;
					TLSeq[RR_HEAD]->WL = "WHITE";

					RunData->RunData["MEA4"]["TOPLIGHT"]  =  IntToStr(TLNit) ;
					JobDataList->Start("RR_TLMEA");
					LogEqp->AddLog("RR TL/TEMP Run");

				}
			}

			Data->Seq++;
		}
		break;

		case 103 :
			Data->Seq++;
		break;

		case 104:
			Data->Seq = 200;
			break;

		case 200:
			if( JobDataList->GetState("FL_HCMEA") != jbsNone ) break;
			if( JobDataList->GetState("FR_HCMEA") != jbsNone ) break;
			if( JobDataList->GetState("RL_HCMEA") != jbsNone ) break;
			if( JobDataList->GetState("RR_HCMEA") != jbsNone ) break;

			if( JobDataList->GetState("FL_TLMEA") != jbsNone ) break;
			if( JobDataList->GetState("FR_TLMEA") != jbsNone ) break;
			if( JobDataList->GetState("RL_TLMEA") != jbsNone ) break;
			if( JobDataList->GetState("RR_TLMEA") != jbsNone ) break;

			Data->Seq++;
		break;

		case 201 :
		{
			AutoTester->UseHead1 = MeasureData.FLUse;
			AutoTester->UseHead2 = MeasureData.FRUse;
			AutoTester->UseHead3 = MeasureData.RLUse;
			AutoTester->UseHead4 = MeasureData.RRUse;

			AutoTester->MeaType = PPID->SubSite["MEA_TYPE"];
			AutoTester->MeaType = AutoTester->MeaType.SubString(1, 2);
			String sMeaType = AutoTester->MeaType;
			sMeaType = "7" + IntToStr(LBTSIndex);
//			sMeaType = sMeaType.SubString(4, 5);
			AutoTester->sMEA_DATA.Item = sMeaType;

			if (RunData->RunData["RUN"]["MODE"] == "AUTO" || Data->Variable["Tester"] == "TRUE")
			{
				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterMEA");
				}
				else
				{
					JobDataList->Start("TesterMEA");
				}
			}
			Data->Seq++;
		}
		break;

		case 202 :
			if ( JobDataList->GetState("TCPIP_TesterMEA") != jbsNone ) break;
			if ( JobDataList->GetState("TesterMEA") != jbsNone ) break;

			Data->Seq ++ ;
			break;

		case 203 :
			if( PPID->SubSite["MULTI"] == "True" )
			{
				if( SUB_OPTION[FL_HEAD].ts_use == true )
				{
					JobDataList->Start("FL_HCMEASTOP");
				}
				if( SUB_OPTION[FR_HEAD].ts_use == true )
				{
					JobDataList->Start("FR_HCMEASTOP");
				}
				if( SUB_OPTION[RL_HEAD].ts_use == true )
				{
					JobDataList->Start("RL_HCMEASTOP");
				}
				if( SUB_OPTION[RR_HEAD].ts_use == true )
				{
					JobDataList->Start("RR_HCMEASTOP");
				}
				Data->Seq++;
			}
            else
            {
				Data->Seq++;
            }
		break;

		case 204:
			JobDataList->Start("FL_TLMEASTOP");
			JobDataList->Start("FR_TLMEASTOP");
			JobDataList->Start("RL_TLMEASTOP");
			JobDataList->Start("RR_TLMEASTOP");

			RunData->RunData["MEA1"]["TOPLIGHT"]  = "" ;
			RunData->RunData["MEA2"]["TOPLIGHT"]  = "" ;
			RunData->RunData["MEA3"]["TOPLIGHT"]  = "" ;
			RunData->RunData["MEA4"]["TOPLIGHT"]  = "" ;
			Data->Seq++;
			break;

		case 205 :
			 if( JobDataList->GetState("FL_HCMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("FR_HCMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RL_HCMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RR_HCMEASTOP") != jbsNone ) break;
			 Data->Seq++;
			 break;

		case 206:
			 if( JobDataList->GetState("FL_TLMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("FR_TLMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RL_TLMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RR_TLMEASTOP") != jbsNone ) break;
			 Data->Seq = 102;
			 LBTSIndex++;
		break;

		case 900:
			Data->Stop();
			RunData->RunData["MEA1"]["TOPLIGHT"]  = "" ;
			RunData->RunData["MEA2"]["TOPLIGHT"]  = "" ;
			RunData->RunData["MEA3"]["TOPLIGHT"]  = "" ;
			RunData->RunData["MEA4"]["TOPLIGHT"]  = "" ;
			LogEqp->AddLog("Measure Multi - finished" );
			LBTSIndex = 0;
			break;
	}
}
//---------------------------------------------------------------------------

void __fastcall _AutoMeasure::GroupSearch(_JobData *Data)
{
	switch(Data->Seq)
	{
		case 0 :
		{
			LogEqp->AddLog("");
			LogEqp->AddLog("Group search start ----------------");

			JobDataList->Variable["RecipeLoad"]["Name"] =  PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION", "Vision recipe", "Value");
			JobDataList->Start("RecipeLoad");

			Data->Inc();
		}
		break;

		case 1:

			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}

			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			adsMeasure = (TAdvStringGrid *) MeasureGrid;
            Data->Seq = 5;

			// Kevin add : check glass exist
    		if (AutoStage->CheckGlassExist() == false)
			{
				Data->Alarm("2230");
				LogEqp->AddLog("[CHECK] Glass exist check .. NG");
				break;
			}

			SearchRow =1 ;
		break;

		case 5 :
			adsMeasure->Options << goRowSelect;

			if (SearchRow >= adsMeasure->RowCount)
			{
				adsMeasure->Row =  1;
				Data->Seq = 1000 ;
				break;
			}
			Data->Seq = 10;
			adsMeasure->Row =  SearchRow;
		break;

		case 10:

			JobDataList->Start("IlluminatorOn");

			flX = "AVOID" ;
			frX = "AVOID" ;
			fgY = "AVOID" ;
			rlX = "AVOID" ;
			rrX = "AVOID" ;
			rgY = "AVOID" ;

			XPoint = StrToFloat(adsMeasure->Cells[2][SearchRow]) ;
			YPoint = StrToFloat(adsMeasure->Cells[3][SearchRow]) ;

			flX  = XPoint + AutoGlassAlign->FLCenterX;
			fgY  = YPoint + AutoGlassAlign->FLCenterY ;
			Data->Seq++;
		break;

		case 11:
			Data->Seq++;
		break;

		case 12:
			Data->Seq++;
		break;

		case 13:
			if( HWEngine->IsMovingAll() == true ) break;

			JobDataList->Variable["MoveLinearAll"]["FL"] =  flX;
			JobDataList->Variable["MoveLinearAll"]["FR"] =  frX;
			JobDataList->Variable["MoveLinearAll"]["RL"] =  rlX;
			JobDataList->Variable["MoveLinearAll"]["RR"] =  rrX;
			JobDataList->Variable["MoveLinearAll"]["FG"] =  fgY;
			JobDataList->Variable["MoveLinearAll"]["RG"] =  rgY;
			JobDataList->Start("MoveLinearAll");
			Data->Seq++;
		break;

		case 14:
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if (JobDataList->GetState("MoveLinearAll") != jbsNone) break;
			if (JobDataList->GetState("IlluminatorOn") != jbsNone) break;

			JobDataList->Start("FLAutoFocus");

			Data->Seq++;
		break;

		case 15 :
			if( JobDataList->GetState("FLAutoFocus") == jbsRun ) break;
			if( JobDataList->GetState("FRAutoFocus") == jbsRun ) break;
			if( JobDataList->GetState("RLAutoFocus") == jbsRun ) break;
			if( JobDataList->GetState("RRAutoFocus") == jbsRun ) break;

			Data->Seq = 27;
		break;

		case 27 :
			JobDataList->Start("FLGroupSearch");

			Data->Seq++;
		break;

		case 28 :
			if( JobDataList->GetState("FLGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("FRGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("RLGroupSearch") == jbsRun ) break;
			if( JobDataList->GetState("RRGroupSearch") == jbsRun ) break;

			Data->Seq = 40;
		break;

		case 40 :
			XPoint = flX - AutoGlassAlign->FLCenterX ;
			YPoint = fgY - AutoGlassAlign->FLCenterY ;

			if (AutoVision->Mode[cmrFL] == vmsNone)
			{
				XPoint = XPoint + AutoVision->XPos[cmrFL] ;
				YPoint = YPoint + AutoVision->YPos[cmrFL] ;
				adsMeasure->CellProperties[1][SearchRow]->BrushColor = clLime;
				adsMeasure->CellProperties[2][SearchRow]->BrushColor = clLime;
				adsMeasure->CellProperties[3][SearchRow]->BrushColor = clLime;

			}
			else
			{
				adsMeasure->CellProperties[1][SearchRow]->BrushColor = clYellow;
				adsMeasure->CellProperties[2][SearchRow]->BrushColor = clYellow;
				adsMeasure->CellProperties[3][SearchRow]->BrushColor = clYellow;
			}

			adsMeasure->Cells[2][SearchRow] = XPoint;
			adsMeasure->Cells[3][SearchRow] = YPoint;
			adsMeasure->Row =  SearchRow;
			Data->Seq++;
			SearchRow++;
			break;

		case 41:
			Data->Seq = 5;
			break;

		case 1000:
			if( HWEngine->IsMovingAll() == true ) break;
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");
			Data->Inc();
			break;
		case 1001:
			if (JobDataList->GetState("MoveLinearAll") == jbsRun)   break;
			LogEqp->AddLog("Group search finished ----------------");
			Data->Stop();
			adsMeasure->Options >> goRowSelect ;
			adsMeasure->Options << goEditing ;
			break;

	}
}
//---------------------------------------------------------------------------
// BOE X축은 장축
// JJangse 2018.06.21 : MEA-XY Position for Tester.
//void _AutoMeasure::SetGlassOriginPos(float x, float y,String Name)
void _AutoMeasure::SetGlassOriginPos(float x, float y, String Name, String sGroupName )
{
	String sAngle = PPID->GetAttribute("DATASECTION|GENERAL|BASIC" , "Stage angle", "Value") ;
	int iAngle = StrToInt(sAngle);

	float GX, GY;
	GX = GY = 0;

// JJangse 2018.06.21 : MEA-XY Position for Tester.
//	// Kevin & Jangse 기준축 확인 - 옵션처리 필요.
////	if( 기준축 == 장축 )
////	{
////		switch(iAngle)
////		{
////			case 0 : 	// 0'
////				GX = -y;
////				GY = x;
////				break;
////			case 1 :	// 90'
////				GX = -x;
////				GY = -y;
////				break;
////			case 2 :  	// 180'
////				GX = y;
////				GY = -x;
////				break;
////			case 3 :	// 270'
////				GX = x;
////				GY = y;
////				break;
////		}
////	}
////	else if( 기준축이 == 짧은축 )
////	{
//		switch(iAngle)
//		{
//			case 0 : 	// 0'
//				GX = x;
//				GY = y;
//				break;
//			case 1 :	// 90'
//				GX = y;
//				GY = -x;
//				break;
//			case 2 :  	// 180'
//				GX = -x;
//				GY = -y;
//				break;
//			case 3 :	// 270'
//				GX = -y;
//				GY = x;
//				break;
//		}
////	}

	// JJangse 2018.06.21 : MEA-XY Position for Tester.
	GX = x;
	GY = y;
	RunData->RunData[Name]["X"] = GX;
	RunData->RunData[Name]["Y"] = GY;
	LogEqp->AddLog("[SetGlassOriginPos] GX : " + FloatToStr(GX) + ", GY : " + FloatToStr(GY) );

	if(sGroupName == "") return;

	TiXmlElement    *GeneralNode ;

	GeneralNode = PPID->GetNode("DATASECTION|GROUP|GLASS_COORDINATE");

	GeneralNode = GeneralNode->FirstChildElement() ;

	while (GeneralNode != NULL)
	{
		if( GeneralNode->Attribute("Name") == sGroupName )
		{

			RunData->RunData[Name]["X"] = StrToFloatDef( GeneralNode->Attribute("X_Position"), 0 );
			RunData->RunData[Name]["Y"] = StrToFloatDef( GeneralNode->Attribute("Y_Position"), 0 );
			LogEqp->AddLog("[SetGlassOriginPos] Name : " + Name + ", X : " + RunData->RunData[Name]["X"] + ", Y : " + RunData->RunData[Name]["Y"] );
			return;
		}
		GeneralNode = GeneralNode->NextSiblingElement();
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoMeasure::MeasureAllOff(_JobData *Data)
{
	JobDataList->Start("LiftDisable");
	JobDataList->Start("ServoOff");
	JobDataList->Start("IonizerOff");
	JobDataList->Start("MachineLampOff");
	JobDataList->Start("IlluminatorOff");
	JobDataList->Start("VCRIlluminatorOff");

	if( PosData->Value["ETC"]["EFUOption"]["Value"] == "ONOFF" )
	{
		JobDataList->Start("FFUOff");
	}

	Data->Stop();
}
//---------------------------------------------------------------------------
// Kevin CIM VCR B8
void __fastcall _AutoMeasure::B8_VCR_ReadingFail(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("VCR Reading Fail ... Start");
			KeyInFinished = false;
//			TStringList* lstAlarm = new TStringList;
//			AlarmList->FindAlarm("7001",lstAlarm);
//			// ALLV,ALCD,ALID,ALTX
//			String sAlarmData = lstAlarm->Strings[2] + ",5," + lstAlarm->Strings[0] + "," + lstAlarm->Strings[1];
//			DMCIMComm->FireEvent("ALARM_SET","1", sAlarmData);
//			delete lstAlarm;
			JobDataList->Start("BuzzerTowerAlarm");
			Data->Inc();
		}
		break;

		case 1 :
			// UI
			SendMessage(MainForm->Handle , UM_VCR_READING_FAIL , 0 , 0);
			Data->Inc();
		break;

		case 2 :
			if( KeyInFinished )
			{
				LogEqp->AddLog("VCR Reading Fail ... End");
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------
// Kevin CIM VCR B8
void __fastcall _AutoMeasure::B8_VCR_Mismatch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("VCR Reading Fail ... Start");
			KeyInFinished = false;
			TStringList* lstAlarm = new TStringList;
			AlarmList->FindAlarm("7002",lstAlarm);
			AlarmList->AddAlarmList( lstAlarm->Strings[0], lstAlarm->Strings[1], lstAlarm->Strings[2]);
//			if ( DMEcs->Connect ) DMEcs->SendAlarmSet(lstAlarm->Strings[0], lstAlarm->Strings[1]);
			delete lstAlarm;
			JobDataList->Start("BuzzerTowerAlarm");
			Data->Inc();
		}
		break;

		case 1 :
			// UI
			SendMessage(MainForm->Handle , UM_VCR_MISMATCH , 0 , 0);
			Data->Inc();
		break;

		case 2 :
			// if UI Close then end.
			if( KeyInFinished )
			{
				LogEqp->AddLog("VCR Reading Fail ... End");
				Data->Stop();
            }
		break;
	}
}
//---------------------------------------------------------------------------
//jeonjaehoon 20180109 : VCR modify (key in mode : reading ok, host id <-> reading ID mismatch )
void __fastcall _AutoMeasure::VCR_KeyIn_Mismatch(_JobData *Data)
{
	int TimeOut = 0;
	switch( Data->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("VCR KeyIn Reaing Mismatch ... Start");
			KeyInFinished = false;
//			TStringList* lstAlarm = new TStringList;
//			AlarmList->FindAlarm("7001",lstAlarm);
//			// ALLV,ALCD,ALID,ALTX
//			String sAlarmData = lstAlarm->Strings[2] + ",5," + lstAlarm->Strings[0] + "," + lstAlarm->Strings[1];
//			DMCIMComm->FireEvent("ALARM_SET","1", sAlarmData);
//			delete lstAlarm;
			JobDataList->Start("BuzzerTowerAlarm");
			Data->Inc();
		}
		break;

		case 1 :
			// UI
			SendMessage(MainForm->Handle , UM_VCR_KEYIN , 0 , 0);

			//jeonjaehoon 20180118 : VCR modify (VCR_KeyIn_Mismatch & TimeOut)
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["VCR Time Out"]["Value"]) ;
			Data->SetTimeOut(TimeOut);
			Data->Inc();
		break;

		case 2 :
			//jeonjaehoon 20180118 : VCR modify (VCR_KeyIn_Mismatch & TimeOut)
			if (Data->CheckTimeOut() == true )
			{
				Data->Alarm("7010"); //VCR Time Out
				break;
			}

			if( KeyInFinished )
			{
				LogEqp->AddLog("VCR KeyIn Reaing Mismatch ... End");
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void _AutoMeasure::ConvertDefectPos(double &x, double &y, int angle)
{
	double tmp_x = x, tmp_y = y;

	switch( angle )
	{
		case 0 :
			x = tmp_x * -1;
			y = tmp_y * -1;
		break;

		case 1 :
            x = tmp_y;
			y = tmp_x * -1;
		break;

		case 2 :
			x = tmp_x;
			y = tmp_y;
		break;

		case 3 :
			x = tmp_y * -1;
			y = tmp_x;
		break;
	}
}
//---------------------------------------------------------------------------
// JJangse 2018.07.04 : Image FTP->NETDrive Change
void _AutoMeasure::FileCopy(String ImagePath, String ImageFileName)
{
	LogEqp->AddLog("[_AutoMeasure][FileCopy]---START");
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


	LogEqp->AddLog("[_AutoMeasure][FileCopy]---END");
}
//---------------------------------------------------------------------------
// JJangse 2018.07.07: Search Fail Skip Function Modify
void _AutoMeasure::GroupSearchFailFileMake(AnsiString sHead, AnsiString GroupNo)
{
	LogEqp->AddLog("[_AutoMeasure][GroupSearchFailFileMake]---START");
	LogEqp->AddLog("sHead : " + sHead);

	char OutFileName[500] = "";
	FILE *fp_data;

//	String sPath = ExtractFilePath(Application->ExeName) + "ProberLog\\GroupSearchFailInfo\\";

	String spath = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(spath));
	String sPath = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\ProberLog\\GroupSearchFailInfo\\";

	if( DirectoryExists(sPath) == false )
	{
		ForceDirectories(sPath);
		LogEqp->AddLog("[_AutoMeasure][GroupSearchFailFileMake] sPath : " + sPath + " DirectoryForceMake" );
	}

	String sGlassID  = RunData->RunData["GLASS"]["GLASSID"];//DMCIMComm->GlassData["H_PANELID_A"];
	String Date 	 = FormatDateTime("YYYYMMDD",Now());
	String Time      = FormatDateTime("hhnnss",Now());

	AnsiString Path = sPath + sGlassID + Date + Time + ".ini";
	LogEqp->AddLog("[_AutoMeasure][GroupSearchFailFileMake] Path : " + Path );

	strcpy(OutFileName,Path.c_str());

	fp_data = fopen(OutFileName, "a+"); //File append

	if(fp_data == NULL) return;

	fprintf(fp_data,"%s %s %s %s\n", "sHead=", sHead, ",GroupNo : ", GroupNo);
	fclose(fp_data);

	LogEqp->AddLog("[_AutoMeasure][GroupSearchFailFileMake]---END");
}
//---------------------------------------------------------------------------
// JJangse 20180720 : FTP Used
void _AutoMeasure::AddFTPSendFile(String sFile)
{
	if( dmFTP2 != NULL )
	{
		if( dmFTP2->USE )
		{
			dmFTP2->AddFTPSendFile(sFile, "ALIGN");
		}
	}
}
//---------------------------------------------------------------------------
// JJangse 20180720 : FTP Used
void _AutoMeasure::FTPUpload_Start()
{
	if( dmFTP2 != NULL )
	{
		if( dmFTP2->USE )
		{
			dmFTP2->FTPUpload_Start();
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall _AutoMeasure::FTP_ImageUpload(_JobData *Data)
{
	try
	{
		String sProdID  = RunData->RunData["GLASS"]["PRODID"];
		String sGlassID = RunData->RunData["GLASS"]["GLASSID"];
		String sStepID  = RunData->RunData["GLASS"]["STEP_ID"];
		String sLotID   = RunData->RunData["GLASS"]["LOTID"];
		String sSlotID  = RunData->RunData["GLASS"]["SLOTID"];


		TDateTime tmpDateTime = Now();
		String tmpStr = FormatDateTime("YYYYMMDDHHMMSSzzz", tmpDateTime);
		String sSmallGlassID = StrLower(sGlassID.c_str());
		switch( Data->Seq )
		{
			case 0 :
			{

//				bool ret = IsExistProcess("ftp_SA.exe");
//				if( ret == false )
//				{
//					String sPath = ExtractFilePath(Application->ExeName) + "ftp_SA.exe";
//					STARTUPINFO si;
//					::ZeroMemory (&si, sizeof (STARTUPINFO));
//					si.cb = sizeof (STARTUPINFO);
//					PROCESS_INFORMATION pi;
//					if (::CreateProcess (NULL,sPath.c_str(), NULL,
//						NULL, FALSE, NORMAL_PRIORITY_CLASS, NULL, NULL, &si, &pi))
//					{
//					   ::CloseHandle (pi.hThread);
//					   ::CloseHandle (pi.hProcess);
//					}
//				}
			}
			Data->Seq++;
			break;

			case 1 :
			{
				if( SourceImage->Count > 0 )
				{
					LogEqp->AddLog("[FTP_ImageUpload]-----------------------------------]");
					LogEqp->AddLog("[PRODID]  : " + sProdID);
					LogEqp->AddLog("[GLASSID] : " + sGlassID);
					LogEqp->AddLog("[STEP_ID] : " + sStepID);
					LogEqp->AddLog("[LOTID]   : " + sLotID);
					LogEqp->AddLog("[SLOTID]  : " + sSlotID);
					String sTargetFileName = sSmallGlassID + "_" + TargetImage->Strings[0] + "_" +  tmpStr + ".jpg";
					if( sProdID.Trim() == "" ) sProdID = "UNKNOWNPRODID";
					String EQP_ID = AutoTester->ModuleID;
					String sTargetPath = "";
//					sTargetPath = sTargetPath + sStepID + "/" + EQP_ID + "/" + sLotID.SubString(1,1) + sLotID.SubString(5,1) + "/" + sLotID.SubString(2,3) + "/"
//										+ sLotID.SubString(6,2) + "/" + FormatFloat("00",StrToInt(sSlotID))+ "/" + sTargetFileName ;
					sTargetPath = sTargetPath + sStepID + "/" + EQP_ID + "/" + sLotID.SubString(1,1) + sLotID.SubString(5,1) + "/" + sLotID.SubString(2,3) + "/"
										+ sGlassID.SubString(6,2) + "/" + sGlassID.SubString(8,2) + "/" + sTargetFileName;

					SaveImagePath->Add(SourceImage->Strings[0] + "," + sTargetPath);
					LogEqp->AddLog("[Image Save File name] : " + sTargetPath);
					Data->SetTimeOut(1000);
					Data->Seq++;
				}
				else
				{
					Data->Seq = 0;
				}
			}
			break;

			case 2 :
			{
				if( Data->CheckTimeOut() == false ) break;
				String sPath = "C:\\SendTemp\\";
				sPath = sPath + sGlassID + tmpStr + ".txt";
				SaveImagePath->SaveToFile(sPath);
				SourceImage->Delete(0);
				TargetImage->Delete(0);
				SaveImagePath->Delete(0);
				Data->Seq++;
			}
			break;

			case 3 :
				Data->Seq = 0;
			break;
		}
//		switch( Data->Seq )
//		{
//			case 0 :
//				Data->SetTimeOut(1000);
//				Data->Seq++;
//			break;
//
//			case 1 :
//				if( Data->CheckTimeOut() == false ) break;
//				if ( SourceImage->Count < 1 )
//				{
//					Data->SetTimeOut(1000);
//				}
//				else
//				{
//					LogEqp->AddLog("[FTP Count : ] : " + IntToStr(SourceImage->Count));
//					LogEqp->AddLog("[FTP Source : ] : " + SourceImage->Strings[0]);
//					LogEqp->AddLog("[FTP Target : ] : " + TargetImage->Strings[0]);
//					Data->SetTimeOut(1000);
//					Data->Seq++;
//				}
//			break;
//
//			case 2 :
//				if( Data->CheckTimeOut() == false ) break;
//				Data->SetTimeOut(1000);
//				Data->Seq++;
//			break;
//
//			case 3 :
//				if( Data->CheckTimeOut() == false ) break;
//				bool ret = dmFTP2->FileUpload(SourceImage->Strings[0],TargetImage->Strings[0]);
//				if( ret == true )
//				{
//					SourceImage->Delete(0);
//					TargetImage->Delete(0);
//				}
//
//				Data->SetTimeOut(1000);
//				Data->Seq = 0;
//			break;
//		}
	}
	catch(Exception &e)
	{
	}
}
//---------------------------------------------------------------------------

bool _AutoMeasure::IsExistProcess(UnicodeString ProcessName)
{
    bool           ret = false;
    HANDLE         hProcess = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if(hProcess != 0)  {
        PROCESSENTRY32 pe32     = {0};
        pe32.dwSize = sizeof(PROCESSENTRY32);

        if(Process32First(hProcess, &pe32)) {
            do  {
                if(UnicodeString(pe32.szExeFile) == ProcessName)    {
                    ret = true;
                    break;
                }
            } while (Process32Next(hProcess, &pe32));
        }
        CloseHandle(hProcess);
    }

    return ret;
}
//---------------------------------------------------------------------------

void _AutoMeasure::MakeImageFile(String mHead, String mType, String &cmd, String &spath, String &tpath, String &tfpath)
{
	String Head = mHead;
	String Type = mType;

	String HeadType = "";

	if( Head == "FL" ) 		HeadType = "MEA1";
	else if( Head == "FR" ) HeadType = "MEA2";
	else if( Head == "RL" ) HeadType = "MEA3";
	else if( Head == "RR" ) HeadType = "MEA4";

	String EQID			= AutoTester->ModuleID;
	String Date 	   	= FormatDateTime("YYYYMMDD"	,Now());
	String Time        	= FormatDateTime("hhnnss"	,Now());
	String GlassID		= RunData->RunData["GLASS"]["GLASSID"];
	String StepID		= RunData->RunData["GLASS"]["STEP_ID"];
//	String ProcessID	= DMCIMComm->GlassData["PROCESSID"];
	String Year			= FormatDateTime("YYYY"	,Now());
	String Month		= FormatDateTime("MM"	,Now());
	String Day			= FormatDateTime("DD"	,Now());
	String PPID			= RunData->RunData["GLASS"]["PPID"];

	//HEEHO : 20210414 : NOT YET RETRY
	String RECNT		= IntToStr(AutoTester->sMEA_RETY_DATA.MeaRetryIdx);

	String GroupID   	= RunData->RunData[HeadType]["GROUP"];
	String SubID	   	= RunData->RunData[HeadType]["SUBSITE"];
	String sDrive  		= PosData->Value["ETC"]["Vision Image Connect"]["Drive"];
	String tDrive		= EtcData->Value["IMAGE UPLOAD PATH"]["Value"];
//	String Bath			= GlassID.SubString(1,6);
	String mStartTime   = MeasureStartTime;
	String SubsiteFileName = RunData->RunData[HeadType]["SUBSITEFILENAME"];

	if( EQID 	== "" )   EQID 		 = "EQPID";
	if( GlassID == "" )   GlassID 	 = "GLASSID";
	if( StepID 	== "" )   StepID 	 = "S00";
	if( GroupID == "" )   GroupID 	 = "P000";
	if( sDrive 	== "" )   sDrive 	 = "V:";
	if( tDrive 	== "" )   tDrive 	 = "D:";
//	if( Bath 	== "" )   Bath		 = "BATH";
	if( mStartTime == "") mStartTime = "TIME";
	if( SubID 	== "" )   SubID		 = "0";
	if( SubsiteFileName == "" )	SubsiteFileName = "";

	int GroupID_Len = GroupID.Length();
	int SubID_Len   = SubID.Length();

	if( GroupID_Len < 3 )
	{
		for(int i = 0; i < 3 - GroupID_Len; i++)
		{
			GroupID = "0" + GroupID;
		}
	}
	else if( GroupID_Len > 3 )
	{
		GroupID = GroupID.SubString(1,3);
	}

	if( SubID_Len < 2 )
	{
		for(int i = 0; i < 2 - SubID_Len; i++)
		{
			SubID = "0" + SubID;
		}
	}
	else if( SubID_Len > 3 )
	{
		SubID = SubID.SubString(1,3);
	}

	GroupID = "P" + GroupID;
	SubID   = "S" + SubID;
	Type    = Type + RECNT;

	while( PPID.Pos("_") > 0 )
	{
		String tmp = "";
		tmp = PPID.SubString(1,PPID.Pos("_")-1);
		tmp += "-";
		tmp += PPID.SubString(PPID.Pos("_")+1,PPID.Length());
		PPID = tmp;
	}

	String CPosX = "";
	String CPosY = "";
//	String SPosX = "";
//	String SPosY = "";

	String msfilename = GroupID + SubID + Type + Head + SubsiteFileName;

	if( mType == "C" )	// Shinsw 2024.10.28 : 담당자 요청 Contact Image에 그룹 좌표값 추가.
	{
		if( Head == "FL" )
		{
			CPosX = flGroupX_Defect;
			CPosY = flGroupY_Defect;
		}
		else if( Head == "FR" )
		{
			CPosX = frGroupX_Defect;
			CPosY = frGroupY_Defect;
		}
		else if( Head == "RL" )
		{
			CPosX = rlGroupX_Defect;
			CPosY = rlGroupY_Defect;
		}
		else if( Head == "RR" )
		{
			CPosX = rrGroupX_Defect;
			CPosY = rrGroupY_Defect;
		}
		msfilename = GroupID + "X" + CPosX + "Y" + CPosY + SubID + Type + Head + SubsiteFileName;

		// Shinsw 2025.01.25 : 담당자 요청 Retest Image에 Retest 표시
		if( AutoTester->sMEA_RETY_DATA.MeaRetryFlag == true )
		{
			msfilename = msfilename + "RT_" + AutoTester->sMEA_RETY_DATA.MeaRetryIdx;
        }

	}
	String mCmd		= Year + "_" + Month + "_" + Day + "_" + PPID + "_" + GlassID + "-" + mStartTime + "_" + msfilename;
	String mspath 	= sDrive + "\\" + Year + "\\" + Month + "\\" + Day + "\\" + PPID + "\\" + GlassID + "-" + mStartTime + "\\" + msfilename + ".jpg";
	String mtpath 	= tDrive + "\\" + "Image" + "\\" + Year + Month + Day + "\\" + StepID + "\\" + GlassID;
//	String mtpath 	= tDrive + "\\" + "Image" + "\\" + Year + Month + Day + "\\" + StepID + "\\" + Bath + "\\" + GlassID;
	String mtfpath  = mtpath + "\\" + msfilename + ".jpg";

//	mtpath 	= mtpath.LowerCase();
//	mtfpath = mtfpath.LowerCase();

	cmd 	= mCmd;
	spath 	= mspath;
	tpath 	= mtpath;
	tfpath 	= mtfpath;
}
//---------------------------------------------------------------------------

// JJangse 20180220 : TopLight Add
void _AutoMeasure::TLAllOff()
{
	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");
}
//---------------------------------------------------------------------------
// JJangse 2018.06.14 : TL Modify
// JJangse 20180220 : TopLight Add
void _fastcall _AutoMeasure::MeasureTL(_JobData *Data)
{
	int Pos = 0;
	double TLEng = 0.0;
	String TLType = "";
	String TLData = "";

	switch( Data->Seq )
	{
		case 0 :
//			if ( JobDataList->GetState("ChangeStreamMode")  == jbsRun ) break;
			LogEqp->AddLog("[_AutoMeasure][MeasureTL] - START");

			RunData->RunData["MEA1"]["TOPLIGHT"] = "";
			RunData->RunData["MEA2"]["TOPLIGHT"] = "";
			RunData->RunData["MEA3"]["TOPLIGHT"] = "";
			RunData->RunData["MEA4"]["TOPLIGHT"] = "";

			RunData->RunData["MEA1"]["TEMP"] = "";
			RunData->RunData["MEA2"]["TEMP"] = "";
			RunData->RunData["MEA3"]["TEMP"] = "";
			RunData->RunData["MEA4"]["TEMP"] = "";
			Data->Seq = 100;
		break;

		case 100:
			if( PPID->SubSite["TL"] == "True" )
			{
				JobDataList->Start("FL_TLMEASTOP");
				JobDataList->Start("FR_TLMEASTOP");
				JobDataList->Start("RL_TLMEASTOP");
				JobDataList->Start("RR_TLMEASTOP");
				Data->Seq++;
			}
			else
			{
				Data->Seq = 900;
			}
		break;

		case 101:
			if( JobDataList->GetState("FL_TLMEASTOP") != jbsNone ) break;
			if( JobDataList->GetState("FR_TLMEASTOP") != jbsNone ) break;
			if( JobDataList->GetState("RL_TLMEASTOP") != jbsNone ) break;
			if( JobDataList->GetState("RR_TLMEASTOP") != jbsNone ) break;

			PPID->GetTLEnableValue(TLValueList);
			LBTSIndex =0;
			Data->Seq++;
		break;

		case 102 :
			if (LBTSIndex >= TLValueList->Count)
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("TL Seq finished");
				break;
			}

			if (TLValueList->Count <= 0 )
			{
				Data->Seq = 900 ;// 종료로 이동
				LogEqp->AddLog("TL Value not enabled ");
				break;
			}

			Pos = TLValueList->Strings[LBTSIndex].Pos(",");
			TLData = TLValueList->Strings[LBTSIndex];
			LogEqp->AddLog("TL Value  - Pos : " + IntToStr(Pos) + " TLData : " + TLData );

			TLEng 	= StrToFloat(TLData.SubString(1,Pos-1));
			TLType 	= TLData.SubString(Pos+1,TLData.Length());
//            TLEng = StrToInt(TLValueList->Strings[LBTSIndex]);
			LogEqp->AddLog("TL Value  - No : " + IntToStr(LBTSIndex+1) + " LUX : " + FloatToStr(TLEng) + ", TYPE : " + TLType );

//			for( int i=0; i<4; i++ )
//			{
//				if( TLType == "625" )			{	TLSeq[i]->WL = "625";  	TLSeq[i]->IO_NAME = "HEAD1_TL_R";	}
//				else if( TLType == "525" )		{   TLSeq[i]->WL = "525";  	TLSeq[i]->IO_NAME = "HEAD1_TL_G";	}
//				else if( TLType == "450" )		{   TLSeq[i]->WL = "450";  	TLSeq[i]->IO_NAME = "HEAD1_TL_B";	}
//				else if( TLType == "WHITE" )	{   TLSeq[i]->WL = "WHITE"; TLSeq[i]->IO_NAME = "HEAD1_TL_W";	}
//			}
//
//			// JJangse 16.05.30 : MEA.ini File Modify - TLColor Add
//			if( TLType == "R" )			{	RunData->RunData["MEA1"]["TOPLIGHTCOLOR"] = "R";	}
//			else if( TLType == "G" )	{   RunData->RunData["MEA1"]["TOPLIGHTCOLOR"] = "G";	}
//			else if( TLType == "B" )	{   RunData->RunData["MEA1"]["TOPLIGHTCOLOR"] = "B";	}
//			else if( TLType == "W" )	{   RunData->RunData["MEA1"]["TOPLIGHTCOLOR"] = "W";	}
			//--------------------------------------------------------
			for( int i=0; i<4; i++ )
			{
//				TLSeq[i]->RUN_TYPE = e_RUN_LUX;
				TLSeq[i]->RUN_TYPE = e_RUN_NIT;
				TLSeq[i]->NOW_ENG = TLEng;
				TLSeq[i]->WL = "WHITE";
				LogEqp->AddLog("TLType : " + TLType + " WL : " + TLSeq[i]->WL);
			}

			if( UpperCase(PPID->Recipe["FL_CHECK"]) == "TRUE" )
			{
				RunData->RunData["MEA1"]["TOPLIGHT"]  =  FloatToStr(TLEng);
				LogEqp->AddLog("RunData->RunData[MEA1][TOPLIGHT] : " + RunData->RunData["MEA1"]["TOPLIGHT"] );
				JobDataList->Start("FL_TLMEA");
			}
			if( UpperCase(PPID->Recipe["FR_CHECK"]) == "TRUE" )
			{
				RunData->RunData["MEA2"]["TOPLIGHT"]  =  FloatToStr(TLEng);
				LogEqp->AddLog("RunData->RunData[MEA2][TOPLIGHT] : " + RunData->RunData["MEA2"]["TOPLIGHT"] );
				JobDataList->Start("FR_TLMEA");
			}
			if( UpperCase(PPID->Recipe["RL_CHECK"]) == "TRUE" )
			{
				RunData->RunData["MEA3"]["TOPLIGHT"]  =  FloatToStr(TLEng);
				LogEqp->AddLog("RunData->RunData[MEA3][TOPLIGHT] : " + RunData->RunData["MEA3"]["TOPLIGHT"] );
				JobDataList->Start("RL_TLMEA");
			}
			if( UpperCase(PPID->Recipe["RR_CHECK"]) == "TRUE" )
			{
				RunData->RunData["MEA4"]["TOPLIGHT"]  =  FloatToStr(TLEng);
				LogEqp->AddLog("RunData->RunData[MEA4][TOPLIGHT] : " + RunData->RunData["MEA4"]["TOPLIGHT"] );
				JobDataList->Start("RR_TLMEA");
			}

			Data->Seq = 200;
		break;

		case 200 :
			if( JobDataList->GetState("FL_TLMEA") != jbsNone ) break;
			if( JobDataList->GetState("FR_TLMEA") != jbsNone ) break;
			if( JobDataList->GetState("RL_TLMEA") != jbsNone ) break;
			if( JobDataList->GetState("RR_TLMEA") != jbsNone ) break;
			Data->Seq++;
		break;

		case 201 :
		{
				AutoTester->UseHead1 = MeasureData.FLUse;
				AutoTester->UseHead2 = MeasureData.FRUse;
				AutoTester->UseHead3 = MeasureData.RLUse;
				AutoTester->UseHead4 = MeasureData.RRUse;

				AutoTester->MeaType = PPID->SubSite["MEA_TYPE"];
				AutoTester->MeaType = AutoTester->MeaType.SubString(1, 2);
				String sMeaType = AutoTester->MeaType;
				sMeaType = "6" + IntToStr(LBTSIndex);
//				sMeaType = sMeaType.SubString(4, 5);
				AutoTester->sMEA_DATA.Item = sMeaType;

				if (RunData->RunData["RUN"]["MODE"] == "AUTO" || Data->Variable["Tester"] == "TRUE")
				{
					if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
					{
						JobDataList->Start("TCPIP_TesterMEA");
					}
					else
					{
						JobDataList->Start("TesterMEA");
					}
				}
				Data->Seq++;
		}
		break;

		case 202 :
			if ( JobDataList->GetState("TCPIP_TesterMEA") != jbsNone ) break;
			if ( JobDataList->GetState("TesterMEA") != jbsNone ) break;

			Data->Seq++;
			break;

		case 203 :
			JobDataList->Start("FL_TLMEASTOP");
			JobDataList->Start("FR_TLMEASTOP");
			JobDataList->Start("RL_TLMEASTOP");
			JobDataList->Start("RR_TLMEASTOP");
			Data->Seq++;
			break;

		case 204 :
			 if( JobDataList->GetState("FL_TLMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("FR_TLMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RL_TLMEASTOP") != jbsNone ) break;
			 if( JobDataList->GetState("RR_TLMEASTOP") != jbsNone ) break;

			 LBTSIndex++;
			 Data->Seq = 102;
			break;

		case 900:
			Data->Stop();
			RunData->RunData["MEA1"]["TOPLIGHT"] = "";
			RunData->RunData["MEA2"]["TOPLIGHT"] = "";
			RunData->RunData["MEA3"]["TOPLIGHT"] = "";
			RunData->RunData["MEA4"]["TOPLIGHT"] = "";

			LogEqp->AddLog("[_AutoMeasure][MeasureTL] - FINISHED");
			break;
	}
}
//---------------------------------------------------------------------------


