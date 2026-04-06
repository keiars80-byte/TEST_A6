//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmRunData.h"

#include <memory>

#include "uXMLEtcData.h"
#include "uXMLRunData.h"

#include "uCommon.h"
#include "uDMCIMComm.h"

#include "uLanguageConvertor.h"  // Kevin add : Language convertor


#include "uAutoLinear.h"
#include "u_GlobarVar.h"

#include "uTLSeq.h"
#include "uHCSeq.h"
#include "uAutoMeasure.h"
#include "uXMLPPID_4Head2.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"

TfrmRunData *frmRunData;

//---------------------------------------------------------------------------
__fastcall TfrmRunData::TfrmRunData(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

int TfrmRunData::AddGrid(TAdvStringGrid *grid, int Count, char *Name, ...)
{
	TStringList *NameList = new TStringList;

	va_list ap;

	va_start(ap, Name);

    String JobName ;
    JobName = Name;

	char *tmpName ;

	NameList->Add(Trim(JobName));
	for (int i = 0; i < Count - 1; i++)
	{
		tmpName = va_arg(ap, char * );
        JobName = tmpName;
		NameList->Add(Trim(JobName));
    }

	va_end(ap);

    int RowIndex = -1;
    if (grid->RowCount == 1 )
	{
        bool flag = false;
        for (int i = 0; i < NameList->Count ; i++)
        {
            if (Trim(grid->Cells[i][0]) != "")
            {
                flag = true;
            }
        }
        if (flag == false)
        {
            RowIndex = 0;
        }
    }

    if (RowIndex == -1)
    {
        grid->AddRow();
    }

    RowIndex = grid->RowCount - 1;
    for (int i = 0; i < NameList->Count ; i++)
    {
        grid->Cells[i][RowIndex] = NameList->Strings[i];
	}

	NameList->Clear();
	delete NameList;

	return RowIndex;
}
//---------------------------------------------------------------------------

void __fastcall TfrmRunData::FormShow(TObject *Sender)
{
    int row ;
	row = AddGrid(adsRunData, 2, "RUN"           , "");
    adsRunData->MergeCells(0, row, 2, 1);

    AddGrid(adsRunData, 2, "MODE"          , "AUTO");
	AddGrid(adsRunData, 2, "USER"          , "");

	row = AddGrid(adsRunData, 2, "LOT"           , "");
    adsRunData->MergeCells(0, row, 2, 1);

	AddGrid(adsRunData, 2, "PROCESS ID"       , "");
	AddGrid(adsRunData, 2, "PRODUCT ID"      , "");
	AddGrid(adsRunData, 2, "STEP ID"       , "");
	AddGrid(adsRunData, 2, "BATCH ID"       , "");
	AddGrid(adsRunData, 2, "LST TIME"         , "");

	row = AddGrid(adsRunData, 2, "GLASS"         , "");
	adsRunData->MergeCells(0, row, 2, 1);

	AddGrid(adsRunData, 2, "PROD TYPE"      , "");
	AddGrid(adsRunData, 2, "PROD KIND"          , "");
	AddGrid(adsRunData, 2, "GLASSID"          , "");
	AddGrid(adsRunData, 2, "PPID"        , "");
	AddGrid(adsRunData, 2, "GST TIME"          , ""); //"TIME"
//	AddGrid(adsRunData, 2, "STEPID"        , "");

	row = AddGrid(adsRunData, 2, "FRONT LEFT"    , "");
	adsRunData->MergeCells(0, row, 2, 1);

    AddGrid(adsRunData, 2, "GROUP"         , "");
	AddGrid(adsRunData, 2, "SUBSITE"           , "");

	row = AddGrid(adsRunData, 2, "FRONT RIGHT"   , "");
	adsRunData->MergeCells(0, row, 2, 1);

	AddGrid(adsRunData, 2, "GROUP"         , "");
	AddGrid(adsRunData, 2, "SUBSITE"           , "");

	row = AddGrid(adsRunData, 2, "REAR LEFT"     , "");
	adsRunData->MergeCells(0, row, 2, 1);

	AddGrid(adsRunData, 2, "GROUP"         , "");
	AddGrid(adsRunData, 2, "SUBSITE"           , "");

	row = AddGrid(adsRunData, 2, "REAR RIGHT"    , "");
    adsRunData->MergeCells(0, row, 2, 1);

    AddGrid(adsRunData, 2, "GROUP"         , "");
	AddGrid(adsRunData, 2, "SUBSITE"           , "");

	row = AddGrid(adsRunData, 2, "CONTACT"       , "");
    adsRunData->MergeCells(0, row, 2, 1);

	AddGrid(adsRunData, 2, "Front Left"    , "");
	AddGrid(adsRunData, 2, "Front Right"   , "");
	AddGrid(adsRunData, 2, "Rear Left"     , "");
	AddGrid(adsRunData, 2, "Rear Right"    , "");


	row = AddGrid(adsRunData, 2, "ETC"       , "");
    adsRunData->MergeCells(0, row, 2, 1);
    AddGrid(adsRunData, 2, "Glass count"    , "");

	row = AddGrid(adsRunData, 2, "LINEAR FOLLOW VALUE"       , "");
	adsRunData->MergeCells(0, row, 2, 1);

	AddGrid(adsRunData, 2, "FRONT_GANTRY1"    , "");
	AddGrid(adsRunData, 2, "FRONT_GANTRY2"    , "");
	AddGrid(adsRunData, 2, "FL_HEAD"   		  , "");
	AddGrid(adsRunData, 2, "FR_HEAD"      	  , "");
	AddGrid(adsRunData, 2, "REAR_GANTRY1"     , "");
	AddGrid(adsRunData, 2, "REAR_GANTRY2"     , "");
	AddGrid(adsRunData, 2, "RL_HEAD"    	  , "");
	AddGrid(adsRunData, 2, "RR_HEAD"   		  , "");

	if( Version.EQP_TYPE == 2 )
	{

	row = AddGrid(adsRunData, 2, "TEMP & TOP LIGHT"       , "");
	adsRunData->MergeCells(0, row, 2, 1);

	AddGrid(adsRunData, 2, "FL LIGHT"    , "");
	AddGrid(adsRunData, 2, "FR LIGHT"    , "");
	AddGrid(adsRunData, 2, "RL LIGHT"    , "");
	AddGrid(adsRunData, 2, "RR LIGHT"    , "");
	AddGrid(adsRunData, 2, "FL TEMP"    , "");
	AddGrid(adsRunData, 2, "FR TEMP"    , "");
	AddGrid(adsRunData, 2, "RL TEMP"    , "");
	AddGrid(adsRunData, 2, "RR TEMP"    , "");
    }



	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

    std::auto_ptr <TIniFile > iniF(new TIniFile(path));

    this->Left   = iniF->ReadInteger (this->Name , "LEFT"   , 0);
    this->Top    = iniF->ReadInteger (this->Name , "TOP"    , 0);
    this->Width  = iniF->ReadInteger (this->Name , "WIDTH"  , this->Width );
    this->Height = iniF->ReadInteger (this->Name , "HEIGHT" , this->Height);

    adsRunData->ColWidths[0] = (adsRunData->ClientWidth / 2) - 1;
	adsRunData->ColWidths[1] = (adsRunData->ClientWidth / 2) - 1;

	edtRunPercent->Text = "0.0";

	tmrRefresh->Enabled = true;

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void __fastcall TfrmRunData::adsRunDataGetCellColor(TObject *Sender, int ARow,
        int ACol, TGridDrawState AState, TBrush *ABrush, TFont *AFont)
{

    TAdvStringGrid *grid = (TAdvStringGrid *) Sender;

	if (grid->Cells[ACol][ARow] == "RUN")
	{
		ABrush->Color = 0x00d6d6d6;
		AFont->Color = clBlack;
        AFont->Style = TFontStyles() << fsBold;
        return;
	}

    if (grid->Cells[ACol][ARow] == "LOT")
    {
        ABrush->Color = 0x00d6d6d6 ;
		AFont->Color = clBlack;
        AFont->Style = TFontStyles() << fsBold;
        return;
    }

    if (grid->Cells[ACol][ARow] == "GLASS")
	{
        ABrush->Color = 0x00d6d6d6 ;
        AFont->Color = clBlack;
        AFont->Style = TFontStyles() << fsBold;
        return;
    }

    if (grid->Cells[ACol][ARow] == "FRONT LEFT")
	{
        ABrush->Color = 0x00d6d6d6 ;
        AFont->Color = clBlack;
        AFont->Style = TFontStyles() << fsBold;
        return;
	}

	if (grid->Cells[ACol][ARow] == "FRONT RIGHT")
    {
        ABrush->Color = 0x00d6d6d6 ;
        AFont->Color = clBlack;
        AFont->Style = TFontStyles() << fsBold;
        return;
	}

	if (grid->Cells[ACol][ARow] == "REAR LEFT")
	{
		ABrush->Color = 0x00d6d6d6 ;
		AFont->Color = clBlack;
		AFont->Style = TFontStyles() << fsBold;
		return;
	}

	if (grid->Cells[ACol][ARow] == "REAR RIGHT")
	{
        ABrush->Color = 0x00d6d6d6 ;
        AFont->Color = clBlack;
        AFont->Style = TFontStyles() << fsBold;
		return;
    }

    if (grid->Cells[ACol][ARow] == "CONTACT")
    {
        ABrush->Color = 0x00d6d6d6 ;
        AFont->Color = clBlack;
        AFont->Style = TFontStyles() << fsBold;
		return;
    }

    if (grid->Cells[ACol][ARow] == "ETC")
	{
		ABrush->Color = 0x00d6d6d6 ;
		AFont->Color = clBlack;
		AFont->Style = TFontStyles() << fsBold;
		return;
	}

	if( grid->Cells[ACol][ARow] == "LINEAR FOLLOW VALUE" )
	{
		ABrush->Color = 0x00d6d6d6 ;
		AFont->Color = clBlack;
		AFont->Style = TFontStyles() << fsBold;
		return;
	}
	if( grid->Cells[ACol][ARow] == "TEMP & TOP LIGHT" )
	{
		ABrush->Color = 0x00d6d6d6 ;
		AFont->Color = clBlack;
		AFont->Style = TFontStyles() << fsBold;
		return;
	}

    if (ACol == 0)
    {
		AFont->Color = clWhite;
	}
	if (ACol == 1)
	{
		AFont->Color = 0x005bbfa6;
    }
}

//---------------------------------------------------------------------------

void __fastcall TfrmRunData::adsRunDataGetAlignment(TObject *Sender, int ARow,
        int ACol, TAlignment &HAlign, TVAlignment &VAlign)
{
	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
	if (grid->Cells[ACol][ARow] == "RUN")
    {
        HAlign = taLeftJustify;
        return;
    }

	if (grid->Cells[ACol][ARow] == "LOT")
	{
        HAlign = taLeftJustify;
        return;
    }

	if (grid->Cells[ACol][ARow] == "GLASS")
	{
		HAlign = taLeftJustify;
		return;
	}

	if (grid->Cells[ACol][ARow] == "FRONT LEFT")
	{
		HAlign = taLeftJustify;
		return;
	}

	if (grid->Cells[ACol][ARow] == "FRONT RIGHT")
	{
		HAlign = taLeftJustify;
		return;
    }
	if (grid->Cells[ACol][ARow] == "REAR LEFT")
	{
		HAlign = taLeftJustify;
		return;
	}
	if (grid->Cells[ACol][ARow] == "REAR RIGHT")
	{
        HAlign = taLeftJustify;
        return;
    }

    if (grid->Cells[ACol][ARow] == "CONTACT")
	{
        HAlign = taLeftJustify;
        return;
    }
    if (grid->Cells[ACol][ARow] == "ETC")
    {
		HAlign = taLeftJustify;
		return;
	}
	if( grid->Cells[ACol][ARow] == "LINEAR FOLLOW VALUE" )
	{
		HAlign = taLeftJustify;
		return;
	}
	if( grid->Cells[ACol][ARow] == "TEMP & TOP LIGHT" )
	{
		HAlign = taLeftJustify;
		return;
	}

    HAlign = taCenter;
}
//---------------------------------------------------------------------------

void __fastcall TfrmRunData::tmrRefreshTimer(TObject *Sender)
{
	AutoLinear->FollowCheck();
	AutoLinear->CheckLinearPosition();  //Shinbh 20200819	:	Linear Position Check (FDC)
	AutoLinear->SpeedCheck();	        //Shinbh	20200819	:	Linear Speed Check (FDC)

	//Shinbh 20200918	:	[Add] Tester Comm
	DMCIMComm->GlassData["MODULETYPE"]     = s_GPIB.m_ModuleType;
    DMCIMComm->GlassData["MODULEID"]       = s_GPIB.m_ModuleID ;
    DMCIMComm->GlassData["HEADER_CODE"]    = s_GPIB.m_Code  ;

	Caption = "Run Data :" + IntToStr(adsRunData->Row);

	adsRunData->Cells[1][1 ] = RunData->RunData["RUN"]["MODE"];
	adsRunData->Cells[1][2 ] = RunData->RunData["RUN"]["USER"];

	adsRunData->Cells[1][4 ] = RunData->RunData["GLASS"]["LOTID"];
	adsRunData->Cells[1][5 ] = RunData->RunData["GLASS"]["PRODID"];
	adsRunData->Cells[1][6 ] = RunData->RunData["GLASS"]["STEP_ID"];
	adsRunData->Cells[1][7 ] = RunData->RunData["GLASS"]["BATCHID"];

	if (ElapseTimeList.Lot.Enabled)
	{
		adsRunData->Cells[1][8 ] = FormatDateTime("HH:NN:SS",Now() - ElapseTimeList.Lot.Time);
	}
	else
	{
		adsRunData->Cells[1][8 ] = "0";
	}

	adsRunData->Cells[1][10 ] = RunData->RunData["GLASS"]["PROD_TYPE"];
	adsRunData->Cells[1][11 ] = RunData->RunData["GLASS"]["PROD_KIND"];
	adsRunData->Cells[1][12 ] = RunData->RunData["GLASS"]["GLASSID"];
	adsRunData->Cells[1][13 ] = RunData->RunData["GLASS"]["PPID"];

	if (ElapseTimeList.Glass.Enabled)
	{
		adsRunData->Cells[1][14 ] = FormatDateTime("HH:NN:SS",Now() - ElapseTimeList.Glass.Time);
	}
	else
	{
		adsRunData->Cells[1][14 ] = "0";
	}

//	adsRunData->Cells[1][14 ] = DMCIMComm->GlassData["OPERID"];

	String data1 = RunData->RunData["MEA1"]["GROUP"];
	String data2 = RunData->RunData["MEA1"]["SUBSITE"];

	if( data1 == "" ) data1 = "-";
	if( data2 == "" ) data2 = "-";

	adsRunData->Cells[1][16 ] =  data1;
	adsRunData->Cells[1][17 ] =  data2;

	data1 = RunData->RunData["MEA2"]["GROUP"];
	data2 = RunData->RunData["MEA2"]["SUBSITE"];

	if( data1 == "" ) data1 = "-";
	if( data2 == "" ) data2 = "-";

	adsRunData->Cells[1][19 ] =  data1;
	adsRunData->Cells[1][20 ] =  data2;

	data1 = RunData->RunData["MEA3"]["GROUP"];
	data2 = RunData->RunData["MEA3"]["SUBSITE"];

	if( data1 == "" ) data1 = "-";
	if( data2 == "" ) data2 = "-";

	adsRunData->Cells[1][22 ] =  data1;
	adsRunData->Cells[1][23 ] =  data2;

	data1 = RunData->RunData["MEA4"]["GROUP"];
	data2 = RunData->RunData["MEA4"]["SUBSITE"];

	if( data1 == "" ) data1 = "-";
	if( data2 == "" ) data2 = "-";

	adsRunData->Cells[1][25 ] =  data1;
	adsRunData->Cells[1][26 ] =  data2;

	EtcData->SetDefaultPath = "DATASECTION|CONTACT_COUNT";

	adsRunData->Cells[1][28 ] = EtcData->Value["Front left"]["Value"];
	adsRunData->Cells[1][29 ] = EtcData->Value["Front right"]["Value"];
	adsRunData->Cells[1][30 ] = EtcData->Value["Rear left"]["Value"];
	adsRunData->Cells[1][31 ] = EtcData->Value["Rear right" ]["Value"];

	if( StrToInt(EtcData->Value["Front left"]["Value"])  > StrToInt(EtcData->Value["Front left"]["Max"]) ) 	{	adsRunData->CellProperties[1][28]->BrushColor = clRed; }
	else                                                                                					{	adsRunData->CellProperties[1][28]->BrushColor = clGray; }
	if( StrToInt(EtcData->Value["Front right"]["Value"]) > StrToInt(EtcData->Value["Front right"]["Max"]) ) {	adsRunData->CellProperties[1][29]->BrushColor = clRed; }
	else                                                                                					{	adsRunData->CellProperties[1][29]->BrushColor = clGray; }
	if( StrToInt(EtcData->Value["Rear left"]["Value"]) > StrToInt(EtcData->Value["Rear left"]["Max"]) ) 	{	adsRunData->CellProperties[1][30]->BrushColor = clRed; }
	else                                                                                					{	adsRunData->CellProperties[1][30]->BrushColor = clGray; }
	if( StrToInt(EtcData->Value["Rear right"]["Value"]) > StrToInt(EtcData->Value["Rear right"]["Max"]) ) 	{	adsRunData->CellProperties[1][31]->BrushColor = clRed; }
	else                                                                                					{	adsRunData->CellProperties[1][31]->BrushColor = clGray; }

	EtcData->SetDefaultPath = "DATASECTION|ETC";
	adsRunData->Cells[1][33 ] = EtcData->Value["Glass count"]["Value"];

	int i =0 ;

	while( i < 8 )
	{
		adsRunData->Cells[1][i+35] = FormatFloat("0.0", AutoLinear->LinFollow.Head[i]);
		++i;
	}

	if( Version.EQP_TYPE == 2 )
	{
		adsRunData->Cells[1][44] = FormatFloat("0", TL_NowNit[0]);
		adsRunData->Cells[1][45] = FormatFloat("0", TL_NowNit[1]);
		adsRunData->Cells[1][46] = FormatFloat("0", TL_NowNit[2]);
		adsRunData->Cells[1][47] = FormatFloat("0", TL_NowNit[3]);

		adsRunData->Cells[1][48] = FormatFloat("0.0", HCSeq[0]->Process_Temp);
		adsRunData->Cells[1][49] = FormatFloat("0.0", HCSeq[1]->Process_Temp);
		adsRunData->Cells[1][50] = FormatFloat("0.0", HCSeq[2]->Process_Temp);
		adsRunData->Cells[1][51] = FormatFloat("0.0", HCSeq[3]->Process_Temp);
    }

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		prgRunProgress->Max = PPID->MeaCnt; //s_StageNavi.GlassTegPos->Count;//StrToInt(PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "MEA_COUNT" ,"Value"));// s_StageNavi.RecipeTegPos->Count;
		prgRunProgress->Position = AutoMeasure->ProcessingCnt;

		if( prgRunProgress->Max != 0 )
		{
			edtRunPercent->Text = FormatFloat( "0.0", (100 * AutoMeasure->ProcessingCnt) / prgRunProgress->Max) + "%";
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmRunData::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrRefresh->Enabled = false;

	Action = caFree;
	frmRunData = NULL;
}
//---------------------------------------------------------------------------

