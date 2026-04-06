//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmEtcData.h"

#include "uCommon.h"
#include "uHWEngineObject.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include "uXMLETCData.h"
#include "uAutoLinear.h"
#include "uXMLRunData.h"

#include "clsESVMMng.h"

#include "uHWCommon.h"
#include "uThrLogObject.h"
#include "uLogCommon.h"
#include "clsPinBlobMng.h"
       // Kevin Add : Linear Distance

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TfrmEtcData *frmEtcData;

//---------------------------------------------------------------------------
__fastcall TfrmEtcData::TfrmEtcData(TComponent* Owner)
    : TForm(Owner)
{
	tmrETC->Enabled = true;
}
//---------------------------------------------------------------------------

void TfrmEtcData::LoadLinear()
{
	// Kevin Add : Linear Distance
	EtcData->SetDefaultPath = "DATASECTION|LINEAR_DISTANCE";
	edtDisFL->Text = FormatFloat("0.000",StrToFloat(EtcData->Value["Front left"  ]["Value"]));
	edtDisFR->Text = FormatFloat("0.000",StrToFloat(EtcData->Value["Front right" ]["Value"]));
	edtDisFG->Text = FormatFloat("0.000",StrToFloat(EtcData->Value["Front gantry"]["Value"]));
	edtDisRL->Text = FormatFloat("0.000",StrToFloat(EtcData->Value["Rear left"   ]["Value"]));
	edtDisRR->Text = FormatFloat("0.000",StrToFloat(EtcData->Value["Rear right"  ]["Value"]));
	edtDisRG->Text = FormatFloat("0.000",StrToFloat(EtcData->Value["Rear gantry" ]["Value"]));
}
//---------------------------------------------------------------------------

void TfrmEtcData::LoadContact()
{
	EtcData->SetDefaultPath = "DATASECTION|CONTACT_COUNT";

	edtCurrContactFL->Text = EtcData->Value["Front left"]["Value"];
	edtCurrContactFR->Text = EtcData->Value["Front right"]["Value"];
	edtCurrContactRL->Text = EtcData->Value["Rear left"]["Value"];
	edtCurrContactRR->Text = EtcData->Value["Rear right"]["Value"];

	edtDateContactFL->Text = EtcData->Value["Front left"]["Date"];
	edtDateContactFR->Text = EtcData->Value["Front right"]["Date"];
	edtDateContactRL->Text = EtcData->Value["Rear left"]["Date"];
	edtDateContactRR->Text = EtcData->Value["Rear right"]["Date"];

	edtMaxContactFL->Text = EtcData->Value["Front left"]["Max"];
	edtMaxContactFR->Text = EtcData->Value["Front right"]["Max"];
	edtMaxContactRL->Text = EtcData->Value["Rear left"]["Max"];
	edtMaxContactRR->Text = EtcData->Value["Rear right"]["Max"];
}
//---------------------------------------------------------------------------

