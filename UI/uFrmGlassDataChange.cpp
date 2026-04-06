//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmGlassDataChange.h"

#include "uDMCIMComm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TFrmGlassDataChange *FrmGlassDataChange;
//---------------------------------------------------------------------------
__fastcall TFrmGlassDataChange::TFrmGlassDataChange(TComponent* Owner)
	: TForm(Owner)
{
	adsGlassData->Clear();
}
//---------------------------------------------------------------------------

void __fastcall TFrmGlassDataChange::btnCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmGlassDataChange::FormShow(TObject *Sender)
{
	LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TFrmGlassDataChange::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action             = caFree;
	FrmGlassDataChange = NULL;
}
//---------------------------------------------------------------------------

void TFrmGlassDataChange::LoadData()
{
	DMCIMComm->LoadGlassData();
	adsGlassData->Clear();
	adsGlassData->RowCount = DMCIMComm->GetGlassDataCount() + 1;

	adsGlassData->Cells[0][0] = "PARAMETER NAME";
	adsGlassData->Cells[1][0] = "PARAMETER VALUE";

	for( int iRow = 1; iRow < adsGlassData->RowCount; iRow++ )
	{
		String sItemName = DMCIMComm->GetItemName(iRow-1);
		adsGlassData->Cells[0][iRow] = sItemName;
		adsGlassData->Cells[1][iRow] = DMCIMComm->GlassData[sItemName];
	}
}
//---------------------------------------------------------------------------

void TFrmGlassDataChange::SaveData()
{
	bool bDiff = false;

	String sGlassData = "";

	for( int iRow = 1; iRow < adsGlassData->RowCount; iRow++ )
	{
		String sItemName = adsGlassData->Cells[0][iRow];
		sGlassData = sGlassData +  adsGlassData->Cells[1][iRow] + ",";
		if( sItemName == "PPID" && DMCIMComm->GlassData[sItemName] != adsGlassData->Cells[1][iRow] )
		{
			bDiff = true;
		}
		DMCIMComm->GlassData[sItemName] = adsGlassData->Cells[1][iRow];

	}

	sGlassData = sGlassData.SubString(1,sGlassData.Length()-1);
	//DMCIMComm->FireEvent("JOB_DATA_CHANGE_REPORT","O",sGlassData);	// 180402 fixed james

	if( bDiff ) DMCIMComm->FireEvent("CURRENT_RECIPE_CHANGE",DMCIMComm->GlassData["PPID"],DMCIMComm->GlassData["PPID"]);
}
//---------------------------------------------------------------------------

void __fastcall TFrmGlassDataChange::btnLoadClick(TObject *Sender)
{
	LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TFrmGlassDataChange::btnSaveClick(TObject *Sender)
{
	int iRet = MessageDlg("Do you want to save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);	
	if( iRet != mrYes ) return;

	SaveData();
}
//---------------------------------------------------------------------------

