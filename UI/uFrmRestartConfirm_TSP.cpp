//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmRestartConfirm_TSP.h"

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
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmRestartConfirm *FrmRestartConfirm;
//---------------------------------------------------------------------------
__fastcall TFrmRestartConfirm::TFrmRestartConfirm(TComponent* Owner)
	: TForm(Owner)
{
	pnlCSTSeqNoA->Font->Color = 0x007ac8b7;
	pnlJobSeqNoA->Font->Color = 0x007ac8b7;
	pnlGlassIDA->Font->Color  = 0x007ac8b7;
	pnlPPIDA->Font->Color     = 0x007ac8b7;
	pnlJobTypeA->Font->Color  = 0x007ac8b7;

	pnlCSTSeqNoB->Font->Color = 0x007ac8b7;
	pnlJobSeqNoB->Font->Color = 0x007ac8b7;
	pnlGlassIDB->Font->Color  = 0x007ac8b7;
	pnlPPIDB->Font->Color     = 0x007ac8b7;
	pnlJobTypeB->Font->Color  = 0x007ac8b7;
}
//---------------------------------------------------------------------------

void TFrmRestartConfirm::RunGlassTypeDisplay()
{
	if( RunData->RunData["GLASS"]["RUN_GLASS"] == "NONE" )
	{
		pnl_RearGlassA->Color = 0x003A3A3A;
		pnl_FrontGlassB->Color = 0x003A3A3A;
	}
	else if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A"  )	//Type_A_FRONT_1
	{
		pnl_RearGlassA->Color = clGreen;
		pnl_FrontGlassB->Color = 0x003A3A3A;
	}
	else if( RunData->RunData["GLASS"]["RUN_GLASS"] == "B" )	//Type_B_REAR_2
	{
		pnl_RearGlassA->Color = 0x003A3A3A;
		pnl_FrontGlassB->Color = clGreen;
	}
	else
	{
     	pnl_RearGlassA->Color = 0x003A3A3A;
		pnl_FrontGlassB->Color = 0x003A3A3A;
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::DisplayGlassInfo()
{
	//cglim 20220727
	String sRecipeText1 = DMCIMComm->GlassData["PPID_A"];     //  1

//	if (sRecipeText1.IsEmpty() == false)
//	{
//		sRecipeText1 = AutoRun->RcpExtraction(sRecipeText1, false);
//		sRecipeText1 = AutoRun->RcpCommaDev(sRecipeText1, false);
//	}

	String sRecipeText2 = DMCIMComm->GlassData["PPID_B"];     //  1

//	if (sRecipeText2.IsEmpty() == false)
//	{
//		sRecipeText2 = AutoRun->RcpExtraction(sRecipeText2, false);
//		sRecipeText2 = AutoRun->RcpCommaDev(sRecipeText2, false);
//	}

	if( RunData->RunData["GLASS"]["RUN_GLASS"] == "A" )	//Type_A_REAR_1
	{
	}
	{
		//cglim 20220804
//		int nJobType1 = StrToIntDef(DMCIMComm->GlassData["GLASS_TYPE_1"], 0);
//		bool bJobTypeDummy1 = (1 <= nJobType1 && nJobType1 <= 5) == false; //1~5
//		int nJobType2 = StrToIntDef(DMCIMComm->GlassData["GLASS_TYPE_2"], 0);
//		bool bJobTypeDummy2 = (1 <= nJobType2 && nJobType2 <= 5) == false; //1~5
		pnlJobTypeA->Caption	= DMCIMComm->GlassData["CST_TYPE_A"];
		pnlJobTypeB->Caption	= DMCIMComm->GlassData["CST_TYPE_B"];

		pnlCSTSeqNoA->Caption    = DMCIMComm->GlassData["LOTNO_A"];
		pnlJobSeqNoA->Caption    = DMCIMComm->GlassData["SLOTNO_A"];
		pnlGlassIDA->Caption     = DMCIMComm->GlassData["H_PANELID_A"];
		pnlPPIDA->Caption        = sRecipeText1;

		pnlCSTSeqNoB->Caption    = DMCIMComm->GlassData["LOTNO_B"];
		pnlJobSeqNoB->Caption    = DMCIMComm->GlassData["SLOTNO_B"];
		pnlGlassIDB->Caption     = DMCIMComm->GlassData["H_PANELID_B"];
		pnlPPIDB->Caption        = sRecipeText2;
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
	RunData->Save();

	// Shinsw 2024.09.03 : GED, LED Send When Last Glass Recovery
//	if( DMCIMComm->GlassData["LOTEND_A"] == "1" || DMCIMComm->GlassData["LOTEND_B"] == "1" )
	if( RunData->RunData["GLASS"]["LOT_END"] == "1" )
	{
		int ret = MessageDlg("Do you want to send LED message?", mtWarning, TMsgDlgButtons() << mbYes<<mbNo, 0);

		if( ret == mrYes )
		{
			JobDataList->Start("TCPIP_TesterGED_LED");

			LogEqp->AddLog("Send the LED When Recovery.");
		}
	}

	if( CIM_STATE.e_Machine_Mode == mmNormal )
	{
		RunMode = Mode_UnloadRecovery;

	}
	else
	{
		RunMode = Mode_Unloading;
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

void __fastcall TFrmRestartConfirm::RetestClick(String sHalfType)
{
	String Code = "";

	if( CIM_STATE.e_Machine_Mode != mmNormal )
	{
		MessageDlg("Can't this operaiton.\nNot Normal Mode State.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( DMCIMComm->Connected  == false )
	{
		MessageDlg("CIM Agent disconnected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( DMCIMComm->Connected  == false )
	{
		MessageDlg("CIM Agent Off-Line.", mtWarning, TMsgDlgButtons() << mbOK, 0);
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

	if( AutoLinear->CheckDoorOpen(Code) == false )
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = mrNo;
	ret = MessageDlg("Do you want to execute retest mode?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	if( frmManualMain  != NULL ) frmManualMain->Close();
	if( frmPPID4HeadV2 != NULL ) frmPPID4HeadV2->Close();

	if( HWCommon->Simulation == false )
	{
		LogTester->AddLog("[CMD] Network drive reconnect-----");

//		if( AutoTester->Simulation == false ) AutoTester->NetDriveConnect("Tester Connect");

		if( HWCommon->VisionPass == false )
		{
			AutoTester->NetDriveConnect("Vision Image Connect");
			AutoTester->NetDriveConnect("Vision Recipe Connect");
			// Kevin 2016.06.16 : NAS Connection & Upload Add
			// Kevin 2016.06.21 : Modify Contact Image FTP Upload -> Move to CIM
//			dmFTP2->NASConnect();
		}
		if( (AutoTester->Simulation == false) && (PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE") )
		{
//			AutoTester->NetDriveConnect("FTP Connect");
		}
	}
	// 0:Not_Exist, 1:A_Glass, 2:B_Glass, 3:Two_Glass, 4:Full_Glass, 5:NG_Glass
	if		( AutoStage->CheckGlassType() == Two_HalfGlass )	{	DMCIMComm->FireEvent("STAGE_GLASS_EXIST","O","X");	}
	else if	( AutoStage->CheckGlassType() == One_HalfGlass )	{	DMCIMComm->FireEvent("STAGE_GLASS_EXIST","X","O");	}
	else if	( AutoStage->CheckGlassType() == TwoGlass )			{	DMCIMComm->FireEvent("STAGE_GLASS_EXIST","O","O");	}

	DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");

	JobDataList->Stop("AutoRunSeq");

	RunData->RunData["RUN"]["MODE"			] = "AUTO";
	RunData->RunData["RUN"]["CONTINUE_MEA"	] = "FALSE";
	RunData->RunData["RUN"]["CURRENT_MCNT"	] = IntToStr(0);
	RunData->RunData["RUN"]["CURRENT_SCNT"	] = IntToStr(0);
	RunData->RunData["RUN"]["REMEACNT"	  	] = IntToStr(0);
	RunData->RunData["RUN"]["CURRENT_DCNT"	] = "";
	RunData->RunData["RUN"]["MMG_PPID"		] = "";

	if (sHalfType == "B")
	{
		RunData->RunData["RUN"]["CONTINUE_MEA"] = "TRUE";
		RunData->RunData["GLASS"]["RUN_GLASS"] = "B";
	}
	else
		RunData->RunData["GLASS"]["RUN_GLASS"] = "A";

	RunData->Save();

	RunMode = Mode_Recovery;
	JobDataList->Start("AutoRunSeq");

	CIM_STATE.EQPSTATE = eqsRun;
	AutoRun->MachineStatusSend();

	LogEqp->AddLog("Retest Start.");
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::sbtnRetestClick(TObject *Sender)
{
	RetestClick("AB");
}
//---------------------------------------------------------------------------


void __fastcall TFrmRestartConfirm::sbtnRetestAClick(TObject *Sender)
{
	RetestClick("A");
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::sbtnRetestBClick(TObject *Sender)
{
	RetestClick("B");
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::FormShow(TObject *Sender)
{
	DisplayGlassInfo();
	RunGlassTypeDisplay();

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

	if( CIM_STATE.e_Machine_Mode != mmNormal )
	{
		MessageDlg("Can't this operaiton.\nNot Normal Mode.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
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
			AutoTester->NetDriveConnect("Vision Image Connect");
			AutoTester->NetDriveConnect("Vision Recipe Connect");

			// Kevin 2016.06.16 : NAS Connection & Upload Add
			// Kevin 2016.06.21 : Modify Contact Image FTP Upload -> Move to CIM
//			dmFTP2->NASConnect();
		}
		if( (AutoTester->Simulation == false) && (PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE") )
		{
//			AutoTester->NetDriveConnect("FTP Connect");
		}
	}

	// 0:Not_Exist, 1:A_Glass, 2:B_Glass, 3:Two_Glass, 4:Full_Glass, 5:NG_Glass
	if( AutoStage->CheckGlassExist() == Two_HalfGlass )
	{
		DMCIMComm->FireEvent("STAGE_GLASS_EXIST","O","X");
	}
	else if( AutoStage->CheckGlassExist() == One_HalfGlass )
	{
		DMCIMComm->FireEvent("STAGE_GLASS_EXIST","X","O");
	}
	else if( AutoStage->CheckGlassExist() == TwoGlass )
	{
		DMCIMComm->FireEvent("STAGE_GLASS_EXIST","O","O");
	}

	DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");

	JobDataList->Stop("AutoRunSeq");

	RunData->RunData["RUN"]["MODE"] = "AUTO";
	RunData->RunData["RUN"]["CONTINUE_MEA"] = "TRUE";
	RunMode = Mode_Recovery;

	JobDataList->Start("AutoRunSeq");

	CIM_STATE.EQPSTATE = eqsRun;
	AutoRun->MachineStatusSend();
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

void __fastcall TFrmRestartConfirm::btnSendGEDClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to send GED message?", mtWarning, TMsgDlgButtons() << mbYes<<mbNo, 0);

	if( ret == mrYes )
	{
		JobDataList->Start("TCPIP_TesterGED");

		LogEqp->AddLog("Send the GED");
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmRestartConfirm::btnSendLEDClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to send LED message?", mtWarning, TMsgDlgButtons() << mbYes<<mbNo, 0);

	if( ret == mrYes )
	{
		JobDataList->Start("TCPIP_TesterGED_LED");

		LogEqp->AddLog("Send the GED, LED");
	}
}
//---------------------------------------------------------------------------

