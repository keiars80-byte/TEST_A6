//---------------------------------------------------------------------------
#include <vcl.h>
#include <stdio.h>

#pragma hdrstop

#include "dm_FDC.h"
#include "uHWEngineObject.h"
#include "uCommon.h"
#include "uXMLEtcData.h"
#include "uXMLSpeedData.h"
#include "uLogCommon.h"
#include "uAutoLinear.h"
#include "uEFUComm.h"
#include "uXMLTimeData.h"
#include "uIONComm.h"
#include "uDMCIMComm.h"
#include "uFrmFDCListViewer.h"
#include "uThrLogObject.h"
#include "clsESVMMng.h"
#include "uI7107Comm.h"
#include "uAutoTester.h"
#include "clsPinBlobMng.h"
#include "dm_MCC.h"

#include "u_GlobarVar.h"

#include "uCommAccura.h"

#include "uTLSeq.h"
#include "uHCSeq.h"

#include "uCommPA10041.h"

#include "uAutoEvent.h"
#include "uTempHumiComm.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma classgroup "System.Classes.TPersistent"
#pragma resource "*.dfm"
TdmFDC *dmFDC;

_FDC_DATA FDC_DATA;
//---------------------------------------------------------------------------

__fastcall TdmFDC::TdmFDC(TComponent* Owner)
	: TDataModule(Owner)
{
	LstFDC = new TThreadList();
    FDC_DATA.DcolAlarm = "0";
//	String tPath;
//	tPath = ExtractFileName(Path);
//	tPath = "ini\\FDC";
//
//	if (DirectoryExists(tPath) == false)
//	{
//		ForceDirectories(tPath);
//	}
//
//	String tName;
//	tName = tPath + "\\FDCList.lst";
//
//	FDC_FStream = new TFileStream(tName, fmOpenReadWrite | fmShareDenyWrite    );

	bufValue.Length =0;

	tmrFDC = new TTimer(Application);
	tmrFDC->Enabled = true;
	tmrFDC->Interval = 1000;
	tmrFDC->OnTimer = tmrFDCTimer;

	EFU_TIME = new TTimeCheck;
	EFU_TIME->Set(5000);
}
//---------------------------------------------------------------------------

void __fastcall TdmFDC::DataModuleDestroy(TObject *Sender)
{
	tmrFDC->Enabled = false;

	if(NULL != LstFDC	)
	{
		delete LstFDC;
		LstFDC = NULL;
	}
	if(NULL != tmrFDC	)
	{
		delete tmrFDC;
		tmrFDC = NULL;
	}
	if(NULL != EFU_TIME	)
	{
		delete EFU_TIME;
		EFU_TIME = NULL;
	}

//	delete FDC_FStream;
}
//---------------------------------------------------------------------------

