//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmStageOperation.h"

#include "uCommon.h"
#include "uJobDataList.h"
#include "uHWEngineObject.h"
#include "uJobEndMessage.h"
#include "uLanguageConvertor.h" // Kevin add : Language convertor

#include <inifiles.hpp>   // INI Files
#include <memory>         // INI Files

#include "uAutoStage.h"
#include "uAutoLinear.h"

#include "uXMLRunData.h"
#include "uXMLEtcData.h"
#include "uHCComm.h"
#include "uHCSeq.h"
#include "uTLSeq.h"
#include "uTLComm.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmStageOperation *frmStageOperation;
//---------------------------------------------------------------------------
__fastcall TfrmStageOperation::TfrmStageOperation(TComponent* Owner)
	: TForm(Owner)
{
	ImageCR = new TCriticalSection;

	gbFlag_RbtArmL = false;
	gbFlag_RbtARmR = false;
	gbFlag_RbtArmL_Init = true;
	gbFlag_RbtArmR_Init = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::FormClose(TObject *Sender,
		TCloseAction &Action)
{
	tmrMonitor->Enabled = false;

	delete ImageCR;

	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::FormDestroy(TObject *Sender)
{
	frmStageOperation = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::FormResize(TObject *Sender)
{
//	String LogMsg;
//	LogMsg.sprintf(L"Left:%d, Top : %d, Width : %d, Height : %d", this->Left
//				   , this->Top , this->Width , this->Height) ;
//	this->Caption = LogMsg;
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::FormShow(TObject *Sender)
{
    String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

    this->Left   =  iniF->ReadInteger (this->Name , "LEFT"  , 0);
    this->Top    =  iniF->ReadInteger (this->Name , "TOP"   , 400);
	this->Width  =  iniF->ReadInteger (this->Name , "WIDTH" , 720  );
    this->Height =  iniF->ReadInteger (this->Name , "HEIGHT"    , 195  );

	imgStageView->Align = alClient;

	lblFL->Font->Color = clWhite;
	lblFR->Font->Color = clWhite;
	lblRL->Font->Color = clWhite;
	lblRR->Font->Color = clWhite;


	tmrMonitor->Enabled = true;

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::LoadImage(TImage* img, String Name)
{
	ImageCR->Enter();
	try
	{
	    String ImagePath = ExtractFilePath(Application->ExeName);
	    ImagePath = IncludeTrailingPathDelimiter(ImagePath);
		ImagePath += "Image\\";

	    ImagePath = ImagePath + Name;

		img->Picture->LoadFromFile(ImagePath);
	}
	__finally
	{
		ImageCR->Leave();
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_Head()
{
	_IOOnOff ret1, ret2, ret3, ret4, ret5, ret6;

	String Code;

	ret1 = AutoLinear->CheckFLHeadSafty();
	ret2 = AutoLinear->CheckFRHeadSafty();
	ret3 = AutoLinear->CheckRLHeadSafty();
	ret4 = AutoLinear->CheckRRHeadSafty();

	if( ret1 == ioOn )
	{
		if( Flag_Head[0] == false )
		{
			LoadImage(imgFL,"AvoidSensorOn.png");
			lblFL->Font->Color = clYellow;
		}
		Flag_Head[0] = true;
	}
	else
	{
		if( Flag_Head[0] == true )
		{
			LoadImage(imgFL,"AvoidSensorOff.png");
			lblFL->Font->Color = clWhite;
		}
		Flag_Head[0] = false;
	}

	if( ret2 == ioOn )
	{
		if( Flag_Head[1] == false )
		{
			LoadImage(imgFR,"AvoidSensorOn.png");
			lblFR->Font->Color = clYellow;
		}
		Flag_Head[1] = true;
	}
	else
	{
		if( Flag_Head[1] == true )
		{
			LoadImage(imgFR,"AvoidSensorOff.png");
			lblFR->Font->Color = clWhite;
		}
		Flag_Head[1] = false;
	}

	if( ret3 == ioOn )
	{
		if( Flag_Head[2] == false )
		{
			LoadImage(imgRL,"AvoidSensorOn.png");
			lblRL->Font->Color = clYellow;
		}
		Flag_Head[2] = true;
	}
	else
	{
		if( Flag_Head[2] == true )
		{
			LoadImage(imgRL,"AvoidSensorOff.png");
			lblRL->Font->Color = clWhite;
		}
		Flag_Head[2] = false;
	}

	if( ret4 == ioOn )
	{
		if( Flag_Head[3] == false )
		{
			LoadImage(imgRR,"AvoidSensorOn.png");
			lblRR->Font->Color = clYellow;
		}
		Flag_Head[3] = true;
	}
	else
	{
		if( Flag_Head[3] == true )
		{
			LoadImage(imgRR,"AvoidSensorOff.png");
			lblRR->Font->Color = clWhite;
		}
		Flag_Head[3] = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_Clamp()
{
	String Code = "";

	// Guide Push
	if( AutoStage->CheckGuidePush(Code) == true )
	{
		if( Flag_GuidePush == false )
		{
			LoadImage(imgGuidePush,"buttonOnL.png");
		}
		Flag_GuidePush = true;
	}
	else
	{
		if( Flag_GuidePush == true )
		{
			LoadImage(imgGuidePush,"buttonOffL.png");
		}
		Flag_GuidePush = false;
	}

	// Guide Pull
	if( AutoStage->CheckGuidePull(Code) == true )
	{
		if( Flag_GuidePull == false )
		{
			LoadImage(imgGuidePull,"buttonOnL.png");
		}
		Flag_GuidePull = true;
	}
	else
	{
		if( Flag_GuidePull == true )
		{
			LoadImage(imgGuidePull,"buttonOffL.png");
		}
		Flag_GuidePull = false;
	}

	// Align Push
	if( AutoStage->CheckAlignPush(Code) == true )
	{
		if( Flag_AlignPush == false )
		{
			LoadImage(imgAlignPush,"buttonOnL.png");
		}
		Flag_AlignPush = true;
	}
	else
	{
		if( Flag_AlignPush == true )
		{
			LoadImage(imgAlignPush,"buttonOffL.png");
		}
		Flag_AlignPush = false;
	}

	// Align Pull
	if( AutoStage->CheckAlignPull(Code) == true )
	{
		if( Flag_AlignPull == false )
		{
			LoadImage(imgAlignPull,"buttonOnL.png");
		}
		Flag_AlignPull = true;
	}
	else
	{
		if( Flag_AlignPull == true )
		{
			LoadImage(imgAlignPull,"buttonOffL.png");
		}
		Flag_AlignPull = false;
	}

	// Clamp Up
	if( AutoStage->CheckClampUp(Code) == true )
	{
		if( Flag_ClampUp == false )
		{
			LoadImage(imgClampUp,"buttonOnL.png");
		}
		Flag_ClampUp = true;
	}
	else
	{
		if( Flag_ClampUp == true )
		{
			LoadImage(imgClampUp,"buttonOffL.png");
		}
		Flag_ClampUp = false;
	}

	// Clamp Down
	if( AutoStage->CheckClampDown(Code) == true )
	{
		if( Flag_ClampDown == false )
		{
			LoadImage(imgClampDown,"buttonOnL.png");
		}
		Flag_ClampDown = true;
	}
	else
	{
		if( Flag_ClampDown == true )
		{
			LoadImage(imgClampDown,"buttonOffL.png");
		}
		Flag_ClampDown = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_Shutter()
{
	String Code = "";

	// Shutter Open
	if( AutoStage->CheckShutterOpen(Code) == true )
	{
		if( Flag_ShutterOpen == false )
		{
			LoadImage(imgShutterOpen,"buttonOnL.png");
		}
		Flag_ShutterOpen = true;
	}
	else
	{
		if( Flag_ShutterOpen == true )
		{
			LoadImage(imgShutterOpen,"buttonOffL.png");
		}
		Flag_ShutterOpen = false;
	}

	// Shutter Close
	if( AutoStage->CheckShutterClose(Code) == true )
	{
		if( Flag_ShutterClose == false )
		{
			LoadImage(imgShutterClose,"buttonOnL.png");
		}
		Flag_ShutterClose = true;
	}
	else
	{
		if( Flag_ShutterClose == true )
		{
			LoadImage(imgShutterClose,"buttonOffL.png");
		}
		Flag_ShutterClose = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_Stage()
{
	String Code = "";

	// Stage Push
	if( AutoStage->CheckStagePush(Code) == true )
	{
		if( Flag_StagePush == false )
		{
			LoadImage(imgStagePush,"B1_On.png");
		}
		Flag_StagePush = true;
	}
	else
	{
		if( Flag_StagePush == true )
		{
			LoadImage(imgStagePush,"B1_Off.png");
		}
		Flag_StagePush = false;
	}

	// Stage Pull
	if( AutoStage->CheckStagePull(Code) == true )
	{
		if( Flag_StagePull == false )
		{
			LoadImage(imgStagePull,"B2_On.png");
		}
		Flag_StagePull = true;
	}
	else
	{
		if( Flag_StagePull == true )
		{
			LoadImage(imgStagePull,"B2_Off.png");
		}
		Flag_StagePull = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_Vacuum()
{
	String Code = "";
	bool retVac, retOff, retBlow;

    String ImagePath = ExtractFilePath(Application->ExeName);
	ImagePath = IncludeTrailingPathDelimiter(ImagePath);

	retVac = AutoStage->CheckVacuumOn(Code);

	if( retVac == true )
	{
		if( FlagVacuumOn == false )
		{
			LoadImage(imgVacuumOn,"B6_On.png");
			lblVacuumOn->Font->Color  = clLime;
		}
		FlagVacuumOn = true;
	}
	else
	{
		if( FlagVacuumOn == true )
		{
			LoadImage(imgVacuumOn,"B6_Off.png");
			lblVacuumOn->Font->Color  = clWhite;
		}
		FlagVacuumOn = false;
	}

	retOff = AutoStage->CheckVacuumOff(Code);

	if( retOff == true )
	{
		if( FlagVacuumOff == false )
		{
			LoadImage(imgVacuumOff,"B6_On.png");
			lblVacuumOff->Font->Color = clLime;
		}
		FlagVacuumOff = true;
	}
	else
	{
		if( FlagVacuumOff == true )
		{
			LoadImage(imgVacuumOff,"B6_Off.png");
			lblVacuumOff->Font->Color = clWhite;
		}
		FlagVacuumOff = false;
	}

	retBlow = AutoStage->CheckVacuumBlow(Code);

	if( retBlow == true )
	{
		if( FlagVacuumBlow == false )
		{
			LoadImage(imgVacuumBlow,"B6_On.png");
			lblVacuumBlow->Font->Color = clLime;
		}
		FlagVacuumBlow = true;
	}
	else
	{
		if( FlagVacuumBlow == true )
		{
			LoadImage(imgVacuumBlow,"B6_Off.png");
			lblVacuumBlow->Font->Color = clWhite;
		}
		FlagVacuumBlow = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_Glass()
{
	String AngleImageName = "Glass";

	if ( AutoStage->CheckGlassExist() == true )	{	AngleImageName += "On";		}
	else                                        {	AngleImageName += "Off";	}

		 if( HWEngine->OnOff["STAGE_ANGLE_0"] 	== ioOn )	{	AngleImageName += "0.png";		}
	else if( HWEngine->OnOff["STAGE_ANGLE_90"] 	== ioOn )	{	AngleImageName += "90.png";		}
	else if( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )	{	AngleImageName += "180.png";	}
	else if( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )	{	AngleImageName += "270.png";	}
	else                                                    {	AngleImageName += "0.png";	    }

	if (OldAngleImage != AngleImageName)
	{
		LoadImage(imgGlassAngle, AngleImageName);
		OldAngleImage  = AngleImageName;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_RobotArm()
{
	bool   ret1, ret2;
	String Code;

	ret1 = HWEngine->OnOff["ROBOT_ARM_LEFT_CHECK"];
	ret2 = HWEngine->OnOff["ROBOT_ARM_RIGHT_CHECK"];

//	if (ret1  == ioOff) lblLeftArm->Font->Color = clLime ;
//	else lblLeftArm->Font->Color = clWhite ;
//	if (ret2 == ioOff) lblRightArm->Font->Color = clLime ;
//	else lblRightArm->Font->Color = clWhite;

	if( ioOff == ret1 )
	{
		if( gbFlag_RbtArmL_Init || gbFlag_RbtArmL == false )
		{
			LoadImage( imgRbtArmL, "RbtArm1_On.png");
		}
		gbFlag_RbtArmL = true;
	}
	else
	{
		if( gbFlag_RbtArmL_Init || gbFlag_RbtArmL == true )
		{
			LoadImage( imgRbtArmL, "RbtArm1_Off.png");
		}
		gbFlag_RbtArmL = false;
	}

	if( ioOff == ret2 )
	{
		if( gbFlag_RbtArmR_Init || gbFlag_RbtARmR == false )
		{
			LoadImage( imgRbtArmR, "RbtArm1_On.png");
		}
		gbFlag_RbtARmR = true;
	}
	else
	{
		if( gbFlag_RbtArmR_Init || gbFlag_RbtARmR == true )
		{
			LoadImage( imgRbtArmR, "RbtArm1_Off.png");
		}
		gbFlag_RbtARmR = false;
	}


	gbFlag_RbtArmL_Init = false;
	gbFlag_RbtArmR_Init = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_Lift()
{
	String Code = "";
	bool ret1, ret2;

	ret1 = AutoStage->CheckLiftUp(Code);

	if( ret1 == true )
	{
		if( Flag_LiftUp == false )
		{
			LoadImage(imgLiftUp,"buttonOnL.png");
		}
		Flag_LiftUp = true;
	}
	else
	{
		if( Flag_LiftUp == true )
		{
			LoadImage(imgLiftUp,"buttonOffL.png");
		}
		Flag_LiftUp = false;
	}

	ret2 = AutoStage->CheckLiftDown(Code);

	if( ret2 == true )
	{
		if( Flag_LiftDown == false )
		{
			LoadImage(imgLiftDown,"buttonOnL.png");
		}
		Flag_LiftDown = true;
	}
	else
	{
		if( Flag_LiftDown == true )
		{
			LoadImage(imgLiftDown,"buttonOffL.png");
		}
		Flag_LiftDown = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_ReadyButton()
{
	_sysJobState State;
    String ImagePath = ExtractFilePath(Application->ExeName);
	ImagePath = IncludeTrailingPathDelimiter(ImagePath);

	// Load Ready
	State = JobDataList->GetState("MakeLoadReadyPos");
	if( State == jbsRun )
	{
		if( Flag_LoadReady == false )
		{
			lblLoadPos->Font->Color = clLime;
			LoadImage(imgLoadPos,"B6_On.png");
		}
		Flag_LoadReady = true;
	}
	else
	{
		if( Flag_LoadReady == true )
		{
			lblLoadPos->Font->Color = clWindow;
			LoadImage(imgLoadPos,"B6_Off.png");
		}
		Flag_LoadReady = false;
	}

	// Test Ready
	State = JobDataList->GetState("MakeRunReadyPos");
	if( State == jbsRun )
	{
		if( Flag_TestReady == false )
		{
			lblTestPos->Font->Color = clLime;
			LoadImage(imgTestPos,"B6_On.png");
		}
		Flag_TestReady = true;
	}
	else
	{
		if( Flag_TestReady == true )
		{
			lblTestPos->Font->Color = clWindow;
			LoadImage(imgTestPos,"B6_Off.png");
		}
		Flag_TestReady = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::Display_Status_TLTS()
{
	// Shinsw 2022.10.26 : TS PV Load add.
	if( HWEngine->IOExist["FL_TS_POWER"] == true )
	{
		for( int i = 0; i < MAX_HC; i++ )
		{
			if( HCCOMM[i]->COMM_USE == false )
			{
				HCCOMM[i]->COMM_USE = true;
			}
		}

		pnl_FLTSTemp->Caption = FormatFloat("0.0", StrToFloatDef(HCCOMM[0]->Get_Value("PV"),0)/10) + " 'C";
		pnl_FRTSTemp->Caption = FormatFloat("0.0", StrToFloatDef(HCCOMM[1]->Get_Value("PV"),0)/10) + " 'C";
		pnl_RLTSTemp->Caption = FormatFloat("0.0", StrToFloatDef(HCCOMM[2]->Get_Value("PV"),0)/10) + " 'C";
		pnl_RRTSTemp->Caption = FormatFloat("0.0", StrToFloatDef(HCCOMM[3]->Get_Value("PV"),0)/10) + " 'C";

		//FR
		if( JobDataList->GetState("FL_HCMEA") == jbsRun )
		{
			if( pnl_FLTSTemp->Font->Color == clYellow )	{ pnl_FLTSTemp->Font->Color = clWhite;	}
			else                                        { pnl_FLTSTemp->Font->Color = clYellow;	}
		}
		else if( HCSeq[0]->SAFTY_CHK == true )
		{
			pnl_FLTSTemp->Font->Color = clLime;
		}
		else if( JobDataList->GetState("FL_HCMEA") == jbsNone && JobDataList->GetState("FL_HCMEASTOP") == jbsNone )
		{
			pnl_FLTSTemp->Font->Color = clWhite;
		}

		//FR
		if( JobDataList->GetState("FR_HCMEA") == jbsRun )
		{
			if( pnl_FRTSTemp->Font->Color == clYellow )	{ pnl_FRTSTemp->Font->Color = clWhite;	}
			else                                        { pnl_FRTSTemp->Font->Color = clYellow;	}
		}
		else if( HCSeq[1]->SAFTY_CHK == true )
		{
			pnl_FRTSTemp->Font->Color = clLime;
		}
		else if( JobDataList->GetState("FR_HCMEA") == jbsNone && JobDataList->GetState("FR_HCMEASTOP") == jbsNone )
		{
			pnl_FRTSTemp->Font->Color = clWhite;
		}

		//RL
		if( JobDataList->GetState("RL_HCMEA") == jbsRun )
		{
			if( pnl_RLTSTemp->Font->Color == clYellow )	{ pnl_RLTSTemp->Font->Color = clWhite;	}
			else                                        { pnl_RLTSTemp->Font->Color = clYellow;	}
		}
		else if( HCSeq[2]->SAFTY_CHK == true )
		{
			pnl_RLTSTemp->Font->Color = clLime;
		}
		else if( JobDataList->GetState("RL_HCMEA") == jbsNone && JobDataList->GetState("RL_HCMEASTOP") == jbsNone )
		{
			pnl_RLTSTemp->Font->Color = clWhite;
		}

		//RR
		if( JobDataList->GetState("RR_HCMEA") == jbsRun )
		{
			if( pnl_RRTSTemp->Font->Color == clYellow )	{ pnl_RRTSTemp->Font->Color = clWhite;	}
			else                                        { pnl_RRTSTemp->Font->Color = clYellow;	}
		}
		else if( HCSeq[3]->SAFTY_CHK == true )
		{
			pnl_RRTSTemp->Font->Color = clLime;
		}
		else if( JobDataList->GetState("RR_HCMEA") == jbsNone && JobDataList->GetState("RR_HCMEASTOP") == jbsNone )
		{
			pnl_RRTSTemp->Font->Color = clWhite;
		}
	}
	else
	{
		grbox_TSTemp->Visible = false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::tmrMonitorTimer(TObject *Sender)
{
	tmrMonitor->Enabled = false;

	Display_Status_Clamp();
	Display_Status_Glass();
	Display_Status_Head();
	Display_Status_Lift();
	Display_Status_RobotArm();
	Display_Status_Shutter();
	Display_Status_Glass();
	Display_Status_Stage();
	Display_Status_Vacuum();
	Display_Status_ReadyButton();
	Display_Status_TLTS();

	// JJangse 2018.06.11 : SemiAuto Interlock
//	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		if( Enabled ) Enabled = false;
	}
	else
	{
		if( !Enabled ) Enabled = true;
	}

	// Init
	if( RunData->RunData["RUN"]["INIT"] == "INIT" )
	{
		pnl_InitCheck->Font->Color = clLime;
	}
	else
	{
		pnl_InitCheck->Font->Color = clRed;
	}
	//Shinbh 20200716	:  Mainform	Maint Mode Button Limit
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if( HWEngine->OnOff["AUTO_MODE"] == ioOff && HWEngine->OnOff["GRIP_SW"] == ioOn && HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
		{
			imgShutterOpen->Enabled = false;
			imgShutterClose->Enabled = false;
			lblShutterOpen->Enabled = false;
			lblShutterClose->Enabled = false;

			imgStagePull->Enabled = false;
			imgStagePush->Enabled = false;
			lblStagePull->Enabled = false;
			lblStagePush->Enabled = false;

			imgTestPos->Enabled = false;
			lblTestPos->Enabled = false;
			imgLoadPos->Enabled = false;
			lblLoadPos->Enabled = false;

			imgLiftUp->Enabled = false;
			lblLiftUp->Enabled = false;
			imgLiftDown->Enabled = false;
			lblLiftDown->Enabled = false;
		}
		else
		{
			imgShutterOpen->Enabled = true;
			imgShutterClose->Enabled = true;
			lblShutterOpen->Enabled = true;
			lblShutterClose->Enabled = true;

			imgStagePull->Enabled = true;
			imgStagePush->Enabled = true;
			lblStagePull->Enabled = true;
			lblStagePush->Enabled = true;

			imgTestPos->Enabled = true;
			lblTestPos->Enabled = true;
			imgLoadPos->Enabled = true;
			lblLoadPos->Enabled = true;

			imgLiftUp->Enabled = true;
			lblLiftUp->Enabled = true;
			imgLiftDown->Enabled = true;
			lblLiftDown->Enabled = true;
		}
	}
	if( HWEngine->OnOff["GRIP_SW"] == ioOn )
	{
    	pnlGrip->Font->Color = clLime;
	}
	else
	{
        pnlGrip->Font->Color = clRed;
    }


	tmrMonitor->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgAlignPushClick(TObject *Sender)
{
	String code = "";

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Conatct Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card P-Limit Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( AutoStage->CheckLinearSafePos1(code) == false )
	{
		MessageDlg("Check Linear Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

//	if( AutoStage->CheckVacuumBlow(code) == false )
//	{
//		MessageDlg("Please try again after executing Vacumm blow", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	if( AutoStage->CheckClampUp(code) == false )
	{
		MessageDlg("Please try again after executing clamp up", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("AlignPush") != jbsRun)
	{
		JobDataList->Start("AlignPush");
		JobEndCheck->AddMsg("AlignPush", "Align Clamp push finished");
	}
	else
	{
		MessageDlg("Align Push is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgAlignPullClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String code = "";

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Conatct Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card P-Limit Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( AutoStage->CheckLinearSafePos1(code) == false )
	{
		MessageDlg(" Check Loading Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("AlignPull") != jbsRun)
	{
		JobDataList->Start("AlignPull");
	}
	else
	{
	   MessageDlg("Align Pull is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgGuidePushClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String code = "";

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Conatct Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card P-Limit Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( AutoStage->CheckLinearSafePos1(code) == false )
	{
		MessageDlg("Check Linear Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckVacuumBlow(code) == false )
	{
		MessageDlg("Check Vacuum Blow Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampUp(code) == false )
	{
		MessageDlg("Check Clamp Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("GuidePush") != jbsRun)
	{
		JobDataList->Start("GuidePush");
		JobEndCheck->AddMsg("GuidePull", "Guide push finished");
	}
	else
	{
		MessageDlg("Guide push is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgClampDownClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String code = "";

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Conatct Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card P-Limit Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( AutoStage->CheckGuidePull(code) == false )
	{
		MessageDlg(" Check Clamp Pull Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckAlignPull(code) == false )
	{
		MessageDlg(" Check Clamp Pull Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("ClampDown") != jbsRun)
	{
		JobDataList->Start("ClampDown");
		JobEndCheck->AddMsg("ClampDown", "Clamp down finished");
	}
	else
	{
		MessageDlg("Clamp Down is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgGuidePullClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String code = "";

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Conatct Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card P-Limit Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( AutoStage->CheckLinearSafePos1(code) == false )
	{
		MessageDlg("Check Linear Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("GuidePull") != jbsRun)
	{
        JobDataList->Start("GuidePull");
    }
	else
	{
	   MessageDlg("Guide Pull is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgClampUpClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String code = "";

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Conatct Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card P-Limit Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( AutoStage->CheckLinearSafePos1(code) == false && AutoStage->CheckLinearSafePos2(code) == false )
	{
		MessageDlg("Check Linear Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGuidePull(code) == false )
	{
		MessageDlg(" Check Clamp Pull Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckAlignPull(code) == false )
	{
		MessageDlg(" Check Clamp Pull Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("ClampUp") != jbsRun)
	{
		JobDataList->Start("ClampUp");
		JobEndCheck->AddMsg("ClampUp", "Clamp up finished");
	}
	else
	{
		MessageDlg("Clamp Up is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgShutterOpenClick(TObject *Sender)
{
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff
		&& HWEngine->OnOff["GRIP_SW"] 	== ioOff
		&& HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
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

	// Kevin Add 2016.03.15 : Do not allow to open door when shutter open.
	String sCode = "";
	if( AutoLinear->CheckDoorOpen(sCode) == false )
	{
		MessageDlg("Door is Open.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

//	if (IndexCtrl->EQP_Recv_Able() == ON  )
//	{
//		MessageDlg("Indexer Interface signal ON(EQP Receive Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//
//	}
//
//	if (IndexCtrl->IDX_Recv_Able() == ON )
//	{
//		MessageDlg("Indexer Interface signal ON(Indexer Send Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	String code = "";

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("ShutterOpen") != jbsRun)
	{
		JobDataList->Start("ShutterOpen");
		JobEndCheck->AddMsg("ShutterOpen", "Shutter Open finished");
	}
	else
	{
	   MessageDlg("Shutter Open is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgShutterCloseClick(TObject *Sender)
{
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff
		&& HWEngine->OnOff["GRIP_SW"] 	== ioOff
		&& HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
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
//	if (IndexCtrl->EQP_Recv_Able() == ON  )
//	{
//		MessageDlg("Indexer Interface signal ON(EQP Receive Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//
//	}
//
//	if (IndexCtrl->IDX_Recv_Able() == ON )
//	{
//		MessageDlg("Indexer Interface signal ON(Indexer Send Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	String code = "";

	if( AutoStage->CheckRobotArmIn(code) == true )
	{
		MessageDlg(" Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("ShutterClose") != jbsRun)
	{
		JobDataList->Start("ShutterClose");
		JobEndCheck->AddMsg("ShutterClose", "Shutter Close finished");
	}
	else
	{
	   MessageDlg("Shutter Close is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgVacuumOnClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("VacuumOn") != jbsRun)
	{
		JobDataList->Start("VacuumOn");
		JobEndCheck->AddMsg("VacuumOn", "Vacuum On finished");
	}
	else
	{
	   MessageDlg("Vacuum On is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgVacuumOffClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("VacuumOff") != jbsRun)
	{
		JobDataList->Start("VacuumOff");
		JobEndCheck->AddMsg("VacuumOff", "Vacuum Off finished");
	}
	else
	{
	   MessageDlg("Vacuum Off is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgVacuumBlowClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	String Code = "";

	bool retVacBlow = AutoStage->CheckVacuumBlow(Code);

	if( retVacBlow == true )
	{
		if( JobDataList->GetState("VacuumBlowOff") != jbsRun )
		{
			JobDataList->Start("VacuumBlowOff");
        	JobEndCheck->AddMsg("VacuumBlowOff", "VacuumBlow Off finished");
		}
        else
		{
		   MessageDlg("Vacuum Blow Off is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
		}
	}
	else
	{
		if( JobDataList->GetState("VacuumBlowOn") != jbsRun )
		{
			JobDataList->Start("VacuumBlowOn");
			JobEndCheck->AddMsg("VacuumBlowOn", "VacuumBlow On finished");
		}
		else
        {
		   MessageDlg("Vacuum Blow On is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgStagePushClick(TObject *Sender)
{
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff
		&& HWEngine->OnOff["GRIP_SW"] 	== ioOff
		&& HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}

//	if (IndexCtrl->EQP_Recv_Able() == ON  )
//	{
//		MessageDlg("Indexer Interface signal ON(EQP Receive Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//
//	}
//
//	if (IndexCtrl->IDX_Recv_Able() == ON )
//	{
//		MessageDlg("Indexer Interface signal ON(Indexer Send Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String code = "";

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Conatct Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card P-Limit error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLiftDown(code) == false )
	{
		MessageDlg("Check lift pin down error", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(code) == true )
	{
		MessageDlg("Check Robot Arm error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(code) == false ||
		AutoStage->CheckGuidePull(code) == false || AutoStage->CheckAlignPull(code) == false )
	{
		MessageDlg("Clamp Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOff )
	{
		MessageDlg("Please check stage index angle.\nDegree 0 is available.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLinearSafePos1(code) == false && AutoStage->CheckLinearSafePos2(code) == false )
	{
		MessageDlg("Check Linear Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if (AutoLinear->CheckDoorOpen(code) == false && IsDebuggerPresent() == false)
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("MoveToLoadingPos") != jbsRun)
	{
		JobDataList->Start("MoveToLoadingPos");
		JobEndCheck->AddMsg("MoveToLoadingPos", "Move to load position finished");
	}
	else
	{
	   MessageDlg("Move to load position is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgStagePullClick(TObject *Sender)
{
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff
		&& HWEngine->OnOff["GRIP_SW"] 	== ioOff
		&& HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}

//	if (IndexCtrl->EQP_Recv_Able() == ON  )
//	{
//		MessageDlg("Indexer Interface signal ON(EQP Receive Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//
//	}
//
//	if (IndexCtrl->IDX_Recv_Able() == ON )
//	{
//		MessageDlg("Indexer Interface signal ON(Indexer Send Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String code = "";

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Conatct Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card P-Limit error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLiftDown(code) == false )
	{
		MessageDlg("Check lift pin down error", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(code) == true )
	{
		MessageDlg("Check Robot Arm error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(code) == false ||
		AutoStage->CheckGuidePull(code) == false || AutoStage->CheckAlignPull(code) == false )
	{
		MessageDlg("Clamp Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLinearSafePos1(code) == false && AutoStage->CheckLinearSafePos2(code) == false )
	{
		MessageDlg("Check Linear Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOff )
	{
		MessageDlg("Please check stage index angle.\nDegree 0 is available.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if (AutoLinear->CheckDoorOpen(code) == false && IsDebuggerPresent() == false)
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if (JobDataList->GetState("MoveToTestingPos") != jbsRun)
	{
		JobDataList->Start("MoveToTestingPos");
		JobEndCheck->AddMsg("MoveToTestingPos", "Move to Test position finished");
	}
	else
	{
	   MessageDlg("Move to Test position is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgLiftUpClick(TObject *Sender)
{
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
	String Code = "";

//	if (IndexCtrl->EQP_Recv_Able() == ON  )
//	{
//		MessageDlg("Indexer Interface signal ON(EQP Receive Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//
//	}
//
//	if (IndexCtrl->IDX_Recv_Able() == ON )
//	{
//		MessageDlg("Indexer Interface signal ON(Indexer Send Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	// Kevin modify 2014.04.03 : Loading / Unloading Position change
	if( AutoStage->CheckLoadingPos(Code) == false )
	{
		MessageDlg(" Check Stage Loading Position!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOff )
	{
		MessageDlg("Please check stage index angle.\nDegree 0 is available.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGuidePull(Code) == false )
	{
		MessageDlg(" Check Clamp Pull Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg(" Check Clamp Pull Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}


    int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("LiftUp") != jbsRun )
	{
		JobDataList->Start("LiftUp");
		JobEndCheck->AddMsg("LiftUp", "LiftUp finished");
	}
	else
	{
		MessageDlg("Lift Up is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgLiftDownClick(TObject *Sender)
{
	int Ret = 0;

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
	String Code = "";

//	if (IndexCtrl->EQP_Recv_Able() == ON  )
//	{
//		MessageDlg("Indexer Interface signal ON(EQP Receive Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//
//	}
//
//	if (IndexCtrl->IDX_Recv_Able() == ON )
//	{
//		MessageDlg("Indexer Interface signal ON(Indexer Send Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	// Kevin modify 2014.04.03 : Loading / Unloading Position change
	if( AutoStage->CheckLoadingPos(Code) == false )
	{
		MessageDlg(" Check Stage Loading Position!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		MessageDlg(" Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGuidePull(Code) == false )
	{
		MessageDlg(" Check Clamp Pull Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckAlignPull(Code) == false )
	{
		MessageDlg(" Check Clamp Pull Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckGlassExist() == true )
	{
		Ret = MessageDlg("Do you want Half Clamp Down before Lift Down?\n\nYes : Half Clamp Down    No : Half Clamp Up", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
		if( Ret == mrYes )
		{
			JobDataList->Start("ClampDown_Half");
		}
	}

	Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("LiftDown") != jbsRun )
	{
		JobDataList->Start("LiftDown");
		JobEndCheck->AddMsg("LiftDown", "LiftDown finished");
	}
	else
	{
		MessageDlg("Lift Down is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgTestPosClick(TObject *Sender)
{

	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

//	if (IndexCtrl->EQP_Recv_Able() == ON  )
//	{
//		MessageDlg("Indexer Interface signal ON(EQP Receive Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//
//	}
//
//	if (IndexCtrl->IDX_Recv_Able() == ON )
//	{
//		MessageDlg("Indexer Interface signal ON(Indexer Send Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

    int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	String Code = "";

	if( AutoStage->CheckLinearSafePos1(Code) == false && AutoStage->CheckLinearSafePos2(Code) == false )
	{
		MessageDlg("Check Linear Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOff )
	{
		MessageDlg("Please check stage index angle.\nDegree 0 is available.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if (AutoLinear->CheckDoorOpen(Code) == false && IsDebuggerPresent() == false)
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( JobDataList->GetState("MakeRunReadyPos") != jbsRun )
	{
		JobDataList->Start("MakeRunReadyPos");
		JobEndCheck->AddMsg("MakeRunReadyPos", "MakeRunReadyPos finished");
	}
	else
	{
		MessageDlg("Run Ready is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgLoadPosClick(TObject *Sender)
{
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
	{
		if(HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			MessageDlg("Warning! Maint Mode Check!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;

		}
	}
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

//	if (IndexCtrl->EQP_Recv_Able() == ON  )
//	{
//		MessageDlg("Indexer Interface signal ON(EQP Receive Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//
//	}
//
//	if (IndexCtrl->IDX_Recv_Able() == ON )
//	{
//		MessageDlg("Indexer Interface signal ON(Indexer Send Able)", mtWarning, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	String Code = "";

	if( AutoStage->CheckLinearSafePos1(Code) == false && AutoStage->CheckLinearSafePos2(Code) == false )
	{
		MessageDlg("Check Linear Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLiftDown(Code) == false )
	{
		MessageDlg("Please check Lift pin.\nWhen Lift pin down is available.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if (AutoLinear->CheckDoorOpen(Code) == false && IsDebuggerPresent() == false )
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( JobDataList->GetState("MakeLoadReadyPos") != jbsRun )
	{
		JobDataList->Start("MakeLoadReadyPos");
		JobEndCheck->AddMsg("MakeLoadReadyPos", "MakeLoadReadyPos finished");
	}
	else
	{
		MessageDlg("Make Load Ready Position is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgPreAlignClick(TObject *Sender)
{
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
	String code = "";

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Conatct Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card P-Limit Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLinearSafePos1(code) == false )
	{
		MessageDlg("Check Linear Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLiftDown(code) == false )
	{
		MessageDlg("Check Lift Safety Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Are you sure to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (Ret != mrYes) return;

	if (JobDataList->GetState("PreAlign") != jbsRun)
	{
		JobDataList->Start("PreAlign");
		JobEndCheck->AddMsg("PreAlign", "PreAlign finished");

	}
	else
	{
		MessageDlg("Pre-Align is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageOperation::imgDebugInitClick(TObject *Sender)
{
	if( IsDebuggerPresent() == true )
	{
	    if( RunData->RunData["RUN"]["INIT"] != "INIT" )
	    {
	    	RunData->RunData["RUN"]["INIT"] = "INIT";
	    }
	    else
		{
	    	RunData->RunData["RUN"]["INIT"] = "NONE";
		}
	}
}
//---------------------------------------------------------------------------

