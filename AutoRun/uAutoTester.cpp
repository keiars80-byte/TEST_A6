//---------------------------------------------------------------------------

#pragma hdrstop

#include "uAutoTester.h"

#include "uLogCommon.h"
#include "uCommon.h"
#include "uHWCommon.h"

#include "uXMLTimeData.h"
#include "uXMLRunData.h"
#include "uXMLPosData.h"

#include "uCommGPIB.h"

#include "uDMCIMComm.h"
#include "uCommTester.h"

#include "uFrmAutoRun.h"
//jeonjaehoon 20180109 : Tester GLS ID Change ( CIM GLSID -> VCR GLS ID)
#include "uAutoMeasure.h"
#include "uXMLPPID_4Head2.h"
#include "uXMLDataObjectN.h"
#include <memory>

#include "uLogCommon.h"
#include "u_GlobarVar.h"

#include <IniFiles.hpp>
//#include "clsFrmCommHostT8Z.h"
//#include "clsFrmCommHostT8B.h"
#include "uAutoRun.h"
#include "dm_MCC.h"

#define CNT_RESULT_FAIL 20000

//---------------------------------------------------------------------------

#pragma package(smart_init)

// P8 Auto Basis
const int SRQ_LOT_ID  = 82;  // 0x52;
const int SRQ_ACK_1   = 64;  // 0x40;
const int SRQ_ACK_2   = 76;  // 0x4C;
const int SRQ_TST     = 80;  // 0x50;
const int SRQ_LST     = 81;  // 0x51;
const int SRQ_LID     = 82;  // 0x52;
const int SRQ_CID     = 83;  // 0x53;
const int SRQ_RID     = 84;  // 0x54;
const int SRQ_GST     = 85;  // 0x55;
const int SRQ_INI     = 86;  // 0x56; // L3 Auto Keithley Type
const int SRQ_DID     = 86;  // 0x56;
const int SRQ_GED     = 87;  // 0x57;
const int SRQ_LED     = 88;  // 0x58;
const int SRQ_KID     = 89;  // 0x59;
const int SRQ_ETM     = 90;  // 0x5a;
const int SRQ_FDC	  = 99;	 // 0x63;
const int SRQ_MEA     = 100; // 0x64; // AP2 ADD
const int SRQ_MEA_K   = 101; // 0x65; // L3 Auto Keithley Type
const int SRQ_TR_D    = 101; // 0x65;
const int SRQ_TR_P    = 102; // 0x66;
const int SRQ_GR      = 104; // 0x68;
const int SRQ_DR      = 105; // 0x69;
const int SRQ_SUB1_D  = 108; // 0x6c;
const int SRQ_SUB1_P  = 109; // 0x6d;
const int SRQ_SUB2_D  = 110; // 0x6e;
const int SRQ_SUB2_P  = 111; // 0x6f;
const int SRQ_SUB3_D  = 112; // 0x70;
const int SRQ_SUB3_P  = 113; // 0x71;
const int SRQ_SUB4_D  = 114; // 0x72;
const int SRQ_SUB4_P  = 115; // 0x73;
const int SRQ_SUB5_D  = 116; // 0x74;
const int SRQ_SUB5_P  = 117; // 0x75;
const int SRQ_SUB6_D  = 118; // 0x76;
const int SRQ_SUB6_P  = 119; // 0x77;
const int SRQ_SUB7_D  = 120; // 0x78;
const int SRQ_SUB7_P  = 121; // 0x79;
const int SRQ_SUB8_D  = 122; // 0x7a;
const int SRQ_SUB8_P  = 123; // 0x7b;
const int SRQ_SUB9_D  = 124; // 0x7c;
const int SRQ_SUB9_P  = 125; // 0x7d;
const int SRQ_SUB10_D = 126; // 0x7e;
const int SRQ_SUB10_P = 127; // 0x7f;
//AP2 Leakage Add
const int SRQ_LEAK    = 200;
//---------------------------------------------------------------------------

_AutoTester *AutoTester;
//---------------------------------------------------------------------------

_AutoTester::_AutoTester()
{
    GPIB = new _CommGPIB;
	GPIB->Open();

    CommTester = new TCommTester;

    JobDataList->Add("TesterINI", jbl9, &TesterINI             );
    JobDataList->Add("TesterGST", jbl9, &TesterGST             );
    JobDataList->Add("TesterMEA", jbl9, &TesterMEA             );
    JobDataList->Add("TesterGED", jbl9, &TesterGED             );
    JobDataList->Add("TesterFDC", jbl9, &TesterFDC             );
	JobDataList->Add("TesterLST", jbl9, &TesterLST             );
	JobDataList->Add("TesterLED", jbl9, &TesterLED             );

    // P61
	JobDataList->Add("TesterINI_GST", jbl9, &TesterINI_GST         );
	JobDataList->Add("TesterINI_LST", jbl9, &TesterINI_LST         );

	JobDataList->Add("TesterTST", jbl9, &TesterTST             );

	JobDataList->Add("TesterINI_LST_GST", jbl9, &TesterINI_LST_GST             );

	JobDataList->Add("TesterLST_GST", jbl9, &TesterLST_GST             );

	JobDataList->Add("TCPIP_TesterINI", jbl9, &TCPIP_TesterINI       );
    JobDataList->Add("TCPIP_TesterTST", jbl9, &TCPIP_TesterTST       );
    JobDataList->Add("TCPIP_TesterTMS", jbl9, &TCPIP_TesterTMS       );
	JobDataList->Add("TCPIP_TesterRST", jbl9, &TCPIP_TesterRST       );
	JobDataList->Add("TCPIP_TesterGST", jbl9, &TCPIP_TesterGST       );
    JobDataList->Add("TCPIP_TesterMEA", jbl9, &TCPIP_TesterMEA       );
	JobDataList->Add("TCPIP_TesterGED", jbl9, &TCPIP_TesterGED       );
	JobDataList->Add("TCPIP_TesterINI_GST", jbl9, &TCPIP_TesterINI_GST   );
    JobDataList->Add("TCPIP_TesterINI_RST", jbl9, &TCPIP_TesterINI_RST   );

	JobDataList->Add("TCPIP_TesterLEAK", jbl9, &TCPIP_TesterLEAK      );

	JobDataList->Add("TCPIP_TesterLST", jbl9, &TCPIP_TesterLST       );
	JobDataList->Add("TCPIP_TesterLED", jbl9, &TCPIP_TesterLED       );

	JobDataList->Add("TCPIP_TesterINI_LST_GST", jbl9, &TCPIP_TesterINI_LST_GST       );
	JobDataList->Add("TCPIP_TesterINI_GST", jbl9, &TCPIP_TesterINI_GST       );
	JobDataList->Add("TCPIP_TesterLST_GST", jbl9, &TCPIP_TesterLST_GST       );
	JobDataList->Add("TCPIP_TesterGED_LED", jbl9, &TCPIP_TesterGED_LED       );

	JobDataList->Add("TCPIP_TesterINI_LST", jbl9, &TCPIP_TesterINI_LST       );

    ReadInfo();

	UseHead1 = false;
    UseHead2 = false;
    UseHead3 = false;
    UseHead4 = false;

	if( HWCommon->Simulation == false )
	{
		if( HWCommon->TesterPass == false ) NetDriveConnect("Tester Connect");
		if( HWCommon->VisionPass == false ) NetDriveConnect("Vision Image Connect");
		if( HWCommon->VisionPass == false ) NetDriveConnect("Vision Recipe Connect");
	}

    ElapseTimeList.Lot.Enabled   = false;
    ElapseTimeList.Glass.Enabled = false;

    OldlotNo = "";
    SheetCount = 1;

    MeasureTime = new  YESElapsedTime;
	LoadConfig();
	GEDData = new TStringList;

	FDCData_Load();

	sLEAK_DATA.Init();
}
//---------------------------------------------------------------------------

_AutoTester::~_AutoTester()
{
    if( GPIB        ) delete GPIB;
    if( MeasureTime ) delete MeasureTime;
    delete GEDData;
   if( CommTester  ) delete CommTester;
}
//---------------------------------------------------------------------------

// Kevin add : Copy Contact Images to Share folder of tester.
String _AutoTester::ImageCopyToTester(String Name, String Group, String SubSite)
{
    String sTarget = "";
//
////    String StepID   = DMCIMComm->GlassData["OPERID"];
//  String sProdID  = DMCIMComm->GlassData["PRODUCTID"];
//  String sCSTID   = DMCIMComm->GlassData["CSTID"];
//  String sLotID   = DMCIMComm->GlassData["LOTID"];
//  String sGlassID = DMCIMComm->GlassData["GLASSID"];
//
//  String glassid = "";
//
//  if( RunData->RunData["GLASS"]["VCRID"] != "" && (DMCIMComm->GlassData["GLASSID"] != RunData->RunData["GLASS"]["VCRID"]) )
//  {
//      glassid = RunData->RunData["GLASS"]["VCRID"];
//  }
//  else
//  {
//      glassid = DMCIMComm->GlassData["GLASSID"];
//  }
//
//  sTarget += sProdID  + "\\";
//  sTarget += sCSTID   + "\\";
//  sTarget += sLotID   + "\\";
//  sTarget += sGlassID + "\\";
//
//  if (DirectoryExists("Z:\\") == false)
//  {
//      LogTester->AddLog("[Fail] Contact Image Copy : Network drive disconnected");
//      return "";
//  }
//
////    Target = UpperCase(Target);
//
//  ForceDirectories(Target);
//
//  String SrcFile = "";
////    for (int i = 1; i < Name.Length(); i++)
////    {
////        if (Name[i] == '_')
////        {
////            Name[i] = '\\';
////        }
////    }
////    SrcFile = "Z:\\" + Name + "\\" + Group + "-" + SubSite + ".jpg";
//  String Year = FormatDateTime("YYYY",Now()) ;
//  String Month = FormatDateTime("MM",Now()) ;
//  String Day = FormatDateTime("DD",Now()) ;
//  SrcFile = "Z:\\" + IntToStr(StrToInt(Year)) + "\\" + IntToStr(StrToInt(Month)) + "\\" + IntToStr(StrToInt(Day))+ "\\" + Name + "_" + Group + "-" + SubSite + ".jpg";
//
//  String TargetFileName = glassid + "_" + Group + "-" + SubSite + FormatDateTime("_YYYYMMDD_hhnnss", Now()) + ".jpg";
//  TargetFileName = LowerCase(TargetFileName);
//
//  Target += TargetFileName;
//
//  if (FileExists(SrcFile) == true)
//  {
//      bool ret = CopyFile(SrcFile.c_str(), Target.c_str(), false);
//
//      if( ret == true ) LogTester->AddLog("Contact Image Copy  : " + Target);
//      else              LogTester->AddLog("[Fail] Contact Image Copy  : " + Target);
//  }
//  else
//  {
//      LogTester->AddLog("[Fail] Contact Image Copy : Source File Not found - " + SrcFile);
//      return "";
//  }
//  Target = ExtractFileName(Target);
//
//  return Target;
    return "";
}
//---------------------------------------------------------------------------

// 180509 Tester Communication Modify
void _fastcall _AutoTester::TCPIP_TesterLEAK(_JobData *Data)
{
    String MEA1_LEAK_USED = "";
    String MEA2_LEAK_USED = "";
    String MEA3_LEAK_USED = "";
    String MEA4_LEAK_USED = "";

    switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog("[START LEAKAGE SEQUENCE]");
            if( Simulation )
            {
                LogTester->AddLog("[TESTER PASS - END LEAKAGE SEQUENCE]");
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                Data->Stop();
                break;
            }
            RetryCount = 0;
            LEAK_DATA = "";
            Data->Seq++;
            break;

        case 1 :
            MEA1_LEAK_USED = RunData->RunData["MEA1"]["LEAK"];
            MEA2_LEAK_USED = RunData->RunData["MEA2"]["LEAK"];
            MEA3_LEAK_USED = RunData->RunData["MEA3"]["LEAK"];
            MEA4_LEAK_USED = RunData->RunData["MEA4"]["LEAK"];
            LogTester->AddLog("MEA1_LEAK_USED : " + MEA1_LEAK_USED + ", MEA2_LEAK_USED : " + MEA2_LEAK_USED );
            LogTester->AddLog("MEA3_LEAK_USED : " + MEA3_LEAK_USED + ", MEA4_LEAK_USED : " + MEA4_LEAK_USED );
            LEAK_DATA = "LKST," + MEA1_LEAK_USED + "," + MEA2_LEAK_USED + "," + MEA3_LEAK_USED + "," + MEA4_LEAK_USED;
            LogTester->AddLog("LEAK_DATA : " + LEAK_DATA );
            Data->Seq++;
            break;

        case 2 :
            CommTester->Send(LEAK_DATA);
            Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));

            LogTester->AddLog("2. SEND LEAK START (LKST)");
            LogTester->AddLog("3. WAIT FOR RECV LKST");
            Data->Seq++;
            break;

        case 3 :
            if( CommTester->CommMsg.GetRcvMsg(0) == "LKST" &&
                    CommTester->CommMsg.SendOK == true &&
                    CommTester->CommMsg.RecvOK == true )
            {
                LogTester->AddLog("4. RECV LKST");
                Data->Seq++;
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                break;
            }

            if (Data->CheckTimeOut() == true)
            {
                if (RetryCount++ < MAX_TESTER_RETRY)
                {
                    LogTester->AddLog("4. LEAK TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
                    Data->Seq--;
                    break;
                }
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                LogTester->AddLog("4. LEAK TIME OUT. JUMP TO ALARM");
//              if( !g_bYESFAB )
                {
                    Data->Alarm("3050");
                }
                break;
            }
            break;

        case 4 :
            if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
            {
                LogTester->AddLog("5. RECV OK");
                Data->Seq++;
            }
            else
            {
                LogTester->AddLog("5. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
                                  ", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
                LogTester->AddLog("6. MEA FAIL. JUMP TO ALARM");
//              if( !g_bYESFAB )
                {
                    Data->Alarm("3050");
                }
            }
            break;

        case 5 :
            CommTester->CommMsg.Init();
            Data->SetTimeOut(1800000);  //30Min
            LogTester->AddLog("6. WAIT FOR RECV LKED");
            Data->Seq++;
            break;

        case 6 :
            if( CommTester->CommMsg.GetRcvMsg(0) == "LKED" &&
                    CommTester->CommMsg.RecvOK == true )
            {
                LogTester->AddLog("7. RECV LKED");
                Data->Seq++;
                break;
            }

            if(Data->CheckTimeOut() == true)
            {
                LogTester->AddLog("7. LKED TIME OUT. JUMP TO ALARM");
//          if( !g_bYESFAB )
                {
                    Data->Alarm("3050");
                }
            }
            break;

        case 7 :
            if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
            {
                LogTester->AddLog("8. RECV OK");
                Data->Seq++;
            }
            else
            {
                LogTester->AddLog("8. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
                                  ", FL Result : " + CommTester->CommMsg.GetRcvMsg(2) +
                                  ", FR Result : " + CommTester->CommMsg.GetRcvMsg(3) +
                                  ", RL Result : " + CommTester->CommMsg.GetRcvMsg(4) +
                                  ", RR Result : " + CommTester->CommMsg.GetRcvMsg(5) );
                LogTester->AddLog("9. LEAK FAIL. JUMP TO ALARM");
                //Data->Alarm("3050");
                Data->Seq++;
            }
            break;

        case 8 :
            LogTester->AddLog("[END LEAKAGE SEQUENCE]");
            Data->Stop();
            break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterINI(_JobData *Data)
{

    String sRet = "";
    String Path = "";

//    GPIB->Monitoring();

    switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog("[***** Start - INI Sequence *****]");

            m_RetryCnt = 1;

			// JJangse 13.04.01 : Tester Sequence Display 추가
			//tmp
			GPIBCMD.SRQ_TST = "NONE";
			GPIBCMD.SRQ_LST = "NONE";
			GPIBCMD.SRQ_GST = "NONE";
			GPIBCMD.SRQ_MEA = "NONE";
			GPIBCMD.SRQ_GED = "NONE";
			GPIBCMD.SRQ_LST = "NONE";
			GPIBCMD.SRQ_LED = "NONE";
			//----------------------------------------------
//
//          //jeonjaehoon 20161227 : Tester_SW_Version load
//          Path = "V:\\Version.ini";
//          if( FileExists(Path) )
//          {
//              FDC_TESTER_VERSION_LOAD();
//          }
            Data->Seq++;
            break;

        case 1 :
            GPIB->WriteSrq(SRQ_INI);
            Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));
            Data->Seq++;
            break;

        case 2 :
//          if( GPIB->SRQ == true )
//          {
//              Data->Alarm(3050);
//              Data->Seq = CNT_RESULT_FAIL;
//              break;
//          }
            Data->Seq++;
            break;

        case 3 :
            if( Data->CheckTimeOut() == true )
			{
				//tmp
				if(m_RetryCnt >= 2)
                {
					Data->Alarm(3200);
                    Data->Seq = CNT_RESULT_FAIL;
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                    break;
                }
                m_RetryCnt++;
                LogTester->AddLog("INI Retry : " + IntToStr(m_RetryCnt));
                Data->Seq = 1;
                break;
            }


            if( GPIB->SRQ == true ) break; // SRQ 송신후 true를 확인
            if( GPIB->LACS     == false ) break; // 문자열 수신전 true를 확인

            sRet = GPIB->Read();

            if( sRet != "" )
            {
                if( sRet.Pos("INI") > 0 )
                {
                    Data->Seq++;
                }
                else
                {
					Data->Alarm(3200);
                    Data->Seq = CNT_RESULT_FAIL;
                }
                break;
            }
            break;

        case 4 :
//            GPIB->Monitoring();
			if( GPIB->SRQ == true ) break;


            LogTester->AddLog("GPIB INI Ack Send");

            GPIB->WriteSrq(SRQ_ACK_2);
            Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));
            Data->Seq++;
            break;

        case 5 :
            if( Data->CheckTimeOut() == true )
            {
				Data->Alarm(3200);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

            if( GPIB->SRQ == true )
            {
                Data->Alarm(3200);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
			}
//            GPIB->Monitoring();
			if( GPIB->SRQ == true ) break;
            PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
            LogTester->AddLog("[***** Finished - INI Sequence *****]");
            Data->Seq++;
            break;

        case CNT_RESULT_FAIL :
            break;

        default :
            Data->Stop();
    }


}
//---------------------------------------------------------------------------

