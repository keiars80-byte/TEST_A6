//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmAutoRun.h"

#include <inifiles.hpp>   // INI Files
#include <memory>         // INI Files

#include "uJobDataList.h"
#include "uHWCommon.h"
#include "uDMFTP2.h"
#include "uHWEngineObject.h"
#include "uCommon.h"
#include "DateUtils.hpp"
#include "uLogCommon.h"
#include "uJobEndMessage.h"

#include "uAutoStage.h"
#include "uAutoLinear.h"
#include "uAutoVision.h"
#include "uAutoRun.h"
#include "uAutoTester.h"

#include "uXMLRunData.h"
#include "uXMLAlarmDataList.h"
#include "uXMLPosData.h"
#include "uXMLEtcData.h"


#include "uDMCIMComm.h"
#include "uLanguageConvertor.h" // Kevin add : Language convertor

#include "uFrmScrap.h"
#include "ufrmLostGlass.h"
#include "ufrmManualMain.h"
#include "uFrmRestartConfirm.h"
#include "uFrmPM.h"

#include "uFrmPPID4HeadV2.h"
#include "uFrmEtcData.h"
#include "uG9SPComm.h"
#include "uFrmPLCMap_History.h"
#include "uFrmAlignControl.h"
#include "dm_MCC.h"
#include "uAutoMeasure.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmAutoRun *frmAutoRun;
//---------------------------------------------------------------------------
__fastcall TfrmAutoRun::TfrmAutoRun(TComponent* Owner)
    : TForm(Owner)
{
	m_bPinUpSts = ioOff;
	m_bPinDnSts = ioOff;

	m_bShutSts1   = false;
	m_bShutSts2   = false;

	m_bArmLSts	  = false;
	m_bArmRSts	  = false;

	m_nPinReady	    = ioOff;
	m_nShutterReady = ioOff;
	m_nArmDetect	= ioOff;

	m_bBcConnOn	 	= true;
	m_bBcConnOff 	= false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::FormShow(TObject *Sender)
{
	String path;
    path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

    std::auto_ptr <TIniFile > iniF(new TIniFile(path));

    this->Left    =  iniF->ReadInteger (this->Name , "LEFT"  , 0);
    this->Top     =  iniF->ReadInteger (this->Name , "TOP"   , 0);
    this->Width   =  iniF->ReadInteger (this->Name , "WIDTH"  , 0);
    this->Height  =  iniF->ReadInteger (this->Name , "HEIGHT"   , 0);


    pnlView->Height = this->ClientHeight - 20;

    MergeRow = new TStringList;
    MergeRow->Add("0");
    MergeRow->Add("6");
    MergeRow->Add("11");
	MergeRow->Sort();

	pnlStartTime->Caption = FormatDateTime("MM-DD HH:NN:SS", Now() );

	tmrAutoRun->Enabled = true;

	// CIM 에서 상태 변경 메세지가와서 시작할 경우 시작할지 묻는 MessageDlg 패스 시키기 위한 변수
	mbIgnoreStartInquire = false;

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrAutoRun->Enabled = false;
	Action = caFree;
	frmAutoRun = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::btnStopClick(TObject *Sender)
{
	JobDataList->StopLevel(jbl10);
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::FormCreate(TObject *Sender)
{
	pnlState->Font->Color 		= 0x007ac8b7;
	pnlOnline->Font->Color 		= 0x007ac8b7;
	pnlUser->Font->Color 		= 0x007ac8b7;
	pnlUserName->Font->Color 	= 0x007ac8b7;
	pnlStartTime->Font->Color 	= 0x007ac8b7;
	pnlSlotNo_A->Font->Color 	= 0x007ac8b7;
	pnlGlassID_A->Font->Color 	= 0x007ac8b7;
	pnlLotID_A->Font->Color 	= 0x007ac8b7;
	pnlPPID_A->Font->Color 		= 0x007ac8b7;
	pnlSlotNo_B->Font->Color 	= 0x007ac8b7;
	pnlGlassID_B->Font->Color 	= 0x007ac8b7;
	pnlLotID_B->Font->Color 	= 0x007ac8b7;
	pnlPPID_B->Font->Color 		= 0x007ac8b7;
	pnlMachineMode->Font->Color = 0x007ac8b7;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::tmrAutoRunTimer(TObject *Sender)
{
	String Path;

	tmrAutoRun->Enabled = false;

    pnlClock->Caption = FormatDateTime("YYYY-MM-DD HH:NN:SS", Now());

    pnlRunStatus->Caption = RunData->RunData["RUN"]["EXECUTE"];

	if( pnlRunStatus->Caption != "" )
	{
		if (Blink == true)
		{
			pnlRunStatus->Font->Color = clLime;
            Blink = false;
        }
        else
        {
            pnlRunStatus->Font->Color = clBlack;
            Blink = true;
        }
	}

	pnlUser->Caption       = RunData->RunData["RUN"]["USER"];
	//-------------------------A-----------------------------------
	pnlLotID_A->Caption     = DMCIMComm->GlassData["LOTID_A"];
	pnlGlassID_A->Caption   = DMCIMComm->GlassData["H_PANELID_A"];
	pnlPPID_A->Caption      = DMCIMComm->GlassData["PPID_A"];
	pnlSlotNo_A->Caption    = DMCIMComm->GlassData["STEPID_A"];
	pnlPortNo_A->Caption    = DMCIMComm->GlassData["BATCHID_A"];
	//-------------------------B-----------------------------------
	pnlLotID_B->Caption     = DMCIMComm->GlassData["LOTID_B"];
	pnlGlassID_B->Caption   = DMCIMComm->GlassData["H_PANELID_B"];
	pnlPPID_B->Caption      = DMCIMComm->GlassData["PPID_B"];
	pnlSlotNo_B->Caption    = DMCIMComm->GlassData["STEPID_B"];
	pnlPortNo_B->Caption    = DMCIMComm->GlassData["BATCHID_B"];

	Path = ExtractFilePath(Application->ExeName);
	Path += "Image\\";

	//0 : OFF , 1 : ON
	if (JobDataList->GetState("AutoRunSeq") == jbsRun)
	{
		if (imgStart->Tag == 0)
		{
			imgStart->Picture->LoadFromFile(Path + "OnCircle.png");
			imgStart->Tag = 1;
		}

		if (imgStop->Tag == 1)
		{
			imgStop->Picture->LoadFromFile(Path + "OffCircle.png");
			imgStop->Tag = 0;
		}
	}
	else
	{
		if (imgStart->Tag == 1)
		{
			imgStart->Picture->LoadFromFile(Path + "OffCircle.png");
			imgStart->Tag = 0;
		}

		if (imgStop->Tag == 0)
		{
			imgStop->Picture->LoadFromFile(Path + "OnCircle.png");
			imgStop->Tag = 1;
		}
	}

	if( DMCIMComm->Connected )
	{
		//lblCIMConnection->Font->Color = clLime;
		if( m_bCimConn != true )
		{
			PostMessage(this->Handle, UM_CONNECTION, SM_CIM_CONN, 0);
        }
		if( m_bBcConnOn != false )
		{
			PostMessage(this->Handle, UM_CONNECTION, SM_BC_CONN, 0);
			m_bBcConnOn = false;
		}
		if( m_bBcConnOff != false ) {
			PostMessage(this->Handle, UM_CONNECTION, SM_BC_DISCON, 0);
			m_bBcConnOff = false;
		}
	}
	else
	{
		//lblCIMConnection->Font->Color = clWhite;
		if( m_bCimConn != false )
		{
			PostMessage(this->Handle, UM_CONNECTION, SM_CIM_DISCON, 0);
			PostMessage(this->Handle, UM_CONNECTION, SM_BC_DISCON, 0);
			SendMessage(frmAutoRun->Handle,UM_AUTORUN_STOP,NULL,NULL);
		}
	}

	if( DMCIMComm->Online )
	{
		if (imgOffline->Tag == 1)
		{
			imgOffline->Picture->LoadFromFile(Path + "OffCircle.png");
			imgOffline->Tag = 0;

		}
		if (imgOnline->Tag == 0)
		{
			imgOnline->Picture->LoadFromFile(Path + "OnCircle.png");
			imgOnline->Tag = 1;

		}
	}
	else
	{
		if (imgOffline->Tag == 0)
		{
			imgOffline->Picture->LoadFromFile(Path + "OnCircle.png");
			imgOffline->Tag = 1;

		}
		if (imgOnline->Tag == 1)
		{
			imgOnline->Picture->LoadFromFile(Path + "OffCircle.png");
			imgOnline->Tag = 0;

		}
	}

	if( false == g_nMcChangeMode )
	{
//		if( CIM_STATE.e_Machine_Mode == mmNormal )
//		{
//			pnlMachineMode->Caption = "NORMAL";
//		}
//		else if( CIM_STATE.e_Machine_Mode == mmFCOut )
//		{
//			pnlMachineMode->Caption = "F/C OUT";
//		}
//		else if( CIM_STATE.e_Machine_Mode == mmSkip )
//		{
//			pnlMachineMode->Caption = "SKIP";
//		}
//		else if( CIM_STATE.e_Machine_Mode == mmTrans )
//		{
//			pnlMachineMode->Caption = "COLD RUN";
//		}
//		else if( CIM_STATE.e_Machine_Mode == mmTR )
//		{
//			pnlMachineMode->Caption = "TR";
//		}


		if (CIM_STATE.e_Machine_Mode == mmNormal )
		{
			pnlMachineMode->Caption = "NORMAL";
		}
		else if (CIM_STATE.e_Machine_Mode == mmFault )
		{
			pnlMachineMode->Caption = "FAULT";
		}
		else if (CIM_STATE.e_Machine_Mode == mmPM )
		{
			pnlMachineMode->Caption = "COLD RUN";
		}
		else if (CIM_STATE.e_Machine_Mode == mmTrans )
		{
			pnlMachineMode->Caption = "PM";
		}
	}
	else
	{
		// 180410 fixed by james
		if( CIM_STATE.e_Machine_Mode_CIM == mmTR )
		{
			pnlMachineMode->Caption = "TR";
		}
		else
		{
			switch( CIM_STATE.e_Machine_Mode )
			{
//				case mmNormal 	:	pnlMachineMode->Caption = "NORMAL";		break;
//				case mmFCOut	:	pnlMachineMode->Caption = "F/C OUT";	break;
//				case mmSkip		:   pnlMachineMode->Caption = "SKIP";		break;
//				case mmTrans	:   pnlMachineMode->Caption = "COLD RUN";	break;
//				case mmTR		:   pnlMachineMode->Caption = "TR";			break;

				case mmNormal 	:	pnlMachineMode->Caption = "NORMAL";		break;
				case mmFault	:	pnlMachineMode->Caption = "FAULT";		break;
				case mmPM		:   pnlMachineMode->Caption = "PM";			break;
				case mmTrans	:   pnlMachineMode->Caption = "COLD RUN";	break;
			}
		}
		//
	}

	if(CIM_STATE.EQPSTATE == eqsIdle)
	{
		pnlState->Caption = "IDLE";
	}
	else if(CIM_STATE.EQPSTATE == eqsRun)
	{
		pnlState->Caption = "EXECUTING";
	}
	else if(CIM_STATE.EQPSTATE == eqsPM)
	{
		pnlState->Caption = "SETUP";
	}
	else if(CIM_STATE.EQPSTATE == eqsPause)
	{
		pnlState->Caption = "PAUSE";
	}
	else if(CIM_STATE.EQPSTATE == eqsBM)
	{
		pnlState->Caption = "BM";
	}
	else if(CIM_STATE.EQPSTATE == eqsInit)
	{
		pnlState->Caption = "INIT";
	}
	else if(CIM_STATE.EQPSTATE == eqsReady)
	{
		pnlState->Caption = "READY";
	}

	// Kevin CIM temp
	if( DMCIMComm->Connected == true )//&& DMCIMComm->Online == true )
	{
		pnlOnline->Caption = "ONLINE";
	}
	else
	{
		pnlOnline->Caption = "OFFLINE";
	}

	// 180508 Temp
	Receiveable_Ready();


	SafetyPLC_ModifyDate();	//Shinbh 20200717	:	[add] PLC MAP History

	tmrAutoRun->Enabled = true;
}
//---------------------------------------------------------------------------

void TfrmAutoRun::Receiveable_Ready()
{
	//Shutter
	bool chk1 = HWEngine->OnOff["SHUTTER_OPEN_CHECK"];
	bool chk2 = HWEngine->OnOff["SHUTTER_CLOSE_CHECK"];
	bool chk3 = HWEngine->OnOff["STAGE_LOADING_CHECK"];
	bool chk4 = HWEngine->OnOff["STAGE_WORK_CHECK"];
	bool chk5 = HWEngine->OnOff["FL_HEAD_SAFETY_POS"];
	bool chk6 = HWEngine->OnOff["FR_HEAD_SAFETY_POS"];
	bool chk7 = HWEngine->OnOff["RL_HEAD_SAFETY_POS"];
	bool chk8 = HWEngine->OnOff["RR_HEAD_SAFETY_POS"];
	bool chk9 = HWEngine->OnOff["LIFT_UP_CHECK"];
	bool chk10 = HWEngine->OnOff["LIFT_DOWN_CHECK"];

	if( chk1 == true && chk2 == false &&									// Shutter
		chk3 == true && chk4 == false &&                                    // Stage Loading
		chk5 == true && chk6 == true && chk7 == true  && chk8 == true &&    // Header Safety
		chk9 == true && chk10 == false)                                     // Lift Pin
	{
//		if( HWEngine->OnOff["LEFT_STAGE_SHTTER_OPEN"] == ioOff ||
//			HWEngine->OnOff["RIGHT_STAGE_SHTTER_OPEN"] == ioOff ||
//			HWEngine->OnOff["SPECIAL_STATION_A_SHUTTER_OPEN"] == ioOff ||
//			HWEngine->OnOff["SPECIAL_STATION_B_SHUTTER_OPEN"] == ioOff )
//		{
//			HWEngine->OnOff["LEFT_STAGE_SHTTER_OPEN"] = ioOn;
//			HWEngine->OnOff["RIGHT_STAGE_SHTTER_OPEN"] = ioOn;
//			HWEngine->OnOff["SPECIAL_STATION_A_SHUTTER_OPEN"] = ioOn;
//			HWEngine->OnOff["SPECIAL_STATION_B_SHUTTER_OPEN"] = ioOn;
//		}

		if( !m_bShutSts1  )
		{
			m_bShutSts1     = true;
			m_bShutSts2     = false;
			m_nShutterReady	= ioOn;
			DMCIMComm->FireEvent("SHUTTER_STATUS",IntToStr(m_nShutterReady),"");
		}

		if( m_bPinUpSts != HWEngine->OnOff["LIFT_UP_CHECK"]
		 || m_bPinDnSts != HWEngine->OnOff["LIFT_DOWN_CHECK"] )
		{
			m_bPinUpSts = HWEngine->OnOff["LIFT_UP_CHECK"];
			m_bPinDnSts = HWEngine->OnOff["LIFT_DOWN_CHECK"];
			if( m_bPinUpSts == ioOn && m_bPinDnSts == ioOff )
			{
				m_nPinReady = ioOn;
			}
			else
			{
				m_nPinReady = ioOff;
			}
			DMCIMComm->FireEvent("PIN_STATUS", IntToStr(m_nPinReady), "" );
		}
	}
	else
	{
//		if( HWEngine->OnOff["LEFT_STAGE_SHTTER_OPEN"] == ioOn ||
//			HWEngine->OnOff["RIGHT_STAGE_SHTTER_OPEN"] == ioOn ||
//			HWEngine->OnOff["SPECIAL_STATION_A_SHUTTER_OPEN"] == ioOn ||
//			HWEngine->OnOff["SPECIAL_STATION_B_SHUTTER_OPEN"] == ioOn )
//		{
//			HWEngine->OnOff["LEFT_STAGE_SHTTER_OPEN"] = ioOff;
//		    HWEngine->OnOff["RIGHT_STAGE_SHTTER_OPEN"] = ioOff;
//		    HWEngine->OnOff["SPECIAL_STATION_A_SHUTTER_OPEN"] = ioOff;
//			HWEngine->OnOff["SPECIAL_STATION_B_SHUTTER_OPEN"] = ioOff;
//		}

		if( !m_bShutSts2 )
		{
			m_bShutSts1     = false;
			m_bShutSts2     = true;
			m_nShutterReady = ioOff;
			DMCIMComm->FireEvent("SHUTTER_STATUS",IntToStr(m_nShutterReady),"");
		}

		if( m_bPinUpSts != HWEngine->OnOff["LIFT_UP_CHECK"]
		 || m_bPinDnSts != HWEngine->OnOff["LIFT_DOWN_CHECK"] )
		{
			m_bPinUpSts = HWEngine->OnOff["LIFT_UP_CHECK"];
			m_bPinDnSts = HWEngine->OnOff["LIFT_DOWN_CHECK"];
			if( m_bPinUpSts == ioOn && m_bPinDnSts == ioOff )
			{
				// JJangse 2019.07.29 : Pin State Modify
				m_nPinReady = ioOn;
				//DMCIMComm->FireEvent("PIN_STATUS", IntToStr(ioOn), "" );
			}
			else
			{
				m_nPinReady = ioOff;
			}
			DMCIMComm->FireEvent("PIN_STATUS", IntToStr(m_nPinReady), "" );
		}
	}

	if( m_bArmLSts != HWEngine->OnOff["ROBOT_ARM_LEFT_CHECK"]
	 || m_bArmRSts != HWEngine->OnOff["ROBOT_ARM_RIGHT_CHECK"] )
	{
		m_bArmLSts = HWEngine->OnOff["ROBOT_ARM_LEFT_CHECK"];
		m_bArmRSts = HWEngine->OnOff["ROBOT_ARM_RIGHT_CHECK"];
		if( m_bArmLSts == ioOff || m_bArmRSts == ioOff )
		{
			m_nArmDetect = ioOn;
		}
		else
		{
			m_nArmDetect = ioOff;
		}
		DMCIMComm->FireEvent("ARM_STATUS", IntToStr(m_nArmDetect), "" );
	}
}
//---------------------------------------------------------------------------

void TfrmAutoRun::fnCimInfReady(void)
{
	DMCIMComm->FireEvent("SHUTTER_STATUS", IntToStr(m_nShutterReady) , "");
	DMCIMComm->FireEvent("PIN_STATUS"	 , IntToStr(m_nPinReady)	 , "");
	DMCIMComm->FireEvent("ARM_STATUS"	 , IntToStr(m_nArmDetect)	 , "");
}
//---------------------------------------------------------------------------

void TfrmAutoRun:: ControlRounded(TWinControl *Control, int RoundPer )
{
    TRect R;
    HRGN rgn;

	R = Control->ClientRect ;
    rgn  = CreateRoundRectRgn(R.Left, R.Top, R.Right, R.Bottom, RoundPer, RoundPer);
    Control->Perform(EM_GETRECT, 0, (Longint ) &R) ;
	InflateRect(&R, - 4, - 4) ;
	Control->Perform(EM_SETRECTNP, 0, (Longint ) &R) ;
    SetWindowRgn(Control->Handle, rgn, true) ;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::FormResize(TObject *Sender)
{
    pnlView->Height = this->ClientHeight - 20;

//	String LogMsg;
//	LogMsg.sprintf(L"Left:%d, Top : %d, Width : %d, Height : %d", this->Left
//				   , this->Top , this->Width , this->Height) ;
//	this->Caption = LogMsg;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::FormDestroy(TObject *Sender)
{
    delete MergeRow;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::OnClickStart(TObject *Sender)
{
	String Code;
	int ret = false;

	if( !HWCommon->Simulation )
	{
		if( DMCIMComm->Connected  == false )
		{
			MessageDlg("CIM Agent disconnected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
	}

//	if( DMCIMComm->Online  == false )
//	{
//		MessageDlg("CIM Agent Off-Line.", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}


	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( HWEngine->OnOff["AUTO_MODE"] == ioOff )
	{
	   MessageDlg("Please check . maintenance switch", mtWarning, TMsgDlgButtons() << mbOK, 0);
	   return;
	}

	if( HWEngine->OnOff["MAINT_KEY_LOCK"] == ioOn )
	{
	   MessageDlg("Please check . maintenance switch", mtWarning, TMsgDlgButtons() << mbOK, 0);
	   return;
	}

	// Kevin add : EQP Initialized Flag
	if( RunData->RunData["RUN"]["INIT"] != "INIT" )
	{
		MessageDlg("Not yet initialized(1) .", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin Simulation Mode
	if (AutoVision->Connected == false )
	{
		if( HWCommon->Simulation == false && HWCommon->VisionPass == false )
		{
			MessageDlg("Vision disconnected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
	}


	if( AutoLinear->CheckDoorOpen(Code) == false )
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( frmManualMain != NULL )	frmManualMain->Close();
	if( frmAlignControl != NULL )	frmAlignControl->Close();

	// Kevin modify 2016.02.02 : not allow to open ppid on autorun mode
	if( frmPPID4HeadV2 != NULL ) frmPPID4HeadV2->Close();

	if( mbIgnoreStartInquire == false )
	{
		ret = MessageDlg("Do you want to start Auto Run?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
		if (ret != mrYes) return;
	}

	mbIgnoreStartInquire = false;

	// JJangse 2019.11.14 : Door Open Check in Autorun State
	JobDataList->Start("DoorLockFreeOff");
	//

	LogEqp->AddLog("[CLICK] AutoRun Start");

	RunMode = Mode_None;
	JobDataList->Stop("AutoRunSeq");

	if( AutoStage->CheckGlassExist() == true )
	{
		CIM_STATE.EQPSTATE = eqsRun;
	}
	else
	{
		CIM_STATE.EQPSTATE = eqsIdle;
	}

	// james 2018.07.20 : Open Page Close
	if(frmPPID4HeadV2 	!= NULL)	frmPPID4HeadV2->Close();
	if(frmManualMain 	!= NULL)	frmManualMain->Close();
	if(frmEtcData		!= NULL)	frmEtcData->Close();
	//

	AutoRun->MachineStatusSend();

	if( HWCommon->Simulation == false )
	{
		LogTester->AddLog("[CMD] Network drive reconnect-----");

//		if( AutoTester->Simulation == false ) AutoTester->NetDriveConnect("Tester Connect");

		if( HWCommon->VisionPass == false )
		{
//			AutoTester->NetDriveConnect("Vision Image Connect");
			AutoTester->NetDriveConnect("Vision Recipe Connect");

			// Kevin 2016.06.16 : NAS Connection & Upload Add
			// Kevin 2016.06.21 : Modify Contact Image FTP Upload -> Move to CIM
//			dmFTP2->NASConnect();
		}

		// JJangse 2018.07.04 : Image FTP->NETDrive Change
//		if( (AutoTester->Simulation == false) && (PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE") )
//		{
//			AutoTester->NetDriveConnect("FTP Connect");
//		}
		//-----------------------------------------------
	}
	RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
	DMCIMComm->LoadGlassData();

	HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"] = ioOff;                          //Shinbh	20230418	:	[add] Light Curtain Muting Seq
	HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"] = ioOff;
	LogEqp->AddLog("[Light Curtain Muting] OFF");

	if( AutoStage->CheckGlassExist() == false )
	{
		AutoMeasure->MEA_Point_Cnt = 1;

		DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");
		DMCIMComm->FireEvent("STAGE_GLASS_EXIST","X","");
		RunData->RunData["RUN"]["MODE"] = "AUTO";
		RunMode = Mode_Loading;
		JobDataList->Start("AutoRunSeq");

		JobDataList->Start("FL_TLMEASTOP");
		JobDataList->Start("FR_TLMEASTOP");
		JobDataList->Start("RL_TLMEASTOP");
		JobDataList->Start("RR_TLMEASTOP");
	}
	else
	{
		DMCIMComm->FireEvent("STAGE_GLASS_EXIST","O","");

		if( false == g_nMcChangeMode )
		{
        	if( CIM_STATE.e_Machine_Mode == mmTrans )
			{
				RunMode = Mode_Unloading;
				DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");
				JobDataList->Start("AutoRunSeq");

            	JobDataList->Start("FL_TLMEASTOP");
            	JobDataList->Start("FR_TLMEASTOP");
            	JobDataList->Start("RL_TLMEASTOP");
            	JobDataList->Start("RR_TLMEASTOP");

				return;
			}
		}
		else
		{
        	// 180410 fixed by james
			if( CIM_STATE.e_Machine_Mode_CIM == mmTR )
			{
				RunMode = Mode_Unloading;
				DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");
				JobDataList->Start("AutoRunSeq");

            	JobDataList->Start("FL_TLMEASTOP");
            	JobDataList->Start("FR_TLMEASTOP");
            	JobDataList->Start("RL_TLMEASTOP");
            	JobDataList->Start("RR_TLMEASTOP");

				return;
			}
			else
			{
				if( CIM_STATE.e_Machine_Mode == mmTrans )
				{
					RunMode = Mode_Unloading;
					DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");
					JobDataList->Start("AutoRunSeq");

                	JobDataList->Start("FL_TLMEASTOP");
                	JobDataList->Start("FR_TLMEASTOP");
                	JobDataList->Start("RL_TLMEASTOP");
                	JobDataList->Start("RR_TLMEASTOP");

					return;
				}
			}
			//
		}

		if( FrmRestartConfirm == NULL )
		{
			FrmRestartConfirm = new TFrmRestartConfirm(Application);
			FrmRestartConfirm->FormStyle = fsStayOnTop;
			FrmRestartConfirm->Show();
		}
		else
		{
			FrmRestartConfirm->Show();
			FrmRestartConfirm->BringToFront();
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::OnClickStop(TObject *Sender)
{
//	int ret = MessageDlg("Do you want to stop Auto Run?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
//	if (ret != mrYes) return;

	RunData->RunData["RUN"]["MODE"] = "NONE";
	RunData->RunData["RUN"]["EXECUTE"] = "NONE";
	RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";

	RunMode = Mode_None;
	JobDataList->Stop("AutoRunSeq");

	JobDataList->StopLevel(jbl10);
	JobDataList->StopLevel(jbl9);

	LogEqp->AddLog("[CLICK] Autorun All Stop");

	JobDataList->Start("FL_HCMEASTOP");
	JobDataList->Start("FR_HCMEASTOP");
	JobDataList->Start("RL_HCMEASTOP");
	JobDataList->Start("RR_HCMEASTOP");

//	JobDataList->Start("BL_STOP_DEFAULT");

	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");


	HWEngine->AllStop();

//	// Kevin 2016.01.22 : Add Tester Abort ( Send INI )
//	if( JobDataList->GetState("TesterINI") != jbsRun ) JobDataList->Start("TesterINI");

	if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
	{
		if( JobDataList->GetState("TCPIP_TesterINI") != jbsRun )
		{
			JobDataList->Start("TCPIP_TesterINI");
		}
	}
	else
	{
		if( JobDataList->GetState("TesterINI") != jbsRun )
		{
			JobDataList->Start("TesterINI");
		}
	}

//	DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");
//	DMCIMComm->FireEvent("AUTO_MODE_CHANGE_EVENT","1","");  // 1 : Manual Mode
//	DMCIMComm->FireEvent("COMMUNICATION","NG","");

	CIM_STATE.EQPSTATE = eqsPause;
	AutoRun->MachineStatusSend();

	PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_TESTER_DISCON, 0);
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::imgMoveToAvoidClick(TObject *Sender)
{
	int Ret = false;

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}

	// Kevin add : EQP Initialized Flag
	if( RunData->RunData["RUN"]["INIT"] != "INIT" )
	{
		MessageDlg("Not yet initialized(1) .", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// JJangse 2018.06.11 : SemiAuto Interlock
	RunMode = Mode_None;
	JobDataList->Stop("AutoRunSeq");
	JobDataList->StopLevel(jbl10);
	JobDataList->StopLevel(jbl9);
	HWEngine->AllStop();

	JobDataList->Start("FL_HCMEASTOP");
	JobDataList->Start("FR_HCMEASTOP");
	JobDataList->Start("RL_HCMEASTOP");
	JobDataList->Start("RR_HCMEASTOP");

//	JobDataList->Start("BL_STOP_DEFAULT");

	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");
	//----------------------------------------------

	Ret = MessageDlg("Do you want to move to avoid position?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (Ret != mrYes) return;

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","Move to avoid finished");

}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::UI_EVENT(TMessage &msg)
{
    String Path = ExtractFilePath(Application->ExeName);
	Path += "Image\\"  ;

	switch(msg.WParam)
	{
		case SM_CIM_CONN:
			LogEqp->AddLog("[CIM] Connected.");
			lblCIMConnection->Font->Color = clLime;
			imgCIM->Picture->LoadFromFile(Path + "B6_On.png");
			imgOffline->Picture->LoadFromFile(Path + "OffCircle.png");
			imgOnline->Picture->LoadFromFile(Path + "OnCircle.png");
			m_bCimConn = true;
			break;

		case SM_CIM_DISCON:
			LogEqp->AddLog("[CIM] Disconnected.");
			lblCIMConnection->Font->Color = clWhite;
			imgCIM->Picture->LoadFromFile(Path + "B6_Off.png");
			imgOffline->Picture->LoadFromFile(Path + "OnCircle.png");
			imgOnline->Picture->LoadFromFile(Path + "OffCircle.png");
			m_bCimConn = false;
			break;

		case SM_VISION_CONN:
			LogEqp->AddLog("[Vision] Connected.");
			imgVision->Picture->LoadFromFile(Path + "B6_On.png");
			lblVision->Font->Color = clLime;
			break;

		case SM_VISION_DISCON:
			LogEqp->AddLog("[Vision] Disconnected.");
			imgVision->Picture->LoadFromFile(Path + "B6_Off.png");
			lblVision->Font->Color = clWhite;
			break;

		case SM_TESTER_CONN:
			LogEqp->AddLog("[Tester] Connected.");
			imgTester->Picture->LoadFromFile(Path + "B6_On.png");
			lblTester->Font->Color = clLime;
			break;

		case SM_TESTER_DISCON:
			LogEqp->AddLog("[Tester] Disconnected.");
			imgTester->Picture->LoadFromFile(Path + "B6_Off.png");
			lblTester->Font->Color = clWhite;
			break;

		// 180406 added by james
//		case SM_BC_CONN:
//			LogEqp->AddLog("[BC] Connected.");
//			imgBC->Picture->LoadFromFile(Path + "B6_1_On.png");
//			lblBC->Font->Color = clLime;
//			break;
//
//		case SM_BC_DISCON:
//			LogEqp->AddLog("[BC] Disconnected.");
//			imgBC->Picture->LoadFromFile(Path + "B6_1_Off.png");
//			lblBC->Font->Color = clWhite;
//			break;
		//
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::AUTORUN_START(TMessage &msg)
{
	OnClickStart(NULL);
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::AUTORUN_STOP(TMessage &msg)
{
	OnClickStop(NULL);
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::lblOnlineClick(TObject *Sender)
{
	int ret = false;

//	if( DMCIMComm->Online == true )
//	{
//		MessageDlg("Now, Online State", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	if( AlarmList->AlarmExist() == true )
	{
    	MessageDlg("Please Alarm Reset!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
    }

	ret = MessageDlg("Do you want to change to ONLINE MODE?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);

	if (ret != mrYes) return;

	if( HWCommon->Simulation == false )
	{
		LogTester->AddLog("[CMD] Network drive reconnect-----");

//		if( AutoTester->Simulation == false ) AutoTester->NetDriveConnect("Tester Connect");
//		NetDriveConnect("Vision Image Connect");
//		if( HWCommon->VisionPass == false ) AutoTester->NetDriveConnect("Vision Recipe Connect");

		// JJangse 2018.07.04 : Image FTP->NETDrive Change
//		if( HWCommon->VisionPass == false ) AutoTester->NetDriveConnect("Vision Image Connect");
//		if( (AutoTester->Simulation == false) && (PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE") )
//		{
//			AutoTester->NetDriveConnect("FTP Connect");
//		}
		//------------------------------------------------
	}

	DMCIMComm->SetConnect(true);

	LogEqp->AddLog("[CLICK] Autorun ONLINE");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::lblOffLineClick(TObject *Sender)
{
	int ret = false;

	ret = MessageDlg("Do you want to change to OFFLINE MODE?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if (ret != mrYes) return;

	DMCIMComm->FireEvent("COMMUNICATION","NG","");
	DMCIMComm->SetConnect(false);

	JobDataList->Stop("AutoRunSeq");



	LogEqp->AddLog("[CLICK] Autorun OFFLINE");
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::Label1Click(TObject *Sender)
{
	CIM_STATE.EQPSTATE = eqsPause;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::FtpTestClick(TObject *Sender)
{
   dmFTP2->FTPUpload_Start();
}
//---------------------------------------------------------------------------

void TfrmAutoRun::SafetyPLC_ModifyDate()
{
    pnlPLCMAP->Caption = "SAFETY PLC LAST MODIFY : " + G9SPComm->LastModify_Date;
}

void __fastcall TfrmAutoRun::pnlPLCMAPClick(TObject *Sender)
{
	if( frmPLCMap_History == NULL )
	{
		frmPLCMap_History = new TfrmPLCMap_History(NULL);
	}
	frmPLCMap_History->Show();
}
//---------------------------------------------------------------------------

void __fastcall TfrmAutoRun::Button1Click(TObject *Sender)
{
	AutoMeasure->MEA_Point_Cnt = 1;
	SaveMCCLog("HEAD4_CAM_Z_MOV_","START");
	SaveMCCLog("HEAD4_CAM_Z_MOV_","END");
}
//---------------------------------------------------------------------------



