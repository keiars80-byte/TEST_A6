//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmRestartConfirm.h"

#include "uLogCommon.h"
#include "uJobDataList.h"
#include "uCommon.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include "uAutoStage.h"
#include "uAutoLinear.h"
#include "uAutoVision.h"

#include "uHWCommon.h"

#include "uXMLRunData.h"
#include "uXMLPosData.h"

#include "uDMCIMComm.h"

#include "uFrmManualMain.h"
#include "uFrmPPID4HeadV2.h"
#include "uAutoTester.h"
#include "uAutoRun.h"
#include "uAutoMeasure.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmRestartConfirm *FrmRestartConfirm;
//---------------------------------------------------------------------------
__fastcall TFrmRestartConfirm::TFrmRestartConfirm(TComponent* Owner)
	: TForm(Owner)
{
	pnlCSTSeqNo->Font->Color = 0x007ac8b7;
	pnlJobSeqNo->Font->Color = 0x007ac8b7;
	pnlGlassID->Font->Color  = 0x007ac8b7;
	pnlPPID->Font->Color     = 0x007ac8b7;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::DisplayGlassInfo()
{
	if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A" )	//Type_A_REAR_1
	{
		pnlCSTSeqNo->Caption    = DMCIMComm->GlassData["CST_SEQNO_A"];
		pnlJobSeqNo->Caption    = DMCIMComm->GlassData["SLOT_SEQNO_A"];
		pnlGlassID->Caption     = DMCIMComm->GlassData["H_PANELID_A"];
		pnlPPID->Caption        = DMCIMComm->GlassData["PPID_A"];
	}
	else
	{
		pnlCSTSeqNo->Caption    = DMCIMComm->GlassData["CST_SEQNO_B"];
		pnlJobSeqNo->Caption    = DMCIMComm->GlassData["SLOT_SEQNO_B"];
		pnlGlassID->Caption     = DMCIMComm->GlassData["H_PANELID_B"];
		pnlPPID->Caption        = DMCIMComm->GlassData["PPID_B"];
    }
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::FormClose(TObject *Sender, TCloseAction &Action)
{
	LogEqp->AddLog("Click Close restart confirmation UI");

	tmrBtnView->Enabled = false;
	Action = caFree;
	FrmRestartConfirm = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::sbtnRecoveryClick(TObject *Sender)
{
	String Code = "";
	int ret = mrNo;
	ret = MessageDlg("Do you want to execute recovery mode?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	RunData->RunData["RUN"]["MODE"] = "AUTO";
	RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
	RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(0);
	RunData->RunData["RUN"]["CURRENT_SCNT"] = IntToStr(0);
	RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(0);
	RunData->RunData["RUN"]["CURRENT_DCNT"] = "";
	RunData->RunData["RUN"]["MMG_PPID"] = "";
	AutoRun->MMGCount = 1;
	AutoMeasure->MEA_Point_Cnt = 1;
	RunData->Save();

	// Shinsw 2024.09.03 : GED, LED Send When Last Glass Recovery
	if( DMCIMComm->GlassData["LOTEND_A"] == "1" || DMCIMComm->GlassData["LOTEND_B"] == "1" )
	{
        int ret = MessageDlg("Do you want to send LED message?", mtWarning, TMsgDlgButtons() << mbYes<<mbNo, 0);

		if( ret == mrYes )
		{
			JobDataList->Start("TCPIP_TesterGED_LED");

			LogEqp->AddLog("Send the LED When Recovery.");
		}
	}

	if( false == g_nMcChangeMode )
	{
		if( CIM_STATE.e_Machine_Mode == mmNormal )
		{
			RunMode = Mode_UnloadRecovery;
		}
		else
		{
			RunMode = Mode_Unloading;
		}
	}
	else
	{
    	// 140410 fixed by james
		if( CIM_STATE.e_Machine_Mode_CIM == mmTR )
		{
			RunMode = Mode_Unloading;
		}
		else
		{
			if( CIM_STATE.e_Machine_Mode == mmNormal )
			{
				RunMode = Mode_UnloadRecovery;
			}
			else
			{
				RunMode = Mode_Unloading;
			}
		}
		//
	}

	DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");
	JobDataList->Start("AutoRunSeq");
	LogEqp->AddLog("Recovery Start.");
	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");

	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::sbtnRetestClick(TObject *Sender)
{
	String Code = "";

	if( false == g_nMcChangeMode )
	{
    	if( CIM_STATE.e_Machine_Mode != mmNormal )
		{
			MessageDlg("Can't this operaiton.\nTrans Mode = ON", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
	}
	else
	{
    	// 180410 fixed by james
		if( CIM_STATE.e_Machine_Mode_CIM == mmTR )
		{
			MessageDlg("Can't execute this operaiton.\nTrans Mode = ON", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
		else
		{
			if( CIM_STATE.e_Machine_Mode != mmNormal )
			{
				MessageDlg("Can't this operaiton.\nTrans Mode = ON", mtWarning, TMsgDlgButtons() << mbOK, 0);
				return;
			}
		}
		//
	}

	if( DMCIMComm->Connected  == false )
	{
		MessageDlg("CIM Agent disconnected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

//	if( DMCIMComm->Online  == false )
//	{
//		MessageDlg("CIM Agent Off-Line.", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
	if( RunData->RunData["RUN"]["INIT"] != "INIT" )
	{
		MessageDlg("Not yet initialized(1) .", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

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

	int ret = mrNo;
	ret = MessageDlg("Do you want to execute retest mode?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	if( frmManualMain != NULL )	frmManualMain->Close();
	if( frmPPID4HeadV2 != NULL ) frmPPID4HeadV2->Close();

	if( HWCommon->Simulation == false )
	{
		LogTester->AddLog("[CMD] Network drive reconnect-----");

//		if( AutoTester->Simulation == false ) AutoTester->NetDriveConnect("Tester Connect");

		if( HWCommon->VisionPass == false )
		{
//			AutoTester->NetDriveConnect("Vision Image Connect");
//			AutoTester->NetDriveConnect("Vision Recipe Connect");

			// Kevin 2016.06.16 : NAS Connection & Upload Add
			// Kevin 2016.06.21 : Modify Contact Image FTP Upload -> Move to CIM
//			dmFTP2->NASConnect();
		}

		// JJangse 2018.07.04 : Image FTP->NETDrive Change
		if( (AutoTester->Simulation == false) && (PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE") )
		{
			//AutoTester->NetDriveConnect("FTP Connect");
		}
		//--------------------------------------------
	}
	DMCIMComm->FireEvent("STAGE_GLASS_EXIST","O","");
	DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");

	JobDataList->Stop("AutoRunSeq");

	RunData->RunData["RUN"]["MODE"] = "AUTO";
	RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
	RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(0);
	RunData->RunData["RUN"]["CURRENT_SCNT"] = IntToStr(0);
	RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(0);
	RunData->RunData["RUN"]["CURRENT_DCNT"] = "";
	RunData->RunData["RUN"]["MMG_PPID"] = "";
	AutoRun->MMGCount = 1;
	AutoMeasure->MEA_Point_Cnt = 1;
	RunData->Save();

	RunMode = Mode_Recovery;
	JobDataList->Start("AutoRunSeq");

	CIM_STATE.EQPSTATE = eqsRun;
	AutoRun->MachineStatusSend();

	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");


	LogEqp->AddLog("Retest Start.");
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::FormShow(TObject *Sender)
{
	DisplayGlassInfo();

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;

	tmrBtnView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::sbtnCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::sbtnResumeClick(TObject *Sender)
{
	String code = "";

	bool chk1 = AutoStage->CheckLoadingPos(code);
	bool chk2 = AutoLinear->CheckProbeCardContact(code);
	bool chk3 = AutoStage->CheckLiftUp(code);
	bool chk4 = AutoStage->CheckAlignPull(code);
	bool chk5 = AutoStage->CheckGuidePull(code);


	if( chk1 || chk2 || chk3 || !chk4 || !chk5 )
	{
		MessageDlg("Not Ready Porbing!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( false == g_nMcChangeMode )
	{
    	if( CIM_STATE.e_Machine_Mode != mmNormal )
		{
			MessageDlg("Can't this operaiton.\nTrans Mode = ON", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
	}
	else
	{
    	// 180410 fixed by james
		if( CIM_STATE.e_Machine_Mode_CIM == mmTR )
		{
			MessageDlg("Can't execute this operaiton.\nTrans Mode = ON", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
		else
		{
			if( CIM_STATE.e_Machine_Mode != mmNormal )
			{
				MessageDlg("Can't execute this operaiton.\nTrans Mode = ON", mtWarning, TMsgDlgButtons() << mbOK, 0);
				return;
			}
		}
		//
	}

	if( DMCIMComm->Connected  == false )
	{
		MessageDlg("CIM Agent disconnected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( RunData->RunData["RUN"]["INIT"] != "INIT" )
	{
		MessageDlg("Not yet initialized(1) .", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if (AutoVision->Connected == false )
	{
		if( HWCommon->Simulation == false && HWCommon->VisionPass == false )
		{
			MessageDlg("Vision disconnected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
	}

	if( AutoLinear->CheckDoorOpen(code) == false )
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = mrNo;
	ret = MessageDlg("Do you want to execute resume mode?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	if( frmManualMain != NULL )	frmManualMain->Close();
	if( frmPPID4HeadV2 != NULL ) frmPPID4HeadV2->Close();

	if( HWCommon->Simulation == false )
	{
		LogTester->AddLog("[CMD] Network drive reconnect-----");

//		if( AutoTester->Simulation == false ) AutoTester->NetDriveConnect("Tester Connect");

		if( HWCommon->VisionPass == false )
		{
//			AutoTester->NetDriveConnect("Vision Image Connect");
//			AutoTester->NetDriveConnect("Vision Recipe Connect");

			// Kevin 2016.06.16 : NAS Connection & Upload Add
			// Kevin 2016.06.21 : Modify Contact Image FTP Upload -> Move to CIM
//			dmFTP2->NASConnect();
		}

		// JJangse 2018.07.04 : Image FTP->NETDrive Change
		if( (AutoTester->Simulation == false) && (PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE") )
		{
			//AutoTester->NetDriveConnect("FTP Connect");
		}
		//-----------------------------------------------
	}
	DMCIMComm->FireEvent("STAGE_GLASS_EXIST","O","");
	DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");

	JobDataList->Stop("AutoRunSeq");

	RunData->RunData["RUN"]["MODE"] = "AUTO";
	RunData->RunData["RUN"]["CONTINUE_MEA"] = "TRUE";

	if( chkPointSkip->Checked == true )
	{
		int mcnt = StrToIntDef(RunData->RunData["RUN"]["CURRENT_MCNT"],0);
		mcnt++;
        RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(mcnt);
	}

	//Retest Example
//	RunData->RunData["RUN"]["CONTINUE_MEA"] = "TRUE";
//	RunData->RunData["RUN"]["CURRENT_MCNT"] = IntToStr(0);
//	RunData->RunData["RUN"]["CURRENT_SCNT"] = IntToStr(0);
//	RunData->RunData["RUN"]["REMEACNT"	  ] = IntToStr(0);
//	RunData->RunData["RUN"]["CURRENT_DCNT"] = "";
//	RunData->RunData["RUN"]["MMG_PPID"] = "";
//	RunData->Save();

	RunMode = Mode_Recovery;

	JobDataList->Start("AutoRunSeq");

	CIM_STATE.EQPSTATE = eqsRun;
	AutoRun->MachineStatusSend();

	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");

	LogEqp->AddLog("Resume Start.");

	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::tmrBtnViewTimer(TObject *Sender)
{
	if( RunData->RunData["RUN"]["CONTINUE_MEA"]       == "FALSE" &&
		( RunData->RunData["RUN"]["CURRENT_MCNT"] != "0" || RunData->RunData["RUN"]["CURRENT_SCNT"] != "0"
		  || RunData->RunData["RUN"]["CURRENT_DCNT"] != "" ) &&
		RunData->RunData["RUN"]["REMEACNT"    ] != "0"  )
	{
		sbtnResume->Enabled = true;
	}
	else
	{
		sbtnResume->Enabled = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::sbtnSendLEDClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to send LED message?", mtWarning, TMsgDlgButtons() << mbYes<<mbNo, 0);

	if( ret != mrYes ) return;
	
	JobDataList->Start("TCPIP_TesterGED_LED");

	LogEqp->AddLog("LED Send in Restart Confirm.");
}
//---------------------------------------------------------------------------

