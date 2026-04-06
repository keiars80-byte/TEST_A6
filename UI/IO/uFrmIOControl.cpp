//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmIOControl.h"

#include "uFrmIOBoard.h"
#include "uFrmIOAdd.h"
#include "uFrmIORemove.h"
#include "uFrmIOScanAll.h"

#include "uHWCommon.h"
#include <memory>

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmIOControl *FrmIOControl;
//---------------------------------------------------------------------------
__fastcall TFrmIOControl::TFrmIOControl(TComponent* Owner)
	: TForm(Owner)
{
	LstIO = new TStringList;
}
//---------------------------------------------------------------------------

void TFrmIOControl::LoadData()
{
	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "IOList.lst";

	if( !FileExists(Path) ) return;

	ClearData();

	std::auto_ptr <TStringList > sList(new TStringList);
	sList->Clear();
	sList->LoadFromFile(Path);

	for( int i = 0; i < sList->Count; i++ )
	{
		if( Trim(sList->Strings[i]) == "" ) continue;
		else if( sList->Strings[i].Pos("Board_") > 0 ) BoardCount++;
		else LstIO->Add(sList->Strings[i]);
	}

	int Index = 0;
	for( int i = 1; i <= BoardCount; i ++ )
	{
		TFrmIOBoard* tmpBoard = new TFrmIOBoard(this);

		int SlvNo = LstIO->Strings[Index].SubString(2,2).ToInt();
		tmpBoard->InitBoard(SlvNo);

		for( int j = 1; j <= 16; j++ )   // 보드한개의 열은 제목 표시줄 포함 총 17줄
		{                                // 그중 실제 IO는 제목 빼고 16개
			tmpBoard->AddIO(LstIO->Strings[Index]);
			Index++;
		}

		TPanel*  pnl = new TPanel(this);
		pnl->Name    = "pnlIOBoard_" + IntToStr(SlvNo);
		pnl->Caption = "";
		pnl->Width   = tmpBoard->ClientWidth;
		pnl->Height  = tmpBoard->ClientHeight;
		pnl->Parent = pnlIOBoardBack;

		tmpBoard->ManualDock(pnl, tmpBoard, alClient);
		tmpBoard->Show();
	}

	FMaxShow = HWCommon->MaxColumn;
	DisplaySlaveBoard();
	IOList->LoadData();

	ListOpen = true;
}
//---------------------------------------------------------------------------

void TFrmIOControl::DisplaySlaveBoard()
{
	TPanel* pnl = NULL;

	int j = 0;

	for( int i = 1; i <= BoardCount; i ++ )
	{
		while( j < ComponentCount )
    	{
			String tmp = Components[j]->Name;

			if( tmp.Pos("pnlIOBoard_") > 0 )
    		{
				pnl = (TPanel*) Components[j];
				j++;
    			break;
    		}
			j++;
		}

		int iTmp = i % FMaxShow;

		if( iTmp )
		{
			pnl->Left = pnl->Width * ( iTmp-1 );
			pnl->Top =  (i/FMaxShow) * pnl->Height;
		}
		else
		{
			pnl->Left = pnl->Width * (FMaxShow-1);
			pnl->Top =  ((i/FMaxShow)-1) * pnl->Height;
		}

		if(  BoardCount < FMaxShow ) ClientWidth = pnl->Width * BoardCount;
		else           	             ClientWidth = pnl->Width * FMaxShow;
		pnlIOBoardBack->Width = ClientWidth;

		iTmp = BoardCount / FMaxShow;
		if( iTmp == 0 )
		{
			pnlIOBoardBack->Height = pnl->Height;
		}
		else
		{
			if( BoardCount % FMaxShow ) pnlIOBoardBack->Height = (iTmp+1) * pnl->Height;
			else                        pnlIOBoardBack->Height = iTmp * pnl->Height;
		}

		if( iTmp )
		{
			if( BoardCount % FMaxShow ) this->ClientHeight = pnlTopMenu->Height + ( pnl->Height * 2);
			else
			{
				if( iTmp == 1 )	this->ClientHeight = pnlTopMenu->Height +  pnlIOBoardBack->Height + 1;
				else            this->ClientHeight = pnlTopMenu->Height + ( pnl->Height * 2);
            }
		}
		else this->ClientHeight = pnlTopMenu->Height +  pnlIOBoardBack->Height + 1;
	}
}
//---------------------------------------------------------------------------

