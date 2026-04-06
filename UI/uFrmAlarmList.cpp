//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmAlarmList.h"
#include "uXMLAlarmDataList.h"

#include "uCommon.h"
#include "uJobDataList.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TfrmAlarmList *frmAlarmList;
//---------------------------------------------------------------------------
__fastcall TfrmAlarmList::TfrmAlarmList(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void TfrmAlarmList::LoadData()
{
    TStringList *AlmData = new TStringList;
    TStringList *SubData = new TStringList;

    String Path = ExtractFilePath(Application->ExeName);

    AlmData->LoadFromFile(Path + "Data\\AlarmData.dat");

    adsAlarm->ColCount = 4;
    adsAlarm->FixedCols = 0;

    adsAlarm->ColWidths[0] = 50;
    adsAlarm->ColWidths[1] = 200;
    adsAlarm->ColWidths[2] = 60;
    adsAlarm->ColWidths[3] = 250;

    adsAlarm->Cells[0][0] = "ID";
    adsAlarm->Cells[1][0] = "Message";
    adsAlarm->Cells[2][0] = "H/L";
    adsAlarm->Cells[3][0] = "Action";

    int Row = 1;
    for (int i = 0; i < AlmData->Count; i++)
    {
        String tmp = AlmData->Strings[i];
        tmp = Trim(tmp);

        if (tmp == "") continue;

		SubData->Clear();

		SubData->StrictDelimiter = true;
		SubData->Delimiter = ',';
		SubData->DelimitedText = tmp;

        if (adsAlarm->RowCount - 1 < Row)
        {
            adsAlarm->RowCount = adsAlarm->RowCount + 1;
        }
        adsAlarm->Cells[0][Row] = SubData->Strings[0];
        adsAlarm->Cells[1][Row] = SubData->Strings[1];
        adsAlarm->Cells[2][Row] = SubData->Strings[2];
        adsAlarm->Cells[3][Row] = SubData->Strings[3];

        Row++;

    }
    delete AlmData;
    delete SubData;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarmList::FormShow(TObject *Sender)
{
    LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarmList::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmAlarmList= NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarmList::SpeedButton1Click(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarmList::btnSearchClick(TObject *Sender)
{
    String almCode = edtAlarmCode->Text.Trim();
    if (almCode == "") return;

    for (int i = 0; i < adsAlarm->RowCount; i++)
    {
        String Code = adsAlarm->Cells[0][i] ;
        if (Trim(Code) == almCode)
        {
            adsAlarm->Row = i;
            return;
        }
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarmList::edtAlarmCodeKeyDown(TObject *Sender, WORD &Key,
        TShiftState Shift)
{
    if (Key == VK_RETURN)
    {
		btnSearch->Click() ;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmAlarmList::Button1Click(TObject *Sender)
{
	AlarmList->Alarm(adsAlarm->Cells[0][adsAlarm->Row]);
}
//---------------------------------------------------------------------------