void __fastcall TdmFDC::tmrFDCTimer(TObject *Sender)
{
	tmrFDC->Enabled = false;

	String sStep = "";

	try
	{
		sStep += "1";
		FDCReport();

//		sStep += "2";
		ClearFDCData();

		sStep += "2";
		Load_FDCData();

		sStep += "3";
		Save_FDCData();

		sStep += "4";
	}
	catch(Exception &e)
	{
		LogException->AddLog("[TdmFDC] Exception : (" + sStep + ") " + e.Message);
    }

	tmrFDC->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TdmFDC::FDCReport()
{
	bool bRes = false;

	TDateTime FileTime;
	TDateTime CIMFileTime;
	FileAge(Application->ExeName,FileTime,true);
	String sVersion = FormatDateTime("YYYYMMDD", FileTime);

	// Shinsw 2024.09.10 : CIM Version Add.
	String sCIMPath = "C:\\Yes_Project\\CIM\\_ECS_Bin\\CIM_Agent_A6.exe";
	FileAge(sCIMPath,CIMFileTime,true);
	String sCIMVersion = FormatDateTime("YYYYMMDD", CIMFileTime);

	TStringBuilder *sb = new TStringBuilder(100000);
    __try
	{
		try
		{
			// ------------------------------------------------------------------
			// Version  (1,2)
			sb->Append(sCIMVersion)->Append(",");  // 1000 CIM Program Version	// 01
			sb->Append(sVersion)->Append(",");     // 1001 EQP Program Version	// 02

			// ------------------------------------------------------------------

			// VIS (3~10)
			const char* isolatorIO[] =
			{
				"ISOLATOR_UP_CHECK_1",
				"ISOLATOR_UP_CHECK_2",
				"ISOLATOR_UP_CHECK_3",
				"ISOLATOR_UP_CHECK_4",
				"ISOLATOR_DOWN_CHECK_1",
				"ISOLATOR_DOWN_CHECK_2",
				"ISOLATOR_DOWN_CHECK_3",
				"ISOLATOR_DOWN_CHECK_4"
			};

			for (int i = 0; i < 8; i++)
			{
				bRes = HWEngine->OnOff[isolatorIO[i]];
				sb->Append(bRes ? "1," : "0,");
			}

			// ------------------------------------------------------------------

			// Time (11~14)
			sb->Append(FDC_DATA.STG_LOAD_TIME)->Append(",");
			sb->Append(FDC_DATA.STG_UNLOAD_TIME)->Append(",");
			sb->Append(FDC_DATA.STG_PREALINE_TIME)->Append(",");
			sb->Append(FDC_DATA.STG_SHUTTER_OC_TIME)->Append(",");

			// ------------------------------------------------------------------

			// Contact Count (15~18)
			EtcData->SetDefaultPath = "DATASECTION|CONTACT_COUNT";
			sb->Append(String(EtcData->Value["Front left"]["Value"]))->Append(",");
			sb->Append(String(EtcData->Value["Front right"]["Value"]))->Append(",");
			sb->Append(String(EtcData->Value["Rear left"]["Value"]))->Append(",");
			sb->Append(String(EtcData->Value["Rear right"]["Value"]))->Append(",");

			// ------------------------------------------------------------------

			// Edge State (19~22)
			const char* prober[] =
			{
				"FRONT_LEFT_PROBER",
				"FRONT_RIGHT_PROBER",
				"REAR_LEFT_PROBER",
				"REAR_RIGHT_PROBER"
			};

			for (int i = 0; i < 4; i++)
			{
				bRes = HWEngine->EdgeGet(prober[i], 3);
				sb->Append(bRes ? "1," : "0,");
			}

			// ------------------------------------------------------------------

			//Group Mark Search Offset Value (23~30)
			sb->Append(String(FDC_DATA.FL_GRP_SEARCH_OFFSET_X))->Append(String(","));
			sb->Append(String(FDC_DATA.FL_GRP_SEARCH_OFFSET_Y))->Append(String(","));
			sb->Append(String(FDC_DATA.FR_GRP_SEARCH_OFFSET_X))->Append(String(","));
			sb->Append(String(FDC_DATA.FR_GRP_SEARCH_OFFSET_Y))->Append(String(","));
			sb->Append(String(FDC_DATA.RL_GRP_SEARCH_OFFSET_X))->Append(String(","));
			sb->Append(String(FDC_DATA.RL_GRP_SEARCH_OFFSET_Y))->Append(String(","));
			sb->Append(String(FDC_DATA.RR_GRP_SEARCH_OFFSET_X))->Append(String(","));
			sb->Append(String(FDC_DATA.RR_GRP_SEARCH_OFFSET_Y))->Append(String(","));
			//---------------------------------

			//Linear Speed (31~36)
			sb->Append(String(HWEngine->IsMoving["FRONT_LEFT_HEAD"]	? SpeedData->Value["LINEAR"]["Linear Move"]["Value"]: String("0")))->Append(String(","));
			sb->Append(String(HWEngine->IsMoving["FRONT_RIGHT_HEAD"]? SpeedData->Value["LINEAR"]["Linear Move"]["Value"]: String("0")))->Append(String(","));
			sb->Append(String(HWEngine->IsMoving["FRONT_GANTRY"]	? SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]: String("0")))->Append(String(","));
			sb->Append(String(HWEngine->IsMoving["REAR_LEFT_HEAD"]	? SpeedData->Value["LINEAR"]["Linear Move"]["Value"]: String("0")))->Append(String(","));
			sb->Append(String(HWEngine->IsMoving["REAR_RIGHT_HEAD"]	? SpeedData->Value["LINEAR"]["Linear Move"]["Value"]: String("0")))->Append(String(","));
			sb->Append(String(HWEngine->IsMoving["REAR_GANTRY"]		? SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]: String("0")))->Append(String(","));
			//---------------------------------

			//Linear Position (37~42)
			sb->Append(String(FDC_DATA.LIN_FL_POS_X))->Append(String(","));
			sb->Append(String(FDC_DATA.LIN_FR_POS_X))->Append(String(","));
			sb->Append(String(FDC_DATA.LIN_F_POS_Y ))->Append(String(","));
			sb->Append(String(FDC_DATA.LIN_RL_POS_X))->Append(String(","));
			sb->Append(String(FDC_DATA.LIN_RR_POS_X))->Append(String(","));
			sb->Append(String(FDC_DATA.LIN_R_POS_Y ))->Append(String(","));
			//---------------------------------

			//Linear Distance (43~48)
			sb->Append(FormatFloat("0.000", AutoLinear->s_LinDistance.FL))->Append(String(","));
			sb->Append(FormatFloat("0.000", AutoLinear->s_LinDistance.FR))->Append(String(","));
			sb->Append(FormatFloat("0.000", AutoLinear->s_LinDistance.FG))->Append(String(","));
			sb->Append(FormatFloat("0.000", AutoLinear->s_LinDistance.RL))->Append(String(","));
			sb->Append(FormatFloat("0.000", AutoLinear->s_LinDistance.RR))->Append(String(","));
			sb->Append(FormatFloat("0.000", AutoLinear->s_LinDistance.RG))->Append(String(","));
			//---------------------------------

			// Lift Pin 동작 시간 (49~54)
			sb->Append(String(s_Running_time.LiftUp_Time[0]))->Append(String(","));
			sb->Append(String(s_Running_time.LiftDown_Time[3]))->Append(String(","));
			sb->Append(String(s_Running_time.LiftUp_Time[1]))->Append(String(","));
			sb->Append(String(TimeData->Value["DELAY"]["Lift Up"]["Value"]))->Append(String(","));
			sb->Append(String(s_Running_time.LiftUp_Time[3]))->Append(String(","));
			sb->Append(String(Version.EQP_TYPE == 1 ? s_Running_time.LiftDown_Time[3] : String("0")))->Append(String(","));
			//---------------------------------

			//EFU RPM(55~70) 16개
			float efuValue = 0.0;
			String sPV = "";

			for (int i = 0; i < EFUCOMM->MAX_EFU_COUNT; i++)
			{
				sPV      = EFUCOMM->Get_Value("PV" + IntToStr(i + 1));
				efuValue = StrToFloatDef(sPV, 0.0);

				if (HWEngine->OnOff["EFU_POWER"] == ioOn &&
					HWEngine->OnOff["EFU_ALARM"] == ioOff)
				{
					bRes = EFU_TIME->Check();

					if (efuValue > 800 && bRes == false)
					{
						efuValue = 800;
					}
					else
					{
						EFU_TIME->Set(5000);
					}

					sb->Append(FormatFloat("0.000", efuValue))
					  ->Append(String(","));
				}
				else
				{
					sb->Append(String("0.000"))
					  ->Append(String(","));

					EFU_TIME->Set(5000);
				}
			}
			//---------------------------------

			//TESTER SW VERSION(71)
			sb->Append(String("1.1"))->Append(String(","));
			//---------------------------------

			//ION ALARM (72~107)
			for(int i = 0; i < MAX_IONIZER; i++)
			{
				sb->Append(String(IONComm[i]->Get_Value("ALARM_1")))->Append(String(","));
				sb->Append(String(IONComm[i]->Get_Value("ALARM_2")))->Append(String(","));
				sb->Append(String(IONComm[i]->Get_Value("ALARM_3")))->Append(String(","));
				sb->Append(String(IONComm[i]->Get_Value("ALARM_4")))->Append(String(","));
			}

			for(int i = 0; i < MAX_IONIZER; i++)
			{
				if( HWEngine->OnOff["X-RAY_REMOTE_ON"] == ioOn )
				{
			      	sb->Append(String(IONComm[i]->Get_Value("CONNECT_1")))->Append(String(","));
			      	sb->Append(String(IONComm[i]->Get_Value("CONNECT_2")))->Append(String(","));
			      	sb->Append(String(IONComm[i]->Get_Value("CONNECT_3")))->Append(String(","));
					sb->Append(String(IONComm[i]->Get_Value("CONNECT_4")))->Append(String(","));
				}
				else sb->Append(String("0,0,0,0"))->Append(String(","));
			}

			for(int i = 0; i < MAX_IONIZER; i++)
			{
				sb->Append(String(IONComm[i]->Get_Value("RUNTIME_1")))->Append(String(","));
				sb->Append(String(IONComm[i]->Get_Value("RUNTIME_2")))->Append(String(","));
				sb->Append(String(IONComm[i]->Get_Value("RUNTIME_3")))->Append(String(","));
				sb->Append(String(IONComm[i]->Get_Value("RUNTIME_4")))->Append(String(","));
			}
			//---------------------------------

			// STATE ADD DATA TESTER ( 108 )
			sb->Append(String("0"))->Append(String(","));
			//---------------------------------

			// Linear 정지 부하율 (109~116)
			for (int i = 0; i < 8; i++)
			{
				sb->Append(FormatFloat("0.0", AutoLinear->LinFollow.Head[i]))->Append(String(","));
			}
			//---------------------------------

			// Clamp Up/Down 속도 (117~130)
			for (int i = 0; i < 14; i++)
			{
				sb->Append((HWEngine->OnOff["GUIDE_CLAMP_UP_1_2_3"] == ioOn || HWEngine->OnOff["GUIDE_CLAMP_UP_4"] == ioOn)
						? String(s_Running_time.Clamp_Up[i])
						: String(s_Running_time.Clamp_Down[i]))
				  ->Append(String(","));
			}
			//---------------------------------

			// Clamp Push/Pull 속도 (131~144)
			for (int i = 0; i < 14; i++)
			{
				sb->Append((HWEngine->OnOff["GUIDE_CLAMP_PUSH_1_2_3"] == ioOn || HWEngine->OnOff["GUIDE_CLAMP_PUSH_4"] == ioOn)
						? String(s_Running_time.Clamp_Push[i])
						: String(s_Running_time.Clamp_Pull[i]))
				  ->Append(String(","));
			}
			//---------------------------------

			//HEEHO : 20210507 : TESTER FDC (145 ~ 192)
			String C_VS = "", C_IS = "", D_VS = "", D_IS = "", A_VS = "", A_IS = "", B_VS = "", B_IS = "";
			String Comma = "";

			for(int i = 0; i < 6; i++)
			{
				if( i == 0 ) Comma = "";
				else		 Comma = ",";

				C_VS += Comma + "0"; // AutoTester->FDC_DATA.C_DATA[i].VS;
				C_IS += Comma + "0"; // AutoTester->FDC_DATA.C_DATA[i].IS;
				D_VS += Comma + "0"; // AutoTester->FDC_DATA.D_DATA[i].VS;
				D_IS += Comma + "0"; // AutoTester->FDC_DATA.D_DATA[i].IS;
				A_VS += Comma + "0"; // AutoTester->FDC_DATA.A_DATA[i].VS;
				A_IS += Comma + "0"; // AutoTester->FDC_DATA.A_DATA[i].IS;
				B_VS += Comma + "0"; // AutoTester->FDC_DATA.B_DATA[i].VS;
				B_IS += Comma + "0"; // AutoTester->FDC_DATA.B_DATA[i].IS;
			}

			sb->Append(String(C_VS))->Append(String(","));
			sb->Append(String(C_IS))->Append(String(","));
			sb->Append(String(D_VS))->Append(String(","));
			sb->Append(String(D_IS))->Append(String(","));
			sb->Append(String(A_VS))->Append(String(","));
			sb->Append(String(A_IS))->Append(String(","));
			sb->Append(String(B_VS))->Append(String(","));
			sb->Append(String(B_IS))->Append(String(","));
			//---------------------------------

			//HEEHO : 20210507 : TESTER LEAKAGE (193 ~ 240)
			for (int i = 0; i < 12; i++)
			{
				sb->Append(String(AutoTester->sLEAK_DATA.FL[i]))->Append(String(","));
				sb->Append(String(AutoTester->sLEAK_DATA.FR[i]))->Append(String(","));
				sb->Append(String(AutoTester->sLEAK_DATA.RL[i]))->Append(String(","));
				sb->Append(String(AutoTester->sLEAK_DATA.RR[i]))->Append(String(","));
			}
			//---------------------------------

			// GPS , UPS	(241,242)
			sb->Append(HWEngine->OnOff["GPS_CIRCUIT_BREAKER_TRIP"] ? String("1") : String("0"))->Append(String(","));
			sb->Append(HWEngine->OnOff["UPS_CIRCUIT_BREAKER_TRIP"] ? String("1") : String("0"))->Append(String(","));
			//---------------------------------

			//TESTER DCOLL SUCCESS : (243)
			sb->Append(String(FDC_DATA.DcolAlarm))->Append(String(","));
			//---------------------------------

			//THERMO STREA, TOP LIGHT : (244~251)
			for (int i = 0; i < 4; i++)
			{
				sb->Append(FormatFloat("0", TL_NowNit[i]))->Append(String(","));
			}
			for (int i = 0; i < 4; i++)
			{
				sb->Append(FormatFloat("0.0", HCSeq[i]->Process_Temp))->Append(String(","));
			}
			//---------------------------------

			// PROBE Z AXIS : (252~255)
			sb->Append(FormatFloat("0.0", HWEngine->ReadLP["FRONT_LEFT_PROBER"]))->Append(String(","));
			sb->Append(FormatFloat("0.0", HWEngine->ReadLP["FRONT_RIGHT_PROBER"]))->Append(String(","));
			sb->Append(FormatFloat("0.0", HWEngine->ReadLP["REAR_LEFT_PROBER"]))->Append(String(","));
			sb->Append(FormatFloat("0.0", HWEngine->ReadLP["REAR_RIGHT_PROBER"]))->Append(String(","));
			//---------------------------------

			//VACUUM, CDA : 256 ~ 261
			for (int i = 0; i < 6; i++)
			{
				sb->Append(FormatFloat("0.00", I7107Comm[0]->s_7107[i].fData))->Append(String(","));
			}
			//---------------------------------

			//Contact Scrap ( 262 ~ 357 )
			String fl_blob = "";
			String fr_blob = "";
			String rl_blob = "";
			String rr_blob = "";

			PinBlobMng->BlobResultLoad("FL");
			PinBlobMng->BlobResultLoad("FR");
			PinBlobMng->BlobResultLoad("RL");
			PinBlobMng->BlobResultLoad("RR");

			for(int i = 0; i < 12; i++)
			{
				fl_blob += FormatFloat("0.0",s_BlobResult.FL[i].X) + "," + FormatFloat("0.0",s_BlobResult.FL[i].Y)+ ",";
				fr_blob += FormatFloat("0.0",s_BlobResult.FR[i].X) + "," + FormatFloat("0.0",s_BlobResult.FR[i].Y)+ ",";
				rl_blob += FormatFloat("0.0",s_BlobResult.RL[i].X) + "," + FormatFloat("0.0",s_BlobResult.RL[i].Y)+ ",";
				rr_blob += FormatFloat("0.0",s_BlobResult.RR[i].X) + "," + FormatFloat("0.0",s_BlobResult.RR[i].Y)+ ",";
			}
			sb->Append(fl_blob);
			sb->Append(fr_blob);
			sb->Append(rl_blob);
			sb->Append(rr_blob);
			//---------------------------------

			// ESVM ( 358 ~ 371 )
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[0].PV))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[0].AVG))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[0].MIN))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[0].MAX))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[0].RANGE))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[0].SLOPE))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[0].STD))->Append(String(","));

			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[1].PV))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[1].AVG))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[1].MIN))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[1].MAX))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[1].RANGE))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[1].SLOPE))->Append(String(","));
			sb->Append(FormatFloat("0.00", CommPA10041->s_PA10041[1].STD))->Append(String(","));
			//---------------------------------

			// Shinsw 2024.09.03 : Temp Sensor Add. (372 ~ 375)
			for (int i = 0; i < MAX_TEMPHUMI; i++)
			{
				sb->Append(String(TempHumiComm[i]->Get_Value("PV")))->Append(String(","));
			}
			//---------------------------------

			// Shinsw 2024.09.03 : Vision Version Add. (376)
			sb->Append(String("20240424"))->Append(String(","));
			//---------------------------------

			// Shinsw 2024.09.03 : EFU State Add. (377 ~ 392)
			for (int i = 0; i < EFUCOMM->MAX_EFU_COUNT; i++)
			{
				sb->Append((HWEngine->OnOff["EFU_POWER"] == ioOn && HWEngine->OnOff["EFU_ALARM"] == ioOff) ? String("0") : String("1"));
				sb->Append(String(","));
			}
			//---------------------------------

			// Shinsw : 담당자 요청
			// STATE LOADING CHECK ( 393 )
			if( HWEngine->OnOff["STAGE_LOADING_CHECK"] == ioOn )
			{
				sb->Append(String("1"))->Append(String(","));
			}
			else if( HWEngine->OnOff["STAGE_WORK_CHECK"] == ioOn )
			{
				sb->Append(String("2"))->Append(String(","));
			}
			else
			{
				sb->Append(String("0"))->Append(String(","));
			}
			//---------------------------------

			// Shinsw 2025.09.03 : 담당자 요청
			// STATE SHUTTER CHECK ( 394 )
			if( HWEngine->OnOff["SHUTTER_OPEN_CHECK"] == true )
			{
				sb->Append(String("1"));
			}
			else if( HWEngine->OnOff["SHUTTER_CLOSE_CHECK"] == true )
			{
				sb->Append(String("2"));
			}
			else
			{
				sb->Append(String("0"));
			}
			//---------------------------------

			// Accura : (60000 ~ 60019)
			for (int i = 0; i < 20; i++)
			{
				sb->Append(String(","))->Append(FormatFloat("0.000", CommAccura->s_Accura[i].fData));
			}
			//---------------------------------

			String StateMsg = sb->ToString();

			if( DMCIMComm->Connected == true )
			{
				if( EqpIOReportStateOld != StateMsg )
				{
					FDC_DATA.EQP_IO = StateMsg;

					Separate_Value(StateMsg);
	//				SV_Report(StateMsg);

					if(JobDataList->GetState("ReportSVData") != jbsRun ) JobDataList->Start("ReportSVData");

	//				th_CIMInterface->CIM_RUN = CIM_EQP_IO_REPORT; //(9111)  장비쪽 IO를 전달
	//                DMCIMComm->FireEvent( );
					EqpIOReportStateOld = StateMsg;
				}
			}

			m_sFDCValue = StateMsg;
		}
		catch(Exception &e)	//jeonjaehoon 20190130 : EFU FDC Issue 관련 예외 처리
		{
			EQPIOReportExceptionCount++;
			LogException->AddLog( "[TdmFDC] EQPIOReport : " + IntToStr(EQPIOReportExceptionCount) + ", " + e.Message);
		}
	}
	__finally
	{
		delete sb;
	}
}
//---------------------------------------------------------------------------

