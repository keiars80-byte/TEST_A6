//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmMotorInfo8Axis.h"

#include "uHWCommon.h"

#include "uFrmMotorControl8Axis.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "AdvUtil"
#pragma resource "*.dfm"

TFrmMotorInfo8Axis *FrmMotorInfo8Axis;
//---------------------------------------------------------------------------

__fastcall TFrmMotorInfo8Axis::TFrmMotorInfo8Axis(TComponent* Owner)
	: TForm(Owner)
{
	stList  = new TStringList;

	SubList = new TStringList;
	SubList->Clear();
	SubList->StrictDelimiter = true;
	SubList->Delimiter = '\t';

	LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorInfo8Axis::FormClose(TObject *Sender, TCloseAction &Action)
{
	delete stList;
	stList = NULL;

	delete SubList;
	SubList = NULL;

	Action = caFree;
	FrmMotorInfo8Axis = NULL;
}
//---------------------------------------------------------------------------

void TFrmMotorInfo8Axis::InitGrid()
{
	adsMotorInfo->RowCount = 2;
	adsMotorInfo->ColCount = 18;
	adsMotorInfo->FixedRows = 1;
	adsMotorInfo->FixedCols = 1;

	adsMotorInfo->DefaultRowHeight = 25;

	adsMotorInfo->ColWidths[0] 	= 40;
	adsMotorInfo->ColWidths[1] 	= 180;
	adsMotorInfo->ColWidths[2] 	= 50;
	adsMotorInfo->ColWidths[3] 	= 50;
	adsMotorInfo->ColWidths[4] 	= 50;
	adsMotorInfo->ColWidths[5] 	= 50;
	adsMotorInfo->ColWidths[6] 	= 60;
	adsMotorInfo->ColWidths[7] 	= 70;
	adsMotorInfo->ColWidths[8]	= 80;
	adsMotorInfo->ColWidths[9] 	= 70;
	adsMotorInfo->ColWidths[10] = 70;
	adsMotorInfo->ColWidths[11] = 70;
	adsMotorInfo->ColWidths[12] = 70;
	adsMotorInfo->ColWidths[13] = 100;
	adsMotorInfo->ColWidths[14] = 70;
	adsMotorInfo->ColWidths[15] = 60;
	adsMotorInfo->ColWidths[16] = 60;
	adsMotorInfo->ColWidths[17] = 60;
}
//---------------------------------------------------------------------------

void TFrmMotorInfo8Axis::LoadData()
{
	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "MotorMC8020.lst";

	if( !FileExists(Path) ) return;

	stList->Clear();
	stList->LoadFromFile(Path);

    SubList->DelimitedText = stList->Strings[0];
    InitGrid();
	adsMotorInfo->RowCount = stList->Count;

	for (int i = 0; i < stList->Count; i++) // Col
	{
		if( Trim(stList->Strings[i]) == "" ) continue;

		SubList->DelimitedText = stList->Strings[i];

		for( int j = 0; j < SubList->Count; j++ ) // Row
		{
			adsMotorInfo->Cells[j][i] = SubList->Strings[j];
		}
	}
}
//---------------------------------------------------------------------------

void TFrmMotorInfo8Axis::SaveData()
{
	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "MotorMC8020.lst";

	stList->Clear();
	String tmpMotor = "";
	for( int i = 0; i < adsMotorInfo->RowCount; i++ )
	{
		tmpMotor = "";
		for( int j = 0; j < adsMotorInfo->ColCount; j++ )
		{
			if( i != 0 )
			{
			    String sErrorMsg = ValidDataCheck(j,i,Trim(adsMotorInfo->Cells[j][i]));

			    if( sErrorMsg != "" )
				{
					MessageDlg(sErrorMsg, mtWarning, TMsgDlgButtons() << mbOK, 0);
			    	return;
				}
			}

			if( j == 0 && i != 0 )
			{
				tmpMotor = IntToStr(i);
			}
			else
			{
				tmpMotor = tmpMotor + '\t' + adsMotorInfo->Cells[j][i];
			}
		}
		tmpMotor = Trim(tmpMotor);
		if( tmpMotor != "" )
		{
			stList->Add(tmpMotor);
        }
	}
	stList->SaveToFile(Path);
}
//---------------------------------------------------------------------------

String TFrmMotorInfo8Axis::ValidDataCheck(int ColNo, int RowNo, String sData)
{
	String sErrorMsg = "";
	float  fData = 0;
	if( sData == "" )
	{
		sErrorMsg = "No" + IntToStr(RowNo) + " Motor " + adsMotorInfo->Cells[ColNo][0] + " item is empty.";
		return sErrorMsg;
	}

	if( ColNo == 5 || ColNo == 6 || ColNo == 7 || ColNo == 11 || ColNo == 12 || ColNo == 13 || ColNo == 14 )
	{
		fData = StrToFloatDef(sData,0);
		if( fData == 0 )
		{
			sErrorMsg = adsMotorInfo->Cells[ColNo][0] + "  item do not enter the zero(0) value.";
		}
	}

	return sErrorMsg;
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorInfo8Axis::sbtnLoadClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to load Motor info.?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorInfo8Axis::sbtnSaveClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to save Motor info.?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	SaveData();
	FrmMotorControl8Axis->LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorInfo8Axis::adsMotorInfoGetEditorType(TObject *Sender, int ACol,
          int ARow, TEditorType &AEditor)
{
	if(  ARow < 1 ) return;

	switch( ACol )
	{
		case 2 :    // Address
			AEditor = edComboList;
			adsMotorInfo->ClearComboString();
			if( adsMotorInfo->Cells[16][ARow] == "PCI" )
			{
				for( int i = 1; i <= 10; i++ )
				{
					adsMotorInfo->Combobox->Items->Add(IntToStr(i));
				}
			}
			else if( adsMotorInfo->Cells[16][ARow] == "ISA" )
			{
				for( int i = 200; i <= 400; i+=20 )
				{
					String tmpStr = "0x" + IntToStr(i);
					adsMotorInfo->Combobox->Items->Add(tmpStr);
				}
			}
		break;

		case 4 :	// AxisNo
			AEditor = edComboList;
			adsMotorInfo->ClearComboString();
			adsMotorInfo->Combobox->Items->Add("1");
			adsMotorInfo->Combobox->Items->Add("2");
			adsMotorInfo->Combobox->Items->Add("4");
			adsMotorInfo->Combobox->Items->Add("8");
		break;

		case 10 :    // Coordinate
			AEditor = edComboList;
			adsMotorInfo->ClearComboString();
			adsMotorInfo->Combobox->Items->Add("Micron");
			adsMotorInfo->Combobox->Items->Add("Angle");
			adsMotorInfo->Combobox->Items->Add("mm");
			adsMotorInfo->Combobox->Items->Add("pulse");
		break;

		case 15 :
			AEditor = edComboList;
			adsMotorInfo->ClearComboString();
			adsMotorInfo->Combobox->Items->Add("S-Curve");
			adsMotorInfo->Combobox->Items->Add("Line");
		break;

		case 16 :
			AEditor = edComboList;
			adsMotorInfo->ClearComboString();
			adsMotorInfo->Combobox->Items->Add("PCI");
			adsMotorInfo->Combobox->Items->Add("ISA");
		break;
	}
}
//---------------------------------------------------------------------------

void TFrmMotorInfo8Axis::ValidKeyCheck(System::WideChar &Key)
{
	bool Valid = false;

	int Col = adsMotorInfo->Col;

	if( Col == 2    // Addr
	 || Col == 4    // AxisNo
	 || Col == 10   // Coordinate
	 || Col == 15   // AccMode
	 || Col == 16 )	// Board Type
	{
		int ValidKey[3] = {8,13,27}; // Enter, ESC
		for( int i = 0; i < 3; i++ )
		{
			if( Key == ValidKey[i] ) Valid = true;
		}

		if( !Valid ) Key = NULL;
	}
	else if( Col == 1 ) // 이름위치는 모든키 허용
	{
		//
	}
	else if( Col == 7 || Col == 14 ) // 가감속 시간은  숫자, ., ESC, Enter만 허용
	{
		String tmp = IntToStr(Key);
		int ValidKey[15] = {8,48,49,50,51,52,53,54,55,56,57,27,13,46};
		for( int i = 0; i < 15; i++ )
		{
			if( Key == ValidKey[i] ) Valid = true;
		}

		if( !Valid ) Key = NULL;
	}
	else //나머지 항목은  숫자, ., ESC, Enter만 허용
	{
		String tmp = IntToStr(Key);
		int ValidKey[14] = {8,48,49,50,51,52,53,54,55,56,57,46,27,13};
		for( int i = 0; i < 14; i++ )
		{
			if( Key == ValidKey[i] ) Valid = true;
		}

		if( !Valid ) Key = NULL;
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorInfo8Axis::adsMotorInfoKeyPress(TObject *Sender, System::WideChar &Key)

{
	ValidKeyCheck(Key);
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorInfo8Axis::sbtnAddClick(TObject *Sender)
{
	HWCommon->AddItem(adsMotorInfo);
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorInfo8Axis::sbtnInsertClick(TObject *Sender)
{
	HWCommon->InsertItem(adsMotorInfo);
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorInfo8Axis::sbtnDeleteClick(TObject *Sender)
{
	HWCommon->DeleteItem(adsMotorInfo);
}
//---------------------------------------------------------------------------
