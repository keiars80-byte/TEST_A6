//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmIOAdd.h"

#include "uFrmIOControl.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmIOAdd *FrmIOAdd;
//---------------------------------------------------------------------------
__fastcall TFrmIOAdd::TFrmIOAdd(TComponent* Owner)
	: TForm(Owner)
{

}
//---------------------------------------------------------------------------

void __fastcall TFrmIOAdd::btnAddClick(TObject *Sender)
{
	int tmpBoardNo = edtBoardNo->Text.ToIntDef(0);

	if( tmpBoardNo < 1 )
	{
		MessageDlg("IO Board 번호를 입력하지 않으셧거나 잘못된 값을 입력 하였습니다.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	String Type = "";
	if( cboxBoardType->ItemIndex == 0 )
	{
		Type = "16IN";
		BoardType = iob16In;
    }
	else if( cboxBoardType->ItemIndex == 1 )
	{
		Type = "16OUT";
		BoardType = iob16Out;
    }
	else
	{
		Type = "8IN8OUT";
        BoardType = iob8In8Out;
    }

	String tmpStr = "Board 번호 : " + IntToStr(tmpBoardNo) + " , Board 타입 : " + Type + "\n\n";
	tmpStr = tmpStr + "위 정보로 IO Board를 추가하시겠습니까?";

	int ret = MessageDlg(tmpStr, mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	FrmIOControl->AddBoard(tmpBoardNo,BoardType);
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOAdd::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action   = caFree;
	FrmIOAdd = NULL;
}
//---------------------------------------------------------------------------