void _AutoTester::AddToList(TStringList* lst, String sData)
{
	lst->Add(sData);
	LogTester->AddLog(sData);
}
//---------------------------------------------------------------------------

void _AutoTester::SaveLST()
{
    TStringList *lst = new TStringList;

	if( JobDataList->GetState("AutoRunSeq") == jbsRun || JobDataList->GetState("SemiAutoRun") == jbsRun )
	{
		s_GPIB.TRecipe = PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Tester Recipe", "Value");
		LogTester->AddLog("LST Recipe : " + s_GPIB.TRecipe);
	}

	GLASS_DATA.FLOWID         	 =          RunData->RunData["GLASS"]["FLOWID"];//DMCIMComm->GlassData["FLOWID_A"]  	  ;
	GLASS_DATA.STEPID          	 =          RunData->RunData["GLASS"]["STEP_ID"];//DMCIMComm->GlassData["STEPID_A"]      ;
	GLASS_DATA.PRODUCTID         =          RunData->RunData["GLASS"]["PRODID"];//DMCIMComm->GlassData["PRODUCTID_A"]   ;
	GLASS_DATA.PROD_TYPE         =          RunData->RunData["GLASS"]["PROD_TYPE"];//DMCIMComm->GlassData["PROD_TYPE_A"]   ;
	GLASS_DATA.PPID              =          RunData->RunData["GLASS"]["PPID"];//DMCIMComm->GlassData["PPID_A"]        ;
	GLASS_DATA.BATCHID           =          RunData->RunData["GLASS"]["BATCHID"];//DMCIMComm->GlassData["BATCHID"]       ;
	GLASS_DATA.H_PANELID         =          RunData->RunData["GLASS"]["GLASSID"];//DMCIMComm->GlassData["H_PANELID_A"]   ;
	GLASS_DATA.E_PANELID         =          RunData->RunData["GLASS"]["GLASSID"];//DMCIMComm->GlassData["E_PANELID_A"]   ;
	GLASS_DATA.LOTID			 =          RunData->RunData["GLASS"]["LOTID"];//DMCIMComm->GlassData["LOTID_A"]		  ;

    if (s_GPIB.TRecipe == "")
    {
		s_GPIB.TRecipe = "TEST";
	}
	AddToList( lst, "[GLASS_DATA]");
	AddToList( lst, "FLOWID=" + GLASS_DATA.FLOWID.Trim());
	AddToList( lst, "FLOWNAME=" + GLASS_DATA.FLOWID.Trim());
	AddToList( lst, "STEPID=" + GLASS_DATA.STEPID.Trim());
	AddToList( lst, "STEPNAME=" + GLASS_DATA.STEPID.Trim());
	AddToList( lst, "PRODUCTID=" + GLASS_DATA.PRODUCTID.Trim());
	AddToList( lst, "LOTPPID=" + GLASS_DATA.PPID.Trim());
	AddToList( lst, "GLASSCNT=3");
	AddToList( lst, "MGLASSCNT=3");
	AddToList( lst, "INCSTID=2FH0057F");
	AddToList( lst, "OUTCSTID=2FH0057F");
//	AddToList( lst, "LOTID=" + GLASS_DATA.LOTID.Trim());
	AddToList( lst, "EQPID=" + s_GPIB.m_ModuleID);
	AddToList( lst, "EQPSTATE=ONREMOTE");
	AddToList( lst, "OPERID=OPERID");
	AddToList( lst, "COORD=COORD");
	AddToList( lst, "RECIPE=" + s_GPIB.TRecipe);


//	AddToList( lst, "FILE_VERSION=1.0.0");
//	AddToList( lst, "MODULETYPE=" + s_GPIB.m_ModuleType );
//	AddToList( lst, "MODULEID=" + s_GPIB.m_ModuleID);
//    AddToList( lst, "PROCESSID=" + LowerCase(GLASS_DATA.PROCESSID.Trim()));
//	AddToList( lst, "PRODUCTID=" + LowerCase(GLASS_DATA.PRODUCTID.Trim()));
//	AddToList( lst, "STEPID=" + LowerCase(GLASS_DATA.STEPID.Trim()));
//	AddToList( lst, "PROD_TYPE=" + LowerCase(GLASS_DATA.PROD_TYPE.Trim()));
//	AddToList( lst, "BATCHID=" + LowerCase(GLASS_DATA.BATCHID.Trim()));
//	AddToList( lst, "H_PANELID=" + LowerCase(GLASS_DATA.H_PANELID.Trim()));
//	AddToList( lst, "E_PANELID=" + LowerCase(GLASS_DATA.E_PANELID.Trim()));
//	AddToList( lst, "USER=" + RunData->RunData["RUN"]["USER"]);
//	if (CheckSystemType() == "Z")
//	{
//		AddToList( lst, "COMP_COUNT=" + IntToStr(GLASS_DATA.COMP_COUNT));
//	}
//	if (CheckSystemType() == "B")
//	{
//		AddToList( lst, "COMP_COUNT=" + GLASS_DATA.COMP_COUNT_B.Trim());
//	}

//	AddToList( lst, "PPID=" + LowerCase(GLASS_DATA.PPID.Trim()));
//	AddToList( lst, "HEADER_CODE=" + s_GPIB.m_Code);
//	AddToList( lst, "RECIPE=" + s_GPIB.TRecipe);
//	AddToList( lst, "RECNT=" + PosData->Value["ETC"]["MEA_RETRY_COUNT"]["Value"]);


	// Kevin add : GST Data format modify.
	String tmpGstName = GLASS_DATA.LOTID.Trim() + ".info";

	String Src;
	Src = ExtractFilePath(Application->ExeName);
	Src = Src + "Tester\\" + Trim(tmpGstName);

    lst->SaveToFile(Src);
	String Dest = LstPath + tmpGstName;

	LogTester->AddLog("[] Source LST File : " + Src);
	LogTester->AddLog("[] Destination LST File : " + Dest) ;

	CopyFile(Src.c_str(), Dest.c_str(), false);

    delete lst;


}
//---------------------------------------------------------------------------

void _AutoTester::SaveGST()
{

	TStringList *lst = new TStringList;

	if( JobDataList->GetState("AutoRunSeq") == jbsRun || JobDataList->GetState("SemiAutoRun") == jbsRun )
	{
		s_GPIB.TRecipe = PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Tester Recipe", "Value");
		LogTester->AddLog("GST Recipe : " + s_GPIB.TRecipe);
	}

	GLASS_DATA.H_PANELID         =          RunData->RunData["GLASS"]["GLASSID"];
	GLASS_DATA.E_PANELID         =          RunData->RunData["GLASS"]["GLASSID"];
	GLASS_DATA.SLOTID			 =			RunData->RunData["GLASS"]["SLOTID"];
	GLASS_DATA.PROCESSID         =          DMCIMComm->GlassData["PROCESSID_A"];
	GLASS_DATA.PRODUCTID         =          RunData->RunData["GLASS"]["PRODID"];
	GLASS_DATA.STEPID          	 =          RunData->RunData["GLASS"]["STEP_ID"];
	GLASS_DATA.PROD_TYPE         =          RunData->RunData["GLASS"]["PROD_TYPE"];
	GLASS_DATA.BATCHID           =          RunData->RunData["GLASS"]["BATCHID"];
	GLASS_DATA.COMP_COUNT		 =			DMCIMComm->GlassData["COMP_COUNT_A"];
	GLASS_DATA.PPID              =          RunData->RunData["GLASS"]["PPID"];
	GLASS_DATA.LOTID			 =          RunData->RunData["GLASS"]["LOTID"];
	GLASS_DATA.GST_TIME			 =			RunData->RunData["GLASS"]["GS_TIME"];

	if (s_GPIB.TRecipe == "")
	{
		s_GPIB.TRecipe = "TEST";
	}
	AddToList( lst, "H_PANELID=" + GLASS_DATA.H_PANELID.Trim());
	AddToList( lst, "E_PANELID=" + GLASS_DATA.E_PANELID.Trim());
	AddToList( lst, "SLOTID=" 	 + GLASS_DATA.SLOTID.Trim());
	AddToList( lst, "GLASSPPID=" + GLASS_DATA.PPID.Trim());
	AddToList( lst, "CELLCNT=1 " );
	AddToList( lst, "MPOINTCNT=1 " );
	AddToList( lst, "TOTALPCNT=1 ");
	AddToList( lst, "TESTTPCNT=1 ");
	AddToList( lst, "GLASSSTARTTIME=" + GLASS_DATA.GST_TIME.Trim());
	AddToList( lst, "RECNT=" + PosData->Value["ETC"]["MEA_RETRY_COUNT"]["Value"]);
	AddToList( lst, "LOTID=" + GLASS_DATA.LOTID.Trim());
	AddToList( lst, "USER=" + RunData->RunData["RUN"]["USER"]);
	AddToList( lst, "COMP_COUNT=" + GLASS_DATA.COMP_COUNT.Trim() );
	AddToList( lst, "PPID=" + GLASS_DATA.PPID.Trim() );
	AddToList( lst, "HEADER_CODE=" + s_GPIB.m_Code );
	AddToList( lst, "RECIPE=" + s_GPIB.TRecipe );

	// Kevin add : GST Data format modify.
	String tmpGstName = GLASS_DATA.H_PANELID.Trim() + ".info";

	String Src;
	Src = ExtractFilePath(Application->ExeName);
	Src = Src + "Tester\\" + Trim(tmpGstName);

	lst->SaveToFile(Src);
	String Dest = GstPath + tmpGstName;

	LogTester->AddLog("[] Source GST File : " + Src);
	LogTester->AddLog("[] Destination GST File : " + Dest) ;

    CopyFile(Src.c_str(), Dest.c_str(), false);

	delete lst;


//  TStringList *lst = new TStringList;
//
//  RunData->RunData["GLASS"]["GE_TIME"] = "0";
//
//  // Kevin 2016.07.26 : SAMPLE_FLAG Add
//  String sCstSeqNo = DMCIMComm->GlassData["CASSETTE SEQUENCE NO"];
//  String sGlassID = DMCIMComm->GlassData["GLASSID"];
//
//  String sShopID = "ARRAY";
//
//  AddToList( lst,"[GLASS_DATA]");
//  AddToList( lst,"FILE_VERSION=1.0.0");
//  AddToList( lst,"OPERATORID="   + RunData->RunData["RUN"]["USER"]);
//  AddToList( lst,"SHOPID="       + sShopID);
//  AddToList( lst,"EQID="         + ModuleID);
//  AddToList( lst,"SUBEQID="      + DMCIMComm->GlassData["SUBEQID"]);
//  AddToList( lst,"GLASSID="      + DMCIMComm->GlassData["GLASSID"]);
//  AddToList( lst,"LOTID="        + DMCIMComm->GlassData["LOTID"]);
//  AddToList( lst,"PRODUCTID="    + DMCIMComm->GlassData["PRODUCTID"]);
//  AddToList( lst,"PROCESSID="    + DMCIMComm->GlassData["PROCESSID"]);
//  AddToList( lst,"CSTID="        + DMCIMComm->GlassData["CSTID"]);
//  AddToList( lst,"SLOTID="       + DMCIMComm->GlassData["SLOTNO"]);
//  AddToList( lst,"RECIPEID="     + DMCIMComm->GlassData["PPID"]);
//  AddToList( lst,"RECIPENAME="   + DMCIMComm->GlassData["PPID"]);
//  AddToList( lst,"START_TIME="   + RunData->RunData["GLASS"]["GS_TIME"]);
//  AddToList( lst,"END_TIME="     + RunData->RunData["GLASS"]["GE_TIME"]);
//  AddToList( lst,"TACTTIME="     + RunData->RunData["GLASS"]["TACTTIME"]);
//  AddToList( lst,"OWNERCODE="    + DMCIMComm->GlassData["OWNERCODE"]);
//  AddToList( lst,"OWNERTYPE="    + DMCIMComm->GlassData["OWNERTYPE"]);
//  AddToList( lst,"PRODUCTGROUP=" + DMCIMComm->GlassData["PRODUCTGROUP"]);
//  AddToList( lst,"PRODUCTTYPE="  + DMCIMComm->GlassData["PRODUCTTYPE"]);
//  AddToList( lst,"THICKNESS="    + DMCIMComm->GlassData["THICKNESS"]);
//  // Kevin 2016.07.26 : SAMPLE_FLAG Add
////    AddToList( lst,"SAMPLE_FALG="  + DMCIMComm->GetData(sCstSeqNo,sGlassID,"SAMPLE_FALG"));//DMCIMComm->GlassData["THICKNESS"]);
//
//  // Kevin add : GST Data format modify.
//  String tmpGstName = "GST.ini";
//
//  String Src;
//  Src = ExtractFilePath(Application->ExeName);
//  Src = Src + "Tester\\" + Trim(tmpGstName);
//
//  lst->SaveToFile(Src);
//  String Dest = GstPath + tmpGstName;
//
//  LogTester->AddLog("[] Source GST File : " + Src);
//  LogTester->AddLog("[] Destination GST File : " + Dest) ;
//
//  CopyFile(Src.c_str() , Dest.c_str()  , false);
//
//  delete lst;

}
//---------------------------------------------------------------------------

