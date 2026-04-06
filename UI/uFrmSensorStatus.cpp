//---------------------------------------------------------------------------

#include <vcl.h>

#include <memory>         // INI Files
#include <inifiles.hpp>   // INI Files
#include "uCommon.h"
#pragma hdrstop

#include "uFrmSensorStatus.h"
#include "uHWEngineObject.h"
#include "uXMLEtcData.h"
#include "uXMLRunData.h"
#include "uXMLAlarmDataList.h"
#include "uAutoEvent.h"

#include "uHCSeq.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor
#include "uHCComm.h"

#include "uBLSeq.h"
#include "uBLMeaComm.h"

// JJangse 14.12.10 : Add Etc State Window
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "uFmTemp"
#pragma resource "*.dfm"
TfrmSensorStatus *frmSensorStatus;
//---------------------------------------------------------------------------
__fastcall TfrmSensorStatus::TfrmSensorStatus(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TfrmSensorStatus::FormResize(TObject *Sender)
{
    String LogMsg;
    LogMsg.sprintf(L"Left:%d, Top : %d, Width : %d, Height : %d", this->Left
                   , this->Top , this->Width , this->Height) ;
	this->Caption = LogMsg;
}
//---------------------------------------------------------------------------

void __fastcall TfrmSensorStatus::FormShow(TObject *Sender)
{
    String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

    this->Left   =  iniF->ReadInteger (this->Name , "LEFT"  , 0);
    this->Top    =  iniF->ReadInteger (this->Name , "TOP"   , 400);
    this->Width  =  iniF->ReadInteger (this->Name , "WIDTH" , 720  );
    this->Height =  iniF->ReadInteger (this->Name , "HEIGHT"    , 195  );

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;

	if( Version.EQP_TYPE == 2 )
	{
		lbl_GlassExist1->Caption = "Lift Glass Exist Sensor1(X083)";
		lbl_GlassExist3->Caption = "Lift Glass Exist Sensor2(X084)";

		shp_GlassExisLift1->Visible = false;
		shp_GlassExisLift2->Visible = false;
		lbl_GlassExisLift1->Visible = false;
		lbl_GlassExisLift2->Visible = false;

		shp_GlassExist2->Visible = false;
		shp_GlassExist4->Visible = false;
		lbl_GlassExist2->Visible = false;
		lbl_GlassExist4->Visible = false;
	}
	FmTempHumi1->Init(1);
	FmTempHumi2->Init(2);
	FmTempHumi3->Init(3);
	FmTempHumi4->Init(4);
	tmr_ETCState->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmSensorStatus::FormCloseQuery(TObject *Sender, bool &CanClose)
{
//
}
//---------------------------------------------------------------------------

void __fastcall TfrmSensorStatus::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmr_ETCState->Enabled = false;
	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmSensorStatus::FormDestroy(TObject *Sender)
{
	frmSensorStatus = NULL;
}
//---------------------------------------------------------------------------

bool TfrmSensorStatus::IOView(String IOName, TObject* obj, int ObjType, int TrueColor, int FalseColor)
{
	TPanel* pnl;
	TShape* shp;

	if( HWEngine->IOExist[IOName] == false ) return false;

	bool chk = HWEngine->OnOff[IOName];

	if( ObjType == 0 )
	{
		pnl = dynamic_cast<TPanel*>(obj);
		if( chk == true) pnl->Color = TrueColor;
		else			 pnl->Color = FalseColor;
    }
	else if( ObjType == 1 )
	{
		shp = dynamic_cast<TShape*>(obj);
		if( chk == true) shp->Brush->Color = TrueColor;
		else			 shp->Brush->Color = FalseColor;
	}

	return true;
}


void __fastcall TfrmSensorStatus::tmr_ETCStateTimer(TObject *Sender)
{
	tmr_ETCState->Enabled = false;

	AnsiString fData = "";

	_IOOnOff chk, chk1;

	chk = HWEngine->OnOff["AUTO_MODE"];
	if( chk == true )
	{
		pnl_AutoMode->Caption = "AUTO_MODE";
	}
	else
	{
		pnl_AutoMode->Caption = "MAINT_MODE";
	}
	//-----------------------------------------------

//	if( BL_MEACOMM[0]->CTRL->Name == "YLC101" )
//	{
//		if( BLSeq->SELECT_ILLLU == 0 )
//		{
//			double tmpFR = StrToFloatDef(BL_MEACOMM[0]->Get_Value("SENSOR"),0);
//			int    bitFR = StrToIntDef(BL_MEACOMM[0]->Get_Value("BIT"),0);
//
//			double retFR = BLSeq->T10_MAP_DATA[tmpFR][bitFR];
//
//			pnlFRIlluminance->Caption = FormatFloat("0.0", retFR);
//			BLSeq->SELECT_ILLLU = 1;
//		}
//		else if( BLSeq->SELECT_ILLLU == 1 )
//		{
//			double tmpRL = StrToFloatDef(BL_MEACOMM[1]->Get_Value("SENSOR"),0);
//			int    bitRL = StrToIntDef(BL_MEACOMM[1]->Get_Value("BIT"),0);
//
//			double retRL = BLSeq->T10_MAP_DATA[tmpRL][bitRL];
//
//			pnlRLIlluminance->Caption = FormatFloat("0.0", retRL);
//			BLSeq->SELECT_ILLLU = 0;
//        }
//	}

	if( RunData->RunData["RUN"]["INIT"] == "INIT" )
	{
		pnl_InitCheck->Font->Color = clLime;
	}
	else
	{
		pnl_InitCheck->Font->Color = clRed;
	}
	//-----------------------------------------------

	chk = HWEngine->OnOff["SHUTTER_OPEN_CHECK"];
	chk1 = HWEngine->OnOff["SHUTTER_CLOSE_CHECK"];
	if( chk == true && chk1 == false)
	{
		pnl_Shutter->Color = clLime;
		pnl_Shutter->Caption = "Shutter Open (X020)";
	}
	else if( chk == false && chk1 == true)
	{
		pnl_Shutter->Color = clLime;
		pnl_Shutter->Caption = "Shutter Close (X021)";
	}
	else
	{
		pnl_Shutter->Color = clWindow;
		pnl_Shutter->Caption = "Shutter Run...";
    }

	bool ret;
	ret = HWEngine->EdgeGet("FRONT_LEFT_PROBER", 3);
	if( ret == true )	{ pnlFL_Edge->Color = clRed;	}
	else                { pnlFL_Edge->Color = clLime;	}
	ret = HWEngine->EdgeGet("FRONT_RIGHT_PROBER", 3);
	if( ret == true )	{ pnlFR_Edge->Color = clRed;	}
	else                { pnlFR_Edge->Color = clLime;	}
	ret = HWEngine->EdgeGet("REAR_LEFT_PROBER", 3);
	if( ret == true )	{ pnlRL_Edge->Color = clRed;	}
	else                { pnlRL_Edge->Color = clLime;	}
	ret = HWEngine->EdgeGet("REAR_RIGHT_PROBER", 3);
	if( ret == true )	{ pnlRR_Edge->Color = clRed;	}
	else                { pnlRR_Edge->Color = clLime;	}

	IOView("VAC1_LIMIT",pnl_VAC1,0,clLime,clRed);
	IOView("VAC2_LIMIT",pnl_VAC2,0,clLime,clRed);
	IOView("VAC3_LIMIT",pnl_VAC3,0,clLime,clRed);
	IOView("VAC4_LIMIT",pnl_VAC4,0,clLime,clRed);
	IOView("CDA1_LIMIT",pnl_CDA1,0,clLime,clRed);
	IOView("CDA2_LIMIT",pnl_CDA2,0,clLime,clRed);

//	IOView("ION1_SAFE",pnl_Ionizer1,0,clLime,clRed);
//	IOView("ION2_SAFE",pnl_Ionizer2,0,clLime,clRed);
//	IOView("ION3_SAFE",pnl_Ionizer3,0,clLime,clRed);
	IOView("VIS_SAFE",pnl_VIS,0,clLime,clRed);

	IOView("AIR_FLOW_LIMIT_FL",pnl_AirFlowLimitFL,0,clLime,clRed);
	IOView("AIR_FLOW_LIMIT_FR",pnl_AirFlowLimitFR,0,clLime,clRed);
	IOView("AIR_FLOW_LIMIT_RL",pnl_AirFlowLimitRL,0,clLime,clRed);
	IOView("AIR_FLOW_LIMIT_RR",pnl_AirFlowLimitRR,0,clLime,clRed);
	IOView("EFU_ALARM",pnl_EFU,0,clRed,clLime);
	IOView("ROBOT_ARM_LEFT_CHECK",pnl_RobotArmL,0,clLime,clRed);
	IOView("ROBOT_ARM_RIGHT_CHECK",pnl_RobotArmR,0,clLime,clRed);
	IOView("STAGE_LOADING_CHECK",pnl_StageLoad,0,clLime,clRed);
	IOView("STAGE_WORK_CHECK",pnl_StageWork,0,clLime,clRed);
	IOView("ISOLATOR_UP_CHECK_1",pnl_VISRLUp,0,clRed,clLime);
	IOView("ISOLATOR_UP_CHECK_2",pnl_VISFLUp,0,clRed,clLime);
	IOView("ISOLATOR_UP_CHECK_3",pnl_VISFRUp,0,clRed,clLime);
	IOView("ISOLATOR_UP_CHECK_4",pnl_VISRRUp,0,clRed,clLime);
	IOView("ISOLATOR_DOWN_CHECK_1",pnl_VISRLDown,0,clRed,clLime);
	IOView("ISOLATOR_DOWN_CHECK_2",pnl_VISFLDown,0,clRed,clLime);
	IOView("ISOLATOR_DOWN_CHECK_3",pnl_VISFRDown,0,clRed,clLime);
	IOView("ISOLATOR_DOWN_CHECK_4",pnl_VISRRDown,0,clRed,clLime);
	IOView("EMO_OP_TABLE",pnl_OEMS,0,clRed,clLime);
	IOView("EMO_LEFT_LEFT",pnl_LLEMS,0,clRed,clLime);
	IOView("EMO_LEFT_RIGHT",pnl_LREMS,0,clRed,clLime);
	IOView("EMO_FRONT_LEFT",pnl_FLEMS,0,clRed,clLime);
	IOView("EMO_FRONT_RIGHT",pnl_FREMS,0,clRed,clLime);
	IOView("EMO_RIGHT_LEFT",pnl_RLEMS,0,clRed,clLime);
	IOView("EMO_RIGHT_RIGHT",pnl_RREMS,0,clRed,clLime);
	IOView("EMO_INSIDE_FL",pnl_INFLEMS,0,clRed,clLime);
	IOView("EMO_INSIDE_FR",pnl_INFREMS,0,clRed,clLime);
	IOView("EMO_INSIDE_L",pnl_INLEMS,0,clRed,clLime);
	IOView("EMO_INSIDE_R",pnl_INREMS,0,clRed,clLime);
	IOView("ELEC_BOX_OUTSIDE_EMS",pnl_EBOX_OUT_EMS,0,clRed,clLime);
	IOView("ELEC_BOX_INSIDE_EMS_R",pnl_EBOX_IN_R_EMS,0,clRed,clLime);
	IOView("ELEC_BOX_INSIDE_EMS_L",pnl_EBOX_IN_L_EMS,0,clRed,clLime);
	pnl_FrontLeftDoor->Color = clLime;
	IOView("FR_DOOR",pnl_FrontRightDoor,0,clRed,clLime);
	IOView("FL_WINDOW",pnl_FrontLeftWindow,0,clLime,clRed);
	IOView("FR_WINDOW",pnl_FrontRightWindow,0,clLime,clRed);
	IOView("DOOR_BOTTOM_F",pnlBot_Door_F,0,clLime,clRed);
	IOView("DOOR_BOTTOM_L",pnlBot_Door_L,0,clLime,clRed);
	IOView("DOOR_BOTTOM_R",pnlBot_Door_R,0,clLime,clRed);
//	IOView("DOOR_BOTTOM_RC_L",pnlBot_Door_RL,0,clLime,clRed);
//	IOView("DOOR_BOTTOM_RC_R",pnlBot_Door_RCR,0,clLime,clRed);
//	IOView("DOOR_BOTTOM_RR",pnlBot_Door_RCL,0,clLime,clRed);

	if( Version.EQP_TYPE == 1 )
	{
		IOView("GLASS_EXIST_CHECK_2",shp_GlassExist1,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_1",shp_GlassExist2,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_3",shp_GlassExist3,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_4",shp_GlassExist4,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_5",shp_GlassExist5,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_6",shp_GlassExist6,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_7",shp_GlassExist7,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_8",shp_GlassExist8,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_9", shp_GlassExisLift1,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_10",shp_GlassExisLift2,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_11",shp_GlassExisLift3,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_12",shp_GlassExisLift4,1,clLime,clWindow);
	}
	else if( Version.EQP_TYPE == 2 )
	{
		IOView("GLASS_EXIST_CHECK_1",shp_GlassExist1,1,clLime,clWindow);
		IOView("GLASS_EXIST_CHECK_2",shp_GlassExist3,1,clLime,clWindow);
    }

	tmr_ETCState->Enabled = true;
}
//---------------------------------------------------------------------------

String TfrmSensorStatus::ESCValueRead()
{
	return "";
}
//---------------------------------------------------------------------------




