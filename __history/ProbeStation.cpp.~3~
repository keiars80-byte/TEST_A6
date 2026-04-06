//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include <tchar.h>

#include "uFrmSplash.h"
//---------------------------------------------------------------------------
USEFORM("UI\IO\uFrmIOControl.cpp", FrmIOControl);
USEFORM("UI\IO\uFrmIOBoardParent.cpp", FrmIOBoardParent);
USEFORM("UI\IO\uFrmIOBoard.cpp", FrmIOBoard);
USEFORM("UI\PPIDV2\uFrmPPID4HeadV2.cpp", frmPPID4HeadV2);
USEFORM("UI\IO\uFrmIOScanAll.cpp", FrmIOScanAll);
USEFORM("UI\IO\uFrmIORemove.cpp", FrmIORemove);
USEFORM("UI\IO\uFrmIOAdd.cpp", FrmIOAdd);
USEFORM("UI\about.cpp", AboutBox);
USEFORM("ufrmMain.cpp", MainForm);
USEFORM("UI\ufmBL.cpp", fmBL); /* TFrame: File Type */
USEFORM("UI\uFrmAlarm_CSOT.cpp", FrmAlarmCSOT);
USEFORM("UI\uFrmAlarmList.cpp", frmAlarmList);
USEFORM("UI\uFramePinMotor.cpp", fmPinMotor); /* TFrame: File Type */
USEFORM("UI\ufrmBLCalibration.cpp", frmBLCalibration);
USEFORM("UI\uFrmAutoRun.cpp", frmAutoRun);
USEFORM("UI\uFrmAlignControl.cpp", frmAlignControl);
USEFORM("UI\uFmHeadObject.cpp", fmHeadObject); /* TFrame: File Type */
USEFORM("UI\ufmHC.cpp", fmHC); /* TFrame: File Type */
USEFORM("UI\ufmBLMea.cpp", fmBLMea); /* TFrame: File Type */
USEFORM("UI\uFmTL.cpp", fmTL); /* TFrame: File Type */
USEFORM("UI\uFmTemp.cpp", FmTempHumi); /* TFrame: File Type */
USEFORM("UI\uFmJogStageObject.cpp", fmJogStageObject); /* TFrame: File Type */
USEFORM("UI\uFrmBoxTemp.cpp", frmBoxTemp);
USEFORM("UI\uFrmSplash.cpp", frmSplash);
USEFORM("UI\uFrmSpeedData.cpp", frmSpeedData);
USEFORM("UI\uFrmSensorStatus.cpp", frmSensorStatus);
USEFORM("UI\uFrmStageRoughness.cpp", FrmStageRough);
USEFORM("UI\uFrmStageOperation.cpp", frmStageOperation);
USEFORM("UI\uFrmStageNavigator.cpp", frmStageNavigator);
USEFORM("UI\uFrmRepeatTest.cpp", FrmRepeatTest);
USEFORM("UI\ufrmPPID_UPDATE.cpp", frmPPIDUpdate);
USEFORM("UI\uFrmPosData.cpp", frmPosData);
USEFORM("UI\uFrmScrap.cpp", frmScrap);
USEFORM("UI\uFrmRunData.cpp", frmRunData);
USEFORM("UI\uFrmRestartConfirm_TSP.cpp", FrmRestartConfirm);
USEFORM("UI\uFrmStartOption.cpp", FrmStartOption);
USEFORM("UI\uFrmView.cpp", frmView);
USEFORM("UI\uFrmVCRReadingFail.cpp", FrmVCRReadingFail);
USEFORM("UI\uFrmVCRMismatch.cpp", FrmVCRMismatch);
USEFORM("UI\uFrmWarning.cpp", frmWarning);
USEFORM("UI\uFrmVisionControl.cpp", frmVisionControl);
USEFORM("UI\uFrmTimeData.cpp", frmTimeData);
USEFORM("UI\uFrmTesterFDC.cpp", FrmTesterFDC);
USEFORM("UI\uFrmTesterControl.cpp", frmTesterControl);
USEFORM("UI\uFrmVCRKeyIn.cpp", FrmVCRKeyIn);
USEFORM("UI\ufrmUserManager.cpp", frmUserManager);
USEFORM("UI\uFrmTipCleaning2.cpp", frmTipCleaning2);
USEFORM("UI\uFrmPM_KR.cpp", frmPM_KR);
USEFORM("UI\ufrmFTPTest.cpp", frmFTPTest);
USEFORM("UI\uFrmFM_Keymsg.cpp", frmPMKeyMsg);
USEFORM("UI\uFrmFDCListViewer.cpp", FrmFDCList);
USEFORM("UI\uFrmInitialize.cpp", frmInitialize);
USEFORM("UI\uFrmGoldPlate.cpp", frmGoldenPlate);
USEFORM("UI\uFrmGlassDataChange.cpp", FrmGlassDataChange);
USEFORM("UI\uFrmDCMotor.cpp", FrmDCMotor);
USEFORM("UI\uFrmCycleTest.cpp", frmCycleTest);
USEFORM("UI\ufrmClampSensor.cpp", frmClampIOMap);
USEFORM("UI\uFrmEtcStatus.cpp", frmEtcStatus);
USEFORM("UI\uFrmEtcData.cpp", frmEtcData);
USEFORM("UI\ufrmEcsSimul.cpp", frmECSSimul);
USEFORM("UI\uFrmJobControl.cpp", FrmJobControl);
USEFORM("UI\uFrmPinStatus.cpp", FrmPinStatus);
USEFORM("UI\uFrmManualMain.cpp", frmManualMain);
USEFORM("UI\uFrmMaintModeChange.cpp", frmModeChange);
USEFORM("UI\uFrmPMCodeSelect.cpp", FrmPMCodeSelect);
USEFORM("UI\uFrmPM.cpp", FrmPM);
USEFORM("UI\uFrmPLCMap_History.cpp", frmPLCMap_History);
USEFORM("UI\uFrmLock.cpp", frmLock);
USEFORM("UI\uFrmLanguageConvertor.cpp", frmLanguageConvertor);
USEFORM("UI\uFrmJobMonitor.cpp", FrmJobMonitor);
USEFORM("UI\ufrmLostGlass.cpp", frmLostGlass);
USEFORM("UI\uFrmLogView.cpp", FrmLogView);
USEFORM("UI\uFrmLogIn.cpp", frmLogIn);
USEFORM("Base\MCC\dm_MCC.cpp", dmMCC); /* TDataModule: File Type */
USEFORM("Base\FDC\dm_FDC.cpp", dmFDC); /* TDataModule: File Type */
USEFORM("Communication\FTP\uDMFTP2.cpp", dmFTP2); /* TDataModule: File Type */
USEFORM("Communication\CIM\uDMCIMComm.cpp", DMCIMComm); /* TDataModule: File Type */
USEFORM("CHILDWIN.CPP", MDIChild);
//---------------------------------------------------------------------------
int WINAPI _tWinMain(HINSTANCE, HINSTANCE, LPTSTR, int)
{
	try
	{
		CreateMutex(NULL,TRUE,L"PROBE STATION");

		if(GetLastError()== ERROR_ALREADY_EXISTS)
		{
			MessageDlg("Program is already running!", mtError, TMsgDlgButtons() << mbOK, 0);
    		return (1);
		}

		Application->Initialize();

		frmSplash = new TfrmSplash(NULL, splLoadProgram);
		if (IsDebuggerPresent() == true)
		{
			frmSplash->Position = poDesigned;
        }

		bool ret = frmSplash->ShowModal();

		if( NULL != frmSplash )
		{
			delete frmSplash;
			frmSplash = NULL;
		}

		if( ret == mrCancel )
		{
			Application->Terminate();
			return 0;
		}

		Application->MainFormOnTaskBar = true;
		Application->CreateForm(__classid(TMainForm), &MainForm);
		Application->CreateForm(__classid(TfrmClampIOMap), &frmClampIOMap);
		Application->CreateForm(__classid(TFrmRestartConfirm), &FrmRestartConfirm);
		Application->Run();
	}
	catch (Exception &exception)
	{
		Application->ShowException(&exception);
	}
	catch (...)
	{
		try
		{
			throw Exception("");
		}
		catch (Exception &exception)
		{
			Application->ShowException(&exception);
		}
	}
	return 0;
}
//---------------------------------------------------------------------------
