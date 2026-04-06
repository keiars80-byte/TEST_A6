//---------------------------------------------------------------------------

#pragma hdrstop

#include <memory>

#include "uAutoRun.h"

#include "uCommon.h"
#include "uLogCommon.h"

#include "uDMCIMComm.h"

#include "uAutoStage.h"
#include "uAutoLinear.h"
#include "uAutoTester.h"

#include "uXMLRunData.h"
#include "uXMLETCData.h"
#include "uXMLTipCleaning.h"
#include "uXMLPPID_4Head2.h"
#include "uXMLPosData.h"

#include "uXMLTimeData.h"
#include "u_GlobarVar.h"
#include "uFrmAutoRun.h"
#include "dm_FDC.h"
#include "dm_MCC.h"
#include "uAutoMeasure.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

_AutoRun* AutoRun;

_AutoRun::_AutoRun()
{
	JobDataList->Add( "ModeLoading"	         , jbl10, &ModeLoading		    );
	JobDataList->Add( "ModeUnloading"	     , jbl10, &ModeUnloading		);
	JobDataList->Add( "ModeExchange"	     , jbl10, &ModeExchange		    );
	JobDataList->Add( "ModeAlign"			 , jbl10, &ModeAlign			);
	JobDataList->Add( "ModeVCR"				 , jbl10, &ModeVCR			    );
	JobDataList->Add( "ModeRecovery"		 , jbl10, &ModeRecovery		    );
	JobDataList->Add( "ModeUnloadRecovery"	 , jbl10, &ModeUnloadRecovery   );

	JobDataList->Add( "AutoRunSeq"			 , jbl10, &AutoRunSeq           );

	// james 2018.08.07 : UnloadTimeout
	JobDataList->Add( "UnloadTimeout"	 	 , jbl10, &UnloadTimeout    	);
	//

	//HEEHO : 20210507 : TESTER FDC
	JobDataList->Add( "ModeTFDC"			 , jbl10, &ModeTFDC			);

	RunMode = Mode_None;
	MMGCount = 1;
}
//---------------------------------------------------------------------------

_AutoRun::~_AutoRun()
{

}
//---------------------------------------------------------------------------

//enum AR_SEQ { Mode_None, Mode_Loading, Mode_Unloading, Mode_Exchange, Mode_Mea, Mode_Align, Mode_Check };

void _fastcall _AutoRun::ModeLoading(_JobData* Data)
{
	if( JobDataList->GetState("AutoRunSeq") != jbsRun ) return;

	MachineStatusSend();

	String ppid = "";
	String ppid_idx = "";
	String Code = "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoRun][ModeLoading]----------- START");

			RunData->RunData["RUN"]["EXECUTE"] = "Being ready to load";
			RunData->RunData["RUN"]["MMG_PPID"] = "";
			MMGCount = 1;
			if( AutoStage->CheckLiftUp(Code) == false || AutoStage->CheckShutterOpen(Code) == false ||
				AutoStage->CheckStagePush(Code) == false )
			{
				JobDataList->Start("MakeLoadReadyPos");
			}
			Data->Seq++;
			AutoRun->RecovyModeFlag = false;

		break;

		case 1 :
			if( JobDataList->GetState("MakeLoadReadyPos") != jbsNone ) break;

			CIMKInterlockCheck();	//jeonjaehoon 20171212 : CIM Interlock add

			DMCIMComm->FireEvent("CURRENT_RECIPE_CHANGE",RunData->RunData["RUN"]["CURRENT_RECIPE_ID"],RunData->RunData["RUN"]["CURRENT_RECIPE_ID"]);

			RunData->RunData["RUN"]["EXECUTE"] = "Waiting for glass input";
			Data->Seq++;
		break;

		case 2 :
			// Kevin Modify 2015.07.09 : PIO Reset 위치 변경
			//               - CIM 통신 프로그램을 Array와 통합해서 쓰면서 LoadingEnable안에서 하게되면 문제가 되어 위치변경
			JobDataList->Start("LoadingEnable");

			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("LoadingEnable") != jbsNone ) break;

            AutoStage->MCC_Msg = "LD";
			ElapseTimeList.Glass.Time = Now();
			SaveMCCLog("AUTO_CYCLE","START");

			ppid = RunData->RunData["GLASS"]["PPID"];
			if( PPID->Open("PPID\\" + ppid + ".xml") == false )
			{
				Data->Alarm("6000");
				break;
			}

			//if( ppid == "0" ) CIM_STATE.e_Machine_Mode = mmTrans; 	//transfer mode

			RunData->RunData["RUN"]["CURRENT_RECIPE_ID"] = RunData->RunData["GLASS"]["PPID"];
			DMCIMComm->FireEvent("CURRENT_RECIPE_CHANGE",RunData->RunData["RUN"]["CURRENT_RECIPE_ID"],RunData->RunData["RUN"]["CURRENT_RECIPE_ID"]);

			EtcData->GlassCountInc();
			LogEqp->AddLog("[GLASS_COUNT] " + EtcData->Value["Glass count"]["Value"]);

			CIM_STATE.EQPSTATE = eqsRun;
			ProcessTrackingData = 0;

			RunData->RunData["RUN"]["EXECUTE"] = "Being ready to test";

			MachineStatusSend();

			// Process Start
			// 180330 added by james
