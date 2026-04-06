//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmStageRoughness.h"
#include "uHWEngineObject.h"

#include "uAutoVision.h"

#include <inifiles.hpp>   // INI Files
#include <memory>         // INI Files

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TFrmStageRough *FrmStageRough;
//---------------------------------------------------------------------------
__fastcall TFrmStageRough::TFrmStageRough(TComponent* Owner)
	: TForm(Owner)
{
	m_iSelectCell = 1;
	m_pListLinear = new TStringList;
}
//---------------------------------------------------------------------------
void __fastcall TFrmStageRough::FormShow(TObject *Sender)
{
	InitList();
	LoadInfo(0);

	tmrStageRoughness->Enabled = true;
}
//---------------------------------------------------------------------------
void __fastcall TFrmStageRough::rgUseHeadClick(TObject *Sender)
{
	int iHead = rgUseHead->ItemIndex;
	LoadInfo(iHead);
	UpdateList(iHead);
}
//---------------------------------------------------------------------------
void __fastcall TFrmStageRough::btnSetCameraPositionClick(TObject *Sender)
{
	SetCameraPosition(rgUseHead->ItemIndex);
}
//---------------------------------------------------------------------------
void TFrmStageRough::SetCameraPosition(int iHead)
{
	String sMotorName;

	if( iHead == 0 ) sMotorName = "FRONT_LEFT_CAMERA";
	if( iHead == 1 ) sMotorName = "FRONT_RIGHT_CAMERA";
	if( iHead == 2 ) sMotorName = "REAR_LEFT_CAMERA";
	if( iHead == 3 ) sMotorName = "REAR_RIGHT_CAMERA";

	edtCameraPos->Text = FormatFloat("################0.0", HWEngine->ReadLP[sMotorName] );
}
//---------------------------------------------------------------------------
void __fastcall TFrmStageRough::btnClearClick(TObject *Sender)
{
	edtCameraStep->Text = "0";
}
//---------------------------------------------------------------------------
void __fastcall TFrmStageRough::btnAddClick(TObject *Sender)
{
	adsPositionList->RowCount = adsPositionList->RowCount + 1 ;
}
//---------------------------------------------------------------------------
void __fastcall TFrmStageRough::btnSetLinearPositionClick(TObject *Sender)
{
	SetLinearPosition(rgUseHead->ItemIndex);
}
void TFrmStageRough::SetLinearPosition(int iHead)
{
	String sMotorName_X, sMotorName_Y;

	if( iHead == 0 ) { sMotorName_X = "FRONT_LEFT_HEAD";    sMotorName_Y = "FRONT_GANTRY"; }
	if( iHead == 1 ) { sMotorName_X = "FRONT_RIGHT_HEAD";   sMotorName_Y = "FRONT_GANTRY"; }
	if( iHead == 2 ) { sMotorName_X = "REAR_LEFT_HEAD";     sMotorName_Y = "REAR_GANTRY"; }
	if( iHead == 3 ) { sMotorName_X = "REAR_RIGHT_HEAD";    sMotorName_Y = "REAR_GANTRY"; }

	adsPositionList->Cells[1][m_iSelectCell] = FormatFloat("################0.0", HWEngine->ReadLP[sMotorName_X   ] );
	adsPositionList->Cells[2][m_iSelectCell] = FormatFloat("################0.0", HWEngine->ReadLP[sMotorName_Y   ] );
}
//---------------------------------------------------------------------------
void __fastcall TFrmStageRough::adsPositionListSelectCell(TObject *Sender, int ACol,
          int ARow, bool &CanSelect)
{
//	m_iSelectCell = ACol;
}

//---------------------------------------------------------------------------
void __fastcall TFrmStageRough::btnSaveListClick(TObject *Sender)
{
	SaveInfo(rgUseHead->ItemIndex);
}

//---------------------------------------------------------------------------
void __fastcall TFrmStageRough::btnRoughCheckClick(TObject *Sender)
{
	String sValue;
	m_pListLinear->Clear();
	for(int i=0;i<adsPositionList->RowCount; i++)
	{
		sValue = adsPositionList->Cells[1][i+1] + "," + adsPositionList->Cells[2][i+1];
		if( sValue != ",")
		{
			m_pListLinear->Add(sValue);
		}
    }

	s_RoughnessParam.pLstCheckPosition = m_pListLinear;

	JobDataList->Variable["StageRoughnessCheck"]["Head"]  = IntToStr(rgUseHead->ItemIndex);
	JobDataList->Variable["StageRoughnessCheck"]["Step"]  = edtCameraStep->Text;
	JobDataList->Variable["StageRoughnessCheck"]["Ready"] = edtCameraPos->Text;
	JobDataList->Start("StageRoughnessCheck");
}

//---------------------------------------------------------------------------
void TFrmStageRough::InitList()
{
	adsPositionList->ClearAll();

	adsPositionList->ColCount = 4;
	adsPositionList->ColWidths[0] = 50;

	adsPositionList->Cells[0][0] = "Index";
	adsPositionList->Cells[1][0] = "Position X ";
	adsPositionList->Cells[2][0] = "Position Y ";
	adsPositionList->Cells[3][0] = "Camera Pos ";

	for( int i=0; i<adsPositionList->RowCount; i++)
	{
		adsPositionList->Cells[0][i+1] = IntToStr(i+1);
	}
}

