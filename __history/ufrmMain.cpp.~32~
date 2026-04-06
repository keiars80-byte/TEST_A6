//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ufrmMain.h"

#include <IniFiles.hpp>
#include <memory>         // INI Files

#include "uDMFTP2.h"

#include "uAutoStage.h"
#include "uAutoRun.h"
#include "uAutoVision.h"
#include "uAutoLinear.h"
#include "uAutoTester.h"
#include "uAutoEvent.h"
#include "uAutoMeasure.h"
#include "uAutoInitial.h"

#include "uJobDataList.h"
#include "uLanguageConvertor.h"
#include "uCommon.h"
#include "uHWCommon.h"
#include "uHWEngineObject.h"
#include "uLogMng.h"
#include "CHILDWIN.h"
#include "uJobEndMessage.h"
#include "uDMCIMComm.h"

#include "clsESVMMng.h"

#include "uXMLPosData.h"
#include "uXMLRunData.h"
#include "uXMLETCData.h"
#include "uXMLAlarmDataList.h"

#include "About.h"
#include "uFrmLanguageConvertor.h" // Kevin add : Language convertor - List Editor
#include "uFrmLostGlass.h"
#include "uFrmMaintModeChange.h"
#include "uFrmIOControl.h"
#include "uFrmDCMotor.h"
#include "uFrmStartOption.h"
#include "uFrmSplash.h"
#include "uFrmLogView.h"
#include "uFrmTimeData.h"
#include "uFrmEtcData.h"
#include "uFrmAlignControl.h"
#include "uFrmVisionControl.h"
#include "uFrmTesterControl.h"
#include "uFrmStageOperation.h"
#include "uFrmInitialize.h"
#include "uFrmLogIn.h"
#include "uFrmEtcStatus.h"
#include "uFrmManualMain.h"
#include "uFrmPosData.h"
#include "uFrmSpeedData.h"
#include "uFrmRunData.h"
#include "uFrmAutoRun.h"
#include "uFrmGoldPlate.h"	// JJangse 2018.07.12 : GoldPlate
#include "uFrmStageRoughness.h"
#include "ufrmPPID_Update.h"
//#include "uFrmAlarm.h"

#include "uFrmAlarm_CSOT.h"

#include "uFrmWarning.h"
#include "uFrmUserManager.h"
#include "uFrmCycleTest.h"
#include "uFrmView.h"
#include "uFrmPPID4HeadV2.h"
#include "uFrmAlignControl.h"
#include "uFrmScrap.h"
#include "uFrmTipCleaning2.h"
#include "uFrmFDCListViewer.h"
#include "uXMLEtcData.h"

#include "clsEMSInterlock.h"

#include "uFrmAlarmList.h"
#include "uFrmStageNavigator.h"
#include "uFrmBLCalibration.h"
#include "uFrmEcsSimul.h"
#include "uFrmVCRKeyIn.h"
#include "uFrmGlassDataChange.h"

// Kevin CIM VCR B8
#include "uFrmVCRReadingFail.h"
#include "uFrmVCRMismatch.h"

#include "uFrmRepeatTest.h"
#include "uFrmJobMonitor.h"

#include "uFrmPM.h"
#include "uFrmPMCodeSelect.h"
#include "about.h"

#include "ufrmFTPTest.h"
#include "uFrmPM_KR.h"
#include "uFrmRestartConfirm_TSP.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TMainForm *MainForm;
//---------------------------------------------------------------------------

__fastcall TMainForm::TMainForm(TComponent* Owner)
	: TForm(Owner)
{
	frmPosData           = NULL;
	FrmDCMotor           = NULL;
	frmStageOperation    = NULL;
	frmManualMain        = NULL;
	frmVisionControl     = NULL;
	frmAlignControl      = NULL;
	frmPPID4HeadV2       = NULL;
//	frmAlarm             = NULL;
	FrmAlarmCSOT         = NULL;
	frmLanguageConvertor = NULL;  // Kevin add : Language convertor - List Editor
	frmBLCalibration     = NULL;
	frmModeChange 		 = NULL;
	FrmIOControl         = NULL;
	frmEtcData           = NULL;

//	IsMultiThread = true;
	IsMultiThread = false;
	m_bExit		  = false;
	m_sTitle	  = "";

//	JobDataList->Add("MouseCheck"     , jbl1 , &MouseCheck);
//	JobDataList->Start("MouseCheck");

	miSeq = 0;

	dmFTP2 = new TdmFTP2(NULL);	// JJangse 20180720 : FTP Used

	ESVMMng = new TclsESVMMng;
}
//---------------------------------------------------------------------------

