//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmFDCListViewer.h"

#include <memory>
#include <IniFiles.hpp>
#include "HSL.H"
#include "uFrmEtcStatus.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TFrmFDCList *FrmFDCList;
//---------------------------------------------------------------------------

__fastcall TFrmFDCList::TFrmFDCList(TComponent* Owner)
	: TForm(Owner)
{
	LstFDC = new TThreadList;

	gridFDCList->ColCount = 8;

	gridFDCList->Cells[0][0] = "No";
	gridFDCList->Cells[1][0] = "ID";
	gridFDCList->Cells[2][0] = "Name";
	gridFDCList->Cells[3][0] = "Value";
	gridFDCList->Cells[4][0] = "Low";
	gridFDCList->Cells[5][0] = "High";
	gridFDCList->Cells[6][0] = "Count";
	gridFDCList->AddCheckBox(7,0, false, false);

	gridFDCList->ColWidths[0] = 30;
	gridFDCList->ColWidths[1] = 50;
	gridFDCList->ColWidths[2] = 250;
	gridFDCList->ColWidths[3] = 50;
	gridFDCList->ColWidths[4] = 50;
	gridFDCList->ColWidths[5] = 50;
	gridFDCList->ColWidths[6] = 50;
	gridFDCList->ColWidths[7] = 30;

	gridFDCList->AddCheckBoxColumn(7,false, false);
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::FormClose(TObject *Sender, TCloseAction &Action)
{
	if( NULL != LstFDC )
	{
		LstFDC->Clear();
		delete LstFDC;
		LstFDC = NULL;
	}

	Action = caFree;
	FrmFDCList= NULL;
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::btnClsoeClick(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::FormShow(TObject *Sender)
{
	LoadData();
	LoadViewData();
	ReadInfo();
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::btnLoadClick(TObject *Sender)
{
	LoadData();
	LoadViewData();
	ReadInfo();
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::btnSaveClick(TObject *Sender)
{
	int ret = MessageDlg("FDC 정보를 Save하시겠습니까?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	SaveData();
	LoadData();
	LoadViewData();

	WriteInfo();
	ReadInfo();

}
//---------------------------------------------------------------------------

void TFrmFDCList::LoadData()
{
    ClearFDCData();
	TList *tmpList = LstFDC->LockList();
    try
	{
		String Path = ExtractFilePath(Application->ExeName);
		Path = Path + "ini\\FDC\\" + "FDCList.lst";

		if( !FileExists(Path) ) return;

		std::auto_ptr <TStringList > stList(new TStringList);

		TStringList* sSubList = new TStringList;
		sSubList->StrictDelimiter = true;
		sSubList->Delimiter = ',';
		sSubList->Clear();

		stList->LoadFromFile(Path);

		ListCnt = 0; //FDC List 개수

		for( int i = 1; i < stList->Count; i++ )
		{
			if( Trim(stList->Strings[i]) == "" ) continue; // Data가 빈공간은 패스 ~

			sSubList->DelimitedText = Trim(stList->Strings[i]);

			_FDCData* tmpFDC = new _FDCData;

			tmpFDC->Number 	= sSubList->Strings[0];
			tmpFDC->ID	   	= sSubList->Strings[1];
			tmpFDC->Name    = sSubList->Strings[2];
			tmpFDC->Value	= sSubList->Strings[3];
			tmpFDC->LowRange= sSubList->Strings[4];
			tmpFDC->HighRange=sSubList->Strings[5];
			tmpFDC->Count	= sSubList->Strings[6];
			tmpFDC->Enable  = sSubList->Strings[7];

			tmpList->Add(tmpFDC);
			ListCnt++;
		}
		if( NULL != sSubList )
		{
			sSubList->Clear();
			delete sSubList;
			sSubList = NULL;
		}
	}
	__finally
	{
		LstFDC->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TFrmFDCList::ClearFDCData()
{
	TList *tmpList = LstFDC->LockList() ;

	try
	{
		_FDCData* tmpFDC = NULL;
		for (int i = 0; i < tmpList->Count ; i++)
		{
			tmpFDC = (_FDCData *) tmpList->Items[i] ;
			{
				if( NULL != tmpFDC )
				{
					delete tmpFDC;
					tmpFDC = NULL;
				}
			}
		}

		tmpList->Clear();
	}
	__finally
	{
		LstFDC->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TFrmFDCList::LoadViewData()
{
	TList *tmpList = LstFDC->LockList() ;

	gridFDCList->RowCount = 1;

	try
	{
		_FDCData* tmpFDC;

		for(int i = 0; i< tmpList->Count ; i++)
		{
			tmpFDC = (_FDCData*) tmpList->Items[i];

			gridFDCList->RowCount += 1;

			gridFDCList->Cells[0][i+1] = tmpFDC->Number;
			gridFDCList->Cells[1][i+1] = tmpFDC->ID;
			gridFDCList->Cells[2][i+1] = tmpFDC->Name;
			gridFDCList->Cells[3][i+1] = tmpFDC->Value;
			gridFDCList->Cells[4][i+1] = tmpFDC->LowRange;
			gridFDCList->Cells[5][i+1] = tmpFDC->HighRange;
			gridFDCList->Cells[6][i+1] = tmpFDC->Count;

			if (gridFDCList->HasCheckBox(7, i+1) == false) {
			gridFDCList->AddCheckBox(7, i+1, false, false);	}

			if(tmpFDC->Enable == "TRUE")
			{
				gridFDCList->SetCheckBoxState(7,i+1,true);
			}
			else
			{
				gridFDCList->SetCheckBoxState(7,i+1,false);
			}
		}
		if( NULL != tmpFDC )
		{
			delete tmpFDC;
			tmpFDC = NULL;
		}
	}
	__finally
	{
		LstFDC->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TFrmFDCList::SaveData()
{
	int ret = -1;
	int idx;

	bool chk;

	String sFileName = "";
	String sDir 		 = "";
	String sRoot		 = "";
	String sData		 = "";

	sFileName = "FDCList.lst";

	sDir = ExtractFilePath(Application->ExeName) + "ini\\FDC\\";
	if( !DirectoryExists(sDir) )
	{
		ForceDirectories(sDir);
	}

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "ini\\FDC\\" + "FDCList.lst";

	TStringList *stList = NULL;

	if(FileExists(Path) == true)
	{
		stList = new TStringList;
		stList->Clear();

		stList->Add("NO,ID,Name,Value,Low,High,Count,Enable");

		for(int nRow =1; nRow <= gridFDCList->RowCount-1; nRow++)
		{
			sData = 		gridFDCList->Cells[0][nRow]	+	",";     //Number
			sData = sData + gridFDCList->Cells[1][nRow] +	",";     //ID
			sData = sData + gridFDCList->Cells[2][nRow] +	",";     //Name
			sData = sData + gridFDCList->Cells[3][nRow] +	",";     //Value
			sData = sData + gridFDCList->Cells[4][nRow] +	",";     //LowRange
			sData = sData + gridFDCList->Cells[5][nRow] +	",";     //HighRange
			sData = sData + gridFDCList->Cells[6][nRow] +	",";     //Count
            gridFDCList->GetCheckBoxState(7,nRow,chk);
			if(chk == true )    sData = sData + "TRUE,";             //Enable
			else				sData = sData + "FALSE,";

			stList->Add(sData);
		}

		stList->SaveToFile(Path);
		if( NULL != stList )
		{
			stList->Clear();
			delete stList;
			stList = NULL;
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::btnAddClick(TObject *Sender)
{
	if( gridFDCList->RowCount == 2 )
	{
		if( gridFDCList->Cells[1][1] == "" )
		{
			gridFDCList->ClearRows(gridFDCList->Row,1);

			if (gridFDCList->HasCheckBox(7, gridFDCList->Row) == false) {
				gridFDCList->AddCheckBox(7, gridFDCList->Row, false, false);	}

			for(int nIdx=0; nIdx <= 25; nIdx++)
			{
				if( nIdx == 1 )
				{
					gridFDCList->Cells[1][1] = IntToStr(1);
				}
				else
				{
                    gridFDCList->Cells[nIdx][1] = "";
                }
			}
			return;
		}
	}

	gridFDCList->RowCount++;

	int ItemIndex = gridFDCList->RowCount - 1;

	gridFDCList->Cells[0][ItemIndex] = IntToStr(ItemIndex);
	gridFDCList->Row = ItemIndex;

	gridFDCList->ClearRows(gridFDCList->Row,1);

	if (gridFDCList->HasCheckBox(7, gridFDCList->Row) == false) {
		gridFDCList->AddCheckBox(7, gridFDCList->Row, false, false);	}

	for(int nIdx=1; nIdx <= gridFDCList->RowCount; nIdx++)
	{
		gridFDCList->Cells[0][gridFDCList->Row] = IntToStr(gridFDCList->Row);
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::btnInsertClick(TObject *Sender)
{
	int Row = gridFDCList->Row;
	if( Row == 0 ) Row = 1;
	gridFDCList->InsertRows(Row,1);

	if (gridFDCList->HasCheckBox( 7, Row) == false) {
		gridFDCList->AddCheckBox( 7, Row, false, false);	}


	gridFDCList->Cells[0][Row] = IntToStr(Row);

	for (int i = 1; i < gridFDCList->RowCount; i++)
	{
		if (gridFDCList->HasCheckBox( 7, gridFDCList->Row) == false) {
			gridFDCList->AddCheckBox( 7, gridFDCList->Row, false, false);	}


		gridFDCList->Cells[0][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::btnDeleteClick(TObject *Sender)
{
	bool bStatus = false;

	if(gridFDCList->Row == 1 ) return;
	gridFDCList->RemoveSelectedRows();

	int Row = gridFDCList->Row;
	bool bAdd = false;
	if( Row == 0 )
	{
		gridFDCList->RowCount++;
		int ItemIndex = gridFDCList->RowCount - 1;
		gridFDCList->Cells[1][ItemIndex] = IntToStr(ItemIndex);
		gridFDCList->Row = ItemIndex;
		gridFDCList->ClearRows(gridFDCList->Row,1);
		Row = gridFDCList->Row;
		bAdd = true;
	}

	if( bAdd && Row == 1 && gridFDCList->RowCount <= 2 )
	{
		gridFDCList->ClearRows(Row,1);

		if (gridFDCList->HasCheckBox( 7, gridFDCList->Row) == false) {
			gridFDCList->AddCheckBox( 7, gridFDCList->Row, false, false);	}

		gridFDCList->Cells[0][1] = IntToStr(1);

		return;
	}

	for (int i = 1 ; i < gridFDCList->RowCount; i++)
	{
		if (gridFDCList->HasCheckBox(7, gridFDCList->Row) == false)
			gridFDCList->AddCheckBox(7, gridFDCList->Row, false, false);

		gridFDCList->Cells[0][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::gridFDCListCheckBoxClick(TObject *Sender, int ACol, int ARow,
          bool State)
{
	int tmpCol = ACol;
	if( ACol == 7 && ARow == 0 )
	{
		for (int i = 1; i < gridFDCList->RowCount; i++)
		{
			gridFDCList->SetCheckBoxState(7, i, State);
		}
	}
	gridFDCList->Refresh();
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::ReadInfo()
{
	String sFileName = "FDC_Config.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\FDC\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	edtCountResetTime->Text 		= IniFile->ReadString ("Option" , "Count Reset Time"  		  , "");
	edtColorMonitoringCount->Text 	= IniFile->ReadString ("Option" , "Color Monitoring Count"    , "");
}
//---------------------------------------------------------------------------

void __fastcall TFrmFDCList::WriteInfo()
{
	String sFileName = "FDC_Config.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\FDC\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	IniFile->WriteString ("Option" , "Count Reset Time"  		  , edtCountResetTime->Text);
	IniFile->WriteString ("Option" , "Color Monitoring Count"  	  , edtColorMonitoringCount->Text);
}
//---------------------------------------------------------------------------