void TFrmIOControl::SaveData()
{
	int i,j;
	std::auto_ptr <TList > tmpLst(new TList);
	std::auto_ptr <TStringList > sList(new TStringList);

	i = 0;
	while( i < ComponentCount )
	{
		String tmp = Components[i]->Name;

		if( tmp.Pos("FrmIOBoard_") > 0 )
		{
			TFrmIOBoard* tmpFrm = (TFrmIOBoard*) Components[i];
			TStringList* sList = tmpFrm->GetList();
			tmpLst->Add(sList);
		}
		i++;
	}

	// 선택정렬 -----
	int minindex;
	TStringList* sListMin = new TStringList;
	TStringList* sList1;
	TStringList* sList2;

	for( i = 0; i < tmpLst->Count-1; i++ )
	{
		minindex = i;
		sListMin = (TStringList*) tmpLst->Items[i];

		sList1 = (TStringList*) tmpLst->Items[i];
		for( j = i+1; j < tmpLst->Count; j++ )
		{
			sList2 = (TStringList*) tmpLst->Items[j];
			if( sList1->Strings[0].SubString(2,2).ToInt() > sList2->Strings[0].SubString(2,2).ToInt() )
			{
				sListMin = (TStringList*) tmpLst->Items[j];
				minindex = j;
			}
		}
		tmpLst->Items[minindex] = tmpLst->Items[i];
		tmpLst->Items[i] =  sListMin;
	}
	// --------------


	// 정렬된 Data를 StringList에 순차적으로 입력
	for( i = 0; i < tmpLst->Count; i++ )
	{
		TStringList* tmp = (TStringList*) tmpLst->Items[i];

		String boardname = "[Board_" + IntToStr(tmp->Strings[0].SubString(2,2).ToInt()) + "]";
		sList->Add(boardname);
		for( j = 0; j < tmp->Count; j++ )
		{
			sList->Add(tmp->Strings[j]);
		}
		sList->Add("");
	}

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "IOList.lst";

	if( FileExists(Path) ) DeleteFile(Path);

	sList->SaveToFile(Path);

	delete sListMin;
}
//---------------------------------------------------------------------------

