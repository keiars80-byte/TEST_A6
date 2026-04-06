//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmJobControl.h"

#include "uJobDataList.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TFrmJobControl *FrmJobControl;
//---------------------------------------------------------------------------
__fastcall TFrmJobControl::TFrmJobControl(TComponent* Owner, String JobName)
	: TForm(Owner)
{
	FJobName = JobName;

	FJob = JobDataList->Find(FJobName);
}
//---------------------------------------------------------------------------

void TFrmJobControl::IntGrid(String sJobName)
{
	if( FJob == NULL ) return;

	TStringList* stList = new TStringList;

	FJob->GetVarList(stList);

	adsGrid->ColCount  = 2;
	adsGrid->FixedRows = 1;
	adsGrid->FixedCols = 1;

	adsGrid->ColWidths[0]   = 100;
	adsGrid->ColWidths[1]   = 100;

	adsGrid->Cells[0][0] = "Variable Name";
	adsGrid->Cells[1][0] = "Value";

	if( stList->Count < 1 )
	{
		adsGrid->RowCount = 2;
	}
	else if( stList->Count < 2 )
	{
		int row = 1;
		adsGrid->RowCount = 2;
		adsGrid->Cells[0][1] = stList->Strings[row-1];
		adsGrid->Cells[1][1] = FJob->Variable[stList->Strings[row-1]];
	}
	else
	{
		adsGrid->RowCount  = stList->Count + 1;
		for( int row = 1; row < adsGrid->RowCount; row++ )
		{
			adsGrid->Cells[0][row] = stList->Strings[row-1];
			adsGrid->Cells[1][row] = FJob->Variable[stList->Strings[row-1]];
		}
	}

	delete stList;
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobControl::FormShow(TObject *Sender)
{
	if( FJob == NULL ) return;

	IntGrid(FJobName);

	lbeJobName->Text = FJobName;
	lbeJobSeq->Text  = FJob->Seq;

	int ste = FJob->State();
	switch(ste)
	{
		case jbsRun:
			cmbJobState->ItemIndex = 1;
			break;
		case jbsPause:
			cmbJobState->ItemIndex = 3;
			break;
		case jbsError:
			cmbJobState->ItemIndex = 2;
			break;
		case jbsNone:
			cmbJobState->ItemIndex = 0;
			break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobControl::FormClose(TObject *Sender, TCloseAction &Action)
{
	FJob = NULL;

	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobControl::sbtnSetStateClick(TObject *Sender)
{
	if( FJob == NULL ) return;

    switch(cmbJobState->ItemIndex)
    {
        case 0 :
			FJob->Stop();
			break;
		case 1 :
			FJob->Start();
			break;
        case 2 :
			FJob->Error();
            break;
        case 3 :
			FJob->Pause();
			break;
        case 4 :
			FJob->Resume();
			break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobControl::sbtnSetSeqClick(TObject *Sender)
{
	if( FJob == NULL ) return;

	FJob->Seq = lbeJobSeq->Text.ToInt();
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobControl::sbtnCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobControl::sbtnSetVaribleClick(TObject *Sender)
{
	if( FJob == NULL ) return;

	if( adsGrid->Cells[0][1] == "" ) return;

	for( int row = 1; row < adsGrid->RowCount; row++ )
	{
		FJob->Variable[adsGrid->Cells[0][row]] = adsGrid->Cells[1][row];
	}
}
//---------------------------------------------------------------------------
