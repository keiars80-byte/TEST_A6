//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ufrmUserManager.h"

#include <memory>         // INI Files

#include "uLogCommon.h"
#include "uCommon.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include "uXMLRunData.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmUserManager *frmUserManager;
//---------------------------------------------------------------------------
__fastcall TfrmUserManager::TfrmUserManager(TComponent* Owner)
    : TForm(Owner)
{
	/*
	if(HUserInfo == NULL)
	{
		HUserInfo = new THyperGrid(this);
	}
	*/
}
//---------------------------------------------------------------------------
/*
void TfrmUserManager::InitGrid()
{


    //event
//    HUserInfo->OnButtonClick     = HUserInfoButtonClick;
//    HUserInfo->OnSelectCell      = HUserInfoSelectCell;
//    HUserInfo->OnDrawCell        = HUserInfoDrawCell;
//    HUserInfo->OnFixedCellClick  = HUserInfoFixedCellClick;
//    HUserInfo->OnKeyDown         = HUserKeyDown;

//    HUserInfo->PopupMenu = pmePadInfo;

    HUserInfo->Parent = Panel3;
    HUserInfo->ColCount = 4;
    HUserInfo->RowCount = 2;
    HUserInfo->FixedCols = 0;
    HUserInfo->FixedRows = 1;
    HUserInfo->Align = alClient;
    HUserInfo->DefaultRowHeight = 18;

//  HUserInfo->Font->Charset = GB2312_CHARSET;
//  HUserInfo->Font->Name    = "ËÎÌו";
    HUserInfo->Font->Size    = 8;


    //HUserInfo->Cells[0][0] = "Level";
//  HUserInfo->Cells[1][0] = "User ID";
//  HUserInfo->Cells[2][0] = "User Password";
//  HUserInfo->Cells[3][0] = "ID Card No";
//  HUserInfo->Cells[4][0] = "Division";
//  HUserInfo->Cells[5][0] = "User Name";

    HUserInfo->ColWidths[0] = 60;
    HUserInfo->ColWidths[1] = 90;
    HUserInfo->ColWidths[2] = 120;
    HUserInfo->ColWidths[3] = 90;
//  HUserInfo->ColWidths[4] = 90;
//  HUserInfo->ColWidths[5] = 90;

    HUserInfo->Ctl3D = false;

    HUserInfo->Columns->Items[0]->ReadOnly = false;

//    HUserInfo->Columns->Items[0]->ColumnColor = TColor(0x00BFFF00);
//    HUserInfo->Columns->Items[1]->ColumnColor = TColor(0x00BFFF00);
//    HUserInfo->Columns->Items[2]->ColumnColor = TColor(0x00BFFFFF);
//    HUserInfo->Columns->Items[3]->ColumnColor = TColor(0x00BFFFFF);
//    HUserInfo->Columns->Items[4]->ColumnColor = TColor(0x00BFFFFF);
//  HUserInfo->Columns->Items[5]->ColumnColor = TColor(0x00BFFFFF);

    HUserInfo->Columns->Items[0]->MaxTextLength = 1 ;
    HUserInfo->Columns->Items[1]->MaxTextLength = 8 ;
    HUserInfo->Columns->Items[2]->MaxTextLength = 8 ;
    HUserInfo->Columns->Items[3]->MaxTextLength = 10 ;
//  HUserInfo->Columns->Items[4]->MaxTextLength = 8;
//  HUserInfo->Columns->Items[5]->MaxTextLength = 20;



    HUserInfo->Columns->Items[3]->ControlType << hgctlComboBox;
    HUserInfo->Columns->Items[3]->DropDownList = true;
//    PadItemComboBoxAdd();

    HUserInfo->Options << goEditing;

}
*/
void __fastcall TfrmUserManager::FormDestroy(TObject *Sender)
{
	//delete  HUserInfo;
}
//---------------------------------------------------------------------------
void __fastcall TfrmUserManager::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caHide;
	//Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmUserManager::Button1Click(TObject *Sender)
{
    if( edtConfirm->Text != edtPassword->Text )
    {
		MessageDlg("Password Confirmation error!", mtError, TMsgDlgButtons() << mbOK, 0);
        return;
    }

    TStringList *idLst = new TStringList;
    TStringList *subLst = new TStringList;

    idLst->LoadFromFile("Data\\User.Dat");

    int i = 0;
    for (i = 0; i < idLst->Count; i++)
    {
        subLst->Clear();
        subLst->CommaText = idLst->Strings[i];

        if (subLst->Strings[0].Trim() == edtUserID->Text.Trim())
        {
            subLst->Strings[1] = edtPassword->Text.Trim();
            idLst->Strings[i] = subLst->CommaText ;
            LogEqp->AddLog("-------------------------");
            LogEqp->AddLog("User password change : " + edtUserID->Text.Trim());
            LogEqp->AddLog("-------------------------" );
            idLst->SaveToFile("Data\\User.Dat");
            break;
        }

    }

    if( i >= idLst->Count )
    {
	   MessageDlg("Invalid ID", mtInformation, TMsgDlgButtons() << mbOK, 0);
	}
    else
    {
	   MessageDlg("Change Success.", mtInformation, TMsgDlgButtons() << mbOK, 0);

    }

    delete idLst;
    delete subLst;


}
//---------------------------------------------------------------------------

void __fastcall TfrmUserManager::FormShow(TObject *Sender)
{
	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