void __fastcall TdmFDC::Load_FDCData()
{
	String Path = "";
	Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\FDC\\" + "FDCList.lst";

	if( true != FileExists(Path) )
	{
		return;
	}

	TStringList* stList = NULL;
	String sData = "";
	int nMax = 0;

	try
	{
		stList = new TStringList();
		stList->LoadFromFile(Path);

		nMax = stList->Count;

		String tmp = stList->Strings[0];
		for( int i = 1; i < nMax; i++ )
		{
			if( stList->Strings[i].Trim() == "" ){
				continue; // Data가 빈공간은 패스 ~
			}

			sData = stList->Strings[i].Trim();
			SetValue(sData);
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[TdmFDC] Load_FDCData : (" + IntToStr(nMax) + ") " + e.Message);
	}

	if( NULL != stList )
	{
		stList->Clear();
		delete stList;
		stList = NULL;
	}
}
//---------------------------------------------------------------------------

void TdmFDC::SetValue(String sList)
{
	TList * pList = LstFDC->LockList();

	TStringList* pSList = NULL;

	int nCnt = pList->Count;

	try
	{
		pSList = new TStringList();
		pSList->CommaText = sList;

		_FDCData* pFDC = new _FDCData;

		pFDC->Number 	= pSList->Strings[0];
		pFDC->ID	   	= pSList->Strings[1];
		pFDC->Name    	= pSList->Strings[2];
		pFDC->Value		= pSList->Strings[3];
		pFDC->LowRange	= pSList->Strings[4];
		pFDC->HighRange	= pSList->Strings[5];
		pFDC->Count		= pSList->Strings[6];
		pFDC->Enable  	= pSList->Strings[7];

		pList->Add(pFDC);

		if( NULL != pSList )
		{
			pSList->Clear();
			delete pSList;
			pSList = NULL;
        }
	}
	catch(Exception &e)
	{
    	LogException->AddLog("[TdmFDC] SetValue (" + IntToStr(nCnt) + ") : " + e.Message);
    }

	LstFDC->UnlockList();
}
//---------------------------------------------------------------------------

void TdmFDC::ClearFDCData()
{
	TList *pList = LstFDC->LockList();

	String sStep = "";
	try
	{
//		LogEqp->AddLog("[TdmFDC] ClearFDCData : Count = " + IntToStr(tmpList->Count));
		sStep += "1";
		for (int i = 0; i < pList->Count; i++)
		{
			_FDCData* pFDC = (_FDCData *) pList->Items[i];
			if( NULL != pFDC )
			{
				delete pFDC;
				pFDC = NULL;
			}
		}

		sStep += "2";
		pList->Clear();

		sStep += "3";
//		LogEqp->AddLog("[TdmFDC] ClearFDCData : Done");
	}
	catch(Exception &e)
	{
		LogException->AddLog("[TdmFDC] ClearFDCData : (" + sStep + ")" + e.Message);
	}

	LstFDC->UnlockList();
}
//---------------------------------------------------------------------------

void __fastcall TdmFDC::Save_FDCData()
{
	TList *pList = LstFDC->LockList();

	String sData = "";
	String sBuff = "";
	String sStep = "";

	String sPath	 = ExtractFilePath(Application->ExeName) + "Ini\\FDC\\";
	String sFilePath = sPath + "FDCList.lst";
	String sCopyPath = sPath + "FDCList_Copy.lst";

	if( true != DirectoryExists(sPath) )
	{
		ForceDirectories(sPath);
	}

	TStringList * pSList = NULL;
	TStringList * pSData = NULL;

	try
	{
		sStep = "1";

		pSList = new TStringList();
		pSList->Clear();
		pSList->Add("NO,ID,Name,Value,Low,High,Count,Enable,");

		pSData = new TStringList();
		pSData->CommaText = m_sFDCValue;

		sStep += "2";

		for(int i = 0; i< pList->Count; i++)
		{
			_FDCData* pFDC = (_FDCData*) pList->Items[i];
//			if( bufValue[i] == "")	// ??
//			{
//				bufValue[i] = 0;
//			}
			sBuff = pSData->Strings[i];
			if( sBuff == "" )	sBuff = "0";

			sData  = pFDC->Number 	+ ",";
			sData += pFDC->ID 		+ ",";
			sData += pFDC->Name		+ ",";
//			sData += bufValue[i]	+ ",";
			sData += sBuff 			+ ",";
			sData += pFDC->LowRange + ",";
			sData += pFDC->HighRange+ ",";
			sData += pFDC->Count	+ ",";
			sData += pFDC->Enable  	+ ",";

			pSList->Add(sData);

			delete pFDC;
			pFDC = NULL;
		}

		sStep += "3";
		pList->Clear();

		sStep += "4";
		pSList->SaveToFile(sFilePath);

		sStep += "5";
		if( true == FileExists(sFilePath) )
		{
			// File Copy
			sStep += "6";
			CopyFile(sFilePath.c_str(), sCopyPath.c_str(), false);
		}

		sStep += "7";
	}
	catch ( Exception &e )
	{
		LogException->AddLog("[TdmFDC] Save_FDCData (" + sStep + ") : " + e.Message);
	}

	if( NULL != pSList )
	{
		pSList->Clear();
		delete pSList;
		pSList = NULL;
	}

	if( NULL != pSData )
	{
		pSData->Clear();
		delete pSData;
		pSData = NULL;
    }

	LstFDC->UnlockList();
}
//---------------------------------------------------------------------------

void TdmFDC::Separate_Value(String Msg)
{
	TStringList* pSubList = NULL;

	try
	{
		pSubList = new TStringList();
		pSubList->StrictDelimiter = true;
		pSubList->Delimiter = ',';
		pSubList->Clear();

		pSubList->DelimitedText = Msg;

		bufValue.Length = pSubList->Count;

		for(int i = 0 ;i < bufValue.Length ; i++)
		{
			bufValue[i] = pSubList->Strings[i];
		}

	    if( dmMCC != NULL )
	    {
			dmMCC->CrMcc->Enter();
			try
			{
				bufValue.Copy(dmMCC->FDCValue);
				bufValue.Copy(AutoEvent->FDCValue);
			}
			__finally
			{
				dmMCC->CrMcc->Leave();
            }
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[TdmFDC] Separate_Value : " + e.Message);
	}

	if( NULL != pSubList )
	{
		pSubList->Clear();
		delete pSubList;
		pSubList = NULL;
	}
}
//---------------------------------------------------------------------------

void TdmFDC::SV_Report(String StateMsg)
{
	TStringList* pSubList = NULL;

	try
	{
		pSubList = new TStringList();
		pSubList->StrictDelimiter = true;
		pSubList->Delimiter = ',';
		pSubList->Clear();

		pSubList->DelimitedText = StateMsg;

		SV_bufValue.Length = pSubList->Count;

		for(int i = 0 ;i < SV_bufValue.Length ; i++)
		{
			SV_bufValue[i] = pSubList->Strings[i];
		}

		if( NULL != pSubList )
		{
			pSubList->Clear();
			delete pSubList;
			pSubList = NULL;
		}

		AutoEvent->mpCR->Enter();
		SV_bufValue.Copy(AutoEvent->FDCValue);
		AutoEvent->mpCR->Leave();


	}
	catch(Exception &e)
	{
		LogException->AddLog("[TdmFDC] Separate_Value : " + e.Message);
	}
}
//---------------------------------------------------------------------------


