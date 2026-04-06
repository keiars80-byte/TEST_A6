//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmIORemove.h"

#include "uFrmIOControl.h"
#include "uFrmIOBoard.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmIORemove *FrmIORemove;
//---------------------------------------------------------------------------
__fastcall TFrmIORemove::TFrmIORemove(TComponent* Owner)
	: TForm(Owner)
{
	RenewBoardList();
}
//---------------------------------------------------------------------------

void TFrmIORemove::RenewBoardList()
{
	cboxBoardName->Clear();
	int i = 0;
	String tmpName1 = "FrmIOBoard_";
	while( i < FrmIOControl->ComponentCount )
	{
		String tmp = FrmIOControl->Components[i]->Name;
		if( tmp.Pos(tmpName1) > 0 )
		{
			TFrmIOBoard* tmpFrm = (TFrmIOBoard*) FrmIOControl->Components[i];
			cboxBoardName->Items->Add(IntToStr(tmpFrm->SlaveNo));
		}
		i++;
	}

	cboxBoardName->ItemIndex = 0;
}
//---------------------------------------------------------------------------

void __fastcall TFrmIORemove::btnSetClick(TObject *Sender)
{
	if( cboxBoardName->ItemIndex < 0 ) return;

	int tmpBoardNo = cboxBoardName->Items->Strings[cboxBoardName->ItemIndex].ToInt();

	if( tmpBoardNo < 1 )
	{
		MessageDlg("IO Board 번호를 입력하지 않으셧거나 잘못된 값을 입력 하였습니다.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	String tmpStr = "Board 번호 : " + IntToStr(tmpBoardNo) + "\n\n";
	tmpStr = tmpStr + "위 정보의 IO Board를 삭제하시겠습니까?";

	int ret = MessageDlg(tmpStr, mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	FrmIOControl->RemoveBoard(tmpBoardNo);

	RenewBoardList();
}
//---------------------------------------------------------------------------

void __fastcall TFrmIORemove::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action      = caFree;
	FrmIORemove = NULL;
}
//---------------------------------------------------------------------------