void _AutoTester::SaveGED()
{
//  TStringList *lst = new TStringList;
//
//  String sShopID = "ARRAY";
//
//  // Kevin 2016.07.26 : SAMPLE_FLAG Add
//  String sCstSeqNo = DMCIMComm->GlassData["CASSETTE SEQUENCE NO"];
//  String sGlassID = DMCIMComm->GlassData["GLASSID"];
//
//  AddToList( lst,"[GLASS_DATA]");
//  AddToList( lst,"FILE_VERSION=1.0.0");
//  AddToList( lst,"OPERATORID="   + RunData->RunData["RUN"]["USER"]);
//  AddToList( lst,"SHOPID="       + sShopID);
//  AddToList( lst,"EQID="         + ModuleID);
//  AddToList( lst,"SUBEQID="      + DMCIMComm->GlassData["SUBEQID"]);
//  AddToList( lst,"GLASSID="      + DMCIMComm->GlassData["GLASSID"]);
//  AddToList( lst,"LOTID="        + DMCIMComm->GlassData["LOTID"]);
//  AddToList( lst,"PRODUCTID="    + DMCIMComm->GlassData["PRODUCTID"]);
//  AddToList( lst,"PROCESSID="    + DMCIMComm->GlassData["PROCESSID"]);
//  AddToList( lst,"CSTID="        + DMCIMComm->GlassData["CSTID"]);
//  AddToList( lst,"SLOTID="       + DMCIMComm->GlassData["SLOTID"]);
//  AddToList( lst,"RECIPEID="     + DMCIMComm->GlassData["PPID"]);
//  AddToList( lst,"RECIPENAME="   + DMCIMComm->GlassData["PPID"]);
//  AddToList( lst,"START_TIME="   + RunData->RunData["GLASS"]["GS_TIME"]);
//  AddToList( lst,"END_TIME="     + RunData->RunData["GLASS"]["GE_TIME"]);
//  AddToList( lst,"TACTTIME="     + RunData->RunData["GLASS"]["TACTTIME"]);
//  AddToList( lst,"OWNERCODE="    + DMCIMComm->GlassData["OWNERCODE"]);
//  AddToList( lst,"OWNERTYPE="    + DMCIMComm->GlassData["OWNERTYPE"]);
//  AddToList( lst,"PRODUCTGROUP=" + DMCIMComm->GlassData["PRODUCTGROUP"]);
//  AddToList( lst,"PRODUCTTYPE="  + DMCIMComm->GlassData["PRODUCTTYPE"]);
//  AddToList( lst,"THICKNESS="    + DMCIMComm->GlassData["THICKNESS"]);
//  // Kevin 2016.07.26 : SAMPLE_FLAG Add
////    AddToList( lst,"SAMPLE_FALG="  + DMCIMComm->GetData(sCstSeqNo,sGlassID,"SAMPLE_FALG"));//DMCIMComm->GlassData["THICKNESS"]);
//
//  // Kevin add : GST Data format modify.
//  String tmpGstName = "GST.ini";
//
//  String Src;
//  Src = ExtractFilePath(Application->ExeName);
//  Src = Src + "Tester\\" + Trim(tmpGstName);
//
//  lst->SaveToFile(Src);
//  String Dest = GstPath + tmpGstName;
//
//  LogTester->AddLog("[] Source GST File : " + Src);
//  LogTester->AddLog("[] Destination GST File : " + Dest) ;
//
//  CopyFile(Src.c_str() , Dest.c_str()  , false);
//
//  delete lst;

}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterGST(_JobData *Data)
{

    String sRet = "";
    String str  = "";
	String FileName = s_GPIB.Common_Dir_Path + GLASS_DATA.H_PANELID.Trim() + ".info";
	int  TimeOut ;

//    GPIB->Monitoring() ;

	switch(Data->Seq )
    {
        case 0 :
            LogTester->AddLog("[***** Start - GST Sequence *****]");

            GPIBCMD.SRQ_GST = "START";
			GPIBCMD.SRQ_MEA = "NONE";
			GPIBCMD.SRQ_GED = "NONE";
			GPIBCMD.SRQ_LST = "NONE";
            GPIBCMD.SRQ_LED = "NONE";

			m_RetryCnt_Net = 1; // abysmaleye 12.01.18 : Reconnect_NetworkDrive 추가
            Data->Seq++;
            break;

		case 1 :
			// abysmaleye 11.07.28 : Tester 공유 폴더 Path
			if(DirectoryExists(s_GPIB.Common_Dir_Path) == false)
			{
				if( m_RetryCnt_Net >= s_GPIB.GPIB_RETRY ) // abysmaleye 12.01.18 : Reconnect_NetworkDrive 추가
				{
					// tood alarmcode
					Data->Alarm(3202);
					Data->Seq = CNT_RESULT_FAIL;
					PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

					break;
				}
				else
				{
					// abysmaleye 12.01.18 : Reconnect_NetworkDrive 추가
					Reconnect_NetworkDrive();
					m_RetryCnt_Net++;
					Data->Seq = 1;
					break;
				}
			}
			Data->Seq++;
			break;

        case 2 :
            m_RetryCnt = 1;
            Data->Seq++;
            break;

        case 3 :
//            GPIB->Monitoring();
			if( GPIB->SRQ == true ) break;

			LogTester->AddLog("[GPIB] LST - SaveFile_LST [START]");
			SaveLST();
			LogTester->AddLog("[GPIB] LST - SaveFile_LST [END]");

			LogTester->AddLog("[GPIB] GST - SaveFile_GST [START]");
			SaveGST();
			LogTester->AddLog("[GPIB] GST - SaveFile_GST [END]");

			// JJangse 14.02.25 : GST.info 파일 생성 관련
			if( FileExists(FileName) == true )
			{
				LogTester->AddLog("[GPIB] GST - SaveFile_GST Exist!!!!!");
				Data->Seq++;
			}
			else
			{
				LogTester->AddLog("[GPIB] GST - SaveFile_GST Not Exist!!!!! -Return Seq : 1");
				Data->Seq = 1;
			}
            break;

        case 4 :
            // JJangse 14.02.25 : GST.info 파일 생성 관련
            if( FileExists(FileName) == true )
            {
                GPIB->WriteSrq(SRQ_GST);
                TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
                Data->SetTimeOut(TimeOut);
                Data->Seq++;
            }
            else
            {
                Data->Seq = 3;
            }
            break;

        case 5 :
            Data->Seq++;
            break;

        case 6 :
            if (Data->CheckTimeOut() == true)
            {
                if( m_RetryCnt >= s_GPIB.GPIB_RETRY )
                {
                    // todo alarm code
					Data->Alarm(3202);
                    Data->Seq = CNT_RESULT_FAIL;
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

                    break;
                }
                m_RetryCnt++;
                Data->Seq = 3;
                break;
            }

            if( GPIB->SRQ == true ) break; // SRQ 송신후 true를 확인
            if( GPIB->LACS     == false ) break; // 문자열 수신전 true를 확인

            sRet = GPIB->Read() ;

            if( sRet != "" )
            {
                if( sRet.Pos("GST") > 0 ) //if( sRet == "GST" )
                {
                    Data->Seq ++;
					PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);

                }
                else
                {
                    // todo alarm code
					Data->Alarm(3202);
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

                    Data->Seq = CNT_RESULT_FAIL;
                }
            }
            break;

        case 7 :
//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;

            LogTester->AddLog("GPIB GST Ack Send");
            GPIB->WriteSrq(SRQ_ACK_2);
            TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

        case 8 :
            if( GPIB->SRQ == true )
            {
                // todo alarm code
				Data->Alarm(3202);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

                Data->Seq = CNT_RESULT_FAIL;
                break;
            }
            Data->Seq++;
            break;

        case 9 :
            if (Data->CheckTimeOut() == true)
            {
                // todo alarm code
				Data->Alarm(3202);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;
            if( GPIB->TACS     == false ) break; // 문자열 송신전 true를 확인

			// todo slot no                                             // 1 -> Lot Start Time
			str = "gst," + GLASS_DATA.H_PANELID.Trim() + "," + "1" ;//GLASS_DATA. FSlotID;
            GPIB->Write(str);
            LogTester->AddLog("Glass Information : " + str);
			Data->Seq++;
            break;

        case 10 :
//            GPIB->Monitoring() ;

            if( GPIB->SRQ == true )
            {
                // todo alarm code
                Data->Alarm(3202);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

            if( GPIB->SRQ == true ) break;

            LogTester->AddLog("[***** Finished - GST Sequence *****]");
            Data->Seq++;
            break;

        case CNT_RESULT_FAIL :
            GPIBCMD.SRQ_GST = "ERROR";
            break;

        default :
            GPIBCMD.SRQ_GST = "END";
            Data->Stop();
    }

}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterGED(_JobData *Data)
{

//  if(s_SysLoad.SR_GPIB == false || GPIB->TesterUsed == false)
//  {
//      CIM_DATA.DATA_PATH = "C:\GLSID_Test.GLS"; // 동우 File Path
//      CIM_DATA.JUGETYPE  = "OK";                // 동우 Judgement (OK, NG)
//      // JJangse 12.03.16 : Judgement관련 수정
//      /*
//      CIM_DATA.FL_JUDGE  = "OK";
//      CIM_DATA.FR_JUDGE  = "OK";
//      CIM_DATA.RL_JUDGE  = "OK";
//      CIM_DATA.RR_JUDGE  = "OK";
//      */
//      CIM_DATA.DISK      = "LOCALDISK";         // 동우 DISK(FILESERVER or LOCALDISK)
//      CIM_DATA.FTP_CONNECT = "F";
//      CIM_DATA.SAVE_OK     = "F";
//      CIM_DATA.FTP_IP_ADDRESS = "192.168.72.70";
//
//      return CNT_RESULT_SUCC;
//  }

    String sRet = "";
    String strGED = "";
    String str  = "";
    String OldFile = "";
    String NewFile = "";
    String sFDCUpload = "1";

    //int nPos = 0;
    //int nCount = 0;
    String sData = "";
    String RData[15];

    int  TimeOut ;

//    GPIB->Monitoring() ;

    switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog( "[***** Start - GED Sequence *****]");
            GPIBCMD.SRQ_GED = "START";
//          CIM_DATA.JUGETYPE  = "OK";                // 동우 Judgement (OK, NG)
            m_RetryCnt = 1;
            Data->Seq++;
            break;

        case 1 :
//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;

            GPIB->WriteSrq(SRQ_GED);

            TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

        case 2 :
//          if( GPIB->SRQ == true )
//          {
//              // todo alarm code
//              Data->Alarm(3050);
//              Data->Seq = CNT_RESULT_FAIL;
//              break;
//          }
            Data->Seq++;
            break;

		case 3 :
		{
            if( Data->CheckTimeOut() == true)
            {
                if( m_RetryCnt >= s_GPIB.GPIB_RETRY )
                {
                    // todo alarm code
					Data->Alarm(3205);
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                    Data->Seq = CNT_RESULT_FAIL;
                    break;
                }
                m_RetryCnt++;
                Data->Seq = 1;
                break;
            }

//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break; // SRQ 송신후 true를 확인
            if( GPIB->LACS     == false ) break; // 문자열 수신전 true를 확인

            sRet = GPIB->Read();
			strGED = sRet.SubString(1, 3); // GED

            //jeonjaehoon 20170714 : Tester FTP Upload fail 시 FDC로 보고(김경수대리요청)
//          sRet = sRet.SubString(5, sRet.Length() - 4); // 파일명
//          sFDCUpload = sRet.SubString(sRet.Length(), sRet.Length());
			//Shinbh 20201208	:	GED Result , Path
			String data_ret = sRet.SubString(5, 1);                // 결과 0 : OK  / 1 : Fail  / 2 : 중복
			FDC_Upload_Path = s_GPIB.GPD_PATH + sRet.SubString(7,sRet.Length() - 6); // Upload Path


            if( strGED != "" )
			{
                if(strGED == "GED")
                {
                    Data->Seq++;
                    GEDData->CommaText = sRet;
                }
                else
                {
                    // todo alarm code
					Data->Alarm(3205);
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                    Data->Seq = CNT_RESULT_FAIL;
				}
			}
		}
		break;

        case 4 :
            if( Data->CheckTimeOut() == true)
            {
                // todo alarm code
				Data->Alarm(3205);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;

            LogTester->AddLog("GPIB GED Ack Send");
            GPIB->WriteSrq(SRQ_ACK_2);
            TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

        case 5 :
            if( Data->CheckTimeOut() == true)
            {
                // todo alarm code
				Data->Alarm(3205);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

            if( GPIB->SRQ == true )
            {
                // todo alarm code
                Data->Alarm(3205);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

//            GPIB->Monitoring() ;
            if( GPIB->SRQ == true ) break;

            LogTester->AddLog("[***** Finished - GED Sequence *****]");
            Data->Seq++;
            break;
        case 6 :
            {

                if (GEDData->Count >= 3)
				{
						//tmp
//                    _SaveType SaveType = savDont;;
//                    if (GEDData->Strings[1] == "1") SaveType =  savLocal; ;
//                    if (GEDData->Strings[1] == "2") SaveType =  savRemote;; ;

                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                       //tmp
//                    if (frmCommHostT8Z)
//                    {
//                        frmCommHostT8Z->SendGlassData(1, 0, GEDData->Strings[2], SaveType);
//                    }
//                    if (frmCommHostT8B)
//                    {
//                        frmCommHostT8B->SendGlassData(1, 0, GEDData->Strings[2], SaveType);
//                    }

                }
			}
//			DMCIMComm->FireEvent("GLS_DCOL",sPath,GLASS_DATA.H_PANELID.Trim());

            Data->Seq++;
            break;


        case CNT_RESULT_FAIL :
            GPIBCMD.SRQ_GED = "ERROR";
            break;

        default :
            GPIBCMD.SRQ_GED = "END";
            Data->Stop();
    }

}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterLST(_JobData *Data)
{

    String sRet = "";
	String str  = "";
	String FileName = s_GPIB.Common_Dir_Path + GLASS_DATA.LOTID.Trim() + ".info";
	int  TimeOut ;

//    GPIB->Monitoring() ;

	switch(Data->Seq )
	{
        case 0 :
			LogTester->AddLog("[***** Start - LST Sequence *****]");

			GPIBCMD.SRQ_LST = "START";
			GPIBCMD.SRQ_GST = "NONE";
			GPIBCMD.SRQ_MEA = "NONE";
            GPIBCMD.SRQ_GED = "NONE";
			GPIBCMD.SRQ_LED = "NONE";

			m_RetryCnt_Net = 1; // abysmaleye 12.01.18 : Reconnect_NetworkDrive 추가
            Data->Seq++;
            break;

		case 1 :
			// abysmaleye 11.07.28 : Tester 공유 폴더 Path
			if(DirectoryExists(s_GPIB.Common_Dir_Path) == false)
			{
				if( m_RetryCnt_Net >= s_GPIB.GPIB_RETRY ) // abysmaleye 12.01.18 : Reconnect_NetworkDrive 추가
				{
					// tood alarmcode
					Data->Alarm(3201);
					Data->Seq = CNT_RESULT_FAIL;
					PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

					break;
				}
				else
				{
					// abysmaleye 12.01.18 : Reconnect_NetworkDrive 추가
					Reconnect_NetworkDrive();
					m_RetryCnt_Net++;
					Data->Seq = 1;
					break;
				}
			}
			Data->Seq++;
			break;

		case 2 :
            m_RetryCnt = 1;
            Data->Seq++;
            break;

        case 3 :
//            GPIB->Monitoring();
			if( GPIB->SRQ == true ) break;

			LogTester->AddLog("[GPIB] GST - SaveFile_LST [START]");
			SaveLST();
			LogTester->AddLog("[GPIB] GST - SaveFile_LST [END]");

			// JJangse 14.02.25 : GST.info 파일 생성 관련
			if( FileExists(FileName) == true )
			{
				LogTester->AddLog("[GPIB] LST - SaveFile_LST Exist!!!!!");
				Data->Seq++;
			}
			else
			{
				LogTester->AddLog("[GPIB] LST - SaveFile_LST Not Exist!!!!! -Return Seq : 1");
				Data->Seq = 1;
			}
            break;

        case 4 :
            // JJangse 14.02.25 : GST.info 파일 생성 관련
            if( FileExists(FileName) == true )
            {
				GPIB->WriteSrq(SRQ_LST);
				TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
                Data->SetTimeOut(TimeOut);
                Data->Seq++;
            }
            else
            {
                Data->Seq = 3;
            }
            break;

        case 5 :
            Data->Seq++;
            break;

        case 6 :
            if (Data->CheckTimeOut() == true)
            {
                if( m_RetryCnt >= s_GPIB.GPIB_RETRY )
                {
                    // todo alarm code
					Data->Alarm(3201);
                    Data->Seq = CNT_RESULT_FAIL;
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

                    break;
                }
                m_RetryCnt++;
                Data->Seq = 3;
                break;
            }

            if( GPIB->SRQ == true ) break; // SRQ 송신후 true를 확인
            if( GPIB->LACS     == false ) break; // 문자열 수신전 true를 확인

            sRet = GPIB->Read() ;

            if( sRet != "" )
            {
                if( sRet.Pos("LST") > 0 ) //if( sRet == "GST" )
                {
                    Data->Seq ++;
					PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);

                }
                else
                {
                    // todo alarm code
					Data->Alarm(3201);
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

                    Data->Seq = CNT_RESULT_FAIL;
                }
            }
            break;

        case 7 :
//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;

            LogTester->AddLog("GPIB LST Ack Send");
            GPIB->WriteSrq(SRQ_ACK_2);
            TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

		case 8 :
			if( GPIB->SRQ == true )
            {
                // todo alarm code
				Data->Alarm(3201);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

                Data->Seq = CNT_RESULT_FAIL;
                break;
            }
            Data->Seq++;
            break;

        case 9 :
            if (Data->CheckTimeOut() == true)
            {
				// todo alarm code
				Data->Alarm(3201);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;
			if( GPIB->TACS     == false ) break; // 문자열 송신전 true를 확인

			// todo slot no                                             // 1 -> Lot Start Time
			str = "lst," + GLASS_DATA.H_PANELID.Trim() + "," + "1" + ",,,,,,," + GLASS_DATA.LOTID.Trim() ;//GLASS_DATA. FSlotID;
			GPIB->Write(str);
			LogTester->AddLog("Lot Information : " + str);
			Data->Seq++;
			break;

        case 10 :
//            GPIB->Monitoring() ;

			if( GPIB->SRQ == true )
            {
                // todo alarm code
				Data->Alarm(3201);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

			if( GPIB->SRQ == true ) break;
//			if( GPIB->LACS     == false ) break; // 문자열 수신전 true를 확인

			LogTester->AddLog("[***** Finished - LST Sequence *****]");
            Data->Seq++;
            break;

        case CNT_RESULT_FAIL :
			GPIBCMD.SRQ_LST = "ERROR";
            break;

        default :
            GPIBCMD.SRQ_LST = "END";
            Data->Stop();
	}

}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterLED(_JobData *Data)
{

//  if(s_SysLoad.SR_GPIB == false || GPIB->TesterUsed == false)
//  {
//      CIM_DATA.DATA_PATH = "C:\GLSID_Test.GLS"; // 동우 File Path
//      CIM_DATA.JUGETYPE  = "OK";                // 동우 Judgement (OK, NG)
//      // JJangse 12.03.16 : Judgement관련 수정
//      /*
//      CIM_DATA.FL_JUDGE  = "OK";
//      CIM_DATA.FR_JUDGE  = "OK";
//      CIM_DATA.RL_JUDGE  = "OK";
//      CIM_DATA.RR_JUDGE  = "OK";
//      */
//      CIM_DATA.DISK      = "LOCALDISK";         // 동우 DISK(FILESERVER or LOCALDISK)
//      CIM_DATA.FTP_CONNECT = "F";
//      CIM_DATA.SAVE_OK     = "F";
//      CIM_DATA.FTP_IP_ADDRESS = "192.168.72.70";
//
//      return CNT_RESULT_SUCC;
//  }

	String sRet = "";
	String strLED = "";
	String str  = "";
	String OldFile = "";
	String NewFile = "";
	String sFDCUpload = "1";

    //int nPos = 0;
    //int nCount = 0;
    String sData = "";
	String RData[15];

	int  TimeOut ;

	String sPath = "";

//    GPIB->Monitoring() ;

    switch( Data->Seq )
    {
        case 0 :
			LogTester->AddLog( "[***** Start - LED Sequence *****]");
			GPIBCMD.SRQ_LED = "START";
//          CIM_DATA.JUGETYPE  = "OK";                // 동우 Judgement (OK, NG)
			m_RetryCnt = 1;
			Data->Seq++;
			break;

        case 1 :
//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;

			GPIB->WriteSrq(SRQ_LED);

            TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

        case 2 :
//          if( GPIB->SRQ == true )
//          {
//              // todo alarm code
//              Data->Alarm(3050);
//              Data->Seq = CNT_RESULT_FAIL;
//              break;
//          }
            Data->Seq++;
            break;

		case 3 :
		{
            if( Data->CheckTimeOut() == true)
            {
                if( m_RetryCnt >= s_GPIB.GPIB_RETRY )
                {
                    // todo alarm code
					Data->Alarm(3206);
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                    Data->Seq = CNT_RESULT_FAIL;
                    break;
                }
                m_RetryCnt++;
                Data->Seq = 1;
                break;
            }

//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break; // SRQ 송신후 true를 확인
			if( GPIB->LACS     == false ) break; // 문자열 수신전 true를 확인

			sRet = GPIB->Read();
			strLED = sRet.SubString(1, 3); // GED

            //jeonjaehoon 20170714 : Tester FTP Upload fail 시 FDC로 보고(김경수대리요청)
//          sRet = sRet.SubString(5, sRet.Length() - 4); // 파일명
//          sFDCUpload = sRet.SubString(sRet.Length(), sRet.Length());
			//Shinbh 20201208	:	GED Result , Path
			String data_ret = sRet.SubString(5, 1);                // 결과 0 : OK  / 1 : Fail  / 2 : 중복
			FDC_Upload_Path = s_GPIB.GPD_PATH + sRet.SubString(7,sRet.Length() - 6); // Upload Path


			if( strLED != "" )
			{
				if(strLED == "LED")
				{
					Data->Seq++;
					GEDData->CommaText = sRet;
                }
                else
                {
                    // todo alarm code
					Data->Alarm(3206);
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                    Data->Seq = CNT_RESULT_FAIL;
				}
			}
            }
            break;

        case 4 :
            if( Data->CheckTimeOut() == true)
            {
                // todo alarm code
				Data->Alarm(3206);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;

			LogTester->AddLog("GPIB LED Ack Send");
			GPIB->WriteSrq(SRQ_ACK_2);
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

        case 5 :
            if( Data->CheckTimeOut() == true)
            {
                // todo alarm code
				Data->Alarm(3206);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);

                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

            if( GPIB->SRQ == true )
            {
                // todo alarm code
                Data->Alarm(3206);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

//            GPIB->Monitoring() ;
            if( GPIB->SRQ == true ) break;

//			MCC->SaveLog("", "index", "DCTU");

			dmMCC->MccLog_IDX->Add(" ");

			LogTester->AddLog("[***** Finished - LED Sequence *****]");
            Data->Seq++;
			break;

        case 6 :
			{

				if (GEDData->Count >= 3)
				{
						//tmp
//                    _SaveType SaveType = savDont;;
//                    if (GEDData->Strings[1] == "1") SaveType =  savLocal; ;
//                    if (GEDData->Strings[1] == "2") SaveType =  savRemote;; ;

                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                       //tmp
//                    if (frmCommHostT8Z)
//                    {
//                        frmCommHostT8Z->SendGlassData(1, 0, GEDData->Strings[2], SaveType);
//                    }
//                    if (frmCommHostT8B)
//                    {
//                        frmCommHostT8B->SendGlassData(1, 0, GEDData->Strings[2], SaveType);
//                    }

                }
			}
			DMCIMComm->FireEvent("LOT_DCOL",sPath,GLASS_DATA.H_PANELID.Trim());

			Data->Seq++;
            break;


		case CNT_RESULT_FAIL :
			GPIBCMD.SRQ_LED = "ERROR";
            break;

        default :
			GPIBCMD.SRQ_LED = "END";
            Data->Stop();
    }

}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterMEA(_JobData *Data)
{


    bool chk = false;
    String sRet = "";
	String strGED = ""; // 20130426 - flashkiller
	String str  = "";
    String sItem = "", sFL = "", sFR = "", sRL = "", sRR = "";
    String sFL_Site_Name = "";
    String sFR_Site_Name = "";
	String sRL_Site_Name = "";
    String sRR_Site_Name = "";
	String sFDCDir = "";
    int i = 0;

    //jeonjaehoon 20161109 : Recipe group에서 원점 기준 실제 좌표(SDC요청)
    String sFL_Real_X = "";
    String sFL_Real_Y = "";
    String sFR_Real_X = "";
    String sFR_Real_Y = "";
    String sRL_Real_X = "";
    String sRL_Real_Y = "";
    String sRR_Real_X = "";
	String sRR_Real_Y = "";

    int  TimeOut ;

//    GPIB->Monitoring() ;

    switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog("[***** Start - MEA Sequence *****]");
            GPIBCMD.SRQ_MEA = "START";
			sMEA_RETY_DATA.MeaRetryFlag = false;
            m_RetryCnt = 1;
            Data->Seq++;
//          SaveMCCLog("PROCESSING","START");
//          SaveMCCLog("MEASUREMENT","START");
			break;

		case 1 :
//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;
			MeasureTime->Start();
			GPIB->WriteSrq(SRQ_MEA_K);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));
			Data->Seq++;

			break;

		case 2 :
			//SaveFile_MEA();
//          s_PauseFlag.MeaRetryFL = false;
//          s_PauseFlag.MeaRetryFR = false;
//          s_PauseFlag.MeaRetryRL = false;
//          s_PauseFlag.MeaRetryRR = false;
//          s_PauseFlag.MeaFail_Type = "";
            Data->Seq++;
            break;

        case 3 :
            {
                if( Data->CheckTimeOut() == true )
                {
                    // todo alarm code
					Data->Alarm(3203) ;
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                    Data->Seq = CNT_RESULT_FAIL;
                    break;
                }
                LogTester->AddLog("MEA Waiting...");
                Data->Seq++;

                int MeaTimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Measure"]["Value"] );
                Data->SetTimeOut(MeaTimeOut);
            }
            break;

        case 4 :
            if( Data->CheckTimeOut() == true )
            {
                if( m_RetryCnt >= s_GPIB.GPIB_RETRY )
                {
                    // todo alarm code
					Data->Alarm(3203) ;
                    Data->Seq = CNT_RESULT_FAIL;
                    break;
                }
                m_RetryCnt++;
                Data->Seq = 1;
                break;
            }

//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break; // SRQ 송신후 true를 확인
            if( GPIB->LACS     == false ) break; // 문자열 수신전 true를 확인

            sRet = GPIB->Read() ;

            if( sRet != "" )
            {
                if( sRet.Pos("MEA") > 0 ) //if( sRet == "MEA" )
                {
                    Data->Seq++;
                }
                else
                {
                    // todo alarm code
					Data->Alarm(3203) ;
                    Data->Seq = CNT_RESULT_FAIL;
                }
            }
            break;

        case 5 :
//            GPIB->Monitoring() ;
			if(GPIB->SRQ == true ) break;

            LogTester->AddLog( "GPIB MEA Ack Send");
            GPIB->WriteSrq(SRQ_ACK_2);
            Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));
            Data->Seq++;
            break;

		case 6 :
            if( Data->CheckTimeOut() == true )
            {
                // todo alarm code
				Data->Alarm(3203) ;
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }
            if(GPIB->SRQ == true ) break;
            Data->Seq++;
            break;

        case 7 :
            if( Data->CheckTimeOut() == true )
            {
                // todo alarm code
				Data->Alarm(3203) ;
				Data->Seq = CNT_RESULT_FAIL;
                break;
            }

//            GPIB->Monitoring() ;
			if( GPIB->SRQ   == true ) break;
			if( GPIB->TACS  == false ) break; // 문자열 송신전 true를 확인

			str = "";
			str = str + "mea"
				 + "," + sMEA_DATA.Item
				 + "," + sMEA_DATA.FL_Use       + "," + sMEA_DATA.FR_Use       + "," + sMEA_DATA.RL_Use 	  + "," + sMEA_DATA.RR_Use
				 + "," + sMEA_DATA.FL_SubSite   + "," + sMEA_DATA.FR_SubSite   + "," + sMEA_DATA.RL_SubSite   + "," + sMEA_DATA.RR_SubSite
				 + "," + sMEA_DATA.FL_OrgPosX   + "," + sMEA_DATA.FL_OrgPosY   + "," + sMEA_DATA.FR_OrgPosX   + "," + sMEA_DATA.FR_OrgPosY
				 + "," + sMEA_DATA.RL_OrgPosX   + "," + sMEA_DATA.RL_OrgPosY   + "," + sMEA_DATA.RR_OrgPosX   + "," + sMEA_DATA.RR_OrgPosY
				 + "," + sMEA_DATA.FL_GroupName + "," + sMEA_DATA.FR_GroupName + "," + sMEA_DATA.RL_GroupName + "," + sMEA_DATA.RR_GroupName
				 + "," + sMEA_DATA.FL_DefPosX   + "," + sMEA_DATA.FL_DefPosY   + "," + sMEA_DATA.FR_DefPosX   + "," + sMEA_DATA.FR_DefPosY
				 + "," + sMEA_DATA.RL_DefPosX   + "," + sMEA_DATA.RL_DefPosY   + "," + sMEA_DATA.RR_DefPosX   + "," + sMEA_DATA.RR_DefPosY
				 + "," + sMEA_DATA.MMG_USE;

			GPIB->Write(str);

            LogTester->AddLog("GPIB MEA Send Data : " + str);
            Data->Seq++;
            break;

        case 8 :
            {
//                GPIB->Monitoring() ;
				if( GPIB->SRQ == true )
                {
                    // todo alarm code
					Data->Alarm(3203) ;

                    Data->Seq = CNT_RESULT_FAIL;
                    break;
                }

                if(GPIB->SRQ == true ) break;

                LogTester->AddLog("MED Waiting...");
                int MeaTimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Measure"]["Value"] );
                Data->SetTimeOut(MeaTimeOut);
                Data->Seq++;
            }
            break;

        case 9 :
            chk = Data ->CheckTimeOut();
            if(chk == true)
            {
                // MED Receive Time Out
                // todo alarm code
                Data->Alarm(3051) ;
                LogTester->AddLog("MED Receive Time Out Error발생");
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

            //GPIB->CheckStatus();
            if( GPIB->SRQ == true ) break; // SRQ 송신후 true를 확인
            if( GPIB->LACS     == false ) break; // 문자열 수신전 true를 확인

			sRet = GPIB->Read() ;
			if( sRet != "" )
            {
				LogTester->AddLog( "Receive : " + sRet);

				if( sRet.Pos("MED") > 0 )
				{
					std::auto_ptr<TStringList>token(new TStringList);
					token->CommaText = sRet;

					if( token->Count ==  5 )
					{
						String Log = "";

						if( sRet.Pos("1") > 0 )
						{
							sMEA_RETY_DATA.MeaRetryCount = StrToIntDef(PosData->Value["ETC"]["MEA_RETRY_COUNT"]["Value"],0);
//							sMEA_RETY_DATA.MeaRetryCount = StrToIntDef(PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC", "Mea Retry Count", "Value"),0);

							if( token->Strings[1] == "1" )
							{
								Log += "FL";
							}
							if( token->Strings[2] == "1" )
							{
								Log += (Log != "" ? ",FR" : "FR");
							}
							if( token->Strings[3] == "1" )
							{
								Log += (Log != "" ? ",RL" : "RL");
							}
							if( token->Strings[4] == "1" )
							{
								Log += (Log != "" ? ",RR" : "RR");
							}

							sMEA_RETY_DATA.MeaRetryIdx++;

							if( sMEA_RETY_DATA.MeaRetryIdx > sMEA_RETY_DATA.MeaRetryCount )
							{
								Log += " HEAD SPC ERROR. RETRY COUNT OVER(COUNNT : " + IntToStr(sMEA_RETY_DATA.MeaRetryCount) + "). SKIP.";
								sMEA_RETY_DATA.MeaRetryFlag = false;
								sMEA_RETY_DATA.Init();
							}
							else
							{
								Log += " HEAD SPC ERROR. RETRY RUN.(RETRY IDX : " + IntToStr(sMEA_RETY_DATA.MeaRetryIdx)+")";
								sMEA_RETY_DATA.MeaRetryFlag = true;
							}
							LogTester->AddLog(Log);
						}
						else if( sRet.Pos("2") > 0 )
						{
							sMEA_RETY_DATA.Init();
							LogTester->AddLog("MEA ISPC Error : " + sRet);
							Data->Alarm(3045) ;
							Data->Seq = CNT_RESULT_FAIL;
						}
						else
						{
							sMEA_RETY_DATA.Init();
						}
					}
					else
					{
						LogTester->AddLog("MED Recive Data Error : " + sRet);
						Data->Alarm(3051) ;
						Data->Seq = CNT_RESULT_FAIL;
					}

					Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));
					Data->Seq++;
					PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
				}
                else
                {
					// todo alarm code
					LogTester->AddLog("MED Recive Data Error : " + sRet);
					Data->Alarm(3051) ;
					Data->Seq = CNT_RESULT_FAIL;
				}

			}
			break;

        case 10 :
//            GPIB->Monitoring() ;
			if( GPIB->SRQ == true ) break;

			LogTester->AddLog("GPIB MED Ack Send");
			GPIB->WriteSrq(SRQ_ACK_2);
            Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));
            m_RetryCnt_Net = 1;
            Data->Seq++;
            MeasureTime->Stop();

            break;

        case 11 :
