//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmIOBoard.h"

#include "uFrmIOControl.h"
#include "uFrmIOBoardParent.h"
#include "uHWEngineObject.h"
#include "HSL.h"
#include <memory>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TFrmIOBoard *FrmIOBoard;

#define IO_LABEL  0
#define IO_NAME   1
#define IO_TYPE   2

static int   BitNo;

//---------------------------------------------------------------------------
__fastcall TFrmIOBoard::TFrmIOBoard(TComponent* Owner)
	: TForm(Owner)
{
	Left = 0;
	Top = 0;
	mSlaveNo = 0;
	ListIO = new TStringList;

	InitGrid();
}
//---------------------------------------------------------------------------

void TFrmIOBoard::InitGrid()
{
	adsIOBoard->Font->Size = 10;

	adsIOBoard->MergeRowCells(0,true);

	TCellProperties *CP_Board = adsIOBoard->GetCellProperties(0, 0);
	TCellProperties *CP_Label = adsIOBoard->GetCellProperties(IO_LABEL, 1);
	TCellProperties *CP_Name  = adsIOBoard->GetCellProperties(IO_NAME, 1);
	TCellProperties *CP_Type  = adsIOBoard->GetCellProperties(IO_TYPE, 1);

	CP_Board->FontStyle >> fsBold;
	CP_Label->FontStyle >> fsBold;
	CP_Name->FontStyle >> fsBold;
	CP_Type->FontStyle >> fsBold;

	CP_Board->FontSize = 10;
	CP_Label->FontSize = 10;
	CP_Name->FontSize = 10;
	CP_Type->FontSize = 10;

	adsIOBoard->RowCount  = 18;
	adsIOBoard->ColCount  = 3;
	adsIOBoard->FixedRows = 2;
	adsIOBoard->FixedCols = 0;

	adsIOBoard->DefaultRowHeight = 23;

	adsIOBoard->ColWidths[IO_LABEL]  = 70;
	adsIOBoard->ColWidths[IO_NAME]   = 300;
	adsIOBoard->ColWidths[IO_TYPE]   = 40;

	int Width = 0;
	for( int i = 0; i < adsIOBoard->ColCount; i++ )
	{
		Width  = Width + adsIOBoard->ColWidths[i];
	}

	ClientWidth = Width+5;
	ClientHeight = adsIOBoard->DefaultRowHeight * adsIOBoard->RowCount + 5;

	adsIOBoard->Cells[IO_LABEL][1] = "Label";
	adsIOBoard->Cells[IO_NAME][1]  = "Name";
	adsIOBoard->Cells[IO_TYPE][1]  = "Type";
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOBoard::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrIO->Enabled = false;
	delete ListIO;

	Action = caFree;
}
//---------------------------------------------------------------------------

void TFrmIOBoard::AddIO(String IO)
{
	std::auto_ptr <TStringList > tmpList(new TStringList);
	tmpList->StrictDelimiter = true;
	tmpList->Delimiter = ',';

	tmpList->DelimitedText = IO;

	AnsiString tmpStr = tmpList->Strings[0];

	BitNo++;

	String Label  = tmpList->Strings[0];
	String Name   = tmpList->Strings[1];
	String OnType = tmpList->Strings[2];

	adsIOBoard->Cells[IO_NAME][BitNo] = Name;
	adsIOBoard->Cells[IO_TYPE][BitNo] = OnType;
	adsIOBoard->AddButton(IO_LABEL, BitNo, adsIOBoard->ColWidths[IO_LABEL]-4, adsIOBoard->RowHeights[IO_LABEL]-4, Label, haCenter, vaCenter);

	if( BitNo == 17 ) tmrIO->Enabled = true;
}
//---------------------------------------------------------------------------

void TFrmIOBoard::InitBoard(int SlvNo)
{
	tmrIO->Enabled = false;

	mSlaveNo = SlvNo;

	adsIOBoard->Cells[0][0] = "Board " + IntToStr(mSlaveNo);

	this->Name = "FrmIOBoard_" + IntToStr(mSlaveNo);

	while( ListIO->Count > 0 ) ListIO->Delete(0);
	ListIO->Clear();

	BitNo = 1;

	adsIOBoard->RemoveAllButtons();
	adsIOBoard->RemoveAllNodes();
}
//---------------------------------------------------------------------------