void TfrmEtcData::SaveContact()
{
	EtcData->SetDefaultPath = "DATASECTION|CONTACT_COUNT";

	EtcData->Value["Front left"]["Value"]   = edtCurrContactFL->Text;
	EtcData->Value["Front right"]["Value"]  = edtCurrContactFR->Text;
	EtcData->Value["Rear left"]["Value"]    = edtCurrContactRL->Text;
	EtcData->Value["Rear right"]["Value"]   = edtCurrContactRR->Text;

	EtcData->Value["Front left"]["Date"]    = edtDateContactFL->Text;
	EtcData->Value["Front right"]["Date"]   = edtDateContactFR->Text;
	EtcData->Value["Rear left"]["Date"]     = edtDateContactRL->Text;
	EtcData->Value["Rear right"]["Date"]    = edtDateContactRR->Text;

	EtcData->Value["Front left"]["Max"]     = edtMaxContactFL->Text;
	EtcData->Value["Front right"]["Max"]    = edtMaxContactFR->Text;
	EtcData->Value["Rear left"]["Max"]      = edtMaxContactRL->Text;
	EtcData->Value["Rear right"]["Max"]     = edtMaxContactRR->Text;
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::btnLoadDataClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to load?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( Ret != mrYes ) return;

	LoadLinear();
	LoadContact();
	LoadEtc();
	LoadNavi();
	LoadEngOption();
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::btnSaveDataClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( Ret != mrYes ) return;

	SaveContact();
	SaveEtc();
	SaveNavi();
	SaveEngOption();
	EtcData->Save();

	LoadLinear();
	LoadContact();
	LoadEtc();
	LoadNavi();
	LoadEngOption();
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::btnCloseClick(TObject *Sender)
{
	tmrETC->Enabled = false;
    Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmEtcData = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::FormShow(TObject *Sender)
{
    LoadLinear();
    LoadContact();
	LoadEtc();
	LoadNavi();
	LoadEngOption();
	InitPageIndex(this);

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::sbtn_Reset_FLClick(TObject *Sender)
{
	edtCurrContactFL->Text  = "0";
	edtDateContactFL->Text  = FormatDateTime("YYYY-MM-DD", Now());
}
//---------------------------------------------------------------------------


void __fastcall TfrmEtcData::sbtn_Reset_FRClick(TObject *Sender)
{
    edtCurrContactFR->Text  = "0";
    edtDateContactFR->Text  = FormatDateTime("YYYY-MM-DD", Now());
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::sbtn_Reset_RLClick(TObject *Sender)
{
    edtCurrContactRL->Text  = "0";
    edtDateContactRL->Text  = FormatDateTime("YYYY-MM-DD", Now());
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::sbtn_Reset_RCClick(TObject *Sender)
{
	edtCurrContactRC->Text  = "0";
	edtDateContactRC->Text  = FormatDateTime("YYYY-MM-DD", Now());
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::sbtn_Reset_RRClick(TObject *Sender)
{
    edtCurrContactRR->Text  = "0";
    edtDateContactRR->Text  = FormatDateTime("YYYY-MM-DD", Now());
}
//---------------------------------------------------------------------------

void TfrmEtcData::LoadEtc()
{
	EtcData->SetDefaultPath = "DATASECTION|ETC";
	edtGlassCount       ->Text = EtcData->Value["Glass count"]["Value"];
	edtARetry->Text = EtcData->Value["Align Retry Count"]["Value"];
	edtTRetry->Text = EtcData->Value["TEG Retry Count"]["Value"];
	edtLogSaveDays->Text = EtcData->Value["LOG Save Days"]["Value"];
	edtMissVoltage->Text = EtcData->Value["Miss Voltage"]["Value"];

	edtLogPath->Text = EtcData->Value["LOG Path"]["Value"];

	edtSystemAutoLogout->Text = EtcData->Value["System Auto Logout"]["Value"];
}
//---------------------------------------------------------------------------

void TfrmEtcData::SaveEtc()
{
	EtcData->SetDefaultPath = "DATASECTION|ETC";
	EtcData->Value["Glass count"]["Value"] = edtGlassCount       ->Text;
	EtcData->Value["Align Retry Count"]["Value"] = edtARetry->Text;
	EtcData->Value["TEG Retry Count"]["Value"] = edtTRetry->Text;
	EtcData->Value["LOG Save Days"]["Value"] = edtLogSaveDays->Text;

	EtcData->Value["Miss Voltage"]["Value"] = edtLogPath->Text;

	EtcData->Value["System Auto Logout"]["Value"] = edtSystemAutoLogout->Text;
	EtcData->Value["Miss Voltage"]["Value"] = edtMissVoltage->Text;
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::btnGlassCountResetClick(TObject *Sender)
{
    edtGlassCount->Text = "0";
}
//---------------------------------------------------------------------------

void TfrmEtcData::LoadNavi()
{
	EtcData->SetDefaultPath = "DATASECTION|NAVI";

	edtStageBaseX->Text = EtcData->Value["Stage Base"]["X"];
	edtStageBaseY->Text = EtcData->Value["Stage Base"]["Y"];

	s_StageNavi.Stage_BaseX	   = StrToFloatDef(edtStageBaseX->Text,0);
	s_StageNavi.Stage_BaseY	   = StrToFloatDef(edtStageBaseY->Text,0);

	edtGlassBaseX_A_0->Text   = EtcData->Value["Glass Base_A_0"]["X"];
	edtGlassBaseY_A_0->Text   = EtcData->Value["Glass Base_A_0"]["Y"];
	edtGlassBaseX_A_90->Text  = EtcData->Value["Glass Base_A_90"]["X"];
	edtGlassBaseY_A_90->Text  = EtcData->Value["Glass Base_A_90"]["Y"];
	edtGlassBaseX_A_180->Text = EtcData->Value["Glass Base_A_180"]["X"];
	edtGlassBaseY_A_180->Text = EtcData->Value["Glass Base_A_180"]["Y"];
	edtGlassBaseX_A_270->Text = EtcData->Value["Glass Base_A_270"]["X"];
	edtGlassBaseY_A_270->Text = EtcData->Value["Glass Base_A_270"]["Y"];

	s_StageNavi.Glass_BaseX_A_0	   = StrToFloatDef(edtGlassBaseX_A_0->Text,0);
	s_StageNavi.Glass_BaseY_A_0	   = StrToFloatDef(edtGlassBaseY_A_0->Text,0);
	s_StageNavi.Glass_BaseX_A_90   = StrToFloatDef(edtGlassBaseX_A_90->Text,0);
	s_StageNavi.Glass_BaseY_A_90   = StrToFloatDef(edtGlassBaseY_A_90->Text,0);
	s_StageNavi.Glass_BaseX_A_180  = StrToFloatDef(edtGlassBaseX_A_180->Text,0);
	s_StageNavi.Glass_BaseY_A_180  = StrToFloatDef(edtGlassBaseY_A_180->Text,0);
	s_StageNavi.Glass_BaseX_A_270  = StrToFloatDef(edtGlassBaseX_A_270->Text,0);
	s_StageNavi.Glass_BaseY_A_270  = StrToFloatDef(edtGlassBaseY_A_270->Text,0);

	edtGlassBaseX_B_0->Text   = EtcData->Value["Glass Base_B_0"]["X"];
	edtGlassBaseY_B_0->Text   = EtcData->Value["Glass Base_B_0"]["Y"];
	edtGlassBaseX_B_90->Text  = EtcData->Value["Glass Base_B_90"]["X"];
	edtGlassBaseY_B_90->Text  = EtcData->Value["Glass Base_B_90"]["Y"];
	edtGlassBaseX_B_180->Text = EtcData->Value["Glass Base_B_180"]["X"];
	edtGlassBaseY_B_180->Text = EtcData->Value["Glass Base_B_180"]["Y"];
	edtGlassBaseX_B_270->Text = EtcData->Value["Glass Base_B_270"]["X"];
	edtGlassBaseY_B_270->Text = EtcData->Value["Glass Base_B_270"]["Y"];

	s_StageNavi.Glass_BaseX_B_0	   = StrToFloatDef(edtGlassBaseX_B_0->Text,0);
	s_StageNavi.Glass_BaseY_B_0	   = StrToFloatDef(edtGlassBaseY_B_0->Text,0);
	s_StageNavi.Glass_BaseX_B_90   = StrToFloatDef(edtGlassBaseX_B_90->Text,0);
	s_StageNavi.Glass_BaseY_B_90   = StrToFloatDef(edtGlassBaseY_B_90->Text,0);
	s_StageNavi.Glass_BaseX_B_180  = StrToFloatDef(edtGlassBaseX_B_180->Text,0);
	s_StageNavi.Glass_BaseY_B_180  = StrToFloatDef(edtGlassBaseY_B_180->Text,0);
	s_StageNavi.Glass_BaseX_B_270  = StrToFloatDef(edtGlassBaseX_B_270->Text,0);
	s_StageNavi.Glass_BaseY_B_270  = StrToFloatDef(edtGlassBaseY_B_270->Text,0);

	edtOffsetFLX->Text 	= EtcData->Value["FLOFFSET"]["X"];
	edtOffsetFLY->Text  = EtcData->Value["FLOFFSET"]["Y"];
	edtOffsetFRX->Text  = EtcData->Value["FROFFSET"]["X"];
	edtOffsetFRY->Text  = EtcData->Value["FROFFSET"]["Y"];
	edtOffsetRLX->Text  = EtcData->Value["RLOFFSET"]["X"];
	edtOffsetRLY->Text  = EtcData->Value["RLOFFSET"]["Y"];
	edtOffsetRRX->Text  = EtcData->Value["RROFFSET"]["X"];
	edtOffsetRRY->Text  = EtcData->Value["RROFFSET"]["Y"];

	s_StageNavi.FL_OffsetX = StrToFloatDef(EtcData->Value["FLOFFSET"]["X"], 0);
	s_StageNavi.FL_OffsetY = StrToFloatDef(EtcData->Value["FLOFFSET"]["Y"], 0);
	s_StageNavi.FR_OffsetX = StrToFloatDef(EtcData->Value["FROFFSET"]["X"], 0);
	s_StageNavi.FR_OffsetY = StrToFloatDef(EtcData->Value["FROFFSET"]["Y"], 0);
	s_StageNavi.RL_OffsetX = StrToFloatDef(EtcData->Value["RLOFFSET"]["X"], 0);
	s_StageNavi.RL_OffsetY = StrToFloatDef(EtcData->Value["RLOFFSET"]["Y"], 0);
	s_StageNavi.RR_OffsetX = StrToFloatDef(EtcData->Value["RROFFSET"]["X"], 0);
	s_StageNavi.RR_OffsetY = StrToFloatDef(EtcData->Value["RROFFSET"]["Y"], 0);

	adsSDPos->Cells[0][0] = "Name";
	adsSDPos->Cells[1][0] = "Type";
	adsSDPos->Cells[2][0] = "X";
	adsSDPos->Cells[3][0] = "Y";
	adsSDPos->Cells[4][0] = "SizeX";
	adsSDPos->Cells[5][0] = "SizeY";
	adsSDPos->Cells[6][0] = "GlassShape";


	int ChildCount = EtcData->GetChildCount("DATASECTION|NAVI|SDPOS");

	adsSDPos->RowCount = ChildCount + 1;

	String Header = "BL_";
	String Name = "";
	String CheckExist = "";
	int Index = 1;
	for (int i = 1; i <= ChildCount; i++)
	{
		Name = Header + IntToStr(Index);

		CheckExist = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "Name");

		if (CheckExist == "")
		{
			Header = "TS_";
			Index = 1;
			Name = "TS_" + IntToStr(Index);
		}

		adsSDPos->Cells[0][i] = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "Name");
		adsSDPos->Cells[1][i] = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "Type");


		adsSDPos->Cells[2][i] = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "PosX");
		adsSDPos->Cells[3][i] = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "PosY");
		adsSDPos->Cells[4][i] = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "SizeX");
		adsSDPos->Cells[5][i] = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "SizeY");
		adsSDPos->Cells[6][i] = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "GlassShape");

		s_StageNavi.SD_Pos[i-1].name       = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "Name");
		s_StageNavi.SD_Pos[i-1].Type       = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "Type");
		s_StageNavi.SD_Pos[i-1].posx       = StrToFloatDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "PosX"),0);
		s_StageNavi.SD_Pos[i-1].posy       = StrToFloatDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "PosY"),0);
		s_StageNavi.SD_Pos[i-1].sizex 	   = StrToFloatDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "SizeX"),0);
		s_StageNavi.SD_Pos[i-1].sizey      = StrToFloatDef(EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "SizeY"),0);
		s_StageNavi.SD_Pos[i-1].GlassShape = EtcData->GetAttribute("DATASECTION|NAVI|SDPOS",Name, "GlassShape");
		Index++;
	}

}
//---------------------------------------------------------------------------