//			DMCIMComm->FireEvent("PROCESS_STATUS_SEND",IntToStr(eProcStart),"");
			//
            SaveMCCLog("DCT_TEST_POS_MOV","START");
			JobDataList->Start("MakeRunReadyPos");
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("MakeRunReadyPos") != jbsNone ) break;
			SaveMCCLog("DCT_TEST_POS_MOV","END");
            CIMKInterlockCheck();	//jeonjaehoon 20171212 : CIM Interlock add

			Data->Seq++;
		break;

		case 5 :
			//jeonjaehoon 20200413 : Send FTP Upload Path To Tester
//		   {
//				String sTesterFullPath = AutoTester->TesterFTPPath;
//				std::unique_ptr <TStringList> SaveSendFile(new TStringList);
//				SaveSendFile->LoadFromFile(sTesterFullPath);
//
//				SaveSendFile->Clear();
//				SaveSendFile->SaveToFile(sTesterFullPath);

				if( DMCIMComm->GlassData["LOTSTART_A"] == "1" || DMCIMComm->GlassData["LOTSTART_B"] == "1" )
				{
					RunData->RunData["RUN"]["EXECUTE"] = "Tip Cleaning";
					JobDataList->Start("TipCleaning");	// 210706 fixed by james : TipCleaning Used
                }

				Data->Seq++;
//		   }
		break;

		case 6 :
			if( JobDataList->GetState("TipCleaning") != jbsNone ) break;

			Data->Stop();

			RunMode = Mode_TFDC;
			LogEqp->AddLog("[_AutoRun][ModeLoading]----------- END");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoRun::ModeVCR(_JobData* Data)
{
	if( JobDataList->GetState("AutoRunSeq") != jbsRun ) return;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoRun][ModeVCR]----------- START");
			if( false == g_nMcChangeMode )
			{
				if( CIM_STATE.e_Machine_Mode == mmTrans )
				{
					Data->Seq = 7;
					break;
					LogEqp->AddLog("[_AutoRun][ModeVCR][1] : " + CIM_STATE.e_Machine_Mode);
				}
			}
			else
			{
            	// 180410 fixed by james
				if( CIM_STATE.e_Machine_Mode_CIM == mmTR )
				{
					Data->Seq = 7;
					break;
					LogEqp->AddLog("[_AutoRun][ModeVCR][2] : " + CIM_STATE.e_Machine_Mode_CIM);
				}
				else
				{
					if( CIM_STATE.e_Machine_Mode == mmTrans )
					{
						Data->Seq = 7;
						break;
						LogEqp->AddLog("[_AutoRun][ModeVCR][3] : " + CIM_STATE.e_Machine_Mode);
					}
				}
				//
			}

			RunData->RunData["RUN"]["EXECUTE"] = "VCR Run";
			LogEqp->AddLog("[_AutoRun][ModeVCR] Seq : " + IntToStr(Data->Seq));
			// 180508 fixed by james
			//JobDataList->Start("VCRRun");
			//
			Data->Seq++;
		break;

		case 1 :
			// 180508 fixed by james
			//if( JobDataList->GetState("VCRRun") != jbsNone ) break;
			//
			LogEqp->AddLog("[_AutoRun][ModeVCR] Seq : " + IntToStr(Data->Seq));
			Data->Seq++;
		break;

		case 2 :
//			RunData->RunData["RUN"]["EXECUTE"] = "Tip Cleaning";
			LogEqp->AddLog("[_AutoRun][ModeVCR] Seq : " + IntToStr(Data->Seq));
//			JobDataList->Start("TipCleaning");	// 210706 fixed by james : TipCleaning Used

			Data->Seq++;
		break;

		case 3 :
//			 if( JobDataList->GetState("TipCleaning") != jbsNone ) break;
			 LogEqp->AddLog("[_AutoRun][ModeVCR] Seq : " + IntToStr(Data->Seq));

			 Data->Seq++;
		break;

		case 4 :
			 LogEqp->AddLog("[_AutoRun][ModeVCR] Seq : " + IntToStr(Data->Seq));

			 Data->Seq++;
		break;

		case 5 :
			RunData->RunData["RUN"]["EXECUTE"] = "MeasureOfResistance";
			LogEqp->AddLog("[_AutoRun][ModeVCR] Seq : " + IntToStr(Data->Seq));
//			JobDataList->Start("GoldPlate");

			Data->Seq++;
		break;

		case 6 :
//			 if( JobDataList->GetState("GoldPlate") != jbsNone ) break;
		LogEqp->AddLog("[_AutoRun][ModeVCR] Seq : " + IntToStr(Data->Seq));

			 Data->Seq++;
		break;

		case 7 :
			Data->Stop();
			RunMode = Mode_Align;
			LogEqp->AddLog("[_AutoRun][ModeVCR]----------- END");
			LogEqp->AddLog("[_AutoRun][ModeVCR] Seq : " + IntToStr(Data->Seq));
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoRun::ModeUnloading(_JobData* Data)
{
	String Msg;
	String Path;

	if( JobDataList->GetState("AutoRunSeq") != jbsRun ) return;

	MachineStatusSend();

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoRun][ModeUnloading]----------- START");
			RunData->RunData["RUN"]["EXECUTE"] = "Being ready to Unload";
			RunData->RunData["RUN"]["MMG_PPID"] = "";
			MMGCount = 1;
			// Kevin CIM temp
			//jeonjaehoon 20200402 : CIM JOB_JUDGE_RESULT_REPORT Modify

			if( AutoTester->Simulation )
			{
//				DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT","C:\\SUMDATA\\SUM\\GLASS.XML","");
				if (AutoRun->RecovyModeFlag == true)
				{
					DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT","ABORT","1,0,2,2|X:\\TEST\\PANELCM103.dat|X:\\TEST");
				}
				else
				{
				DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT","OK","1,0,2,2|X:\\TEST\\PANELCM103.dat|X:\\TEST");
				}
			}
			else
			{
//				Path = "12.96.12.87\\";
//				Path += DMCIMComm->GlassData["PROCESSID"] + "\\" + DMCIMComm->GlassData["STEPID"] + "\\" + DMCIMComm->GlassData["H_PANELID"];
				Path = AutoTester->FDC_Upload_Path;

				EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
				Msg = "1,0,2,2|"+ Path + "|" + EtcData->Value["IMAGE UPLOAD PATH"]["Value"];//이미지 업로드 경로

				DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT","OK", Msg);
			}

			AutoStage->MCC_Msg = "UD";
			DMCIMComm->FireEvent("JOB_JUDGE_RESULT_REPORT",RunData->RunData["GLASS"]["GLASSID"],"1,1");
