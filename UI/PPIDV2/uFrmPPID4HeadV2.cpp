//---------------------------------------------------------------------------

#include <vcl.h>
#include <memory>         // INI Files

#pragma hdrstop

#include "uFrmPPID4HeadV2.h"
#include "uFrmManualMain.h"	// JJangse 2018.06.11 : SemiAuto Interlock

#include "uJobDataList.h"

#include "uAutoGlassAlign.h"
#include "uAutoVision.h"
#include "uAutoMeasure.h"
#include "uAutoLinear.h"
#include "uAutoStage.h"
#include "uAutoRun.h"

#include "uXMLRunData.h"
#include "uXMLPosData.h"
#include "uXMLPPID_4Head2.h"
#include "uXMLEtcData.h"

#include "uDMCIMComm.h"

#include "uLanguageConvertor.h"  // Kevin add : Language convertor
#include "uLogCommon.h"
#include "uCommon.h"
#include "uHWCommon.h"
#include "uHWEngineObject.h"
#include "uJobEndMessage.h"

#include "uFrmEtcData.h"
#include "uFrmPosData.h"

#define SPACE_X_SIZE 0
#define SPACE_Y_SIZE 0

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "TreeList"
#pragma link "AdvSpin"
#pragma resource "*.dfm"

TfrmPPID4HeadV2 *frmPPID4HeadV2;

static bool active;
static bool fullscreen;
static bool glass;
static bool recipe;
static bool chklinear;

S_PPID sPPID;	// JJangse 2018.06.03 : Recipe Name Overlap Prevention
//---------------------------------------------------------------------------