//            GPIB->Monitoring() ;
			if(Data->CheckTimeOut() == true )
            {
                // todo alarm code
                Data->Alarm(3203) ;
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

            if( GPIB->SRQ == true )
            {
                // todo alarm code
                Data->Alarm(3050) ;
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

            if( GPIB->SRQ == true ) break;



            LogTester->AddLog("[***** Finished - MEA Sequence *****]");
            Data->Seq++;
            break;

        case CNT_RESULT_FAIL :
            GPIBCMD.SRQ_MEA = "ERROR";
            break;

        default :
            GPIBCMD.SRQ_MEA = "END";
            Data->Stop();
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterFDC(_JobData *Data)
{

    String sRet = "";
    String Path = "";

    switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog("[***** Start - FDC Sequence *****]");

            m_RetryCnt = 1;
			Data->Seq++;
            break;

        case 1 :
			GPIB->WriteSrq(SRQ_FDC);
			Data->SetTimeOut(600000);
            Data->Seq++;
            break;

        case 2 :
            Data->Seq++;
            break;

        case 3 :
            if( Data->CheckTimeOut() == true )
			{
				//tmp
				if(m_RetryCnt >= 2)
                {
                    Data->Alarm(3050);
                    Data->Seq = CNT_RESULT_FAIL;
                    PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                    break;
                }
                m_RetryCnt++;
                LogTester->AddLog("FDC Retry : " + IntToStr(m_RetryCnt));
                Data->Seq = 1;
                break;
            }


            if( GPIB->SRQ == true ) break; // SRQ 송신후 true를 확인
            if( GPIB->LACS     == false ) break; // 문자열 수신전 true를 확인

            sRet = GPIB->Read();

            if( sRet != "" )
            {
                if( sRet.Pos("FDCE") > 0 )
                {
                    Data->Seq++;
                }
                else
                {
                    Data->Alarm(3050);
                    Data->Seq = CNT_RESULT_FAIL;
                }
                break;
            }
            break;

        case 4 :
//            GPIB->Monitoring();
			if( GPIB->SRQ == true ) break;


			LogTester->AddLog("GPIB FDC Ack Send");

            GPIB->WriteSrq(SRQ_ACK_2);
            Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));
            Data->Seq++;
            break;

        case 5 :
            if( Data->CheckTimeOut() == true )
            {
                Data->Alarm(3050);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
            }

            if( GPIB->SRQ == true )
            {
                Data->Alarm(3050);
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Seq = CNT_RESULT_FAIL;
                break;
			}
//            GPIB->Monitoring();
			if( GPIB->SRQ == true ) break;
			PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
			FDCData_Load();
			LogTester->AddLog("[***** Finished - FDC Sequence *****]");
			Data->Seq++;
            break;

        case CNT_RESULT_FAIL :
            break;

        default :
            Data->Stop();
    }

}
//---------------------------------------------------------------------------

bool _AutoTester::CheckRun()
{
    if (JobDataList->GetState("TesterINI") == jbsRun) return true;
    if (JobDataList->GetState("TesterGST") == jbsRun) return true;
    if (JobDataList->GetState("TesterGED") == jbsRun) return true;
    if (JobDataList->GetState("TesterMEA") == jbsRun) return true;

    return false;
}
//---------------------------------------------------------------------------

void _AutoTester::ReadInfo()
{
    String path;
    path = ExtractFilePath(Application->ExeName);
    path += "ini\\gpib.ini";

    TIniFile *iniF = new TIniFile(path);

    ModuleID   = iniF->ReadString("CONFIG", "MODULEID", ""    );
    UnitID     = iniF->ReadString("CONFIG", "UNIT", ""    );           // Kevin add : Unit ID

    GstPath    = iniF->ReadString("CONFIG", "GSTPATH", ""    );
    LstPath    = iniF->ReadString("CONFIG", "LSTPATH", ""    );
    GpdPath    = iniF->ReadString("CONFIG", "GPDPATH", ""    );
    Simulation = iniF->ReadBool  ("CONFIG", "SIMULATION", false );
	GPDFileName = iniF->ReadString("CONFIG", "GPDNAME", ""    );

    delete iniF;
}
//---------------------------------------------------------------------------

String _AutoTester::GetMea()
{
    String tmp = "";

    tmp = MeaType + ",";

    if (UseHead1)
        tmp += "1,";
    else tmp += "0,";

    if (UseHead2)
        tmp += "1,";
    else tmp += "0,";

    if (UseHead3)
        tmp += "1,";
    else tmp += "0,";

    if (UseHead4)
        tmp += "1";
    else tmp += "0";

    return tmp;
}
//---------------------------------------------------------------------------

void _AutoTester::SaveLED()
{
	TStringList *lst = new TStringList;

	DMCIMComm->GlassData["LE_TIME"] =  FormatDateTime("YYYYMMDD_HHMMSS", Now());

	AddToList( lst, "LOT_ID=" + DMCIMComm->GlassData["LOTID_A"]);
	AddToList( lst, "PRODUCT_ID=" + DMCIMComm->GlassData["PRODID_A"]);
	AddToList( lst, "STEP_ID=" + DMCIMComm->GlassData["OPERID"]);
	AddToList( lst, "CST_ID=***");
	AddToList( lst, "EQP_ID=" + ModuleID);
	AddToList( lst, "AUTO_MODE=" + DMCIMComm->GlassData["AUTO_MODE"] )   ;
	AddToList( lst, "RECIPE=" + DMCIMComm->GlassData["PPID_A"])  ;
	AddToList( lst, "TRACK_IN=" + DMCIMComm->GlassData["LS_TIME"]);
	AddToList( lst, "TRACK_OUT=" + DMCIMComm->GlassData["LE_TIME"]);
	AddToList( lst, "START_TIME=" + DMCIMComm->GlassData["LS_TIME"]);
	AddToList( lst, "END_TIME=" + DMCIMComm->GlassData["LE_TIME"]);
	AddToList( lst, "PROGRAM=" + CheckVersion()); // Kevin add : Program Version Check

	String tmpGstName = "LOT.ini";

	String Src;
	Src = ExtractFilePath(Application->ExeName);
	Src = Src + "Tester\\" + Trim(tmpGstName);

	lst->SaveToFile(Src);

	String Dest = LstPath + tmpGstName;
	CopyFile(Src.c_str(), Dest.c_str(), false);

	delete lst;
}
//---------------------------------------------------------------------------