//			DMCIMComm->FireEvent("JOB_JUDGE_RESULT_REPORT",DMCIMComm->GlassData["GLASSID"],"1,1");
			// 180330 added by james
			//String strCstSeqNo = DMCIMComm->GlassData["
			DMCIMComm->FireEvent("TRACKING_DATA",IntToStr(ProcessTrackingData),"");
			DMCIMComm->FireEvent("ROBOT_JOB_READY","","");
			JobDataList->Start("MakeLoadReadyPos");
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("MakeLoadReadyPos") != jbsNone ) break;
			CIMKInterlockCheck();	//jeonjaehoon 20171212 : CIM Interlock add
			// 180329 added by james
//			DMCIMComm->FireEvent("PROCESS_STATUS_SEND",IntToStr(eProcEnd),"");
			//
			Data->Seq++;
		break;

		case 2 :
			MachineStatusSend();
			RunData->RunData["RUN"]["EXECUTE"] = "Waiting for glass unloading";

			JobDataList->Start("UnloadingEnable");
			JobDataList->Start("UnloadTimeout");	// james 2018.08.07 : UnloadTimeout
			SaveMCCLog("AUTO_CYCLE","END");

			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("UnloadingEnable") != jbsNone ) break;
			if( JobDataList->GetState("UnloadTimeout") == jbsRun )
			{
				JobDataList->Stop("UnloadTimeout");
			}

			Data->Seq++;
		break;

		case 4 :
			if( ( DMCIMComm->GlassData["PPID_A"] != "" || DMCIMComm->GlassData["PPID_B"] != "" ) )
			{
				CIM_STATE.EQPSTATE = eqsRun;
				EtcData->GlassCountInc();
				LogEqp->AddLog("[GLASS_COUNT] " + EtcData->Value["Glass count"]["Value"]);
				MMGCount = 1;
				Data->Seq++;
			}
			else
			{
				CIM_STATE.EQPSTATE = eqsIdle;

				Data->Stop();
				RunMode = Mode_Loading;
			}
		break;

		case 5 :
			RunData->RunData["RUN"]["EXECUTE"] = "Being ready to test";

			JobDataList->Start("MakeRunReadyPos");
			Data->Seq++;
		break;

		case 6 :
			if( JobDataList->GetState("MakeRunReadyPos") != jbsNone ) break;

			MachineStatusSend();
			CIMKInterlockCheck();	//jeonjaehoon 20171212 : CIM Interlock add

			Data->Stop();
			RunMode = Mode_VCR;
			LogEqp->AddLog("[_AutoRun][ModeUnloading]----------- END");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoRun::ModeExchange(_JobData* Data)
{
	if( JobDataList->GetState("AutoRunSeq") != jbsRun ) return;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoRun][ModeExchange]----------- START");
			MachineStatusSend();
			JobDataList->Start("ExchangeEnable");
    		Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("ExchangeEnable") != jbsNone ) break;
			EtcData->GlassCountInc();
			LogEqp->AddLog("[GLASS_COUNT] " + EtcData->Value["Glass count"]["Value"]);

			JobDataList->Start("MakeRunReadyPos");
    		Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("MakeRunReadyPos") != jbsNone ) break;
			Data->Seq++;
		break;

		case 3 :
			MachineStatusSend();
			LogEqp->AddLog("[_AutoRun][ModeExchange]----------- END");
			Data->Stop();
		break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoRun::ModeAlign(_JobData* Data)
{
	String sPath 		= "";
	String tPath 		= "";
	String ppid 		= "";
	String time 		= "";
	String id   		= "";
	String recipeid 	= "";
	String sLotCode 	= "";

	String sLotStart 	= "";
	String sLotEnd		= "";

	String sDate		= "";
	String sTime		= "";
	String sFilePath	= "";

	int TimeOut = 1000;

	if( JobDataList->GetState("AutoRunSeq") != jbsRun ) return;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoRun][ModeAlign]----------- START");
			JobDataList->Stop("GlassAlignType1");
			JobDataList->Stop("GlassAlignType2");

			if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
			{
				JobDataList->Stop("TCPIP_TesterINI");
				JobDataList->Stop("TCPIP_TesterLST");
				JobDataList->Stop("TCPIP_TesterGST");
				JobDataList->Stop("TCPIP_TesterMEA");
				JobDataList->Stop("TCPIP_TesterGED");
				JobDataList->Stop("TCPIP_TesterLED");
				JobDataList->Stop("TCPIP_TesterINI_LST_GST");
			}
			else
			{
				JobDataList->Stop("TesterINI");
				JobDataList->Stop("TesterGST");
				JobDataList->Stop("TesterLST");
				JobDataList->Stop("TesterMEA");
				JobDataList->Stop("TesterGED");
				JobDataList->Stop("TesterLED");
			}

			if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A" ) 	 GlassType = "A";
			else if( RunData->RunData["GLASS"]["RUN_GLASS"] == "B" ) GlassType = "B";
			else 													 GlassType = "A";

			if( RunData->RunData["GLASS"]["LOT_START"] == "1" )
			{
				LogEqp->AddLog("[_AutoRun][ModeAlign] LOT START TRUE");

				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterINI_LST");
				}
				else
				{
					JobDataList->Start("TesterINI_LST");
				}
			}
			else
			{
				LogEqp->AddLog("[_AutoRun][ModeAlign] LOT START FALSE");

				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{

					JobDataList->Start("TCPIP_TesterINI");
				}
				else
				{
					JobDataList->Start("TesterINI");
				}
			}

			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("TCPIP_TesterINI_LST")   	!= jbsNone ) break;
			if( JobDataList->GetState("TesterINI_LST")   		!= jbsNone ) break;
			if( JobDataList->GetState("TCPIP_TesterINI")   		!= jbsNone ) break;
			if( JobDataList->GetState("TesterINI")   			!= jbsNone ) break;

            if( RunData->RunData["RUN"]["MMG_PPID"] == "" )
			{
				ppid = RunData->RunData["GLASS"]["PPID"];
				AutoMeasure->MEA_Point_Cnt = 1;
			}
			else
			{
				ppid = RunData->RunData["RUN"]["MMG_PPID"];
			}

			if( PPID->Open("PPID\\" + ppid + ".xml") == false )
			{
				Data->Alarm("6000");
				break;
			}

			if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
			{
				JobDataList->Start("TCPIP_TesterGST");
			}
			else
			{
				JobDataList->Start("TesterGST");
			}

			SaveMCCLog("ALIGN","START");

			SetGlassInfo(GlassType);                            //Glass RunData Set
			LogEqp->AddLog("Mode Align SetGlassInfo " + GlassType);