__fastcall TfrmPPID4HeadV2::TfrmPPID4HeadV2(TComponent* Owner)
	: TForm(Owner)
{
	PPIDSetup  = new _XMLPPID4Head2;
	rdoAngle    = new TStringList;
    BLIOList    = new TStringList;
	rdoIonizer  = new TStringList;

	SetedStageAngle = 0;

	// Kevin Add 2016.01.06 : Auto Angle Offset
	NewFlagForAngleOffset = false;

	m_pRecipeDataList = new TStringList;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::FormDestroy(TObject *Sender)
{
	delete PPIDSetup;
	delete rdoAngle ;
	delete BLIOList ;
    delete rdoIonizer;

	InitRecipeTegPos();
	frmPPID4HeadV2 = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnOpenClick(TObject *Sender)
{
	String Path = OpenDialog("PPID\\", "PPID|*.xml");

	if (Path == "" ) return;
	Path = ExtractFileName(Path);
	Path = "PPID\\" + Path;

	PPIDSetup->Open(Path);

	String sFileName = ExtractFileName(Path);

	sFileName = sFileName.SubString(1,sFileName.Pos(".")-1).UpperCase();
	this->Caption = "PPID - " + sFileName;

//	int ppid_idx = StrToIntDef(sFileName.SubString(0,sFileName.Pos(",")-1),-1);
	int s_cnt = SAME_PPID_FIND(sFileName);//IntToStr(ppid_idx));

	if( s_cnt > 1 )
	{
		MessageDlg("The same file exists!!!\nPlease delete a file with the same name)", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LoadGeneral();
	LoadGroupPosition();
	LoadWizardGlassCoordinate();
	LoadMeasurePosition();

//	LoadBackLight();
	LoadTemperature();
	LoadMulti();
	LoadTopLight();

	cmbSubSite->Items->CommaText = PPIDSetup->ChildList("DATASECTION|SUBSITE");
	cmbSubSite->ItemIndex = 0;
	LoadSubSite(cmbSubSite->Text);

	recipe = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnBLCheckClick(TObject *Sender)
{
	int i = 0;

	float nxs, nxe, nys,nye, sizex,sizey;

	S_TEG_POS* tmp;

	double tmpX, tmpY;
	if( rdoGlassType->ItemIndex == 1 )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_0 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_0 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_1_0;//
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_90 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_90 - s_StageNavi.Stage_BaseY;
//			tmpX = s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_1_90;
//			tmpY = 0;
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_180 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_180 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = -(s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_1_180);
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_270 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_270 - s_StageNavi.Stage_BaseY;
//			tmpX = -(s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_1_270);
//			tmpY = 0;
		}
	}
	else if( rdoGlassType->ItemIndex == 2 )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_0 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_0 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = -(s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_2_0);
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_90 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_90 - s_StageNavi.Stage_BaseY;
//			tmpX = -(s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_2_90);
//			tmpY = 0;
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_180 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_180 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = (s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_2_180);
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_270 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_270 - s_StageNavi.Stage_BaseY;
//			tmpX = (s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_2_270);
//			tmpY = 0;
		}
	}
	else
	{
		tmpX = 0;
		tmpY = 0;
	}

	while( i < s_StageNavi.RecipeTegPos->Count )
	{
		tmp = (S_TEG_POS*)s_StageNavi.RecipeTegPos->Items[i];
		adsGroup->Cells[4][i+1] = "";

		tmp->BLIO = "";
		tmp->BLUse = "N";

		int j = 0;

		while( j < MAX_SDPOS )
		{
			sizex = s_StageNavi.SD_Pos[j].sizex;
			sizey = s_StageNavi.SD_Pos[j].sizey;

			rot(&nxs,&nys, s_StageNavi.SD_Pos[j].posx - sizex/2, s_StageNavi.SD_Pos[j].posy - sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);
			rot(&nxe,&nye, s_StageNavi.SD_Pos[j].posx + sizex/2, s_StageNavi.SD_Pos[j].posy + sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);

			if( nxs > nxe ) swap(nxs, nxe);
			if( nys > nye ) swap(nys, nye);

			if( s_StageNavi.SD_Pos[j].Type == "BL" )
			{
				if( tmp->PosX > nxs && tmp->PosX < nxe &&
					tmp->PosY > nys && tmp->PosY < nye )
				{
					tmp->BLIO = s_StageNavi.SD_Pos[j].IO;
			    	tmp->BLUse= "Y";
					adsGroup->Cells[4][i+1] = tmp->BLIO;
					break;
				}
			}
			++j;
		}
		++i;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::FormShow(TObject *Sender)
{
	adsMeasure->ColCount = 33;
	adsMeasure->RowCount = 2;

	InitPageIndex(this);
	InitGrid();

	if( HWEngine->IOExist["FL_TS_POWER"] )	{	tbBLTemp->TabVisible = true;	}
	else                            		{	tbBLTemp->TabVisible = false;	}

	InitVisionRecipe(); // Kevin add : Vision Recipe Selection
	InitTesterRecipe(); // Shinbh 20201119	:	Tester Recipe Selection

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

	std::auto_ptr <TIniFile > iniF(new TIniFile(path));
	this->Left   =  iniF->ReadInteger (this->Name , "LEFT"  , 0);
	this->Top    =  iniF->ReadInteger (this->Name , "TOP"   , 0);
	this->Width  =  iniF->ReadInteger (this->Name , "WIDTH" , this->Width   );
	this->Height =  iniF->ReadInteger (this->Name , "HEIGHT", this->Height  );

	DataInit();

	rdoStageAngle->ItemIndex = 0;
	rdoGlassType->ItemIndex = 0;

	tmrBtnView->Enabled = true;
	tmrView->Enabled = true;

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;

	m_sPathRecipeBody = ExtractFilePath(Application->ExeName)+"\\PPID\\RecipeBody\\";

	if( DirectoryExists(m_sPathRecipeBody) == false )
	{
		bool ret = ForceDirectories(m_sPathRecipeBody);
		if( ret == false )
		{
			String sLog = "[Fail] ForceDirectories - " + m_sPathRecipeBody;
			LogEqp->AddLog(sLog);
			return;
		}
	}
}
//---------------------------------------------------------------------------

int TfrmPPID4HeadV2::AddGrid(TAdvStringGrid *grid, int Count, char *Name, ...)
{
    //std::auto_ptr <TStringList > NameList(new TStringList);

    TStringList *NameList = new TStringList;

	va_list ap;

    va_start(ap, Name); /* °¡º¯ ÆÄ¶ó¸ÞÅÍ°¡ a ´ÙÀ½ºÎÅÍ ½ÃÀÛµÊÀ» ¾Ë¸² */

	String JobName ;
    JobName = Name;

	wchar_t *tmpName ;

    NameList->Add(Trim(JobName));
    for (int i = 0; i < Count - 1; i++)
    {
		tmpName = va_arg(ap, wchar_t * );
        JobName = tmpName;
        NameList->Add(Trim(JobName));
    }

    va_end(ap); /* °¡º¯ ÆÄ¶ó¸ÞÅÍ¸¦ ´Ù »ç¿ëÇÔ */

    int RowIndex = 0;
    if (grid->RowCount == 2 )
	{

        bool flag = false;
        for (int i = 0; i < NameList->Count ; i++)
        {
            if (Trim(grid->Cells[i][1]) != "")
            {
                flag = true;
            }
        }
        if (flag == false)
        {
            RowIndex = 1;
		}
    }

    if (RowIndex == 0)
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

void __fastcall TfrmPPID4HeadV2::adsGeneralGetEditorType(TObject *Sender,
        int ACol, int ARow, TEditorType &AEditor)
{
    TAdvStringGrid *grid = (TAdvStringGrid *) Sender;

    if (ACol == 1 && ARow == 2)
    {
        AEditor = edButton;
    }

    if (ACol == 1 && ARow == 3)
    {
		AEditor = edComboList;
		grid->ClearComboString();
		String Path = ExtractFilePath(Application->ExeName);
		grid->Combobox->Items->LoadFromFile(Path + "angle.dat");
	}

    if (ACol == 1 && (ARow == 7))
	{
        AEditor = edComboList;
		grid->ClearComboString();
		String Path = ExtractFilePath(Application->ExeName);
        grid->Combobox->Items->LoadFromFile(Path + "ionizer.dat");
	}
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::LoadGroupPosition()
{
	adsGroup->ClearAll();

	AnsiString data1, data2, data3, data4, data5, data6, data7, data8, data9;

	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
		adsGroup->ColCount = 7;
	}
	else
	{
		adsGroup->ColCount = 5;
	}
	adsGroup->RowCount = 2;


	adsGroup->Cells[0][0] = "";
	adsGroup->Cells[1][0] = "Name";
	adsGroup->Cells[2][0] = "X";
	adsGroup->Cells[3][0] = "Y";
	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
//		adsGroup->Cells[4][0] = "BL";
		adsGroup->Cells[4][0] = "TH";
		adsGroup->Cells[5][0] = "HCTYPE";
		adsGroup->Cells[6][0] = "PNLID";
	}
	else
	{
		adsGroup->Cells[4][0] = "PNLID";
	}


	adsGroup->ColWidths[0] = 30;
	adsGroup->ColWidths[1] = 40;
	adsGroup->ColWidths[2] = 100;
	adsGroup->ColWidths[3] = 100;
	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
//		adsGroup->ColWidths[4] = 60; //jeonjaehoon 20210713 : TL add
		adsGroup->ColWidths[4] = 60;
		adsGroup->ColWidths[5] = 80;
		adsGroup->ColWidths[6] = 80;
	}
	else
	{
		adsGroup->ColWidths[4] = 80;
	}

	InitRecipeTegPos();


	int GroupCount = PPIDSetup->GroupCount() ;
	PPIDSetup->FirstGroup()  ;

	adsGroup->RowCount =  GroupCount + 1;

	for (int i = 0; i < GroupCount; i++)
	{
		data1 = PPIDSetup->Group["Name"];
		data2 = PPIDSetup->Group["X_Position"];
		data3 = PPIDSetup->Group["Y_Position"];
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
//			data6 = PPIDSetup->Group["BLIO"]; //jeonjaehoon 20210713 : TL add
			data7 = PPIDSetup->Group["TEMP"];
			data8 = PPIDSetup->Group["HCTYPE"];
		}
//		else
//		{
			data9 = PPIDSetup->Group["PANEL_ID"];
//		}

		adsGroup->Cells[0][i+1] = "" ;
		adsGroup->Cells[1][i+1] = PPIDSetup->Group["Name"];
		adsGroup->Cells[2][i+1] = PPIDSetup->Group["X_Position"];
		adsGroup->Cells[3][i+1] = PPIDSetup->Group["Y_Position"];
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
//			adsGroup->Cells[4][i+1] = PPIDSetup->Group["BLIO"]; //jeonjaehoon 20210713 : TL add
			adsGroup->Cells[4][i+1] = PPIDSetup->Group["TEMP"];
			adsGroup->Cells[5][i+1] = PPIDSetup->Group["HCTYPE"];
			adsGroup->Cells[6][i+1] = PPIDSetup->Group["PANEL_ID"];
		}
		else
		{
			adsGroup->Cells[4][i+1] = PPIDSetup->Group["PANEL_ID"];
        }

//		AddGrid(adsGroup, 7, " ", data1.c_str(), data2.c_str(), data3.c_str(), data6.c_str(), data7.c_str(), data8.c_str() );

		PPIDSetup->GroupNextSibling() ;

		S_TEG_POS* tmp = new S_TEG_POS;

		tmp->TegName = data1;
		tmp->PosX    = StrToFloatDef(data2,0);
		tmp->PosY 	 = StrToFloatDef(data3,0);
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
//			tmp->BLIO	 = data6; //jeonjaehoon 20210713 : TL add
			tmp->HCUse	 = data7;
			tmp->HCType	 = data8;
		}
		else
		{
			tmp->PNLID   = data9;
		}

		// Kevin Error fix 2014.03.25 : PPID Draw error( Select area and RunReady area initialize )
		tmp->Select   = false;

		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			if( data6 != "" ) tmp->BLUse = "Y";
			else			  tmp->BLUse = "N";
		}
		else
		{
			tmp->BLUse = "N";
        }

		s_StageNavi.RecipeTegPos->Add((void*)tmp);
	}

	adsGroup->AddCheckBox( 0, 0, false, false);
	adsGroup->AddCheckBoxColumn(0,false,false) ;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsGroupGetEditorType(TObject *Sender, int ACol,
		int ARow, TEditorType &AEditor)
{

//	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;

//    if (ACol == 4)
//    {
//		AEditor = edComboList;
//        grid->ClearComboString();
////		String Path = ExtractFilePath(Application->ExeName);
//		grid->Combobox->Items->Clear();
//		for( int i = 0; i < MAX_BL_IO_NUM; i++ )
//		{
//			grid->Combobox->Items->Add(IntToStr(i+1));
//		}
////		grid->Combobox->Items->LoadFromFile(Path + "blio.dat");
//
//	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsGroupGetAlignment(TObject *Sender, int ARow,
        int ACol, TAlignment &HAlign, TVAlignment &VAlign)
{
    HAlign = taCenter;
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::AddToList( String sData)
{
	m_pRecipeDataList->Add(sData);
	LogEqp->AddLog(sData);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSaveClick(TObject *Sender)
{
	if( recipe == false )
	{
		MessageDlg("PPID is not selected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( cboxTesterRecipe->Text.Trim() == "" )
	{
		MessageDlg("Tester recipe 없음", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}


	if ( mrYes != MessageDlg("Do you want to save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0))
	{
		return;
	}

	String PPIDName = ExtractFileName(PPIDSetup->FileName());

	PPIDName = PPIDName.SubString(1,PPIDName.Pos(".")-1);

	PPIDName = UpperCase(PPIDName);

//	if( RunMode != Mode_None )
	if( RunData->RunData["RUN"]["MODE"] != "NONE" )
	{
		String sRunPPID = RunData->RunData["GLASS"]["PPID"];
		if( PPIDName == sRunPPID )
		{
			MessageDlg("진행 중인Recipe는 저장할 수 없습니다.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
	}

	m_sPathRecipeBodyName = m_sPathRecipeBody + PPIDName + ".txt";

	int Rev = StrToIntDef(edtRevision->Text, 0);
	edtRevision->Text = IntToStr(++Rev);
	TDateTime NowTime = Now();
	edtUpdateDate->Text = FormatDateTime("YYYYMMDDHHNNSS" , NowTime);

	SaveGeneral();
	SaveGroupPosition();
	String strSubSite = cmbSubSite->Text;

	//for(int nIdx=0; nIdx<cmbSubSite->GetCount(); nIdx++)
	{
		SaveSubSite(cmbSubSite->Text);
	}
	PPIDSetup->Save();
	String ErrMsg;

	CheckGroupToMea(true);
	if (CheckMeaError(ErrMsg) == false)
	{
//		MessageDlg("Invalid measure data.\nplease check", mtError, TMsgDlgButtons() << mbOK, 0);
		MessageDlg(ErrMsg, mtError, TMsgDlgButtons() << mbOK, 0);
		return ;
	}

	SaveMeasurePosition();
	SaveWizardGlassCoordinate();

//	SaveBackLight();
	SaveTemperature();
	SaveMulti();
	SaveTopLight();

	PPIDSetup->Save();

//	String Path = ExtractFilePath(Application->ExeName) + "PPID\\" + PPIDSetup->FileName();
	String Path = PPIDSetup->FileName();

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));
	String Path_D = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\Recipe\\" + PPIDName + ".xml";

	CopyFile(Path.c_str(), Path_D.c_str(), true);

	// 01. Load 1st Tab - General
	LoadGeneral();
	// 02. Load 2nd Tab - Group
	LoadGroupPosition();
	// 03. Load 3th Tab - SubSite
	// 04. Load 4th Tab - Measure
	LoadMeasurePosition();

	LoadWizardGlassCoordinate();

//	LoadBackLight();
	LoadTemperature();
	LoadMulti();
	LoadTopLight();

	cmbSubSite->Items->CommaText = PPIDSetup->ChildList("DATASECTION|SUBSITE");
	for(int nIdx=0; nIdx<cmbSubSite->GetCount(); nIdx++)
	{
		cmbSubSite->ItemIndex = nIdx;
		if( 0 == cmbSubSite->Text.Compare(strSubSite) )
		{
			LoadSubSite(cmbSubSite->Text);
			break;
		}
	}

	DMCIMComm->FireEvent("RECIPE_CHANGE_REPORT","M", PPIDName );
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::SaveGroupPosition()
{
	PPIDSetup->DeleteItem("DATASECTION|GROUP|POSITION") ;
	for (int i = 1; i < adsGroup->RowCount ; i++)
    {
		bool Succ = PPIDSetup->AddGroup()  ;
		if (Succ == false)
		{
			MessageDlg("Group Data Save Fail.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}

		PPIDSetup->Group["Name"]         = adsGroup->Cells[1][i];
		PPIDSetup->Group["X_Position"]   = adsGroup->Cells[2][i];
		PPIDSetup->Group["Y_Position"]   = adsGroup->Cells[3][i];
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
//			PPIDSetup->Group["BLIO"]         = adsGroup->Cells[4][i]; //jeonjaehoon 20210713 : TL add
			PPIDSetup->Group["TEMP"]		 = adsGroup->Cells[4][i];
			PPIDSetup->Group["HCTYPE"]		 = adsGroup->Cells[5][i];
			PPIDSetup->Group["PANEL_ID"]	 = adsGroup->Cells[6][i];
		}
		else
		{
			PPIDSetup->Group["PANEL_ID"]	 = adsGroup->Cells[4][i];
        }
	}

	LoadGroupPosition();	// JJangse 2018.06.03 : Group Position Display
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsGroupAutoInsertRow(TObject *Sender, int ARow)
{
	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;

	for (int i = 1; i < grid->RowCount; i++)
	{
		grid->Cells[1][i] = IntToStr(i);
	}

	// Kevin Modify : PPID Grid Error
	//------------------------------------------------------
	if (grid->HasCheckBox(0, grid->Row) == false)
		grid->AddCheckBox(0, grid->Row, false, false);
	if (grid->HasCheckBox(0, grid->Row+1) == false)
		grid->AddCheckBox(0, grid->Row+1, false, false);

	if( chkCopyInsert->Checked == true )
	{
		grid->Cells[2][ARow] = grid->Cells[2][ARow+1];
		grid->Cells[3][ARow] = grid->Cells[3][ARow+1];
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			grid->Cells[4][ARow] = grid->Cells[4][ARow+1];
			grid->Cells[5][ARow] = grid->Cells[5][ARow+1];
//			grid->Cells[6][ARow] = grid->Cells[6][ARow+1]; //jeonjaehoon 20210713 : TL add
        }
	}
	//------------------------------------------------------
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::LoadMeasurePosition()
{
	InitMeasureGrid();

	adsMeasure->AddCheckBox( 3, 0, false, false);
	adsMeasure->AddCheckBox( 8, 0, false, false);
	adsMeasure->AddCheckBox( 13, 0, false, false);
	adsMeasure->AddCheckBox( 18, 0, false, false);

	int i = 0;
	S_TEG_POS* tegpos;
	while( i < s_StageNavi.RecipeTegPos->Count )
	{
		tegpos = (S_TEG_POS*)s_StageNavi.RecipeTegPos->Items[i];
		tegpos->RunReady = false;
		++i;
	}

	chkMeasureHide->Checked = true;

	int MeasureCount = PPIDSetup->RecipeCount() ;

	PPIDSetup->InitRecipe() ;

	for (int i = 0; i < MeasureCount; i++)
	{
		int Index = AddGrid(adsMeasure, 2, "" , "");

		adsMeasure->Cells[1][Index] =  PPIDSetup->Recipe["Name"];
		adsMeasure->Cells[2][Index] =  PPIDSetup->Recipe["FL"];
		adsMeasure->AddCheckBox( 3, Index, false, false);
		adsMeasure->Cells[4][Index] =  PPIDSetup->Recipe["FLX"];
		adsMeasure->Cells[5][Index] =  PPIDSetup->Recipe["FLY"];
		adsMeasure->Cells[6][Index] =  PPIDSetup->Recipe["FLF"];

		adsMeasure->Cells[7][Index] =  PPIDSetup->Recipe["FR"];
		adsMeasure->AddCheckBox( 8, Index, false, false);
		adsMeasure->Cells[9][Index]  =  PPIDSetup->Recipe["FRX"];
		adsMeasure->Cells[10][Index] =  PPIDSetup->Recipe["FRY"];
		adsMeasure->Cells[11][Index] =  PPIDSetup->Recipe["FRF"];

		adsMeasure->Cells[12][Index] =  PPIDSetup->Recipe["RL"];
		adsMeasure->AddCheckBox( 13, Index, false, false);
		adsMeasure->Cells[14][Index] =  PPIDSetup->Recipe["RLX"];
		adsMeasure->Cells[15][Index] =  PPIDSetup->Recipe["RLY"];
		adsMeasure->Cells[16][Index] =  PPIDSetup->Recipe["RLF"];

		adsMeasure->Cells[17][Index] =  PPIDSetup->Recipe["RR"];
		adsMeasure->AddCheckBox( 18, Index, false, false);
		adsMeasure->Cells[19][Index] =  PPIDSetup->Recipe["RRX"];
		adsMeasure->Cells[20][Index] =  PPIDSetup->Recipe["RRY"];
		adsMeasure->Cells[21][Index] =  PPIDSetup->Recipe["RRF"];
		adsMeasure->Cells[22][Index] =  PPIDSetup->Recipe["SUBSITE"];

		if (PPIDSetup->Recipe["FL_CHECK"] == "True" )
			adsMeasure->SetCheckBoxState(3, Index, true);
		else
			adsMeasure->SetCheckBoxState(3, Index, false);

		if (PPIDSetup->Recipe["FR_CHECK"] == "True" )
			adsMeasure->SetCheckBoxState(8, Index, true);
		else
			adsMeasure->SetCheckBoxState(8, Index, false);

		if (PPIDSetup->Recipe["RL_CHECK"] == "True" )
			adsMeasure->SetCheckBoxState(13, Index, true);
		else
			adsMeasure->SetCheckBoxState(13, Index, false);

		if (PPIDSetup->Recipe["RR_CHECK"] == "True" )
			adsMeasure->SetCheckBoxState(18, Index, true);
		else
			adsMeasure->SetCheckBoxState(18, Index, false);

		int j = 0;
		while( j < s_StageNavi.RecipeTegPos->Count )
		{
			tegpos = (S_TEG_POS*)s_StageNavi.RecipeTegPos->Items[j];

			AnsiString DataFLNo = PPIDSetup->Recipe["FL"] ;
			AnsiString DataFLCheck = PPIDSetup->Recipe["FL_CHECK"] ;

			AnsiString DataFRNo = PPIDSetup->Recipe["FR"] ;
			AnsiString DataFRCheck = PPIDSetup->Recipe["FR_CHECK"] ;

			AnsiString DataRLNo = PPIDSetup->Recipe["RL"] ;
			AnsiString DataRLCheck = PPIDSetup->Recipe["RL_CHECK"] ;

			AnsiString DataRRNo = PPIDSetup->Recipe["RR"] ;
			AnsiString DataRRCheck = PPIDSetup->Recipe["RR_CHECK"] ;

			if( tegpos->TegName == DataFLNo &&
				DataFLCheck == "True"       )
			{
				tegpos->RunReady = true;
			}
			else if( tegpos->TegName == DataFRNo &&
				DataFRCheck == "True"       )
			{
				tegpos->RunReady = true;
			}
			else if( tegpos->TegName == DataRLNo &&
				DataRLCheck == "True"       )
			{
				tegpos->RunReady = true;
			}
			else if( tegpos->TegName == DataRRNo &&
				DataRRCheck == "True"       )
			{
				tegpos->RunReady = true;
			}

			++j;
		}

		PPIDSetup-> MeasureNextSibling()  ;

	}

	for (int i = 0; i < adsMeasure->RowCount; i++)
    {
		adsMeasure->AddCheckBox( 0, i, false, false);
    }

	adsMeasure->HideColumn(4);
    adsMeasure->HideColumn(5);
    adsMeasure->HideColumn(6);

    adsMeasure->HideColumn(9);
    adsMeasure->HideColumn(10);
    adsMeasure->HideColumn(11);

	adsMeasure->HideColumn(14);
	adsMeasure->HideColumn(15);
	adsMeasure->HideColumn(16);

	adsMeasure->HideColumn(19);
	adsMeasure->HideColumn(20);
	adsMeasure->HideColumn(21);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsMeasureGetEditorType(TObject *Sender,
        int ACol, int ARow, TEditorType &AEditor)
{
	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;

	if (ACol == 22)
	{
		AEditor = edComboList;
        grid->ClearComboString();
        grid->Combobox->Items->CommaText
			= PPIDSetup->ChildList("DATASECTION|SUBSITE");

	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsGroupCheckBoxClick(TObject *Sender, int ACol,
        int ARow, bool State)
{
	if (ARow == 0 && ACol == 0)
    {
        TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
        for (int i = 1; i < grid->RowCount; i++)
        {
			grid->SetCheckBoxState(0, i, State);
		}
	}

	else if( ARow == 0 )
	{
		int tmpCol= -1;
		TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
		for (int i = 0; i < grid->RowCount; i++)
		{
			if( ACol == 5 ) tmpCol = 5;
			else if( ACol == 6 ) tmpCol = 6;
			else if( ACol == 7 ) tmpCol = 7;
			else if( ACol == 8 ) tmpCol = 8;
			if (tmpCol > 0)
	            grid->SetCheckBoxState(tmpCol, i, State);
    	}
    }
	else if( ACol == 0 )
	{
		TAdvStringGrid *grid = (TAdvStringGrid *) Sender;

		grid->SetCheckBoxState(5, ARow, State);
		if( HWEngine->IOExist["H1_B1"] )
		{
			grid->SetCheckBoxState(6, ARow, State);
			grid->SetCheckBoxState(7, ARow, State);
//			grid->SetCheckBoxState(8, ARow, State); //jeonjaehoon 20210713 : TL add
		}
    }

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsGroupClickCell(TObject *Sender, int ARow,
        int ACol)
{
    if (ARow == 0 && ACol == 0)
    {
		bool State;
        TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
        grid->GetCheckBoxState(0, 0, State);
        grid->SetCheckBoxState(0, 0, !State);

        State = !State;
        for (int i = 1; i < grid->RowCount; i++)
        {
            grid->SetCheckBoxState(0, i, State);
        }
    }
}

//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsMeasureGetAlignment(TObject *Sender, int ARow,
        int ACol, TAlignment &HAlign, TVAlignment &VAlign)
{
	HAlign = taCenter;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsMeasureAutoInsertRow(TObject *Sender,
		int ARow)
{
	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
    for (int i = 1; i < grid->RowCount; i++)
    {
        grid->Cells[1][i] = IntToStr(i);
	}

	if (grid->HasCheckBox(0, grid->Row) == false)
		grid->AddCheckBox( 0, grid->Row, false, false);
	if (grid->HasCheckBox(3, grid->Row) == false)
		grid->AddCheckBox( 3, grid->Row, false, false);
	if (grid->HasCheckBox(8, grid->Row) == false)
		grid->AddCheckBox( 8, grid->Row, false, false);
	if (grid->HasCheckBox(13, grid->Row) == false)
		grid->AddCheckBox( 13, grid->Row, false, false);
	if (grid->HasCheckBox(18, grid->Row) == false)
		grid->AddCheckBox( 18, grid->Row, false, false);

	// Kevin Modify : PPID Grid Error
	if (grid->HasCheckBox(0, grid->Row+1) == false)
		grid->AddCheckBox( 0, grid->Row+1, false, false);
	if (grid->HasCheckBox(3, grid->Row+1) == false)
		grid->AddCheckBox( 3, grid->Row+1, false, false);
	if (grid->HasCheckBox(8, grid->Row+1) == false)
		grid->AddCheckBox( 8, grid->Row+1, false, false);
	if (grid->HasCheckBox(13, grid->Row+1) == false)
		grid->AddCheckBox( 13, grid->Row+1, false, false);
	if (grid->HasCheckBox(18, grid->Row+1) == false)
		grid->AddCheckBox( 18, grid->Row+1, false, false);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsMeasureCheckBoxClick(TObject *Sender,
        int ACol, int ARow, bool State)
{
    int tmpCol = ACol;

    if( ACol == 0 && ARow == 0 )
    {
        for (int i = 1; i < adsMeasure->RowCount; i++)
		{
			adsMeasure->SetCheckBoxState(0, i, State);
            adsMeasure->SetCheckBoxState(3, i, State);
			adsMeasure->SetCheckBoxState(8, i, State);
			adsMeasure->SetCheckBoxState(13, i, State);
			adsMeasure->SetCheckBoxState(18, i, State);
	}
    }
    else if( ARow == 0 )
    {
        for (int i = 0; i < adsMeasure->RowCount; i++)
        {
            if( ACol == 5 ) tmpCol = 8;
            else if( ACol == 7 ) tmpCol = 13;
			else if( ACol == 9 ) tmpCol = 18;

			adsMeasure->SetCheckBoxState(tmpCol, i, State);
    	}
    }
    else if( ACol == 0 )
    {

    	adsMeasure->SetCheckBoxState(3, ARow, State);
    	adsMeasure->SetCheckBoxState(8, ARow, State);
		adsMeasure->SetCheckBoxState(13, ARow, State);
		adsMeasure->SetCheckBoxState(18, ARow, State);
	}

    adsMeasure->Refresh();
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::SaveMeasurePosition()
{

	PPIDSetup->DeleteItem("DATASECTION|MEASURE") ;

//	int MeaCnt = 0;

	for (int i = 1; i < adsMeasure->RowCount ; i++)
	{

		bool Succ =  PPIDSetup->AddMeasure() ;
		if (Succ == false)
		{
			MessageDlg("Measure Data Save Fail.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}

		PPIDSetup->Recipe["Name"]       = adsMeasure->Cells[1][i];
		PPIDSetup->Recipe["FL"]         = adsMeasure->Cells[2][i];
		PPIDSetup->Recipe["FLX"]        = adsMeasure->Cells[4][i];
		PPIDSetup->Recipe["FLY"]        = adsMeasure->Cells[5][i];
		PPIDSetup->Recipe["FLF"]        = adsMeasure->Cells[6][i];

		PPIDSetup->Recipe["FR"]         = adsMeasure->Cells[7][i];
		PPIDSetup->Recipe["FRX"]        = adsMeasure->Cells[9][i];
		PPIDSetup->Recipe["FRY"]        = adsMeasure->Cells[10][i];
		PPIDSetup->Recipe["FRF"]        = adsMeasure->Cells[11][i];

		PPIDSetup->Recipe["RL"]         = adsMeasure->Cells[12][i];
		PPIDSetup->Recipe["RLX"]        = adsMeasure->Cells[14][i];
		PPIDSetup->Recipe["RLY"]        = adsMeasure->Cells[15][i];
		PPIDSetup->Recipe["RLF"]        = adsMeasure->Cells[16][i];

		PPIDSetup->Recipe["RR"]         = adsMeasure->Cells[17][i];
		PPIDSetup->Recipe["RRX"]        = adsMeasure->Cells[19][i];
		PPIDSetup->Recipe["RRY"]        = adsMeasure->Cells[20][i];
		PPIDSetup->Recipe["RRF"]        = adsMeasure->Cells[21][i];

		PPIDSetup->Recipe["SUBSITE"]     = adsMeasure->Cells[22][i];

		bool Check;

		adsMeasure->GetCheckBoxState(3, i, Check) ;
		PPIDSetup->Recipe["FL_CHECK"]     = Check ? "True" : "False";
//		if( Check ) MeaCnt++;

		adsMeasure->GetCheckBoxState(8, i, Check) ;
		PPIDSetup->Recipe["FR_CHECK"]     =  Check ? "True" : "False";
//		if( Check ) MeaCnt++;

		adsMeasure->GetCheckBoxState(13, i, Check) ;
		PPIDSetup->Recipe["RL_CHECK"]     =  Check ? "True" : "False";
//		if( Check ) MeaCnt++;

		adsMeasure->GetCheckBoxState(18, i, Check) ;
		PPIDSetup->Recipe["RR_CHECK"]     =  Check ? "True" : "False";
//		if( Check ) MeaCnt++;
	}
//	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "MEA_COUNT"		, "Value",  MeaCnt    	      	);
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::LoadSubSite(String SiteName)
{
	String data1, data2, data3, data4, data5, data6, data7, data8, data9;
	int Index;

	InitSubSiteGrid();

	PPIDSetup->InitSubSitePoint(SiteName);
	edtNewSubSiteName->Text = cmbSubSite->Text;

	int SubSiteCount = PPIDSetup->SubSiteCount(SiteName);

	for (int i = 0; i < SubSiteCount; i++)
	{
		data1 =  PPIDSetup->SubSite[ "Name"] ;
		data2 =  PPIDSetup->SubSite[ "X_Pos"] ;
		data3 =  PPIDSetup->SubSite[ "Y_Pos" ];
		data4 =  PPIDSetup->SubSite[ "MEA_TYPE"] ;
		data5 =  PPIDSetup->SubSite[ "CHECK" ];
		data9 =  PPIDSetup->SubSite[ "Contact_Count"] ;		//jeonjaehoon 20190508 : Contact repeat count add
		if( data9 == "" )
		{
			data9 = "0";
		}

		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			data6 =  PPIDSetup->SubSite[ "TEMP"] ;
			data7 =  PPIDSetup->SubSite[ "TL" ]; //jeonjaehoon 20210713 : TL add
			data8 =  PPIDSetup->SubSite[ "MULTI" ];
			Index = AddGrid(adsSubSite, 10, " ", data1.c_str(), data2.c_str(), data3.c_str()
							, data4.c_str() , "" , "", "", "", data9.c_str(), ""   );		//jeonjaehoon 20190508 : Contact repeat count add
			adsSubSite->AddCheckBox( 5, Index, false, false);
			adsSubSite->AddCheckBox( 6, Index, false, false);
			adsSubSite->AddCheckBox( 7, Index, false, false);
			adsSubSite->AddCheckBox( 8, Index, false, false);
		}
		else
		{
			Index = AddGrid(adsSubSite, 7, " ", data1.c_str(), data2.c_str(), data3.c_str()
							, data4.c_str() , "" , data9.c_str(), ""   );		//jeonjaehoon 20190508 : Contact repeat count add
			adsSubSite->AddCheckBox( 5, Index, false, false);
		}

		bool bRes = false;

		bRes = (data5 == "True") ? true : false;
		adsSubSite->SetCheckBoxState(5, Index, bRes);

		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			if (data5 == "True" ) {
				adsSubSite->SetCheckBoxState(5, Index, true);	}
			else {
				adsSubSite->SetCheckBoxState(5, Index, false);	}
			if (data6 == "True" )
				adsSubSite->SetCheckBoxState(6, Index, true);
			else
				adsSubSite->SetCheckBoxState(6, Index, false);

			if (data7 == "True" )
				adsSubSite->SetCheckBoxState(7, Index, true);
			else
				adsSubSite->SetCheckBoxState(7, Index, false);

			if (data8 == "True" )
				adsSubSite->SetCheckBoxState(8, Index, true);
			else
				adsSubSite->SetCheckBoxState(8, Index, false);
		}

		PPIDSetup->NextSubSite();
	}

	for (int i = 0; i < adsSubSite->RowCount; i++)
	{
		adsSubSite->AddCheckBox( 0, i, false, false);
		adsSubSite->AddCheckBox( 5, 0, false, false);
		if( SubSiteCount == 0 )
		{
			adsSubSite->Cells[1][1] = "1";
			adsSubSite->AddCheckBox( 5, i, false, false);
		}
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			adsSubSite->AddCheckBox( 6, 0, false, false);
			adsSubSite->AddCheckBox( 7, 0, false, false);
			adsSubSite->AddCheckBox( 8, 0, false, false);
		}
	}

    adsSubSite-> Modified = false;

    OldSubSiteName = SiteName;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::cmbSubSiteChange(TObject *Sender)
{
	if (adsSubSite->Modified)
    {
        SaveSubSite(OldSubSiteName);
    }

    LoadSubSite(cmbSubSite->Text);
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::SaveSubSite(String SiteName)
{
	PPIDSetup->DeleteItem("DATASECTION|SUBSITE" , SiteName ) ;

	PPIDSetup->AddItem("DATASECTION|SUBSITE",SiteName );

	bool bEmpty = false;
	bool bErr = false;
	String strMsg = "";

	for (int i = 1; i < adsSubSite->RowCount ; i++)
	{
		bool Succ = PPIDSetup->AddSubSite(SiteName);
		if (Succ == false)
		{
			MessageDlg("SubSite Data Save Fail.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}

		bEmpty = false;

		adsSubSite->CellProperties[1][i]->BrushColor = clWhite;
		adsSubSite->CellProperties[2][i]->BrushColor = clWhite;
		adsSubSite->CellProperties[3][i]->BrushColor = clWhite;
		adsSubSite->CellProperties[4][i]->BrushColor = clWhite;
		adsSubSite->CellProperties[6][i]->BrushColor = clWhite;//jeonjaehoon 20190508 : Contact repeat count add

		PPIDSetup->SubSite["Name"]     = adsSubSite->Cells[1][i];
		if("" == adsSubSite->Cells[1][i])
		{
			bEmpty = true;
			adsSubSite->CellProperties[1][i]->BrushColor = clRed;
		}
		PPIDSetup->SubSite["X_Pos"]    = adsSubSite->Cells[2][i];
		if("" == adsSubSite->Cells[2][i])
		{
			bEmpty = true;
			adsSubSite->CellProperties[2][i]->BrushColor = clRed;
		}
		PPIDSetup->SubSite["Y_Pos"]    = adsSubSite->Cells[3][i];
		if("" == adsSubSite->Cells[3][i])
		{
			bEmpty = true;
			adsSubSite->CellProperties[3][i]->BrushColor = clRed;
		}
		PPIDSetup->SubSite["MEA_TYPE"] = adsSubSite->Cells[4][i];
		if("" == adsSubSite->Cells[4][i])
		{
			bEmpty = true;
			adsSubSite->CellProperties[4][i]->BrushColor = clRed;
		}

		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			PPIDSetup->SubSite["Contact_Count"] = adsSubSite->Cells[8][i];//jeonjaehoon 20190508 : Contact repeat count add
			if("" == adsSubSite->Cells[9][i])
			{
				adsSubSite->Cells[9][i] = "0";
			}
		}
		else
		{
			PPIDSetup->SubSite["Contact_Count"] = adsSubSite->Cells[6][i];//jeonjaehoon 20190508 : Contact repeat count add
			if("" == adsSubSite->Cells[6][i])
			{
				adsSubSite->Cells[6][i] = "0";
			}
		}
//		PPIDSetup->SubSite["Name"]     = adsSubSite->Cells[1][i];
//		PPIDSetup->SubSite["X_Pos"]    = adsSubSite->Cells[2][i];
//		PPIDSetup->SubSite["Y_Pos"]    = adsSubSite->Cells[3][i];
//		PPIDSetup->SubSite["MEA_TYPE"] = adsSubSite->Cells[4][i];

		bool Check = false;

		adsSubSite->GetCheckBoxState(5, i, Check) ;
		if( bEmpty && Check )
		{
			bErr = true;
			adsSubSite->SetCheckBoxState(5, i, false);
			Check = false;
			strMsg += "SubSite Name " + adsSubSite->Cells[1][i] + " Data Empty\n";
		}
		//jeonjaehoon 20190508 : ppid subsite modify
		PPIDSetup->SubSite["CHECK"]    = Check ? "True" : "False";

		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			adsSubSite->GetCheckBoxState(6, i, Check) ;
			PPIDSetup->SubSite["TEMP"]     =  Check ? "True" : "False";

			adsSubSite->GetCheckBoxState(7, i, Check) ;
			PPIDSetup->SubSite["TL"]       =  Check ? "True" : "False";

			adsSubSite->GetCheckBoxState(8, i, Check) ;
			PPIDSetup->SubSite["MULTI"]     =  Check ? "True" : "False";
		}
	}

	if( bErr )
	{
		MessageDlg(strMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSaveAsClick(TObject *Sender)
{
	if( recipe == false )
	{
		MessageDlg("PPID is not selected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( cboxTesterRecipe->Text.Trim() == "" )
    {
        MessageDlg("Tester recipe 없음", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return;
	}

	int Ret = MessageDlg("Do you want to execute save as?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	String ErrMsg;
	if (CheckMeaError(ErrMsg) == false)
	{
		//MessageDlg("Invalid measure data.\nplease check", mtError, TMsgDlgButtons() << mbOK, 0);
		MessageDlg(ErrMsg, mtError, TMsgDlgButtons() << mbOK, 0);
		return ;
	}

	String Path = SaveDialog("PPID", "PPID File(*.xml)|*.xml");
	if (Path == "" ) return;

	String sFileName = ExtractFileName(Path);
	sFileName = sFileName.SubString(1, sFileName.Pos(".xml")-1);
	sFileName = UpperCase(sFileName);

//	if( RunMode != Mode_None )
	if( RunData->RunData["RUN"]["MODE"] != "NONE" )
	{
		String sRunPPID = RunData->RunData["GLASS"]["PPID"];
		if( sFileName == sRunPPID )
		{
			MessageDlg("진행 중인Recipe는 저장할 수 없습니다.", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
	}

	m_sPathRecipeBodyName = m_sPathRecipeBody + sFileName + ".txt";

//	int ppid_idx = StrToIntDef(sFileName.SubString(0,sFileName.Pos(",")-1),-1);
//
//	if( ppid_idx == -1 )
//	{
//		MessageDlg("PPID name missed number!", mtError, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

//	if( ppid_idx < 0 || ppid_idx > 9999 )
//	{
//		MessageDlg("PPID number is over!", mtError, TMsgDlgButtons() << mbOK, 0);
//		bool ppid = PPID_FIND(IntToStr(ppid_idx));
//		if( ppid == true )
//		{
//			MessageDlg("PPID is Exist!!!\nPlease, Save the file as a different name. ", mtWarning, TMsgDlgButtons() << mbOK, 0);
//			return;
//		}
//	}
	AnsiString sIDX  = sFileName.SubString(0,sFileName.Pos(",")-1);
	AnsiString sName = sFileName.SubString(sFileName.Pos(",")+1,sFileName.Length());
	PPID_LIST_SAVE(sIDX,sName);

	edtRevision->Text = "0";
	TDateTime NowTime = Now();
//	edtUpdateDate->Text = FormatDateTime("YYYY-MM-DD HH:NN:SS" , NowTime);
	edtUpdateDate->Text = FormatDateTime("YYYYMMDDHHNNSS" , NowTime);

	SaveGeneral();
	SaveGroupPosition();
	SaveMeasurePosition();
	SaveSubSite(cmbSubSite->Text);
	SaveWizardGlassCoordinate();

//	SaveBackLight();
	SaveTemperature();
	SaveMulti();
	SaveTopLight();    //jeonjaehoon 20180528 : TopLight add

	PPIDSetup->Save(Path);

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));
	String Path_D = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\Recipe\\" + sFileName + ".xml";

	CopyFile(Path.c_str(), Path_D.c_str(), true);

	Path = "\\PPID\\" + ExtractFileName(Path);
	PPIDSetup->Open(Path);

	this->Caption = "PPID - " + sFileName;

	DMCIMComm->FireEvent("RECIPE_CHANGE_REPORT","C",sFileName);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSaveGroupCSVClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	String Path = SaveDialog("PPID\\Group\\", "PPID|*.csv");

	String sFileName = ExtractFileName(Path);
	sFileName = sFileName.SubString(1, sFileName.Pos(".csv")-1);
	sFileName = UpperCase(sFileName);

	if (Path == "" ) return;

	TStringList *CsvFile = new TStringList ;
    String Data;

	for (int i = 1; i < adsGroup->RowCount; i++)
    {
		Data = "";
		for (int j = 1; j < adsGroup->ColCount; j++)
        {
            String CellData = adsGroup->Cells[j][i];
            if (CellData == "") CellData = " ";
            if (Data != "") Data += "," + CellData;
            else Data = CellData;
        }
        Data += ",";
        CsvFile->Add(Data);
	}

	CsvFile->SaveToFile(Path);

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));
	String Path_D = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\Recipe\\Group\\" + sFileName + ".csv";

	CopyFile(Path.c_str(), Path_D.c_str(), true);

	delete  CsvFile ;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnLoadGroupCSVClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to load?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	String Path = OpenDialog("PPID\\Group\\", "PPID|*.csv");

	if (Path == "" ) return;

    TStringList *CsvFile = new TStringList ;
	CsvFile->LoadFromFile(Path);

	TStringList *SubList = new TStringList ;

	adsGroup->ClearAll();
	adsGroup->RowCount = 2;

	adsGroup->Cells[0][0] = "";
	adsGroup->Cells[1][0] = "Name";
	adsGroup->Cells[2][0] = "X";
	adsGroup->Cells[3][0] = "Y";
	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
//		adsGroup->Cells[4][0] = "BL"; //jeonjaehoon 20210713 : TL add
		adsGroup->Cells[4][0] = "TH";
		adsGroup->Cells[5][0] = "HCTYPE";
		adsGroup->Cells[6][0] = "PNLID";
	}
	else
	{
		adsGroup->Cells[4][0] = "PNLID";
    }


	DynamicArray<String> buf;
	buf.Length = adsGroup->ColCount-1;

	for (int i = 0; i < CsvFile->Count; i++)
	{
		SubList->CommaText = CsvFile->Strings[i];

		for(int j = 0; j < buf.Length; j++)
		{
			if( j < SubList->Count ) buf[j] = SubList->Strings[j];
			else					 buf[j] = "";
		}

		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			AddGrid(adsGroup, adsGroup->ColCount, "",
					buf[0].c_str(),
					buf[1].c_str(),
					buf[2].c_str(),
					buf[3].c_str(),
					buf[4].c_str(),
					buf[5].c_str()
//					buf[6].c_str()
				   );
		}
		else
		{
			AddGrid(adsGroup, adsGroup->ColCount, "",
					buf[0].c_str(),
					buf[1].c_str(),
					buf[2].c_str(),
					buf[3].c_str()
				   );
		}
	}

    delete  SubList ;
    delete  CsvFile ;

	for (int i = 0; i < adsGroup->RowCount; i++)
	{
		if( adsGroup->HasCheckBox(0,i) == false ) adsGroup->AddCheckBox( 0, i, false, false);
	}
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::LoadWizardGlassCoordinate()
{
	adsWizardGlass->ClearAll();

	adsWizardGlass->ColCount = 5;
	adsWizardGlass->RowCount = 2;


	adsWizardGlass->Cells[0][0] = "";
	adsWizardGlass->Cells[1][0] = "Name";
	adsWizardGlass->Cells[2][0] = "X";
	adsWizardGlass->Cells[3][0] = "Y";
	adsWizardGlass->Cells[4][0] = "PNLID";

	adsWizardGlass->ColWidths[0] = 20;
	adsWizardGlass->ColWidths[1] = 30;
	adsWizardGlass->ColWidths[2] = 90;
	adsWizardGlass->ColWidths[3] = 90;
	adsWizardGlass->ColWidths[4] = 90;


	TiXmlElement    *GeneralNode ;

    GeneralNode = PPIDSetup->GetNode("DATASECTION|GROUP|GLASS_COORDINATE");

	GeneralNode = GeneralNode->FirstChildElement() ;

	while (GeneralNode != NULL)
    {
		String data1 = GeneralNode->Attribute("Name");
		String data2 = GeneralNode->Attribute("X_Position");
		String data3 = GeneralNode->Attribute("Y_Position");
		String data4 = GeneralNode->Attribute("PANEL_ID");

		AddGrid(adsWizardGlass, 5, " ", data1.c_str(), data2.c_str(), data3.c_str(),data4.c_str());
		GeneralNode = GeneralNode->NextSiblingElement();

    }

    for (int i = 0; i < adsWizardGlass->RowCount; i++)
    {
        adsWizardGlass->AddCheckBox( 0, i, false, false);
    }

}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::SaveWizardGlassCoordinate()
{
	TiXmlElement    *GeneralNode ;

	PPIDSetup->DeleteItem("DATASECTION|GROUP|GLASS_COORDINATE") ;

    for (int i = 1; i < adsWizardGlass->RowCount ; i++)
    {
		TiXmlElement    *tmpNode = PPIDSetup->AddItem("DATASECTION|GROUP|GLASS_COORDINATE","DATA");

		AnsiString dt1 = adsWizardGlass->Cells[1][i];
		AnsiString dt2 = adsWizardGlass->Cells[2][i];
		AnsiString dt3 = adsWizardGlass->Cells[3][i];
		AnsiString dt4 = adsWizardGlass->Cells[4][i];


		tmpNode->SetAttribute("Name",        dt1.c_str() );
		tmpNode->SetAttribute("X_Position",  dt2.c_str());
		tmpNode->SetAttribute("Y_Position",  dt3.c_str());
		tmpNode->SetAttribute("PANEL_ID",    dt4.c_str());
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnCloseClick(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrView->Enabled = false;
	tmrBtnView->Enabled = false;
	KillGLWindow();

	// JJangse 2018.06.11 : SemiAuto Interlock
	if( RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		JobDataList->StopLevel(jbl9);
		JobDataList->StopLevel(jbl10);
		JobDataList->Stop("SemiAutoRun");
    }

	Action = caFree;
	frmPPID4HeadV2 = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsWizardGlassAutoDeleteRow(TObject *Sender,
        int ARow)
{
	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
	for (int i = 1; i < grid->RowCount; i++)
    {
        grid->Cells[1][i] = IntToStr(i);
    }

//	grid->AddCheckBox( 0, ARow, false, false);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsGroupAutoDeleteRow(TObject *Sender, int ARow)
{
    TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
	for (int i = 1 ; i < grid->RowCount; i++)
    {
        grid->Cells[1][i] = IntToStr(i);
	}

	// Kevin Modify : PPID Grid Error
	if( grid->RowCount == 2 )
	{
		if (grid->HasCheckBox(0, grid->Row) == false)
			grid->AddCheckBox(0, grid->Row, false, false);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSubSiteNewClick(TObject *Sender)
{
	if( edtNewSubSiteName->Text == "")
	{
		MessageDlg("SUBSITE Name empty.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( 0 == cmbSubSite->Items->CommaText.Compare(edtNewSubSiteName->Text) )
	{
		MessageDlg("SUBSITE List has a same Name.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	PPIDSetup->AddItem("DATASECTION|SUBSITE",edtNewSubSiteName->Text.Trim() ) ;
	cmbSubSite->Items->CommaText = PPIDSetup->ChildList("DATASECTION|SUBSITE");

	cmbSubSite->ItemIndex = cmbSubSite->Items->IndexOf(edtNewSubSiteName->Text.Trim());
	LoadSubSite(cmbSubSite->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSubSiteDelClick(TObject *Sender)
{
   int indexno =  cmbSubSite->Items->IndexOf(edtNewSubSiteName->Text.Trim());
    if (indexno < 0)
    {
        MessageDlg("Invalid subsite name.", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return;
    }

    if (cmbSubSite->Items->Count <= 1 )
    {
        MessageDlg("Last item cannot be deleted.", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return;
    }

   int Ret = MessageDlg("Do you want to delete?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (Ret != mrYes)
    {
        return;
    }

    PPIDSetup->DeleteItem("DATASECTION|SUBSITE", edtNewSubSiteName->Text.Trim() ) ;
    cmbSubSite->Items->CommaText = PPIDSetup->ChildList("DATASECTION|SUBSITE");
    cmbSubSite->ItemIndex = 0;
	LoadSubSite(cmbSubSite->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnAppendGroupSpaceClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to append?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

    int XSpaceNo, YSpaceNo;
    float XSpacePitch , YSpacePitch;
    int XCount; //, YCount;

	try
	{
		XSpacePitch = edtXGroupSpacePitch->Text.ToDouble();
		YSpacePitch = edtYGroupSpacePitch->Text.ToDouble();
		XCount = edtXGroupCount->Text.ToInt();
//        YCount = edtYGroupCount->Text.ToInt();

        XSpaceNo = edtXGroupSpaceNo->Text.ToInt();
        YSpaceNo = edtYGroupSpaceNo->Text.ToInt();
    }
    catch(...)
    {
		MessageDlg("Invalid position data.", mtInformation, TMsgDlgButtons() << mbYes << mbNo, 0);
        return;
    }

	for (int i = 1; i < adsGroup->RowCount; i++)
	{
		String Name = adsGroup->Cells[1][i];

		if (chkXSpaceEnabled->Checked == true)
		{
			if( ((i-1) % XCount) >= XSpaceNo)
			{
				float Pos = StrToFloatDef(adsGroup->Cells[2][i], 0);
				Pos +=   XSpacePitch ;
				adsGroup->Cells[2][i]  = Pos;
			}
		}

		if (chkYSpaceEnabled->Checked == true)
		{
			if (((i-1) / XCount) >= YSpaceNo)
			{
				float Pos = StrToFloatDef(adsGroup->Cells[3][i], 0);
				Pos +=   YSpacePitch ;
				adsGroup->Cells[3][i] = Pos;
			}
		}
	}

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnGroupDelAllClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to delete all?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes)
	{
		return;
	}

	adsGroup->ClearAll();

	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
		//	adsGroup->ColCount = 8;
		adsGroup->ColCount = 7;
		adsGroup->RowCount = 2;

		adsGroup->Cells[0][0] = "";
		adsGroup->Cells[1][0] = "Name";
		adsGroup->Cells[2][0] = "X";
		adsGroup->Cells[3][0] = "Y";
		adsGroup->Cells[4][0] = "TH";
		adsGroup->Cells[5][0] = "HCTYPE";
		adsGroup->Cells[6][0] = "PNLID";
	}
	else
	{
		adsGroup->ColCount = 5;
		adsGroup->RowCount = 2;

		adsGroup->Cells[0][0] = "";
		adsGroup->Cells[1][0] = "Name";
		adsGroup->Cells[2][0] = "X";
		adsGroup->Cells[3][0] = "Y";
		adsGroup->Cells[4][0] = "PNLID";
    }

	adsGroup->Row = 1;

	if (adsGroup->HasCheckBox(0, adsGroup->Row) == false)
		adsGroup->AddCheckBox(0, adsGroup->Row, false, false);

	adsGroup->Cells[1][1] = IntToStr(1);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnGroupSetClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to set?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes)
	{
		return;
	}

	// Kevin Modify : PPID Grid Error
	if (adsGroup->HasCheckBox(0, adsGroup->Row) == false)
		adsGroup->AddCheckBox(0, adsGroup->Row, false, false);

    int Row = adsGroup->Row;

    if (Row < 1)
	{
        return ;
	}

	float XPos = 0;
	float YPos = 0;

	switch( rdoHeadSelect->ItemIndex )
	{
		case 0 :
    		XPos = HWEngine->ReadLP["REAR_LEFT_HEAD"] -  AutoGlassAlign->RLCenterX  ;
			YPos = HWEngine->ReadLP["REAR_GANTRY"] - AutoGlassAlign->RLCenterY  ;
		break;

		case 1 :
			XPos = HWEngine->ReadLP["FRONT_LEFT_HEAD"] -  AutoGlassAlign->FLCenterX  ;
			YPos = HWEngine->ReadLP["FRONT_GANTRY"]    -  AutoGlassAlign->FLCenterY  ;
		break;

		case 2 :
    		XPos = HWEngine->ReadLP["REAR_RIGHT_HEAD"] -  AutoGlassAlign->RRCenterX  ;
			YPos = HWEngine->ReadLP["REAR_GANTRY"] - AutoGlassAlign->RRCenterY  ;
		break;

		case 3 :
    		XPos = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] -  AutoGlassAlign->FRCenterX  ;
			YPos = HWEngine->ReadLP["FRONT_GANTRY"] - AutoGlassAlign->FRCenterY  ;
		break;
	}

	adsGroup->Cells[2][Row]  = FormatFloat("############0.0", XPos);
	adsGroup->Cells[3][Row]  = FormatFloat("############0.0", YPos); ;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsMeasureAutoDeleteRow(TObject *Sender,
        int ARow)
{
	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
    for (int i = 1 ; i < grid->RowCount; i++)
    {
        grid->Cells[1][i] = IntToStr(i);
	}

	// Kevin Modify : PPID Grid Error
	if( grid->RowCount == 2 )
	{
		if (grid->HasCheckBox( 0, grid->Row) == false)	{	grid->AddCheckBox( 0, grid->Row, false, false);	}
		if (grid->HasCheckBox( 3, grid->Row) == false)	{	grid->AddCheckBox( 3, grid->Row, false, false);	}
		if (grid->HasCheckBox( 8, grid->Row) == false)	{	grid->AddCheckBox( 8, grid->Row, false, false);	}
		if (grid->HasCheckBox(13, grid->Row) == false)	{	grid->AddCheckBox(13, grid->Row, false, false);	}
		if (grid->HasCheckBox(18, grid->Row) == false)	{	grid->AddCheckBox(18, grid->Row, false, false);	}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnLoadSubSiteCSVClick(TObject *Sender)
{
	String Path = OpenDialog("PPID\\SubSite\\", "PPID|*.csv");

    if (Path == "" ) return;

    TStringList *CsvFile = new TStringList ;
    CsvFile->LoadFromFile(Path);

	TStringList *SubList = new TStringList ;

	InitSubSiteGrid();

	for (int i = 0; i < CsvFile->Count; i++)
	{
		SubList->CommaText = CsvFile->Strings[i];
		bool chk5, chk6, chk7, chk8;
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			int Index = AddGrid(adsSubSite, 9, "",
								SubList->Strings[0].c_str(),
								SubList->Strings[1].c_str(),
								SubList->Strings[2].c_str(),
								SubList->Strings[3].c_str(),
								"",
								"",
								"",
								"",
								""
							   );

			UpperCase(SubList->Strings[4]) == "Y" ? chk5 = true : chk5 = false;
			UpperCase(SubList->Strings[5]) == "Y" ? chk6 = true : chk6 = false;
			UpperCase(SubList->Strings[6]) == "Y" ? chk7 = true : chk7 = false;
			UpperCase(SubList->Strings[7]) == "Y" ? chk8 = true : chk8 = false;

			adsSubSite->AddCheckBox( 5, Index, chk5, chk5);
			adsSubSite->AddCheckBox( 6, Index, chk6, chk6);
			adsSubSite->AddCheckBox( 7, Index, chk7, chk7);
			adsSubSite->AddCheckBox( 8, Index, chk8, chk8);

		}
		else
		{
			int Index = AddGrid(adsSubSite, 5, "",
								SubList->Strings[0].c_str(),
								SubList->Strings[1].c_str(),
								SubList->Strings[2].c_str(),
								SubList->Strings[3].c_str(),
								""
							   );

			UpperCase(SubList->Strings[4]) == "Y" ? chk5 = true : chk5 = false;

			adsSubSite->AddCheckBox( 5, Index, chk5, chk5);
		}
	}

    for (int i = 0; i < adsSubSite->RowCount; i++)
    {
		adsSubSite->AddCheckBox( 0, i, false, false);
	}

	adsSubSite->AddCheckBox( 5, 0, false, false);
//    adsSubSite->AddCheckBox( 6, 0, false, false);
//	adsSubSite->AddCheckBox( 7, 0, false, false);
//	adsSubSite->AddCheckBox( 8, 0, false, false);

    adsSubSite->Modified = true;
    delete  SubList ;
    delete  CsvFile ;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSaveSubSiteCSVClick(TObject *Sender)
{

	String Path = SaveDialog("PPID\\SubSite\\", "PPID|*.csv");

	if (Path == "" ) return;

	String sFileName = ExtractFileName(Path);
	sFileName = sFileName.SubString(1, sFileName.Pos(".csv")-1);
	sFileName = UpperCase(sFileName);

    TStringList *CsvFile = new TStringList ;
    String Data;

	for (int i = 1; i < adsSubSite->RowCount; i++)
    {
        Data = "";
        Data = adsSubSite->Cells[1][i] + ",";
        Data = Data + adsSubSite->Cells[2][i] + ",";
        Data = Data + adsSubSite->Cells[3][i] + ",";
		Data = Data + adsSubSite->Cells[4][i] + ",";

		bool Check5, Check6, Check7, Check8 ;
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			adsSubSite->GetCheckBoxState(5, i, Check5) ;
			adsSubSite->GetCheckBoxState(6, i, Check6) ;
			adsSubSite->GetCheckBoxState(7, i, Check7) ;
			adsSubSite->GetCheckBoxState(8, i, Check8) ;

			if (Check5)
				Data = Data + "Y" + ",";
			else
				Data = Data + "N" + ",";
			if (Check6)
				Data = Data + "Y" + ",";
			else
				Data = Data + "N" + ",";
			if (Check7)
				Data = Data + "Y" + ",";
			else
				Data = Data + "N" + ",";
			if (Check8)
				Data = Data + "Y" + ",";
			else
				Data = Data + "N" + ",";
		}
		else
		{
			adsSubSite->GetCheckBoxState(5, i, Check5) ;

			if (Check5)
				Data = Data + "Y" + ",";
			else
				Data = Data + "N" + ",";
        }

        CsvFile->Add(Data);
    }

	CsvFile->SaveToFile(Path);

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));
	String Path_D = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\Recipe\\SubSite\\" + sFileName + ".csv";

	CopyFile(Path.c_str(), Path_D.c_str(), true);

    delete  CsvFile ;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnLoadMeasureCSVClick(TObject *Sender)
{

	String Path = OpenDialog("PPID\\Measure\\", "PPID|*.csv");

    InitMeasureGrid();

    if (Path == "" ) return;

    TStringList *CsvFile = new TStringList ;
    CsvFile->LoadFromFile(Path);

    TStringList *SubList = new TStringList ;

	for (int i = 0; i < CsvFile->Count; i++)
    {
        SubList->CommaText = CsvFile->Strings[i];

		int Index = AddGrid(adsMeasure, 2, "", "");

		adsMeasure->Cells[1][Index] =  SubList->Strings[0].c_str();
		adsMeasure->Cells[2][Index] =  SubList->Strings[1].c_str();
		adsMeasure->Cells[7][Index] =  SubList->Strings[3].c_str();
		adsMeasure->Cells[12][Index] =  SubList->Strings[5].c_str();
		adsMeasure->Cells[17][Index] =  SubList->Strings[7].c_str();
		adsMeasure->Cells[22][Index] =  SubList->Strings[9].c_str();

		bool chk2, chk4, chk6, chk8;


		UpperCase(SubList->Strings[2]) == "Y"  ? chk2 = true : chk2 = false;
		UpperCase(SubList->Strings[4]) == "Y"  ? chk4 = true : chk4 = false;
		UpperCase(SubList->Strings[6]) == "Y"  ? chk6 = true : chk6 = false;
		UpperCase(SubList->Strings[8]) == "Y"  ? chk8 = true : chk8 = false;

        adsMeasure->AddCheckBox( 3, Index, chk2, chk2);
		adsMeasure->AddCheckBox( 8, Index, chk4, chk4);
		adsMeasure->AddCheckBox( 13, Index, chk6, chk6);
		adsMeasure->AddCheckBox( 18, Index, chk8, chk8);
	}

	if( adsMeasure->HasCheckBox(3,0) == false )
		adsMeasure->AddCheckBox( 3, 0, false, false);
	if( adsMeasure->HasCheckBox(8,0) == false )
		adsMeasure->AddCheckBox( 8, 0, false, false);
	if( adsMeasure->HasCheckBox(13,0) == false )
		adsMeasure->AddCheckBox( 13, 0, false, false);
	if( adsMeasure->HasCheckBox(18,0) == false )
		adsMeasure->AddCheckBox( 18, 0, false, false);

    for (int i = 0; i < adsMeasure->RowCount; i++)
	{
		if( adsMeasure->HasCheckBox(0,i) == false )
			adsMeasure->AddCheckBox( 0, i, false, false);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSaveMeasureCSVClick(TObject *Sender)
{

	String Path = SaveDialog("PPID\\Measure\\", "PPID|*.csv");

	String sFileName = ExtractFileName(Path);
	sFileName = sFileName.SubString(1, sFileName.Pos(".csv")-1);
	sFileName = UpperCase(sFileName);

    if (Path == "" ) return;

    TStringList *CsvFile = new TStringList ;
    String Data;

	for (int i = 1; i < adsMeasure->RowCount; i++)
    {
        bool Check;

		Data = "";
		Data = adsMeasure->Cells[1][i] + ",";
		Data = Data + adsMeasure->Cells[2][i] + ",";

        adsMeasure->GetCheckBoxState(3, i, Check) ;
		if (Check)
			Data = Data + "Y" + ",";
		else
			Data = Data + "N" + ",";

		Data = Data + adsMeasure->Cells[7][i] + ",";
		adsMeasure->GetCheckBoxState(8, i, Check) ;
        if (Check)
			Data = Data + "Y" + ",";
		else
			Data = Data + "N" + ",";

		Data = Data + adsMeasure->Cells[12][i] + ",";
		adsMeasure->GetCheckBoxState(13, i, Check) ;
		if (Check)
			Data = Data + "Y" + ",";
		else
			Data = Data + "N" + ",";

		Data = Data + adsMeasure->Cells[17][i] + ",";
		adsMeasure->GetCheckBoxState(18, i, Check) ;
		if (Check)
			Data = Data + "Y" + ",";
		else
			Data = Data + "N" + ",";

		Data = Data + adsMeasure->Cells[22][i];

        CsvFile->Add(Data);
    }

	CsvFile->SaveToFile(Path);

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));
	String Path_D = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\Recipe\\Measure\\" + sFileName + ".csv";

	CopyFile(Path.c_str(), Path_D.c_str(), true);

    delete  CsvFile ;

}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::InitGrid()
{
	InitMeasureGrid();
	InitGroupGrid();
	InitSubSiteGrid();

//	gridBackLightValue->ColCount = 3;
//	gridBackLightValue->RowCount = 21;
//	gridBackLightValue->Cells[0][0] = "No";
//	gridBackLightValue->Cells[1][0] = "BL";
//	gridBackLightValue->Cells[2][0] = "En";
//
//	gridBackLightValue->ColWidths[0] = 30;
//	gridBackLightValue->ColWidths[1] = 120;
//	gridBackLightValue->ColWidths[2] = 50;

	//jeonjaehoon 20180528 : TopLight add
	gridTopLightValue->ColCount = 4;
	gridTopLightValue->RowCount = 21;
	gridTopLightValue->Cells[0][0] = "No";
	gridTopLightValue->Cells[1][0] = "Nit";
	gridTopLightValue->Cells[2][0] = "En";
	gridTopLightValue->Cells[3][0] = "Tester Item";

	gridTopLightValue->ColWidths[0] = 30;
	gridTopLightValue->ColWidths[1] = 120;
	gridTopLightValue->ColWidths[2] = 50;
	gridTopLightValue->ColWidths[3] = 120;

	gridTempValue->ColCount = 4;
	gridTempValue->RowCount = 21;
	gridTempValue->Cells[0][0] = "No";
	gridTempValue->Cells[1][0] = "Temp";
	gridTempValue->Cells[2][0] = "En";
	gridTempValue->Cells[3][0] = "Tester Item";

	gridTempValue->ColWidths[0] = 30;
	gridTempValue->ColWidths[1] = 120;
	gridTempValue->ColWidths[2] = 50;
	gridTempValue->ColWidths[3] = 120;

	gridMultiValue->ColCount = 5;
	gridMultiValue->RowCount = 31;
	gridMultiValue->Cells[0][0] = "No";
	gridMultiValue->Cells[1][0] = "TL";
	gridMultiValue->Cells[2][0] = "Temp";
	gridMultiValue->Cells[3][0] = "En";
	gridMultiValue->Cells[4][0] = "Tester Item";

	gridMultiValue->ColWidths[0] = 30;
	gridMultiValue->ColWidths[1] = 120;
	gridMultiValue->ColWidths[2] = 120;
	gridMultiValue->ColWidths[3] = 50;
	gridMultiValue->ColWidths[4] = 120;

//	GridNumbering(gridBackLightValue);
	GridNumbering(gridTopLightValue);
	GridNumbering(gridTempValue);
	GridNumbering(gridMultiValue);

//	gridBackLightValue->AddCheckBoxColumn(2,false,false);
	gridTopLightValue->AddCheckBoxColumn(2,false,false);
	gridTempValue->AddCheckBoxColumn(2,false,false);
	gridMultiValue->AddCheckBoxColumn(3,false,false);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnLoadGroupCSVClick(TObject *Sender)
{
	String Path = OpenDialog("PPID\\Coordinate\\", "PPID|*.csv");

    if (Path == "" ) return;

    InitWizardCoordinateGrid();

	TStringList *CsvFile = new TStringList ;
	CsvFile->LoadFromFile(Path);

	TStringList *SubList = new TStringList ;

	DynamicArray<String> buf;
	buf.Length = adsWizardGlass->ColCount -1;

	for (int i = 0; i < CsvFile->Count; i++)
	{
		SubList->CommaText = CsvFile->Strings[i];

		for(int j =0; j < buf.Length; j++)
		{
			if( j < SubList->Count ) buf[j] = SubList->Strings[j];
			else					 buf[j] = "";
		}

		AddGrid(adsWizardGlass, adsWizardGlass->ColCount, "",
				buf[0].c_str(),
				buf[1].c_str(),
				buf[2].c_str(),
				buf[3].c_str()
			   );
	}

	for (int i = 0; i < adsWizardGlass->RowCount; i++)
	{
		if( adsWizardGlass->HasCheckBox(0,i) == false )
			adsWizardGlass->AddCheckBox( 0, i, false, false);
    }

    delete  SubList ;
    delete  CsvFile ;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnSaveGroupCSVClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	String Path = SaveDialog("PPID\\Coordinate\\", "PPID|*.csv");

    if (Path == "" ) return;

    TStringList *CsvFile = new TStringList ;
	String Data;

    for (int i = 1; i < adsWizardGlass->RowCount; i++)
    {
        Data = "";
        for (int j = 1; j < adsWizardGlass->ColCount; j++)
        {
            if (Data != "") Data += "," + adsWizardGlass->Cells[j][i];
            else Data = adsWizardGlass->Cells[j][i];
        }
        CsvFile->Add(Data);
    }

    CsvFile->SaveToFile(Path);

    delete  CsvFile ;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnDeleteGroupCSVAllClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to delete all?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes)
    {
        return;
    }

	adsWizardGlass->ClearAll();

	adsWizardGlass->ColCount = 5;
	adsWizardGlass->RowCount = 2;


	adsWizardGlass->Cells[0][0] = "";
	adsWizardGlass->Cells[1][0] = "Name";
	adsWizardGlass->Cells[2][0] = "X";
	adsWizardGlass->Cells[3][0] = "Y";
	adsWizardGlass->Cells[4][0] = "PNLID";


	adsWizardGlass->ColWidths[0] = 20;
	adsWizardGlass->ColWidths[1] = 30;
	adsWizardGlass->ColWidths[2] = 90;
	adsWizardGlass->ColWidths[3] = 90;
	adsWizardGlass->ColWidths[4] = 90;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsSubSiteGetAlignment(TObject *Sender, int ARow,
        int ACol, TAlignment &HAlign, TVAlignment &VAlign)
{
    HAlign = taCenter;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsSubSiteClickCell(TObject *Sender, int ARow,
        int ACol)
{
    if (ARow == 0 && ACol == 0)
    {
        bool State;
        TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
        grid->GetCheckBoxState(0, 0, State);
        grid->SetCheckBoxState(0, 0, !State);

        State = !State;
        for (int i = 1; i < grid->RowCount; i++)
        {
            grid->SetCheckBoxState(0, i, State);
		}
	}

    if (ARow == 0 && ACol == 5)
    {
		bool State;
        TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
        grid->GetCheckBoxState(5, 0, State);
        grid->SetCheckBoxState(5, 0, !State);

        State = !State;
        for (int i = 1; i < grid->RowCount; i++)
        {
            grid->SetCheckBoxState(5, i, State);
		}
    }
//jeonjaehoon 20190508 : Contact repeat count add
//    if (ARow == 0 && ACol == 6)
//	{
//        bool State;
//        TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
//        grid->GetCheckBoxState(6, 0, State);
//        grid->SetCheckBoxState(6, 0, !State);
//
//        State = !State;
//        for (int i = 1; i < grid->RowCount; i++)
//        {
//            grid->SetCheckBoxState(6, i, State);
//		}
//    }
//
//    if (ARow == 0 && ACol == 7)
//    {
//        bool State;
//        TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
//        grid->GetCheckBoxState(7, 0, State);
//        grid->SetCheckBoxState(7, 0, !State);
//
//        State = !State;
//        for (int i = 1; i < grid->RowCount; i++)
//        {
//            grid->SetCheckBoxState(7, i, State);
//        }
//    }
//
//	if (ARow == 0 && ACol == 8)
//	{
//		bool State;
//		TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
//		grid->GetCheckBoxState(8, 0, State);
//		grid->SetCheckBoxState(8, 0, !State);
//
//		State = !State;
//		for (int i = 1; i < grid->RowCount; i++)
//		{
//			grid->SetCheckBoxState(8, i, State);
//        }
//    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSubSiteApplyClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to change?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes)
    {
        return;
    }

	adsSubSite->RowCount =  spnSubSiteCount->Value + 1;
    adsSubSite->AutoNumberCol(1);
    SetSubSiteGrid();
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnGroupAllSearchClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret = MessageDlg("Do you want to execute all search start?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if (Ret != mrYes)
	{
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

	if (AutoGlassAlign->AlignFinished == false)
	{
		MessageDlg("Glass is not aligned yet.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}


	GroupCellInit();

	AllSearchSeq  = 0;
	SearchRow = adsGroup->Row ;

	if (SearchRow < 1)
    {
		MessageDlg("Invalid.", mtConfirmation, TMsgDlgButtons() << mbOK, 0);
        return;
	}

	adsGroup->Options << goRowSelect;

	AutoMeasure->MeasureGrid = (void*) adsGroup;
	JobDataList->Start("GroupSearch");

	JobEndCheck->AddMsg("GroupSearch","Group All search finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnGroupMoveClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes)
	{
		return;
	}
	int Row = adsGroup->Row;

	if (Row < 1)
	{
		return ;
	}

	float XPoint = StrToFloat(adsGroup->Cells[2][Row]) ;
	float YPoint = StrToFloat(adsGroup->Cells[3][Row]) ;


	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";

	// DoongBin
	String sGlsType = "";
	if		( rdoGlassType->ItemIndex == 0 )	{	sGlsType = "AB";	}
	else if	( rdoGlassType->ItemIndex == 1 )	{	sGlsType = "A";		}  //2022.06.08
	else                                        {	sGlsType = "B";		}  //2022.06.08

    RunData->RunData["GLASS"]["RUN_GLASS"] = sGlsType;

	switch(rdoHeadSelect->ItemIndex)
	{
		case 0 :
			JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(AutoGlassAlign->RLCenterX + XPoint);
			JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(AutoGlassAlign->RLCenterY + YPoint);
			JobDataList->Start("MoveLinearAll");
			break;

		case 1 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = FloatToStr(AutoGlassAlign->FLCenterX + XPoint);
			JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(AutoGlassAlign->FLCenterY + YPoint);
			JobDataList->Start("MoveLinearAll");
			break;

		case 2 :
			JobDataList->Variable["MoveLinearAll"]["RR"] = FloatToStr(AutoGlassAlign->RRCenterX + XPoint);
			JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(AutoGlassAlign->RRCenterY + YPoint);
			JobDataList->Start("MoveLinearAll");
			break;

		case 3 :
			JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(AutoGlassAlign->FRCenterX + XPoint);
			JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(AutoGlassAlign->FRCenterY + YPoint);
			JobDataList->Start("MoveLinearAll");
			break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnMoveSearchClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret = MessageDlg("Do you want to execute move & search?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (Ret != mrYes)
    {
		return;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnMeasureStartClick(TObject *Sender)
{
	// james 2018.07.20 : Open Page Close
	if(frmEtcData		!= NULL)	frmEtcData->Close();
	//

	String ErrMsg;
	if (CheckMeaError(ErrMsg) == false)
	{
		//MessageDlg("Invalid measure data.\nplease check", mtError, TMsgDlgButtons() << mbOK, 0);
		MessageDlg(ErrMsg, mtError, TMsgDlgButtons() << mbOK, 0);
		return ;
	}

	String Code;
	if (AutoLinear->CheckDoorOpen(Code) == false && IsDebuggerPresent() == false)
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret =  MessageDlg("Do you want to start measure?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if (Ret != mrYes)
	{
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

	if (chkRepeate->Checked)	{	JobDataList->Variable["SemiAutoRun"]["REPEAT"] = "TRUE";    }
	else						{	JobDataList->Variable["SemiAutoRun"]["REPEAT"] = "FALSE";	}

	JobDataList->Variable["SemiAutoRun"]["RepeatCnt"] = edtRCnt->Text;

	if (chkGlassAlign->Checked)
	{
		JobDataList->Variable["SemiAutoRun"]["ALIGN"] = "FALSE";
	}
	else
	{
		JobDataList->Variable["SemiAutoRun"]["ALIGN"] = "TRUE";
    }

	if (chkTesterSkip->Checked)
	{
		JobDataList->Variable["SemiAutoRun"]["Tester"] = "FALSE";
	}
	else
	{
		JobDataList->Variable["SemiAutoRun"]["Tester"] = "TRUE";
	}

	if (chkContactSkip->Checked)
	{
		JobDataList->Variable["SemiAutoRun"]["ContactSkip"] = "TRUE";
	}
	else
	{
		JobDataList->Variable["SemiAutoRun"]["ContactSkip"] = "FALSE";
	}

	//jeonjaehoon 20200212 : tmp 평탄도 준비
	if( frmManualMain != NULL )	frmManualMain->Close();	// JJangse 2018.06.11 : SemiAuto Interlock

	RunData->RunData["RUN"]["MODE"] = "SEMI-AUTO" ;

	String Name = ExtractFileName(PPIDSetup->FileName()) ;
	int newPos = Name.Pos('.');
	if (newPos > 0)
	{
		Name = Name.SubString(1, newPos-1);

	}

//	String HostName = Name.SubString(0,Name.Pos(",")-1);
//	int ppid_idx = HostName.ToIntDef(-1);
//
//	if( ppid_idx == -1 )
//	{
//		MessageDlg("PPID name missed number!", mtError, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
//
//	if( ppid_idx < 0 || ppid_idx > 999 )
//	{
//		MessageDlg("PPID number is over!", mtError, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
//	DMCIMComm->GlassData["PPID"] = HostName;

	RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
	JobDataList->Variable["SemiAutoRun"]["PPID"] = Name;
	RunData->RunData["RUN"]["MMG_PPID"] = "";
	AutoRun->MMGCount = 1;


//	DMCIMComm->GlassData["PPID"] = Name;

	JobDataList->StopBelowLevel(jbl5);
	JobDataList->Start("SemiAutoRun");

	// TODO : Need to Add SemiAutoRun Interlock
	// Manual UI & PPID Moving Button Hide
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSubSiteDeleteAllClick(TObject *Sender)
{

	int Ret = MessageDlg("Do you want to delete all?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes)
	{
        return;
	}
	adsSubSite->ClearAll();

//	adsSubSite->ColCount = 8;
//	adsSubSite->ColCount = 6;
	adsSubSite->ColCount = 7;//jeonjaehoon 20190508 : Contact repeat count add;
	adsSubSite->RowCount = 2;

    adsSubSite->Cells[0][0] = "";
	adsSubSite->Cells[1][0] = "Name";
    adsSubSite->Cells[2][0] = "X_Pos";
    adsSubSite->Cells[3][0] = "Y_Pos";
    adsSubSite->Cells[4][0] = "Type";
	adsSubSite->Cells[5][0] = "Check";
	adsSubSite->Cells[6][0] = "Contact Count";//jeonjaehoon 20190508 : Contact repeat count add;
//	adsSubSite->Cells[6][0] = "Temp";
//	adsSubSite->Cells[7][0] = "BL";

	adsSubSite->ColWidths[0] = 30;
    adsSubSite->ColWidths[1] = 40;
    adsSubSite->ColWidths[2] = 80;
    adsSubSite->ColWidths[3] = 80;
    adsSubSite->ColWidths[4] = 40;
	adsSubSite->ColWidths[5] = 80;
	adsSubSite->ColWidths[6] = 120;//jeonjaehoon 20190508 : Contact repeat count add;
//	adsSubSite->ColWidths[6] = 80;
//	adsSubSite->ColWidths[7] = 80;

}

void TfrmPPID4HeadV2::SetSubSiteGrid()
{
	for (int i = 0; i < adsSubSite->RowCount ; i++)
    {
		if (adsSubSite->HasCheckBox( 0, i) == false)
			adsSubSite->AddCheckBox( 0, i, false, false);
		if (adsSubSite->HasCheckBox( 5, i) == false)
			adsSubSite->AddCheckBox( 5, i, false, false);
//		if (adsSubSite->HasCheckBox( 6, i) == false)
//			adsSubSite->AddCheckBox( 6, i, false, false);
//		if (adsSubSite->HasCheckBox( 7, i) == false)
//			adsSubSite->AddCheckBox( 7, i, false, false);
	}

	if (adsSubSite->HasCheckBox( 5, 0) == false)
		adsSubSite->AddCheckBox( 5, 0, false, false);
//	if (adsSubSite->HasCheckBox( 6, 0) == false)
//		adsSubSite->AddCheckBox( 6, 0, false, false);
//	if (adsSubSite->HasCheckBox( 7, 0) == false)
//      adsSubSite->AddCheckBox( 7, 0, false, false);

}

void TfrmPPID4HeadV2::InitGroupGrid()
{
	adsGroup->ClearAll();

	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
		adsGroup->ColCount = 7;
//		adsGroup->ColCount = 5;
		adsGroup->RowCount = 2;

		adsGroup->Cells[0][0] = "";
		adsGroup->Cells[1][0] = "Name";
		adsGroup->Cells[2][0] = "X";
		adsGroup->Cells[3][0] = "Y";
//		adsGroup->Cells[4][0] = "BL";
		adsGroup->Cells[4][0] = "TH";//jeonjaehoon 20210713 : TL add
		adsGroup->Cells[5][0] = "HCTYPE";
		adsGroup->Cells[6][0] = "PNLID";

		adsGroup->ColWidths[0] = 30;
		adsGroup->ColWidths[1] = 40;
		adsGroup->ColWidths[2] = 100;
		adsGroup->ColWidths[3] = 100;
		adsGroup->ColWidths[4] = 60;
		adsGroup->ColWidths[5] = 80;
		adsGroup->ColWidths[6] = 80;
//		adsGroup->ColWidths[7] = 80;
	}
	else
	{
		adsGroup->ColCount = 5;
		adsGroup->RowCount = 2;

		adsGroup->Cells[0][0] = "";
		adsGroup->Cells[1][0] = "Name";
		adsGroup->Cells[2][0] = "X";
		adsGroup->Cells[3][0] = "Y";
		adsGroup->Cells[4][0] = "PNLID";

		adsGroup->ColWidths[0] = 30;
		adsGroup->ColWidths[1] = 40;
		adsGroup->ColWidths[2] = 100;
		adsGroup->ColWidths[3] = 100;
		adsGroup->ColWidths[4] = 80;
    }
	if( HWEngine->IOExist["FL_TS_POWER"] )
	{
		adsGroup->UnHideColumn(4);
		adsGroup->UnHideColumn(5);
//		adsGroup->UnHideColumn(6);
		btnBLCheck->Visible = false;
		btnThCheck->Visible = true;
	}
	else
	{
		adsGroup->HideColumn(4);
		adsGroup->HideColumn(5);
//		adsGroup->HideColumn(6);
		btnBLCheck->Visible = false;
		btnThCheck->Visible = false;
	}
}

void TfrmPPID4HeadV2::InitSubSiteGrid()
{
	adsSubSite->ClearAll();
	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
		adsSubSite->ColCount = 10;//jeonjaehoon 20190508 : Contact repeat count add
		adsSubSite->RowCount = 2;

		adsSubSite->Cells[0][0] = "";
		adsSubSite->Cells[1][0] = "Name";
		adsSubSite->Cells[2][0] = "X_Pos";
		adsSubSite->Cells[3][0] = "Y_Pos";
		adsSubSite->Cells[4][0] = "Type";
		adsSubSite->Cells[5][0] = "Check";
		adsSubSite->Cells[6][0] = "Temp";
		adsSubSite->Cells[7][0] = "TL";//jeonjaehoon 20210713 : TL add
		adsSubSite->Cells[8][0] = "MULTI";
		adsSubSite->Cells[9][0] = "Contact CNT";//jeonjaehoon 20190508 : Contact repeat count add;


		adsSubSite->ColWidths[0] = 30;
		adsSubSite->ColWidths[1] = 40;
		adsSubSite->ColWidths[2] = 65;
		adsSubSite->ColWidths[3] = 65;
		adsSubSite->ColWidths[4] = 50;
		adsSubSite->ColWidths[5] = 60;
		adsSubSite->ColWidths[6] = 60;
		adsSubSite->ColWidths[7] = 60;
		adsSubSite->ColWidths[8] = 60;
		adsSubSite->ColWidths[9] = 60;//jeonjaehoon 20190508 : Contact repeat count add
	}
	else
	{
		adsSubSite->ColCount = 7;	//jeonjaehoon 20190508 : Contact repeat count add
		adsSubSite->RowCount = 2;

		adsSubSite->Cells[0][0] = "";
		adsSubSite->Cells[1][0] = "Name";
		adsSubSite->Cells[2][0] = "X_Pos";
		adsSubSite->Cells[3][0] = "Y_Pos";
		adsSubSite->Cells[4][0] = "Type";
		adsSubSite->Cells[5][0] = "Check";
		adsSubSite->Cells[6][0] = "Contact Count";//jeonjaehoon 20190508 : Contact repeat count add;

		adsSubSite->ColWidths[0] = 30;
		adsSubSite->ColWidths[1] = 40;
		adsSubSite->ColWidths[2] = 80;
		adsSubSite->ColWidths[3] = 80;
		adsSubSite->ColWidths[4] = 80;
		adsSubSite->ColWidths[5] = 60;
		adsSubSite->ColWidths[6] = 120;//jeonjaehoon 20190508 : Contact repeat count add
    }

	if( HWEngine->IOExist["FL_TS_POWER"] )
	{
		adsSubSite->UnHideColumn(6);
		adsSubSite->UnHideColumn(7);
//		adsSubSite->UnHideColumn(8);
	}
	else
	{
		adsSubSite->HideColumn(6);
		adsSubSite->HideColumn(7);
//		adsSubSite->HideColumn(8);
	}
}


void TfrmPPID4HeadV2::InitMeasureGrid()
{
    adsMeasure->UnHideColumnsAll() ;

    adsMeasure->ClearAll();

	adsMeasure->ColCount = 23;
    adsMeasure->RowCount = 2;

    adsMeasure->Cells[0][0] = "";
    adsMeasure->Cells[1][0] = "Name";
    adsMeasure->Cells[2][0] = "FL";
	adsMeasure->Cells[3][0] = "Chk";
	adsMeasure->Cells[4][0] = "FLX";
	adsMeasure->Cells[5][0] = "FLY";
	adsMeasure->Cells[6][0] = "FLFOCUS";

	adsMeasure->Cells[7][0] = "FR";
	adsMeasure->Cells[8][0] = "Chk";
	adsMeasure->Cells[9][0] = "FRX";
	adsMeasure->Cells[10][0] = "FRY";
	adsMeasure->Cells[11][0] = "FRFOCUS";

	adsMeasure->Cells[12][0] = "RL";
	adsMeasure->Cells[13][0] = "Chk";
	adsMeasure->Cells[14][0] = "RLX";
	adsMeasure->Cells[15][0] = "RLY";
	adsMeasure->Cells[16][0] = "RLFOCUS";

	adsMeasure->Cells[17][0] = "RR";
	adsMeasure->Cells[18][0] = "Chk";
	adsMeasure->Cells[19][0] = "RRX";
	adsMeasure->Cells[20][0] = "RRY";
	adsMeasure->Cells[21][0] = "RRFOCUS";

	adsMeasure->Cells[22][0] = "SUBSITE";

    adsMeasure->ColWidths[0] = 30;
	adsMeasure->ColWidths[1] = 40;

	adsMeasure->ColWidths[2] = 40;
	adsMeasure->ColWidths[3] = 30;
	adsMeasure->ColWidths[4] = 80;
	adsMeasure->ColWidths[5] = 80;
	adsMeasure->ColWidths[6] = 80;

	adsMeasure->ColWidths[7] = 40;
	adsMeasure->ColWidths[8] = 30;
	adsMeasure->ColWidths[9] = 80;
	adsMeasure->ColWidths[10] = 80;
	adsMeasure->ColWidths[11] = 80;

	adsMeasure->ColWidths[12] = 40;
	adsMeasure->ColWidths[13] = 30;
	adsMeasure->ColWidths[14] = 80;
	adsMeasure->ColWidths[15] = 80;
	adsMeasure->ColWidths[16] = 80;

	adsMeasure->ColWidths[17] = 40;
	adsMeasure->ColWidths[18] = 30;
	adsMeasure->ColWidths[19] = 80;
	adsMeasure->ColWidths[20] = 80;
	adsMeasure->ColWidths[21] = 80;

	adsMeasure->ColWidths[22] = 100;

	adsMeasure->HideColumn(4);
	adsMeasure->HideColumn(5);
	adsMeasure->HideColumn(6);

	adsMeasure->HideColumn(9);
	adsMeasure->HideColumn(10);
	adsMeasure->HideColumn(11);

	adsMeasure->HideColumn(14);
	adsMeasure->HideColumn(15);
	adsMeasure->HideColumn(16);

	adsMeasure->HideColumn(19);
	adsMeasure->HideColumn(20);
	adsMeasure->HideColumn(21);
}

void TfrmPPID4HeadV2::InitWizardCoordinateGrid()
{
    adsWizardGlass->ClearAll();

	adsWizardGlass->ColCount = 5;
	adsWizardGlass->RowCount = 2;


	adsWizardGlass->Cells[0][0] = "";
	adsWizardGlass->Cells[1][0] = "Name";
	adsWizardGlass->Cells[2][0] = "X";
	adsWizardGlass->Cells[3][0] = "Y";
	adsWizardGlass->Cells[4][0] = "PNLID";


	adsWizardGlass->ColWidths[0] = 20;
	adsWizardGlass->ColWidths[1] = 30;
	adsWizardGlass->ColWidths[2] = 90;
	adsWizardGlass->ColWidths[3] = 90;
	adsWizardGlass->ColWidths[4] = 90;
}


void TfrmPPID4HeadV2::LoadGeneral()
{
	edtRevision->Text    	= PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Revision", "Value") ;
	edtUpdateDate->Text    	= PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Update date", "Value") ;
	rdoGlassType->ItemIndex = StrToIntDef(PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Glass Type", "Value"),0) ;
	rdoStageAngle->ItemIndex= StrToIntDef(PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Stage angle", "Value"),0) ;
	rdoIonizerControl->ItemIndex =StrToIntDef( PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Ionizer control", "Value"),0) ;
	edtMMGPPID->Text    	= PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "MMG recipe", "Value") ;
	edtAlignRecipe->Text    = PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC", "Align recipe", "Value") ;
	cboxTesterRecipe->Text  = PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC", "Tester Recipe", "Value") ;

	edtMeaRetryCount->Text	= PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Mea Retry Count"	, "Value");

	SetAngleIndex         =  StrToIntDef(PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Stage angle", "Value"),0) ;

	if (edtAlignRecipe->Text != "")
	{
		if( RunData->RunData["RUN"]["MODE"] != "AUTO" ||
			RunData->RunData["RUN"]["MODE"] != "SEMI-AUTO" )
		{
			AutoGlassAlign->LoadAlignData(edtAlignRecipe->Text);
		}
	}

	// Kevin add 2014.11.05 : Pin LRA (진동 )
	if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Pad Scratch", "Value") == "True")
		chkPadScratch->Checked = true;
	else
		chkPadScratch->Checked = false;


	if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Auto focus", "Value") == "True")
        chkFocusEnable->Checked = true;
	else
        chkFocusEnable->Checked = false;

    if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Group search", "Value") == "True")
		chkGroupSearchEnable->Checked = true;
	else
		chkGroupSearchEnable->Checked = false;

	if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Search fail skip", "Value") == "True")
		chkSearchFailSkip->Checked = true;
	else
		chkSearchFailSkip->Checked = false;

	// JJangse 2018.07.07: Search Fail Skip Function Modify
	if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Search fail skip Contact Use", "Value") == "True")
		chkSearchFailSkip_ContactUse->Checked = true;
	else
		chkSearchFailSkip_ContactUse->Checked = false;
	//

    if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Image save", "Value") == "True")
		chkImageSaveContact->Checked = true;
	else
		chkImageSaveContact->Checked = false;

	if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Align image save", "Value") == "True")
		chkImageSaveAlign->Checked = true;
	else
		chkImageSaveAlign->Checked = false;

	// Kevin add 2014.11.04 : Blob image Function
	if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Blob image check", "Value") == "True")
		chkBlobImagecheck->Checked = true;
	else
		chkBlobImagecheck->Checked = false;

	// Kevin add : Vision Recipe Selection
	//-------------------------------------------------------
	bool find = false;
	String sVRecipeName = "";
	cboxVisionRecipe->ItemIndex = -1;
	sVRecipeName = PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe", "Value");

	for( int i = 0; i < cboxVisionRecipe->Items->Count; i++ )
	{
		if( cboxVisionRecipe->Items->Strings[i] == sVRecipeName )
		{
			cboxVisionRecipe->ItemIndex = i;
			find = true;
			break;
		}
	}

	if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
	{
		String VRecipeName = PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe", "Value");
		cboxVisionRecipe->Clear();
		cboxVisionRecipe->Items->Add(VRecipeName);
		cboxVisionRecipe->ItemIndex = 0;
		find = true;
    }

	if( find == false )
	{
		String tmpStr = PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe", "Value") + " file not found in vision recipe folder.";
		LogEqp->AddLog(tmpStr);
		MessageDlg("Can't find vision recipe.", mtError, TMsgDlgButtons() << mbOK, 0);
	}
	//-------------------------------------------------------

    if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Focus map", "Value") == "True")
		chkFocusMap->Checked = true;
	else
		chkFocusMap->Checked = false;

	if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|VISION" , "Pad search", "Value") == "True")
		chkPadSearchEnable->Checked = true;
	else
		chkPadSearchEnable->Checked = false;

	edtFrontLeft->Text     = PPIDSetup->GetAttribute("DATASECTION|GENERAL|OVERRIDE", "FL override", "Value") ;
	edtFrontRight->Text    = PPIDSetup->GetAttribute("DATASECTION|GENERAL|OVERRIDE", "FR override", "Value") ;
	edtRearLeft->Text      = PPIDSetup->GetAttribute("DATASECTION|GENERAL|OVERRIDE", "RL override", "Value") ;
	edtRearRight->Text     = PPIDSetup->GetAttribute("DATASECTION|GENERAL|OVERRIDE", "RR override", "Value") ;

	// JJangse 2018.02.13 : PPID-Transfer Mode Add
	if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|FUNCTION" , "TransferMode", "Value") == "True")
	{
		chk_TransferMode->Checked = true;
	}
	else
	{
		chk_TransferMode->Checked = false;
	}
	//----------------------------------------------

	//jeonjaehoon 20200403 : CIM RECIPE_STATE_CHANGE Add
	if (PPIDSetup->GetAttribute("DATASECTION|GENERAL|FUNCTION" , "RecipeUseEnable", "Value") == "True")
	{
		chk_RecipeUseEnable->Checked = true;
	}
	else
	{
		chk_RecipeUseEnable->Checked = false;
	}

}

void TfrmPPID4HeadV2::SaveGeneral()
{
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "Revision"		, "Value",  edtRevision->Text    	      	);
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "Update date"		, "Value",  edtUpdateDate->Text         	);
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "Glass Type"		, "Value",  StrToIntDef(rdoGlassType->ItemIndex      ,0    ));
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "Stage angle"		, "Value",  StrToIntDef(rdoStageAngle->ItemIndex     ,0    ));
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "Ionizer control"	, "Value",  StrToIntDef(rdoIonizerControl->ItemIndex ,0)    );
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "MMG recipe"		, "Value",  edtMMGPPID->Text    	      	);
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "Align recipe"	, "Value",  edtAlignRecipe->Text        	);
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "Tester Recipe"	, "Value",  cboxTesterRecipe->Text        );

	PPIDSetup->SetAttribute("DATASECTION|GENERAL|BASIC" , "Mea Retry Count"	, "Value",  edtMeaRetryCount->Text        );
	PosData->Value["ETC"]["MEA_RETRY_COUNT"]["Value"] = edtMeaRetryCount->Text;

	// Kevin add 2014.11.05 : Pin LRA (진동 )
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Pad Scratch"	, "Value",  chkPadScratch->Checked  ? "True" : "False" );

	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Auto focus"		, "Value",  chkFocusEnable->Checked  ? "True" : "False" );
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Group search"	, "Value",  chkGroupSearchEnable->Checked  ? "True" : "False" );
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Search fail skip", "Value", chkSearchFailSkip->Checked  ? "True" : "False" );

	// JJangse 2018.07.07: Search Fail Skip Function Modify
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Search fail skip Contact Use", "Value",  chkSearchFailSkip_ContactUse->Checked  ? "True" : "False" );
	//

	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Image save"		, "Value",  chkImageSaveContact->Checked  ? "True" : "False" );
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Align image save", "Value", chkImageSaveAlign->Checked  ? "True" : "False" );

	// Kevin add 2014.11.04 : Blob image Function
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Blob image check", "Value",  chkImageSaveAlign->Checked  ? "True" : "False" );

	// Kevin add : Vision Recipe Selection
	//-------------------------------------------------------
	if( cboxVisionRecipe->ItemIndex == -1 )
	{
		MessageDlg("Vision recipe is not selected.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	else
	{
		PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe", "Value"   ,  cboxVisionRecipe->Items->Strings[cboxVisionRecipe->ItemIndex] );
	}
	//-------------------------------------------------------

	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Focus map"	, "Value",  chkFocusMap->Checked  ? "True" : "False" );
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|VISION" , "Pad search"	, "Value",  chkPadSearchEnable->Checked  ? "True" : "False" );

	float fOverRideMax = 100;
	String strOverMax = "100";
	if( edtFrontLeft->Text != "" )
	{
		float FLOverValue = StrToFloatDef(edtFrontLeft->Text,0);
		if( FLOverValue > fOverRideMax )	{	edtFrontLeft->Text = strOverMax;	}
	}
	else
	{
		edtFrontLeft->Text = "0";
	}

	if( edtFrontRight->Text != "" )
	{
		float FROverValue = StrToFloatDef(edtFrontRight->Text,0);
		if( FROverValue > fOverRideMax )	{	edtFrontRight->Text = strOverMax;	}
	}
	else
	{
		edtFrontRight->Text = "0";
	}

	if( edtRearLeft->Text != "" )
	{
		float RLOverValue = StrToFloatDef(edtRearLeft->Text,0);
		if( RLOverValue > fOverRideMax )	{	edtRearLeft->Text = strOverMax;	}
	}
	else
	{
		edtRearLeft->Text = "0";
	}

	if( edtRearRight->Text != "" )
	{
		float RROverValue = StrToFloatDef(edtRearRight->Text,0);
		if( RROverValue > fOverRideMax )	{	edtRearRight->Text = strOverMax;	}
	}
	else
	{
		edtRearRight->Text = "0";
	}

	PPIDSetup->SetAttribute("DATASECTION|GENERAL|OVERRIDE" , "FL override", "Value",  edtFrontLeft->Text   	);
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|OVERRIDE" , "FR override", "Value",  edtFrontRight->Text  	);
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|OVERRIDE" , "RL override", "Value",  edtRearLeft->Text    	);
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|OVERRIDE" , "RR override", "Value",  edtRearRight->Text   	);

	// JJangse 2018.02.13 : PPID-Transfer Mode Add
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|FUNCTION" , "TransferMode", "Value",  chk_TransferMode->Checked  ? "True" : "False" );
	//----------------------------------------------

	//jeonjaehoon 20200403 : CIM RECIPE_STATE_CHANGE Add
	PPIDSetup->SetAttribute("DATASECTION|GENERAL|FUNCTION" , "RecipeUseEnable", "Value",  chk_RecipeUseEnable->Checked  ? "True" : "False" );

        m_pRecipeDataList->Clear();

		AddToList("[GENERAL]");
		AddToList("AlignFileName=" 		+ edtAlignRecipe->Text );
		AddToList("Angle=" 				+ IntToStr(rdoStageAngle->ItemIndex) );
		AddToList("GlassType=" 			+ IntToStr(rdoGlassType->ItemIndex) );
		AddToList("Vision_RCPName=" 	+ cboxVisionRecipe->Text );
		AddToList("Accuracy=3" 		);
		AddToList("OverrideEnable=1" 	);
		AddToList("FLPinOverride=" 		+ edtFrontLeft->Text );
		AddToList("FRPinOverride=" 		+ edtFrontRight->Text );
		AddToList("RLPinOverride=" 		+ edtRearLeft->Text );
		AddToList("RRPinOverride=" 		+ edtRearRight->Text );
		AddToList("FLGroupSearch=1" 	);
        AddToList("FRGroupSearch=1" 	);
		AddToList("RLGroupSearch=1" 	);
		AddToList("RRGroupSearch=1" 	);
        AddToList("IlluminatorEnabled=1");
		AddToList("IonizerControl=" 		+ IntToStr(rdoIonizerControl->ItemIndex) );
        AddToList("BrightFrontLeft=4" 	);
		AddToList("BrightFrontRight=4" 	);
		AddToList("BrightRearLeft=4" 	);
		AddToList("BrightRearRight=4" 	);
		AddToList("TESTER_RECIPE=" 		+ cboxTesterRecipe->Text 	);

		m_pRecipeDataList->SaveToFile(m_sPathRecipeBodyName);

		String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
		std::auto_ptr <TIniFile > iniF(new TIniFile(path));
		String Path_D = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\Recipe\\RecipeBody\\" + m_sPathRecipeBodyName + ".txt";

		CopyFile(m_sPathRecipeBody.c_str(), Path_D.c_str(), true);
}

void __fastcall TfrmPPID4HeadV2::adsSubSiteGetEditorType(TObject *Sender,
		int ACol, int ARow, TEditorType &AEditor)
{

	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;

    if (ACol == 4)
    {
        AEditor = edComboList;
        grid->ClearComboString();
        String Path = ExtractFilePath(Application->ExeName);
        grid->Combobox->Items->LoadFromFile(Path + "meatype.dat");

        grid->Combobox->Width = 70;

    }

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnAlignRecipeOpenClick(TObject *Sender)
{
	String Path = OpenDialog("Align\\", "*.agn");

    if (Path == "" ) return;

	edtAlignRecipe->Text = ExtractFileName(Path);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnMoveAvoidClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to move to avoid position?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	btnAllJobStop->Click();	// JJangse 2018.06.11 : SemiAuto Interlock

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

void __fastcall TfrmPPID4HeadV2::btnGroupSearchStopClick(TObject *Sender)
{
	adsGroup->Options >> goRowSelect ;
	adsGroup->Options << goEditing ;
	JobDataList->Stop("GroupSearch");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnExecuteAlignRecipeClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to execute glass align?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (Ret != mrYes)
    {
		return;
    }

    JobDataList->Variable["GlassAlignType2"]["AlignRecipe"] = edtAlignRecipe->Text;
    if (chkImageSaveAlign->Checked)
	{
        JobDataList->Variable["GlassAlignType2"]["IMGSAVE"] = "True";
    }
    else
    {
		JobDataList->Variable["GlassAlignType2"]["IMGSAVE"] = "False";
	}

	if( cboxVisionRecipe->ItemIndex == -1 )
	{
		if( HWCommon->Simulation == false && HWCommon->VisionPass == false )
		{
    		MessageDlg("Vision recipe is not selected.", mtError, TMsgDlgButtons() << mbOK, 0);
    		return;
		}
	}

	String Code;
	if (AutoLinear->CheckDoorOpen(Code) == false && IsDebuggerPresent() == false)
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( JobDataList->GetState("GlassAlignType2") != jbsRun )
	{
		String sGlassType = "";

		if		( rdoGlassType->ItemIndex == 1 )	{	sGlassType = "A";	} //FRONT A
		else if	( rdoGlassType->ItemIndex == 2 )	{	sGlassType = "B";	} //REAR B
		else                                        {	sGlassType = "WHOLE";	} //WHOLE

		JobDataList->Variable["GlassAlignType2"]["AlignType"	] 	= sGlassType;
		JobDataList->Variable["GlassAlignType2"]["AlignRecipe"	] 	= ExtractFileName(edtAlignRecipe->Text);
		JobDataList->Variable["GlassAlignType2"]["IMGSAVE"		] 	= "True";

		JobDataList->Variable["GlassAlignType2"]["VISIONRECIPE"] = cboxVisionRecipe->Items->Strings[cboxVisionRecipe->ItemIndex]; // Kevin add : Vision Recipe Selection
		JobDataList->Start("GlassAlignType2");
		JobEndCheck->AddMsg("GlassAlignType2", "Glass Align finished");
	}
	else
	{
		MessageDlg("Glass Align is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnLoadVisionRecipeClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( cboxVisionRecipe->ItemIndex == -1 )
	{
		MessageDlg("Vision recipe is not selected.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["RecipeLoad"]["Name"] = cboxVisionRecipe->Items->Strings[cboxVisionRecipe->ItemIndex]; // Kevin add : Vision Recipe Selection
	JobDataList->Start("RecipeLoad");
}
//---------------------------------------------------------------------------

Variant TfrmPPID4HeadV2::GetGroupPosX(String Name)
{
	return NULL;
}
//---------------------------------------------------------------------------

Variant TfrmPPID4HeadV2::GetGroupPosY(String Name)
{
	return NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnMeasueAllSearchClick(TObject *Sender)
{
	// james 2018.07.20 : Open Page Close
	if(frmEtcData		!= NULL)	frmEtcData->Close();
	//

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret = MessageDlg("Do you want to execute all search start?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if (Ret != mrYes)
	{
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

	if( AutoGlassAlign->AlignFinished == false )
	{
		//MessageDlg("Glass is not aligned yet.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		//return;
	}

	AllSearchSeq  = 0;
	SearchRow = adsMeasure->Row ;

	if (SearchRow < 1)
    {
		MessageDlg("Invalid.", mtConfirmation, TMsgDlgButtons() << mbOK, 0);
        return;
    }

	adsMeasure->Options << goRowSelect;

	AutoMeasure->MeasureGrid = (void*) adsMeasure;

		// DoongBin
	String sGlsType = "";
	if		( rdoGlassType->ItemIndex == 0 )	{	sGlsType = "AB";	}
	else if	( rdoGlassType->ItemIndex == 1 )	{	sGlsType = "A";		}  //2022.06.08
	else                                        {	sGlsType = "B";		}  //2022.06.08

	RunData->RunData["GLASS"]["RUN_GLASS"] = sGlsType;

	JobDataList->Start("AllSearch");

	JobEndCheck->AddMsg("AllSearch","All search finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnStopAllSearchClick(TObject *Sender)
{
	adsMeasure->Options >> goRowSelect ;
	adsMeasure->Options << goEditing ;
	JobDataList->Stop("AllSearch");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::chkMeasureHideClick(TObject *Sender)
{
	if (chkMeasureHide->Checked)
	{
		adsMeasure->HideColumn(4);
    	adsMeasure->HideColumn(5);
    	adsMeasure->HideColumn(6);

    	adsMeasure->HideColumn(9);
    	adsMeasure->HideColumn(10);
    	adsMeasure->HideColumn(11);

    	adsMeasure->HideColumn(14);
    	adsMeasure->HideColumn(15);
    	adsMeasure->HideColumn(16);

    	adsMeasure->HideColumn(19);
    	adsMeasure->HideColumn(20);
    	adsMeasure->HideColumn(21);
    }
	else
    {
        adsMeasure->UnHideColumn(4);
        adsMeasure->UnHideColumn(5);
        adsMeasure->UnHideColumn(6);

		adsMeasure->UnHideColumn(9);
		adsMeasure->UnHideColumn(10);
		adsMeasure->UnHideColumn(11);

		adsMeasure->UnHideColumn(14);
		adsMeasure->UnHideColumn(15);
		adsMeasure->UnHideColumn(16);

    	adsMeasure->UnHideColumn(19);
    	adsMeasure->UnHideColumn(20);
		adsMeasure->UnHideColumn(21);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnMeasureStopClick(TObject *Sender)
{
	adsMeasure->Options >> goRowSelect ;
	adsMeasure->Options << goEditing ;

	JobDataList->StopLevel(jbl9);
	JobDataList->StopLevel(jbl10);

	RunData->RunData["RUN"]["MODE"] = "NONE";
	RunData->RunData["RUN"]["EXECUTE"] = "NONE";

	JobDataList->Start("FL_HCMEASTOP");
	JobDataList->Start("FR_HCMEASTOP");
	JobDataList->Start("RL_HCMEASTOP");
	JobDataList->Start("RR_HCMEASTOP");

//	JobDataList->Start("BL_STOP_DEFAULT");

	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");

	RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";
	JobDataList->Stop("SemiAutoRun");

//	// Kevin 2016.01.22 : Add Tester Abort ( Send INI )
//	if( JobDataList->GetState("TesterINI") != jbsRun ) JobDataList->Start("TesterINI");
//	if( JobDataList->GetState("TCPIP_TesterINI") != jbsRun ) JobDataList->Start("TCPIP_TesterINI");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::chkGroupSearchEnableClick(TObject *Sender)
{
    if (chkGroupSearchEnable->Checked)
    {
        chkFocusMap->Enabled = true;
        chkFocusEnable->Enabled = true;
    }
    else
    {
        chkFocusMap->Enabled = false;
		chkFocusEnable->Enabled = false;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::chkFocusMapClick(TObject *Sender)
{
	if (chkFocusMap->Checked )
	{
		chkFocusEnable->Checked = false;
	}

	if (chkFocusEnable ->Checked==false &&chkFocusMap ->Checked==false)
	{
		chkFocusEnable->Checked = true;
	}

}
//---------------------------------------------------------------------------


void __fastcall TfrmPPID4HeadV2::btnAllJobStopClick(TObject *Sender)
{
	JobDataList->StopLevel(jbl9);
	JobDataList->StopLevel(jbl10);

	JobDataList->Start("FL_HCMEASTOP");
	JobDataList->Start("FR_HCMEASTOP");
	JobDataList->Start("RL_HCMEASTOP");
	JobDataList->Start("RR_HCMEASTOP");

	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");


//	// Kevin 2016.01.22 : Add Tester Abort ( Send INI )
//	if( JobDataList->GetState("TesterINI") != jbsRun ) JobDataList->Start("TesterINI");
//	if( JobDataList->GetState("TCPIP_TesterINI") != jbsRun ) JobDataList->Start("TCPIP_TesterINI");

//	JobDataList->Start("BL_STOP_DEFAULT");
	HWEngine->AllStop();
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnNewClick(TObject *Sender)
{
	String Path = SaveDialog("PPID", "PPID |*.xml");

	if( Path == "" ) return;

	String tmpStr = ExtractFileName(Path);

	tmpStr = tmpStr.SubString(1,tmpStr.Pos(".xml")-1);

//	int ppid_idx = StrToIntDef(tmpStr.SubString(0,tmpStr.Pos(",")-1),-1);
//
//	if( ppid_idx == -1 )
//	{
//		MessageDlg("PPID name missed number!", mtError, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
//
//	if( ppid_idx < 0 || ppid_idx > 9999 )
//	{
//		MessageDlg("PPID number is over!", mtError, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	bool ppid = PPID_FIND(tmpStr);//IntToStr(ppid_idx));
	if( ppid == true )
	{
		MessageDlg("PPID is Exist!!!\nPlease, Save the file as a different name. ", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
    }

	String sFileName = ExtractFileName(Path);
	sFileName = sFileName.SubString(1,sFileName.Pos(".xml")-1).UpperCase();

	//HCY Add 2/21/2018 : CheckPPID Name Validation
	String sMsgRecipeValid = DMCIMComm->IsValidRecipeName( sFileName );

	String defPath = ExtractFilePath(Application->ExeName) + "Default\\ppid.xml";
	CopyFile(defPath.c_str(), Path.c_str(), true);

//	AnsiString sIDX  = sFileName.SubString(0,sFileName.Pos(",")-1);
//	AnsiString sName = sFileName.SubString(sFileName.Pos(",")+1,sFileName.Length());
//	PPID_LIST_SAVE(sIDX,sName);

	Path = ExtractFileName(Path);
	String PPIDName = Path.SubString(0, Path.Pos(".xml")-1);

	Path = "PPID\\" + Path;
	PPIDSetup->Open(Path);

	this->Caption = "PPID - " + sFileName;

	m_sPathRecipeBodyName = m_sPathRecipeBody + sFileName + ".txt";

	// Kevin Add 2016.01.06 : Auto Angle Offset
	NewFlagForAngleOffset = true;

	LoadGeneral();
	LoadGroupPosition();
	LoadWizardGlassCoordinate();
	LoadMeasurePosition();

	cmbSubSite->Items->CommaText = PPIDSetup->ChildList("DATASECTION|SUBSITE");
	cmbSubSite->ItemIndex = 0;
	LoadSubSite(cmbSubSite->Text);

	edtRevision->Text = "1";
	TDateTime NowTime = Now();
	edtUpdateDate->Text = FormatDateTime("YYMMDDHHNNSS" , NowTime);

	SaveGeneral();

	DMCIMComm->FireEvent("RECIPE_CHANGE_REPORT","Create", sFileName);

	recipe = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnDeleteClick(TObject *Sender)
{
	if( recipe == false )
	{
		MessageDlg("PPID is not selected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	recipe = false;
	String Name = PPIDSetup->FileName();
	String Version = PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC", "Update date", "Value");
	if (Name == "") return;

	int Ret = MessageDlg("Do you want to delete?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	Name = ExtractFileName(Name);
	Name = Name.SubString(1,Name.Pos(".xml")-1);

	int ppid_idx = StrToIntDef(Name.SubString(0,Name.Pos(",")-1),-1);

//	if( ppid_idx == -1 )
//	{
//		MessageDlg("PPID name missed number!", mtError, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
//
//	if( ppid_idx < 0 || ppid_idx > 9999 )
//	{
//		MessageDlg("PPID number is over!", mtError, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}

	DMCIMComm->FireEvent("RECIPE_CHANGE_REPORT","D",Name);

	this->Caption = "PPID";

	PPIDSetup->Close();
	DeleteFile(PPIDSetup->FileName());

//	AnsiString sppid = IntToStr(ppid_idx);
//	PPID_LIST_RESAVE(sppid);
	PPID_LIST_RESAVE(Name);

	return;
}
//---------------------------------------------------------------------------

bool TfrmPPID4HeadV2::CheckMeaError(String & ErrMsg)
{
	int Row = adsMeasure->Row;
	bool bRet = true;
	int nErrFL = 0, nErrFR = 0, nErrRL = 0, nErrRR = 0;
	int nErr1=0,nErr2=0,nErr3=0,nErr4=0,nErr5=0,nErr6=0,nErr7=0,nErr8=0,nErr9=0,nErr10=0,nErr11=0;

	bool Errflag = false;
	//String ErrMsg ;

	adsMeasure->Options >> goRowSelect;

    for (int i = 1; i < adsMeasure->RowCount; i++)
	{
		bool fls, frs, rls, rrs;
		adsMeasure->GetCheckBoxState(3, i , fls);
		adsMeasure->GetCheckBoxState(8, i , frs);
		adsMeasure->GetCheckBoxState(13, i , rls);
		adsMeasure->GetCheckBoxState(18, i , rrs);

		String LX;
		String RX;
		String FZ;

		String FL_X = "", FR_X = "";
		String RL_X = "", RR_X = "";
		String FG_Y = "", RG_Y = "";
		String FL_Y = "", FR_Y = "";
		String RL_Y = "", RR_Y = "";

		String FL_NAME = "", FR_NAME = "", RL_NAME = "", RR_NAME = "";
		bool bErrA, bErrB, bErrC;

		int InvalidColNo = 0;

		for(int j = 0; j < 23; j++)
		{
			adsMeasure->CellProperties[j][i]->BrushColor = clWhite;
		}
		adsMeasure->Refresh();

		if (fls == true)
		{
			if (adsMeasure->Cells[6][i] == "" )
			{
				if (chkFocusEnable->Checked == true) adsMeasure->Cells[6][i] ="0" ;
			}

			LX = adsMeasure->Cells[4][i];
			RX = adsMeasure->Cells[5][i];
			FZ = adsMeasure->Cells[6][i];

			Errflag = bErrA = bErrB = bErrC = false;
			if (CheckFloatType(LX) == false){ Errflag = true; bErrA = true;	}
			if (CheckFloatType(RX) == false){ Errflag = true; bErrB = true;	}
			if (CheckFloatType(FZ) == false){ Errflag = true; bErrC = true;	}

			if (Errflag == true)
			{
				//ErrMsg = "Invalid data(front left)";
				nErrFL++;
				adsMeasure->CellProperties[2][i]->BrushColor = clRed;
				if( bErrA )	adsMeasure->CellProperties[4][i]->BrushColor = clRed;
				if( bErrB )	adsMeasure->CellProperties[5][i]->BrushColor = clRed;
				if( bErrC )	adsMeasure->CellProperties[6][i]->BrushColor = clRed;
				//adsMeasure->CellProperties[InvalidColNo][i]->BrushColor = clRed;
				adsMeasure->Options << goRowSelect;
				adsMeasure->Row = i;
				adsMeasure->Refresh();
				adsMeasure->Options >> goRowSelect;
				//MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
				//return  Errflag;
				bRet = false;
			}


			FL_X = LX;
			FL_Y = RX;
			FG_Y = RX;
			FL_NAME = adsMeasure->Cells[2][i];
		}

		if (frs == true)
		{
			if (adsMeasure->Cells[11][i] == "" )
			{
				if (chkFocusEnable->Checked == true) adsMeasure->Cells[16][i] ="0" ;
			}

			LX = adsMeasure->Cells[9][i];
			RX = adsMeasure->Cells[10][i];
			FZ = adsMeasure->Cells[11][i];

			Errflag = bErrA = bErrB = bErrC = false;
			if (CheckFloatType(LX) == false) { Errflag = true; bErrA = true;	}
			if (CheckFloatType(RX) == false) { Errflag = true; bErrB = true;	}
			if (CheckFloatType(FZ) == false) { Errflag = true; bErrC = true;	}
			//if (fls == true && FG_Y != RX)   { Errflag = true; bErrB = true;	}
			if (Errflag == true)
			{
				//ErrMsg = "Invalid data(front right)";
				nErrFR++;
				adsMeasure->CellProperties[7][i]->BrushColor = clRed;
				if( bErrA )	adsMeasure->CellProperties[9][i]->BrushColor = clRed;
				if( bErrB )	adsMeasure->CellProperties[10][i]->BrushColor = clRed;
				if( bErrC )	adsMeasure->CellProperties[11][i]->BrushColor = clRed;
				//adsMeasure->CellProperties[InvalidColNo][i]->BrushColor = clRed;
                adsMeasure->Options << goRowSelect;
				adsMeasure->Row = i;
				adsMeasure->Refresh();
				adsMeasure->Options >> goRowSelect;
				//MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
				//return  Errflag;
				bRet = false;
			}
			FR_X = LX;
			FR_Y = RX;
			FG_Y = RX;
			FR_NAME = adsMeasure->Cells[7][i];
		}

		if (rls == true)
		{
			if (adsMeasure->Cells[16][i] == "" )
			{
				if (chkFocusEnable->Checked == true) adsMeasure->Cells[21][i] ="0" ;
			}

			LX = adsMeasure->Cells[14][i];
			RX = adsMeasure->Cells[15][i];
			FZ = adsMeasure->Cells[16][i];

			Errflag = bErrA = bErrB = bErrC = false;
			if (CheckFloatType(LX) == false){ Errflag = true; bErrA = true;	}
			if (CheckFloatType(RX) == false){ Errflag = true; bErrB = true;	}
			if (CheckFloatType(FZ) == false){ Errflag = true; bErrC = true;	}
			if (Errflag == true)
			{
				//ErrMsg = "Invalid data(rear left)";
				nErrRL++;
				adsMeasure->CellProperties[12][i]->BrushColor = clRed;
				if( bErrA )	adsMeasure->CellProperties[14][i]->BrushColor = clRed;
				if( bErrB )	adsMeasure->CellProperties[15][i]->BrushColor = clRed;
				if( bErrC )	adsMeasure->CellProperties[16][i]->BrushColor = clRed;
				//adsMeasure->CellProperties[InvalidColNo][i]->BrushColor = clRed;
				adsMeasure->Options << goRowSelect;
				adsMeasure->Row = i;
				adsMeasure->Refresh();
				adsMeasure->Options >> goRowSelect;
				//MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
				//return  Errflag;
				bRet = false;
			}
			RL_X = LX;
			RL_Y = RX;
			RG_Y = RX;
			RL_NAME = adsMeasure->Cells[12][i];
		}

		if (rrs == true)
		{
			if (adsMeasure->Cells[21][i] == "" )
			{
				if (chkFocusEnable->Checked == true) adsMeasure->Cells[31][i] ="0" ;
			}

			LX = adsMeasure->Cells[19][i];
			RX = adsMeasure->Cells[20][i];
			FZ = adsMeasure->Cells[21][i];

			Errflag = bErrA = bErrB = bErrC = false;
			if (CheckFloatType(LX) == false) { Errflag = true;  bErrA = true;	}
			if (CheckFloatType(RX) == false) { Errflag = true;  bErrB = true;	}
			if (CheckFloatType(FZ) == false) { Errflag = true;  bErrC = true;	}
			//if (rls == true && RG_Y != RX)   { Errflag = true; 	bErrB = true;	}
			if (Errflag == true)
			{
				//ErrMsg = "Invalid data(rear right)";
				nErrRR++;
				adsMeasure->CellProperties[17][i]->BrushColor = clRed;
				if( bErrA )	adsMeasure->CellProperties[19][i]->BrushColor = clRed;
				if( bErrB )	adsMeasure->CellProperties[20][i]->BrushColor = clRed;
				if( bErrC )	adsMeasure->CellProperties[21][i]->BrushColor = clRed;
				//adsMeasure->CellProperties[InvalidColNo][i]->BrushColor = clRed;
                adsMeasure->Options << goRowSelect;
				adsMeasure->Row = i;
				adsMeasure->Refresh();
				adsMeasure->Options >> goRowSelect;
				//MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
				//return  Errflag;
				bRet = false;
			}
			RR_X = LX;
			RR_Y = RX;
			RG_Y = RX;
			RR_NAME = adsMeasure->Cells[17][i];
		}

//		// JJangse 2018.05.26 : PPID Save
//		if( fls == false && frs == false && rls == false && rrs == false )
//		{
//			return true;
//		}
//		//-----------------------------------------------------------

		String SubSiteName = adsMeasure->Cells[22][i];

		if( fls || frs || rls || rrs )
		{
			if (SubSiteName == "")
			{
			   //ErrMsg = "Invalid data(subsite name)";
			   adsMeasure->Options << goRowSelect;
			   adsMeasure->CellProperties[22][i]->BrushColor = clRed;
			   adsMeasure->Row = i;
			   adsMeasure->Refresh();
			   adsMeasure->Options >> goRowSelect;
			   //MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
			   //return  Errflag;
			   nErr1++;
			   bRet = false;

			}
		}

		if( FL_NAME != "" && (FL_NAME == FR_NAME))
		{
		   //ErrMsg = "Invalid data - FL - FR Site Name is Same!";
		   adsMeasure->Options << goRowSelect;
		   adsMeasure->CellProperties[2][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[7][i]->BrushColor = clRed;
		   adsMeasure->Row = i;
		   adsMeasure->Refresh();
		   adsMeasure->Options >> goRowSelect;
		   //MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		   //return  Errflag;
		   nErr2++;
		   bRet = false;
		}

		if( RL_NAME != "" && (RL_NAME == RR_NAME))
		{
		   //ErrMsg = "Invalid data - RL - RR Site Name is Same!";
           adsMeasure->Options << goRowSelect;
		   adsMeasure->CellProperties[12][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[17][i]->BrushColor = clRed;
		   adsMeasure->Row = i;
		   adsMeasure->Refresh();
		   adsMeasure->Options >> goRowSelect;
		   //MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		   //return  Errflag;
		   nErr3++;
		   bRet = false;
		}

		if( FL_X != "" && FR_X != "" && StrToFloatDef(FL_X,0) >= StrToFloatDef(FR_X,0))
		{
		   //ErrMsg = "Invalid data - FL - FR Site Position Error!";
		   adsMeasure->Options << goRowSelect;
		   adsMeasure->CellProperties[2][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[7][i]->BrushColor = clRed;
		   adsMeasure->Row = i;
		   adsMeasure->Refresh();
		   adsMeasure->Options >> goRowSelect;
		   //MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		   //return  Errflag;
		   nErr4++;
		   bRet = false;
		}

		if( RL_X != "" && RR_X != "" && StrToFloatDef(RL_X,0) >= StrToFloatDef(RR_X,0))
		{
		   //ErrMsg = "Invalid data - RL - RR Site Position Error!";
		   adsMeasure->Options << goRowSelect;
		   adsMeasure->CellProperties[12][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[17][i]->BrushColor = clRed;
		   adsMeasure->Row = i;
		   adsMeasure->Refresh();
		   adsMeasure->Options >> goRowSelect;
		   //MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		   //return  Errflag;
		   nErr5++;
		   bRet = false;
		}

		if( FG_Y != "" && RG_Y != "" && StrToFloatDef(FG_Y,0) >= StrToFloatDef(RG_Y,0))
		{
		   //ErrMsg = "Invalid data - FG - RG Site Position Error!";
		   adsMeasure->Options << goRowSelect;
		   adsMeasure->CellProperties[2][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[7][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[12][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[17][i]->BrushColor = clRed;
		   adsMeasure->Row = i;
		   adsMeasure->Refresh();
		   adsMeasure->Options >> goRowSelect;
		   //MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		   //return  Errflag;
		   nErr6++;
		   bRet = false;
		}

		if( (fls && frs) && ( 700 < fabs(StrToFloatDef(FL_Y,0) - StrToFloatDef(FR_Y,0) ) ) )
		{
			adsMeasure->Options << goRowSelect;
			adsMeasure->CellProperties[2][i]->BrushColor = clRed;
			adsMeasure->CellProperties[7][i]->BrushColor = clRed;
			adsMeasure->CellProperties[5][i]->BrushColor = clRed;
			adsMeasure->CellProperties[10][i]->BrushColor = clRed;
			adsMeasure->Row = i;
			adsMeasure->Refresh();
			adsMeasure->Options >> goRowSelect;
			nErr7++;
		   	bRet = false;
		}

		if( (rls && rrs) && ( 700 < fabs(StrToFloatDef(RL_Y,0) - StrToFloatDef(RR_Y,0) ) ) )
		{
			adsMeasure->Options << goRowSelect;
			adsMeasure->CellProperties[12][i]->BrushColor = clRed;
			adsMeasure->CellProperties[17][i]->BrushColor = clRed;
			adsMeasure->CellProperties[15][i]->BrushColor = clRed;
			adsMeasure->CellProperties[20][i]->BrushColor = clRed;
			adsMeasure->Row = i;
			adsMeasure->Refresh();
			adsMeasure->Options >> goRowSelect;
			nErr8++;
			bRet = false;
		}

		if( FL_X != "" && FR_X != "" && fabs(StrToFloatDef(FL_X,0) - StrToFloatDef(FR_X,0)) < 170000 )
		{
		   adsMeasure->Options << goRowSelect;
		   adsMeasure->CellProperties[2][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[7][i]->BrushColor = clRed;
		   adsMeasure->Row = i;
		   adsMeasure->Refresh();
		   adsMeasure->Options >> goRowSelect;

		   nErr9++;
		   bRet = false;
		}

		if( RL_X != "" && RR_X != "" && fabs(StrToFloatDef(RL_X,0) - StrToFloatDef(RR_X,0)) < 170000 )
		{
		   //ErrMsg = "Invalid data - RL - RR Site Position Error!";
		   adsMeasure->Options << goRowSelect;
		   adsMeasure->CellProperties[12][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[17][i]->BrushColor = clRed;
		   adsMeasure->Row = i;
		   adsMeasure->Refresh();
		   adsMeasure->Options >> goRowSelect;
		   //MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		   //return  Errflag;
		   nErr10++;
		   bRet = false;
		}

		if( FG_Y != "" && RG_Y != "" && fabs(StrToFloatDef(FG_Y,0) - StrToFloatDef(RG_Y,0)) <= 70000 )
		{
		   //ErrMsg = "Invalid data - FG - RG Site Position Error!";
		   adsMeasure->Options << goRowSelect;
		   adsMeasure->CellProperties[2][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[7][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[12][i]->BrushColor = clRed;
		   adsMeasure->CellProperties[17][i]->BrushColor = clRed;
		   adsMeasure->Row = i;
		   adsMeasure->Refresh();
		   adsMeasure->Options >> goRowSelect;
		   //MessageDlg(ErrMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
		   //return  Errflag;
		   nErr11++;
		   bRet = false;
		}
	}

	adsMeasure->SelectCols(0,1);

	if( 0 < nErrFL ) {
		ErrMsg += "[ERROR][" + IntToStr(nErrFL) + "] Invalid data(FL)\n";	}
	if( 0 < nErrFR ) {
		ErrMsg += "[ERROR][" + IntToStr(nErrFR) + "] Invalid data(FR)\n";	}
	if( 0 < nErrRL ) {
		ErrMsg += "[ERROR][" + IntToStr(nErrRL) + "] Invalid data(RL)\n";	}
	if( 0 < nErrRR ) {
		ErrMsg += "[ERROR][" + IntToStr(nErrRR) + "] Invalid data(RR)\n";	}
	if( 0 < nErr1 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr1) + "] Sub Site Name not found.\n";	}
	if( 0 < nErr2 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr2) + "] (FL-FR) Site Name is Same!\n";	}
	if( 0 < nErr3 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr3) + "] (RL-RR) Site Name is Same!\n";	}
	if( 0 < nErr4 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr4) + "] (HEADER) FR can not cross over FL Position.\n";	}
	if( 0 < nErr5 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr5) + "] (HEADER) RR can not cross over RL Position.\n";	}
	if( 0 < nErr6 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr6) + "] (GANTRY) FG can not cross over RG Position\n";	}
	if( 0 < nErr7 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr7) + "] (GANTRY) (FL-FR) Position Different!\n";	}
	if( 0 < nErr8 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr8) + "] (GANTRY) (RL-RR) Position Different!\n";	}
	if( 0 < nErr9 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr9) + "] (HEADER) (FL-FR) This is the position where an interlock can occur.\n";	}
	if( 0 < nErr10 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr10) + "] (HEADER) (RL-RR) This is the position where an interlock can occur.\n";}
	if( 0 < nErr11 ) {
		ErrMsg += "[ERROR][" + IntToStr(nErr11) + "] (GANTRY) (FG-RG) This is the position where an interlock can occur.\n";}

	//return true;
	return bRet;
}
//---------------------------------------------------------------------------

bool TfrmPPID4HeadV2::CheckFloatType(String data)
{
	try
	{
		if( data == "" )
		{
			return false;
		}
		else
		{
			StrToFloat(Trim(data));
			return true;
		}
	}
	catch(...)
	{
		return false;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnCoorAllClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to load?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	adsGroup->ClearAll();
	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
		adsGroup->ColCount = 7;
		adsGroup->RowCount = 2;

		adsGroup->Cells[0][0] = "";
		adsGroup->Cells[1][0] = "Name";
		adsGroup->Cells[2][0] = "X";
		adsGroup->Cells[3][0] = "Y";
//		adsGroup->Cells[4][0] = "BL";
		adsGroup->Cells[4][0] = "TH";
		adsGroup->Cells[5][0] = "HCTYPE";
		adsGroup->Cells[6][0] = "PNLID";


		adsGroup->ColWidths[0] = 30;
		adsGroup->ColWidths[1] = 40;
		adsGroup->ColWidths[2] = 100;
		adsGroup->ColWidths[3] = 100;
		adsGroup->ColWidths[4] = 60;
		adsGroup->ColWidths[5] = 80;
		adsGroup->ColWidths[6] = 80;
//		adsGroup->ColWidths[7] = 80;
	}
	else
	{
		adsGroup->ColCount = 5;
		adsGroup->RowCount = 2;

		adsGroup->Cells[0][0] = "";
		adsGroup->Cells[1][0] = "Name";
		adsGroup->Cells[2][0] = "X";
		adsGroup->Cells[3][0] = "Y";
		adsGroup->Cells[4][0] = "PNLID";


		adsGroup->ColWidths[0] = 30;
		adsGroup->ColWidths[1] = 40;
		adsGroup->ColWidths[2] = 100;
		adsGroup->ColWidths[3] = 100;
		adsGroup->ColWidths[4] = 80;
    }

	adsGroup->RowCount = adsWizardGlass->RowCount ;

	for (int i = 1; i < adsWizardGlass->RowCount; i++)
	{
		double tmpX =0;
		double tmpY =0;
		double MeaXPoint = StrToFloatDef(adsWizardGlass->Cells[2][i],0);
		double MeaYPoint = StrToFloatDef(adsWizardGlass->Cells[3][i],0);
		String PanelID = adsWizardGlass->Cells[4][i];

		switch( rdoStageAngle->ItemIndex )
		{
			case 0 :
				tmpX = MeaXPoint * -1;
				tmpY = MeaYPoint * -1;
			break;

			case 1 :
				tmpX = MeaYPoint;
				tmpY = MeaXPoint * -1;
			break;

			case 2 :
				tmpX = MeaXPoint;
				tmpY = MeaYPoint;
			break;

			case 3 :
				tmpX = MeaYPoint * -1;
				tmpY = MeaXPoint;
			break;
        }

		switch( rgrpSourceDataType->ItemIndex )
		{
			// um
			case 0 :
				MeaXPoint = tmpX;
                MeaYPoint = tmpY;
			break;

			// mm
			case 1 :
				MeaXPoint = tmpX * 1000;
				MeaYPoint = tmpY * 1000;
			break;

			// cm
			case 2 :
				MeaXPoint = tmpX * 10000;
				MeaYPoint = tmpY * 10000;
			break;
		}


		float convert_offsetx = StrToFloatDef(PosData->Value["ETC"]["CONVERT_OFFSET"]["X"],0);
		float convert_offsety = StrToFloatDef(PosData->Value["ETC"]["CONVERT_OFFSET"]["Y"],0);



		adsGroup->Cells[1][i] = adsWizardGlass->Cells[1][i];
		adsGroup->Cells[2][i] = FloatToStr(MeaXPoint+convert_offsetx);
		adsGroup->Cells[3][i] = FloatToStr(MeaYPoint+convert_offsety);
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			adsGroup->Cells[6][i] = PanelID;
		}
		else
		{
			adsGroup->Cells[4][i] = PanelID;
        }
	}

	adsGroup->AddCheckBoxColumn(0,false,false) ;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnMeaPosSetClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to set?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes)
    {
		return;
	}

	bool fls,frs,rls,rrs;

	int Row =  adsMeasure ->Row;
	
	adsMeasure->GetCheckBoxState(3, Row , fls);
	adsMeasure->GetCheckBoxState(8, Row , frs);
	adsMeasure->GetCheckBoxState(13, Row , rls);
	adsMeasure->GetCheckBoxState(18, Row , rrs);

	if (fls == true)
	{
		float XPos = HWEngine->ReadLP["FRONT_LEFT_HEAD"] -  AutoGlassAlign->FLCenterX  ;
		float YPos = HWEngine->ReadLP["FRONT_GANTRY"]    -  AutoGlassAlign->FLCenterY  ;
		float ZPos = HWEngine->ReadLP["FRONT_LEFT_CAMERA"] ;

		adsMeasure->Cells[4][Row]  = FormatFloat("############0.0", XPos);
		adsMeasure->Cells[5][Row]  = FormatFloat("############0.0", YPos); ;
		adsMeasure->Cells[6][Row]  = FormatFloat("############0.0", ZPos); ;

	}

	if (frs == true)
	{
		float XPos = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] -   AutoGlassAlign->FRCenterX;
		float YPos = HWEngine->ReadLP["FRONT_GANTRY"]     -   AutoGlassAlign->FRCenterY;
		float ZPos = HWEngine->ReadLP["FRONT_RIGHT_CAMERA"] ;

		adsMeasure->Cells[9][Row]  = FormatFloat("############0.0", XPos);
		adsMeasure->Cells[10][Row]  = FormatFloat("############0.0", YPos); ;
		adsMeasure->Cells[11][Row]  = FormatFloat("############0.0", ZPos); ;
	}

	if (rls == true)
	{
		float XPos = HWEngine->ReadLP["REAR_LEFT_HEAD"] -  AutoGlassAlign->RLCenterX;
		float YPos = HWEngine->ReadLP["REAR_GANTRY"]    -  AutoGlassAlign->RLCenterY;
		float ZPos = HWEngine->ReadLP["REAR_LEFT_CAMERA"] ;

		adsMeasure->Cells[14][Row]  = FormatFloat("############0.0", XPos);
		adsMeasure->Cells[15][Row]  = FormatFloat("############0.0", YPos); ;
		adsMeasure->Cells[16][Row]  = FormatFloat("############0.0", ZPos); ;

	}

	if (rrs == true)
	{
		float XPos = HWEngine->ReadLP["REAR_RIGHT_HEAD"] -  AutoGlassAlign->RRCenterX;
		float YPos = HWEngine->ReadLP["REAR_GANTRY"]     -  AutoGlassAlign->RRCenterY;
		float ZPos = HWEngine->ReadLP["REAR_RIGHT_CAMERA"] ;

		adsMeasure->Cells[19][Row]  = FormatFloat("############0.0", XPos);
		adsMeasure->Cells[20][Row]  = FormatFloat("############0.0", YPos); ;
		adsMeasure->Cells[21][Row]  = FormatFloat("############0.0", ZPos); ;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnMeaMoveClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to move?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (Ret != mrYes)
    {
		return;
	}

	bool fls,frs,rls,rrs;

	int Row =  adsMeasure ->Row;
	adsMeasure->GetCheckBoxState(3, Row , fls);
	adsMeasure->GetCheckBoxState(8, Row , frs);
	adsMeasure->GetCheckBoxState(13, Row , rls);
	adsMeasure->GetCheckBoxState(18, Row , rrs);

	Variant flx,fly,frx,fry;
	Variant rlx,rly,rrx,rry;
	Variant fy,ry;

	flx = "AVOID";
	fly = "AVOID";
	frx = "AVOID";
	fry = "AVOID";
	fy  = "AVOID";

	rlx = "AVOID";
	rly = "AVOID";
	rrx = "AVOID";
	rry = "AVOID";
	ry  = "AVOID";


	if (fls == true)
	{
		float tmpx = StrToFloat(adsMeasure->Cells[4][Row]);
		float tmpy = StrToFloat(adsMeasure->Cells[5][Row]);

		flx =   AutoGlassAlign->FLCenterX;
		fly =   AutoGlassAlign->FLCenterY;

		flx =  flx + tmpx;
		fly =  fly + tmpy;
		HWEngine->Move["FRONT_LEFT_CAMERA"]  = StrToFloat(adsMeasure->Cells[6][Row]);
	}

	if (frs == true)
	{
		float tmpx = StrToFloat(adsMeasure->Cells[9][Row]);
		float tmpy = StrToFloat(adsMeasure->Cells[10][Row]);

		frx =   AutoGlassAlign->FRCenterX;
		fry =   AutoGlassAlign->FRCenterY;

		frx =  frx + tmpx;
		fry =  fry + tmpy;
		HWEngine->Move["FRONT_RIGHT_CAMERA"]  = StrToFloat(adsMeasure->Cells[16][Row]);
	}

	if (fls == true )
	{
		fy = fly;
	}
	else
	{
        fy = fry;
	}

	if (rls == true)
	{
		float tmpx = StrToFloat(adsMeasure->Cells[14][Row]);
		float tmpy = StrToFloat(adsMeasure->Cells[15][Row]);

		rlx =   AutoGlassAlign->RLCenterX;
		rly =   AutoGlassAlign->RLCenterY;

		rlx =  rlx + tmpx;
		rly =  rly + tmpy;
		HWEngine->Move["REAR_LEFT_CAMERA"]  = StrToFloat(adsMeasure->Cells[17][Row]);
	}
	
	if (rrs == true)
	{
		float tmpx = StrToFloat(adsMeasure->Cells[19][Row]);
		float tmpy = StrToFloat(adsMeasure->Cells[20][Row]);

		rrx =   AutoGlassAlign->FRCenterX;
		rry =   AutoGlassAlign->FRCenterY;

		rrx =  rrx + tmpx;
		rry =  rry + tmpy;
		HWEngine->Move["REAR_RIGHT_CAMERA"]  = StrToFloat(adsMeasure->Cells[21][Row]);
	}

	if (rls == true )
	{
		ry = rly;
	}
	else
	{
		ry = rry;
	}

		// DoongBin
	String sGlsType = "";
	if		( rdoGlassType->ItemIndex == 0 )	{	sGlsType = "AB";	}
	else if	( rdoGlassType->ItemIndex == 1 )	{	sGlsType = "A";		}  //2022.06.08
	else                                        {	sGlsType = "B";		}  //2022.06.08

	RunData->RunData["GLASS"]["RUN_GLASS"] = sGlsType;

	JobDataList->Variable["MoveLinearAll"]["FL"] = flx;
	JobDataList->Variable["MoveLinearAll"]["FR"] = frx;
	JobDataList->Variable["MoveLinearAll"]["FG"] = fy;
	JobDataList->Variable["MoveLinearAll"]["RL"] = rlx;
	JobDataList->Variable["MoveLinearAll"]["RR"] = rrx;
	JobDataList->Variable["MoveLinearAll"]["RG"] = ry;
	JobDataList->Start("MoveLinearAll");
	JobEndCheck->AddMsg("MoveLinearAll","Move to avoid measure point finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnSubSiteMoveClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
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

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( HWCommon->Simulation == false && HWCommon->VisionPass == false )
	{
	    if( cboxVisionRecipe->ItemIndex == -1 )
		{
	    	MessageDlg("Vision recipe is not selected.", mtError, TMsgDlgButtons() << mbOK, 0);
	    	return;
		}
	}

	JobDataList->Variable["RecipeLoad"]["Name"] = cboxVisionRecipe->Items->Strings[cboxVisionRecipe->ItemIndex]; // Kevin add : Vision Recipe Selection
	JobDataList->Start("RecipeLoad");

	float XGroup ;
	float YGroup ;

	bool find = false;
	for (int i = 1; i < adsGroup->RowCount; i++)
	{
		String Name = adsGroup->Cells[1][i];
		if (Trim(Name) == Trim(edtSubSiteMoveGroup->Text))
		{
			XGroup = StrToFloat(adsGroup->Cells[2][i]) ;
			YGroup = StrToFloat(adsGroup->Cells[3][i]) ;
			find = true;
			break;
		}
	}

	if (find == false) return ;

		// DoongBin
	String sGlsType = "";
	if		( rdoGlassType->ItemIndex == 0 )	{	sGlsType = "AB";	}
	else if	( rdoGlassType->ItemIndex == 1 )	{	sGlsType = "A";		}  //2022.06.08
	else                                        {	sGlsType = "B";		}  //2022.06.08

	RunData->RunData["GLASS"]["RUN_GLASS"] = sGlsType;

	AutoMeasure->SubSiteMoveData.GroupX = XGroup ;
	AutoMeasure->SubSiteMoveData.GroupY = YGroup ;

	AutoMeasure->SubSiteMoveData.SubSiteX = StrToFloat(adsSubSite->Cells[2][adsSubSite->Row]) ;
	AutoMeasure->SubSiteMoveData.SubSiteY = StrToFloat(adsSubSite->Cells[3][adsSubSite->Row]) ;

	AutoMeasure->SubSiteMoveData.Axis 				=   rdoSubSiteMove->ItemIndex;
	AutoMeasure->SubSiteMoveData.Contact 			=	chkSubSiteMoveContact->Checked;
	AutoMeasure->SubSiteMoveData.IlluminatorOff 	=	chkSubSiteMoveIlluminatorOff->Checked;

	JobDataList->Start("SubSiteMove");
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::DataInit()
{
	m_MouseFlag = false;
	
	angle = -1;
	direction = 0;
	push_pull = 0;
	glass_in_out = 0;
	linearmove = 0;

	glass_Panel_Cnt = 4;
	glass_Teg_Cnt = 3;

	hRC = NULL;
	hDC   = NULL;
	hWnd = NULL;

	active 		= true;
	fullscreen  = true;
	glass 		= false;
	recipe 		= false;
	chklinear   = true;

	xrot = 0.0f;
    yrot = 0.0f;
    zrot = 0.0f;

	// Stage Size
	stage_sizeX = 2350000;
	stage_sizeY = 2700000;

	// Glass Size
	glass_sizeX = 2250000;
	glass_sizeY = 2600000;

//	// Stage Size
//	stage_sizeX = 2280000;
//	stage_sizeY = 2580000;
//
//	// Glass Size
//	glass_sizeX = 2180000;
//	glass_sizeY = 2480000;

	move_stageY = 0.0f;
	move_glassY = 0.0f;

	push_posY   = 235000.0f;
	gout_posY   = 1845000.0f;
	gin_posY 	= 205000.0f;

	stage_zpos  = -100.0f;
	glass_zpos  = -100.0f;

	// Scale
	scale_x	    = 43000.0f;
	scale_y 	= 43000.0f;

//	scale_x	    = 32000.0f;
//	scale_y 	= 32000.0f;

	mouse_x = 0;
	mouse_y = 0;

	D_X = 0.0f;
	D_Y = 0.0f;

	glass_Panel_Cnt = 0;
	glass_Teg_Cnt   = 0;

	ViewObj = pnlView;

	if( !CreateGLWindow("", ViewObj->Width, ViewObj->Height, 16, fullscreen))
	{
		return;
	}

	CheckArea = false;
}
//---------------------------------------------------------------------------

//The function that handles the mouse clicks glutMouseFunc( )
void TfrmPPID4HeadV2::mouse(int x, int y )
{
	try
	{
		if( m_MouseFlag == true )
	    {
	    	GLdouble modelview[16], projection[16];
	    	GLint viewport[4];
	    	GLfloat z;
	    	//get the projection matrix
	    	glGetDoublev( GL_PROJECTION_MATRIX, projection );
	    	//get the modelview matrix
	    	glGetDoublev( GL_MODELVIEW_MATRIX, modelview );
	    	//get the viewport
	    	glGetIntegerv( GL_VIEWPORT, viewport );

	    	//Read the window z co-ordinate
	    	//(the z value on that point in unit cube)
	    	glReadPixels( x, viewport[3]-y, 1, 1,
	    		 GL_DEPTH_COMPONENT, GL_FLOAT, &z );

	    	//Unproject the window co-ordinates to
	    	//find the world co-ordinates.
	    	gluUnProject( x, viewport[3]-y, z, modelview,
	    		projection, viewport, &objx, &objy, &objz );
	    }
	}
	catch( ... )
	{

    }
}
//---------------------------------------------------------------------------

int TfrmPPID4HeadV2::LoadGLTextures()
{
	int Status = false;

	AUX_RGBImageRec *TextureImage[1];

	memset(TextureImage, 0, sizeof(void*)*1);

	String sFileName = "STAGE.bmp";
	if( HWEngine->IOExist["H1B1"] ) sFileName = "STAGE_BL.bmp";
	String tmp = ExtractFilePath(Application->ExeName) + "Image\\" + sFileName;

	TextureImage[0] = LoadBMP(tmp.c_str());

	if( TextureImage[0] )
	{
		Status = true;

		glGenTextures(1, &texture[0]);

		glBindTexture(GL_TEXTURE_2D, texture[0]);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexImage2D(GL_TEXTURE_2D, 0, 3, TextureImage[0]->sizeX, TextureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, TextureImage[0]->data);


//		glBindTexture(GL_TEXTURE_2D, texture[0]);
//		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//		glTexImage2D(GL_TEXTURE_2D, 0, 3, TextureImage[0]->sizeX, TextureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, TextureImage[0]->data);
	}

	if( TextureImage[0] )
	{
		if( TextureImage[0]->data )
		{
			free(TextureImage[0]->data);
		}
		free(TextureImage[0]);
	}
	return Status;
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::ReSizeGLScene(GLsizei width, GLsizei height)
{
	if( height == 0 ) height = 1;

	glViewport(0,0,width,height);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	gluPerspective(45.0f, (GLfloat)width/(GLfloat)height,0.01f,100.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}
//---------------------------------------------------------------------------

int TfrmPPID4HeadV2::InitGL(GLvoid)
{
	if( !LoadGLTextures() )
	{
		return false;
	}

	glEnable(GL_TEXTURE_2D);
	glShadeModel(GL_SMOOTH);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

	glEnable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);	

	return true;
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::DrawBL()
{
	int i=0;
	float tR,tG,tB;
	float sizeX, sizeY;

	while( i < MAX_SDPOS )
	{
		tR = s_StageNavi.BL_RGB[i].R;
		tG = s_StageNavi.BL_RGB[i].G;
		tB = s_StageNavi.BL_RGB[i].B;

		sizeX = s_StageNavi.SD_Pos[i].sizex;
		sizeY = s_StageNavi.SD_Pos[i].sizey;

		if( tR != 0 && tG !=0 && tB != 0 )
		{
		    glColor4f(tR, tG, tB, 1.0f);
		    glBegin(GL_QUADS);
		    if( s_StageNavi.SD_Pos[i].Type == "BL" )
			{
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    }
			glEnd();
        }
		++i;
	}
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::DrawTS_GLASS_CIRCLE()
{
	int i =0;
	float tR,tG,tB;
	float sizeX, sizeY;

//		glBegin(GL_LINE_LOOP);
//
//		glColor4f(1.0f,0.0f,0.0f,1.0f);
//		glTranslatef(0.0f,0.0f,0.0f);
//
//		for( int i = 0; i < 360; i++ )
//		{
//			glVertex3f(cos(PI/180 * i) * 45000, sin(PI/180*i)*45000,glass_zpos); // 원그리기
//			glVertex3f(cos(PI/180 * i) * 0, sin(PI/180*i)*0,glass_zpos); // 채우기
//		}
//		glEnd();

	while( i < MAX_SDPOS )
	{
//		tR = s_StageNavi.BL_RGB[i].R_TS;
//		tG = s_StageNavi.BL_RGB[i].G_TS;
//		tB = s_StageNavi.BL_RGB[i].B_TS;

		tR = 1.0f;
		tG = 0.0f;
		tB = 0.0f;

		glColor4f(tR, tG, tB, 1.0f);
		glBegin(GL_QUADS);
		if( s_StageNavi.SD_Pos[i].Type == "BL" && s_StageNavi.SD_Pos[i].GlassShape == "CIRCLE" )
		{
//			for( int j = 0; j < 360; j++ )
//			{
//				glVertex3f(cos(PI/180 * j) * 45000, sin(PI/180*j)*45000,glass_zpos); // 원그리기
//				glVertex3f(cos(PI/180 * j) * 0, sin(PI/180*j)*0,glass_zpos);         // 채우기
//			}
//			glVertex3f(s_StageNavi.SD_Pos[i].posx - s_StageNavi.SD_Pos[i].sizex/2, s_StageNavi.SD_Pos[i].posy - s_StageNavi.SD_Pos[i].sizey/2, glass_zpos);
//			glVertex3f(s_StageNavi.SD_Pos[i].posx + s_StageNavi.SD_Pos[i].sizex/2, s_StageNavi.SD_Pos[i].posy - s_StageNavi.SD_Pos[i].sizey/2, glass_zpos);
//			glVertex3f(s_StageNavi.SD_Pos[i].posx + s_StageNavi.SD_Pos[i].sizex/2, s_StageNavi.SD_Pos[i].posy + s_StageNavi.SD_Pos[i].sizey/2, glass_zpos);
//			glVertex3f(s_StageNavi.SD_Pos[i].posx - s_StageNavi.SD_Pos[i].sizex/2, s_StageNavi.SD_Pos[i].posy + s_StageNavi.SD_Pos[i].sizey/2, glass_zpos);
		}
		glEnd();
		++i;
	}
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::DrawTS_GLASS_RECT()
{
	int i =0;
	float tR,tG,tB;
	float sizeX, sizeY;

	while( i < MAX_SDPOS )
	{
		tR = s_StageNavi.BL_RGB[i].R_TS;
		tG = s_StageNavi.BL_RGB[i].G_TS;
		tB = s_StageNavi.BL_RGB[i].B_TS;

		if( tR != 0 && tG !=0 && tB != 0 )
		{
		    glColor4f(tR, tG, tB, 1.0f);
		    glBegin(GL_QUADS);
		    if( s_StageNavi.SD_Pos[i].Type == "BL" && s_StageNavi.SD_Pos[i].GlassShape == "RECT" )
			{
		    	sizeX = s_StageNavi.SD_Pos[i].sizex;
				sizeY = s_StageNavi.SD_Pos[i].sizey;

		    	if( sizeX == 50000 )
		    	{
		    		sizeX = 84000;
		    	}
		    	else if( sizeX == 100000 )
		    	{
		    		sizeX = 118000;
		    	}
		    	if( sizeY == 100000 )
		    	{
		    		sizeY = 118000;
		    	}
				else if( sizeY == 50000 )
		    	{
		    		sizeY = 84000;
		    	}

		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    }
			glEnd();
		}
		++i;
	}
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::DrawTS_ZONE()
{
	int i =0;
	float tR,tG,tB;
	float sizeX, sizeY;

	while( i < MAX_SDPOS )
	{
		tR = s_StageNavi.BL_RGB[i].R_TS;
		tG = s_StageNavi.BL_RGB[i].G_TS;
		tB = s_StageNavi.BL_RGB[i].B_TS;

		if( tR != 0 && tG !=0 && tB != 0 )
		{
		    glColor4f(tR, tG, tB, 1.0f);
		    glBegin(GL_QUADS);
		    if( s_StageNavi.SD_Pos[i].Type == "TS"  )
			{
		    	sizeX = s_StageNavi.SD_Pos[i].sizex;
		    	sizeY = s_StageNavi.SD_Pos[i].sizey;

		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    }
			glEnd();
		}
		++i;
	}
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::DrawSTAGE()
{
	glBlendFunc(GL_ONE, GL_ZERO);
	glBegin(GL_QUADS);

		glBindTexture(GL_TEXTURE_2D, texture[0]);
		glColor4f(1.0f,1.0f,1.0f,1.0f);

		GLfloat sx = stage_sizeX/2;
		GLfloat sy = stage_sizeY/2;

		glTexCoord2f(0.0f,0.0f);  glVertex3f(-sx, -sy + move_stageY, stage_zpos);
		glTexCoord2f(1.0f,0.0f);  glVertex3f( sx, -sy + move_stageY, stage_zpos);
		glTexCoord2f(1.0f,1.0f);  glVertex3f( sx,  sy + move_stageY, stage_zpos);
		glTexCoord2f(0.0f,1.0f);  glVertex3f(-sx,  sy + move_stageY, stage_zpos);

	glEnd();
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::DrawGLASS()
{
   	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if( AutoStage->CheckGlassType() == Full_Glass )
	{
		GLfloat r = 1.0f;
		GLfloat g = 1.0f;
		GLfloat b = 0.0f;
		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(r,g,b,0.5f);
		glTranslatef(0.0f,0.0f,0.0f);

		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		GLfloat gx = glass_sizeX/2;
		GLfloat gy = glass_sizeY/2;

		glBegin(GL_POLYGON);
			glVertex3f(-gx, -gy+40000, glass_zpos);
			glVertex3f(-gx+40000, -gy, glass_zpos);
			glVertex3f( gx, -gy, glass_zpos);
			glVertex3f( gx,  gy, glass_zpos);
			glVertex3f(-gx,  gy, glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f( -gx,  -gy + 40000, glass_zpos);
			glVertex3f( -gx+40000,  -gy, glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();
	}
	else if( AutoStage->CheckGlassType() == TwoGlass )
	{
		GLfloat r = 1.0f;
		GLfloat g = 1.0f;
		GLfloat b = 0.0f;
		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(r,g,b,0.5f);
		glTranslatef(0.0f,0.0f,0.0f);

		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		GLfloat gx = glass_sizeX/2;
		GLfloat gy = glass_sizeY/2;

		GLfloat gx2 = glass_sizeX/2;
		GLfloat gy2 = glass_sizeY/2;

		glBegin(GL_POLYGON);
			glVertex3f(-gx, 80000, glass_zpos);
			glVertex3f(-gx+40000, 40000, glass_zpos);
			glVertex3f( gx, 40000, glass_zpos);
			glVertex3f( gx,  gy, glass_zpos);
			glVertex3f(-gx,  gy, glass_zpos);
		glEnd();
		glBegin(GL_POLYGON);
			glVertex3f(-gx, -gy+40000, glass_zpos);
			glVertex3f(-gx+40000, -gy, glass_zpos);
			glVertex3f( gx, -gy, glass_zpos);
			glVertex3f( gx,  -40000, glass_zpos);
			glVertex3f(-gx,  -40000, glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f(-gx, 80000, glass_zpos);
			glVertex3f(-gx+40000, 40000, glass_zpos);
			glVertex3f( -gx ,  40000 , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f( -gx,  -gy + 40000, glass_zpos);
			glVertex3f( -gx+40000,  -gy, glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();
	}
	else if( AutoStage->CheckGlassType() == One_HalfGlass )
	{
     	GLfloat r = 1.0f;
		GLfloat g = 1.0f;
		GLfloat b = 0.0f;
		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(r,g,b,0.5f);
		glTranslatef(0.0f,0.0f,0.0f);

		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		GLfloat gx = glass_sizeX/2;
		GLfloat gy = glass_sizeY/2;

		glBegin(GL_POLYGON);
			glVertex3f( -gx, -gy + 40000, glass_zpos);
			glVertex3f( -gx + 40000, -gy, glass_zpos);
			glVertex3f( gx, -gy, glass_zpos);
			glVertex3f( gx,  -40000, glass_zpos);
			glVertex3f( -gx,  -40000, glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f( -gx,  -gy + 40000, glass_zpos);
			glVertex3f( -gx+40000,  -gy, glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();
	}
	else if( AutoStage->CheckGlassType() == Two_HalfGlass )
	{
     	GLfloat r = 1.0f;
		GLfloat g = 1.0f;
		GLfloat b = 0.0f;
		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(r,g,b,0.5f);
		glTranslatef(0.0f,0.0f,0.0f);

		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		GLfloat gx = glass_sizeX/2;
		GLfloat gy = glass_sizeY/2;

		glBegin(GL_POLYGON);
			glVertex3f(-gx, 80000, glass_zpos);
			glVertex3f(-gx+40000, 40000, glass_zpos);
			glVertex3f( gx, 40000, glass_zpos);
			glVertex3f( gx,  gy, glass_zpos);
			glVertex3f(-gx,  gy, glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f(-gx, 80000, glass_zpos);
			glVertex3f(-gx+40000, 40000, glass_zpos);
			glVertex3f( -gx ,  40000 , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();
	}
//	glass = AutoStage->CheckGlassExist();

//	if( glass == true )
//	{
//		GLfloat r = 1.0f;
//		GLfloat g = 1.0f;
//		GLfloat b = 0.0f;
//		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
//
//		glColor4f(r,g,b,0.5f);
//		glTranslatef(0.0f,0.0f,0.0f);
//
//		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
//		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
//		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);
//
//		GLfloat gx = glass_sizeX/2;
//		GLfloat gy = glass_sizeY/2;
//
//		glBegin(GL_POLYGON);
//			glVertex3f(-gx, -gy, glass_zpos);
//			glVertex3f( gx-40000, -gy, glass_zpos);
//			glVertex3f( gx, -gy+40000, glass_zpos);
//			glVertex3f( gx,  gy, glass_zpos);
//			glVertex3f(-gx,  gy, glass_zpos);
//		glEnd();
//	}
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::DrawRECIPE()
{
	int CheckGlass = rdoGlassType->ItemIndex;
	double tmpX, tmpY;

	if( CheckGlass == 0 )
	{
		tmpX = 0;
		tmpY = 0;
	}
	else if( CheckGlass == 1 )
	{
     	if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_0 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_0 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_A_0;//
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_90 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_90 - s_StageNavi.Stage_BaseY;
//			tmpX = s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_A_90;
//			tmpY = 0;
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_180 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_180 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = -(s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseY_A_180);
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_270 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_270 - s_StageNavi.Stage_BaseY;
//			tmpX = -(s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_A_270);
//			tmpY = 0;
		}
	}
	else if( CheckGlass == 2 )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_0 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_0 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = -(s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_B_0);
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_90 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_90 - s_StageNavi.Stage_BaseY;
//			tmpX = -(s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_B_90);
//			tmpY = 0;
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_180 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_180 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = (s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_B_180);
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_270 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_270 - s_StageNavi.Stage_BaseY;
//			tmpX = (s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_B_270);
//			tmpY = 0;
		}
	}
	if( recipe == true )
	{
		glLineWidth(1.0);
		glBlendFunc(GL_ONE, GL_ZERO);
		int i = 0;
		S_TEG_POS* tegpos;

		while( i < s_StageNavi.RecipeTegPos->Count )
		{
			tegpos = (S_TEG_POS*)s_StageNavi.RecipeTegPos->Items[i];

			if( tegpos->Select == true )
			{
				glColor4f(0.0f,1.0f,1.0f,1.0f);
				glBegin(GL_QUADS);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY-20000+ tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY-20000+ tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY+20000+ tmpY, glass_zpos);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY+20000+ tmpY, glass_zpos);
				glEnd();
			}
			else if( tegpos->RunReady == true )
			{
				glColor4f(0.0f,0.5f,0.5f,1.0f);
				glBegin(GL_QUADS);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY-20000+ tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY-20000+ tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY+20000+ tmpY, glass_zpos);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY+20000+ tmpY, glass_zpos);
				glEnd();
			}
			else
			{
				glColor4f(1.0f,0.0f,0.0f,1.0f);
				glBegin(GL_LINE_STRIP);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY-20000+ tmpY , glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY-20000+ tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY+20000+ tmpY, glass_zpos);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY+20000+ tmpY, glass_zpos);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY-20000+ tmpY, glass_zpos);
				glEnd();
			}
			++i;
		}
	}
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::DrawHEAD()
{
	glPushMatrix();

	glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
	glRotatef(0.0f, 0.0f, 0.0f, 1.0f);
	if( chklinear == true )
	{
		glColor4f(1.0f,0.0f,0.0f,1.0f);
		glBlendFunc(GL_ONE, GL_ZERO);

		glLineWidth(5.0);

		for(int i = 0; i < MAX_HEAD; i++)
		{
			glBegin(GL_LINE_STRIP);
			glVertex3f(s_StageNavi.Linear[i].x, s_StageNavi.Linear[i].y-30000, glass_zpos);
			glVertex3f(s_StageNavi.Linear[i].x, s_StageNavi.Linear[i].y+30000, glass_zpos);
			glEnd();

			glBegin(GL_LINE_STRIP);
			glVertex3f(s_StageNavi.Linear[i].x-30000, s_StageNavi.Linear[i].y, glass_zpos);
			glVertex3f(s_StageNavi.Linear[i].x+30000, s_StageNavi.Linear[i].y, glass_zpos);
			glEnd();
		}
	}

	if( s_StageNavi.VISIBLE_BL_CAL_SENSOR )
	{
		glColor4f(1.0f,0.0f,0.0f,1.0f);
		glBlendFunc(GL_ONE, GL_ZERO);
		glTranslatef(0.0f,0.0f,0.0f);

		float PosX = 0;
		float PosY = 0;

		PosX = s_StageNavi.Linear[RL_HEAD].x + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_L"),0);
		PosY = s_StageNavi.Linear[RL_HEAD].y + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_L"),0);

		glLineWidth(3.0);

		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX, PosY-20000, glass_zpos);
		glVertex3f(PosX, PosY+20000, glass_zpos);
		glEnd();

		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX-20000, PosY, glass_zpos);
		glVertex3f(PosX+20000, PosY, glass_zpos);
		glEnd();

		PosX = s_StageNavi.Linear[RR_HEAD].x + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"),0);
		PosY = s_StageNavi.Linear[RR_HEAD].y + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"),0);

		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX, PosY-20000, glass_zpos);
		glVertex3f(PosX, PosY+20000, glass_zpos);
		glEnd();

		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX-20000, PosY, glass_zpos);
		glVertex3f(PosX+20000, PosY, glass_zpos);
		glEnd();
	}

	glPopMatrix();
}
//---------------------------------------------------------------------------

int TfrmPPID4HeadV2::DrawGLScene(GLvoid)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	glScalef(1.0f / scale_x,1.0f / scale_y, 1.0f);

	zrot = SetedStageAngle;

	glTranslatef(0.0f,0.0f,0.0f);

	mouse(mouse_x, mouse_y);

	glPushMatrix();
		glRotatef(xrot, 1.0f, 0.0f, 0.0f);
		glRotatef(yrot, 0.0f, 1.0f, 0.0f);
		glRotatef(zrot, 0.0f, 0.0f, 1.0f);

		DrawSTAGE();
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			DrawTS_ZONE();
			DrawTS_GLASS_CIRCLE();
			DrawTS_GLASS_RECT();
			DrawBL();
		}

		DrawGLASS();
	glPopMatrix();


	glPushMatrix();
		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		DrawRECIPE();
	glPopMatrix();

	DrawHEAD();

	D_X = objx;
	D_Y = objy;

	mouse(mouse_x, mouse_y);

	return 1;
}
//---------------------------------------------------------------------------

GLvoid TfrmPPID4HeadV2::KillGLWindow(GLvoid)
{
	if( fullscreen )
	{
		ChangeDisplaySettings(NULL,0);
		ShowCursor(true);
	}

	if(hRC)
	{
		if( !wglMakeCurrent(NULL, NULL))
		{
			MessageBox(NULL,L"Release of DC and RC failed.",L"SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		}

		if( !wglDeleteContext(hRC) )
		{
			MessageBox(NULL, L"Release rendering context failed.",L"SHUTDOWN ERROR",MB_OK | MB_ICONINFORMATION);
		}
		hRC = NULL;
	}

	if( hDC && !ReleaseDC(hWnd,hDC) )
	{
		MessageBox(NULL, L"Release device context failed.",L"SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		hDC = NULL;
	}

	if( hWnd && !DestroyWindow(hWnd) )
	{
		MessageBox(NULL, L"Could not release hWnd",L"SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION );
		hWnd = NULL;
	}
	/*
	if( !UnregisterClass("OpenGL", hInstance) )
	{
		MessageBox(NULL, "Could not unregister class.","SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		hInstance = NULL;
	}
	*/
}
//---------------------------------------------------------------------------

bool TfrmPPID4HeadV2::CreateGLWindow(char* title, int width, int height, int bits, bool fullscreenflag)
{
	GLuint PixelFormat;

	fullscreen = fullscreenflag;

	//hInstance = GetModuleHandle(NULL);

	static PIXELFORMATDESCRIPTOR pfd =
	{
		sizeof(PIXELFORMATDESCRIPTOR),
		1,
		PFD_DRAW_TO_WINDOW |
		PFD_SUPPORT_OPENGL |
		PFD_DOUBLEBUFFER,
		PFD_TYPE_RGBA,
		bits,
		0,0,0,0,0,0,
		0,
		0,
		0,
		0,0,0,0,
		16,
		0,
		0,
		PFD_MAIN_PLANE,
		0,
		0,0,0
	};

	hDC = GetDC(ViewObj->Handle) ;
	if( !hDC)
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't create a GL device context",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	PixelFormat = ChoosePixelFormat(hDC, &pfd);
	if( !PixelFormat )
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't find a suitable pixelformat.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	if( !SetPixelFormat(hDC, PixelFormat,&pfd))
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't set the pixelformat.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	hRC = wglCreateContext(hDC);
	if( !hRC)
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't create a GL rendering context.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	if( !wglMakeCurrent(hDC, hRC))
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't activate the GL rendering context.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	//SetForegroundWindow(hWnd);
	//::SetFocus(hWnd);
	ReSizeGLScene(width, height);

	if( !InitGL() )
	{
		KillGLWindow();
		MessageBox(NULL, L"Initialization failed.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	return true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::tmrViewTimer(TObject *Sender)
{
	MSG msg;

	if(PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
	{
		if(msg.message == WM_QUIT )
		{
			return;
		}
		else
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	wglMakeCurrent(hDC, hRC);
	DrawGLScene();
	SwapBuffers(hDC);
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::InitRecipeTegPos()
{
	while(  s_StageNavi.RecipeTegPos->Count )
	{
		delete (S_TEG_POS*) s_StageNavi.RecipeTegPos->Items[0];
		s_StageNavi.RecipeTegPos->Delete(0);
	}

	 s_StageNavi.RecipeTegPos->Clear();
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnThCheckClick(TObject *Sender)
{
	int i = 0;

	S_TEG_POS* tmp;

	float nxs, nxe, nys,nye, sizex, sizey;

	while( i < s_StageNavi.RecipeTegPos->Count )
	{
		tmp = (S_TEG_POS*)s_StageNavi.RecipeTegPos->Items[i];
		tmp->HCUse = "N";
		adsGroup->Cells[4][i+1] = "";
		adsGroup->Cells[5][i+1] = "";
		int j = 0;

		while( j < MAX_SDPOS )
		{
			sizex = s_StageNavi.SD_Pos[j].sizex;
			sizey = s_StageNavi.SD_Pos[j].sizey;

//			if( s_StageNavi.SD_Pos[j].Type == "BL" && s_StageNavi.SD_Pos[j].GlassShape == "RECT" )
//			{
//				if( sizex == 50000 )
//				{
//					sizex = 84000;
//				}
//				if( sizey == 100000 )
//				{
//					sizey == 118000;
//				}
//			}

			float iangle = rdoStageAngle->ItemIndex * -90;

			rot(&nxs,&nys, s_StageNavi.SD_Pos[j].posx - sizex/2, s_StageNavi.SD_Pos[j].posy - sizey/2,0,0, iangle * PI / 180);
			rot(&nxe,&nye, s_StageNavi.SD_Pos[j].posx + sizex/2, s_StageNavi.SD_Pos[j].posy + sizey/2,0,0, iangle * PI / 180);

			if( nxs > nxe ) swap(nxs, nxe);
			if( nys > nye ) swap(nys, nye);

			// check B/L Glass area( Priority High )
			if( s_StageNavi.SD_Pos[j].Type == "BL" )
			{
//				if( s_StageNavi.SD_Pos[j].GlassShape == "RECT" )
//				{
					if( tmp->PosX > nxs && tmp->PosX < nxe &&
						tmp->PosY > nys && tmp->PosY < nye )
					{
						tmp->HCUse = "Y";
						tmp->HCType = "GLASS";
//						adsGroup->Cells[5][i+1] = tmp->HCUse;
//						adsGroup->Cells[6][i+1] = tmp->HCType;
						adsGroup->Cells[4][i+1] = tmp->HCUse;
						adsGroup->Cells[5][i+1] = tmp->HCType;
						break;
					}
//				}
//				else if( s_StageNavi.SD_Pos[j].GlassShape == "CIRCLE" )
//				{
//
//				}
			}

			// then check Stage area first( Priority Low )
			if( s_StageNavi.SD_Pos[j].Type == "TS" )
			{
				if( tmp->PosX > nxs && tmp->PosX < nxe &&
					tmp->PosY > nys && tmp->PosY < nye )
				{
					tmp->HCUse = "Y";
//					tmp->HCType = "STAGE";
					tmp->HCType = "GLASS";
					adsGroup->Cells[4][i+1] = tmp->HCUse;
					adsGroup->Cells[5][i+1] = tmp->HCType;
					break;
				}
			}
			++j;
		}
		++i;
	}
}
//---------------------------------------------------------------------------

void _fastcall TfrmPPID4HeadV2::SetGlassCheck(GLfloat &DX,GLfloat &DY)
{
	if( rdoGlassType->ItemIndex == 0 )
	{
		DX = D_X;
		DY = D_Y;
	}
	else if( rdoGlassType->ItemIndex == 1 )
	{
		if( rdoStageAngle->ItemIndex == 0 )
		{
			DX = D_X;
			DY = D_Y + ( s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_A_0 );
		}
		else if( rdoStageAngle->ItemIndex == 1 )
		{
			DX = D_X + ( s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_A_90 );
			DY = D_Y;
		}
		else if( rdoStageAngle->ItemIndex == 2 )
		{
			DX = D_X;
			DY = D_Y + ( s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_A_180 );
		}
		else if( rdoStageAngle->ItemIndex == 3 )
		{
			DX = D_X + ( s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_A_270 );
			DY = D_Y;
		}
		else
		{
         	DX = D_X;
			DY = D_Y + ( s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_A_0 );
		}
	}
	else if( rdoGlassType->ItemIndex == 2 )
	{
		if( rdoStageAngle->ItemIndex == 0 )
		{
			DX = D_X;
			DY = D_Y + ( s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_B_0 );
		}
		else if( rdoStageAngle->ItemIndex == 1 )
		{
			DX = D_X + ( s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_B_90 );
			DY = D_Y;
		}
		else if( rdoStageAngle->ItemIndex == 2 )
		{
			DX = D_X;
			DY = D_Y + ( s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_B_180 );
		}
		else if( rdoStageAngle->ItemIndex == 3 )
		{
			DX = D_X + ( s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_B_270 );
			DY = D_Y;
		}
		else
		{
			DX = D_X;
			DY = D_Y + ( s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_B_0 );
        }
    }
}

void __fastcall TfrmPPID4HeadV2::pnlViewClick(TObject *Sender)
{
	float nx, ny;

	bool ret;

	int i = 0;
	S_TEG_POS* tegpos;

	GLfloat tmp_D_X;
	GLfloat tmp_D_Y;

	while( i < s_StageNavi.RecipeTegPos->Count )
	{
		tegpos = (S_TEG_POS*)s_StageNavi.RecipeTegPos->Items[i];

		SetGlassCheck(tmp_D_X,tmp_D_Y);

		if(  tmp_D_X > tegpos->PosX - 20000 && tmp_D_X < tegpos->PosX + 20000 &&
			 tmp_D_Y > tegpos->PosY - 20000 && tmp_D_Y < tegpos->PosY + 20000 )
		{
			int j = 1;

			while( j < adsGroup->RowCount )
			{
				if( tegpos->TegName == adsGroup->Cells[1][j] )
				{
					tegpos->Select = !tegpos->Select;
                    adsGroup->ClearSelectedCells();
					adsGroup->SelectRows(j,1);
					adsGroup->GotoCell(1,j);
					pnlTegName->Caption = tegpos->TegName;
					edtSubSiteMoveGroup->Text = tegpos->TegName;

					if( chkInType1->Checked  == true && chkMeasureHide->Checked == true )
					{
						if( 0 != adsMeasure->Row )
						{
                        	if( adsMeasure->RealCol == 2 ||
								adsMeasure->RealCol == 7 ||
								adsMeasure->RealCol == 12 ||
								adsMeasure->RealCol == 17
								//adsMeasure->RealCol == 17 ||
								//adsMeasure->RealCol == 22 ||
								//adsMeasure->RealCol == 27
								)
							{
								adsMeasure->Cells[adsMeasure->RealCol][adsMeasure->RealRow] = tegpos->TegName;
								adsMeasure->Refresh();
							}
                        }
					}

					break;
				}
				++j;
			}

			break;
		}
		++i;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::pnlViewMouseMove(TObject *Sender,
	  TShiftState Shift, int X, int Y)
{
	mouse_x = X;
	mouse_y = Y;
	
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::pnlViewMouseLeave(TObject *Sender)
{
	m_MouseFlag = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::pnlViewMouseEnter(TObject *Sender)
{
	m_MouseFlag = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnWizardGroupAppendClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to append?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	float XFirst, YFirst;
	float XPitch, YPitch;
	int XCount, YCount;

	try
    {
		XFirst = StrToFloat(edtGroupNowX->Text);
        YFirst = StrToFloat(edtGroupNowY->Text);
		XPitch = StrToFloat(edtXGroupPitch->Text);
        YPitch = StrToFloat(edtYGroupPitch->Text);
		XCount = StrToFloat(edtXGroupCount->Text);
		YCount = StrToFloat(edtYGroupCount->Text);
	}
	catch(...)
    {
		MessageDlg("Invalid position data.", mtInformation, TMsgDlgButtons() << mbYes << mbNo, 0);
		return;
    }

	float YPos;

	int Index = 0;

	for (int y = 0; y < YCount; y++)
	{
		for (int x = 0; x < XCount; x++)
		{
			String Data1 = IntToStr(Index++);
			String Data2 = FloatToStr(XFirst - AutoGlassAlign->FLCenterX + (x * XPitch ));
			String Data3 = FloatToStr(YFirst - AutoGlassAlign->FLCenterY + (y * YPitch ));
			if( x == 0 && y == 0 )
			{
				if( adsGroup->Cells[2][Index] == "" && adsGroup->Cells[3][Index] == "" )
				{
					adsGroup->Cells[1][Index] = Data1;
					adsGroup->Cells[2][Index] = Data2;
					adsGroup->Cells[3][Index] = Data3;
                }
			}
			else AddGrid(adsGroup, 4, " ", Data1.c_str(), Data2.c_str(), Data3.c_str());
		}
	}

	for (int i = 0; i < adsGroup->RowCount; i++)
	{
		if( i >= 1 ) adsGroup->Cells[1][i] = IntToStr(i);
		if(adsGroup->HasCheckBox(0, i) == false)
		adsGroup->AddCheckBox( 0, i, false, false);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsGroupSelectCell(TObject *Sender, int ACol,
      int ARow, bool &CanSelect)
{
	float nx, ny;

	bool ret;

	int i = 0;
	S_TEG_POS* tegpos;

	while( i < s_StageNavi.RecipeTegPos->Count )
	{
		tegpos = (S_TEG_POS*)s_StageNavi.RecipeTegPos->Items[i];

		tegpos->Select = false;

		if( tegpos->TegName == adsGroup->Cells[1][ARow] )
		{
			tegpos->Select = true;
		}
		++i;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnGroupAddClick(TObject *Sender)
{
	// Kevin Modify : PPID Grid Error
	if( adsGroup->RowCount == 2 )
	{
		if( adsGroup->Cells[1][1] == "" )
		{
			adsGroup->ClearRows(adsGroup->Row,1);

			if (adsGroup->HasCheckBox(0, adsGroup->Row) == false)
				adsGroup->AddCheckBox(0, adsGroup->Row, false, false);

			adsGroup->Cells[1][1] = IntToStr(1);
			return;
		}
	}

	adsGroup->RowCount++;

	int ItemIndex = adsGroup->RowCount - 1;

	adsGroup->Cells[1][ItemIndex] = IntToStr(ItemIndex);
	adsGroup->Cells[2][ItemIndex] = "";
	adsGroup->Cells[3][ItemIndex] = "";
	adsGroup->Cells[4][ItemIndex] = "";
	adsGroup->Row = ItemIndex;

	if (adsGroup->HasCheckBox(0, adsGroup->Row) == false)
	{
		adsGroup->AddCheckBox(0, adsGroup->Row, false, false);
	}	
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnGroupDelClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to delete?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes)
	{
		return;
	}

	int Row = adsGroup->Row;

	if( Row == 1 && adsGroup->RowCount <= 2 )
	{
		adsGroup->ClearRows(Row,1);

		if (adsGroup->HasCheckBox(0, adsGroup->Row) == false)
			adsGroup->AddCheckBox(0, adsGroup->Row, false, false);

		adsGroup->Cells[1][1] = IntToStr(1);

		return;
	}

	bool bStatus = false;
	for(int nIdx=1; nIdx < adsGroup->RowCount; nIdx++)
	{
		adsGroup->GetCheckBoxState(0, nIdx, bStatus);
		if( bStatus )
		{
			adsGroup->SelectRows(nIdx, 1);
			adsGroup->RemoveSelectedRows();
			nIdx--;
		}
	}
	//adsGroup->RemoveSelectedRows();

	for (int i = 1 ; i < adsGroup->RowCount; i++)
	{
		if (adsGroup->HasCheckBox(0, adsGroup->Row) == false)
			adsGroup->AddCheckBox(0, adsGroup->Row, false, false);

		adsGroup->Cells[1][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------


void __fastcall TfrmPPID4HeadV2::chkAreaClick(TObject *Sender)
{
	CheckArea = chkArea->Checked;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::rdoStageAngleClick(TObject *Sender)
{
	float posx, posy;
	float nx, ny;

	// Kevin Add 2016.01.06 : Auto Angle Offset
	//________________________________________
	String SetAngle = "";
	String SelectedAngle = "";
	String RemoveOffsetName = "";
	String ApplyOffsetName = "";
	//________________________________________

	if( SetAngleIndex == rdoStageAngle->ItemIndex ) return;

	int BufferAngle = SetedStageAngle;

	SetedStageAngle = rdoStageAngle->ItemIndex * -90;
	BufferAngle = ( fabs(SetedStageAngle) - fabs(BufferAngle) ) * -1;

	// Kevin Add 2016.01.06 : Auto Angle Offset
	//________________________________________
	switch( SetAngleIndex )
	{
		case 0 : SetAngle = "0"; break;
		case 1 : SetAngle = "90"; break;
		case 2 : SetAngle = "180"; break;
		case 3 : SetAngle = "-90"; break;
	}

	switch( rdoStageAngle->ItemIndex )
	{
		case 0 : SelectedAngle = "0"; break;
		case 1 : SelectedAngle = "90"; break;
		case 2 : SelectedAngle = "180"; break;
		case 3 : SelectedAngle = "-90"; break;
	}
	//________________________________________

	InitRecipeTegPos();

	S_TEG_POS* tegpos;

	for( int i = 1; i < adsGroup->RowCount; i++ )
	{
		S_TEG_POS* tmp = new S_TEG_POS;

		posx = StrToFloatDef(adsGroup->Cells[2][i],0);
		posy = StrToFloatDef(adsGroup->Cells[3][i],0);

		// Kevin Add 2016.01.06 : Auto Angle Offset
		//________________________________________
//		EtcData->SetDefaultPath = "DATASECTION|NAVI";
//
//		if( SetAngleIndex == 0 )
//		{
//			ApplyOffsetName = "Angle " + SelectedAngle + " Offset";
//			rot(&nx, &ny, posx, posy, 0, 0, BufferAngle * PI / 180 );
//			nx = nx + StrToFloat(EtcData->Value[ApplyOffsetName]["X"]);
//			ny = ny + StrToFloat(EtcData->Value[ApplyOffsetName]["Y"]);
//		}
//		else
//		{
//			RemoveOffsetName = "Angle " + SetAngle + " Offset";
//			posx = posx - StrToFloat(EtcData->Value[RemoveOffsetName]["X"]);
//			posy = posy - StrToFloat(EtcData->Value[RemoveOffsetName]["Y"]);
//
//			rot(&nx, &ny, posx, posy, 0, 0, BufferAngle * PI / 180 );
//
//			ApplyOffsetName = "Angle " + SelectedAngle + " Offset";
//			if( SelectedAngle != 0 )
//			{
//				nx = nx + StrToFloat(EtcData->Value[ApplyOffsetName]["X"]);
//				ny = ny + StrToFloat(EtcData->Value[ApplyOffsetName]["Y"]);
//            }
//		}
		//________________________________________
		rot(&nx, &ny, posx, posy, 0, 0, BufferAngle * PI / 180 );


		adsGroup->Cells[2][i] = FormatFloat("0",nx);
		adsGroup->Cells[3][i] = FormatFloat("0",ny);

		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			String data1 = adsGroup->Cells[1][i];
			String data2 = adsGroup->Cells[2][i];
			String data3 = adsGroup->Cells[3][i];
			String data6 = adsGroup->Cells[4][i];
			String data7 = adsGroup->Cells[5][i];
			String data8 = adsGroup->Cells[6][i];
			String data9 = adsGroup->Cells[7][i];

			tmp->TegName = data1;
			tmp->PosX    = StrToFloatDef(data2,0);
			tmp->PosY 	 = StrToFloatDef(data3,0);
			tmp->BLIO	 = data6;
			tmp->HCUse	 = data7;
			tmp->HCType	 = data8;
			tmp->PNLID   = data9;
		}
		else
		{
			String data1 = adsGroup->Cells[1][i];
			String data2 = adsGroup->Cells[2][i];
			String data3 = adsGroup->Cells[3][i];
			String data6 = adsGroup->Cells[4][i];

			tmp->TegName = data1;
			tmp->PosX    = StrToFloatDef(data2,0);
			tmp->PosY 	 = StrToFloatDef(data3,0);
			tmp->PNLID   = data6;
        }

		// Kevin Error fix 2014.03.25 : PPID Draw error( Select area and RunReady area initialize )
		tmp->Select   = false;
		s_StageNavi.RecipeTegPos->Add((void*)tmp);
	}

	SetAngleIndex         = rdoStageAngle->ItemIndex;
}
//---------------------------------------------------------------------------


void __fastcall TfrmPPID4HeadV2::sbtnAddSubsiteClick(TObject *Sender)
{
	if( adsSubSite->RowCount == 2 )
	{
		if( adsSubSite->Cells[1][1] == "" )
		{
			adsSubSite->ClearRows(adsGroup->Row,1);

			if (adsSubSite->HasCheckBox(0, adsSubSite->Row) == false) {
				adsSubSite->AddCheckBox(0, adsSubSite->Row, false, false);	}
			if (adsSubSite->HasCheckBox(5, adsSubSite->Row) == false) {
				adsSubSite->AddCheckBox(5, adsSubSite->Row, false, false);	}
			//jeonjaehoon 20200229 : BL/TS Used option
			if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
			{
				if (adsSubSite->HasCheckBox(6, adsSubSite->Row) == false) {
					adsSubSite->AddCheckBox(6, adsSubSite->Row, false, false);	}
				if (adsSubSite->HasCheckBox(7, adsSubSite->Row) == false) {
					adsSubSite->AddCheckBox(7, adsSubSite->Row, false, false);	}
				if (adsSubSite->HasCheckBox(8, adsSubSite->Row) == false) {
					adsSubSite->AddCheckBox(8, adsSubSite->Row, false, false);	}
			}

			adsSubSite->Cells[1][1] = IntToStr(1);
			adsSubSite->Cells[2][1] = "";
			adsSubSite->Cells[3][1] = "";
			adsSubSite->Cells[4][1] = "";
			adsSubSite->Cells[5][1] = "";
			return;
		}
	}

	adsSubSite->RowCount++;

	int ItemIndex = adsSubSite->RowCount - 1;

	adsSubSite->Cells[1][ItemIndex] = IntToStr(ItemIndex);
	adsSubSite->Cells[2][ItemIndex] = "";
	adsSubSite->Cells[3][ItemIndex] = "";
	adsSubSite->Cells[4][ItemIndex] = "";
	adsSubSite->Cells[5][ItemIndex] = "";
	adsSubSite->Row = ItemIndex;

//	adsSubSite->ClearRows(adsSubSite->Row,1);

	if (adsSubSite->HasCheckBox(0, adsSubSite->Row) == false) {
		adsSubSite->AddCheckBox(0, adsSubSite->Row, false, false);	}
	if (adsSubSite->HasCheckBox(5, adsSubSite->Row) == false) {
		adsSubSite->AddCheckBox(5, adsSubSite->Row, false, false);	}
	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
		if (adsSubSite->HasCheckBox(6, adsSubSite->Row) == false) {
			adsSubSite->AddCheckBox(6, adsSubSite->Row, false, false);	}
		if (adsSubSite->HasCheckBox(7, adsSubSite->Row) == false) {
			adsSubSite->AddCheckBox(7, adsSubSite->Row, false, false);	}
		if (adsSubSite->HasCheckBox(8, adsSubSite->Row) == false) {
			adsSubSite->AddCheckBox(8, adsSubSite->Row, false, false);	}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnDeleteSubsiteClick(TObject *Sender)
{
	int ret = MessageDlg("Are you sure to delete?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);

	if( ret != mrYes ) return;

	bool bStatus = false;
	for(int nIdx=1; nIdx < adsSubSite->RowCount; nIdx++)
	{
		adsSubSite->GetCheckBoxState(0, nIdx, bStatus);
		if( bStatus )
		{
			adsSubSite->SelectRows(nIdx, 1);
			if( adsSubSite->RowCount > 2 )
			{
				adsSubSite->RemoveSelectedRows();
				nIdx--;
			}
			else
			{
				adsSubSite->Cells[1][nIdx] = IntToStr(nIdx);
				adsSubSite->Cells[2][nIdx] = "";
				adsSubSite->Cells[3][nIdx] = "";
				adsSubSite->Cells[4][nIdx] = "";
				adsSubSite->Cells[5][nIdx] = "";
				adsSubSite->Row = nIdx;
				adsSubSite->SelectCols(0,1);
			}
		}
	}

	int nRow = adsSubSite->Row;
	if(nRow == 1 && adsSubSite->RowCount <= 1 )
	{
		adsSubSite->ClearRows(nRow,1);

		if (adsSubSite->HasCheckBox(0, adsSubSite->Row) == false) {
			adsSubSite->AddCheckBox(0, adsSubSite->Row, false, false);	}
		if (adsSubSite->HasCheckBox(5, adsSubSite->Row) == false) {
			adsSubSite->AddCheckBox(5, adsSubSite->Row, false, false);	}
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			if (adsSubSite->HasCheckBox(6, adsSubSite->Row) == false) {
				adsSubSite->AddCheckBox(6, adsSubSite->Row, false, false);	}
			if (adsSubSite->HasCheckBox(7, adsSubSite->Row) == false) {
				adsSubSite->AddCheckBox(7, adsSubSite->Row, false, false);	}
			if (adsSubSite->HasCheckBox(8, adsSubSite->Row) == false) {
				adsSubSite->AddCheckBox(8, adsSubSite->Row, false, false);	}
		}

		adsSubSite->Cells[1][1] = IntToStr(1);

		return;
	}

	for (int i = 1 ; i < adsSubSite->RowCount; i++)
	{
		if (adsSubSite->HasCheckBox(0, adsSubSite->Row) == false)
		{
			adsSubSite->AddCheckBox(0, adsSubSite->Row, false, false);
		}			
		adsSubSite->Cells[1][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnSubsiteInsertClick(TObject *Sender)
{
	int Row = adsSubSite->Row;
	adsSubSite->InsertRows(Row,1);

	for (int i = 1; i < adsSubSite->RowCount; i++)
	{
		if (adsSubSite->HasCheckBox(0, adsSubSite->Row) == false)
			adsSubSite->AddCheckBox(0, adsSubSite->Row, false, false);
    	if (adsSubSite->HasCheckBox(5, adsSubSite->Row) == false)
			adsSubSite->AddCheckBox(5, adsSubSite->Row, false, false);
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			if (adsSubSite->HasCheckBox(6, adsSubSite->Row) == false)
				adsSubSite->AddCheckBox(6, adsSubSite->Row, false, false);
			if (adsSubSite->HasCheckBox(7, adsSubSite->Row) == false)
				adsSubSite->AddCheckBox(7, adsSubSite->Row, false, false);
			if (adsSubSite->HasCheckBox(8, adsSubSite->Row) == false)
				adsSubSite->AddCheckBox(8, adsSubSite->Row, false, false);
		}

		adsSubSite->Cells[1][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnGroupInsertClick(TObject *Sender)
{
	int Row = adsGroup->Row;
	if( Row < 1 ) Row = 1;
	adsGroup->InsertRows(Row,1);

	for (int i = 1; i < adsGroup->RowCount; i++)
	{
		if (adsGroup->HasCheckBox(0, adsGroup->Row) == false)
			adsGroup->AddCheckBox(0, adsGroup->Row, false, false);

		adsGroup->Cells[1][i] = IntToStr(i);
	}

	// Kevin Modify : PPID Grid Error
	//------------------------------------------------------
	if( chkCopyInsert->Checked == true )
	{
		adsGroup->Cells[2][Row] = adsGroup->Cells[2][Row+1];
		adsGroup->Cells[3][Row] = adsGroup->Cells[3][Row+1];
		adsGroup->Cells[4][Row] = adsGroup->Cells[4][Row+1];
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			adsGroup->Cells[5][Row] = adsGroup->Cells[5][Row+1];
			adsGroup->Cells[6][Row] = adsGroup->Cells[6][Row+1];
			adsGroup->Cells[7][Row] = adsGroup->Cells[7][Row+1];
        }
	}
	//------------------------------------------------------
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnMeasureAddClick(TObject *Sender)
{
	if( adsMeasure->RowCount == 2 )
	{
		if( adsMeasure->Cells[1][1] == "" )
		{
			adsMeasure->ClearRows(adsMeasure->Row,1);

			if (adsMeasure->HasCheckBox(0, adsMeasure->Row) == false) {
				adsMeasure->AddCheckBox( 0, adsMeasure->Row, false, false);	}
			if (adsMeasure->HasCheckBox(3, adsMeasure->Row) == false) {
				adsMeasure->AddCheckBox( 3, adsMeasure->Row, false, false);	}
			if (adsMeasure->HasCheckBox(8, adsMeasure->Row) == false) {
				adsMeasure->AddCheckBox( 8, adsMeasure->Row, false, false);	}
			if (adsMeasure->HasCheckBox(13, adsMeasure->Row) == false) {
				adsMeasure->AddCheckBox( 13, adsMeasure->Row, false, false);}
			if (adsMeasure->HasCheckBox(18, adsMeasure->Row) == false) {
				adsMeasure->AddCheckBox( 18, adsMeasure->Row, false, false);}

			for(int nIdx=0; nIdx <= 25; nIdx++)
			{
				if( nIdx == 1 ) 
				{
					adsMeasure->Cells[1][1] = IntToStr(1);	
				}
				else 
				{
                    adsMeasure->Cells[nIdx][1] = "";
                }
			}
			return;
		}
	}

	adsMeasure->RowCount++;

	int ItemIndex = adsMeasure->RowCount - 1;

	adsMeasure->Cells[1][ItemIndex] = IntToStr(ItemIndex);
	adsMeasure->Row = ItemIndex;

	adsMeasure->ClearRows(adsMeasure->Row,1);

	if (adsMeasure->HasCheckBox(3, adsMeasure->Row) == false) {
		adsMeasure->AddCheckBox( 3, adsMeasure->Row, false, false);	}
	if (adsMeasure->HasCheckBox(8, adsMeasure->Row) == false) {
		adsMeasure->AddCheckBox( 8, adsMeasure->Row, false, false);	}
	if (adsMeasure->HasCheckBox(13, adsMeasure->Row) == false) {
		adsMeasure->AddCheckBox( 13, adsMeasure->Row, false, false);}
	if (adsMeasure->HasCheckBox(18, adsMeasure->Row) == false) {
		adsMeasure->AddCheckBox( 18, adsMeasure->Row, false, false);}
	if (adsMeasure->HasCheckBox(0, adsMeasure->Row) == false) {
		adsMeasure->AddCheckBox( 0, adsMeasure->Row, false, false);	}

	for(int nIdx=1; nIdx <= adsMeasure->RowCount; nIdx++)
	{
		adsMeasure->Cells[1][adsMeasure->Row] = IntToStr(adsMeasure->Row);
//		if( nIdx == 1 ) {
//			adsMeasure->Cells[1][adsMeasure->Row] = IntToStr(adsMeasure->Row);
//		}
//		else {
//			adsMeasure->Cells[1][adsMeasure->Row] = "";
//		}
	}

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnMeasureInsertClick(TObject *Sender)
{
	int Row = adsMeasure->Row;
	if( Row == 0 ) Row = 1;
	adsMeasure->InsertRows(Row,1);

	if (adsMeasure->HasCheckBox( 3, Row) == false) {
		adsMeasure->AddCheckBox( 3, Row, false, false);	}
	if (adsMeasure->HasCheckBox( 8, Row) == false) {
		adsMeasure->AddCheckBox( 8, Row, false, false);	}
	if (adsMeasure->HasCheckBox(13, Row) == false) {
		adsMeasure->AddCheckBox(13, Row, false, false);}
	if (adsMeasure->HasCheckBox(18, Row) == false) {
		adsMeasure->AddCheckBox(18, Row, false, false);}
	if (adsMeasure->HasCheckBox( 0, Row) == false) {
		adsMeasure->AddCheckBox( 0, Row, false, false);	}

	adsMeasure->Cells[1][Row] = IntToStr(Row);

	for (int i = 1; i < adsMeasure->RowCount; i++)
	{
		if (adsMeasure->HasCheckBox(3, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 3, adsMeasure->Row, false, false);	}
		if (adsMeasure->HasCheckBox(8, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 8, adsMeasure->Row, false, false);	}
		if (adsMeasure->HasCheckBox(13, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 13, adsMeasure->Row, false, false);}
		if (adsMeasure->HasCheckBox(18, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 18, adsMeasure->Row, false, false);}
		if (adsMeasure->HasCheckBox(0, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 0, adsMeasure->Row, false, false);	}

		adsMeasure->Cells[1][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnMeasureDeleteClick(TObject *Sender)
{
	int ret = MessageDlg("Are you sure to delete?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);

	if( ret != mrYes ) return;

	bool bStatus = false;
	for(int nIdx=1; nIdx < adsMeasure->RowCount; nIdx++)
	{
		adsMeasure->GetCheckBoxState(0, nIdx, bStatus);
		if( bStatus )
		{
			adsMeasure->SelectRows(nIdx, 1);
			adsMeasure->RemoveSelectedRows();
			nIdx--;
		}
	}

	int Row = adsMeasure->Row;
	bool bAdd = false;
	if( Row == 0 )
	{
		adsMeasure->RowCount++;
		int ItemIndex = adsMeasure->RowCount - 1;
		adsMeasure->Cells[1][ItemIndex] = IntToStr(ItemIndex);
		adsMeasure->Row = ItemIndex;
		adsMeasure->ClearRows(adsMeasure->Row,1);
		Row = adsMeasure->Row;
		bAdd = true;
	}

	if( bAdd && Row == 1 && adsMeasure->RowCount <= 2 )
	{
		adsMeasure->ClearRows(Row,1);

		if (adsMeasure->HasCheckBox(3, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 3, adsMeasure->Row, false, false);	}
		if (adsMeasure->HasCheckBox(8, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 8, adsMeasure->Row, false, false);	}
		if (adsMeasure->HasCheckBox(13, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 13, adsMeasure->Row, false, false);}
		if (adsMeasure->HasCheckBox(18, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 18, adsMeasure->Row, false, false);}
		if (adsMeasure->HasCheckBox(0, adsMeasure->Row) == false) {
			adsMeasure->AddCheckBox( 0, adsMeasure->Row, false, false);	}

		adsMeasure->Cells[1][1] = IntToStr(1);

		return;
	}

	//adsMeasure->RemoveSelectedRows();

	for (int i = 1 ; i < adsMeasure->RowCount; i++)
	{
		if (adsMeasure->HasCheckBox(0, adsMeasure->Row) == false)
			adsMeasure->AddCheckBox(0, adsMeasure->Row, false, false);

		adsMeasure->Cells[1][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnGroupMoveClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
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

	if( cboxVisionRecipe->ItemIndex == -1 )
	{
		MessageDlg("Vision recipe is not selected.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	JobDataList->Variable["RecipeLoad"]["Name"] = cboxVisionRecipe->Items->Strings[cboxVisionRecipe->ItemIndex]; // Kevin add : Vision Recipe Selection
	JobDataList->Start("RecipeLoad");

	float XGroup ;
	float YGroup ;

	bool find = false;
	for (int i = 1; i < adsGroup->RowCount; i++)
	{
		String Name = adsGroup->Cells[1][i];
		if (Trim(Name) == Trim(edtSubSiteMoveGroup->Text))
		{
			XGroup = StrToFloat(adsGroup->Cells[2][i]) ;
			YGroup = StrToFloat(adsGroup->Cells[3][i]) ;
			find = true;
			break;
		}
	}

	if (find == false) return;

	JobDataList->Variable["GroupMove"]["GroupPosX"] = XGroup;
	JobDataList->Variable["GroupMove"]["GroupPosY"] = YGroup;
	JobDataList->Variable["GroupMove"]["Axis"] = rdoSubSiteMove->ItemIndex;

	if (JobDataList->GetState("GroupMove") != jbsRun)
	{
		JobDataList->Start("GroupMove");
		JobEndCheck->AddMsg("GroupMove", "Group Move is finished.");
	}
	else
	{
		MessageDlg("Group Move is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnSetSubsiteClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	float GroupX = JobDataList->Variable["GroupMove"]["GroupPosX"];
	float GroupY = JobDataList->Variable["GroupMove"]["GroupPosY"];

	float SubsitePosX = 0;
	float SubsitePosY = 0;

	switch( rdoSubSiteMove->ItemIndex )
	{
		case 0 :
			SubsitePosX = HWEngine->ReadLP["REAR_LEFT_HEAD"] -  AutoGlassAlign->RLCenterX - GroupX;
			SubsitePosY = HWEngine->ReadLP["REAR_GANTRY"]    -  AutoGlassAlign->RLCenterY - GroupY;
		break;

		case 1 :
			SubsitePosX = HWEngine->ReadLP["FRONT_LEFT_HEAD"] -  AutoGlassAlign->FLCenterX - GroupX;
			SubsitePosY = HWEngine->ReadLP["FRONT_GANTRY"]    -  AutoGlassAlign->FLCenterY - GroupY;
		break;

		case 2 :
			SubsitePosX = HWEngine->ReadLP["REAR_RIGHT_HEAD"] -  AutoGlassAlign->RRCenterX - GroupX;
			SubsitePosY = HWEngine->ReadLP["REAR_GANTRY"]     -  AutoGlassAlign->RRCenterY - GroupY;
		break;

		case 3 :
			SubsitePosX = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] -  AutoGlassAlign->FRCenterX - GroupX;
			SubsitePosY = HWEngine->ReadLP["FRONT_GANTRY"]     -  AutoGlassAlign->FRCenterY - GroupY;
		break;
	}

	int Row = adsSubSite->Row;

	adsSubSite->Cells[2][Row] = FormatFloat("#########0.00",SubsitePosX);
	adsSubSite->Cells[3][Row] = FormatFloat("#########0.00",SubsitePosY);

	if (adsSubSite->HasCheckBox(0, adsSubSite->Row) == false)
		adsSubSite->AddCheckBox(0, adsSubSite->Row, false, false);
	if (adsSubSite->HasCheckBox(5, adsSubSite->Row) == false)
		adsSubSite->AddCheckBox(5, adsSubSite->Row, false, false);
	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
		if (adsSubSite->HasCheckBox(6, adsSubSite->Row) == false)
			adsSubSite->AddCheckBox(6, adsSubSite->Row, false, false);
		if (adsSubSite->HasCheckBox(7, adsSubSite->Row) == false)
			adsSubSite->AddCheckBox(7, adsSubSite->Row, false, false);
    }
}
//---------------------------------------------------------------------------

// Kevin add : Vision Recipe Selection
void TfrmPPID4HeadV2::InitVisionRecipe()
{
	TStringList* Lst = new TStringList();
	Lst->Clear();
	TSearchRec sr;
	int iAttributes = 0;
	iAttributes |= faReadOnly  * true;
	iAttributes |= faHidden    * false;
	iAttributes |= faSysFile   * false;
	iAttributes |= faSymLink  * false;

	iAttributes |= faDirectory * false;
	iAttributes |= faArchive   * true;
	iAttributes |= faAnyFile   * true;

	String path = "X:\\*.*";

	if (FindFirst(path , iAttributes, sr) == 0)
	{
		do
		{
		  if ((sr.Attr & iAttributes) == sr.Attr){
			if(sr.Name == "." ) continue;
			if(sr.Name == ".." ) continue;
			Lst ->Add(sr.Name);
		  }
		}
		while (FindNext(sr) == 0);
		FindClose(sr);
	}

	cboxVisionRecipe->Clear();
	for( int i = 0; i < Lst->Count; i++ )
	{
		cboxVisionRecipe->Items->Add(Lst->Strings[i]);
	}

	cboxVisionRecipe->ItemIndex = -1;

	delete Lst;
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::InitTesterRecipe()
{
    TStringList* Lst = new TStringList();
    Lst->Clear();
    TSearchRec sr;
    int iAttributes = 0;
    iAttributes |= faReadOnly  * true;
    iAttributes |= faHidden    * false;
    iAttributes |= faSysFile   * false;
    iAttributes |= faSymLink  * false;

    iAttributes |= faDirectory * false;
    iAttributes |= faArchive   * true;
    iAttributes |= faAnyFile   * true;

    String path = "W:\\*.KEI";

    if (FindFirst(path, iAttributes, sr) == 0)
    {
        do
        {
            if ((sr.Attr & iAttributes) == sr.Attr)
            {
                if(sr.Name == "." ) continue;
                if(sr.Name == ".." ) continue;
                Lst ->Add(sr.Name);
            }
        }
        while (FindNext(sr) == 0);
        FindClose(sr);
    }

    cboxTesterRecipe->Clear();
    for( int i = 0; i < Lst->Count; i++ )
    {
        String tName = Lst->Strings[i];
        tName = tName.SubString(1, tName.Pos('.') - 1);
        cboxTesterRecipe->Items->Add(tName);
    }

    cboxTesterRecipe->ItemIndex = -1;

    delete Lst;
}

//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnSubPPIDOpenClick(TObject *Sender)
{
	String Path = OpenDialog("PPID\\", "*.xml");

	if (Path == "" ) return;

	Path = ExtractFileName(Path);

	Path = Path.SubString(0,Path.Pos(".xml")-1);

	edtMMGPPID->Text = Path;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::btnGroupPosToMeasurePosClick(TObject *Sender)
{
	// JJangse 2018.07.03: PPID Measure can't Save after PPID All Search
	//CheckGroupToMea();
	CheckGroupToMea(true);
	MessageDlg("(Group => Measure) Position transfer Success.", mtConfirmation, TMsgDlgButtons() << mbOK, 0);
}
//---------------------------------------------------------------------------
// JJangse 2018.07.03: PPID Measure can't Save after PPID All Search
//void TfrmPPID4HeadV2::CheckGroupToMea()
void TfrmPPID4HeadV2::CheckGroupToMea(bool bGroupAxis)
{
	AnsiString msg1,msg2;
	bool Find = false;

	if (chkFocusEnable->Checked == false)
	{
		msg1 = "Auto Focus Enable Off -> On";
	}
	if (chkFocusMap->Checked == true)
	{
		msg2 = "Focus Map On -> Off";
	}

	if (msg1 != "" || msg2 != "")
	{
		AnsiString msg;
		msg.sprintf("You have to change Below Option\r\n%s\r\n%s\r\nDo you want to do? ",msg1.c_str(),msg2.c_str());
		if (MessageDlg(msg, mtWarning, TMsgDlgButtons() << mbYes<<mbNo, 0) == mrYes)
		{
			chkFocusEnable->Checked =   true;
			chkFocusMap->Checked    =   false;
		}
	}

	for (int i = 1 ; i < adsMeasure->RowCount; i++)
	{
		String FLNo = adsMeasure->Cells[2][i];
		String FRNo = adsMeasure->Cells[7][i];
		String RLNo = adsMeasure->Cells[12][i];
		String RRNo = adsMeasure->Cells[17][i];

		FLNo = Trim(FLNo);
		FRNo = Trim(FRNo);
		RLNo = Trim(RLNo);
		RRNo = Trim(RRNo);

		if (FLNo !="")
		{
			Find = false;
			for( int j = 1; j < adsGroup->RowCount; j++ )
			{
				if( adsGroup->Cells[1][j] == FLNo )
				{
					// JJangse 2018.07.03: PPID Measure can't Save after PPID All Search
					if( bGroupAxis == true )
					{
					    adsMeasure->Cells[4][i] = adsGroup->Cells[2][j] ;
					    adsMeasure->Cells[5][i] = adsGroup->Cells[3][j] ;
						adsMeasure->Cells[6][i] = PosData->GetPosData("FRONT_LEFT_POS", "Camera focus ready", "Value");
					}
					//
					Find = true;
					break;
				}
			}
			if( Find == false )
			{
				MessageDlg("Invalid FL No.", mtWarning, TMsgDlgButtons() << mbOK, 0);
				return;
			}
		}

		if (FRNo !="")
		{
			Find = false;
			for( int j = 1; j < adsGroup->RowCount; j++ )
			{
				if( adsGroup->Cells[1][j] == FRNo )
				{
					// JJangse 2018.07.03: PPID Measure can't Save after PPID All Search
					if( bGroupAxis == true )
					{
						adsMeasure->Cells[9][i] = adsGroup->Cells[2][j] ;
						adsMeasure->Cells[10][i] = adsGroup->Cells[3][j] ;
						adsMeasure->Cells[11][i] = PosData->GetPosData("FRONT_RIGHT_POS", "Camera focus ready", "Value");
					}
					//
					Find = true;
					break;
				}
			}
			if( Find == false )
			{
				MessageDlg("Invalid FR No.", mtWarning, TMsgDlgButtons() << mbOK, 0);
				return;
			}
		}

		if (RLNo !="")
		{
			Find = false;
			for( int j = 1; j < adsGroup->RowCount; j++ )
			{
				if( adsGroup->Cells[1][j] == RLNo )
				{
					// JJangse 2018.07.03: PPID Measure can't Save after PPID All Search
					if( bGroupAxis == true )
					{
						adsMeasure->Cells[14][i] = adsGroup->Cells[2][j] ;
						adsMeasure->Cells[15][i] = adsGroup->Cells[3][j] ;
						adsMeasure->Cells[16][i] = PosData->GetPosData("REAR_LEFT_POS", "Camera focus ready", "Value");
					}
					//
					Find = true;
					break;
				}
			}
			if( Find == false )
			{
				MessageDlg("Invalid RL No.", mtWarning, TMsgDlgButtons() << mbOK, 0);
				return;
			}
		}

		if (RRNo !="")
		{
			Find = false;
			for( int j = 1; j < adsGroup->RowCount; j++ )
			{
				if( adsGroup->Cells[1][j] == RRNo )
				{
					// JJangse 2018.07.03: PPID Measure can't Save after PPID All Search
					if( bGroupAxis == true )
					{
						adsMeasure->Cells[19][i] = adsGroup->Cells[2][j] ;
						adsMeasure->Cells[20][i] = adsGroup->Cells[3][j] ;
						adsMeasure->Cells[21][i] = PosData->GetPosData("REAR_RIGHT_POS", "Camera focus ready", "Value");
					}
					//
					Find = true;
					break;
				}
			}
			if( Find == false )
			{
				MessageDlg("Invalid RR No.", mtWarning, TMsgDlgButtons() << mbOK, 0);
				return;
			}
		}

	}
	return;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::FormCloseQuery(TObject *Sender, bool &CanClose)
{
	int ret = MessageDlg("Do you want to close ?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (ret == mrYes)
	{
		if( RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
		{
		// JJangse 2018.06.11 : SemiAuto Interlock
			JobDataList->StopLevel(jbl9);
			JobDataList->StopLevel(jbl10);
			JobDataList->Stop("SemiAutoRun");
		}

		CanClose = true;
	}
	else
	{
		CanClose = false;
	}
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::GroupCellInit()
{
	for (int i = 1 ; i <= adsGroup->RowCount; i++)
	{
		adsGroup->CellProperties[1][i]->BrushColor = clWhite;
		adsGroup->CellProperties[2][i]->BrushColor = clWhite;
		adsGroup->CellProperties[3][i]->BrushColor = clWhite;
	}
}

void __fastcall TfrmPPID4HeadV2::chkFocusEnableClick(TObject *Sender)
{
	if (chkFocusEnable ->Checked )
	{
		chkFocusMap->Checked = false;
	}

	if (chkFocusEnable ->Checked==false &&chkFocusMap ->Checked==false)
	{
		chkFocusEnable->Checked = true;
	}

}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::GridNumbering(TAdvStringGrid *grid)
{
	for (int i = 1; i < grid->RowCount; i++)
	{
		grid->Cells[0][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::LoadBackLight()
{
	gridBackLightValue->ColCount = 3;
	gridBackLightValue->RowCount = 21;
	gridBackLightValue->Cells[0][0] = "No";
	gridBackLightValue->Cells[1][0] = "BL";
	gridBackLightValue->Cells[2][0] = "En";

	gridBackLightValue->ColWidths[0] = 30;
	gridBackLightValue->ColWidths[1] = 120;
	gridBackLightValue->ColWidths[2] = 50;

	gridBackLightValue->Cells[1][1] = "";
	gridBackLightValue->Cells[2][1] = "";
	gridBackLightValue->SetCheckBoxState(2,1,false);


	int Count = PPIDSetup->GetChildCount("DATASECTION|BACKLIGHT") ;

	int index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
		gridBackLightValue->Cells[1][index] =PPIDSetup->GetAttribute("DATASECTION|BACKLIGHT"  , "NO" + IntToStr(index), "Value") ;

		String Check = PPIDSetup->GetAttribute("DATASECTION|BACKLIGHT"  , "NO" + IntToStr(index), "Enable") ;
		if (UpperCase(Check) == "TRUE" )
		{
			gridBackLightValue->SetCheckBoxState(2,index,true);
		}
		else
		{
			gridBackLightValue->SetCheckBoxState(2,index,false);
		}

		index++;
	}
}

void TfrmPPID4HeadV2::SaveBackLight()
{

	for (int i = 1; i < gridBackLightValue->RowCount; i++)
	{
		String BLNo = "NO" + IntToStr(i);

		PPIDSetup->SetAttribute("DATASECTION|BACKLIGHT"  , BLNo, "Value",gridBackLightValue->Cells[1][i] ) ;
		bool check;

		gridBackLightValue->GetCheckBoxState(2,i,check);

		if (check == true)
		{
			PPIDSetup->SetAttribute("DATASECTION|BACKLIGHT"  , BLNo, "Enable","True" ) ;
		}
		else
		{
			PPIDSetup->SetAttribute("DATASECTION|BACKLIGHT"  , BLNo, "Enable","False" ) ;
		}
	}

}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::LoadTemperature()
{
	gridTempValue->ColCount = 4;
	gridTempValue->RowCount = 21;
	gridTempValue->Cells[0][0] = "No";
	gridTempValue->Cells[1][0] = "Temp";
	gridTempValue->Cells[2][0] = "En";
	gridTempValue->Cells[3][0] = "Tester Item";

	gridTempValue->ColWidths[0] = 30;
	gridTempValue->ColWidths[1] = 120;
	gridTempValue->ColWidths[2] = 50;
	gridTempValue->ColWidths[3] = 120;

	gridTempValue->Cells[1][1] = "";
	gridTempValue->Cells[2][1] = "";
	gridTempValue->Cells[3][1] = "";
	gridTempValue->SetCheckBoxState(2,1,false);

	int Count = PPIDSetup->GetChildCount("DATASECTION|TEMPERATURE") ;

	int index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
		gridTempValue->Cells[1][index] =PPIDSetup->GetAttribute("DATASECTION|TEMPERATURE"  , "NO" + IntToStr(index), "Value") ;
		gridTempValue->Cells[3][index] =PPIDSetup->GetAttribute("DATASECTION|TEMPERATURE"  , "NO" + IntToStr(index), "Type") ;

		String Check = PPIDSetup->GetAttribute("DATASECTION|TEMPERATURE"  , "NO" + IntToStr(index), "Enable") ;
		if (UpperCase(Check) == "TRUE" )
		{
			gridTempValue->SetCheckBoxState(2,index,true);
		}
		else
		{
			gridTempValue->SetCheckBoxState(2,index,false);
        }

		index++;
	}
}

void TfrmPPID4HeadV2::SaveTemperature()
{

	for (int i = 1; i < gridTempValue->RowCount; i++)
	{
		String BLNo = "NO" + IntToStr(i);
		String Type = "5" + IntToStr(i-1);
		PPIDSetup->SetAttribute("DATASECTION|TEMPERATURE"  , BLNo, "Value",gridTempValue->Cells[1][i] ) ;
		PPIDSetup->SetAttribute("DATASECTION|TEMPERATURE"  , BLNo, "Type",gridTempValue->Cells[3][i] ) ;
		bool check;

		gridTempValue->GetCheckBoxState(2,i,check);

		if (check == true)
		{
			PPIDSetup->SetAttribute("DATASECTION|TEMPERATURE"  , BLNo, "Enable","True" ) ;
			PPIDSetup->SetAttribute("DATASECTION|TEMPERATURE"  , BLNo, "Type",Type ) ;
		}
		else
		{
			PPIDSetup->SetAttribute("DATASECTION|TEMPERATURE"  , BLNo, "Enable","False" ) ;
		}
	}

}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::LoadMulti()
{

	gridMultiValue->ColCount = 5;
	gridMultiValue->RowCount = 31;
	gridMultiValue->Cells[0][0] = "No";
//	gridMultiValue->Cells[1][0] = "BL";
	gridMultiValue->Cells[1][0] = "TL";
	gridMultiValue->Cells[2][0] = "Temp";
	gridMultiValue->Cells[3][0] = "En";
	gridMultiValue->Cells[4][0] = "Tester Item";

	gridMultiValue->ColWidths[0] = 30;
	gridMultiValue->ColWidths[1] = 120;
	gridMultiValue->ColWidths[2] = 120;
	gridMultiValue->ColWidths[3] = 50;
	gridMultiValue->ColWidths[4] = 120;

	gridMultiValue->Cells[1][1] = "";
	gridMultiValue->Cells[2][1] = "";
	gridMultiValue->Cells[3][1] = "";
	gridMultiValue->Cells[4][1] = "";

	gridMultiValue->SetCheckBoxState(3,1,false);


	int Count = PPIDSetup->GetChildCount("DATASECTION|MULTI") ;

	int index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
//		gridMultiValue->Cells[1][index] =PPIDSetup->GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "BL") ;
		gridMultiValue->Cells[1][index] =PPIDSetup->GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "TL") ;
		gridMultiValue->Cells[2][index] =PPIDSetup->GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "Temp") ;
		gridMultiValue->Cells[4][index] =PPIDSetup->GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "Type") ;

		String Check = PPIDSetup->GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "Enable") ;
		if (UpperCase(Check) == "TRUE" )
		{
			gridMultiValue->SetCheckBoxState(3,index,true);
		}
		else
		{
			gridMultiValue->SetCheckBoxState(3,index,false);
		}

		index++;
	}

}
//---------------------------------------------------------------------------

void TfrmPPID4HeadV2::SaveMulti()
{
//	for (int i = 1; i < gridMultiValue->RowCount; i++)
//	{
//		String BLNo = "NO" + IntToStr(i);
//
//		PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "BL",gridMultiValue->Cells[1][i] ) ;
//		PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "Temp",gridMultiValue->Cells[2][i] ) ;
//
//		bool check;
//
//		gridMultiValue->GetCheckBoxState(3,i,check);
//
//		if (check == true)
//		{
//			PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "Enable","True" ) ;
//		}
//		else
//		{
//			PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "Enable","False" ) ;
//		}
//	}
	for (int i = 1; i < gridMultiValue->RowCount; i++)
	{
		String BLNo = "NO" + IntToStr(i);
		String Type = "7" + IntToStr(i-1);

		PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "TL",gridMultiValue->Cells[1][i] ) ;
		PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "Temp",gridMultiValue->Cells[2][i] ) ;
		PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "Type",gridMultiValue->Cells[4][i] ) ;

		bool check;

		gridMultiValue->GetCheckBoxState(3,i,check);

		if (check == true)
		{
			PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "Enable","True" ) ;
			PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "Type",Type ) ;
		}
		else
		{
			PPIDSetup->SetAttribute("DATASECTION|MULTI"  , BLNo, "Enable","False" ) ;
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridBackLightValueGetAlignment(TObject *Sender, int ARow,
          int ACol, TAlignment &HAlign, TVAlignment &VAlign)
{
	HAlign = haCenter;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridTempValueGetAlignment(TObject *Sender, int ARow,
          int ACol, TAlignment &HAlign, TVAlignment &VAlign)
{
	HAlign = haCenter;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridMultiValueGetAlignment(TObject *Sender, int ARow,
          int ACol, TAlignment &HAlign, TVAlignment &VAlign)
{
	HAlign = haCenter;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::chkBLEnableClick(TObject *Sender)
{
	for (int i = 1; i <gridBackLightValue->RowCount ; i++)
	{
		if (chkBLEnable->Checked == true)
		{
			if (gridBackLightValue->Cells[1][i] != "")
			{
				gridBackLightValue->SetCheckBoxState(2, i, true);
			}
			else
			{
				gridBackLightValue->SetCheckBoxState(2, i, false);
            }
		}
		else
		{
			gridBackLightValue->SetCheckBoxState(2, i, chkBLEnable->Checked);
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::chkTempEnableClick(TObject *Sender)
{
	for (int i = 1; i <gridTempValue->RowCount ; i++)
	{
		if (chkTempEnable->Checked == true)
		{
			if (gridTempValue->Cells[1][i] != "")
			{
				gridTempValue->SetCheckBoxState(2, i, true);
			}
			else
			{
				gridTempValue->SetCheckBoxState(2, i, false);
            }
		}
		else
		{
			gridTempValue->SetCheckBoxState(2, i, chkTempEnable->Checked);
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::chkMultiEnableClick(TObject *Sender)
{
	for (int i = 1; i <gridMultiValue->RowCount ; i++)
	{
		if (chkMultiEnable->Checked == true)
		{
			if (gridMultiValue->Cells[1][i] != "")
			{
				gridMultiValue->SetCheckBoxState(2, i, true);
			}
			else
			{
				gridMultiValue->SetCheckBoxState(3, i, false);
			}

		}
		else
		{
			gridMultiValue->SetCheckBoxState(3, i, chkMultiEnable->Checked);
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::chkTLEnableClick(TObject *Sender)
{
	for (int i = 1; i <gridTopLightValue->RowCount ; i++)
	{
		if (chkTLEnable->Checked == true)
		{
			if (gridTopLightValue->Cells[1][i] != "")
			{
				gridTopLightValue->SetCheckBoxState(2, i, true);
			}
			else
			{
				gridTopLightValue->SetCheckBoxState(2, i, false);
			}

		}
		else
		{
			gridTopLightValue->SetCheckBoxState(2, i, chkTLEnable->Checked);
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridBackLightValueCanDeleteRow(TObject *Sender, int ARow,
          bool &CanDelete)
{
	CanDelete = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridBackLightValueCanInsertRow(TObject *Sender, int ARow,
          bool &CanInsert)
{
	CanInsert = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridTempValueCanDeleteRow(TObject *Sender, int ARow,
          bool &CanDelete)
{
	CanDelete = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridTempValueCanInsertRow(TObject *Sender, int ARow,
          bool &CanInsert)
{
	CanInsert = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridMultiValueCanDeleteRow(TObject *Sender, int ARow,
		  bool &CanDelete)
{
	CanDelete = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridMultiValueCanInsertRow(TObject *Sender, int ARow,
		  bool &CanInsert)
{
	CanInsert = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridMultiValueEditCellDone(TObject *Sender, int ACol,
          int ARow)
{
	if (ARow == 0) return ;
	if (ACol == 2)
	{
		String sTemp = gridMultiValue->Cells[ACol][ARow];
		if (sTemp == "") return;
		int iTemp = StrToInt(sTemp);
		if (iTemp < 30 || iTemp > 120)
		{
			gridMultiValue->Cells[ACol][ARow] = "";
			MessageDlg("Invalid Temperature Value.(30~120'C)", mtWarning, TMsgDlgButtons() << mbOK, 0);
		}
	}

	if (ACol == 1)
	{
		String sTemp = gridMultiValue->Cells[ACol][ARow];
		if (sTemp == "") return;
		int iTemp = StrToInt(sTemp);
		if (iTemp < 30 || iTemp > 10000)
		{
			gridMultiValue->Cells[ACol][ARow] = "";
			MessageDlg("Invalid Toplight Value.(30~10000)", mtWarning, TMsgDlgButtons() << mbOK, 0);
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridTempValueEditCellDone(TObject *Sender, int ACol,
          int ARow)
{
	if (ARow == 0) return ;
	if (ACol == 1)
	{
		String sTemp = gridTempValue->Cells[ACol][ARow];
		if (sTemp == "") return;
		int iTemp = StrToInt(sTemp);
		if (iTemp < 30 || iTemp > 120)
		{
			gridTempValue->Cells[ACol][ARow] = "";
			MessageDlg("Invalid Temperature Value.(30~120'C)", mtWarning, TMsgDlgButtons() << mbOK, 0);
		}
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridBackLightValueEditCellDone(TObject *Sender, int ACol,
          int ARow)
{
	if (ARow == 0) return ;
	if (ACol == 1)
	{
		String sTemp = gridBackLightValue->Cells[ACol][ARow];
		if (sTemp == "") return;
		int iTemp = StrToInt(sTemp);
		if (iTemp < 100 || iTemp > 10000)
		{
			gridBackLightValue->Cells[ACol][ARow] = "";
			MessageDlg("Invalid Backlight Value.(100~10000)", mtWarning, TMsgDlgButtons() << mbOK, 0);
		}
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsSubSiteAutoInsertRow(TObject *Sender, int ARow)
{
	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;

	for (int i = 1; i < grid->RowCount; i++)
	{
		grid->Cells[1][i] = IntToStr(i);
	}

	if (grid->HasCheckBox(0, grid->Row) == false)
		grid->AddCheckBox(0, grid->Row, false, false);
	if (grid->HasCheckBox(0, grid->Row+1) == false)
		grid->AddCheckBox(0, grid->Row+1, false, false);

	if (grid->HasCheckBox(5, grid->Row) == false)
		grid->AddCheckBox(5, grid->Row, false, false);
	if (grid->HasCheckBox(5, grid->Row+1) == false)
		grid->AddCheckBox(5, grid->Row+1, false, false);
	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
	{
		if (grid->HasCheckBox(6, grid->Row) == false)
			grid->AddCheckBox(6, grid->Row, false, false);
		if (grid->HasCheckBox(6, grid->Row+1) == false)
			grid->AddCheckBox(6, grid->Row+1, false, false);
		if (grid->HasCheckBox(7, grid->Row) == false)
			grid->AddCheckBox(7, grid->Row, false, false);
		if (grid->HasCheckBox(7, grid->Row+1) == false)
			grid->AddCheckBox(7, grid->Row+1, false, false);
		if (grid->HasCheckBox(8, grid->Row) == false)
			grid->AddCheckBox(8, grid->Row, false, false);
		if (grid->HasCheckBox(8, grid->Row+1) == false)
			grid->AddCheckBox(8, grid->Row+1, false, false);
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::adsSubSiteAutoDeleteRow(TObject *Sender, int ARow)
{
    TAdvStringGrid *grid = (TAdvStringGrid *) Sender;
	for (int i = 1 ; i < grid->RowCount; i++)
    {
        grid->Cells[1][i] = IntToStr(i);
	}

	if( grid->RowCount == 2 )
	{
		if (grid->HasCheckBox(0, grid->Row) == false)
			grid->AddCheckBox(0, grid->Row, false, false);
		if (grid->HasCheckBox(5, grid->Row) == false)
			grid->AddCheckBox(5, grid->Row, false, false);
		//jeonjaehoon 20200229 : BL/TS Used option
		if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )
		{
			if (grid->HasCheckBox(6, grid->Row) == false)
				grid->AddCheckBox(6, grid->Row, false, false);
			if (grid->HasCheckBox(7, grid->Row) == false)
				grid->AddCheckBox(7, grid->Row, false, false);
			if (grid->HasCheckBox(8, grid->Row) == false)
				grid->AddCheckBox(8, grid->Row, false, false);
        }
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnGroupNowSetClick(TObject *Sender)
{
	edtGroupNowX->Text = FloatToStr(HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	edtGroupNowY->Text = FloatToStr(HWEngine->ReadLP["FRONT_GANTRY"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnAngleOffsetConvertClick(TObject *Sender)
{
	float fBufferX = 0.0;
	float fBufferY = 0.0;

	EtcData->SetDefaultPath = "DATASECTION|NAVI";

	switch( cboxAngleOffsetConvert->ItemIndex )
	{
		case 0 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + StrToFloat(EtcData->Value["Angle 90 Offset"]["X"]));
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + StrToFloat(EtcData->Value["Angle 90 Offset"]["Y"]));
			}
		break;

		case 1 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + StrToFloat(EtcData->Value["Angle 180 Offset"]["X"]));
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + StrToFloat(EtcData->Value["Angle 180 Offset"]["Y"]));
			}
		break;

		case 2 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + StrToFloat(EtcData->Value["Angle 270 Offset"]["X"]));
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + StrToFloat(EtcData->Value["Angle 270 Offset"]["Y"]));
			}
		break;

		case 3 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() - StrToFloat(EtcData->Value["Angle 90 Offset"]["X"]));
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() - StrToFloat(EtcData->Value["Angle 90 Offset"]["Y"]));
			}
		break;

		case 4 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				fBufferX = StrToFloat(EtcData->Value["Angle 180 Offset"]["X"]) - StrToFloat(EtcData->Value["Angle 90 Offset"]["X"]);
				fBufferY = StrToFloat(EtcData->Value["Angle 180 Offset"]["Y"]) - StrToFloat(EtcData->Value["Angle 90 Offset"]["Y"]);
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + fBufferX);
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + fBufferY);
			}
		break;

		case 5 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				fBufferX = StrToFloat(EtcData->Value["Angle 270 Offset"]["X"]) - StrToFloat(EtcData->Value["Angle 90 Offset"]["X"]);
				fBufferY = StrToFloat(EtcData->Value["Angle 270 Offset"]["Y"]) - StrToFloat(EtcData->Value["Angle 90 Offset"]["Y"]);
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + fBufferX);
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + fBufferY);
			}
		break;

		case 6 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + StrToFloat(EtcData->Value["Angle 180 Offset"]["X"]));
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + StrToFloat(EtcData->Value["Angle 180 Offset"]["Y"]));
			}
		break;

		case 7 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				fBufferX = StrToFloat(EtcData->Value["Angle 90 Offset"]["X"]) - StrToFloat(EtcData->Value["Angle 180 Offset"]["X"]);
				fBufferY = StrToFloat(EtcData->Value["Angle 90 Offset"]["Y"]) - StrToFloat(EtcData->Value["Angle 180 Offset"]["Y"]);
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + fBufferX);
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + fBufferY);
			}
		break;

		case 8 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				fBufferX = StrToFloat(EtcData->Value["Angle 270 Offset"]["X"]) - StrToFloat(EtcData->Value["Angle 180 Offset"]["X"]);
				fBufferY = StrToFloat(EtcData->Value["Angle 270 Offset"]["Y"]) - StrToFloat(EtcData->Value["Angle 180 Offset"]["Y"]);
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + fBufferX);
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + fBufferY);
			}
		break;

		case 9 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + StrToFloat(EtcData->Value["Angle 270 Offset"]["X"]));
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + StrToFloat(EtcData->Value["Angle 270 Offset"]["Y"]));
			}
		break;

		case 10 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				fBufferX = StrToFloat(EtcData->Value["Angle 90 Offset"]["X"]) - StrToFloat(EtcData->Value["Angle 270 Offset"]["X"]);
				fBufferY = StrToFloat(EtcData->Value["Angle 90 Offset"]["Y"]) - StrToFloat(EtcData->Value["Angle 270 Offset"]["Y"]);
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + fBufferX);
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + fBufferY);
			}
		break;

		case 11 :
			for( int i = 1; i < adsGroup->RowCount; i++ )
			{
				fBufferX = StrToFloat(EtcData->Value["Angle 180 Offset"]["X"]) - StrToFloat(EtcData->Value["Angle 270 Offset"]["X"]);
				fBufferY = StrToFloat(EtcData->Value["Angle 180 Offset"]["Y"]) - StrToFloat(EtcData->Value["Angle 270 Offset"]["Y"]);
				adsGroup->Cells[2][i] = FloatToStr(adsGroup->Cells[2][i].ToDouble() + fBufferX);
				adsGroup->Cells[3][i] = FloatToStr(adsGroup->Cells[3][i].ToDouble() + fBufferY);
			}
		break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnPauseClick(TObject *Sender)
{
	adsMeasure->Options >> goRowSelect ;
	adsMeasure->Options << goEditing ;

	JobDataList->StopLevel(jbl9);
	JobDataList->StopLevel(jbl10);

	RunData->RunData["RUN"]["MODE"] = "NONE";
	RunData->RunData["RUN"]["EXECUTE"] = "NONE";

	JobDataList->Start("FL_HCMEASTOP");
	JobDataList->Start("FR_HCMEASTOP");
	JobDataList->Start("RL_HCMEASTOP");
	JobDataList->Start("RR_HCMEASTOP");

	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");


//	JobDataList->Start("BL_STOP_DEFAULT");

	CIM_STATE.EQPSTATE = eqsPause;
	RunData->RunData["RUN"]["CONTINUE_MEA"] = "FALSE";

	JobDataList->Stop("SemiAutoRun");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnResumeClick(TObject *Sender)
{
	// james 2018.07.20 : Open Page Close
	if(frmEtcData		!= NULL)	frmEtcData->Close();
	//

	int ret = MessageDlg("Continue Run?", mtInformation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	String ErrMsg;
	if (CheckMeaError(ErrMsg) == false)
	{
		//MessageDlg("Invalid measure data.\nplease check", mtError, TMsgDlgButtons() << mbOK, 0);
		MessageDlg(ErrMsg, mtError, TMsgDlgButtons() << mbOK, 0);
		return ;
	}

	String Code;
	if (AutoLinear->CheckDoorOpen(Code) == false && IsDebuggerPresent() == false)
	{
		MessageDlg("Door Open", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto mode run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	int Ret =  MessageDlg("Do you want to start measure?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
    if (Ret != mrYes)
	{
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

    if (chkRepeate->Checked)
    {
		JobDataList->Variable["SemiAutoRun"]["REPEAT"] = "TRUE";
    }
    else
	{
		JobDataList->Variable["SemiAutoRun"]["REPEAT"] = "FALSE";
	}

	JobDataList->Variable["SemiAutoRun"]["RepeatCnt"] = edtRCnt->Text;

    if (chkGlassAlign->Checked)
    {
		JobDataList->Variable["SemiAutoRun"]["ALIGN"] = "TRUE";
	}
	else
    {
		JobDataList->Variable["SemiAutoRun"]["ALIGN"] = "FALSE";
    }

	if (chkTesterSkip->Checked)
	{
		JobDataList->Variable["SemiAutoRun"]["Tester"] = "FALSE";
	}
	else
	{
		JobDataList->Variable["SemiAutoRun"]["Tester"] = "TRUE";
	}

	if (chkContactSkip->Checked)
	{
		JobDataList->Variable["SemiAutoRun"]["ContactSkip"] = "TRUE";
	}
	else
	{
		JobDataList->Variable["SemiAutoRun"]["ContactSkip"] = "FALSE";
	}

	RunData->RunData["RUN"]["MODE"] = "SEMI" ;

	String Name = ExtractFileName(PPIDSetup->FileName()) ;
	int newPos = Name.Pos('.');
	if (newPos > 0)
	{
		Name = Name.SubString(1, newPos-1);

	}
	String HostName = Name.SubString(0,Name.Pos(",")-1);
//	int ppid_idx = HostName.ToIntDef(-1);
//
//	if( ppid_idx == -1 )
//	{
//		MessageDlg("PPID name missed number!", mtError, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
//
//	if( ppid_idx < 0 || ppid_idx > 9999 )
//	{
//		MessageDlg("PPID number is over!", mtError, TMsgDlgButtons() << mbOK, 0);
//		return;
//	}
//	DMCIMComm->GlassData["PPID_A"] = HostName;


	JobDataList->Variable["SemiAutoRun"]["PPID"] = Name;

//	DMCIMComm->GlassData["PPID"] = Name;

	JobDataList->StopBelowLevel(jbl5);

	RunData->RunData["RUN"]["CONTINUE_MEA"] = "TRUE";
	JobDataList->Start("SemiAutoRun");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::tmrBtnViewTimer(TObject *Sender)
{
	if(	  JobDataList->GetState("SemiAutoRun") !=  jbsRun &&
		  RunData->RunData["RUN"]["CONTINUE_MEA"]   == "FALSE" &&
		( RunData->RunData["RUN"]["CURRENT_MCNT"] != "0" || RunData->RunData["RUN"]["CURRENT_SCNT"] != "0"
		  || RunData->RunData["RUN"]["CURRENT_DCNT"] != "") &&
		RunData->RunData["RUN"]["REMEACNT"    ] != "0" )
	{
		sbtnResume->Enabled = true;
	}
	else
	{
		sbtnResume->Enabled = false;
	}

	// 180503 added by james
	edtRCurCnt->Text = JobDataList->Variable["SemiAutoRun"]["RepeatCurCnt"];
	//

	// JJangse 2018.06.11 : SemiAuto Interlock
//	if( RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
//	{
//		tbGenral->Enabled 		= false;
//		tbGroup->Enabled 		= false;
//		tbSubSite->Enabled 		= false;
//		grpAllSearch->Enabled 	= false;
//		btnMoveAvoid->Enabled   = false;
//	}
//	else
//	{
//		tbGenral->Enabled 		= true;
//		tbGroup->Enabled 		= true;
//		tbSubSite->Enabled 		= true;
//		grpAllSearch->Enabled 	= true;
//		btnMoveAvoid->Enabled   = true;
//    }
	//

	//Shinbh 20200716	:  Mainform	Maint Mode Button Limit
//	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
//	if( EtcData->Value["SMARK"]["Value"] == "TRUE" )
//	{
//		if( HWEngine->OnOff["AUTO_MODE"] == ioOff && HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn) //MaintMode
//		{
//			btnMoveAvoid->Enabled = false;
//			btnGroupMove->Enabled = false;
//			btnGroupAllSearch->Enabled = false;
//			btnMoveSearch->Enabled = false;
//			btnSubSiteMove->Enabled = false;
//			btnMeasueAllSearch->Enabled = false;
//			btnMeasureStart->Enabled = false;
//			sbtnResume->Enabled = false;
//		}
//		else
//		{
//			btnMoveAvoid->Enabled = true;
//			btnGroupMove->Enabled = true;
//			btnGroupAllSearch->Enabled = true;
//			btnMoveSearch->Enabled = true;
//			btnSubSiteMove->Enabled = true;
//			btnMeasueAllSearch->Enabled = true;
//			btnMeasureStart->Enabled = true;
//			sbtnResume->Enabled = true;
//		}
//	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		btnMoveAvoid->Enabled = false;
		btnGroupMove->Enabled = false;
		btnGroupAllSearch->Enabled = false;
		btnMoveSearch->Enabled = false;
		btnSubSiteMove->Enabled = false;
		btnMeasueAllSearch->Enabled = false;
		btnMeasureStart->Enabled = false;
		sbtnResume->Enabled = false;
		btnAllJobStop->Enabled = false;
		sbtnGroupMove->Enabled = false;
	}
	else
	{
		btnMoveAvoid->Enabled = true;
		btnGroupMove->Enabled = true;
		btnGroupAllSearch->Enabled = true;
		btnMoveSearch->Enabled = true;
		btnSubSiteMove->Enabled = true;
		btnMeasueAllSearch->Enabled = true;
		btnMeasureStart->Enabled = true;
		sbtnResume->Enabled = true;
		btnAllJobStop->Enabled = true;
		sbtnGroupMove->Enabled = true;
	}
//	else if( RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
//	{
//		tbGenral->Enabled 		= false;
//		tbGroup->Enabled 		= false;
//		tbSubSite->Enabled 		= false;
//		grpAllSearch->Enabled 	= false;
//		btnMoveAvoid->Enabled   = false;
//	}
			//jeonjaehoon 20210927 : tmp
//			btnMoveAvoid->Enabled = true;
//			btnGroupMove->Enabled = true;
//			btnGroupAllSearch->Enabled = true;
//			btnMoveSearch->Enabled = true;
//			btnSubSiteMove->Enabled = true;
//			btnMeasueAllSearch->Enabled = true;
//			btnMeasureStart->Enabled = true;
//			sbtnResume->Enabled = true;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnSetPosOffsetClick(TObject *Sender)
{
	double ox = StrToFloatDef(edtPosOffsetX->Text,0);
	double oy = StrToFloatDef(edtPosOffsetY->Text,0);
	double posx = 0;
	double posy = 0;

	for(int i = 1; i < adsGroup->RowCount; i++)
	{
		posx = StrToFloatDef(adsGroup->Cells[2][i],0) + ox;
		posy = StrToFloatDef(adsGroup->Cells[3][i],0) + oy;

		adsGroup->Cells[2][i] = FormatFloat("0.0", posx);
		adsGroup->Cells[3][i] = FormatFloat("0.0", posy);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::sbtnRecipeCheckClick(TObject *Sender)
{
	String ErrMsg;
	if (CheckMeaError(ErrMsg) == false)
	{
		//MessageDlg("Invalid measure data.\nplease check", mtError, TMsgDlgButtons() << mbOK, 0);
		MessageDlg(ErrMsg	, mtWarning		, TMsgDlgButtons() << mbOK, 0);
		return ;
	}
	else
	{
		String OkMsg = "PPID Check Complete.";
		MessageDlg(OkMsg	, mtConfirmation, TMsgDlgButtons() << mbOK, 0);
    }
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// JJangse 2018.06.03 : Recipe Name Overlap Prevention
void TfrmPPID4HeadV2::PPID_LIST_LOAD()
{
	LogEqp->AddLog("[TfrmPPID4HeadV2][PPID_LIST_LOAD] - START");

	int chkCnt 	 = 0;
	int Item_Cnt = 0;

	String msg1 = "";
	String msg2 = "";
	String DName[10];
	String path = ExtractFilePath(Application->ExeName) + "Data\\PPID_LIST.dat";

	//Init
	for(int k=0; k<ITEMCNT; k++)
    {
		sPPID.IDX[k] 	= "";
		sPPID.NAME[k] 	= "";
		sPPID.TEXT[k] 	= "";
	}
	sPPID.ITEM_CNT = 0;
	//-------------------------------

	TStringList *stList;
	TStringList *List;

	stList = new TStringList;
	stList->Clear();
	stList->LoadFromFile(path.c_str());

	Sysutils::TSysCharSet tmp1, tmp2;
	List = new TStringList;

	for (int nRow = 0; nRow <= stList->Count-1; nRow++)
	{
        List->Clear();
		tmp1 << ',';
		tmp2 << ' ';
		ExtractStrings(tmp1,tmp2,stList->Strings[nRow].c_str(),List);
		for(int i=0; i<List->Count; i++)
		{
			DName[chkCnt] = List->Strings[i];
			chkCnt++;
		}
		sPPID.IDX[Item_Cnt]	 = DName[0];
		sPPID.NAME[Item_Cnt] = DName[1];
		sPPID.TEXT[Item_Cnt] = DName[2];

		msg1 = sPPID.IDX[Item_Cnt] + ", " + sPPID.NAME[Item_Cnt] + ", " + sPPID.TEXT[Item_Cnt];
		msg2 = "PPID_LIST[" + IntToStr(Item_Cnt) + "] : " + msg1;
        LogEqp->AddLog(msg2);

		for(int i=0; i<List->Count; i++)
		{
			DName[i] = "";
		}
		chkCnt = 0;
		Item_Cnt++;
	}

	sPPID.ITEM_CNT = Item_Cnt;
	LogEqp->AddLog("sPPID.ITEM_CNT : " + IntToStr(sPPID.ITEM_CNT) );

    delete List;
	delete stList;
	stList = NULL;

	LogEqp->AddLog("[TfrmPPID4HeadV2][PPID_LIST_LOAD] - END");
}
//---------------------------------------------------------------------------
void TfrmPPID4HeadV2::PPID_LIST_SAVE(AnsiString ppid, AnsiString name)
{
	LogEqp->AddLog("[TfrmPPID4HeadV2][PPID_LIST_SAVE] - START");
	LogEqp->AddLog("[TfrmPPID4HeadV2][PPID_LIST_SAVE] ppid : " + ppid + ", name : " + name);

	PPID_LIST_LOAD();

	bool chk = true;

	char OutFileName[500] = "";
	FILE *fp_data;
	AnsiString Path = ExtractFilePath(Application->ExeName) + "Data\\PPID_LIST.dat";
	strcpy(OutFileName,Path.c_str());

	fp_data = fopen(OutFileName, "a+");

	if(fp_data == NULL) return;

	for(int i=1; i<sPPID.ITEM_CNT; i++ )
	{
		if( sPPID.IDX[i] == ppid )
		{
			LogEqp->AddLog("[TfrmPPID4HeadV2][PPID_LIST_SAVE] ppid is Exist");
			chk = false;
		}
	}

	if ( chk == true )
	{
		fprintf(fp_data,"%s,%s,%s\n",ppid,name,"1");
	}
	fclose(fp_data);

	LogEqp->AddLog("[TfrmPPID4HeadV2][PPID_LIST_SAVE] - END");
}
//---------------------------------------------------------------------------
void TfrmPPID4HeadV2::PPID_LIST_RESAVE(AnsiString ppid)
{
	LogEqp->AddLog("[TfrmPPID4HeadV2][PPID_LIST_RESAVE] - START");

	int chkCnt 	 = 0;
	int Item_Cnt = 0;

	String msg1 = "";
	String msg2 = "";
	String DName[10];
	String path = ExtractFilePath(Application->ExeName) + "Data\\PPID_LIST.dat";

	TStringList *stList;
	TStringList *List;

	stList = new TStringList;
	stList->Clear();
	stList->LoadFromFile(path.c_str());

	Sysutils::TSysCharSet tmp1, tmp2;
	List = new TStringList;

	for (int nRow = 0; nRow <= stList->Count-1; nRow++)
	{
        List->Clear();
		tmp1 << ',';
		tmp2 << ' ';
		ExtractStrings(tmp1,tmp2,stList->Strings[nRow].c_str(),List);
		for(int i=0; i<List->Count; i++)
		{
			DName[chkCnt] = List->Strings[i];
			chkCnt++;
		}

		if( ppid != DName[0] )
		{
			sPPID.IDX[Item_Cnt]	 = DName[0];
			sPPID.NAME[Item_Cnt] = DName[1];
			sPPID.TEXT[Item_Cnt] = DName[2];

		    msg1 = sPPID.IDX[Item_Cnt] + ", " + sPPID.NAME[Item_Cnt] + ", " + sPPID.TEXT[Item_Cnt];
		    msg2 = "PPID_LIST[" + IntToStr(Item_Cnt) + "] : " + msg1;
		    LogEqp->AddLog(msg2);

		    for(int i=0; i<List->Count; i++)
			{
		    	DName[i] = "";
		    }
		    chkCnt = 0;
			Item_Cnt++;
		}
	}

	sPPID.ITEM_CNT = Item_Cnt;
	LogEqp->AddLog("sPPID.ITEM_CNT : " + IntToStr(sPPID.ITEM_CNT) );

    delete List;
	delete stList;
	stList = NULL;

	//List ReSave
    char OutFileName[500] = "";
	FILE *fp_data;
	AnsiString Path = ExtractFilePath(Application->ExeName) + "Data\\PPID_LIST.dat";
	strcpy(OutFileName,Path.c_str());

	fp_data = fopen(OutFileName, "w");

	if(fp_data == NULL) return;

	AnsiString sIdx  = "";
	AnsiString sName = "";
	AnsiString sText = "";

	for(int i=0; i<sPPID.ITEM_CNT; i++ )
	{
		sIdx  = sPPID.IDX[i];
		sName = sPPID.NAME[i];
		sText = sPPID.TEXT[i];

		fprintf(fp_data,"%s,%s,%s\n",sIdx,sName,sText);
	}
	fclose(fp_data);

	LogEqp->AddLog("[TfrmPPID4HeadV2][PPID_LIST_RESAVE] - END");
}
//---------------------------------------------------------------------------
bool TfrmPPID4HeadV2::PPID_FIND(String ppid)
{
	String path = "";
	path = ExtractFilePath(Application->ExeName) + "PPID\\*.xml" ;

	TSearchRec sr;
	int iAttributes = 0;
	iAttributes |= faReadOnly  * true;
	iAttributes |= faHidden    * true;
	iAttributes |= faSysFile   * true;
	iAttributes |= faVolumeID  * true;
	iAttributes |= faDirectory * true;
	iAttributes |= faArchive   * true;
	iAttributes |= faAnyFile   * true;

	if( FindFirst(path, iAttributes, sr) == 0 )
	{
		// Recipe ID = 0~999
		do
		{
			int iExtLength     = ExtractFileExt(sr.Name).Length();
			String sRecipe     = sr.Name.SubString(1,sr.Name.Length()- iExtLength);
			String sRecipe_idx = sRecipe.SubString(0,sRecipe.Pos(",")-1);

			if( ppid == sRecipe_idx )
			{
				FindClose(sr);
				return true;
			}
		}
		while( FindNext(sr) == 0 );
		FindClose(sr);
	}
	return false;
}
//---------------------------------------------------------------------------
int TfrmPPID4HeadV2::SAME_PPID_FIND(String ppid)
{
	int ret=0;
	String path = "";
	path = ExtractFilePath(Application->ExeName) + "PPID\\*.xml" ;

	TSearchRec sr;
	int iAttributes = 0;
	iAttributes |= faReadOnly  * true;
	iAttributes |= faHidden    * true;
	iAttributes |= faSysFile   * true;
	iAttributes |= faVolumeID  * true;
	iAttributes |= faDirectory * true;
	iAttributes |= faArchive   * true;
	iAttributes |= faAnyFile   * true;

	if( FindFirst(path, iAttributes, sr) == 0 )
	{
		// Recipe ID = 0~999
		do
		{
			int iExtLength     = ExtractFileExt(sr.Name).Length();
			String sRecipe     = sr.Name.SubString(1,sr.Name.Length()- iExtLength);
			String sRecipe_idx = sRecipe.SubString(0,sRecipe.Pos(",")-1);

			if( ppid == sRecipe_idx )
			{
				ret++;
			}
		}
		while( FindNext(sr) == 0 );
		FindClose(sr);
	}
	return ret;
}
//---------------------------------------------------------------------------


void __fastcall TfrmPPID4HeadV2::Button1Click(TObject *Sender)
{
	JobDataList->Start("FLContact");
	JobDataList->Start("FRContact");
	JobDataList->Start("RLContact");
	JobDataList->Start("RRContact");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::Button2Click(TObject *Sender)
{
	JobDataList->Start("FLContact");
	JobDataList->Start("FRContact");
	JobDataList->Start("RLContact");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::Button3Click(TObject *Sender)
{
	JobDataList->Start("FLSeparate");
	JobDataList->Start("FRSeparate");
	JobDataList->Start("RLSeparate");
	JobDataList->Start("RRSeparate");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::Button4Click(TObject *Sender)
{
	JobDataList->Start("FRSeparate");
	JobDataList->Start("RLSeparate");
	JobDataList->Start("RRSeparate");
}
//---------------------------------------------------------------------------
// JJangse 20180220 : TopLight Add
void TfrmPPID4HeadV2::LoadTopLight()
{
	gridTopLightValue->ColCount = 4;
	gridTopLightValue->RowCount = 21;
	gridTopLightValue->Cells[0][0] = "No";
	gridTopLightValue->Cells[1][0] = "TL";
	gridTopLightValue->Cells[2][0] = "En";
	gridTopLightValue->Cells[3][0] = "Tester Item";

	gridTopLightValue->ColWidths[0] = 30;
	gridTopLightValue->ColWidths[1] = 120;
	gridTopLightValue->ColWidths[2] = 50;
	gridTopLightValue->ColWidths[3] = 120;

	gridTopLightValue->Cells[1][1] = "";
	gridTopLightValue->Cells[2][1] = "";
	gridTopLightValue->Cells[3][1] = "";
	gridTopLightValue->SetCheckBoxState(2,1,false);


	int Count = PPIDSetup->GetChildCount("DATASECTION|TOPLIGHT") ;

	int index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
		gridTopLightValue->Cells[1][index] =PPIDSetup->GetAttribute("DATASECTION|TOPLIGHT"  , "NO" + IntToStr(index), "Value") ;
		gridTopLightValue->Cells[3][index] =PPIDSetup->GetAttribute("DATASECTION|TOPLIGHT"  , "NO" + IntToStr(index), "Type") ;

		String Check = PPIDSetup->GetAttribute("DATASECTION|TOPLIGHT"  , "NO" + IntToStr(index), "Enable") ;
		if (UpperCase(Check) == "TRUE" )
		{
			gridTopLightValue->SetCheckBoxState(2,index,true);
		}
		else
		{
			gridTopLightValue->SetCheckBoxState(2,index,false);
		}

		index++;
	}
}
//---------------------------------------------------------------------------
// JJangse 20180220 : TopLight Add
void TfrmPPID4HeadV2::SaveTopLight()
{
	for (int i = 1; i < gridTopLightValue->RowCount; i++)
	{
		String TLNo = "NO" + IntToStr(i);
		String Type = "6" + IntToStr(i-1);

		PPIDSetup->SetAttribute("DATASECTION|TOPLIGHT"  , TLNo, "Value",gridTopLightValue->Cells[1][i] ) ;
		PPIDSetup->SetAttribute("DATASECTION|TOPLIGHT"  , TLNo, "Type",gridTopLightValue->Cells[3][i] ) ;
		bool check;

		gridTopLightValue->GetCheckBoxState(2,i,check);

		if (check == true)
		{
			PPIDSetup->SetAttribute("DATASECTION|TOPLIGHT"  , TLNo, "Enable","True" ) ;
			PPIDSetup->SetAttribute("DATASECTION|TOPLIGHT"  , TLNo, "Type",Type ) ;
		}
		else
		{
			PPIDSetup->SetAttribute("DATASECTION|TOPLIGHT"  , TLNo, "Enable","False" ) ;
		}
	}
}
//---------------------------------------------------------------------------


void __fastcall TfrmPPID4HeadV2::gridTopLightValueCanDeleteRow(TObject *Sender, int ARow,
          bool &CanDelete)
{
	CanDelete = false;
}
//---------------------------------------------------------------------------


void __fastcall TfrmPPID4HeadV2::gridTopLightValueCanInsertRow(TObject *Sender, int ARow,
          bool &CanInsert)
{
	CanInsert = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridTopLightValueEditCellDone(TObject *Sender, int ACol,
          int ARow)
{
	if (ARow == 0) return ;
	if (ACol == 2)
	{
		String sTemp = gridTopLightValue->Cells[ACol][ARow];
		if (sTemp == "") return;
		int iTemp = StrToInt(sTemp);
		if (iTemp < 30 || iTemp > 10000)
		{
			gridTopLightValue->Cells[ACol][ARow] = "";
			MessageDlg("Invalid Toplight Value.(30~10000)", mtWarning, TMsgDlgButtons() << mbOK, 0);
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridTopLightValueGetAlignment(TObject *Sender, int ARow,
          int ACol, TAlignment &HAlign, TVAlignment &VAlign)
{
	HAlign = haCenter;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPPID4HeadV2::gridTopLightValueGetEditorType(TObject *Sender, int ACol,
          int ARow, TEditorType &AEditor)
{
	TAdvStringGrid *grid = (TAdvStringGrid *) Sender;

//	if (ACol == 3)
//	{
//		AEditor = edComboList;
//		grid->ClearComboString();
////		grid->Combobox->Items->CommaText = "625,550,450,WHITE";
//		grid->Combobox->Items->CommaText = "WHITE";
//	}
}
//---------------------------------------------------------------------------