TStringList* TFrmIOBoard::GetList()
{
	while( ListIO->Count > 0 ) ListIO->Delete(0);
	ListIO->Clear();

	for( int i = 0; i < 16; i++ )
	{
		String tmpStr = adsIOBoard->GetButtonText(IO_LABEL,i+2) + ",";
		tmpStr += adsIOBoard->Cells[IO_NAME][i+2] + ",";
		tmpStr += adsIOBoard->Cells[IO_TYPE][i+2];

		ListIO->Add(tmpStr);
    }

    return ListIO;
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOBoard::adsIOBoardButtonClick(TObject *Sender, int ACol, int ARow)
{
	if( mSlaveNo == 0 ) return;

	String tmpLabel = adsIOBoard->GetButtonText(ACol, ARow);

	_IOOnOff OnOff = HWEngine->OnOff[tmpLabel];

	if( OnOff == ioOn ) OnOff = ioOff;
	else                OnOff = ioOn;

	HWEngine->OnOff[tmpLabel] = OnOff;
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOBoard::tmrIOTimer(TObject *Sender)
{
	tmrIO->Enabled = false;

	System::Uitypes::TFontStyles tmpBold, tmpNormal;

	tmpBold << fsBold;
	tmpNormal >> fsBold;

	for( int i = 2; i < adsIOBoard->RowCount; i++ )
	{
		TCellProperties *CP_Label = adsIOBoard->GetCellProperties(IO_LABEL, i);
		TCellProperties *CP_Name  = adsIOBoard->GetCellProperties(IO_NAME, i);

		String lblID   = adsIOBoard->GetButtonText(IO_LABEL,i);
		String lblNAME = adsIOBoard->Cells[IO_NAME][i];
		lblID = Trim(lblID);
		lblNAME = Trim(lblNAME);
		String OnValue;

		_IOOnOff OnOff = HWEngine->OnOff[lblID];
		if (OnOff == ioOn)
		{
			if( lblID.Pos("X") > 0 )
				OnValue = "1";
			else
				OnValue = "2";
		}
		else
		{
			OnValue  = "0";
		}

		if(OnValue == "1")
		{
			if( tmpBold != CP_Label->FontStyle )
			{
				CP_Label->FontStyle << fsBold;
				CP_Label->FontColor = clBlue;
				adsIOBoard->Cells[IO_LABEL][i] = lblID;
			}
			if( tmpBold != CP_Name->FontStyle  )
			{
				CP_Name->FontStyle  << fsBold;
				CP_Name->FontColor  = clBlue;
				adsIOBoard->Cells[IO_NAME][i] = lblNAME;
			}
		}
		else if(OnValue == "2")
		{
			if( tmpBold != CP_Label->FontStyle )
			{
				CP_Label->FontStyle << fsBold;
				CP_Label->FontColor = clRed;
				adsIOBoard->Cells[IO_LABEL][i] = lblID;
			}
			if( tmpBold != CP_Name->FontStyle  )
			{
				CP_Name->FontStyle  << fsBold;
				CP_Name->FontColor  = clRed;
				adsIOBoard->Cells[IO_NAME][i] = lblNAME;
			}
		}
		else
		{
			if( tmpNormal != CP_Name->FontStyle )
			{
				CP_Label->FontStyle >> fsBold;
				CP_Label->FontColor = clBlack;
				adsIOBoard->Cells[IO_LABEL][i] = lblID;
			}
			if( tmpNormal != CP_Name->FontStyle )
			{
				CP_Name->FontStyle  >> fsBold;
				CP_Name->FontColor  = clBlack;
				adsIOBoard->Cells[IO_NAME][i] = lblNAME;
			}
		}
	}

	LiveCheck();

	tmrIO->Enabled = true;
}
//---------------------------------------------------------------------------

void TFrmIOBoard::LiveCheck()
{
	I16 i = mSlaveNo;
	I16 live_data = 0;

	HSL_connect_status(0,0,i,&live_data);

	String sBoardName = adsIOBoard->Cells[0][0];

	TCellProperties *CP_Board = adsIOBoard->GetCellProperties(0, 0);
	if( !live_data )
	{
		if( CP_Board->FontColor != clLime )
		{
			CP_Board->FontColor = clLime;
			adsIOBoard->Cells[0][0] = sBoardName;
		}
	}
	else
	{
		if( CP_Board->FontColor != clBlack )
		{
			CP_Board->FontColor = clBlack;
			adsIOBoard->Cells[0][0] = sBoardName;
        }
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOBoard::FormShow(TObject *Sender)
{
	InitGrid();

	tmrIO->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOBoard::adsIOBoardGetAlignment(TObject *Sender, int ARow, int ACol,
          TAlignment &HAlign, TVAlignment &VAlign)
{
	if( ACol == IO_TYPE )
	{
		HAlign = taCenter;
	}

	if( ACol == IO_NAME && ARow > 1 )
	{
		HAlign = taLeftJustify;
	}

	if( ARow < 2 )
	{
		HAlign = taCenter;
		return;
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOBoard::adsIOBoardGetEditorType(TObject *Sender, int ACol, int ARow,
          TEditorType &AEditor)
{
	if( ACol == IO_TYPE && ARow > 1 )
	{
		AEditor = edComboList;
		adsIOBoard->ClearComboString();
		adsIOBoard->Combobox->Items->Add("A");
		adsIOBoard->Combobox->Items->Add("B");
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOBoard::adsIOBoardDblClickCell(TObject *Sender, int ARow, int ACol)
{
	if( ARow != 0 ) return;

	TFrmIOBoardParent* Frm;
	String ParentName  = "pnlIOBoard_" + IntToStr(mSlaveNo);
	String NewFormName = "FrmIOBoardParent_" + IntToStr(mSlaveNo);

	if( this->Parent->Name ==  ParentName)
	{
		Frm = new TFrmIOBoardParent(this);
		Frm->Name = NewFormName;
		Frm->ClientWidth  = this->ClientWidth;
		Frm->ClientHeight = this->ClientHeight;
		Frm->Show();

		this->ManualDock(Frm,this,alClient);
		this->Left = 0;
		this->Top  = 0;
	}
	else
	{
		for( int j = 0; j < this->ComponentCount; j++ )
		{
			if( NewFormName == this->Components[j]->Name )
			{
				Frm = (TFrmIOBoardParent*) this->Components[j];
				Frm->Close();
				break;
			}
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOBoard::adsIOBoardCanDeleteRow(TObject *Sender, int ARow, bool &CanDelete)
{
	CanDelete = false;
}
//---------------------------------------------------------------------------