//          if(RunData->RunData["GLASS"]["CST_TYPE"] == "14") // OCTA CST
//			{
//				SetGlassInfo(GlassType);                            //Glass RunData Set
//			}

			if( false == g_nMcChangeMode )
			{
            	// JJangse 2018.02.13 : PPID-Transfer Mode Add
				if( PPID->GetAttribute("DATASECTION|GENERAL|FUNCTION", "TransferMode", "Value") == "True" )
				{
					CIM_STATE.e_Machine_Mode = mmTrans;
				}
				else
				{
					CIM_STATE.e_Machine_Mode = mmNormal;
				}
			}
			else
			{
            	// 180410 fixed by james
				if( CIM_STATE.e_Machine_Mode_CIM == mmTR )
				{
					CIM_STATE.e_Machine_Mode = mmTrans;
				}
				else
				{
					if( "True" == PPID->GetAttribute("DATASECTION|GENERAL|FUNCTION", "TransferMode", "Value") )
					{
						CIM_STATE.e_Machine_Mode = mmTrans;
					}
					else
					{
						CIM_STATE.e_Machine_Mode = mmNormal;
					}
				}
				//
            }

            if( CIM_STATE.e_Machine_Mode == mmTrans )
			{
				ProcessTrackingData = 3;
				Data->Seq = 10;
				break;
			}
			//------------------------------------------

			Data->Seq++;
		break;

		case 2 :
			sDate	 	= FormatDateTime("YYYYMMDD"	,Now());
			sTime	 	= FormatDateTime("hhnnss"	,Now());
			sFilePath	= RunData->RunData["GLASS"]["GLASSID"];
			sFilePath	+= "-" + sDate + sTime;
			JobDataList->Variable["MeasureRun"]["IMGFILEPATH"] 		= sFilePath;
			JobDataList->Variable["GlassAlignType1"]["IMGFILEPATH"] = sFilePath;
			JobDataList->Variable["GlassAlignType2"]["IMGFILEPATH"] = sFilePath;

//			if		( RunData->RunData["GLASS"]["RUN_GLASS"] == "A" )	{	GlassType = "A";		}	//Type_A_REAR_1
//			else if	( RunData->RunData["GLASS"]["RUN_GLASS"] == "B" )   {	GlassType = "B";		}

			if( PosData->Value["ETC"]["Glass Align Type"]["Value"] == "TWO_HEAD" )
			{
				JobDataList->Variable["GlassAlignType2"]["AlignRecipe"]
					=    PPID->GetAttribute("DATASECTION|GENERAL|BASIC"  , "Align recipe"     , "Value");
				JobDataList->Variable["GlassAlignType2"]["IMGSAVE"]
					=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Align image save" , "Value");
				JobDataList->Variable["GlassAlignType2"]["VISIONRECIPE"]
					=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe"    , "Value");
				JobDataList->Variable["GlassAlignType2"]["AlignType"] = GlassType;

				JobDataList->Start("GlassAlignType2");
			}
			else if( PosData->Value["ETC"]["Glass Align Type"]["Value"] == "ONE_HEAD" )
			{
				JobDataList->Variable["GlassAlignType1"]["AlignRecipe"]
					=    PPID->GetAttribute("DATASECTION|GENERAL|BASIC"  , "Align recipe"     , "Value");
				JobDataList->Variable["GlassAlignType1"]["IMGSAVE"]
					=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Align image save" , "Value");
				JobDataList->Variable["GlassAlignType1"]["VISIONRECIPE"]
					=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe"    , "Value");
				JobDataList->Variable["GlassAlignType1"]["AlignType"] = GlassType;

				JobDataList->Start("GlassAlignType1");
			}

			if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				if (MMGCount == 1 && RunData->RunData["RUN"]["CONTINUE_MEA"] == "FALSE")
				{
					s_GPIB.TRecipe = PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Tester Recipe", "Value");
				}
			}

			Data->SetTimeOut(TimeOut);
    		Data->Seq++;
		break;

		case 3 :
			if( Data->CheckTimeOut() == false ) break;

			if( JobDataList->GetState("GlassAlignType1") 	!= jbsNone ) break;
			if( JobDataList->GetState("GlassAlignType2") 	!= jbsNone ) break;

			if( JobDataList->GetState("TCPIP_TesterGST")   	!= jbsNone ) break;
			if( JobDataList->GetState("TesterGST")   		!= jbsNone ) break;

