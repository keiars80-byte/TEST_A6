//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

// Kevin add : Language convertor - List Editor
#include "uFrmLanguageConvertor.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TfrmLanguageConvertor *frmLanguageConvertor;
//---------------------------------------------------------------------------

__fastcall TfrmLanguageConvertor::TfrmLanguageConvertor(TComponent* Owner)
	: TForm(Owner)
{
	mFileName = "Language.txt";

	LangData = new TStringList;
}
//---------------------------------------------------------------------------

void __fastcall TfrmLanguageConvertor::FormShow(TObject *Sender)
{
	InitGrid();

	LoadFromFile(mFileName);
}
//---------------------------------------------------------------------------

void __fastcall TfrmLanguageConvertor::FormClose(TObject *Sender, TCloseAction &Action)
{
	delete LangData;

	Action = caFree;
	frmLanguageConvertor = NULL;
}
//---------------------------------------------------------------------------

void TfrmLanguageConvertor::InitGrid()
{
	adsLangItem->ClearAll();

	adsLangItem->ColCount = 4;
	adsLangItem->RowCount = 2;
    adsLangItem->FixedCols = 0;
	adsLangItem->DefaultRowHeight  = 20;

	adsLangItem->ColWidths[0] = 80; 	// Item Index
	adsLangItem->ColWidths[1] = 260; 	// English
	adsLangItem->ColWidths[2] = 260; 	// Korean
	adsLangItem->ColWidths[3] = 260; 	// chiness

	adsLangItem->Cells[0][0] = "Item Index";
	adsLangItem->Cells[1][0] = "English";
	adsLangItem->Cells[2][0] = "Korean";
	adsLangItem->Cells[3][0] = "Chiness";

	adsLangItem->Cells[0][1] = "1";
}
//---------------------------------------------------------------------------

void TfrmLanguageConvertor::LoadFromFile(String FileName)
{
	String Path = ExtractFilePath(Application->ExeName) + "\\Data\\" + FileName;

	if(FileExists(Path) == false)
	{
		String tmpStr = FileName + " file not found";
		MessageDlg(tmpStr, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LangData->Clear();
	LangData->LoadFromFile(Path);

	int CheckError = CheckLangListError();

	if( CheckError != 0 )
	{
		String tmpStr = "Language Convertor List Error \n\n\rPlease check a below item.\n\n";
		tmpStr = tmpStr + "Index number : " + IntToStr(CheckError);
		MessageDlg(tmpStr, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	InitGrid();
	DisplayLangDataList();
}
//---------------------------------------------------------------------------

void TfrmLanguageConvertor::SaveToFile(String FileName)
{
	String Path = ExtractFilePath(Application->ExeName) + "\\Data\\" + FileName;

	LangData->Clear();

	String tmpItem = "";

	for( int i = 1; i < adsLangItem->RowCount; i++ )
	{
		tmpItem = IntToStr(i) + '	' + adsLangItem->Cells[1][i] + '	' + adsLangItem->Cells[2][i] + '	' + adsLangItem->Cells[3][i];
		LangData->Add(tmpItem);
	}

	int CheckError = CheckLangListError();

	if( CheckError != 0 )
	{
		String tmpStr = "Language Convertor List Error \n\n\rPlease check a below item.\n\n";
		tmpStr = tmpStr + "Index number : " + IntToStr(CheckError);
		MessageDlg(tmpStr, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	LangData->SaveToFile(Path);
}
//---------------------------------------------------------------------------

int TfrmLanguageConvertor::CheckLangListError()
{
	int retIndex = 0;

	String tmpStr = "";

	//------------ 텝으로 연결되어 있는 문장을 분리 -----------------
	TStringList *Recv_Data = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;
	//------------------------------------------------------------------

	tmpSeparators << 0x09;    // 0x09 = ,

	for( int i = 0; i < LangData->Count; i++ )
	{
		Recv_Data->Clear();
		tmpStr = LangData->Strings[i];
		ExtractStrings(tmpSeparators, tmpWhiteSpace, tmpStr.c_str(), Recv_Data);

		retIndex = StrToInt(Recv_Data->Strings[0]);

		if( Recv_Data->Count != 4 )
		{
			return retIndex;
		}
	}
	delete Recv_Data;

	return 0;
}
//---------------------------------------------------------------------------

void TfrmLanguageConvertor::DisplayLangDataList()
{
	String tmpStr = "";
	String tmpStr1 = "";
	String tmpStr2 = "";

	//------------ 텝으로 연결되어 있는 문장을 분리 -----------------
	TStringList *Recv_Data   = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;
	//------------------------------------------------------------------

	tmpSeparators << 0x09;    // 0x09 = ,

	adsLangItem->RowCount = LangData->Count + 1;

	for( int i = 0; i < LangData->Count; i++ )
	{
		Recv_Data->Clear();
		tmpStr = LangData->Strings[i];
		ExtractStrings(tmpSeparators, tmpWhiteSpace, tmpStr.c_str(), Recv_Data);

		adsLangItem->Cells[0][i+1] = IntToStr(i+1);
		adsLangItem->Cells[1][i+1] = Recv_Data->Strings[1];
		adsLangItem->Cells[2][i+1] = Recv_Data->Strings[2];
		adsLangItem->Cells[3][i+1] = Recv_Data->Strings[3];
	}
	delete Recv_Data;
}
//---------------------------------------------------------------------------

void TfrmLanguageConvertor::AddItem()
{
	if( adsLangItem->RowCount == 2 )
	{
		if( adsLangItem->Cells[0][1] == "" )
		{
			adsLangItem->Cells[0][1] = IntToStr(1);
			return;
		}
	}

	adsLangItem->RowCount++;

	int ItemIndex = adsLangItem->RowCount - 1;

	adsLangItem->Cells[0][ItemIndex] = IntToStr(ItemIndex);
	adsLangItem->Row = ItemIndex;
}
//---------------------------------------------------------------------------

void TfrmLanguageConvertor::InsertItem()
{
	int Row = adsLangItem->Row;
	adsLangItem->InsertRows(Row,1);

	for (int i = 1; i < adsLangItem->RowCount; i++)
	{
		adsLangItem->Cells[0][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------

void TfrmLanguageConvertor::DeleteItem()
{
	int Row = adsLangItem->Row;

	if( Row == 1 && adsLangItem->RowCount <= 2 )
	{
		adsLangItem->ClearRows(Row,1);
		return;
	}

	adsLangItem->RemoveSelectedRows();

	for (int i = 1 ; i < adsLangItem->RowCount; i++)
	{
		adsLangItem->Cells[0][i] = IntToStr(i);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmLanguageConvertor::sbtnDeleteClick(TObject *Sender)
{
	DeleteItem();
}
//---------------------------------------------------------------------------

void __fastcall TfrmLanguageConvertor::sbtnAddClick(TObject *Sender)
{
	AddItem();
}
//---------------------------------------------------------------------------

void __fastcall TfrmLanguageConvertor::sbtnInsertClick(TObject *Sender)
{
	InsertItem();
}
//---------------------------------------------------------------------------

void __fastcall TfrmLanguageConvertor::btnCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmLanguageConvertor::btnLoadDataClick(TObject *Sender)
{
	LoadFromFile(mFileName);
}
//---------------------------------------------------------------------------

void __fastcall TfrmLanguageConvertor::btnSaveDataClick(TObject *Sender)
{
	SaveToFile(mFileName);
}
//---------------------------------------------------------------------------