void TFrmIOControl::AddBoard(int BoardNo, _IOBoardType Type)
{
	if( ExistBoard(BoardNo) )
	{
		String tmpStr = "같은 번호( " + IntToStr(BoardNo) + " )의 IO Board가 이미 존재 합니다.";
		MessageDlg(tmpStr, mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	BoardCount++;

	TFrmIOBoard* tmpBoard = new TFrmIOBoard(this);

	int SlvNo = BoardNo;
	tmpBoard->InitBoard(SlvNo);

	TPanel*  pnl = new TPanel(this);
	pnl->Name    = "pnlIOBoard_" + IntToStr(BoardNo);
	pnl->Caption = "";
	pnl->Width   = tmpBoard->ClientWidth;
	pnl->Height  = tmpBoard->ClientHeight;
	pnl->Parent = pnlIOBoardBack;

	tmpBoard->ManualDock(pnl, tmpBoard, alClient);
	tmpBoard->Show();

	String s1st;
	String s2nd = "";
	String s3rd = "A";
	String IOInfo;

	for( int i = 0; i < 16; i++ )
	{
	    switch( Type )
		{
	    	case iob16In :
	    		s1st = "X";
	    	break;

	    	case iob16Out :
	    		s1st = "Y";
	    	break;

	    	case iob8In8Out :
				if( i < 8 ) s1st = "X";
				else         s1st = "Y";
			break;
		}

		s1st = s1st + FormatFloat("00",SlvNo) + IntToHex(i,1);
		IOInfo = s1st + "," + s2nd + "," + s3rd;

		tmpBoard->AddIO(IOInfo);
	}

	DisplaySlaveBoard();
}
//---------------------------------------------------------------------------

void TFrmIOControl::RemoveBoard(int BoardNo)
{
	int i = 0;
	String tmpName1 = "FrmIOBoard_" + IntToStr(BoardNo);
	String tmpName2 = "pnlIOBoard_" + IntToStr(BoardNo);
	while( i < ComponentCount )
	{
		String tmp = Components[i]->Name;
		if( tmp.Pos(tmpName1) > 0 )
		{
			TFrmIOBoard* tmpFrm = (TFrmIOBoard*) Components[i];
			delete tmpFrm;
			BoardCount--;
			continue;
		}
		else if( tmp.Pos(tmpName2) > 0 )
		{
			TPanel* tmpPnl = (TPanel*) Components[i];
			delete tmpPnl;
			continue;
		}
		i++;
	}

	DisplaySlaveBoard();
}
//---------------------------------------------------------------------------

bool TFrmIOControl::ExistBoard(int BoardNo)
{
	int i = 0;
	while( i < ComponentCount )
	{
		String tmp = Components[i]->Name;
		if( tmp.Pos("FrmIOBoard_") > 0 )
		{
			int tmpBoardNo = StrToInt(tmp.SubString(12,tmp.Length()));
			if( tmpBoardNo == BoardNo )
			{
				return true;
            }
		}
		i++;
	}
	return false;
}
//---------------------------------------------------------------------------

void TFrmIOControl::ClearData()
{
	int i = 0;

	BoardCount = 0;  // 초기화
	LstIO->Clear();

	while( i < ComponentCount )
	{
		String tmp = Components[i]->Name;

		if( tmp.Pos("FrmIOBoard_") > 0 )
		{
			TFrmIOBoard* tmpFrm = (TFrmIOBoard*) Components[i];
			delete tmpFrm;
			continue;
		}
		else if( tmp.Pos("pnlIOBoard_") > 0 )
		{
			TPanel* tmpPnl = (TPanel*) Components[i];
			delete tmpPnl;
			continue;
		}
		i++;
	}

	ListOpen = false;
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::FormClose(TObject *Sender, TCloseAction &Action)
{
	ClearData();
	delete LstIO;

	if( FrmIOScanAll ) FrmIOScanAll->Close();
	if( FrmIOAdd     ) FrmIOAdd->Close();
	if( FrmIORemove  ) FrmIORemove->Close();

	Action = caFree;
	FrmIOControl = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::FormMouseWheelDown(TObject *Sender, TShiftState Shift,
		  TPoint &MousePos, bool &Handled)
{
	this->VertScrollBar->Position += 50;
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::FormMouseWheelUp(TObject *Sender, TShiftState Shift,
		  TPoint &MousePos, bool &Handled)
{
	this->VertScrollBar->Position -= 50;
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::sbtnAddClick(TObject *Sender)
{
	if( !ListOpen )
	{
		MessageDlg("IO Data를 먼저 Load 하세요.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( FrmIOAdd )
	{
		FrmIOAdd->Show();
		FrmIOAdd->WindowState = wsNormal;
	}
	else
	{
		FrmIOAdd = new TFrmIOAdd(this);
		FrmIOAdd->Show();
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::sbtnRemoveClick(TObject *Sender)
{
	if( !ListOpen )
	{
		MessageDlg("IO Data를 먼저 Load 하세요.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( FrmIORemove )
	{
		FrmIORemove->Show();
		FrmIORemove->WindowState = wsNormal;
	}
	else
	{
		FrmIORemove = new TFrmIORemove(this);
    	FrmIORemove->Show();
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::sbtnLoadClick(TObject *Sender)
{
	int ret = MessageDlg("IO 정보를 Load하시겠습니까?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::sbtnSaveClick(TObject *Sender)
{
	int ret = MessageDlg("IO 정보를 Save하시겠습니까?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	SaveData();
	LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::FormShow(TObject *Sender)
{
	Left = 0;
	Top = 0;

	LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::sbtnScanAll(TObject *Sender)
{
	if( FrmIOScanAll )
	{
		FrmIOScanAll->Show();
		FrmIOScanAll->WindowState = wsNormal;
	}
	else
	{
		FrmIOScanAll = new TFrmIOScanAll(this);
		FrmIOScanAll->Show();
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOControl::sbtnIOResetClick(TObject *Sender)
{
	int ret = MessageDlg("IO를 Reset하시겠습니까?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret == mrYes ) IOList->Open(true);
}
//---------------------------------------------------------------------------