//			if( RunData->RunData["RUN"]["MMG_PPID"] == "" && RunData->RunData["RUN"]["CONTINUE_MEA"] == "FALSE") JobDataList->Start("TCPIP_TesterINI_GST");
//			AutoTester->gbLot = false;

			SaveMCCLog("ALIGN","END");

			Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;

			if( JobDataList->GetState("MeasureRun")      	!= jbsNone ) break;

			PPID->LoadGlassTegPos();
            SaveMCCLog("MEA_PROCESSING","START");
			JobDataList->Variable["MeasureRun"]["Tester"] 		= "TRUE";
			JobDataList->Variable["MeasureRun"]["ContactSkip"] 	= "FALSE";
			JobDataList->Variable["MeasureRun"]["GLASSID"] 		= RunData->RunData["GLASS"]["GLASSID"];
			JobDataList->Variable["MeasureRun"]["STEPID"] 		= RunData->RunData["GLASS"]["STEP_ID"];

			JobDataList->Start("MeasureRun");

			Data->SetTimeOut(TimeOut);
    		Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;

			if( JobDataList->GetState("MeasureRun") 	 != jbsNone ) break;
			SaveMCCLog("MEA_PROCESSING","END");
			if( RunData->RunData["RUN"]["MMG_PPID"] != "" )
			{
				PPID->InitGlassTegPos();

				Data->Seq = 1;
				MMGCount++;

				RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
				RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(0);
				RunData->RunData["RUN"]["CURRENT_SCNT"] = IntToStr(0);
				RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(0);
				RunData->RunData["RUN"]["CURRENT_DCNT"] = "";
				break;
			}
			RunData->RunData["RUN"]["MMG_PPID"] = "";
			MMGCount = 1;

			SaveMCCLog("TESTER_MEA_FILE_SAVE","START");

			if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
			{
				JobDataList->Start("TCPIP_TesterGED");
			}
			else
			{
				JobDataList->Start("TesterGED");
			}

			Data->SetTimeOut(TimeOut);
			Data->Seq++;
		break;

		case 6 :
		{
			if( Data->CheckTimeOut() == false ) break;

			if( JobDataList->GetState("TCPIP_TesterGED") != jbsNone ) break;
			if( JobDataList->GetState("TesterGED") 		 != jbsNone ) break;
			//jeonjaehoon 20200413 : Send FTP Upload Path To Tester
//			{
//				String sTesterFullPath = AutoTester->TesterFTPPath;
//				std::unique_ptr <TStringList> SaveSendFile(new TStringList);
//				SaveSendFile->LoadFromFile(sTesterFullPath);
//
//				SaveSendFile->Clear();
//				SaveSendFile->SaveToFile(sTesterFullPath);
//			}

//			if( AutoTester->Simulation )
//			{
////				DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT","C:\\SUMDATA\\SUM\\GLASS.XML","");
//				DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT","OK","1,0,1,1|/l8520h61/tgc060/8n5a01/8n5a0101/FileName.dat|X:\TEST");
////				DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT",".\Tester\SUM_DATA\GLASSID00A10_ABCDE_7AXTT01_20171213_173527.txt","");
//			}
//			else
//			{
//				DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT","OK",AutoTester->GPDFile);
//			}
			ProcessTrackingData = 1;
			PPID->InitGlassTegPos();

			DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT",AutoTester->GPDFile,GlassType); // GlassType => A / B

//			if( GlassType == "A" )
//			{
//				DMCIMComm->FireEvent("PROCESS_STATUS_SEND","2"," ");
//			}
//			else
//			{
//				DMCIMComm->FireEvent("PROCESS_STATUS_SEND"," ","2");
//			}

			Data->Seq++;
		}
		break;

		case 7 :
			if(RunData->RunData["GLASS"]["CST_TYPE"] == "TSP") // OCTA CST
			{
			// 2017.01.18 DongBin Recipe 두개를 돌리기 위해서
				if( GlassType == "A" )                           // A Glass Run End
				{
					GlassType = "B";
					if( DMCIMComm->GlassData["PPID_B"] != "" )
					{
						Data->Seq = 1;                         // B Glass Run Start
						break;
					}
				}
				else                                           // B Glass Run End
				{
					GlassType = "A";                           // A Glass로 초기화
					Data->Seq++;
					break;
				}
			}
			else // OCTA CST가 아닐경우
			{
              	Data->Seq++;
				break;
            }
		break;

		case 8 :
			if( JobDataList->GetState("TesterLED") != jbsNone ) break;
			if( JobDataList->GetState("TCPIP_TesterLED") != jbsNone ) break;

			if( RunData->RunData["GLASS"]["LOT_END"] == "1" )
			{
				LogEqp->AddLog("[_AutoRun][ModeAlign] LOT END TRUE");

				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterLED");
				}
				else
				{
					JobDataList->Start("TesterLED");
				}

				Data->Seq++;
			}
			else
			{
				LogEqp->AddLog("[_AutoRun][ModeAlign] LOT END FALSE");

				Data->Seq = 9;
			}

		break;

		case 9 :
			if( JobDataList->GetState("TCPIP_TesterLED") != jbsNone ) break;
			if( JobDataList->GetState("TesterLED") 		 != jbsNone ) break;

			SaveMCCLog("TESTER_MEA_FILE_SAVE","END");

			Data->Seq++;
		break;

		case 10 :
			RunMode = Mode_Unloading;
			LogEqp->AddLog("[_AutoRun][ModeAlign]----------- END");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoRun::AutoRunSeq(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			DMCIMComm->FireEvent("AUTO_MODE_CHANGE_EVENT","2","");  // 2 : Auto Mode
			Data->Inc();
			break;

		case 1 :
			switch( RunMode )
        	{
				case Mode_None :
        			RunData->RunData["RUN"]["EXECUTE"] = "NONE";
					Data->Stop();
        			AutoTester->MeasureTime->Stop();
        		break;

				case Mode_Check :
        		break;

				case Mode_Loading :
					RunMode = Mode_Check;
					JobDataList->Start("ModeLoading");
        			AutoTester->MeasureTime->Stop();
        		break;

        		case Mode_Unloading :
					RunMode = Mode_Check;
					JobDataList->Start("ModeUnloading");
        			AutoTester->MeasureTime->Stop();
        		break;

        		case Mode_Exchange :
        			RunMode = Mode_Check;
        			JobDataList->Start("ModeExchange");
        			AutoTester->MeasureTime->Stop();
        		break;

        		case Mode_Align :
					RunMode = Mode_Check;
					JobDataList->Start("ModeAlign");
        			AutoTester->MeasureTime->Stop();
        		break;

        		case Mode_Recovery :
        			 RunMode = Mode_Check;
        			 JobDataList->Start("ModeRecovery");
        			 AutoTester->MeasureTime->Stop();
        		break;

        		case Mode_UnloadRecovery :
        			RunMode = Mode_Check;
        			JobDataList->Start("ModeUnloadRecovery");
        			AutoTester->MeasureTime->Stop();
        		break;

        		case Mode_VCR :
					 RunMode = Mode_Check;
        			 JobDataList->Start("ModeVCR");
        			 AutoTester->MeasureTime->Stop();
				break;

				case Mode_TFDC :
					RunMode = Mode_Check;
        			JobDataList->Start("ModeTFDC");
        			AutoTester->MeasureTime->Stop();
				break;
			}
			break;
	}
}
//---------------------------------------------------------------------------