void TFrmStageRough::UpdateList(int iHead)
{
	for( int i=0; i<adsPositionList->RowCount; i++)
	{
		adsPositionList->Cells[0][i+1] = IntToStr(i+1);
	}

	LoadInfo( iHead );
}
void TFrmStageRough::LoadInfo(int iHead)
{
	String sCameraPos;
	String sCameraStep;

	String sSection_Pos, sSection_Step;
	String sSectionLinearX, sSectionLinearY;

	String x, y;

	if( iHead == 0 ) { sSection_Pos = "Position_FL_Camera"; sSection_Step = "Step_FL"; sSectionLinearX = "FL_LinearX_"; sSectionLinearY = "FL_LinearY_"; }
	if( iHead == 1 ) { sSection_Pos = "Position_FR_Camera"; sSection_Step = "Step_FR"; sSectionLinearX = "FR_LinearX_"; sSectionLinearY = "FR_LinearY_"; }
	if( iHead == 2 ) { sSection_Pos = "Position_RL_Camera"; sSection_Step = "Step_RL"; sSectionLinearX = "RL_LinearX_"; sSectionLinearY = "RL_LinearY_"; }
	if( iHead == 3 ) { sSection_Pos = "Position_RR_Camera"; sSection_Step = "Step_RR"; sSectionLinearX = "RR_LinearX_"; sSectionLinearY = "RR_LinearY_"; }


	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "StageRoughness.ini";

	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	sCameraPos       =  iniF->ReadInteger ("Camera" , sSection_Pos      , 0    );
	sCameraStep      =  iniF->ReadInteger ("Camera" , sSection_Step     , 0     );

	edtCameraPos->Text = sCameraPos;
	edtCameraStep->Text = sCameraStep;

	for( int i=0; i<adsPositionList->RowCount; i++ )
	{
		String sSectionTemp = sSectionLinearX;
		sSectionTemp = sSectionTemp + IntToStr(i+1);
		x = iniF->ReadString ("Linear" , sSectionTemp      , ""    );
		adsPositionList->Cells[1][i+1] = x;

		sSectionTemp = sSectionLinearY;
		sSectionTemp = sSectionTemp + IntToStr(i+1);
		y = iniF->ReadString ("Linear" , sSectionTemp      , ""    );
		adsPositionList->Cells[2][i+1] = y;
	}

}

//---------------------------------------------------------------------------
void TFrmStageRough::SaveInfo(int iHead)
{
	String sCameraPos;
	String sCameraStep;

	String sSection_Pos, sSection_Step;
	String sSectionLinearX, sSectionLinearY;

	if( iHead == 0 ) { sSection_Pos = "Position_FL_Camera"; sSection_Step = "Step_FL"; sSectionLinearX = "FL_LinearX_"; sSectionLinearY = "FL_LinearY_"; }
	if( iHead == 1 ) { sSection_Pos = "Position_FR_Camera"; sSection_Step = "Step_FR"; sSectionLinearX = "FR_LinearX_"; sSectionLinearY = "FR_LinearY_"; }
	if( iHead == 2 ) { sSection_Pos = "Position_RL_Camera"; sSection_Step = "Step_RL"; sSectionLinearX = "RL_LinearX_"; sSectionLinearY = "RL_LinearY_"; }
	if( iHead == 3 ) { sSection_Pos = "Position_RR_Camera"; sSection_Step = "Step_RR"; sSectionLinearX = "RR_LinearX_"; sSectionLinearY = "RR_LinearY_"; }

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "StageRoughness.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	iniF->WriteString ("Camera" , sSection_Pos      , edtCameraPos->Text    );
	iniF->WriteString("Camera" , sSection_Step     , edtCameraStep->Text     );

    for( int i=0; i<adsPositionList->RowCount; i++ )
	{
		if( adsPositionList->Cells[1][i+1] != "" )
		{
			String sSectionTemp = sSectionLinearX;
			sSectionTemp = sSectionTemp + IntToStr(i+1);
			iniF->WriteString ("Linear" , sSectionTemp      , adsPositionList->Cells[1][i+1]    );
		}
		if( adsPositionList->Cells[2][i+1] != "" )
		{
			String sSectionTemp = sSectionLinearY;
			sSectionTemp = sSectionTemp + IntToStr(i+1);
			iniF->WriteString ("Linear" , sSectionTemp      , adsPositionList->Cells[2][i+1]    );
		}
	}
}

void __fastcall TFrmStageRough::adsPositionListClickCell(TObject *Sender, int ARow,
          int ACol)
{
	m_iSelectCell = ARow;
}
//---------------------------------------------------------------------------

void __fastcall TFrmStageRough::btnCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmStageRough::tmrStageRoughnessTimer(TObject *Sender)
{
	tmrStageRoughness->Enabled = false;

//	if( s_RoughnessParam.bCameraPosChk == true)
	if(s_RoughnessParam.iCheckCount > 0)
	{
		adsPositionList->Cells[3][s_RoughnessParam.iCheckCount] = s_RoughnessParam.sCameraPos;
	}

	tmrStageRoughness->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmStageRough::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	FrmStageRough = NULL;
}
//---------------------------------------------------------------------------