void _AutoTester::NetDriveConnect(String targetname)
{
    NETRESOURCE nr;

//  String Cmd = PosData->Value["ETC"][targetname]["Value"];

	nr.dwType = RESOURCETYPE_ANY;
	String Drive = PosData->Value["ETC"][targetname]["Drive"];
	String RemoteName = PosData->Value["ETC"][targetname]["Value"];

	nr.lpLocalName = Drive.c_str();

	nr.lpRemoteName =  RemoteName.c_str();

    nr.lpProvider  = NULL;
    nr.dwScope =   RESOURCE_GLOBALNET ;


	String UID = PosData->Value["ETC"][targetname]["User"];
	String PW = PosData->Value["ETC"][targetname]["Password"];

    if (DirectoryExists(Drive) == true)
    {
        WNetCancelConnection2(Drive.c_str(), CONNECT_INTERACTIVE, true);
    }

    int ret = WNetAddConnection2W(&nr, PW.c_str(), UID.c_str(),  CONNECT_PROMPT );

    if( !(ret == 85 || ret == 0) )
    {
        String tmpStr = targetname + " fail";
        MessageDlg(tmpStr, mtError, TMsgDlgButtons() << mbOK, 0);
    }

//  TStringList *lstTmp = new TStringList();
//  GetPPIDList(lstTmp,Drive.c_str());
//  delete lstTmp ;

}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterTST(_JobData *Data)
{
	int TimeOut = 0;
	int TesterState = 0;

    String cmd = "";

    switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog("");
            LogTester->AddLog("[START] TST -----");

            if (Simulation == true )
            {
                LogTester->AddLog("[END] Tester TST skip");
                Data->Seq = 4;
                break;
            }

            GPIB->WriteSrq(SRQ_TST);
            TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            RetryCount  = 0;
            LogTester->AddLog("[CHECK] Wait for TST");

            Data->Seq++;
            break;

        case 1 :
            if (Data->CheckTimeOut() == true)
            {
//              if (RetryCount++ < MAX_TESTER_RETRY)
//              {
//                  GPIB->WriteSrq(SRQ_TST);
//                  TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
//                  Data->SetTimeOut(TimeOut);
//                  LogTester->AddLog("[CHECK] TST Time Out : Retry ");
//                  break;
//              }
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Alarm("3050");
                LogTester->AddLog("[CHECK] TST Time Out : Alarm ");
                break;
            }

            cmd = GPIB->Read(); // Kevin 2016.04.04 Modify : GPIB 통신 때문에 Software 느려짐 현상 수정.
//          cmd = GPIB->GetRcvData() ;
			if (cmd.Pos("TST") > 0)
            {
                LogTester->AddLog("[T->P] Recv TST ");
                LogTester->AddLog("Received : " + cmd);

                //0: Not Init, 1: Ready, 2: Measure, 3: Error
                TesterState = StrToInt(cmd.SubString(5, 1));
                if( TesterState == 0 )
				{
                    LogTester->AddLog("Tester_State : Not Init");
                }
                else if( TesterState == 1 )
				{
                    LogTester->AddLog("Tester_State : Ready");
                }
                else if( TesterState == 2 )
                {
                    LogTester->AddLog("Tester_State : Measure");
                }
                else if( TesterState == 3 )
                {
                    LogTester->AddLog("Tester_State : Error");
                }
                else
                {
                    LogTester->AddLog("Tester_State : Not Init");
                }

                if( TesterState == 0 || TesterState == 3 )
                {
                    Data->Alarm("3040");
                    if( TesterState == 0 )
                    {
                        LogTester->AddLog("Tester is not ready : Not Init");
                    }
                    else
                    {
                        LogTester->AddLog("Tester is error : Error");
                    }
                    break;
                }

                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                Data->Inc();
            }
            break;

        case 2 :
            GPIB->WriteSrq(SRQ_ACK_2);
            LogTester->AddLog("[CMD] Send TST Ack");
            TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            RetryCount = 0;
            Data->Seq++;
            break;

        case 3 :
            if (Data->CheckTimeOut() == true)
            {
//              if (RetryCount++ < MAX_TESTER_RETRY)
//              {
//                  GPIB->WriteSrq(SRQ_ACK_2);
//                  TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
//                  Data->SetTimeOut(TimeOut);
//                  LogTester->AddLog("[CHECK] TST time out : Retry ");
//                  break;
//              }
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                Data->Alarm("3050");
                LogTester->AddLog("[CHECK] TST time out : Alarm ");
                break;
            }
            //if (GPIB->SRQ == true) break;
            LogTester->AddLog("[CMD]Send TST Ack..Ok");
            PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
            Data->Seq++;
            break;

        case 4 :
            Data->Stop();
            LogTester->AddLog("[END] TST -----");
            break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterINI_GST(_JobData *Data)
{
    int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START] INI-GST---------");
			JobDataList->Stop("TesterINI");
			JobDataList->Stop("TesterGST");
            Data->Seq++;
            break;

        case 1 :
            JobDataList->Start("TesterINI");
            TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

		case 2 :
            if( Data->CheckTimeOut() == true )
            {
                Data->Alarm("3050");
                LogTester->AddLog("[CHECK] INI Time Out : Alarm ");
                break;
			}

            if (JobDataList->GetState("TesterINI") != jbsNone) break;

            JobDataList->Start("TesterGST");
            TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

        case 3 :
            if( Data->CheckTimeOut() == true )
            {
                Data->Alarm("3050");
                LogTester->AddLog("[CHECK] GST Time Out : Alarm ");
                break;
            }

			if (JobDataList->GetState("TesterGST") != jbsNone) break;
            Data->Stop();
            LogTester->AddLog("[END] INI-GST---------");
            break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterINI_LST(_JobData *Data)
{
	int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START] INI-LST---------");
			JobDataList->Stop("TesterINI");
			JobDataList->Stop("TesterLST");
			Data->Seq++;
            break;

        case 1 :
            JobDataList->Start("TesterINI");
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

		case 2 :
            if( Data->CheckTimeOut() == true )
            {
                Data->Alarm("3050");
                LogTester->AddLog("[CHECK] INI Time Out : Alarm ");
                break;
			}

            if (JobDataList->GetState("TesterINI") != jbsNone) break;

			JobDataList->Start("TesterLST");
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
            Data->SetTimeOut(TimeOut);
            Data->Seq++;
            break;

        case 3 :
            if( Data->CheckTimeOut() == true )
            {
                Data->Alarm("3050");
				LogTester->AddLog("[CHECK] LST Time Out : Alarm ");
                break;
            }

			if (JobDataList->GetState("TesterLST") != jbsNone) break;
			Data->Stop();
			LogTester->AddLog("[END] INI-LST---------");
			break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterINI_LST_GST(_JobData *Data)
{
    int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START] INI-LST-GST---------");

			JobDataList->Stop("TesterINI");
			JobDataList->Stop("TesterGST");
			JobDataList->Stop("TesterLST");

			Data->Seq++;
            break;

		case 1 :
			JobDataList->Start("TesterINI");

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
			Data->SetTimeOut(TimeOut);

			Data->Seq++;
            break;

		case 2 :
			if( Data->CheckTimeOut() == true )
			{
				Data->Alarm("3050");
				LogTester->AddLog("[CHECK] INI Time Out : Alarm ");
				break;
			}

			if (JobDataList->GetState("TesterINI") != jbsNone) break;

			JobDataList->Start("TesterLST");

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
			Data->SetTimeOut(TimeOut);

			Data->SetDelay(1000);
			Data->Seq++;
			break;

		case 3 :
			if( Data->CheckTimeOut() == true )
			{
				Data->Alarm("3050");
				LogTester->AddLog("[CHECK] LST Time Out : Alarm ");
				break;
			}

			if(Data->CheckDelay() == false) break;

			if (JobDataList->GetState("TesterLST") != jbsNone) break;

			JobDataList->Start("TesterGST");

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
			Data->SetTimeOut(TimeOut);

			Data->Seq++;
			break;


        case 4 :
            if( Data->CheckTimeOut() == true )
            {
                Data->Alarm("3050");
                LogTester->AddLog("[CHECK] GST Time Out : Alarm ");
                break;
            }

			if (JobDataList->GetState("TesterGST") != jbsNone) break;

			LogTester->AddLog("[END] INI-LST-GST---------");

			Data->Stop();
            break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TesterLST_GST(_JobData *Data)
{
    int TimeOut = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START] LST-GST---------");

			JobDataList->Start("TesterLST");

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
			Data->SetTimeOut(TimeOut);

			Data->SetDelay(1000);
			Data->Seq++;
			break;

		case 1 :
			if( Data->CheckTimeOut() == true )
			{
				Data->Alarm("3050");
				LogTester->AddLog("[CHECK] LST Time Out : Alarm ");
				break;
			}

			if(Data->CheckDelay() == false) break;

			if (JobDataList->GetState("TesterLST") != jbsNone) break;

			JobDataList->Start("TesterGST");

			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"] );
			Data->SetTimeOut(TimeOut);

			Data->Seq++;
			break;


		case 2 :
            if( Data->CheckTimeOut() == true )
            {
                Data->Alarm("3050");
                LogTester->AddLog("[CHECK] GST Time Out : Alarm ");
                break;
            }

			if (JobDataList->GetState("TesterGST") != jbsNone) break;

			LogTester->AddLog("[END] LST-GST---------");

			Data->Stop();
            break;
    }
}
//---------------------------------------------------------------------------
// Kevin add : Measure Data format modify.
void _AutoTester::SaveMea()
{
//  LogTester->AddLog("Mea Data -----------");
//
//  TStringList *lst = new TStringList;
//
//  String sRunSection = "";
//
//  String sData = "";
//  String sHeadName = "";
//
//  sData = "TYPE=TEG";
//  AddToList( lst,sData);
//
//  AddToList( lst,"FL=" + FloatToStr(fabs(BoolToStr(UseHead1).ToIntDef(0))));
//  AddToList( lst,"FR=" + FloatToStr(fabs(BoolToStr(UseHead2).ToIntDef(0))));
//  AddToList( lst,"RL=" + FloatToStr(fabs(BoolToStr(UseHead3).ToIntDef(0))));
//  AddToList( lst,"RR=" + FloatToStr(fabs(BoolToStr(UseHead4).ToIntDef(0))));
//
//  for( int Head = 1; Head <= MAX_HEAD; Head++ )
//  {
//      switch( Head )
//      {
//          case 1 : sHeadName = "FL"; break;
//          case 2 : sHeadName = "FR"; break;
//          case 3 : sHeadName = "RL"; break;
//          case 4 : sHeadName = "RR"; break;
//      }
//
//      sData = sHeadName + "_PANELID="     + RunData->RunData["MEA"+IntToStr(Head)]["PANELID"];
//      AddToList( lst,sData);
//      sData = sHeadName + "_PANELSIZE="   + RunData->RunData["MEA"+IntToStr(Head)]["PANELSIZE"];
//      AddToList( lst,sData);
//      sData = sHeadName + "_TEGGROUP="    + RunData->RunData["MEA"+IntToStr(Head)]["GROUP"];
//      AddToList( lst,sData);
//      sData = sHeadName + "_TEGSUBSITE="  + RunData->RunData["MEA"+IntToStr(Head)]["SUBSITE"];
//      AddToList( lst,sData);
//      sData = sHeadName + "_X="           + RunData->RunData["MEA"+IntToStr(Head)]["X"];
//      AddToList( lst,sData);
//      sData = sHeadName + "_Y="           + RunData->RunData["MEA"+IntToStr(Head)]["Y"];
//      AddToList( lst,sData);
//      sData = sHeadName + "_BRIGHTNESS="  + RunData->RunData["MEA"+IntToStr(Head)]["BACKLIGHT"];
//      AddToList( lst,sData);
//      sData = sHeadName + "_TEMPERATURE=" + RunData->RunData["MEA"+IntToStr(Head)]["TEMP"];
//      AddToList( lst,sData);
//  }
//
//  String Path;
//  Path = ExtractFilePath(Application->ExeName);
//
//  LogTester->AddLog("Mea Data Save : " + Path + "Tester\\MEA.ini");
//
//  lst->SaveToFile(Path + "Tester\\MEA.ini");
//
//  String Src = Path + "Tester\\MEA.ini";
//  String Dest = LstPath + "MEA.ini";
//
//  LogTester->AddLog("Mea Data Copy : " + Path + "Tester\\MEA.ini , " + Dest );
//
//  bool ret = CopyFile(Src.c_str() , Dest.c_str()  , false);
//
//  if (ret == false)
//  {
//      LogTester->AddLog("Mea Data Copy Fail..");
//  }
//  else
//  {
//      LogTester->AddLog("Mea Data Copy Succ..");
//  }
//
//  lst->Clear() ;
//  delete lst;
//  lst = NULL;

}
//---------------------------------------------------------------------------