void _AutoRun::MachineStatusSend()
{
	if( CIM_STATE.EQPSTATE != CIM_STATE.EQPSTATE_OLD )
	{
		CIM_STATE.EQPSTATE_OLD = CIM_STATE.EQPSTATE;

		DMCIMComm->FireEvent("PROCESS_STATE_CHANGE_REPORT",IntToStr(CIM_STATE.EQPSTATE),"");       //CIM MSG CODE : 1043
	}

	if( CIM_STATE.e_Machine_Mode != CIM_STATE.e_Machine_Mode_OLD )
	{
		CIM_STATE.e_Machine_Mode_OLD = CIM_STATE.e_Machine_Mode;

		DMCIMComm->FireEvent("STATE_CHANGE_EVENT",IntToStr(CIM_STATE.e_Machine_Mode),"");
	}

//	if( CIM_STATE.e_Machine_Mode != CIM_STATE.e_Machine_Mode_OLD )
//	{
//		CIM_STATE.e_Machine_Mode_OLD = CIM_STATE.e_Machine_Mode;
//
//		DMCIMComm->FireEvent("MACHINE_MODE_CHANGE_REPORT",IntToStr(CIM_STATE.e_Machine_Mode),"");
//	}
}
//---------------------------------------------------------------------------

void _AutoRun::CIMKInterlockCheck()
{
	//jeonjaehoon 20171212 : CIM Interlock add
	bool chkLiftup, chkLiftdown, chkShutterOpen, chkShutterClose;
	String LiftData, ShutterData = "";
	String Code = "";

	chkLiftup       = AutoStage->CheckLiftUp(Code);
	chkLiftdown     = AutoStage->CheckLiftDown(Code);
	chkShutterOpen  = AutoStage->CheckShutterOpen(Code);
	chkShutterClose = AutoStage->CheckShutterClose(Code);

	/*
	// Original Code
	if( chkLiftup 		== true )	{	LiftData 	= "1";	}
	else 							{	LiftData 	= "0";	}

	if( chkShutterOpen 	== true )	{	ShutterData = "1";	}
	else 							{	ShutterData = "0";	}
	*/

	// 180411 fixed by james
	// Exception ( off,off or on,on ) case
	if		( chkLiftup && !chkLiftdown )			{	LiftData 	= "1";	}
	else if	( !chkLiftup && chkLiftdown )			{	LiftData 	= "0";	}
	else	/* Lift Moving or Error */				{	LiftData	= "2";	}

	if		( chkShutterOpen && !chkShutterClose )	{	ShutterData = "1";	}
	else if ( !chkShutterOpen && chkShutterClose )	{	ShutterData = "0";	}
	else	/* Shuuter Moving or Error */			{	ShutterData = "2";	}

//	DMCIMComm->FireEvent("INTERLOCK_SIGNAL", LiftData, ShutterData);
}


