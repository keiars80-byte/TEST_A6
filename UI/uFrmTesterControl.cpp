//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmTesterControl.h"

#include "uJobDataList.h"

#include "uAutoTester.h"

#include "uXMLEtcData.h"
#include "uXMLRunData.h"

#include "uDMCIMComm.h"

#include "uLanguageConvertor.h"  // Kevin add : Language convertor
#include <memory>
#include "uAutoMeasure.h"
#include "u_GlobarVar.h"
#include "uCommTester.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmTesterControl *frmTesterControl;
//---------------------------------------------------------------------------
__fastcall TfrmTesterControl::TfrmTesterControl(TComponent* Owner)
    : TForm(Owner)
{


}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::btnCloseClick(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::FormClose(TObject *Sender,
        TCloseAction &Action)
{
    Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::btnStartClick(TObject *Sender)
{
    if (AutoTester->CheckRun() == true)
    {
        MessageDlg("Running", mtCustom, TMsgDlgButtons() << mbOK, 0);
        return;
    }

    switch(rgrpAction->ItemIndex)
    {
		case 0 :
			if( sCommType == "GPIB" ) JobDataList->Start("TesterINI");
			else                      JobDataList->Start("TCPIP_TesterINI");

            break;

//      case 1:
//          JobDataList->Start("TCPIP_TesterTMS");
//      break;

//        case 1:
//            JobDataList->Start("TesterTST");
//            break;

		case 1:
			SaveLST();

			if( sCommType == "GPIB" ) JobDataList->Start("TesterLST");
			else                      JobDataList->Start("TCPIP_TesterLST");

			break;

		case 2:
			SaveGST();

			if( sCommType == "GPIB" ) JobDataList->Start("TesterGST");
			else                      JobDataList->Start("TCPIP_TesterGST");

            break;

		case 3:
			LoadMAIN();
			AutoTester->UseHead1 = chkMea1->Checked;
			AutoTester->UseHead2 = chkMea2->Checked;
			AutoTester->UseHead3 = chkMea3->Checked;
			AutoTester->UseHead4 = chkMea4->Checked;

           	AutoTester->sMEA_DATA.Init();
			AutoTester->sMEA_DATA.FL_Use = chkMea1->Checked ? "1" : "0";
			AutoTester->sMEA_DATA.FR_Use = chkMea2->Checked ? "1" : "0";
			AutoTester->sMEA_DATA.RL_Use = chkMea3->Checked ? "1" : "0";
			AutoTester->sMEA_DATA.RR_Use = chkMea4->Checked ? "1" : "0";

			if( chkMea1->Checked ) SaveMEA1();
			if( chkMea2->Checked ) SaveMEA2();
			if( chkMea3->Checked ) SaveMEA3();
			if( chkMea4->Checked ) SaveMEA4();
			AutoTester->MeaType  = edtMeasureType->Text;

			if( sCommType == "GPIB" ) JobDataList->Start("TesterMEA");
			else                      JobDataList->Start("TCPIP_TesterMEA");

            break;

		case 4:
			if( sCommType == "GPIB" ) JobDataList->Start("TesterGED");
			else                      JobDataList->Start("TCPIP_TesterGED");

			break;

		case 5:
			if( sCommType == "GPIB" ) JobDataList->Start("TesterLED");
			else                      JobDataList->Start("TCPIP_TesterLED");

			break;

		case 6:
			SaveGST();

			if( sCommType == "GPIB" ) JobDataList->Start("TesterINI_GST");
			else                      JobDataList->Start("TCPIP_TesterINI_GST");

            break;
		// 180509 Tester Communication Modify
		case 7:
            JobDataList->Start("TesterFDC");
			break;

		case 8:
			SaveLST();
			SaveGST();

			if( sCommType == "GPIB" ) JobDataList->Start("TesterINI_LST_GST");
			else                      JobDataList->Start("TCPIP_TesterINI_LST_GST");

			break;

	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::FormDestroy(TObject *Sender)
{
    frmTesterControl = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::btnStopClick(TObject *Sender)
{
    JobDataList->StopBelowLevel(jbl9);
}
//---------------------------------------------------------------------------

void TfrmTesterControl::LoadGST()
{
	edtHPanelID->Text           =      DMCIMComm->GlassData["H_PANELID_A"]          ;
	edtEPanelID->Text           =      DMCIMComm->GlassData["E_PANELID_A"]          ;
	edtSlotID->Text				= 	   DMCIMComm->GlassData["SLOTID_A"]				;
	edtGlassPPID->Text      	=	   DMCIMComm->GlassData["PPID_A"];
	edtCellCnt->Text			=	   "1";
	edtMPointCnt->Text			=	   "1";
	edtTotalPCnt->Text			=	   "1";
	edtTotalTPCnt->Text			=	   "1";
	edtGSTTime->Text			=	   FormatDateTime("YYYYMMDDhhnnss", Now()); // "";
	edtReCnt->Text				=	   "1";
	edtGST_LotID->Text			=	   DMCIMComm->GlassData["LOTID_A"]				;
	edtUser->Text               =      RunData->RunData["RUN"]["USER"];//DMCIMComm->GlassData["USER"]                 ;
	edtCompCount->Text          =      DMCIMComm->GlassData["COMP_COUNT_A"]         ;
	edtPPID->Text               =      DMCIMComm->GlassData["PPID_A"]               ;
	edtHeaderCode->Text         =      DMCIMComm->GlassData["CODE_A"]          ;


//	edtModuleType->Text         =      DMCIMComm->GlassData["MODULETYPE"]          	;
//	edtModuleID->Text           =      DMCIMComm->GlassData["MODULEID"]            	;
//	edtProcessID->Text          =      DMCIMComm->GlassData["PROCESSID_A"]          ;
//	edtProductID->Text          =      DMCIMComm->GlassData["PRODUCTID_A"]          ;
//	edtStepID->Text             =      DMCIMComm->GlassData["STEPID_A"]             ;
//	edtProdType->Text           =      DMCIMComm->GlassData["PROD_TYPE_A"]          ;
//	edtBatchID->Text            =      DMCIMComm->GlassData["BATCHID_A"]            ;

//
//
//  edtLOTID->Text         = DMCIMComm->GlassData["LOTID"];
//  edtGLASSID->Text       = DMCIMComm->GlassData["GLASSID"];
//  edtOPERID->Text        = DMCIMComm->GlassData["OPERID"];
//  edtGLASS_CODE->Text    = DMCIMComm->GlassData["GLASS_CODE"];
//  edtJUDGE_CODE->Text    = DMCIMComm->GlassData["GLASS_JUDGECODE"];
//  edtGRADE_CODE->Text    = DMCIMComm->GlassData["GLASS_GRADECODE"];
//  edtPPID->Text          = DMCIMComm->GlassData["PPID"];
//  edtPRODID->Text        = DMCIMComm->GlassData["PRODID"];
//  edtPROC_FLAG->Text     = DMCIMComm->GlassData["PROCESSING_FLAG"];
//  edtSKIP_FLAG->Text     = DMCIMComm->GlassData["SKIP_FLAG"];
//  edtINSPECT_JUDGE->Text = DMCIMComm->GlassData["INSPECTION_JUDGE_DATA"];
//  edtINSPECT_FLAG->Text  = DMCIMComm->GlassData["INSPECTION_FLAG"];
//  edtMODE->Text          = DMCIMComm->GlassData["MODE"];
//  edtGLASS_TYPE->Text    = DMCIMComm->GlassData["GLASS_TYPE"];
//  edtDUMMY_TYPE->Text    = DMCIMComm->GlassData["DUMMY_TYPE"];
//  edtPROC_COUNT->Text    = DMCIMComm->GlassData["PROCESSING_COUNT"];
//  edtLOTNO->Text         = DMCIMComm->GlassData["LOTNO"];
//  edtSLOTNO->Text        = DMCIMComm->GlassData["SLOTNO"];

}

void TfrmTesterControl::LoadLST()
{
	String spath = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(spath));
	String sEQPID = iniF->ReadString("EQP","EQP_NAME","A6DCT01Y");

	edtLotID->Text				=      DMCIMComm->GlassData["LOTID_A"]				;
	edtFlowID->Text             =      DMCIMComm->GlassData["FLOWID_A"]             ;
	edtStepID->Text             =	   DMCIMComm->GlassData["STEPID_A"]				;
	edtStepName->Text			=      DMCIMComm->GlassData["STEPID_A"]				;
	edtProductID->Text			=	   DMCIMComm->GlassData["PRODUCTID_A"]			;
	edtLotPPID->Text			=      DMCIMComm->GlassData["PPID_A"]               ;
	edtGlassCnt->Text			=	   "1";
	edtMGlassCnt->Text			=	   "1";
	edtInCstID->Text			=	   "1";
	edtOutCstID->Text           =	   "1";
	edtEqpID->Text				=	   EtcData->Value["EQP NAME"]["Value"];
	edtEqpState->Text			=	   "1";
	edtOperID->Text				=	   "1";
	edtCoord->Text				=	   "1";

//
//
//  edtLOTID->Text         = DMCIMComm->GlassData["LOTID"];
//  edtGLASSID->Text       = DMCIMComm->GlassData["GLASSID"];
//  edtOPERID->Text        = DMCIMComm->GlassData["OPERID"];
//  edtGLASS_CODE->Text    = DMCIMComm->GlassData["GLASS_CODE"];
//  edtJUDGE_CODE->Text    = DMCIMComm->GlassData["GLASS_JUDGECODE"];
//  edtGRADE_CODE->Text    = DMCIMComm->GlassData["GLASS_GRADECODE"];
//  edtPPID->Text          = DMCIMComm->GlassData["PPID"];
//  edtPRODID->Text        = DMCIMComm->GlassData["PRODID"];
//  edtPROC_FLAG->Text     = DMCIMComm->GlassData["PROCESSING_FLAG"];
//  edtSKIP_FLAG->Text     = DMCIMComm->GlassData["SKIP_FLAG"];
//  edtINSPECT_JUDGE->Text = DMCIMComm->GlassData["INSPECTION_JUDGE_DATA"];
//  edtINSPECT_FLAG->Text  = DMCIMComm->GlassData["INSPECTION_FLAG"];
//  edtMODE->Text          = DMCIMComm->GlassData["MODE"];
//  edtGLASS_TYPE->Text    = DMCIMComm->GlassData["GLASS_TYPE"];
//  edtDUMMY_TYPE->Text    = DMCIMComm->GlassData["DUMMY_TYPE"];
//  edtPROC_COUNT->Text    = DMCIMComm->GlassData["PROCESSING_COUNT"];
//  edtLOTNO->Text         = DMCIMComm->GlassData["LOTNO"];
//  edtSLOTNO->Text        = DMCIMComm->GlassData["SLOTNO"];

}

void TfrmTesterControl::LoadMEA1()
{
    edtMeasureType   ->Text = RunData->RunData["MEA1"]["TYPE"];
    edtRecontact     ->Text = RunData->RunData["RUN"]["REMEACNT"];
    edtPanelID01     ->Text = RunData->RunData["MEA1"]["PANELID"];
    edtMeaPanelSize01->Text = RunData->RunData["MEA1"]["PANELSIZE"];
    edtGroupNo1      ->Text = RunData->RunData["MEA1"]["GROUP"];
    edtSubSiteNo1    ->Text = RunData->RunData["MEA1"]["SUBSITE"];
    edtXPos1         ->Text = RunData->RunData["MEA1"]["X"]      ;
    edtYPos1         ->Text = RunData->RunData["MEA1"]["Y"]      ;
	edtTemp1         ->Text = RunData->RunData["MEA1"]["TEMP"]   ;
//	edtBackLight1    ->Text = RunData->RunData["MEA1"]["BACKLIGHT"];
	edtTopLight1     ->Text = RunData->RunData["MEA1"]["TOPLIGHT"];
}

void TfrmTesterControl::LoadMEA2()
{
    edtMeasureType   ->Text = RunData->RunData["MEA2"]["TYPE"];
    edtRecontact     ->Text = RunData->RunData["RUN"]["REMEACNT"];
    edtPanelID01     ->Text = RunData->RunData["MEA2"]["PANELID"];
    edtMeaPanelSize01->Text = RunData->RunData["MEA2"]["PANELSIZE"];
    edtGroupNo2      ->Text = RunData->RunData["MEA2"]["GROUP"];
    edtSubSiteNo2    ->Text = RunData->RunData["MEA2"]["SUBSITE"];
    edtXPos2         ->Text = RunData->RunData["MEA2"]["X"]      ;
    edtYPos2         ->Text = RunData->RunData["MEA2"]["Y"]      ;
    edtTemp2         ->Text = RunData->RunData["MEA2"]["TEMP"]   ;
    edtBackLight2    ->Text = RunData->RunData["MEA2"]["BACKLIGHT"];

}

void TfrmTesterControl::LoadMEA3()
{
    edtMeasureType   ->Text = RunData->RunData["MEA3"]["TYPE"];
    edtRecontact     ->Text = RunData->RunData["RUN"]["REMEACNT"];
    edtPanelID01     ->Text = RunData->RunData["MEA3"]["PANELID"];
    edtMeaPanelSize01->Text = RunData->RunData["MEA3"]["PANELSIZE"];
    edtGroupNo3      ->Text = RunData->RunData["MEA3"]["GROUP"];
    edtSubSiteNo3    ->Text = RunData->RunData["MEA3"]["SUBSITE"];
    edtXPos3         ->Text = RunData->RunData["MEA3"]["X"]      ;
    edtYPos3         ->Text = RunData->RunData["MEA3"]["Y"]      ;
    edtTemp3         ->Text = RunData->RunData["MEA3"]["TEMP"]   ;
//	edtBackLight3    ->Text = RunData->RunData["MEA3"]["BACKLIGHT"];
	edtTopLight3     ->Text = RunData->RunData["MEA3"]["TOPLIGHT"];
}
void TfrmTesterControl::LoadMEA4()
{
    edtMeasureType   ->Text = RunData->RunData["MEA4"]["TYPE"];
    edtRecontact     ->Text = RunData->RunData["RUN"]["REMEACNT"];
    edtPanelID01     ->Text = RunData->RunData["MEA4"]["PANELID"];
    edtMeaPanelSize01->Text = RunData->RunData["MEA4"]["PANELSIZE"];
    edtGroupNo4     ->Text  = RunData->RunData["MEA4"]["GROUP"];
    edtSubSiteNo4   ->Text  = RunData->RunData["MEA4"]["SUBSITE"];
    edtXPos4        ->Text  = RunData->RunData["MEA4"]["X"]      ;
    edtYPos4        ->Text  = RunData->RunData["MEA4"]["Y"]      ;
    edtTemp4        ->Text  = RunData->RunData["MEA4"]["TEMP"]   ;
    edtBackLight4   ->Text  = RunData->RunData["MEA4"]["BACKLIGHT"];
}

void TfrmTesterControl::SaveGST()
{

	DMCIMComm->GlassData["H_PANELID_A"]   = edtHPanelID->Text;
	DMCIMComm->GlassData["E_PANELID_A"]   = edtEPanelID->Text;
	DMCIMComm->GlassData["SLOTID_A"]	  =	edtSlotID->Text;
	DMCIMComm->GlassData["PPID_A"]        = edtGlassPPID->Text;
//	"";                                   = edtCellCnt->Text;
//	"";                                   = edtMPointCnt->Text;
//	"";                                   = edtTotalPCnt->Text;
//	"";                                   = edtTotalTPCnt->Text;
	GLASS_DATA.GST_TIME             	  = edtGSTTime->Text;
//	"";                                   = edtReCnt->Text;
	DMCIMComm->GlassData["LOTID_A"]		  =	edtGST_LotID->Text;
	DMCIMComm->GlassData["USER"]          = edtUser->Text;
	DMCIMComm->GlassData["COMP_COUNT_A"]  = edtCompCount->Text;
	DMCIMComm->GlassData["PPID_A"]        = edtPPID->Text;
	DMCIMComm->GlassData["HEADER_CODE"]   = edtHeaderCode->Text;

	s_GPIB.TRecipe = edtTesterRecipe->Text;

//    DMCIMComm->GlassData["MODULETYPE"]     =  edtModuleType->Text;
//    DMCIMComm->GlassData["MODULEID"]       =  edtModuleID->Text;
//	DMCIMComm->GlassData["PROCESSID"]      =  edtProcessID->Text;
//    DMCIMComm->GlassData["PRODUCTID"]      =  edtProductID->Text;
//    DMCIMComm->GlassData["STEPID"]         =  edtStepID->Text;
//	DMCIMComm->GlassData["PROD_TYPE"]      =  edtProdType->Text;
//	DMCIMComm->GlassData["BATCHID"]        =  edtBatchID->Text;
//	DMCIMComm->GlassData["H_PANELID"]      =  edtHPanelID->Text;
//	DMCIMComm->GlassData["H_PANELID_A"]      =  edtHPanelID->Text;
//	DMCIMComm->GlassData["E_PANELID"]      =  edtEPanelID->Text;
//	DMCIMComm->GlassData["USER"]           =  edtUser->Text;
//    DMCIMComm->GlassData["COMP_COUNT"]     =  edtCompCount->Text;
//    DMCIMComm->GlassData["PPID"]           =  edtPPID->Text;
//    DMCIMComm->GlassData["HEADER_CODE"]    =  edtHeaderCode->Text;
//    s_GPIB.TRecipe = edtTesterRecipe->Text;
//
//
//    GLASS_DATA.PROCESSID         =          DMCIMComm->GlassData["PROCESSID"]  ;
//    GLASS_DATA.PRODUCTID         =          DMCIMComm->GlassData["PRODUCTID"]  ;
//    GLASS_DATA.STEPID           =          DMCIMComm->GlassData["STEPID"]      ;
//    GLASS_DATA.PROD_TYPE        =          DMCIMComm->GlassData["PROD_TYPE"]   ;
//    GLASS_DATA.BATCHID         =          DMCIMComm->GlassData["BATCHID"]     ;
//    GLASS_DATA.H_PANELID       =          DMCIMComm->GlassData["H_PANELID"]   ;
//    GLASS_DATA.E_PANELID       =          DMCIMComm->GlassData["E_PANELID"]   ;
//    GLASS_DATA.PPID             =          DMCIMComm->GlassData["PPID"]       ;


//	DMCIMComm->SetGlassData();
}

void TfrmTesterControl::SaveLST()
{
	DMCIMComm->GlassData["LOTID_A"]	       = edtLotID->Text;
	DMCIMComm->GlassData["FLOWID_A"]       = edtFlowID->Text;
	DMCIMComm->GlassData["STEPID_A"]       = edtStepID->Text;
	DMCIMComm->GlassData["STEPID_A"]       = edtStepName->Text;
	DMCIMComm->GlassData["PRODUCTID_A"]    = edtProductID->Text;
	DMCIMComm->GlassData["PPID_A"]         = edtLotPPID->Text;
	DMCIMComm->GlassData["H_PANELID_A"]    = edtHPanelID->Text;
	DMCIMComm->GlassData["E_PANELID_A"]    = edtEPanelID->Text;
//		   "";                             = edtInCstID->Text;
//	"";                                    = edtOutCstID->Text;
	EtcData->Value["EQP NAME"]["Value"]    = edtEqpID->Text;
//		   "";                             = edtEqpState->Text;
//		   "";                             = edtOperID->Text;
//		   "";                             = edtCoord->Text;

	s_GPIB.TRecipe = edtTesterRecipe->Text;

//	DMCIMComm->GlassData["MODULETYPE"]     =  edtModuleType->Text;
//	DMCIMComm->GlassData["MODULEID"]       =  edtModuleID->Text;
//	DMCIMComm->GlassData["PROCESSID"]      =  edtProcessID->Text;
//	DMCIMComm->GlassData["PRODUCTID"]      =  edtProductID->Text;
//	DMCIMComm->GlassData["STEPID"]         =  edtStepID->Text;
//	DMCIMComm->GlassData["PROD_TYPE"]      =  edtProdType->Text;
//	DMCIMComm->GlassData["BATCHID"]        =  edtBatchID->Text;
//	DMCIMComm->GlassData["H_PANELID"]      =  edtHPanelID->Text;
//	DMCIMComm->GlassData["H_PANELID_A"]      =  edtHPanelID->Text;
//	DMCIMComm->GlassData["E_PANELID"]      =  edtEPanelID->Text;
//	DMCIMComm->GlassData["USER"]           =  edtUser->Text;
//	DMCIMComm->GlassData["COMP_COUNT"]     =  edtCompCount->Text;
//	DMCIMComm->GlassData["PPID"]           =  edtPPID->Text;
//	DMCIMComm->GlassData["HEADER_CODE"]    =  edtHeaderCode->Text;
//	s_GPIB.TRecipe = edtTesterRecipe->Text;

	GLASS_DATA.FLOWID         	 =          DMCIMComm->GlassData["FLOWID_A"]  	  ;
	GLASS_DATA.STEPID          	 =          DMCIMComm->GlassData["STEPID_A"]      ;
	GLASS_DATA.PRODUCTID         =          DMCIMComm->GlassData["PRODUCTID_A"]   ;
//	GLASS_DATA.PROD_TYPE         =          DMCIMComm->GlassData["PROD_TYPE_A"]   ;
	GLASS_DATA.PPID              =          DMCIMComm->GlassData["PPID_A"]        ;
//	GLASS_DATA.BATCHID           =          DMCIMComm->GlassData["BATCHID"]       ;
	GLASS_DATA.H_PANELID         =          DMCIMComm->GlassData["H_PANELID_A"]   ;
	GLASS_DATA.E_PANELID         =          DMCIMComm->GlassData["E_PANELID_A"]   ;
	GLASS_DATA.LOTID			 =          DMCIMComm->GlassData["LOTID_A"]		  ;


//	DMCIMComm->SetGlassData();
}

void TfrmTesterControl::SaveMEA1()
{

	RunData->RunData["MEA1"]["TYPE"]      = edtMeasureType   ->Text;
    RunData->RunData["RUN"]["REMEACNT"]   = edtRecontact->Text;
    RunData->RunData["MEA1"]["PANELID"]   =   edtPanelID01     ->Text;
    RunData->RunData["MEA1"]["PANELSIZE"] =   edtMeaPanelSize01->Text;
	RunData->RunData["MEA1"]["GROUP"]     =   edtGroupNo1      ->Text;
	RunData->RunData["MEA1"]["SUBSITE"]   =   edtSubSiteNo1    ->Text;
	RunData->RunData["MEA1"]["X"]         =   edtXPos1         ->Text;
	RunData->RunData["MEA1"]["Y"]         =   edtYPos1         ->Text;
    RunData->RunData["MEA1"]["TEMP"]      =   edtTemp1         ->Text;
	RunData->RunData["MEA1"]["TOPLIGHT"]  =   edtTopLight1    ->Text;
	RunData->Save();

	AutoTester->sMEA_DATA.Item = edtMeasureType   ->Text;
	AutoTester->sMEA_DATA.FL_SubSite 	= edtSubSiteNo1      ->Text;
	AutoTester->sMEA_DATA.FL_GroupName 	= edtGroupNo1    ->Text;
	AutoTester->sMEA_DATA.FL_OrgPosX 	= edtXPos1         ->Text;
	AutoTester->sMEA_DATA.FL_OrgPosY 	= edtYPos1         ->Text;
	AutoTester->sMEA_DATA.FL_DefPosX 	= edtXPos1         ->Text;
	AutoTester->sMEA_DATA.FL_DefPosY 	= edtYPos1         ->Text;
}

void TfrmTesterControl::SaveMEA2()
{
    RunData->RunData["MEA2"]["TYPE"]      = edtMeasureType   ->Text;
	RunData->RunData["RUN"]["REMEACNT"]   = edtRecontact->Text;
    RunData->RunData["MEA2"]["PANELID"]   =   edtPanelID02     ->Text;
    RunData->RunData["MEA2"]["PANELSIZE"] =   edtMeaPanelSize02->Text;
    RunData->RunData["MEA2"]["GROUP"]     =   edtGroupNo2      ->Text;
    RunData->RunData["MEA2"]["SUBSITE"]   =   edtSubSiteNo2    ->Text;
    RunData->RunData["MEA2"]["X"]         =   edtXPos2         ->Text;
    RunData->RunData["MEA2"]["Y"]         =   edtYPos2         ->Text;
    RunData->RunData["MEA2"]["TEMP"]      =   edtTemp2         ->Text;
	RunData->RunData["MEA2"]["BACKLIGHT"] =   edtBackLight2    ->Text;

    RunData->Save();

	AutoTester->sMEA_DATA.Item = edtMeasureType   ->Text;
	AutoTester->sMEA_DATA.FR_SubSite 	= edtSubSiteNo2      ->Text;
	AutoTester->sMEA_DATA.FR_GroupName 	= edtGroupNo2    ->Text;
	AutoTester->sMEA_DATA.FR_OrgPosX 	= edtXPos2         ->Text;
	AutoTester->sMEA_DATA.FR_OrgPosY 	= edtYPos2         ->Text;
	AutoTester->sMEA_DATA.FR_DefPosX 	= edtXPos2         ->Text;
	AutoTester->sMEA_DATA.FR_DefPosY 	= edtYPos2         ->Text;
}
void TfrmTesterControl::SaveMEA3()
{
    RunData->RunData["MEA3"]["TYPE"]      = edtMeasureType   ->Text;
    RunData->RunData["RUN"]["REMEACNT"]   = edtRecontact->Text;
    RunData->RunData["MEA3"]["PANELID"]   =   edtPanelID03     ->Text;
    RunData->RunData["MEA3"]["PANELSIZE"] =   edtMeaPanelSize03->Text;
    RunData->RunData["MEA3"]["GROUP"]     =   edtGroupNo3      ->Text;
    RunData->RunData["MEA3"]["SUBSITE"]   =   edtSubSiteNo3    ->Text;
    RunData->RunData["MEA3"]["X"]         =   edtXPos3         ->Text;
    RunData->RunData["MEA3"]["Y"]         =   edtYPos3         ->Text;
    RunData->RunData["MEA3"]["TEMP"]      =   edtTemp3         ->Text;
	RunData->RunData["MEA3"]["TOPLIGHT"] =   edtTopLight3    ->Text;

	RunData->Save();

	AutoTester->sMEA_DATA.Item = edtMeasureType   ->Text;
	AutoTester->sMEA_DATA.RL_SubSite 	= edtSubSiteNo3      ->Text;
	AutoTester->sMEA_DATA.RL_GroupName 	= edtGroupNo3    ->Text;
	AutoTester->sMEA_DATA.RL_OrgPosX 	= edtXPos3         ->Text;
	AutoTester->sMEA_DATA.RL_OrgPosY 	= edtYPos3         ->Text;
	AutoTester->sMEA_DATA.RL_DefPosX 	= edtXPos3         ->Text;
	AutoTester->sMEA_DATA.RL_DefPosY 	= edtYPos3         ->Text;
}
void TfrmTesterControl::SaveMEA4()
{
    RunData->RunData["MEA4"]["TYPE"]      = edtMeasureType   ->Text;
    RunData->RunData["RUN"]["REMEACNT"]   = edtRecontact->Text;
    RunData->RunData["MEA4"]["PANELID"]   =   edtPanelID04     ->Text;
    RunData->RunData["MEA4"]["PANELSIZE"] =   edtMeaPanelSize04->Text;
    RunData->RunData["MEA4"]["GROUP"]     =   edtGroupNo4      ->Text;
    RunData->RunData["MEA4"]["SUBSITE"]   =   edtSubSiteNo4    ->Text;
    RunData->RunData["MEA4"]["X"]         =   edtXPos4         ->Text;
    RunData->RunData["MEA4"]["Y"]         =   edtYPos4         ->Text;
	RunData->RunData["MEA4"]["TEMP"]      =   edtTemp4         ->Text;
	RunData->RunData["MEA4"]["BACKLIGHT"] =   edtBackLight4    ->Text;
	RunData->Save();


	AutoTester->sMEA_DATA.Item = edtMeasureType   ->Text;
	AutoTester->sMEA_DATA.RR_SubSite 	= edtSubSiteNo4      ->Text;
	AutoTester->sMEA_DATA.RR_GroupName 	= edtGroupNo4    ->Text;
	AutoTester->sMEA_DATA.RR_OrgPosX 	= edtXPos4         ->Text;
	AutoTester->sMEA_DATA.RR_OrgPosY 	= edtYPos4         ->Text;
	AutoTester->sMEA_DATA.RR_DefPosX 	= edtXPos4         ->Text;
	AutoTester->sMEA_DATA.RR_DefPosY 	= edtYPos4         ->Text;
}

void __fastcall TfrmTesterControl::btnLoadClick(TObject *Sender)
{
	LoadLST();
    LoadGST();
    LoadMEA1();
    LoadMEA2();
    LoadMEA3();
    LoadMEA4();
}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::btnSaveClick(TObject *Sender)
{
	SaveLST();
    SaveGST();
    SaveMEA1();
    SaveMEA2();
    SaveMEA3();
	SaveMEA4();

	// Shinsw 2024.08.06 : Dummy Data Save add.
	DummySave();
}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::FormShow(TObject *Sender)
{
	LoadLST();
    LoadGST();
    LoadMEA1();
    LoadMEA2();
    LoadMEA3();
    LoadMEA4();

    // Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;

//	sCommType = "GPIB";

	rgrpCommType->ItemIndex = 1;
	sCommType = "TCPIP";
}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::Button1Click(TObject *Sender)
{
    JobDataList->Start("MeasureAllOff");
}
//---------------------------------------------------------------------------

void TfrmTesterControl::LoadMAIN()
{
    bool chk1 = chkMea1->Checked;
    bool chk2 = chkMea2->Checked;
    bool chk3 = chkMea3->Checked;
    bool chk4 = chkMea4->Checked;
    String Item = "";

    for(int i = 1; i < 5; i++)
    {
        if( (i == 1 && chk1 == false) || (i == 2 && chk2 == false) || (i == 3 && chk3 == false) || (i == 4 && chk4 == false)  )
        {
            RunData->RunData["MEA1"]["TOUCH_NUMBER"]            = "1";
            RunData->RunData["MEA" + IntToStr(i)]["TYPE"]         = "";
            RunData->RunData["MEA" + IntToStr(i)]["PANELID"]      = "";
            RunData->RunData["MEA" + IntToStr(i)]["PANELSIZE"]    = "";
            RunData->RunData["MEA" + IntToStr(i)]["GROUP"]        = "";
            RunData->RunData["MEA" + IntToStr(i)]["SUBSITE"]      = "";
            RunData->RunData["MEA" + IntToStr(i)]["X"]            = "";
            RunData->RunData["MEA" + IntToStr(i)]["Y"]            = "";
            RunData->RunData["MEA" + IntToStr(i)]["TEMP"]         = "";
			RunData->RunData["MEA" + IntToStr(i)]["BACKLIGHT"]    = "";
			RunData->RunData["MEA" + IntToStr(i)]["TOPLIGHT"]     = "";
        }
    }

}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::sbtnDummyLoadClick(TObject *Sender)
{
	String sPath = ExtractFilePath(Application->ExeName) + "Data\\DummyGlassData.dat";
	std::auto_ptr <TStringList> stList(new TStringList);
	std::auto_ptr <TStringList> stListSub(new TStringList);
	stList->Clear();
	stList->LoadFromFile(sPath);
	stListSub->Clear();
	stListSub->StrictDelimiter = true;

	for( int i = 0; i < stList->Count; i++ )
	{
		stListSub->CommaText = stList->Strings[i];
		DMCIMComm->GlassData[stListSub->Strings[0]] = stListSub->Strings[1];
	}

	LoadLST();
	LoadGST();
	LoadMEA1();
	LoadMEA2();
	LoadMEA3();
	LoadMEA4();
}
//---------------------------------------------------------------------------

void TfrmTesterControl::DummySave()
{
	String sPath = ExtractFilePath(Application->ExeName) + "Data\\DummyGlassData.dat";
	std::auto_ptr <TStringList> stList(new TStringList);
	std::auto_ptr <TStringList> stListSub(new TStringList);
	stList->Clear();
	stList->LoadFromFile(sPath);
	stListSub->Clear();
	stListSub->StrictDelimiter = true;

	for( int i = 0; i < stList->Count; i++ )
	{
		stListSub->CommaText = stList->Strings[i];
		stList->Delete(i);
		stList->Add( stListSub->Strings[0] + "," + DMCIMComm->GlassData[stListSub->Strings[0]] );
	}

	stList->SaveToFile(sPath);
}
//---------------------------------------------------------------------------

void __fastcall TfrmTesterControl::rgrpCommTypeClick(TObject *Sender)
{
	if( rgrpCommType->ItemIndex == 0 )
	{
		sCommType = "GPIB";
	}
	else if( rgrpCommType->ItemIndex == 1 )
	{
		sCommType = "TCPIP";
    }
}
//---------------------------------------------------------------------------