void TfrmEtcData::SaveNavi()
{
	EtcData->SetDefaultPath = "DATASECTION|NAVI";
	EtcData->Value["Stage Base"]["X"] 			= edtStageBaseX->Text;
	EtcData->Value["Stage Base"]["Y"] 			= edtStageBaseY->Text;

	EtcData->Value["Glass Base_A_0"]["X"] 			= edtGlassBaseX_A_0->Text;
	EtcData->Value["Glass Base_A_0"]["Y"] 			= edtGlassBaseY_A_0->Text;
	EtcData->Value["Glass Base_A_90"]["X"] 			= edtGlassBaseX_A_90->Text;
	EtcData->Value["Glass Base_A_90"]["Y"] 			= edtGlassBaseY_A_90->Text;
	EtcData->Value["Glass Base_A_180"]["X"] 		= edtGlassBaseX_A_180->Text;
	EtcData->Value["Glass Base_A_180"]["Y"] 		= edtGlassBaseY_A_180->Text;
	EtcData->Value["Glass Base_A_270"]["X"] 		= edtGlassBaseX_A_270->Text;
	EtcData->Value["Glass Base_A_270"]["Y"] 		= edtGlassBaseY_A_270->Text;

	EtcData->Value["Glass Base_B_0"]["X"] 			= edtGlassBaseX_B_0->Text;
	EtcData->Value["Glass Base_B_0"]["Y"] 			= edtGlassBaseY_B_0->Text;
	EtcData->Value["Glass Base_B_90"]["X"] 			= edtGlassBaseX_B_90->Text;
	EtcData->Value["Glass Base_B_90"]["Y"] 			= edtGlassBaseY_B_90->Text;
	EtcData->Value["Glass Base_B_180"]["X"] 		= edtGlassBaseX_B_180->Text;
	EtcData->Value["Glass Base_B_180"]["Y"] 		= edtGlassBaseY_B_180->Text;
	EtcData->Value["Glass Base_B_270"]["X"] 		= edtGlassBaseX_B_270->Text;
	EtcData->Value["Glass Base_B_270"]["Y"] 		= edtGlassBaseY_B_270->Text;

	s_StageNavi.Stage_BaseX	   = StrToFloatDef(edtStageBaseX->Text,0);
	s_StageNavi.Stage_BaseY	   = StrToFloatDef(edtStageBaseY->Text,0);

	s_StageNavi.Glass_BaseX_A_0	   	   = StrToFloatDef(edtGlassBaseX_A_0->Text,0);
	s_StageNavi.Glass_BaseX_A_0	   	   = StrToFloatDef(edtGlassBaseY_A_0->Text,0);
	s_StageNavi.Glass_BaseX_A_90	   = StrToFloatDef(edtGlassBaseX_A_90->Text,0);
	s_StageNavi.Glass_BaseX_A_90	   = StrToFloatDef(edtGlassBaseY_A_90->Text,0);
	s_StageNavi.Glass_BaseX_A_180	   = StrToFloatDef(edtGlassBaseX_A_180->Text,0);
	s_StageNavi.Glass_BaseX_A_180	   = StrToFloatDef(edtGlassBaseY_A_180->Text,0);
	s_StageNavi.Glass_BaseX_A_270	   = StrToFloatDef(edtGlassBaseX_A_270->Text,0);
	s_StageNavi.Glass_BaseX_A_270	   = StrToFloatDef(edtGlassBaseY_A_270->Text,0);

	s_StageNavi.Glass_BaseX_B_0 	   = StrToFloatDef(edtGlassBaseX_B_0->Text,0);
	s_StageNavi.Glass_BaseX_B_0        = StrToFloatDef(edtGlassBaseY_B_0->Text,0);
	s_StageNavi.Glass_BaseX_B_90       = StrToFloatDef(edtGlassBaseX_B_90->Text,0);
	s_StageNavi.Glass_BaseX_B_90       = StrToFloatDef(edtGlassBaseY_B_90->Text,0);
	s_StageNavi.Glass_BaseX_B_180      = StrToFloatDef(edtGlassBaseX_B_180->Text,0);
	s_StageNavi.Glass_BaseX_B_180      = StrToFloatDef(edtGlassBaseY_B_180->Text,0);
	s_StageNavi.Glass_BaseX_B_270      = StrToFloatDef(edtGlassBaseX_B_270->Text,0);
	s_StageNavi.Glass_BaseX_B_270      = StrToFloatDef(edtGlassBaseY_B_270->Text,0);

	EtcData->Value["FLOFFSET"]["X"] 		= edtOffsetFLX->Text;
	EtcData->Value["FLOFFSET"]["Y"] 		= edtOffsetFLY->Text;
	EtcData->Value["FROFFSET"]["X"] 		= edtOffsetFRX->Text;
	EtcData->Value["FROFFSET"]["Y"] 		= edtOffsetFRY->Text;
	EtcData->Value["RLOFFSET"]["X"] 		= edtOffsetRLX->Text;
	EtcData->Value["RLOFFSET"]["Y"] 		= edtOffsetRLY->Text;
	EtcData->Value["RROFFSET"]["X"] 		= edtOffsetRRX->Text;
	EtcData->Value["RROFFSET"]["Y"] 		= edtOffsetRRY->Text;

	s_StageNavi.FL_OffsetX		   	= StrToFloatDef(edtOffsetFLX->Text, 0);
	s_StageNavi.FL_OffsetY		   	= StrToFloatDef(edtOffsetFLY->Text, 0);
	s_StageNavi.FR_OffsetX		   	= StrToFloatDef(edtOffsetFRX->Text, 0);
	s_StageNavi.FR_OffsetY		   	= StrToFloatDef(edtOffsetFRY->Text, 0);
	s_StageNavi.RL_OffsetX		   	= StrToFloatDef(edtOffsetRLX->Text, 0);
	s_StageNavi.RL_OffsetY		   	= StrToFloatDef(edtOffsetRLY->Text, 0);
	s_StageNavi.RR_OffsetX		   	= StrToFloatDef(edtOffsetRRX->Text, 0);
	s_StageNavi.RR_OffsetY		   	= StrToFloatDef(edtOffsetRRY->Text, 0);
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::adsSDPosSelectCell(TObject *Sender, int ACol,
      int ARow, bool &CanSelect)
{
	String name = "";
	TPanel* tmp;

	for(int i = 1; i <= MAX_SDPOS; i++)
	{
		name = "";
		name = name + "p" + adsSDPos->Cells[0][i];
		tmp = dynamic_cast<TPanel*>(FindComponent(name.LowerCase()));
		if( tmp != NULL && tmp->Font->Color == clRed )
		{
			tmp->Font->Color = clBlack;
			break;
		}
	}
	name = "";
	name = name + "p" + adsSDPos->Cells[0][ARow];
	tmp = dynamic_cast<TPanel*>(FindComponent(name.LowerCase()));
	if( tmp != NULL ) tmp->Font->Color = clRed;
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::btnFLSetClick(TObject *Sender)
{
	edtOffsetFLX ->Text = FormatFloat("0.0", HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	edtOffsetFLY ->Text = FormatFloat("0.0", HWEngine->ReadLP["FRONT_GANTRY"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::btnFRSetClick(TObject *Sender)
{
	float flx = StrToFloat(edtOffsetFLX->Text);
	float fly = StrToFloat(edtOffsetFLY->Text);

	edtOffsetFRX ->Text = FormatFloat("0.0", HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - flx);
	edtOffsetFRY ->Text = FormatFloat("0.0", HWEngine->ReadLP["FRONT_GANTRY"] - fly);
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::btnRLSetClick(TObject *Sender)
{
	float flx = StrToFloat(edtOffsetFLX->Text);
	float fly = StrToFloat(edtOffsetFLY->Text);

	edtOffsetRLX ->Text = FormatFloat("0.0", HWEngine->ReadLP["REAR_LEFT_HEAD"] - flx);
	edtOffsetRLY ->Text = FormatFloat("0.0", HWEngine->ReadLP["REAR_GANTRY"] - fly);
}
//---------------------------------------------------------------------------


void __fastcall TfrmEtcData::btnRRSetClick(TObject *Sender)
{
	float flx = StrToFloat(edtOffsetFLX->Text);
	float fly = StrToFloat(edtOffsetFLY->Text);

	edtOffsetRRX ->Text = FormatFloat("0.0", HWEngine->ReadLP["REAR_RIGHT_HEAD"] - flx);
	edtOffsetRRY ->Text = FormatFloat("0.0", HWEngine->ReadLP["REAR_GANTRY"] - fly);
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::FLMoveClick(TObject *Sender)
{
	JobDataList->Variable["MoveLinearAll"]["FL"] = StrToFloat(Trim(edtOffsetFLX->Text));
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = StrToFloat(Trim(edtOffsetFLY->Text));
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::FRMoveClick(TObject *Sender)
{
	float flx = StrToFloat(edtOffsetFLX->Text);
	float fly = StrToFloat(edtOffsetFLY->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(flx + StrToFloat(Trim(edtOffsetFRX->Text)));
	JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(fly + StrToFloat(Trim(edtOffsetFRY->Text)));
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::RLMoveClick(TObject *Sender)
{
	float flx = StrToFloat(edtOffsetFLX->Text);
	float fly = StrToFloat(edtOffsetFLY->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(flx + StrToFloat(Trim(edtOffsetRLX->Text)));
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(fly + StrToFloat(Trim(edtOffsetRLY->Text)));
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------


void __fastcall TfrmEtcData::RRMoveClick(TObject *Sender)
{
	float flx = StrToFloat(edtOffsetFLX->Text);
	float fly = StrToFloat(edtOffsetFLY->Text);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = FloatToStr(flx + StrToFloat(Trim(edtOffsetRRX->Text)));
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(fly + StrToFloat(Trim(edtOffsetRRY->Text)));
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::sbtnStageBaseMoveClick(TObject *Sender)
{
	if( cboxType->Text == "" ) return;
	if(( cboxType->Text == "A" && cboxType->Text == "B" ) && cboxAngle->Text == "" ) return;

	int ret = MessageDlg("Do you want to move to Center Positon?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	String sBaseX = "";
	String sBaseY = "";

	if( cboxType->Text == "A" )
	{
		if( cboxAngle->Text == "0" )
		{
			sBaseX = edtGlassBaseX_A_0->Text;
			sBaseY = edtGlassBaseY_A_0->Text;
		}
		else if( cboxAngle->Text == "90" )
		{
			sBaseX = edtGlassBaseX_A_90->Text;
			sBaseY = edtGlassBaseY_A_90->Text;
		}
		else if( cboxAngle->Text == "180" )
		{
			sBaseX = edtGlassBaseX_A_180->Text;
			sBaseY = edtGlassBaseY_A_180->Text;
		}
		else
		{
			sBaseX = edtGlassBaseX_A_270->Text;
			sBaseY = edtGlassBaseY_A_270->Text;
		}
	}
	else if( cboxType->Text == "B" )
	{
		if( cboxAngle->Text == "0" )
		{
			sBaseX = edtGlassBaseX_B_0->Text;
			sBaseY = edtGlassBaseY_B_0->Text;
		}
		else if( cboxAngle->Text == "90" )
		{
			sBaseX = edtGlassBaseX_B_90->Text;
			sBaseY = edtGlassBaseY_B_90->Text;
		}
		else if( cboxAngle->Text == "180" )
		{
			sBaseX = edtGlassBaseX_B_180->Text;
			sBaseY = edtGlassBaseY_B_180->Text;
		}
		else
		{
			sBaseX = edtGlassBaseX_B_270->Text;
			sBaseY = edtGlassBaseY_B_270->Text;
		}
	}
	else  // Full
	{
		sBaseX = edtStageBaseX->Text;
		sBaseY = edtStageBaseY->Text;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = sBaseX;
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = sBaseY;
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::sbtnLinDisResetClick(TObject *Sender)
{
	// Kevin Add : Linear Distance
	edtDisFL->Text = "0";
	edtDisFR->Text = "0";
	edtDisFG->Text = "0";
	edtDisRL->Text = "0";
	edtDisRR->Text = "0";
	edtDisRG->Text = "0";

	EtcData->SetDefaultPath = "DATASECTION|LINEAR_DISTANCE";

	EtcData->Value["Front left"  ]["Value"] = edtDisFL->Text;
	EtcData->Value["Front right" ]["Value"] = edtDisFR->Text;
	EtcData->Value["Front gantry"]["Value"] = edtDisFG->Text;
	EtcData->Value["Rear left"   ]["Value"] = edtDisRL->Text;
	EtcData->Value["Rear right"  ]["Value"] = edtDisRR->Text;
	EtcData->Value["Rear gantry" ]["Value"] = edtDisRG->Text;

	AutoLinear->s_LinDistance.FL = StrToFloat(EtcData->Value["Front left"  ]["Value"]);
	AutoLinear->s_LinDistance.FR = StrToFloat(EtcData->Value["Front right" ]["Value"]);
	AutoLinear->s_LinDistance.FG = StrToFloat(EtcData->Value["Front gantry"]["Value"]);
	AutoLinear->s_LinDistance.RL = StrToFloat(EtcData->Value["Rear left"   ]["Value"]);
	AutoLinear->s_LinDistance.RR = StrToFloat(EtcData->Value["Rear right"  ]["Value"]);
	AutoLinear->s_LinDistance.RG = StrToFloat(EtcData->Value["Rear gantry" ]["Value"]);
}
//---------------------------------------------------------------------------

void TfrmEtcData::LoadEngOption()
{
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
	edtEQPName->Text = EtcData->Value["EQP NAME"]["Value"];
	edtEQPType->Text = EtcData->Value["EQP TYPE"]["Value"];

	Version.EQP_TYPE = StrToIntDef(EtcData->Value["EQP TYPE"]["Value"],1);

	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
		chkGrip_SW->Checked = true;
	else
		chkGrip_SW->Checked = false;

	if( EtcData->Value["BOX TEMP LIMIT USED"]["Value"] == "TRUE" )
		chkBOXTempLimitUsed->Checked = true;
	else
		chkBOXTempLimitUsed->Checked = false;

	edtBoxTempLimit->Text = EtcData->Value["BOX TEMP LIMIT"]["Value"];

	if( EtcData->Value["MCC USED"]["Value"] == "TRUE" )
		chkMCCUsed->Checked = true;
	else
		chkMCCUsed->Checked = false;

	if( EtcData->Value["TESTER FDC USED"]["Value"] == "TRUE" )
		chkTesterFDCUsed->Checked = true;
	else
		chkTesterFDCUsed->Checked = false;

	edtTesterFDC_Gls_Cnt->Text 	= 	EtcData->Value["TESTER FDC GLASS COUNT"]["Value"];

	edtImageUploadPath->Text 	=	EtcData->Value["IMAGE UPLOAD PATH"]["Value"];

	if( EtcData->Value["LINEAR SQUARENESS"]["Value"] == "TRUE" )
		chkLinearSquareness->Checked = true;
	else
		chkLinearSquareness->Checked = false;

	if( EtcData->Value["Random ESVM Used"]["Value"] == "TRUE" )
		chkRandomESVMUsed->Checked = true;
	else
		chkRandomESVMUsed->Checked = false;
}

//---------------------------------------------------------------------------

void TfrmEtcData::SaveEngOption()
{
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
	EtcData->Value["EQP NAME"]["Value"] = edtEQPName->Text;
	EtcData->Value["EQP TYPE"]["Value"] = edtEQPType->Text;

	Version.EQP_TYPE = StrToIntDef(edtEQPType->Text,1);

	EtcData->Value["SMARK"]["Value"] = chkGrip_SW->Checked ? "TRUE" : "FALSE";

	EtcData->Value["BOX TEMP LIMIT USED"]["Value"] = chkBOXTempLimitUsed->Checked ? "TRUE" : "FALSE";
	EtcData->Value["BOX TEMP LIMIT"]["Value"] = edtBoxTempLimit->Text;

	EtcData->Value["MCC USED"]["Value"] = chkMCCUsed->Checked ? "TRUE" : "FALSE";
	EtcData->Value["TESTER FDC USED"]["Value"] = chkTesterFDCUsed->Checked ? "TRUE" : "FALSE";
	EtcData->Value["TESTER FDC GLASS COUNT"]["Value"] = edtTesterFDC_Gls_Cnt->Text;

	EtcData->Value["IMAGE UPLOAD PATH"]["Value"] = edtImageUploadPath->Text;

	EtcData->Value["LINEAR SQUARENESS"]["Value"] = chkLinearSquareness->Checked ? "TRUE" : "FALSE";

	EtcData->Value["Random ESVM Used"]["Value"] = chkRandomESVMUsed->Checked ? "TRUE" : "FALSE";
}

void __fastcall TfrmEtcData::Button1Click(TObject *Sender)
{
	RunData->RunData["RUN"]["INIT"] = "INIT";
}
//---------------------------------------------------------------------------


void __fastcall TfrmEtcData::Button2Click(TObject *Sender)
{
	ESVMMng->MapDataLoad();
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcData::Button3Click(TObject *Sender)
{
	ESVMMng->NotUse = !ESVMMng->NotUse;
}
//---------------------------------------------------------------------------
//Shinbh	20230412	:	[add] LightCurtain Muting
void __fastcall TfrmEtcData::btnMutingClick(TObject *Sender)
{
//	if(RunData->RunData["RUN"]["MODE"] == "AUTO")

	if(HWEngine->OnOff["AUTO_MODE"] == ioOn)
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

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

void __fastcall TfrmEtcData::tmrETCTimer(TObject *Sender)
{
	tmrETC->Enabled = false;

	if(HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"] == ioOff || HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"] == ioOff)
	{
		pnlMuting->Caption = "OFF";
		pnlMuting->Color = clRed;
	}
	else
	{
		pnlMuting->Caption = "ON";
		pnlMuting->Color = clLime;
	}

	if( cboxType->Text == "Full" )
	{
		cboxAngle->Enabled = false;
	}
	else
	{
		cboxAngle->Enabled = true;
	}

	tmrETC->Enabled = true;
}
//---------------------------------------------------------------------------