void _fastcall _AutoRun::ModeRecovery(_JobData* Data)
{
	if( JobDataList->GetState("AutoRunSeq") != jbsRun ) return;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoRun][ModeRecovery]----------- START");
			RunData->RunData["RUN"]["EXECUTE"] = "Recovering for retest";

			Data->Seq++;
		break;

		case 1 :
			RunData->RunData["RUN"]["EXECUTE"] = "Being ready to test";

			JobDataList->Start("MakeRunReadyPos");
			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("MakeRunReadyPos") != jbsNone ) break;
			Data->Seq++;
		break;

		case 3 :
			PPID->InitGlassTegPos();
			Data->Seq++;
		break;

		case 4 :
			Data->Stop();
			RunMode = Mode_VCR;
			LogEqp->AddLog("[_AutoRun][ModeRecovery]----------- END");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoRun::ModeUnloadRecovery(_JobData* Data)
{
	if( JobDataList->GetState("AutoRunSeq") != jbsRun ) return;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoRun][ModeUnloadRecovery]----------- START");
			RunData->RunData["RUN"]["EXECUTE"] = "Recovering for unload";

			GlassType = "A";

			Data->Seq++;
		break;

		case 1 :
			Data->Seq++;
		break;

		case 2 :
			if ( JobDataList->GetState("MeasureRun") != jbsNone ) break;
			Data->Seq++;
		break;

		case 3 :
			PPID->InitGlassTegPos();

			Data->Seq++;
		break;

		case 4 :
			Data->Seq++;
		break;

		case 5 :
			Data->Stop();
			RunMode = Mode_Unloading;
			LogEqp->AddLog("[_AutoRun][ModeUnloadRecovery]----------- END");
		break;
	}
}
//---------------------------------------------------------------------------

// james 2018.08.07 : UnloadTimeout
void _fastcall _AutoRun::UnloadTimeout(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
		{
			LogEqp->AddLog("[_AutoRun][UnloadTimeout]----------- START");
			double dTimeout = StrToInt( TimeData->Value["TIMEOUT"]["Glass Unload Time Out"]["Value"] );
			if( dTimeout < 1 )
			{
				LogEqp->AddLog("[_AutoRun][UnloadTimeout]----------- Not Used");
				Data->Seq = 2;
				break;
            }
			Data->SetTimeOut( dTimeout );
			Data->Seq++;
        }
		break;

		case 1 :
		{
			if( Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[_AutoRun][UnloadTimeout]----------- ALARM END");
				Data->Alarm("5101");
				break;
			}

			if( JobDataList->GetState("ModeUnloading") == jbsRun )	{	break;	}

			Data->Seq++;
        }
		break;

		case 2 :
		{
			LogEqp->AddLog("[_AutoRun][UnloadTimeout]----------- END");
            Data->Stop();
        }
		break;
    }
}
//---------------------------------------------------------------------------


//HEEHO : 20210507 : TESTER FDC
void _fastcall _AutoRun::ModeTFDC(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoRun][TESTER FDC]----------- START");
			Data->Seq++;
		break;

		case 1 :
		{
			if( PosData->Value["ETC"]["TesterFDC"]["Value"] == "FALSE" )
			{
				LogEqp->AddLog("[_AutoRun][TesterFDC] USE = FALSE. SKIP");
				Data->Seq = 10;
				break;
			}

			EtcData->SetDefaultPath = "DATASECTION|ETC";
			int GlsCnt = StrToIntDef(EtcData->Value["Glass count"]["Value"],0);
			int IdxCnt = StrToIntDef(PosData->Value["ETC"]["TesterFDCGlsCnt"]["Value"],0);

			if( GlsCnt == 0 || IdxCnt == 0 )
			{
				LogEqp->AddLog("[_AutoRun][TesterFDC] GlasCnt = " + IntToStr(GlsCnt) + ", IdxCnt = " + IntToStr(IdxCnt)+". SKIP");
				Data->Seq = 10;
				break;
			}

			int mCnt = GlsCnt % IdxCnt;

			if( mCnt == 0 )
			{
				LogEqp->AddLog("[_AutoRun][TesterFDC] " + IntToStr(IdxCnt) + " / " + IntToStr(IdxCnt) + ". TESTER FDC RUN");
				Data->Seq++;
			}
			else
			{
				LogEqp->AddLog("[_AutoRun][TesterFDC] " + IntToStr(mCnt) + " / " + IntToStr(IdxCnt) + ". TESTER FDC PASS");
				Data->Seq = 10;
			}
        }
		break;


		case 2 :
		{
			JobDataList->Start("TesterFDC");
			Data->Seq++;
		}
		break;

		case 3 :
		{
			if ( JobDataList->GetState("TesterFDC") != jbsNone ) break;
			Data->Seq = 10;
		}

		case 10 :
			RunMode = Mode_Align;
			LogEqp->AddLog("[_AutoRun][TESTER FDC]----------- END");
			Data->Stop();
		break;
    }
}
//---------------------------------------------------------------------------

