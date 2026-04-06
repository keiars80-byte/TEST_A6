//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmIOScanAll.h"
#include "uIOList.h"
#include "HSL.h"
#include "uFrmIOControl.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmIOScanAll *FrmIOScanAll;
//---------------------------------------------------------------------------
__fastcall TFrmIOScanAll::TFrmIOScanAll(TComponent* Owner)
	: TForm(Owner)
{

}
//---------------------------------------------------------------------------

void __fastcall TFrmIOScanAll::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	FrmIOScanAll = NULL;
}
//---------------------------------- -----------------------------------------

void __fastcall TFrmIOScanAll::sbtnIOScanClick(TObject *Sender)
{
	I16 i;
	I16 live_data = 0;

	lboxIOBoardList->Clear();

	for( i = 1; i < 64; i++ )
	{
		live_data = 0;
		HSL_connect_status(0,0,i,&live_data);

		if( live_data )
		{
			String tmp = "Slave " + IntToStr(i);
			lboxIOBoardList->Items->Add(tmp);
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmIOScanAll::btnSetClick(TObject *Sender)
{
	String tmp = lboxIOBoardList->Items->Strings[lboxIOBoardList->ItemIndex];
	int tmpBoardNo = tmp.SubString(7,tmp.Length()).ToInt();

	_IOBoardType BoardType;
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