void _AutoTester::GetPPIDList(TStringList *sList, String path)
{
    path += "\\*.*";
    TSearchRec sr;
    sList->Clear();
    int iAttributes = 0;
    iAttributes |= faReadOnly  * true;
    iAttributes |= faHidden    * true;
    iAttributes |= faSysFile   * true;
    iAttributes |= faVolumeID  * true;
	iAttributes |= faDirectory * false;
    iAttributes |= faArchive   * true;
    iAttributes |= faAnyFile   * true;
    if (FindFirst(path, iAttributes, sr) == 0)
    {
        do
        {
            if(sr.Name == "." )  continue;
            if(sr.Name == ".." ) continue;

            String RName = sr.Name;
            int pos = RName.Pos(".");
            if (pos > 0)
            {
                RName = RName.SubString(1, pos - 1);
            }

            sList->Add(RName);

        }
        while (FindNext(sr) == 0);
        FindClose(sr);
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterINI(_JobData *Data)
{
	switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog("[START INI SEQUENCE]");
            if( Simulation )
            {
                LogTester->AddLog("[TESTER PASS - END INI SEQUENCE]");
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                Data->Stop();
                break;
            }
            RetryCount = 0;
            Data->Seq++;
            break;

        case 1 :
			CommTester->Send("INI");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));

            LogTester->AddLog("1. SEND INI");
            LogTester->AddLog("2. WAIT FOR RECV INI");
			Data->Seq++;
            break;

        case 2 :
			if( CommTester->CommMsg.GetRcvMsg(0) == "INI" &&
                    CommTester->CommMsg.SendOK == true &&
                    CommTester->CommMsg.RecvOK == true )
            {
				LogTester->AddLog("3. RECV INI");
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
				Data->Seq++;
                break;
            }

			if (Data->CheckTimeOut() == true)
            {
                if (RetryCount++ < MAX_TESTER_RETRY)
                {
                    LogTester->AddLog("3. TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
                    Data->Seq--;
                    break;
                }
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
				LogTester->AddLog("3. TIME OUT. JUMP TO ALARM");
				Data->Alarm("3050");
				break;
            }
            break;

        case 3 :
            if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
            {
                LogTester->AddLog("4. RECV OK");
                Data->Seq++;
            }
            else
            {
                LogTester->AddLog("4. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
                                  ", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
                LogTester->AddLog("5. INI FAIL. JUMP TO ALARM");
                Data->Alarm("3050");
            }
            break;

        case 4 :
            LogTester->AddLog("[END INI SEQUENCE]");
            Data->Stop();
            break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterTST(_JobData *Data)
{
    switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog("[START TST SEQUENCE]");
            if( Simulation )
            {
                LogTester->AddLog("[TESTER PASS - END TST SEQUENCE]");
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                Data->Stop();
                break;
            }
            RetryCount = 0;
            Data->Seq++;
            break;

        case 1 :
            CommTester->Send("TST");
            Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));

            LogTester->AddLog("1. SEND TST");
            LogTester->AddLog("2. WAIT FOR RECV TST");
            Data->Seq++;
            break;

        case 2 :
            if( CommTester->CommMsg.GetRcvMsg(0) == "TST" &&
                    CommTester->CommMsg.SendOK == true &&
                    CommTester->CommMsg.RecvOK == true )
            {
                LogTester->AddLog("3. RECV TST");
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                Data->Seq++;
                break;
            }

            if (Data->CheckTimeOut() == true)
            {
                if (RetryCount++ < MAX_TESTER_RETRY)
                {
                    LogTester->AddLog("3. TST TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
                    Data->Seq--;
                    break;
                }
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                LogTester->AddLog("3. TST TIME OUT. JUMP TO ALARM");
                Data->Alarm("3050");
                break;
            }
            break;

        case 3 :
            {
                String msg1 = "", msg2 = "";

                msg1 = CommTester->CommMsg.GetRcvMsg(1);

                if     ( msg1 == "0" )
                {
                    msg2 = "Not Init";
                }
                else if( msg1 == "1" )
                {
                    msg2 = "Ready";
                }
                else if( msg1 == "2" )
                {
                    msg2 = "Measure";
                }
                else if( msg1 == "3" )
                {
                    msg2 = "Error";
                }
                else
                {
                    msg2 = msg1;
                }

                if( msg1 == "1" )
                {
                    LogTester->AddLog("4. RECV 1");
                    Data->Seq++;
                }
                else
                {
                    LogTester->AddLog("4. RECV " + msg1 + ", REASON : " + msg2);
                    LogTester->AddLog("5. TST FAIL. JUMP TO ALARM");
                    Data->Alarm("3050");
                }
            }
            break;

        case 4 :
            LogTester->AddLog("[END TST SEQUENCE]");
            Data->Stop();
            break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterTMS(_JobData *Data)
{
    switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog("[START TMS SEQUENCE]");
            if( Simulation )
            {
                LogTester->AddLog("[TESTER PASS - END TMS SEQUENCE]");
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                Data->Stop();
                break;
            }
            RetryCount = 0;
            Data->Seq++;
            break;

        case 1 :
            CommTester->Send("TMS," + FormatDateTime("YYYYMMDDHHNNSS", Now()));
            Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));

            LogTester->AddLog("1. SEND TMS");
            LogTester->AddLog("2. WAIT FOR RECV TMS");
            Data->Seq++;
            break;

        case 2 :
            if( CommTester->CommMsg.GetRcvMsg(0) == "TMS" &&
                    CommTester->CommMsg.SendOK == true &&
                    CommTester->CommMsg.RecvOK == true )
            {
                LogTester->AddLog("3. RECV TMS");
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                Data->Seq++;
                break;
            }

            if (Data->CheckTimeOut() == true)
            {
                if (RetryCount++ < MAX_TESTER_RETRY)
                {
                    LogTester->AddLog("3. TMS TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
                    Data->Seq--;
                    break;
                }
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                LogTester->AddLog("3. TMS TIME OUT. JUMP TO ALARM");
                Data->Alarm("3050");
                break;
            }
            break;

        case 3 :
            if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
            {
                LogTester->AddLog("4. RECV OK");
                Data->Seq++;
            }
            else
            {
                LogTester->AddLog("4. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
                                  ", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
                LogTester->AddLog("5. INI TMS. JUMP TO ALARM");
                Data->Alarm("3050");
            }
            break;

        case 4 :
            LogTester->AddLog("[END TMS SEQUENCE]");
            Data->Stop();
            break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterRST(_JobData *Data)
{
    switch( Data->Seq )
    {
        case 0 :
            LogTester->AddLog("[START RST SEQUENCE]");
            if( Simulation )
            {
                LogTester->AddLog("[TESTER PASS - END RST SEQUENCE]");
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                Data->Stop();
                break;
            }
            RetryCount = 0;
            Data->Seq++;
            break;

        case 1 :
            CommTester->Send("RST");
            Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));

            LogTester->AddLog("1. SEND RST");
            LogTester->AddLog("2. WAIT FOR RECV RST");
            Data->Seq++;
            break;

        case 2 :
            if( CommTester->CommMsg.GetRcvMsg(0) == "RST" &&
                    CommTester->CommMsg.SendOK == true &&
                    CommTester->CommMsg.RecvOK == true )
            {
                LogTester->AddLog("3. RECV RST");
                Data->Seq++;
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
                break;
            }

            if (Data->CheckTimeOut() == true)
            {
                if (RetryCount++ < MAX_TESTER_RETRY)
                {
                    LogTester->AddLog("3. RST TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
                    Data->Seq--;
                    break;
                }
                PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
                LogTester->AddLog("3. RST TIME OUT. JUMP TO ALARM");
                Data->Alarm("3050");
                break;
            }
            break;

        case 3 :
            if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
            {
                LogTester->AddLog("4. RECV OK");
                Data->Seq++;
            }
            else
            {
                LogTester->AddLog("4. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
                                  ", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
                LogTester->AddLog("5. RST FAIL. JUMP TO ALARM");
                Data->Alarm("3050");
            }
            break;

        case 4 :
            LogTester->AddLog("[END RST SEQUENCE]");
            Data->Stop();
            break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterLST(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START LST SEQUENCE]");
			// JJangse 2018.06.22 : Auto Run - Tester Comunication Skip
			if( Simulation || PosData->Value["ETC"]["AutoRunTesterSkip"]["Value"] == "TRUE" )
			{
				LogTester->AddLog("[TESTER PASS - END GST SEQUENCE]");
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
				Data->Stop();
				break;
			}
			RetryCount = 0;
			Cnt_TouchNum = 0;
			Data->Seq++;
		break;

		case 1 :
			ElapseTimeList.Lot.Enabled = true;
			ElapseTimeList.Lot.Time    = Now();
//			RunData->RunData["GLASS"]["GS_TIME"] =  FormatDateTime("YYYYMMDDHHMMSS", ElapseTimeList.Lot.Time);
//			DefecTime = FormatDateTime("YYMMDDHHMMSS", ElapseTimeList.Glass.Time);
//			RunData->RunData["GLASS"]["GS_TIME"] =  FormatDateTime("YYYYMMDDHHMMSS", ElapseTimeList.Glass.Time);
//			RunData->RunData["GLASS"]["GS_TIME_EDC"] =  FormatDateTime("YYYYMMDDHHMMSS", ElapseTimeList.Glass.Time);
			LogTester->AddLog("1. Lot DATA LOAD");
			SaveLST();
//			GstDataLoad();
			Data->Seq++;
		break;

		case 2 :
			LST_DATA = "LST," + GLASS_DATA.H_PANELID.Trim() + "," + "1" + ",,,,,,," + GLASS_DATA.LOTID.Trim() ;//GLASS_DATA. FSlotID;

			CommTester->Send(LST_DATA);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"],5000));

			LogTester->AddLog("2. SEND LST");
			LogTester->AddLog("3. WAIT FOR RECV LST");
			Data->Seq++;
		break;

		case 3 :
			if( CommTester->CommMsg.GetRcvMsg(0) == "LST" &&
				CommTester->CommMsg.SendOK == true &&
				CommTester->CommMsg.RecvOK == true )
			{
				LogTester->AddLog("4. RECV LST");
				Data->Seq++;
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
				break;
			}

			if (Data->CheckTimeOut() == true)
			{
				if (RetryCount++ < MAX_TESTER_RETRY)
				{
					LogTester->AddLog("4. LST TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
					Data->Seq--;
					break;
				}
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
				LogTester->AddLog("4. LST TIME OUT. JUMP TO ALARM");
				Data->Alarm("3201");
				break;
			}
		break;

		case 4 :
			if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
			{
				LogTester->AddLog("5. RECV OK");
				Data->Seq++;
			}
			else
			{
				LogTester->AddLog("5. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
								  ", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
				LogTester->AddLog("6. LST FAIL. JUMP TO ALARM");
				Data->Alarm("3207");
			}
		break;

		case 5 :
			LogTester->AddLog("[END LST SEQUENCE]");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterGST(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START GST SEQUENCE]");
			// JJangse 2018.06.22 : Auto Run - Tester Comunication Skip
			if( Simulation || PosData->Value["ETC"]["AutoRunTesterSkip"]["Value"] == "TRUE" )
			{
				LogTester->AddLog("[TESTER PASS - END GST SEQUENCE]");
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
				Data->Stop();
				break;
			}
			RetryCount = 0;
			Cnt_TouchNum = 0;
			Data->Seq++;
		break;

		case 1 :
			ElapseTimeList.Glass.Enabled = true;
			ElapseTimeList.Glass.Time    = Now();
//			RunData->RunData["GLASS"]["GS_TIME"] =  FormatDateTime("YYYYMMDDHHMMSS", ElapseTimeList.Glass.Time);
			DefecTime = FormatDateTime("YYMMDDHHMMSS", ElapseTimeList.Glass.Time);
			RunData->RunData["GLASS"]["GS_TIME"] =  FormatDateTime("YYYYMMDDHHMMSS", ElapseTimeList.Glass.Time);
			RunData->RunData["GLASS"]["GS_TIME_EDC"] =  FormatDateTime("YYYYMMDDHHMMSS", ElapseTimeList.Glass.Time);
			LogTester->AddLog("1. GLASS DATA LOAD");
			SaveGST();
//			GstDataLoad();
			Data->Seq++;
		break;

		case 2 :
			GST_DATA = "GST," + GLASS_DATA.H_PANELID.Trim() + "," + "1" ;//GLASS_DATA. FSlotID;

			CommTester->Send(GST_DATA);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"],5000));

			LogTester->AddLog("2. SEND GST");
			LogTester->AddLog("3. WAIT FOR RECV GST");
			Data->Seq++;
		break;

		case 3 :
			if( CommTester->CommMsg.GetRcvMsg(0) == "GST" &&
				CommTester->CommMsg.SendOK == true &&
				CommTester->CommMsg.RecvOK == true )
			{
				LogTester->AddLog("4. RECV GST");
				Data->Seq++;
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
				break;
			}

			if (Data->CheckTimeOut() == true)
			{
				if (RetryCount++ < MAX_TESTER_RETRY)
				{
					LogTester->AddLog("4. GST TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
					Data->Seq--;
					break;
				}
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
				LogTester->AddLog("4. GST TIME OUT. JUMP TO ALARM");
				Data->Alarm("3202");
				break;
			}
		break;

		case 4 :
			if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
			{
				LogTester->AddLog("5. RECV OK");
				Data->Seq++;
			}
			else
			{
				LogTester->AddLog("5. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
								  ", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
				LogTester->AddLog("6. GST FAIL. JUMP TO ALARM");
				Data->Alarm("3202");
			}
		break;

		case 5 :
			LogTester->AddLog("[END GST SEQUENCE]");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterMEA(_JobData *Data)
{
	String Retest_Head = "";
	int ret =0;
	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START MEA SEQUENCE]");
			// JJangse 2018.06.22 : Auto Run - Tester Comunication Skip
			if( Simulation || PosData->Value["ETC"]["AutoRunTesterSkip"]["Value"] == "TRUE" )
			{
				LogTester->AddLog("[TESTER PASS - END MEA SEQUENCE]");
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
				Data->Stop();
				break;
			}
			MeasureTime->Start();
			RetryCount = 0;
			Data->Seq++;
		break;

		case 1 :
//			SaveMea();
//			MeaDataLoad();
			LogTester->AddLog("1. MEA DATA LOAD");
			Data->Seq++;
		break;

		case 2 :
			MEA_DATA = "";
			MEA_DATA = MEA_DATA + "MEA"
				 + "," + sMEA_DATA.Item
				 + "," + sMEA_DATA.FL_Use       + "," + sMEA_DATA.FR_Use       + "," + sMEA_DATA.RL_Use 	  + "," + sMEA_DATA.RR_Use
				 + "," + sMEA_DATA.FL_SubSite   + "," + sMEA_DATA.FR_SubSite   + "," + sMEA_DATA.RL_SubSite   + "," + sMEA_DATA.RR_SubSite
				 + "," + sMEA_DATA.FL_OrgPosX   + "," + sMEA_DATA.FL_OrgPosY   + "," + sMEA_DATA.FR_OrgPosX   + "," + sMEA_DATA.FR_OrgPosY
				 + "," + sMEA_DATA.RL_OrgPosX   + "," + sMEA_DATA.RL_OrgPosY   + "," + sMEA_DATA.RR_OrgPosX   + "," + sMEA_DATA.RR_OrgPosY
				 + "," + sMEA_DATA.FL_GroupName + "," + sMEA_DATA.FR_GroupName + "," + sMEA_DATA.RL_GroupName + "," + sMEA_DATA.RR_GroupName
				 + "," + sMEA_DATA.FL_DefPosX   + "," + sMEA_DATA.FL_DefPosY   + "," + sMEA_DATA.FR_DefPosX   + "," + sMEA_DATA.FR_DefPosY
				 + "," + sMEA_DATA.RL_DefPosX   + "," + sMEA_DATA.RL_DefPosY   + "," + sMEA_DATA.RR_DefPosX   + "," + sMEA_DATA.RR_DefPosY
				 + "," + sMEA_DATA.MMG_USE;

			CommTester->Send(MEA_DATA);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"],5000));

			LogTester->AddLog("2. SEND MEA");
			LogTester->AddLog("3. WAIT FOR RECV MEA");
			Data->Seq++;
		break;

		case 3 :
			if( CommTester->CommMsg.GetRcvMsg(0) == "MEA" &&
				CommTester->CommMsg.SendOK == true &&
				CommTester->CommMsg.RecvOK == true )
			{
				LogTester->AddLog("4. RECV MEA");
				Data->Seq++;
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
				break;
			}

			if (Data->CheckTimeOut() == true)
			{
				if (RetryCount++ < MAX_TESTER_RETRY)
				{
					LogTester->AddLog("4. MEA TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
					Data->Seq--;
					break;
				}
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
				LogTester->AddLog("4. MEA TIME OUT. JUMP TO ALARM");
				MeasureTime->Stop();
				Data->Alarm("3203");
				break;
			}
		break;

		case 4 :
			if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
			{
				LogTester->AddLog("5. RECV OK");
				Data->Seq++;
			}
			else
			{
				LogTester->AddLog("5. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
								  ", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
				LogTester->AddLog("6. MEA FAIL. JUMP TO ALARM");
				MeasureTime->Stop();
				Data->Alarm("3203");
			}
		break;

		case 5 :
			CommTester->CommMsg.Init();
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Measure"]["Value"],5000 ));
			LogTester->AddLog("6. WAIT FOR RECV MED");
			Data->Seq++;
		break;

		case 6 :
			if( CommTester->CommMsg.GetRcvMsg(0) == "MED" &&
				CommTester->CommMsg.RecvOK == true )
			{
				LogTester->AddLog("7. RECV MED");
				Data->Seq++;
				break;
			}

			if(Data->CheckTimeOut() == true)
			{
				LogTester->AddLog("7. MED TIME OUT. JUMP TO ALARM");
				MeasureTime->Stop();
				Data->Alarm("3204");
			}
		break;

		case 7 :
			if( CommTester->CommMsg.GetRcvMsg(1) == "0" && CommTester->CommMsg.GetRcvMsg(2) == "0"
			&& CommTester->CommMsg.GetRcvMsg(3) == "0" && CommTester->CommMsg.GetRcvMsg(4) == "0")
			{
             	LogTester->AddLog("8. RECV OK");
				sMEA_RETY_DATA.Init();
				Data->Seq++;
			}
			else if( CommTester->CommMsg.GetRcvMsg(1) == "2" || CommTester->CommMsg.GetRcvMsg(2) == "2"
			|| CommTester->CommMsg.GetRcvMsg(3) == "2" || CommTester->CommMsg.GetRcvMsg(4) == "2")
			{
             	sMEA_RETY_DATA.Init();
				LogEqp->AddLog(" 1 : NG / 0 : OK");
				LogEqp->AddLog(" ISPC Head : FL( " + CommTester->CommMsg.GetRcvMsg(1) + " )" +
											"FR( " + CommTester->CommMsg.GetRcvMsg(2) + " )" +
											"RL( " + CommTester->CommMsg.GetRcvMsg(3) + " )" +
											"RR( " + CommTester->CommMsg.GetRcvMsg(4) + " )");
				Data->Alarm(3208) ;
			}
			else
			{
				String Log = "";
				LogTester->AddLog("8. RECV NG -> Retest");
             	LogEqp->AddLog(" 1 : NG / 0 : OK");
				LogEqp->AddLog(" Retest Head : FL( " + CommTester->CommMsg.GetRcvMsg(1) + " )" +
											  "FR( " + CommTester->CommMsg.GetRcvMsg(2) + " )" +
											  "RL( " + CommTester->CommMsg.GetRcvMsg(3) + " )" +
											  "RR( " + CommTester->CommMsg.GetRcvMsg(4) + " )");
				sMEA_RETY_DATA.MeaRetryCount = StrToIntDef(PosData->Value["ETC"]["MEA_RETRY_COUNT"]["Value"],0);
				sMEA_RETY_DATA.MeaRetryIdx++;
				if( sMEA_RETY_DATA.MeaRetryIdx > sMEA_RETY_DATA.MeaRetryCount )
				{
					Log += " HEAD SPC ERROR. RETRY COUNT OVER(COUNNT : " + IntToStr(sMEA_RETY_DATA.MeaRetryCount) + "). SKIP.";
					sMEA_RETY_DATA.MeaRetryFlag = false;
					sMEA_RETY_DATA.Init();
				}
				else
				{
					Log += " HEAD SPC ERROR. RETRY RUN.(RETRY IDX : " + IntToStr(sMEA_RETY_DATA.MeaRetryIdx)+")";
					sMEA_RETY_DATA.MeaRetryFlag = true;
				}
				LogTester->AddLog(Log);

				Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"], 5000));
				Data->Seq++;
				PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
			}

//           RunData->RunData["RUN"]["RETRY"] = IntToStr(ST_RETEST.nCurRetry );
//				RunData->Save();
//				Data->Seq++;





//				if( ST_RETEST.bUsed )
//				{
//					ST_RETEST.nCurTotalNGCount++;
//
//					if( ST_RETEST.nCurRetry < ST_RETEST.nPPIDMaxRetryCount)
//					{
//						ST_RETEST.bRetestOn = true;       //retest
//						ST_RETEST.nCurRetry++;
//					}
//					else
//					{
//						ST_RETEST.bRetestOn = false;
//						ST_RETEST.nCurRetry = 0;
//						LogEqp->AddLog(" Arrive at the Max Count");
//						LogEqp->AddLog(" Move to Next Point");
//					}
//
//					LogEqp->AddLog("[Retry] Current / Max: " + IntToStr(ST_RETEST.nCurRetry) + " / " + ST_RETEST.nPPIDMaxRetryCount);
//
//					Retest_Head = CommTester->CommMsg.GetRcvMsg(2);
//					LogEqp->AddLog(" 1 : NG / 0 : OK");
//					LogEqp->AddLog(" Retest Head : FL( " + Retest_Head.SubString(0,1) + " )" +
//												  "FC( " + Retest_Head.SubString(2,1) + " )" +
//												  "FR( " + Retest_Head.SubString(4,1) + " )" +
//												  "RL( " + Retest_Head.SubString(6,1) + " )" +
//												  "RC( " + Retest_Head.SubString(8,1) + " )" +
//												  "RR( " + Retest_Head.SubString(10,1) + " )");
//					if(Retest_Head.Pos("1") == 0)
//					{
//						LogEqp->AddLog("TESTER NG Recive Head Number is Wrong");
//					}
//				}
//				RunData->RunData["RUN"]["RETRY"] = IntToStr(ST_RETEST.nCurRetry );
//				RunData->Save();
//				Data->Seq++;
//				LogTester->AddLog("8. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
//								  ", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
//				LogTester->AddLog("9. MED FAIL. JUMP TO ALARM");
//				MeasureTime->Stop();
//				Data->Alarm("3050");
//			}
		break;

		case 8 :
			LogTester->AddLog("[END MEA SEQUENCE]");
			MeasureTime->Stop();
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterGED(_JobData *Data)
{
  switch( Data->Seq )
  {
      case 0 :
		  LogTester->AddLog("[START GED SEQUENCE]");
          if( Simulation )
          {
              LogTester->AddLog("[TESTER PASS - END GED SEQUENCE]");
              PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
              Data->Stop();
			  break;
          }
          GPDFile = "";
          RetryCount = 0;
          Data->Seq++;
      break;

      case 1 :
          ElapseTimeList.Glass.Enabled = false;
		  RunData->RunData["GLASS"]["GE_TIME"] =  FormatDateTime("YYYYMMDDHHMMSS", Now());
		  Process_Time = (GetTickCount()-ProcessTime)/1000;      // Shinbh 20190124   :   GPD Save ProcessTime
          Data->Seq++;
      break;

      case 2 :
		  CommTester->Send("GED," + RunData->RunData["GLASS"]["GE_TIME"]);
		  Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"],5000));

		  LogTester->AddLog("1. SEND GED");
		  LogTester->AddLog("2. WAIT FOR RECV GED");
          Data->Seq++;
      break;

      case 3 :
		  if( CommTester->CommMsg.GetRcvMsg(0) == "GED" &&
			  CommTester->CommMsg.SendOK == true &&
              CommTester->CommMsg.RecvOK == true )
          {
			  LogTester->AddLog("3. RECV GED");
              Data->Seq++;
			  PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
			  FDC_Upload_Path = s_GPIB.GPD_PATH + CommTester->CommMsg.GetRcvMsg(2); // Upload Path
              break;
          }

          if (Data->CheckTimeOut() == true)
          {
              if (RetryCount++ < MAX_TESTER_RETRY)
              {
                  LogTester->AddLog("3. GED TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
				  Data->Seq--;
                  break;
			  }
              PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
              LogTester->AddLog("3. GED TIME OUT. JUMP TO ALARM");
              Data->Alarm("3205");
              break;
          }
      break;

	  case 4 :
//		  if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
//		  {
//			  LogTester->AddLog("4. RECV OK");
			  Data->Seq++;
//		  }
//		  else
//		  {
//			  LogTester->AddLog("4. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
//								", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
//			  LogTester->AddLog("5. GED FAIL. JUMP TO ALARM");
//			  Data->Alarm("3050");
//		  }
	  break;

	  case 5 :
          //Shinbh 20190118   :   [Add] GPD Data Save
//		  if(PosData->Value["ETC"]["GPDSaveEQP"]["Value"] == "TRUE" )
//		  {
//			  SaveGPD();
//          }
//          else
//		  {
//              if( CommTester->CommMsg.GetRcvMsg(2) != "" && CommTester->CommMsg.GetRcvMsg(2) != "NULL"  )
//              {
//                  GPDFile = GpdPath + CommTester->CommMsg.GetRcvMsg(2);
//              }
//              else
//              {
//                  if( GPDFileName != "" )
//                  {
//                      GPDFile = GpdPath + GPDFileName;
//                  }
//              }
//          }
//          LogTester->AddLog("5. GPD File Path = " + GPDFile);
			LogTester->AddLog("5. GPD File Path = " + FDC_Upload_Path);
          Data->Seq++;
      break;

      case 6 :
		  LogTester->AddLog("[END GED SEQUENCE]");
          Data->Stop();
      break;
  }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterLED(_JobData *Data)
{
	String sPath = "";

	switch( Data->Seq )
	{
      case 0 :
		  LogTester->AddLog("[START LED SEQUENCE]");
		  if( Simulation )
		  {
              LogTester->AddLog("[TESTER PASS - END LED SEQUENCE]");
              PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
              Data->Stop();
			  break;
          }
          GPDFile = "";
          RetryCount = 0;
          Data->Seq++;
      break;

      case 1 :
		  ElapseTimeList.Lot.Enabled = false;
//		  RunData->RunData["GLASS"]["GE_TIME"] =  FormatDateTime("YYYYMMDDHHMMSS", Now());
//		  Process_Time = (GetTickCount()-ProcessTime)/1000;      // Shinbh 20190124   :   GPD Save ProcessTime
		  Data->Seq++;
	  break;

	  case 2 :
		  CommTester->Send("LED");
		  Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Tester Communication"]["Value"],5000));

		  LogTester->AddLog("1. SEND LED");
		  LogTester->AddLog("2. WAIT FOR RECV LED");
		  Data->Seq++;
	  break;

	  case 3 :
		  if( CommTester->CommMsg.GetRcvMsg(0) == "LED" &&
			  CommTester->CommMsg.SendOK == true &&
			  CommTester->CommMsg.RecvOK == true )
		  {
			  LogTester->AddLog("3. RECV LED");
			  Data->Seq++;
			  PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_CONN, 0);
			  break;
          }

          if (Data->CheckTimeOut() == true)
          {
              if (RetryCount++ < MAX_TESTER_RETRY)
              {
				  LogTester->AddLog("3. LED TIME OUT - " + IntToStr(RetryCount) + ". JUMP TO 1");
                  Data->Seq--;
                  break;
              }
              PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
			  LogTester->AddLog("3. LED TIME OUT. JUMP TO ALARM");
			  Data->Alarm("3206");
              break;
          }
      break;

      case 4 :
		  if( CommTester->CommMsg.GetRcvMsg(1) == "OK" )
		  {
			  LogTester->AddLog("4. RECV OK");
              Data->Seq++;
          }
          else
          {
			  LogTester->AddLog("4. RECV " + CommTester->CommMsg.GetRcvMsg(1) +
								", REASON : " + CommTester->CommMsg.GetRcvMsg(2));
			  LogTester->AddLog("5. LED FAIL. JUMP TO ALARM");
              Data->Alarm("3206");
          }
      break;

	  case 5 :
		  DMCIMComm->FireEvent("LOT_DCOL",sPath,GLASS_DATA.H_PANELID.Trim());

          Data->Seq++;
      break;

      case 6 :
		  LogTester->AddLog("[END LED SEQUENCE]");
          Data->Stop();
      break;
  }
}
//---------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterINI_LST_GST(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START] INI-LST-GST---------");
			JobDataList->Stop("TCPIP_TesterINI");
			JobDataList->Stop("TCPIP_TesterLST");
			JobDataList->Stop("TCPIP_TesterGST");
			Data->Seq++;
		break;

		case 1 :
			JobDataList->Start("TCPIP_TesterINI");
			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("TCPIP_TesterINI") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterINI") != jbsNone ) break;

			JobDataList->Start("TCPIP_TesterLST");
			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("TCPIP_TesterLST") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterLST") != jbsNone ) break;

			JobDataList->Start("TCPIP_TesterGST");
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState("TCPIP_TesterGST") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterGST") != jbsNone ) break;

			Data->Stop();
			LogTester->AddLog("[END] TCP/IP INI-LST-GST ---------");
		break;
	}
}
//----------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterINI_GST(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START] INI-GST---------");
			JobDataList->Stop("TCPIP_TesterINI");
			JobDataList->Stop("TCPIP_TesterGST");
			Data->Seq++;
		break;

		case 1 :
			JobDataList->Start("TCPIP_TesterINI");
			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("TCPIP_TesterINI") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterINI") != jbsNone ) break;

			JobDataList->Start("TCPIP_TesterGST");
			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("TCPIP_TesterGST") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterGST") != jbsNone ) break;

			Data->Stop();
			LogTester->AddLog("[END] TCP/IP INI-GST ---------");
		break;
	}
}
//----------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterINI_LST(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START] INI-LST---------");
			JobDataList->Stop("TCPIP_TesterINI");
			JobDataList->Stop("TCPIP_TesterLST");
			Data->Seq++;
		break;

		case 1 :
			JobDataList->Start("TCPIP_TesterINI");
			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("TCPIP_TesterINI") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterINI") != jbsNone ) break;

			JobDataList->Start("TCPIP_TesterLST");
			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("TCPIP_TesterLST") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterLST") != jbsNone ) break;

			Data->Stop();
			LogTester->AddLog("[END] TCP/IP INI-LST ---------");
		break;
	}
}
//----------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterLST_GST(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START] LST-GST---------");
			JobDataList->Stop("TCPIP_TesterINI");
			JobDataList->Stop("TCPIP_TesterLST");
			JobDataList->Stop("TCPIP_TesterGST");
			Data->Seq++;
		break;

		case 1 :

			JobDataList->Start("TCPIP_TesterLST");
			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("TCPIP_TesterLST") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterLST") != jbsNone ) break;

			JobDataList->Start("TCPIP_TesterGST");
			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("TCPIP_TesterGST") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterGST") != jbsNone ) break;

			Data->Stop();
			LogTester->AddLog("[END] TCP/IP LST-GST ---------");
		break;
	}
}
//----------------------------------------------------------------------------

void _fastcall _AutoTester::TCPIP_TesterGED_LED(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			LogTester->AddLog("[START] GED-LED---------");
			JobDataList->Stop("TCPIP_TesterGED");
			JobDataList->Stop("TCPIP_TesterLED");
			Data->Seq++;
		break;

		case 1 :

			JobDataList->Start("TCPIP_TesterGED");
			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("TCPIP_TesterGED") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterGED") != jbsNone ) break;

			JobDataList->Start("TCPIP_TesterLED");
			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("TCPIP_TesterLED") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("TCPIP_TesterLED") != jbsNone ) break;

			Data->Stop();
			LogTester->AddLog("[END] TCP/IP GED-LED ---------");
		break;
	}
}
//----------------------------------------------------------------------------

//Shinbh 20190119   :   [Add] INI~RST (B7 4.5G)
void _fastcall _AutoTester::TCPIP_TesterINI_RST(_JobData *Data)
{
//  switch( Data->Seq )
//  {
//      case 0 :
//          LogTester->AddLog("[START] INI-RST---------");
//          JobDataList->Stop("TCPIP_TesterINI");
//          JobDataList->Stop("TCPIP_TesterTMS");
//          JobDataList->Stop("TCPIP_TesterTST");
//            JobDataList->Stop("TCPIP_TesterMEA");
//          JobDataList->Stop("TCPIP_TesterGST");
//          JobDataList->Stop("TCPIP_TesterRST");
//          Data->Seq++;
//      break;
//
//      case 1 :
//          JobDataList->Start("TCPIP_TesterINI");
//          Data->Seq++;
//      break;
//
//      case 2 :
//          if( JobDataList->GetState("TCPIP_TesterINI") == jbsError )  {   Data->Error();  break;  }
//          if( JobDataList->GetState("TCPIP_TesterINI") != jbsNone  )  {                   break;  }
//
//          JobDataList->Start("TCPIP_TesterTMS");
//          Data->Seq++;
//      break;
//
//      case 3 :
//          if( JobDataList->GetState("TCPIP_TesterTMS") == jbsError )  {   Data->Error();  break;  }
//          if( JobDataList->GetState("TCPIP_TesterTMS") != jbsNone  )  {                   break;  }
//
//              JobDataList->Start("TCPIP_TesterTST");
//          Data->Seq++;
//      break;
//
//      case 4 :
//          if( JobDataList->GetState("TCPIP_TesterTST") == jbsError )  {   Data->Error();  break;  }
//          if( JobDataList->GetState("TCPIP_TesterTST") != jbsNone  )  {                   break;  }
//
//          JobDataList->Start("TCPIP_TesterRST");
//          Data->Seq++;
//      break;
//
//      case 5 :
//          if( JobDataList->GetState("TCPIP_TesterRST") == jbsError )  {   Data->Error();  break;  }
//          if( JobDataList->GetState("TCPIP_TesterRST") != jbsNone  )  {                   break;  }
//
//          Data->Stop();
//          LogTester->AddLog("[END] TCP/IP INI~RST ---------");
//      break;
//  }
}
//---------------------------------------------------------------------------

void _AutoTester::GstDataLoad()        // Not used for SDC_T8_QD
{
    LogTester->AddLog("-- GST DATA LOAD [START] --");

    //jeonjaehoon 20180109 : Tester GLS ID Change ( CIM GLSID -> VCR GLS ID)
    String sTesterGLSID = "";
	sTesterGLSID = AutoMeasure->m_sVCRID;

    GST_DATA = "GST";
	GST_DATA = GST_DATA + ",LOTID="                  + DMCIMComm->GlassData["LOTID"];
	GST_DATA = GST_DATA + ",GLASSID="                + DMCIMComm->GlassData["GLASSID"];
//  GST_DATA = GST_DATA + ",GLASSID="                + sTesterGLSID;//jeonjaehoon 20180109 : Tester GLS ID Change ( CIM GLSID -> VCR GLS ID)
	GST_DATA = GST_DATA + ",OPERID="                 + DMCIMComm->GlassData["OPERID"];//RunData->RunData["GLASS"]["OPERID"];
	GST_DATA = GST_DATA + ",GLASSCODE="          + DMCIMComm->GlassData["GLASS_CODE"];
	GST_DATA = GST_DATA + ",GLASSJUDGECODE="        + DMCIMComm->GlassData["GLASS_JUDGECODE"];
	GST_DATA = GST_DATA + ",GLASSGRADECODE="        + DMCIMComm->GlassData["GLASS_GRADECODE"];
	GST_DATA = GST_DATA + ",PPID="                   + DMCIMComm->GlassData["PPID"];
	GST_DATA = GST_DATA + ",PRODID="                 + DMCIMComm->GlassData["PRODID"];
	GST_DATA = GST_DATA + ",PROCESSINGFLAG="        + DMCIMComm->GlassData["PROCESSING_FLAG"];
	GST_DATA = GST_DATA + ",SKIPFLAG="              + DMCIMComm->GlassData["SKIP_FLAG"];
	GST_DATA = GST_DATA + ",INSPECTIONJUDGE="  + DMCIMComm->GlassData["INSPECTION_JUDGE_DATA"];
	GST_DATA = GST_DATA + ",INSPECTIONFLAG="        + DMCIMComm->GlassData["INSPECTION_FLAG"];
	GST_DATA = GST_DATA + ",MODE="                   + DMCIMComm->GlassData["MODE"];
	GST_DATA = GST_DATA + ",GLASSTYPE="              + DMCIMComm->GlassData["GLASS_TYPE"];
    GST_DATA = GST_DATA + ",DUMMYTYPE="              + DMCIMComm->GlassData["DUMMY_TYPE"];
	GST_DATA = GST_DATA + ",PROCESSINGCOUNT="       + DMCIMComm->GlassData["PROCESSING_COUNT"];
	GST_DATA = GST_DATA + ",LOTNO="             + DMCIMComm->GlassData["LOTNO"];
	GST_DATA = GST_DATA + ",SLOTNO="             + DMCIMComm->GlassData["SLOTNO"];
	GST_DATA = GST_DATA + ",PROPERTYCODE=1";               // + RunData->RunData["GLASS"]["GS_TIME"];
	GST_DATA = GST_DATA + ",GS_TIME="                + RunData->RunData["GLASS"]["GS_TIME"];
    GST_DATA = GST_DATA + ",AUTO_MODE="              + RunData->RunData["GLASS"]["AUTOMODE"];
    GST_DATA = GST_DATA + ",EQPID=" + ModuleID;
    GST_DATA = GST_DATA + ",UNITID=" + UnitID;



    LogTester->AddLog("-- GST DATA LOAD [END] --");
}
//---------------------------------------------------------------------------

void _AutoTester::MeaDataLoad()
{
    LogTester->AddLog("-- MEA DATA LOAD [START] --");

    String MEA_TYPE         = "0";
    String REMEACNT         = "1";
    String MEA1_GROUP       = "0";
    String MEA1_SUBSITE     = "0";
    String MEA1_BACKLIGHT   = "NULL";
    String MEA1_TOPLIGHT    = "NULL";
    String MEA1_TEMP        = "NULL";
    String MEA1_X           = "0";
    String MEA1_Y           = "0";
    String MEA1_PANELID     = "NULL";

    String MEA2_GROUP       = "0";
    String MEA2_SUBSITE     = "0";
    String MEA2_BACKLIGHT   = "NULL";
    String MEA2_TOPLIGHT    = "NULL";
    String MEA2_TEMP        = "NULL";
    String MEA2_X           = "0";
    String MEA2_Y           = "0";
    String MEA2_PANELID     = "NULL";

    String MEA3_GROUP       = "0";
    String MEA3_SUBSITE     = "0";
    String MEA3_BACKLIGHT   = "NULL";
    String MEA3_TOPLIGHT    = "NULL";
    String MEA3_TEMP        = "NULL";
    String MEA3_X           = "0";
    String MEA3_Y           = "0";
    String MEA3_PANELID     = "NULL";

    String MEA4_GROUP       = "0";
    String MEA4_SUBSITE     = "0";
    String MEA4_BACKLIGHT   = "NULL";
    String MEA4_TOPLIGHT    = "NULL";
    String MEA4_TEMP        = "NULL";
    String MEA4_X           = "0";
    String MEA4_Y           = "0";
    String MEA4_PANELID     = "NULL";


    if(      RunData->RunData["MEA1"]["TYPE"] != "" ) MEA_TYPE = RunData->RunData["MEA1"]["TYPE"];
    else if( RunData->RunData["MEA2"]["TYPE"] != "" ) MEA_TYPE = RunData->RunData["MEA2"]["TYPE"];
    else if( RunData->RunData["MEA3"]["TYPE"] != "" ) MEA_TYPE = RunData->RunData["MEA3"]["TYPE"];
    else if( RunData->RunData["MEA4"]["TYPE"] != "" ) MEA_TYPE = RunData->RunData["MEA4"]["TYPE"];

    if( RunData->RunData["RUN"]["REMEACNT"]     != "" ) REMEACNT        = RunData->RunData["RUN"]["REMEACNT"];

    if( RunData->RunData["MEA1"]["GROUP"]       != "" ) MEA1_GROUP      = RunData->RunData["MEA1"]["GROUP"];
    if( RunData->RunData["MEA1"]["SUBSITE"]     != "" ) MEA1_SUBSITE    = RunData->RunData["MEA1"]["SUBSITE"];
    if( RunData->RunData["MEA1"]["BACKLIGHT"]   != "" ) MEA1_BACKLIGHT  = RunData->RunData["MEA1"]["BACKLIGHT"];
    if( RunData->RunData["MEA1"]["TOPLIGHT"]    != "" ) MEA1_TOPLIGHT   = RunData->RunData["MEA1"]["TOPLIGHT"];
    if( RunData->RunData["MEA1"]["TEMP"]        != "" ) MEA1_TEMP       = RunData->RunData["MEA1"]["TEMP"];
    if( RunData->RunData["MEA1"]["X"]           != "" ) MEA1_X          = RunData->RunData["MEA1"]["X"];
    if( RunData->RunData["MEA1"]["Y"]           != "" ) MEA1_Y          = RunData->RunData["MEA1"]["Y"];
    if( RunData->RunData["MEA1"]["PANELID"]     != "" ) MEA1_PANELID    = RunData->RunData["MEA1"]["PANELID"];

    if( RunData->RunData["MEA2"]["GROUP"]       != "" ) MEA2_GROUP      = RunData->RunData["MEA2"]["GROUP"];
    if( RunData->RunData["MEA2"]["SUBSITE"]     != "" ) MEA2_SUBSITE    = RunData->RunData["MEA2"]["SUBSITE"];
    if( RunData->RunData["MEA2"]["BACKLIGHT"]   != "" ) MEA2_BACKLIGHT  = RunData->RunData["MEA2"]["BACKLIGHT"];
    if( RunData->RunData["MEA2"]["TOPLIGHT"]    != "" ) MEA2_TOPLIGHT   = RunData->RunData["MEA2"]["TOPLIGHT"];
    if( RunData->RunData["MEA2"]["TEMP"]        != "" ) MEA2_TEMP       = RunData->RunData["MEA2"]["TEMP"];
    if( RunData->RunData["MEA2"]["X"]           != "" ) MEA2_X          = RunData->RunData["MEA2"]["X"];
    if( RunData->RunData["MEA2"]["Y"]           != "" ) MEA2_Y          = RunData->RunData["MEA2"]["Y"];
    if( RunData->RunData["MEA2"]["PANELID"]     != "" ) MEA2_PANELID    = RunData->RunData["MEA2"]["PANELID"];

    if( RunData->RunData["MEA3"]["GROUP"]       != "" ) MEA3_GROUP      = RunData->RunData["MEA3"]["GROUP"];
    if( RunData->RunData["MEA3"]["SUBSITE"]     != "" ) MEA3_SUBSITE    = RunData->RunData["MEA3"]["SUBSITE"];
    if( RunData->RunData["MEA3"]["BACKLIGHT"]   != "" ) MEA3_BACKLIGHT  = RunData->RunData["MEA3"]["BACKLIGHT"];
    if( RunData->RunData["MEA3"]["TOPLIGHT"]    != "" ) MEA3_TOPLIGHT   = RunData->RunData["MEA3"]["TOPLIGHT"];
    if( RunData->RunData["MEA3"]["TEMP"]        != "" ) MEA3_TEMP       = RunData->RunData["MEA3"]["TEMP"];
    if( RunData->RunData["MEA3"]["X"]           != "" ) MEA3_X          = RunData->RunData["MEA3"]["X"];
    if( RunData->RunData["MEA3"]["Y"]           != "" ) MEA3_Y          = RunData->RunData["MEA3"]["Y"];
    if( RunData->RunData["MEA3"]["PANELID"]     != "" ) MEA3_PANELID    = RunData->RunData["MEA3"]["PANELID"];

    if( RunData->RunData["MEA4"]["GROUP"]       != "" ) MEA4_GROUP      = RunData->RunData["MEA4"]["GROUP"];
    if( RunData->RunData["MEA4"]["SUBSITE"]     != "" ) MEA4_SUBSITE    = RunData->RunData["MEA4"]["SUBSITE"];
    if( RunData->RunData["MEA4"]["BACKLIGHT"]   != "" ) MEA4_BACKLIGHT  = RunData->RunData["MEA4"]["BACKLIGHT"];
    if( RunData->RunData["MEA4"]["TOPLIGHT"]    != "" ) MEA1_TOPLIGHT   = RunData->RunData["MEA4"]["TOPLIGHT"];
    if( RunData->RunData["MEA4"]["TEMP"]        != "" ) MEA4_TEMP       = RunData->RunData["MEA4"]["TEMP"];
    if( RunData->RunData["MEA4"]["X"]           != "" ) MEA4_X          = RunData->RunData["MEA4"]["X"];
    if( RunData->RunData["MEA4"]["Y"]           != "" ) MEA4_Y          = RunData->RunData["MEA4"]["Y"];
    if( RunData->RunData["MEA4"]["PANELID"]     != "" ) MEA4_PANELID    = RunData->RunData["MEA4"]["PANELID"];

	MEA_DATA = "MEA";
	MEA_DATA = MEA_DATA + ",TOUCH_NUMBER="  + REMEACNT      ;
    MEA_DATA = MEA_DATA + ",MEA_TYPE="      + MEA_TYPE      ;
	MEA_DATA = MEA_DATA + ",FL_TEG_NO="     + MEA1_GROUP    ;
	MEA_DATA = MEA_DATA + ",FL_SUBSITE="    + MEA1_SUBSITE  ;
    MEA_DATA = MEA_DATA + ",FL_BL_VALUE="   + MEA1_BACKLIGHT;
	MEA_DATA = MEA_DATA + ",FL_TL_VALUE="   + MEA1_TOPLIGHT;
    MEA_DATA = MEA_DATA + ",FL_TS_VALUE="   + MEA1_TEMP     ;
	MEA_DATA = MEA_DATA + ",FL_TEG_X="      + MEA1_X        ;
    MEA_DATA = MEA_DATA + ",FL_TEG_Y="      + MEA1_Y        ;
	MEA_DATA = MEA_DATA + ",FL_PNLIND="     + MEA1_PANELID  ;
	MEA_DATA = MEA_DATA + ",FR_TEG_NO="     + MEA2_GROUP    ;
	MEA_DATA = MEA_DATA + ",FR_SUBSITE="    + MEA2_SUBSITE  ;
	MEA_DATA = MEA_DATA + ",FR_BL_VALUE="   + MEA2_BACKLIGHT;
	MEA_DATA = MEA_DATA + ",FR_TL_VALUE="   + MEA2_TOPLIGHT;
    MEA_DATA = MEA_DATA + ",FR_TS_VALUE="   + MEA2_TEMP     ;
	MEA_DATA = MEA_DATA + ",FR_TEG_X="      + MEA2_X        ;
    MEA_DATA = MEA_DATA + ",FR_TEG_Y="      + MEA2_Y        ;
	MEA_DATA = MEA_DATA + ",FR_PNLIND="     + MEA2_PANELID  ;
    MEA_DATA = MEA_DATA + ",RL_TEG_NO="     + MEA3_GROUP    ;
	MEA_DATA = MEA_DATA + ",RL_SUBSITE="    + MEA3_SUBSITE  ;
    MEA_DATA = MEA_DATA + ",RL_BL_VALUE="   + MEA3_BACKLIGHT;
    MEA_DATA = MEA_DATA + ",RL_TL_VALUE="   + MEA3_TOPLIGHT;
	MEA_DATA = MEA_DATA + ",RL_TS_VALUE="   + MEA3_TEMP     ;
    MEA_DATA = MEA_DATA + ",RL_TEG_X="      + MEA3_X        ;
	MEA_DATA = MEA_DATA + ",RL_TEG_Y="      + MEA3_Y        ;
	MEA_DATA = MEA_DATA + ",RL_PNLIND="     + MEA3_PANELID  ;
    MEA_DATA = MEA_DATA + ",RR_TEG_NO="     + MEA4_GROUP    ;
    MEA_DATA = MEA_DATA + ",RR_SUBSITE="    + MEA4_SUBSITE  ;
    MEA_DATA = MEA_DATA + ",RR_BL_VALUE="   + MEA4_BACKLIGHT;
    MEA_DATA = MEA_DATA + ",RR_TL_VALUE="   + MEA4_TOPLIGHT;
    MEA_DATA = MEA_DATA + ",RR_TS_VALUE="   + MEA4_TEMP     ;
    MEA_DATA = MEA_DATA + ",RR_TEG_X="      + MEA4_X        ;
    MEA_DATA = MEA_DATA + ",RR_TEG_Y="      + MEA4_Y        ;
    MEA_DATA = MEA_DATA + ",RR_PNLIND="     + MEA4_PANELID  ;

    LogTester->AddLog("-- MEA DATA LOAD [END] --");
}
//---------------------------------------------------------------------------

//Shinbh 20190118   :   [Add] GPD Data Save
void _AutoTester::SaveGPD()
{
    LogTester->AddLog("GPD Data SAVE -----------");

//  PPIDSetup  = new _XMLPPID4Head2;

    TStringList *lst = new TStringList;

//  if (PPIDSetup->Recipe["FL_CHECK"] == "True" )

    std::auto_ptr <_XMLPPID4Head2 > PPID(new _XMLPPID4Head2);
    String sPath = "\\PPID\\";
    String Recipe_name = RunData->RunData["GLASS"]["PPID"];//DMCIMComm->FindPPID(DMCIMComm->GlassData["PPID"]);
	PPID->Open(sPath + Recipe_name + ".xml");

    NowlotNo = DMCIMComm->GlassData["LOTNO"];
    NowGlassID = DMCIMComm->GlassData["GLASSID"];

    if( NowlotNo == OldlotNo)
    {
        if(NowGlassID != OldGlassID)
        {
            OldGlassID = NowGlassID;
            SheetCount++;
        }
    }
    else
    {
        OldlotNo = NowlotNo;
        SheetCount = 1;
    }


    AddToList( lst, "[GPD]");
    AddToList( lst, "EQ_ID="         + ModuleID);
    AddToList( lst, "GL_ID="         + DMCIMComm->GlassData["GLASSID"]);
    AddToList( lst, "Recipe_NO="     + DMCIMComm->GlassData["PPID"]);
    AddToList( lst, "RECIPE_NAME="   + Recipe_name.SubString(6, Recipe_name.Length() - 1));
    AddToList( lst, "Recipe_Ver="    + PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Update date", "Value"));
    AddToList( lst, "Start_T="       + RunData->RunData["GLASS"]["GS_TIME"]);
    AddToList( lst, "End_T="         + RunData->RunData["GLASS"]["GE_TIME"]);
    AddToList( lst, "Wait_T=0");
    AddToList( lst, "Process_T="     + Process_Time);
    AddToList( lst, "Tol_InsSheet="  + IntToStr(SheetCount));
    AddToList( lst, "GL_Judge=G"); //fix "GOOD"
    AddToList( lst, "Tol_Panel_No="  + PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "MEA Count", "Value"));



    String Path;
    Path = ExtractFilePath(Application->ExeName);

    String GPDPath =  PosData->Value["ETC"]["GPDDataPath"]["Value"];
    LogTester->AddLog("Mea Data Save : " + Path + GPDPath);      //"Tester\\GPD.ini");

    lst->SaveToFile(Path + GPDPath);

	lst->Clear() ;
    delete lst;
    lst = NULL;

    GPDFile = Path + GPDPath;
}
//---------------------------------------------------------------------------

void _AutoTester::LoadConfig()
{
    String Path = ExtractFilePath(Application->ExeName) + "ini\\GPIB.ini";
    TIniFile *IniFile = new TIniFile(Path);

    s_GPIB.GPIB_TYPE        = IniFile->ReadInteger("GPIB", "GPIB_Type", 0);      // 0 : Agilent, 1 : Keithley // abysmaleye 11.05.06 : GPIB Type 추가
    s_GPIB.GPIB_DELAY       = IniFile->ReadInteger("GPIB", "ThreadDelay", 100);
    s_GPIB.GPIB_Board_Name  = IniFile->ReadString( "GPIB", "BoardName", "GPIB0");
    s_GPIB.GPIB_Board_Idx   = IniFile->ReadInteger("GPIB", "BoardIndex", 0);
    s_GPIB.GPIB_Primary_Idx = IniFile->ReadInteger("GPIB", "PrimaryIndex", 1);
    s_GPIB.GPIB_Second_Idx  = IniFile->ReadInteger("GPIB", "SecondaryIndex", 0);
    s_GPIB.GPIB_Time_Out    = IniFile->ReadString( "GPIB", "TimeOutType", "T10s");
    s_GPIB.GPIB_EOT_Mode    = IniFile->ReadInteger("GPIB", "EOTMode", 1);
    s_GPIB.GPIB_EOS_Mode    = IniFile->ReadInteger("GPIB", "EOSMode", 0);
    s_GPIB.GPIB_RETRY       = IniFile->ReadInteger("GPIB", "Retry", 1);

    // abysmaleye 11.07.28 : Tester 공유 폴더 Path
    s_GPIB.Common_Dir_Path  = IniFile->ReadString( "GPIB", "Common_Dir_Path", "X:\\");

    // JJangse 13.04.09 : Tester Re measure 추가
    s_GPIB.GPIB_REMEASCNT      = IniFile->ReadInteger("GPIB", "ReMeasCount", 2);

    // abysmaleye 12.01.18 : Reconnect_NetworkDrive 추가
    s_GPIB.Tester_IP = IniFile->ReadString("GPIB", "Tester_IP", "192.168.1.1");
	s_GPIB.Network_Drive = IniFile->ReadString("GPIB", "Network_Drive", "X:");
    s_GPIB.Network_Drive_Path = IniFile->ReadString("GPIB", "Network_Drive_Path", "");

    s_GPIB.Recipe_Drive     = IniFile->ReadString("GPIB", "Recipe_Drive", "Y:");
    s_GPIB.Recipe_Drive_Path = IniFile->ReadString("GPIB", "Recipe_Drive_Path", "");

	s_GPIB.m_ModuleID       = IniFile->ReadString("GPIB", "MODULEID", "8ZFCM55_DC51");
    s_GPIB.m_Code       = IniFile->ReadString("GPIB", "CODE", "CODE");
	s_GPIB.m_ModuleType     = IniFile->ReadString("GPIB", "MODULETYPE", "8fdc");

	s_GPIB.GPD_PATH		= IniFile->ReadString("CONFIG", "GPDPATH", "12.96.12.87");


    delete IniFile;
    IniFile = NULL;
}
//---------------------------------------------------------------------------

void _AutoTester::SaveConfig()
{
    String Path = ExtractFilePath(Application->ExeName) + "ini\\GPIB.ini";
    TIniFile *IniFile = new TIniFile(Path);

    IniFile->WriteInteger("GPIB", "GPIB_Type", s_GPIB.GPIB_TYPE       );      // 0 : Agilent, 1 : Keithley // abysmaleye 11.05.06 : GPIB Type 추가
    IniFile->WriteInteger("GPIB", "ThreadDelay", s_GPIB.GPIB_DELAY      );
    IniFile->WriteString ("GPIB", "BoardName", s_GPIB.GPIB_Board_Name );
    IniFile->WriteInteger("GPIB", "BoardIndex", s_GPIB.GPIB_Board_Idx  );
    IniFile->WriteInteger("GPIB", "PrimaryIndex", s_GPIB.GPIB_Primary_Idx);
    IniFile->WriteInteger("GPIB", "SecondaryIndex", s_GPIB.GPIB_Second_Idx );
    IniFile->WriteString( "GPIB", "TimeOutType", s_GPIB.GPIB_Time_Out   );
    IniFile->WriteInteger("GPIB", "EOTMode", s_GPIB.GPIB_EOT_Mode   );
    IniFile->WriteInteger("GPIB", "EOSMode", s_GPIB.GPIB_EOS_Mode   );
    IniFile->WriteInteger("GPIB", "Retry", s_GPIB.GPIB_RETRY      );

    // abysmaleye 11.07.28 : Tester 공유 폴더 Path
    IniFile->WriteString("GPIB", "Common_Dir_Path", s_GPIB.Common_Dir_Path);

    // JJangse 13.04.09 : Tester Re measure 추가
    IniFile->WriteInteger("GPIB", "ReMeasCount", s_GPIB.GPIB_REMEASCNT );

    // abysmaleye 12.01.18 : Reconnect_NetworkDrive 추가
    IniFile->WriteString("GPIB", "Tester_IP", s_GPIB.Tester_IP         );
    IniFile->WriteString("GPIB", "Network_Drive", s_GPIB.Network_Drive     );
    IniFile->WriteString("GPIB", "Network_Drive_Path", s_GPIB.Network_Drive_Path);

    IniFile->WriteString("GPIB", "Recipe_Drive", s_GPIB.Recipe_Drive     );
	IniFile->WriteString("GPIB", "Recipe_Drive_Path", s_GPIB.Recipe_Drive_Path);

	IniFile->WriteString("CONFIG", "GPDPATH", s_GPIB.GPD_PATH);

    delete IniFile;
    IniFile = NULL;
}
//---------------------------------------------------------------------------

void __fastcall _AutoTester::Reconnect_NetworkDrive()
{
    AnsiString msg = "";

    msg = "C:\\\\WINDOWS\\\\system32\\\\net.exe use "
          + s_GPIB.Network_Drive + " \\\\" + s_GPIB.Tester_IP
          + "\\" + s_GPIB.Network_Drive_Path;
    //msg = msg + "C:\\\\WINDOWS\\\\system32\\\\net.exe use Z: \\\\Eyecom\\prober";

    LogTester->AddLog("공유 폴더 접속 시도 : " + msg);

    WinExec(msg.c_str(), SW_HIDE);

    LogTester->AddLog( "공유 폴더 접속 : " + msg);
}
//---------------------------------------------------------------------------
// JJangse 14.02.17 : FDC 관련 작업1

void __fastcall _AutoTester::Reconnect_NetworkDrive1()
{
    AnsiString msg = "";
    AnsiString path1 = "V:";
    AnsiString path2 = "FDC";

    msg = "C:\\\\WINDOWS\\\\system32\\\\net.exe use " + path1 + " \\\\" + s_GPIB.Tester_IP + "\\" + path2;
    //msg = msg + "C:\\\\WINDOWS\\\\system32\\\\net.exe use Z: \\\\Eyecom\\prober";

	LogTester->AddLog("공유 폴더 접속 시도 : " + msg);

	WinExec(msg.c_str(), SW_HIDE);

    LogTester->AddLog( "FDC공유 폴더 접속 : " + msg)
    ;
}
//---------------------------------------------------------------------------

void _AutoTester::FDCData_Load()
{
	String path = GstPath + "FDC\\FDC.dat";

	if( FileExists(path) == false )
	{
		LogTester->AddLog("NOT FOUND TESTER FDC FILE : " + path);
		return;
	}

	std::auto_ptr<TStringList>lst(new TStringList);
	std::auto_ptr<TStringList>token(new TStringList);

	lst->LoadFromFile(path);

	for(int i = 0; i < lst->Count; i++)
	{
		token->CommaText = lst->Strings[i];

		if( token->Count > 1 )
		{
			for(int j = 0; j < token->Count; j += 2)
			{
				if( token->Strings[j].Pos("C_SMU") > 0 )
				{
					if( token->Strings[j].Pos("VS") > 0 )
					{
						FDC_DATA.C_DATA[j/2].VS = token->Strings[j+1];
					}
					else if( token->Strings[j].Pos("IS") > 0 )
					{
						FDC_DATA.C_DATA[j/2].IS = token->Strings[j+1];
                    }
				}
				else if( token->Strings[j].Pos("D_SMU") > 0 )
				{
					if( token->Strings[j].Pos("VS") > 0 )
					{
						FDC_DATA.D_DATA[j/2].VS = token->Strings[j+1];
					}
					else if( token->Strings[j].Pos("IS") > 0 )
					{
						FDC_DATA.D_DATA[j/2].IS = token->Strings[j+1];
                    }
				}
				else if( token->Strings[j].Pos("A_SMU") > 0 )
				{
					if( token->Strings[j].Pos("VS") > 0 )
					{
						FDC_DATA.A_DATA[j/2].VS = token->Strings[j+1];
					}
					else if( token->Strings[j].Pos("IS") > 0 )
					{
						FDC_DATA.A_DATA[j/2].IS = token->Strings[j+1];
					}
				}
				else if( token->Strings[j].Pos("B_SMU") > 0 )
				{
					if( token->Strings[j].Pos("VS") > 0 )
					{
						FDC_DATA.B_DATA[j/2].VS = token->Strings[j+1];
					}
					else if( token->Strings[j].Pos("IS") > 0 )
					{
						FDC_DATA.B_DATA[j/2].IS = token->Strings[j+1];
                    }
				}
			}
		}
    }

}
//---------------------------------------------------------------------------