// 2017.01.18 DongBin Glass가 두장 올수 있으니 Glass정보 Set.
void _AutoRun::SetGlassInfo(String Type)
{
	String ppid 	= "PPID_" + Type;
	String glassid 	= "H_PANELID_" + Type;
	String recipeid = "RECIPEID_" + Type;
	String slotid 	= "SLOTID_" + Type;
	String prodid 	= "PRODUCTID_" + Type;
	String stepid 	= "STEPID_" + Type;
	String GlassType = "";
	String lotid 	= "LOTID_" + Type;
	String csttype 	= "CST_TYPE_" + Type;
	String prodtype = "PROD_TYPE_" + Type;
	String prodkind = "PROD_KIND_" + Type;
	String batchid  = "BATCHID_" + Type;
	String flowid   = "FLOWID_" + Type;
	String lotstart = "LOTSTART_" + Type;
	String lotend 	= "LOTEND_" + Type;

	//	String seqnum = "CASSETTE SEQUENCE NO_" + Type;
	//	String cstid = "CASSETTE_ID_" + Type;

	if( Type == "A")
	{
		GlassType = "A";
	}
	else
	{
		GlassType = "B";
	}

	RunData->RunData["GLASS"]["LOTID"]  			    	= DMCIMComm->GlassData[lotid];
	RunData->RunData["GLASS"]["PPID"]   					= DMCIMComm->GlassData[ppid];
	RunData->RunData["GLASS"]["RECIPENAME"]					= s_GPIB.TRecipe; // Tester Recipe.
	RunData->RunData["GLASS"]["SLOTID"]     				= DMCIMComm->GlassData[slotid];
	RunData->RunData["GLASS"]["GLASSID"]    				= DMCIMComm->GlassData[glassid];
	RunData->RunData["GLASS"]["PRODID"]    					= DMCIMComm->GlassData[prodid];
	RunData->RunData["GLASS"]["STEP_ID"]    				= DMCIMComm->GlassData[stepid];
	RunData->RunData["GLASS"]["TACTTIME"]     				= "0";
	RunData->RunData["GLASS"]["CST_TYPE"]    				= DMCIMComm->GlassData[csttype];
	RunData->RunData["GLASS"]["PROD_TYPE"]    				= DMCIMComm->GlassData[prodtype];
	RunData->RunData["GLASS"]["PROD_KIND"]    				= DMCIMComm->GlassData[prodkind];
	RunData->RunData["GLASS"]["BATCHID"]    				= DMCIMComm->GlassData[batchid];
	RunData->RunData["GLASS"]["FLOWID"]    					= DMCIMComm->GlassData[flowid];
	RunData->RunData["GLASS"]["GS_TIME"]      				= "0";
	RunData->RunData["GLASS"]["GE_TIME"]      				= "0";
	RunData->RunData["GLASS"]["RUN_GLASS"]   				= GlassType;
	RunData->RunData["GLASS"]["LOT_START"]   				= DMCIMComm->GlassData[lotstart];
	RunData->RunData["GLASS"]["LOT_END"]   					= DMCIMComm->GlassData[lotend];

//	RunData->RunData["GLASS"]["CASSETTE SEQUENCE NO"]    	= DMCIMComm->GlassData[seqnum];
//	RunData->RunData["GLASS"]["CASSETTE_ID"]    			= DMCIMComm->GlassData[cstid];

	LogEqp->AddLog("RUN_GLASS	: " + RunData->RunData["GLASS"]["RUN_GLASS"]);
	LogEqp->AddLog("LOTID		: " + RunData->RunData["GLASS"]["LOTID"]);
	LogEqp->AddLog("PPID		: " + RunData->RunData["GLASS"]["PPID"]);
//	LogEqp->AddLog("RECIPENAME	: " + RunData->RunData["GLASS"]["RECIPENAME"]);
	LogEqp->AddLog("SLOTID		: " + RunData->RunData["GLASS"]["SLOTID"]);
	LogEqp->AddLog("GLASSID		: " + RunData->RunData["GLASS"]["GLASSID"]);
	LogEqp->AddLog("PRODID		: " + RunData->RunData["GLASS"]["PRODID"]);
	LogEqp->AddLog("STEP_ID		: " + RunData->RunData["GLASS"]["STEP_ID"]);
	LogEqp->AddLog("CST_TYPE	: " + RunData->RunData["GLASS"]["CST_TYPE"]);
	LogEqp->AddLog("PROD_TYPE	: " + RunData->RunData["GLASS"]["PROD_TYPE"]);
	LogEqp->AddLog("PROD_KIND	: " + RunData->RunData["GLASS"]["PROD_KIND"]);
	LogEqp->AddLog("BATCHID		: " + RunData->RunData["GLASS"]["BATCHID"]);
	LogEqp->AddLog("FLOWID		: " + RunData->RunData["GLASS"]["FLOWID"]);
	LogEqp->AddLog("LOT_START	: " + RunData->RunData["GLASS"]["LOT_START"]);
	LogEqp->AddLog("LOT_END		: " + RunData->RunData["GLASS"]["LOT_END"]);

	RunData->Save();
}
//---------------------------------------------------------------------------
// Shinbh 2000820 	:	[Add] Glass ID DummyGlass Skip
bool _AutoRun::DummyCheck(String GlassID)
{
	if( GlassID.SubString(1,1) == "T" && GlassID.SubString(5,1) == "D" )
	{
		return true;
	}
	else
	{
		return false;
	}

}
//---------------------------------------------------------------------------
