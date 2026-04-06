//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmVisionControl.h"

#include "uAutoVision.h"

#include "uJobDataList.h"
#include "uHWEngineObject.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmVisionControl *frmVisionControl;
//---------------------------------------------------------------------------

__fastcall TfrmVisionControl::TfrmVisionControl(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::FormShow(TObject *Sender)
{
	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
	InitVisionRecipe();
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::FormClose(TObject *Sender,
        TCloseAction &Action)
{
    Action = caFree;
    frmVisionControl = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::btnCloseClick(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::rgrpActionClick(TObject *Sender)
{
    switch(rgrpAction->ItemIndex)
    {
        case 0:
            pnlRecipe->Visible = true;
			pnlRunCount->Caption = "Recipe Name";
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
			cboxVisionRecipe->Visible = true;
			edtEditName->Visible = false;
            break;

		case 1:
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
			pnlRecipe->Visible = false;
			break;

		case 2:
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
			pnlRecipe->Visible = false;
			break;

		case 3:
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
			pnlRecipe->Visible = false;
			break;

		case 4:
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
			pnlRecipe->Visible = false;
			break;

        case 5:
			pnlRecipe->Visible = true;
			pnlRunCount->Caption = "Image Name";
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
			cboxVisionRecipe->Visible = false;
			edtEditName->Visible = true;
			break;

		case 6:
			pnlRecipe->Visible = true;
			pnlRunCount->Caption = "Model Name";
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
			cboxVisionRecipe->Visible = false;
			edtEditName->Visible = true;
			break;


		case 7:
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
			pnlRecipe->Visible = false;
			break;

		case 8:
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
 			pnlRecipe->Visible = false;
			break;

		case 9 :
			pnlRecipe->Visible = true;
			pnlRunCount->Caption = "Recipe Name";
			rgrpSaveType->Visible = true;
			pnlFileName->Visible = true;
			cboxVisionRecipe->Visible = true;
			edtEditName->Visible = false;
			break;

		case 10:
			pnlRecipe->Visible = false;
			rgrpSaveType->Visible = false;
			pnlFileName->Visible = false;
			break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::btnStartClick(TObject *Sender)
{
	switch(rgrpAction->ItemIndex)
    {
        case 0:
            RecipeLoad();
            break;
        case 1:
            AutoFocus();
            break;
        case 2:
            GlassAlignMark();
            break;

        case 3:
            TEGroupSearch();
            break;

        case 4:
            PadSearch();
            break;

        case 5:
			SaveImage();
            break;
        case 6:
            UMSearch();
			break;

		case 7:
			ModelRange();
			break;

		case 8:
			SearchRange();
			break;

		case 9:
			ModelSave();
			break;

		case 10:
			ScreenClear();
			break;

		case 11 :
			BlobImgSave_T();
		break;

		case 12 :
			BlobImgSave_S();
		break;

		case 13 :
			Blob();
		break;
	}
}
//---------------------------------------------------------------------------

void TfrmVisionControl::AutoFocus()
{
    XAxis = "";
    YAxis = "";

	switch( rgrpCamera->ItemIndex )
	{
		case 0:
			JobDataList->Start("FLAutoFocus");
			break;

		case 1:
			JobDataList->Start("FRAutoFocus");
			break;

		case 2:
			JobDataList->Start("RLAutoFocus");
			break;

		case 3:
			JobDataList->Start("RRAutoFocus");
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
            break;
    }
}
//---------------------------------------------------------------------------

void TfrmVisionControl::GlassAlignMark()
{
    switch(rgrpCamera->ItemIndex)
    {
		case 0:
			JobDataList->Start("FLAlignMarkSearch");
			if (rgrpMotion->ItemIndex == 1)
			{
				XAxis = "FRONT_LEFT_HEAD";
				YAxis = "FRONT_GANTRY";
				JobName =  "FLAlignMarkSearch";
				SelCamera = cmrFL;
				tmrMove->Enabled = true;
			}
			break;

		case 1:
			JobDataList->Start("FRAlignMarkSearch");
			if (rgrpMotion->ItemIndex == 1)
			{
				XAxis = "FRONT_RIGHT_HEAD";
				YAxis = "FRONT_GANTRY";
				JobName =  "FRAlignMarkSearch";
				SelCamera = cmrFR;
				tmrMove->Enabled = true;
			}
			break;

		case 2:
			JobDataList->Start("RLAlignMarkSearch");
			if (rgrpMotion->ItemIndex == 1)
			{
				XAxis = "REAR_LEFT_HEAD";
				YAxis = "REAR_GANTRY";
				JobName =  "RLAlignMarkSearch";
				SelCamera = cmrRL;
				tmrMove->Enabled = true;
			}
			break;

		case 3:
			JobDataList->Start("RRAlignMarkSearch");
			if (rgrpMotion->ItemIndex == 1)
			{
				XAxis = "REAR_RIGHT_HEAD";
				YAxis = "REAR_GANTRY";
				JobName =  "RRAlignMarkSearch";
				SelCamera = cmrRR;
				tmrMove->Enabled = true;
			}
            break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
	}
}
//---------------------------------------------------------------------------

void TfrmVisionControl::TEGroupSearch()
{
    switch(rgrpCamera->ItemIndex)
    {
        case 0 :
			JobDataList->Start("FLGroupSearch");
			if (rgrpMotion->ItemIndex == 1)
			{
				XAxis = "FRONT_LEFT_HEAD";
				YAxis = "FRONT_GANTRY";
				JobName =  "FLGroupSearch";
				SelCamera = cmrFL;
				tmrMove->Enabled = true;
			}
			break;

		case 1 :
			JobDataList->Start("FRGroupSearch");
			if (rgrpMotion->ItemIndex == 1)
			{
				XAxis = "FRONT_RIGHT_HEAD";
				YAxis = "FRONT_GANTRY";
				JobName =  "FRGroupSearch";
				SelCamera = cmrFR;
				tmrMove->Enabled = true;
			}
			break;

		case 2 :
			JobDataList->Start("RLGroupSearch");
			if (rgrpMotion->ItemIndex == 1)
			{
				XAxis = "REAR_LEFT_HEAD";
				YAxis = "REAR_GANTRY";
				JobName =  "RLGroupSearch";
				SelCamera = cmrRL;
				tmrMove->Enabled = true;
			}
			break;

		case 3 :
			JobDataList->Start("RRGroupSearch");
			if (rgrpMotion->ItemIndex == 1)
			{
				XAxis = "REAR_RIGHT_HEAD";
				YAxis = "REAR_GANTRY";
				JobName =  "RRGroupSearch";
				SelCamera = cmrRR;
				tmrMove->Enabled = true;
			}
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
            break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::tmrMoveTimer(TObject *Sender)
{
    if (rgrpMotion->ItemIndex == 0)
    {
        tmrMove->Enabled = false;
    }

    if (JobName == "" || XAxis == "" || YAxis == "")
    {
        tmrMove->Enabled = false;
    }

    if (JobDataList->GetState(JobName) == vmsError )
    {
        tmrMove->Enabled = false;
        return;
    }

    if (JobDataList->GetState(JobName) == vmsNone )
    {
        HWEngine->Move[XAxis] = HWEngine->ReadLP[XAxis] + AutoVision->XPos[SelCamera] ;
        HWEngine->Move[YAxis] = HWEngine->ReadLP[YAxis] + AutoVision->YPos[SelCamera] ;
        tmrMove->Enabled = false;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::tbarDataIlluminatorChange(TObject *Sender)
{
    int nBright = tbarDataIlluminator->Position;
	edtFL->Text = IntToStr(nBright);
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::tbarGateIlluminatorChange(TObject *Sender)
{
	int nBright = tbarGateIlluminator->Position;
    edtFC->Text = IntToStr(nBright);
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::tbarPixelIlluminatorChange(TObject *Sender)
{
    int nBright = tbarPixelIlluminator->Position;
	edtFR->Text = IntToStr(nBright);
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::tbarTEGIlluminatorChange(TObject *Sender)
{
    int nBright = tbarTEGIlluminator->Position;
	edtRL->Text = IntToStr(nBright);
}
//---------------------------------------------------------------------------

void TfrmVisionControl::PadSearch()
{
    switch(rgrpCamera->ItemIndex)
    {
        case 0 :
			JobDataList->Start("FLPadSearch");
			break;

		case 1 :
			JobDataList->Start("FRPadSearch");
			break;

		case 2 :
			JobDataList->Start("RLPadSearch");
			break;

		case 3 :
			JobDataList->Start("RRPadSearch");
			break;

        default   :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
    }
}
//---------------------------------------------------------------------------

void TfrmVisionControl::RecipeLoad()
{
	if (JobDataList->GetState("RecipeLoad") != jbsRun)
	{
		JobDataList->Variable["RecipeLoad"]["Name"] = cboxVisionRecipe->Text;
		JobDataList->Start("RecipeLoad");
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::sbtnFLTegBrightClick(TObject *Sender)
{
	int Value  = edtFL->Text.ToInt();
	JobDataList->Variable["FLIlluminator"]["VALUE"] = Value;
	JobDataList->Start("FLIlluminator");
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::SpeedButton1Click(TObject *Sender)
{
	JobDataList->Variable["C5Illuminator"]["VALUE"] = edtFC->Text.ToInt();
	JobDataList->Start("C5Illuminator");
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::SpeedButton2Click(TObject *Sender)
{
	JobDataList->Variable["FRIlluminator"]["VALUE"] = edtFR->Text.ToInt();
	JobDataList->Start("FRIlluminator");
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::SpeedButton3Click(TObject *Sender)
{
	JobDataList->Variable["RLIlluminator"]["VALUE"] = edtRL->Text.ToInt();
	JobDataList->Start("RLIlluminator");
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::SpeedButton7Click(TObject *Sender)
{
	JobDataList->Variable["C6Illuminator"]["VALUE"] = edtRC->Text.ToInt();
	JobDataList->Start("C6Illuminator");
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::tbarC5IlluminatorChange(TObject *Sender)
{
	int nBright = tbarC5Illuminator->Position;
	edtRC->Text = IntToStr(nBright);
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::tbarC6IlluminatorChange(TObject *Sender)
{
	int nBright = tbarC6Illuminator->Position;
	edtRR->Text = IntToStr(nBright);
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::tbarC7IlluminatorChange(TObject *Sender)
{
    int nBright = tbarC7Illuminator->Position;
	edtC7->Text = IntToStr(nBright);
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::tbarC8IlluminatorChange(TObject *Sender)
{
    int nBright = tbarC8Illuminator->Position;
	edtC8->Text = IntToStr(nBright);
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::SpeedButton6Click(TObject *Sender)
{
	JobDataList->Variable["RRIlluminator"]["VALUE"] = edtRR->Text.ToInt();
	JobDataList->Start("RRIlluminator");
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::SpeedButton5Click(TObject *Sender)
{
	JobDataList->Variable["C7Illuminator"]["VALUE"] = edtC7->Text.ToInt();
	JobDataList->Start("C7Illuminator");
}
//---------------------------------------------------------------------------

void __fastcall TfrmVisionControl::SpeedButton4Click(TObject *Sender)
{
    JobDataList->Variable["C8Illuminator"]["VALUE"] = edtC8->Text.ToInt();
    JobDataList->Start("C8Illuminator");
}
//---------------------------------------------------------------------------

void TfrmVisionControl::SaveImage()
{
    switch(rgrpCamera->ItemIndex)
    {
		case 0:
			JobDataList->Variable["FLSaveImage"]["IMGNAME"] = edtEditName->Text;
			JobDataList->Start("FLSaveImage");
			break;

		case 1:
			JobDataList->Variable["FRSaveImage"]["IMGNAME"] = edtEditName->Text;
			JobDataList->Start("FRSaveImage");
			break;

		case 2:
			JobDataList->Variable["RLSaveImage"]["IMGNAME"] = edtEditName->Text;
			JobDataList->Start("RLSaveImage");
			break;

		case 3:
			JobDataList->Variable["RRSaveImage"]["IMGNAME"] = edtEditName->Text;
			JobDataList->Start("RRSaveImage");
			break;

		default:
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
    }
}
//---------------------------------------------------------------------------

void TfrmVisionControl::UMSearch()
{
    switch(rgrpCamera->ItemIndex)
    {
		case 0:
			JobDataList->Variable["FLUMSearch"]["UMNAME"] = edtEditName->Text;
			JobDataList->Start("FLUMSearch");
			break;

		case 1:
			JobDataList->Variable["FRUMSearch"]["UMNAME"] = edtEditName->Text;
			JobDataList->Start("FRUMSearch");
			break;

		case 2:
			JobDataList->Variable["RLUMSearch"]["UMNAME"] = edtEditName->Text;
			JobDataList->Start("RLUMSearch");
			break;

		case 3:
			JobDataList->Variable["RRUMSearch"]["UMNAME"] = edtEditName->Text;
			JobDataList->Start("RRUMSearch");
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
    }
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.18 : Model Range & Search Range
void TfrmVisionControl::ModelRange()
{
    switch(rgrpCamera->ItemIndex)
	{
		case 0:
			JobDataList->Start("FLModelRange");
			break;

		case 1:
			JobDataList->Start("FRModelRange");
			break;

		case 2:
			JobDataList->Start("RLModelRange");
			break;

		case 3:
			JobDataList->Start("RRModelRange");
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.18 : Model Range & Search Range
void TfrmVisionControl::SearchRange()
{
    switch(rgrpCamera->ItemIndex)
	{
		case 0:
			JobDataList->Start("FLSearchRange");
			break;

		case 1:
			JobDataList->Start("FRSearchRange");
			break;

		case 2:
			JobDataList->Start("RLSearchRange");
			break;

		case 3:
			JobDataList->Start("RRSearchRange");
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
	}
}
//---------------------------------------------------------------------------

void TfrmVisionControl::ScreenClear()
{
    switch(rgrpCamera->ItemIndex)
	{
		case 0:
			JobDataList->Start("FLSrceenClear");
			break;

		case 1:
			JobDataList->Start("FRSrceenClear");
			break;

		case 2:
			JobDataList->Start("RLSrceenClear");
			break;

		case 3:
			JobDataList->Start("RRSrceenClear");
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
	}
}
//---------------------------------------------------------------------------

void TfrmVisionControl::ModelSave()
{
	String sType = "";
	switch(rgrpCamera->ItemIndex)
	{
		case 0:
			sType = rgrpSaveType->Items->Strings[rgrpSaveType->ItemIndex];
			JobDataList->Variable["FLModelSave"]["RECIPE_NAME"] = cboxVisionRecipe->Text;
			JobDataList->Variable["FLModelSave"]["TYPE"] = sType;
			JobDataList->Variable["FLModelSave"]["FILE"] = edtFileName->Text;
			JobDataList->Start("FLModelSave");
			break;

		case 1:
			sType = rgrpSaveType->Items->Strings[rgrpSaveType->ItemIndex];
			JobDataList->Variable["FRModelSave"]["RECIPE_NAME"] = cboxVisionRecipe->Text;
			JobDataList->Variable["FRModelSave"]["TYPE"] = sType;
			JobDataList->Variable["FRModelSave"]["FILE"] = edtFileName->Text;
			JobDataList->Start("FRModelSave");
			break;

		case 2:
			sType = rgrpSaveType->Items->Strings[rgrpSaveType->ItemIndex];
			JobDataList->Variable["RLModelSave"]["RECIPE_NAME"] = cboxVisionRecipe->Text;
			JobDataList->Variable["RLModelSave"]["TYPE"] = sType;
			JobDataList->Variable["RLModelSave"]["FILE"] = edtFileName->Text;
			JobDataList->Start("RLModelSave");
			break;

		case 3:
			sType = rgrpSaveType->Items->Strings[rgrpSaveType->ItemIndex];
			JobDataList->Variable["RRModelSave"]["RECIPE_NAME"] = cboxVisionRecipe->Text;
			JobDataList->Variable["RRModelSave"]["TYPE"] = sType;
			JobDataList->Variable["RRModelSave"]["FILE"] = edtFileName->Text;
			JobDataList->Start("RRModelSave");
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
	}
}
//---------------------------------------------------------------------------

// Kevin add : Vision Recipe Selection
void TfrmVisionControl::InitVisionRecipe()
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

void TfrmVisionControl::BlobImgSave_T()
{
    switch(rgrpCamera->ItemIndex)
	{
		case 0:
			JobDataList->Variable["FLSaveImageB"]["TYPE"] = "T";
			JobDataList->Start("FLSaveImageB");
			break;

		case 1:
			JobDataList->Variable["FRSaveImageB"]["TYPE"] = "T";
			JobDataList->Start("FRSaveImageB");
			break;

		case 2:
			JobDataList->Variable["RLSaveImageB"]["TYPE"] = "T";
			JobDataList->Start("RLSaveImageB");
			break;

		case 3:
			JobDataList->Variable["RRSaveImageB"]["TYPE"] = "T";
			JobDataList->Start("RRSaveImageB");
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
	}

}
void TfrmVisionControl::BlobImgSave_S()
{
    switch(rgrpCamera->ItemIndex)
	{
		case 0:
			JobDataList->Variable["FLSaveImageB"]["TYPE"] = "S";
			JobDataList->Start("FLSaveImageB");
			break;

		case 1:
			JobDataList->Variable["FRSaveImageB"]["TYPE"] = "S";
			JobDataList->Start("FRSaveImageB");
			break;

		case 2:
			JobDataList->Variable["RLSaveImageB"]["TYPE"] = "S";
			JobDataList->Start("RLSaveImageB");
			break;

		case 3:
			JobDataList->Variable["RRSaveImageB"]["TYPE"] = "S";
			JobDataList->Start("RRSaveImageB");
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
	}
}
void TfrmVisionControl::Blob()
{
    switch(rgrpCamera->ItemIndex)
	{
		case 0:
			JobDataList->Start("FLSetBlobImage");
			break;

		case 1:
			JobDataList->Start("FRSetBlobImage");
			break;

		case 2:
			JobDataList->Start("RLSetBlobImage");
			break;

		case 3:
			JobDataList->Start("RRSetBlobImage");
			break;

		default :
			MessageDlg("Invalid Camera", mtError, TMsgDlgButtons() << mbOK, 0);
			break;
	}
}