void TMainForm::HelpToRightPosition()
{
	TMenuItemInfo   ItemInfo;
	ZeroMemory(&ItemInfo, sizeof(ItemInfo));
	ItemInfo.cbSize = sizeof(TMenuItemInfo);
    ItemInfo.fMask = MIIM_TYPE;
	GetMenuItemInfo(MainMenu->Handle, Help1->Command, false, &ItemInfo);

	ItemInfo.fType = ItemInfo.fType | MFT_RIGHTJUSTIFY;
	ItemInfo.dwTypeData = Help1->Caption.c_str();
	ItemInfo.cch = Help1->Caption.Length() + 1;
	SetMenuItemInfo(MainMenu->Handle, Help1->Command, false, &ItemInfo);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FormShow(TObject *Sender)
{
	// Kevin Modify 2015.07.10 : CSOT T3 TEG 1,2호기 차이때문에 IO 존재 유무 확인 코드 삽입
	if( HWEngine->IOExist["FL_TS_POWER"] == false ) mnuCalibration->Visible = false;
	else                                            mnuCalibration->Visible = true;

	CIM_STATE.EQPSTATE = eqsInit;

	HelpToRightPosition();

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	this->Left   =  iniF->ReadInteger (this->Name , "LEFT"   , 0	);
	this->Top    =  iniF->ReadInteger (this->Name , "TOP"    , 0	);
	this->Width  =  iniF->ReadInteger (this->Name , "WIDTH"  , 1920 );
	this->Height =  iniF->ReadInteger (this->Name , "HEIGHT" , 1050 );

	DoorOpenSpeed = iniF->ReadFloat ("Door Open" , "Speed"   , 30	);

	g_bYESFAB	  = iniF->ReadInteger("YES FAB", "Used", 0);

	s_StageNavi.GlassTegPos	 = new TList;
	s_StageNavi.RecipeTegPos = new TList;
	s_StageNavi.GlassTegPos->Clear();
	s_StageNavi.RecipeTegPos->Clear();

	frmRunData      = new TfrmRunData(this);
	InitMDIChildForm(frmRunData );

	// Log View 화면 생성
	FrmLogView = new TFrmLogView(this);
	InitMDIChildForm(FrmLogView);

	CloseFlag = false;
	MainForm->Enabled = true;

	frmAutoRun = new TfrmAutoRun(this);
	InitMDIChildForm(frmAutoRun);

	EtcData->LoadNavi();

	LogMng = new TLogMng;
	LogMng->SaveDay = StrToIntDef(EtcData->GetAttribute("DATASECTION|ETC","LOG Save Days","Value"),0);//   Value["LOG Save Days"]["Value"],0);
	LogMng->Analysis(Now());
	LogMng->DeleteLog();
	LogMng->LogCheck->Enabled = true;

	mnuView1->Click();
	mnuView2->Click();

	tmrFirstRun->Enabled = true;

	LanguageConvertor->ConvertAll = langEng;  // Kevin add : Language convertor 언어변환기 실행  - 여기에 사용원하는 Default를 설정하면 된다.

	this->BringToFront();

//	if( IsDebuggerPresent() == false )
	{
		tmrLogIn->Enabled = true;
	}

	// 180503 added by james
//	RunData->RunData["RUN"]["INIT"] = "NONE";
	//
	RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
	AutoTester->Simulation = HWCommon->TesterPass;
	AutoVision->Open();

	// JJangse 2018.05.25 : Version
	TDateTime FileTime;
	FileAge(Application->ExeName,FileTime,true);
	String sVersion = FormatDateTime("YYYY.MM.DD", FileTime);
	m_sTitle = "PROBE STATION - " + sVersion;
	MainForm->Caption = m_sTitle;
	LogEqp->AddLog(m_sTitle);
	//---------------------------------------

	if(JobDataList->GetState("ReportEQPStatusToCIM") != jbsRun ){
		JobDataList->Start("ReportEQPStatusToCIM");
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FormClose(TObject *Sender, TCloseAction &Action)
{
	m_bExit = true;

	delete LogMng;

	tmrView->Enabled = false;
	delete tmrView;

	JobDataList->AllStop();
	HWEngine->AllStop();

	if( FrmLogView       ) delete FrmLogView;
	LogEqp->AddLog("Log Display Disabled");

	if( EMSInterlock 	 ) delete EMSInterlock;

	if( frmAutoRun       ) frmAutoRun->Close();
	if( frmView1         ) frmView1->Close();
	if( frmView2         ) frmView2->Close();
	if( frmRunData       ) frmRunData->Close();
	if( FrmIOControl     ) FrmIOControl->Close();
	if( frmBLCalibration ) frmBLCalibration->Close();
//	if( frmAlarm         ) frmAlarm->Close();
	if( FrmAlarmCSOT     ) FrmAlarmCSOT->Close();
	if( FrmGlassDataChange ) delete FrmGlassDataChange;

	delete dmFTP2;	// JJangse 20180720 : FTP Used

	LogEqp->AddLog("form delete");

	LogEqp->AddLog("child form delete start");

	int ChildCount = MainForm->MDIChildCount;

	for (int i = 0; i < ChildCount; i++)
	{
		TForm *frm = MainForm->MDIChildren[i];
		delete frm;
		frm = NULL;
	}

	delete s_StageNavi.GlassTegPos;
	delete s_StageNavi.RecipeTegPos;

	LogEqp->AddLog("child form delete end");

	LogEqp->AddLog("Splash On");
	frmSplash = new TfrmSplash(NULL, splUnloadProgram);

	if (IsDebuggerPresent() == true)
	{
		frmSplash->Position = poDesigned;
	}
	if( HWEngine->OnOff["GN_EMG"] == ioOn )
	{
		frmSplash->ShowModal();
	}

	// Splash는 Modal이기때문에 끝날때 자동으로 Close가 되기때문에 따로 메모리 해제를 할 필요없음.
	// 대신에 Close 이벤트에 Action = caFree, frmSplash = NULL 처리를 꼭 해주기 바람.
}
//---------------------------------------------------------------------------

void TMainForm::GetProcMem()
{
	static int nCount = 0;

	try
	{
//		DWORD 	dwProcID = GetCurrentProcessId();
//		SIZE_T	dwMemory = GetProcessWorkingSetSize();
//
//		DWORDLONG dlMemAll = GetAvailablePhysicalMemory();
//
//		String sMemory = "";
//		sMemory = " ( PID = " + FormatFloat("0", dwProcID)
//				+ " , Mem = " + FormatFloat("0", dwMemory) + " MB "
//				+ " , All = " + FormatFloat("0", dlMemAll) + " MB)";
//
//		this->Caption = m_sTitle + sMemory;
//
//		if( 0 >= nCount-- )
//		{
//			nCount = 0;
//		}
	}
	catch(Exception & e){}
}
//---------------------------------------------------------------------------

#include <psapi.h>
#pragma link "Psapi.lib"
//#pragma comment(lib, "psapi.lib")
SIZE_T TMainForm::GetProcessWorkingSetSize()
{
	PROCESS_MEMORY_COUNTERS_EX pmc;
	try
	{
		if(!GetProcessMemoryInfo( GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *) &pmc, sizeof(pmc)))
		{
			return 0;
		}
	}
	catch(Exception &e)
	{
    	return -1;
    }

//	return pmc.WorkingSetSize / (1024*1024);
	return pmc.PrivateUsage / (1024*1024);
}
//---------------------------------------------------------------------------

DWORDLONG TMainForm::GetAvailablePhysicalMemory()
{
	MEMORYSTATUSEX mem;
	mem.dwLength = sizeof(MEMORYSTATUSEX);

	try
	{
		if (0==GlobalMemoryStatusEx(&mem))
		{
			return 0;
		}
	}
	catch(Exception &e)
	{
		return -1;
    }
	return mem.ullAvailPhys / (1024*1024);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ButtonEvent()
{
	_IOOnOff ret1;
	_IOOnOff ret2;

	if( RunData->RunData["RUN"]["INIT"] != "INIT" )
	{
		sbtnInit->Down = false;
	}
	else
	{
     	sbtnInit->Down = true;
	}

	ret1 = HWEngine->OnOff["ILLUMINATOR"];
	if( ret1 == ioOff )
	{
		btnIlluminator->Down = false;
	}
	else
	{
		btnIlluminator->Down = true;
	}

	ret1 = HWEngine->OnOff["LAMP_ON"];
	if( ret1 == ioOff )
	{
		btnLamp->Down = false;
	}
	else
	{
		btnLamp->Down = true;
	}

	ret1 = HWEngine->OnOff["EFU_POWER"];
	if( ret1 == ioOff )
	{
		btnFFU->Down = false;
	}
	else
	{
		btnFFU->Down = true;
	}

	ret1 = HWEngine->OnOff["MAINT_KEY_LOCK"];

	if( ret1 == ioOff )
	{
		sbtnModeChange->Down = false;
	}
	else
	{
		sbtnModeChange->Down = true;
	}

	ret1 = HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"];
	ret2 = HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"];
	if( ret1 == ioOff || ret2 == ioOff )
	{
		sbtnMuting->Down = false;
	}
	else
	{
		sbtnMuting->Down = true;
	}

//	ret1 = HWEngine->OnOff["IONIZER_POWER"];
//	if( ret1 == ioOff )
//	{
//		btnIonizer->Down = false;
//	}
//	else
//	{
//		btnIonizer->Down = true;
//	}
	
	if( HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn )
	{
		btnLock->Down= true;
		btnUnLock->Down= false;

		btnLock->Enabled   = true ;
		btnUnLock->Enabled = false;
	}
	else
	{
		btnLock->Down= false;
		btnUnLock->Down= true;

		btnLock->Enabled   = false ;
		btnUnLock->Enabled = true;
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::MaintMode_Button()         //Shinbh 20200716	:  Mainform	Maint Mode Button Limit
{
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if( HWEngine->OnOff["AUTO_MODE"] == ioOff
		 && HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
		{
			sbtnInit->Enabled = false;
		}
		else
		{
			sbtnInit->Enabled = true;
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::AutoMode_FunctionLock()
{
    if (RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		mnuPosition->Enabled 		= false;
		mnuSpeed->Enabled 			= false;
		mnuEtc->Enabled 			= false;
//		mnuTransferMode->Enable 	= false;
		mnuAlignData->Enabled       = false;
		mnuPinControl->Enabled      = false;
		mnuTipCleanning->Enabled    = false;
		mnuRepeatTest->Enabled      = false;
		mnuCycleTest->Enabled       = false;
		mnuManual->Enabled          = false;
		mnuCalibration->Enabled     = false;
		mnuEcsSimulation->Enabled   = false;
		// tmp
//		mnuDebugOption->Enabled     = false;
	}
	else
	{
		mnuPosition->Enabled 		= true;
		mnuSpeed->Enabled 			= true;
		mnuEtc->Enabled 			= true;
//		mnuTransferMode->Enable 	= true;
		mnuAlignData->Enabled       = true;
		mnuPinControl->Enabled      = true;
		mnuTipCleanning->Enabled    = true;
		mnuRepeatTest->Enabled      = true;
		mnuCycleTest->Enabled       = true;
		mnuManual->Enabled          = true;
		mnuCalibration->Enabled     = true;
		mnuEcsSimulation->Enabled   = true;
		mnuDebugOption->Enabled     = true;
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::btnManualOperationClick(TObject *Sender)
{
	LogUI->AddLog("Click Manual Control button");

    // james 2018.07.16 : When Initialize running, do not execute ppid popup
	if (JobDataList->GetState("Initialize") == jbsRun)
	{
		//MessageDlg("Initialize is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	//

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// JJangse 2018.06.11 : SemiAuto Interlock
	if( RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		MessageDlg("SEMI Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	//---------------------------------------------


	if (frmManualMain == NULL)
	{
		frmManualMain = new TfrmManualMain(this);
		InitMDIChildForm(frmManualMain);
	}
	frmManualMain->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuTimeDataClick(TObject *Sender)
{
	if( NULL == frmTimeData )
	{
		frmTimeData = new TfrmTimeData(this);
		InitMDIChildForm(frmTimeData);
	}
	frmTimeData->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuSpeedClick(TObject *Sender)
{
	if( NULL == frmSpeedData )
	{
		frmSpeedData	= new TfrmSpeedData(this);
		InitMDIChildForm(frmSpeedData);
	}
    frmSpeedData->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuEqpStatusClick(TObject *Sender)
{
	LogUI->AddLog("Click Status");

	if ( mnuEqpStatus->Checked )
    {
        frmRunData->Left = 0;
		frmRunData->Top  = 0;
    }
    else
	{
        frmRunData->Left = -10000;
        frmRunData->Top  = -10000;
	}
}
//---------------------------------------------------------------------------

void TMainForm::InitMDIChildForm(TForm *frm)
{
    frm->FormStyle   = fsMDIChild;
	frm->BorderStyle = bsDialog;
//	frm->BorderIcons = TBorderIcons() << biSystemMenu;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuEtcClick(TObject *Sender)
{
	LogUI->AddLog("Click Etc Parameter Configuration");

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		LogUI->AddLog("ETC Open Cancel ( Run Mode = AUTO )");
		return;
	}

	if( RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		MessageDlg("Semi Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		LogUI->AddLog("ETC Open Cancel ( Run Mode = SEMI-AUTO )");
		return;
	}

	if( frmEtcData == NULL )
	{
	    frmEtcData	= new TfrmEtcData(this);
		InitMDIChildForm(frmEtcData);
	}
	frmEtcData->Show();
	frmEtcData->BringToFront();
	frmEtcData->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuPositionClick(TObject *Sender)
{
	LogUI->AddLog("Click Position Parameter Configuration");

			//jeonjaehoon 20210927 : tmp
//	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
//	{
//		if(HWEngine->OnOff["AUTO_MODE"] == ioOff
//		&& HWEngine->OnOff["GRIP_SW"] 	== ioOff
//		&& HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
//		{
//			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
//			return;
//		}
//	}

	if (frmPosData == NULL)
	{
		frmPosData = new TfrmPosData(this);
		InitMDIChildForm(frmPosData);
	}
	frmPosData->Show();
	frmPosData->BringToFront();
	frmPosData->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuVisionClick(TObject *Sender)
{
	LogUI->AddLog("Click Vision Control");

	if( frmVisionControl == NULL )
	{
		frmVisionControl = new TfrmVisionControl(this);
		InitMDIChildForm(frmVisionControl);
	}
	frmVisionControl->Show();
	frmVisionControl->BringToFront();
	frmVisionControl->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuTesterClick(TObject *Sender)
{
	LogUI->AddLog("Click Tester communication test");

	if( frmTesterControl == NULL )
	{
	    frmTesterControl = new TfrmTesterControl(this);
		InitMDIChildForm(frmTesterControl);
	}
	frmTesterControl->Show();
	frmTesterControl->BringToFront();
	frmTesterControl->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuPinControlClick(TObject *Sender)
{
	LogUI->AddLog("Click Pin Detect");

	if (FrmDCMotor == NULL)
	{
		FrmDCMotor = new  TFrmDCMotor(this);
		InitMDIChildForm(FrmDCMotor);

	}
	FrmDCMotor->Show();
	FrmDCMotor->BringToFront();
	FrmDCMotor->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::UI_EVENT(TMessage &msg)
{
	String imgPath = ExtractFilePath(Application->ExeName) + "Image\\";
	switch(msg.WParam)
    {
        case SM_IONIZER_ON:
			btnIonizer->Down = true;
			break;

		case SM_IONIZER_OFF:
			btnIonizer->Down = false;
			break;

		case SM_ILLUMINATOR_ON:
			btnIlluminator->Down = true;
			break;

		case SM_ILLUMINATOR_OFF:
			btnIlluminator->Down = false;
			break;

		case SM_LAMP_ON:
			btnLamp->Down = true;
			break;

		case SM_LAMP_OFF:
			btnLamp->Down = false;
			break;

		case SM_INIT_START:
			if (frmInitialize == NULL)
			{
				frmInitialize = new TfrmInitialize(Application);
				frmInitialize->Show();
			}
			break;

		case SM_INIT_STOP:
			if (frmInitialize != NULL)
			{
				frmInitialize->Close();
			}
			break;

		case SM_FFU_ON:
			btnFFU->Down    = true;
			break;

		case SM_FFU_OFF:
			btnFFU->Down    = false;
			break;

		case SM_DOOR_ON :
//			btnLock->Enabled   = true ;
//			btnUnLock->Enabled = false;
			break;

		case SM_DOOR_OFF :
//			btnLock->Enabled   = false;
//			btnUnLock->Enabled = true;
			break;
	}
}
//--------------------------------------------------------------------------

void __fastcall TMainForm::btnIonizerClick(TObject *Sender)
{
	LogUI->AddLog("Click Ionizer button");

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if (((TSpeedButton *)Sender)->Down == true)
	{
		JobDataList->Start("IonizerOn");
	}
	else
	{
		JobDataList->Start("IonizerOff");
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::btnLampClick(TObject *Sender)
{
	LogUI->AddLog("Click Lamp button");

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( ((TSpeedButton *)Sender)->Down == true )
    {
        JobDataList->Start("MachineLampOn");
    }
    else
    {
        JobDataList->Start("MachineLampOff");
    }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::btnIlluminatorClick(TObject *Sender)
{
	LogUI->AddLog("Click illuminator button");

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

    if (((TSpeedButton *)Sender)->Down == true)
    {
		JobDataList->Start("IlluminatorOn");
	}
	else
	{
		JobDataList->Start("IlluminatorOff");
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ALARM_EVENT(TMessage &msg)
{
	// Kevin Modify : Alarm form style ( MDI Child form -> Stay On Top )
//	if( frmAlarm )
//	{
//		frmAlarm->BringToFront();
//		frmAlarm->FormStyle = fsStayOnTop;
//		frmAlarm->Show();
//		frmAlarm->Alarm();
//	}
//	else
//	{
//		frmAlarm = new TfrmAlarm(Application);
//		frmAlarm->FormStyle = fsStayOnTop;
//		frmAlarm->Show();
//	}

	if( FrmAlarmCSOT )
	{
		FrmAlarmCSOT->BringToFront();
		FrmAlarmCSOT->FormStyle = fsStayOnTop;
		FrmAlarmCSOT->Show();
		FrmAlarmCSOT->Alarm();
	}
	else
	{
		FrmAlarmCSOT = new TFrmAlarmCSOT(Application);
		FrmAlarmCSOT->FormStyle = fsStayOnTop;
		FrmAlarmCSOT->Show();
		FrmAlarmCSOT->Alarm();
	}
}
// ---------------------------------------------------------------------------

void __fastcall TMainForm::WARNING_EVENT(TMessage &msg)
{
	if( NULL == frmWarning )
	{
		frmWarning = new TfrmWarning(Application);
	}
	frmWarning->Show();
}
// ---------------------------------------------------------------------------

void __fastcall TMainForm::tmrLogInTimer(TObject *Sender)
{
	tmrLogIn->Enabled = false;

	CloseFlag = false;

	if( NULL == frmLogIn )
	{
		frmLogIn = new TfrmLogIn(Application);
	}
	frmLogIn->ShowModal();

	String Type = frmLogIn->Type;

	if 		(Type == "0") {}	//return ;	}
	else if (Type == "1") {}
	else
	{
		CloseFlag = true;
		Close();
		//return;
	}

	if( NULL != frmLogIn )
	{
		delete frmLogIn;
		frmLogIn = NULL;
	}

	return;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::OnPermisiton(TMessage &msg)
{
    switch(StrToIntDef(UserData.Level,2))
	{
		case 0:
			Window1             ->Visible = false;
			mnuFunction         ->Visible = true;
			Job1                ->Visible = true;
			Config1             ->Visible = true;
			PPID1               ->Visible = true;
//			btnIonizer          ->Visible = true;
			btnFFU              ->Visible = true;
			btnPPID             ->Visible = true;
			btnManualOperation  ->Visible = true;
			mnuLanguageConvertor->Visible = false; // Kevin add : Language convertor - List Editor
			mnuRepeatTest       ->Visible = true;
			mnuCycleTest		->Visible = false;
			mnuEcsSimulation	->Visible = true;
			mnuDebugOption      ->Visible = true;
		break;

		case 1:
			Window1             ->Visible = false;
			mnuFunction         ->Visible = true;
			Job1                ->Visible = false;
			Config1             ->Visible = true;
			PPID1               ->Visible = true;
//			btnIonizer          ->Visible = true;
			btnFFU              ->Visible = true;
			btnPPID             ->Visible = true;
			btnManualOperation  ->Visible = true;
			mnuLanguageConvertor->Visible = false; // Kevin add : Language convertor - List Editor
			mnuRepeatTest       ->Visible = false;
			mnuCycleTest		->Visible = false;
			mnuEcsSimulation	->Visible = false;
			mnuDebugOption      ->Visible = false;
		break;

		case 2:
			Window1             ->Visible = false;
			mnuFunction         ->Visible = false;
			Job1                ->Visible = false;
			Config1             ->Visible = false;
			PPID1               ->Visible = false;
//			btnIonizer          ->Visible = true;
            btnFFU              ->Visible = true;
            btnPPID             ->Visible = true;
			btnManualOperation  ->Visible = true;
			mnuLanguageConvertor->Visible = false; // Kevin add : Language convertor - List Editor
			mnuRepeatTest       ->Visible = false;
			mnuCycleTest		->Visible = false;
			mnuEcsSimulation	->Visible = false;
			mnuDebugOption      ->Visible = false;
        break;

		case 3:
            Window1             ->Visible = false;
            mnuFunction         ->Visible = false;
			Job1                ->Visible = false;
			Config1             ->Visible = false;
			PPID1               ->Visible = false;
//			btnIonizer          ->Visible = false;
			btnFFU              ->Visible = false;
			btnPPID             ->Visible = false;
//			btnManualOperation  ->Visible = false;
			mnuLanguageConvertor->Visible = false; // Kevin add : Language convertor - List Editor
			mnuRepeatTest       ->Visible = false;
			mnuCycleTest		->Visible = false;
			mnuEcsSimulation	->Visible = false;
			mnuDebugOption      ->Visible = false;
		break;

		default :
            Window1             ->Visible = false;
            mnuFunction         ->Visible = false;
            Job1                ->Visible = false;
            Config1             ->Visible = false;
			PPID1               ->Visible = false;
//			btnIonizer          ->Visible = false;
            btnFFU              ->Visible = false;
            btnPPID             ->Visible = false;
//			btnManualOperation  ->Visible = false;
			mnuLanguageConvertor->Visible = false; // Kevin add : Language convertor - List Editor
			mnuRepeatTest       ->Visible = false;
			mnuCycleTest		->Visible = false;
			mnuEcsSimulation	->Visible = false;
			mnuDebugOption      ->Visible = false;
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuUserClick(TObject *Sender)
{
	LogUI->AddLog("Click User management");

	if( frmUserManager == NULL )
	{
		frmUserManager = new TfrmUserManager(Application);
	}
	frmUserManager->Show();
	frmUserManager->BringToFront();
	frmUserManager->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::tmrViewTimer(TObject *Sender)
{
	tmrView->Enabled = false;

	if (MainForm->Enabled == false)
	{
		MainForm->Enabled = true;
	}

	AutoRun->MachineStatusSend();
	JobEndCheck->Execute();

	if (AutoTester->MeasureTime->Enabled )
	{
//		if (pnlMeasureBase->Visible == false) pnlMeasureBase->Visible = true;
		pnlMeaTime->Caption = FormatDateTime("hh:nn:ss.zzz", AutoTester->MeasureTime->GetElapsedTime());
	}
	else
	{
//		if (pnlMeasureBase->Visible == true) pnlMeasureBase->Visible = false;
    }

//	if( HWEngine->OnOff["AUTO_MODE"] == ioOn )
//	{
//		PnlModeSwitch->Caption = "Operation ";
//	}
//	else
//	{
//		PnlModeSwitch->Caption = "Maintenance ";
//	}

	MouseCheck(miSeq);

	ButtonEvent();

	MaintMode_Button();

	AutoMode_FunctionLock();

	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuAlignDataClick(TObject *Sender)
{
	LogUI->AddLog("Click Align control");

	if (frmAlignControl == NULL)
	{
		frmAlignControl = new TfrmAlignControl( this);
		InitMDIChildForm (frmAlignControl);
	}
	frmAlignControl->Show();
	frmAlignControl->BringToFront();
	frmAlignControl->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuCycleTestClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LogUI->AddLog("Click Cycle test");

	if( frmCycleTest == NULL )
	{
		frmCycleTest = new TfrmCycleTest(this);
		InitMDIChildForm(frmCycleTest);
	}
	frmCycleTest->Show();
	frmCycleTest->BringToFront();
	frmCycleTest->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::btnFFUClick(TObject *Sender)
{
	LogUI->AddLog("Click FFU button.");

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if (((TSpeedButton *)Sender)->Down == true)
	{
		JobDataList->Start("FFUOn");
	}
	else
	{
		JobDataList->Start("FFUOff");
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuManualClick(TObject *Sender)
{
	// james 2018.07.16 : When Initialize running, do not execute ppid popup
	if (JobDataList->GetState("Initialize") == jbsRun)
	{
		//MessageDlg("Initialize is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	//

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LogUI->AddLog("Click Manual");

	if( frmManualMain == NULL )
	{
		frmManualMain = new TfrmManualMain(this);
		InitMDIChildForm(frmManualMain);
	}
	frmManualMain->Show();
	frmManualMain->BringToFront();
	frmManualMain->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuView1Click(TObject *Sender)
{
	LogUI->AddLog("Click View1.");

	if( frmView1 == NULL )
	{
		frmView1 = new TfrmView(this);
		frmView1->Name = "frmView1";
		InitMDIChildForm(frmView1);
	}
	frmView1->Show();
	frmView1->BringToFront();
	frmView1->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuView2Click(TObject *Sender)
{
	LogUI->AddLog("Click View2.");

	if (frmView2 == NULL )
	{
		frmView2 = new TfrmView(this);
		frmView2->Name = "frmView2";
		InitMDIChildForm(frmView2);
	}
	frmView2->Show();
	frmView2->BringToFront();
	frmView2->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuPPIDClick(TObject *Sender)
{
	LogUI->AddLog("Click PPID");

	// james 2018.07.16 : When Initialize running, do not execute ppid popup
	if (JobDataList->GetState("Initialize") == jbsRun)
	{
		//MessageDlg("Initialize is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	//

	// Kevin modify 2016.02.02 : not allow to open ppid on autorun mode
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		LogUI->AddLog("PPID Open Cancel ( Run Mode = AUTO )");
		return;
	}

	if (frmPPID4HeadV2 ==  NULL)
	{
		frmPPID4HeadV2 = new TfrmPPID4HeadV2(this);
		InitMDIChildForm(frmPPID4HeadV2);
	}
	frmPPID4HeadV2->Show();
	frmPPID4HeadV2->BringToFront();
	frmPPID4HeadV2->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::tmrFirstRunTimer(TObject *Sender)
{
	LogEqp->AddLog("FirstRunTimer start.");

	JobDataList->Start("MachineLampOn");
	JobDataList->Start("FFUOn");
	JobDataList->Start("DoorLockFreeOff");
//	JobDataList->Start("EMGCheck");

	// Kevin Add 2015.01.14 : Sensor check add

	JobDataList->Start("ChkCDA");
	JobDataList->Start("ChkVAC");
	JobDataList->Start("ChkVIS");
	JobDataList->Start("ChkISOLATOR");

	// JJangse tmp
	// 180316 fixed by james
//	if( false == g_bYESFAB )
//	{
		JobDataList->Start("PIO_Watch");
//		JobDataList->Start("ReportSVData");
//	}
	if(JobDataList->GetState("ReportEQPStatusToCIM") != jbsRun ){
		JobDataList->Start("ReportEQPStatusToCIM");
	}

	// Kevin Add 2015.07.09 : FFU check add
//	JobDataList->Start("ChkFFU");

	JobDataList->Start("NaviCalculation");
	// Kevin 2016.01.26 : Modify (프로그램 느려짐 현상 때문에 수정)
	JobDataList->Start("NaviCalculationDev");

	// Kevin 2017.01.16 : Energy Data Management
	//jeonjaehoon 20200212 : tmp 평탄도 준비
//	JobDataList->Start("ManageEnergyData");

	JobDataList->Start("TowerLampEvent");
	JobDataList->Start("COMPORT_COMMUNI");

	JobDataList->Start("X_Ray_Ionizer_Interlock");

//	if( AlarmList->AlarmExist() == true ) CIM_STATE.EQPSTATE = eqsBM;
//	else								  CIM_STATE.EQPSTATE = eqsPM;

	CIM_STATE.e_Machine_Mode = mmNormal;


	if( false == g_nMcChangeMode )
	{
		//
	}
	else
	{
		// 180410 fixed by james
		{
			String Path = ExtractFilePath(Application->ExeName);
			Path += "\\Data\\CIM_STATE.dat";
			String sMode = "";

			TStringList * tMcMode = new TStringList;
			tMcMode->StrictDelimiter = true;
			tMcMode->Delimiter = '=';
			tMcMode->Clear();

			if( true == FileExists(Path))
			{
				tMcMode->LoadFromFile(Path);

				sMode = tMcMode->Strings[0];
				sMode = sMode.SubString(sMode.Pos("=")+1, 1);
				//sMode = tMcMode->GetText();
				CIM_STATE.e_Machine_Mode_CIM = StrToInt( sMode );
			}
			else
			{
				CIM_STATE.e_Machine_Mode_CIM =  mmNormal;
				tMcMode->Add("Machine_Mode=" + IntToStr(mmNormal));
				//tMcMode->Text = IntToStr(mmNormal);
				tMcMode->SaveToFile(Path);
			}

			if( NULL != tMcMode )
			{
				tMcMode->Clear();
				delete tMcMode;
				tMcMode = NULL;
			}
		}
		//
	}

	RunData->RunData["RUN"]["MODE"]    = "NONE";
	RunData->RunData["RUN"]["EXECUTE"] = "NONE";

	if( HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn )
	{
		btnLock->Down= true;
		btnUnLock->Down= false;
	}
	else
	{
		btnLock->Down= false;
		btnUnLock->Down= true;
	}

	LogEqp->AddLog("FirstRunTimer end.");
	tmrFirstRun->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuScrapClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LogUI->AddLog("Click Scrap");

	if( frmScrap == NULL )
	{
	    frmScrap = new TfrmScrap(this);
		InitMDIChildForm(frmScrap);
	}
	frmScrap->Show();
	frmScrap->BringToFront();
	frmScrap->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuTipCleanningClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		MessageDlg("Semi - Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LogUI->AddLog("Click Tip cleanning");

	if( frmTipCleaning2 == NULL )
	{
	    frmTipCleaning2 = new TfrmTipCleaning2(this);
		InitMDIChildForm(frmTipCleaning2);
	}
	frmTipCleaning2->Show();
	frmTipCleaning2->BringToFront();
	frmTipCleaning2->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::btnPPIDClick(TObject *Sender)
{
	LogUI->AddLog("Click PPID button");

	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
//			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
//			return;
		}
	}

//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
//	{
//		if(HWEngine->OnOff["AUTO_MODE"] == ioOff
//		&& HWEngine->OnOff["GRIP_SW"] 	== ioOff
//		&& HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
//		{
//			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
//			return;
//
//		}
//	}

	// james 2018.07.16 : When Initialize running, do not execute ppid popup
//	if (JobDataList->GetState("Initialize") == jbsRun)
//	{
		//MessageDlg("Initialize is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
	//

	// Kevin modify 2016.02.02 : not allow to open ppid on autorun mode
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
//		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		LogUI->AddLog("PPID Open Cancel ( Run Mode = AUTO )");
//		return;
    }

	if (frmPPID4HeadV2 ==  NULL)
	{
		frmPPID4HeadV2 = new TfrmPPID4HeadV2(this);
		InitMDIChildForm(frmPPID4HeadV2);
	}
	frmPPID4HeadV2->Show();
	frmPPID4HeadV2->BringToFront();
	frmPPID4HeadV2->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuAlarmListClick(TObject *Sender)
{
	LogUI->AddLog("Click Alarm list");

	if( frmAlarmList == NULL )
	{
	    frmAlarmList = new  TfrmAlarmList(this);
		InitMDIChildForm(frmAlarmList);
	}

	frmAlarmList->Show();
	frmAlarmList->BringToFront();
	frmAlarmList->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuIOListClick(TObject *Sender)
{
	LogUI->AddLog("Click IO List");

	if( FrmIOControl == NULL )
	{
	    FrmIOControl = new TFrmIOControl(this);
		InitMDIChildForm(FrmIOControl);
	}
    FrmIOControl->FormStyle << fsNormal;
	FrmIOControl->Show();
	FrmIOControl->BringToFront();
	FrmIOControl->WindowState = wsNormal;

	FrmIOControl->AutoScroll = true;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FormCloseQuery(TObject *Sender, bool &CanClose)
{
	if (CloseFlag == true) return;
	if( HWEngine->OnOff["GN_EMG"] == ioOn )
	{
		if (MessageDlg("Are sure to exit?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) != mrYes)
		{
			CanClose = false;
			return;
		}

		String tmpStr = "User ID : " + UserData.Name;
		LogEqp->AddLog(tmpStr);
		LogEqp->AddLog("User Decide to exit program.");
	}
	else
	{
		LogEqp->AddLog("EMO to exit program.");
    }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuLogViewClick(TObject *Sender)
{
	LogUI->AddLog("Click Log View");

	if( FrmLogView == NULL )
	{
		FrmLogView = new TFrmLogView(this);
		InitMDIChildForm(FrmLogView);
	}

	FrmLogView->Show();
	FrmLogView->InitPosition();
	FrmLogView->BringToFront();
	FrmLogView->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuCalibrationClick(TObject *Sender)
{
	LogUI->AddLog("Click Calibration");

	if( frmBLCalibration == NULL )
	{
		frmBLCalibration = new TfrmBLCalibration(this);
		InitMDIChildForm(frmBLCalibration);
	}
	frmBLCalibration->BringToFront();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuEcsSimulationClick(TObject *Sender)
{
	LogUI->AddLog("Click ECS Simulation.");

	if( frmECSSimul == NULL )
	{
		frmECSSimul = new TfrmECSSimul(Application);
	}
	frmECSSimul->Show() ;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::btnUnLockClick(TObject *Sender)
{
	LogUI->AddLog("Click Door lock free button");

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( HWEngine->OnOff["AUTO_MODE"] == ioOn )
	{
	   MessageDlg("Please check . maintenance switch", mtWarning, TMsgDlgButtons() << mbOK, 0);
	   return;
	}

	JobDataList->Start("DoorLockFreeOn");
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::OnVCRKeyIn(TMessage &msg)
{
	if( FrmVCRKeyIn == NULL )
	{
		FrmVCRKeyIn = new TFrmVCRKeyIn(this);
	}
//	FrmVCRKeyIn->lbledtVCRKeyIn->Text = DMCIMComm->GlassData["GLASSID1"];
	FrmVCRKeyIn->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::OnVCRReadingFail(TMessage &msg)
{
	if( FrmVCRReadingFail == NULL )
	{
		FrmVCRReadingFail = new TFrmVCRReadingFail(this);
	}
	FrmVCRReadingFail->lbledtVCRKeyIn->Text = DMCIMComm->GlassData["GLASSID"];
	FrmVCRReadingFail->FormStyle = fsStayOnTop;
    FrmVCRReadingFail->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::OnVCRMismatch(TMessage &msg)
{
	if( FrmVCRMismatch == NULL )
	{
		FrmVCRMismatch = new TFrmVCRMismatch(this);
	}
	FrmVCRMismatch->FormStyle = fsStayOnTop;
	FrmVCRMismatch->Show();
}
//---------------------------------------------------------------------------

// Kevin 2016.06.07 : Modify Contact Image FTP Upload
// Kevin 2016.06.21 : Modify Contact Image FTP Upload -> Move to CIM
void __fastcall TMainForm::OnFtpUpload(TMessage &msg)
{
	int Index = msg.LParam;

//	String sProdID  = DMCIMComm->GlassData["PRODUCTID_A"];
	String sGlassID = RunData->RunData["GLASS"]["GLASSID"];

	String  sPath;
	switch( Index )
	{
		case 0 : sPath = "FL\\" + RunData->RunData["MEAFL"]["GROUP"] + "-" + RunData->RunData["MEAFL"]["SUBSITE"];	break;
		case 1 : sPath = "FR\\" + RunData->RunData["MEAFR"]["GROUP"] + "-" + RunData->RunData["MEAFR"]["SUBSITE"];	break;
		case 2 : sPath = "RL\\" + RunData->RunData["MEARL"]["GROUP"] + "-" + RunData->RunData["MEARL"]["SUBSITE"];	break;
		case 3 : sPath = "RR\\" + RunData->RunData["MEARR"]["GROUP"] + "-" + RunData->RunData["MEARR"]["SUBSITE"];	break;
	}
	String sDayFolder = FormatDateTime("YYYY", Now()) + "\\" + FormatDateTime("MM", Now()) + "\\" + FormatDateTime("DD", Now());
	String SrcFile = "D:\\" + sDayFolder + "\\" + sGlassID + "\\" + sPath + ".jpg";
					// V -> D

	String sDay 	= FormatDateTime("YYYYMM", Now());// + "/" + FormatDateTime("DD", Now()); //Shinbh 20231103 : [Modify] 임승권 부장님 요청
	String DstPath  = "/IMAGE/" + sGlassID + "/";//DMCIMComm->GlassData["OPERID"] + "/" + sJobID1 + "/" +sJobID2 + "/IMAGE/" + sGlassID + "/";

//	dmFTP2->FileUpload(SrcFile,DstPath, Index);

//	String sMsg = AutoMeasure->SourcePath[Index] + "," + sProdID + "," + sGlassID;
//	DMCIMComm->FireEvent("IMAGE_UPLOAD",sMsg,AutoMeasure->TargetPath[Index]);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuLogInClick(TObject *Sender)
{
	tmrLogIn->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuRepeatTestClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LogUI->AddLog("Click Repeat test");

	if( FrmRepeatTest == NULL )
	{
	    FrmRepeatTest = new TFrmRepeatTest(this);
		InitMDIChildForm(FrmRepeatTest);
	}
	FrmRepeatTest->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuMonitor1Click(TObject *Sender)
{
	LogUI->AddLog("Click Job monitor");

	if( FrmJobMonitor == NULL )
	{
	    FrmJobMonitor = new TFrmJobMonitor(this);
		InitMDIChildForm(FrmJobMonitor);
	}
	FrmJobMonitor->Show();
	FrmJobMonitor->WindowState = wsNormal;
	FrmJobMonitor->BringToFront();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::rgrpSelectLanguageClick(TObject *Sender)
{
	LogUI->AddLog("Click Language Selection.");

	switch( rgrpSelectLanguage->ItemIndex )
	{
		case 0 : LanguageConvertor->ConvertAll = langEng; break;
		case 1 : LanguageConvertor->ConvertAll = langKor; break;
		case 2 : LanguageConvertor->ConvertAll = langChn; break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuLanguageConvertorClick(TObject *Sender)
{
	LogUI->AddLog("Click Language Convertor");

	if( frmLanguageConvertor == NULL )
	{
	    frmLanguageConvertor = new TfrmLanguageConvertor(this);
		InitMDIChildForm(frmLanguageConvertor);
	}

	frmLanguageConvertor->Show();
	frmLanguageConvertor->WindowState = wsNormal;
	frmLanguageConvertor->BringToFront();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Lostglassdatarequest1Click(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( frmLostGlass == NULL )
	{
	    frmLostGlass = new TfrmLostGlass(this);
		InitMDIChildForm (frmLostGlass);
	}

	frmLostGlass->Show();
	frmLostGlass->WindowState = wsNormal;
	frmLostGlass->BringToFront();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::btnLockClick(TObject *Sender)
{
	LogUI->AddLog("Click Door lock free button");
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( HWEngine->OnOff["INSIDE_KEY_SWITCH"] == ioOff )
	{
		MessageDlg("Please Check the Inside Key.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
    }

	JobDataList->Start("DoorLockFreeOff");
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuDebugOptionClick(TObject *Sender)
{
	LogUI->AddLog("Click Debug Option");

	if( FrmStartOption == NULL )
	{
		FrmStartOption = new TFrmStartOption(this);
		InitMDIChildForm(FrmStartOption);
	}
	FrmStartOption->Show();
	FrmStartOption->WindowState = wsNormal;
	FrmStartOption->BringToFront();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuTransferModeClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LogUI->AddLog("Click Transfer Mode");

	mnuTransferMode->Checked = !mnuTransferMode->Checked;

	if( mnuTransferMode->Checked )
	{
		CIM_STATE.e_Machine_Mode = mmTrans;
		LogUI->AddLog("Machine Mode Set : Transfer Mode");
	}
	else
	{
		CIM_STATE.e_Machine_Mode = mmNormal;
		LogUI->AddLog("Machine Mode Set : Normal Mode");
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuSystemLockClick(TObject *Sender)
{
	LogUI->AddLog("Click System Lock");

	if( frmPM_KR == NULL )
	{
		UserData.Name = "";
		UserData.Level= "";
		//DMCIMComm->FireEvent("USER_LOGIN","X","");

		frmPM_KR = new TfrmPM_KR(MainForm);
		frmPM_KR->Show();
	}
}
//---------------------------------------------------------------------------

bool TMainForm::CheckTimeOut()
{
	double timeData;
	TDateTime tmp = Now() - tmTimeStamp;
	double dd = MilliSecondOfTheDay(tmp);
	if( dd > tmTimeOut )
	{
		return true;
	}
	return false;
}
//---------------------------------------------------------------------------

void TMainForm::SetTimeOut(double TimeOutValue)
{
	tmTimeStamp = Now();
	tmTimeOut   = TimeOutValue;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::MouseCheck(int &Seq)
{
	static int OldPosX, OldPosY;
	TPoint cursorPos;

	switch(Seq)
	{
		case 0:
			GetCursorPos(&cursorPos);
			OldPosX = cursorPos.x;
			OldPosY = cursorPos.y;
			SetTimeOut( StrToIntDef(EtcData->GetAttribute("DATASECTION|ETC","System Auto Logout","Value"),0) * 1000 );
			Seq++;
		break;

		case 1:
			GetCursorPos(&cursorPos);
			if( OldPosX != cursorPos.x )
			{
				Seq = 0;
				break;
			}
			if( OldPosY != cursorPos.y )
			{
				Seq = 0;
				break;
			}
			if( CheckTimeOut() == false ) break;

			SetTimeOut(100);
			if( frmPM_KR == NULL )
			{
				UserData.Name = "";
				UserData.Level= "";
				//DMCIMComm->FireEvent("USER_LOGIN","X","");

				frmPM_KR = new TfrmPM_KR(MainForm);
				frmPM_KR->Show();
			}
			Seq = 0;
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuGlassDataChangeClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( FrmGlassDataChange == NULL )
	{
		FrmGlassDataChange = new TFrmGlassDataChange(this);
		InitMDIChildForm (FrmGlassDataChange);
	}

	FrmGlassDataChange->Show();
	FrmGlassDataChange->WindowState = wsNormal;
	FrmGlassDataChange->BringToFront();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuAlarmClick(TObject *Sender)
{
	if( FrmAlarmCSOT )
	{
		FrmAlarmCSOT->BringToFront();
		FrmAlarmCSOT->FormStyle = fsStayOnTop;
		FrmAlarmCSOT->Show();
	}
	else
	{
		FrmAlarmCSOT = new TFrmAlarmCSOT(Application);
		FrmAlarmCSOT->FormStyle = fsStayOnTop;
		FrmAlarmCSOT->Show();
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::sbtnInitClick(TObject *Sender)
{
	LogUI->AddLog("Click Initialize button");

	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if (frmInitialize == NULL)
	{
		frmInitialize = new TfrmInitialize(Application);
	}
	frmInitialize->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::sbtnSystemLockClick(TObject *Sender)
{
	LogUI->AddLog("Click System Lock");

	if( FrmPMCodeSelect == NULL )
	{
//		UserData.Name = "";
//		UserData.Level= "";
		//DMCIMComm->FireEvent("USER_LOGIN","X","");

		FrmPMCodeSelect = new TFrmPMCodeSelect(MainForm);
		FrmPMCodeSelect->Show();
	}
	else
	{
        FrmPMCodeSelect->Show();
    }


//	if( frmPM_KR == NULL )
//	{
//		UserData.Name = "";
//		UserData.Level= "";
//		//DMCIMComm->FireEvent("USER_LOGIN","X","");
//
//		frmPM_KR = new TfrmPM_KR(MainForm);
//		frmPM_KR->Show();
//	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuPMClick(TObject *Sender)
{
	RunData->RunData["RUN"]["MODE"]    = "NONE";
	RunData->RunData["RUN"]["EXECUTE"] = "PAUSE";
	RunData->RunData["RUN"]["CONTINUE_MEA"]  = "FALSE";

	RunMode = Mode_None;

	JobDataList->Stop("AutoRunSeq");
	JobDataList->StopLevel(jbl10);
	JobDataList->StopLevel(jbl9);

	LogEqp->AddLog("[CLICK] Autorun Pause");

	JobDataList->Start("FL_HCMEASTOP");
	JobDataList->Start("FR_HCMEASTOP");
	JobDataList->Start("RL_HCMEASTOP");
	JobDataList->Start("RR_HCMEASTOP");
	//JobDataList->Start("BL_STOP_DEFAULT");

	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");


	HWEngine->AllStop();

	CIM_STATE.EQPSTATE = eqsPM;
	AutoRun->MachineStatusSend();

	DMCIMComm->FireEvent("AUTO_MODE_CHANGE_EVENT","1","");  // 1 : Manual Mode

	if( frmPM_KR == NULL )
	{
		UserData.Name = "";
		UserData.Level= "";
		//DMCIMComm->FireEvent("USER_LOGIN","X","");

		frmPM_KR = new TfrmPM_KR(NULL);
		frmPM_KR->Show();
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::HelpAboutItemClick(TObject *Sender)
{
	if( AboutBox == NULL )
	{
		AboutBox = new TAboutBox(NULL);
	}
	AboutBox->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FTPTEST1Click(TObject *Sender)
{
	if( frmFTPTest == NULL ) frmFTPTest = new TfrmFTPTest(NULL);
	frmFTPTest->Show();
}
//---------------------------------------------------------------------------
// JJangse 2018.05.25 : PM Position Move Function
void __fastcall TMainForm::sbtnPMMoveClick(TObject *Sender)
{
	String code = "";
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// JJangse 2018.06.11 : SemiAuto Interlock
	if( RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		MessageDlg("SEMI Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	//---------------------------------------------

	if( AutoStage->CheckRobotArmIn(code) == true )
	{
		MessageDlg(" Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLiftDown(code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(code) == false ||
		AutoStage->CheckGuidePull(code) == false || AutoStage->CheckAlignPull(code) == false )
	{
		MessageDlg(" Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move to PM position?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	float FLX = StrToFloat(PosData->Value["PM_POS"]["Front"]["Left"]);
	float FRX = StrToFloat(PosData->Value["PM_POS"]["Front"]["Right"]);
	float FY  = StrToFloat(PosData->Value["PM_POS"]["Front"]["Gantry"]);

	float RLX = StrToFloat(PosData->Value["PM_POS"]["Rear"]["Left"]);
	float RRX = StrToFloat(PosData->Value["PM_POS"]["Rear"]["Right"]);
	float RY  = StrToFloat(PosData->Value["PM_POS"]["Rear"]["Gantry"]);

	LogEqp->AddLog("[sbtnPMMoveClick] FLX : " + FloatToStr(FLX) + ", FRX : " + FloatToStr(FRX) + ", FrontY : " + FloatToStr(FY) );
	LogEqp->AddLog("[sbtnPMMoveClick] RLX : " + FloatToStr(RLX) + ", RRX : " + FloatToStr(RRX) + ", RearY  : " + FloatToStr(RY) );

	JobDataList->Variable["MoveLinearAll"]["FL"] = FLX;
	JobDataList->Variable["MoveLinearAll"]["FR"] = FRX;
	JobDataList->Variable["MoveLinearAll"]["FG"] = FY;
	JobDataList->Variable["MoveLinearAll"]["RL"] = RLX;
	JobDataList->Variable["MoveLinearAll"]["RR"] = RRX;
	JobDataList->Variable["MoveLinearAll"]["RG"] = RY;
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","Move to PM Position finished");
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::sbtn_BuzzerOFFClick(TObject *Sender)
{
	LogUI->AddLog("Click Buzzer OFF button");

	HWEngine->OnOff["BUZZER_1"] = ioOff;
	HWEngine->OnOff["BUZZER_2"] = ioOff;
	HWEngine->OnOff["BUZZER_3"] = ioOff;
}
//---------------------------------------------------------------------------

// JJangse 2018.07.12 : GoldPlate
void __fastcall TMainForm::mnuGoldPlateClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		MessageDlg("Semi - Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LogUI->AddLog("Click GoldPlate");

	if( frmGoldenPlate == NULL )
	{
		frmGoldenPlate = new TfrmGoldenPlate(this);
		InitMDIChildForm(frmGoldenPlate);
	}
	frmGoldenPlate->Show();
	frmGoldenPlate->BringToFront();
	frmGoldenPlate->WindowState = wsNormal;
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::sbtnModeChangeClick(TObject *Sender)
{
	String Code = "";
	LogEqp->AddLog("[Click] Mode Change button");

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
//    if(EMSInterlock->BottomDoorOpenCheck(Code) == false || EMSInterlock->DoorOpenCheck(Code) == false)
//	{
//		MessageDlg("Door Open Check !!", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	bool chkInKey = HWEngine->OnOff["INSIDE_KEY_SWITCH"];

	if( chkInKey == false )
	{
		MessageDlg("Inside key를 확인 하세요!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
    }

	//jeonjaehoon 20191111 : Inside key가 내부의 automode로 되어 있을 시 Auto mode 전환 안되도록 수정
//
//	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
//	{
//		if( chk == false )
//		{
//			bool chkInKey = HWEngine->OnOff["INSIDE_KEY_SWITCH"];//Inside key
//			bool chkMode = HWEngine->OnOff["AUTO_MODE"];
//		    if( chkMode == false && chkInKey == false ) //maintmode && insidekey in
//			{
//				MessageDlg("Inside key를 확인 하세요!", mtWarning, TMsgDlgButtons() << mbOK, 0);
//				return;
//			}
//		}
//	}

	bool chk = HWEngine->OnOff["MAINT_KEY_LOCK"];

	HWEngine->OnOff["MAINT_KEY_LOCK"] = !chk;
	HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"] = ioOff;                          //Shinbh	20230418	:	[add] Light Curtain Muting Seq
	HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"] = ioOff;
	LogEqp->AddLog("[Light Curtain Muting] OFF");
	sbtnModeChange->Down = !chk;

	if(frmPM_KR == NULL)
	{
		frmPM_KR = new TfrmPM_KR(this);
		frmPM_KR->ShowModal();
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuFDCListViewerClick(TObject *Sender)
{
	if( FrmFDCList == NULL )
	{
		FrmFDCList = new TFrmFDCList(this);
		InitMDIChildForm(FrmFDCList);
	}
	FrmFDCList->Show();
	FrmFDCList->BringToFront();
	FrmFDCList->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuStageRoughnessClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LogUI->AddLog("Click Menu StageRoughness");

	if( FrmStageRough == NULL )
	{
		FrmStageRough = new TFrmStageRough(this);
		InitMDIChildForm(FrmStageRough);
	}

	FrmStageRough->Show();
	FrmStageRough->BringToFront();
	FrmStageRough->WindowState = wsNormal;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mmuPPIDUpdateClick(TObject *Sender)
{
	if( frmPPIDUpdate == NULL ) frmPPIDUpdate = new TfrmPPIDUpdate(Application);
	frmPPIDUpdate->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::tmrMemoryTimer(TObject *Sender)
{
	tmrMemory->Enabled = false;

	try
	{
		GetProcMem();
	}
	catch(Exception &e)
	{
		LogException->AddLog("Exception [Memory] : " + e.Message);
	}

	if( true == m_bExit )	return;

	tmrMemory->Enabled = true;
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::sbtnMutingClick(TObject *Sender)
{
	if(HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"] == ioOff || HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"] == ioOff)
	{
		JobDataList->Start("LightCurtainMuting_On");
	}
	else
	{
		LogEqp->AddLog("[Light Curtain Muting] OFF");
		HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"] = ioOff;
		HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"] = ioOff;
	}
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::mnuAutoRunClick(TObject *Sender)
{
	LogUI->AddLog("Click Auto Run.");

	if( frmAutoRun == NULL )
	{
		frmAutoRun = new TfrmAutoRun(this);
		InitMDIChildForm(frmAutoRun);
	}
	frmAutoRun->Show();
	frmAutoRun->BringToFront();
	frmAutoRun->WindowState = wsNormal;
}
//---------------------------------------------------------------------------



