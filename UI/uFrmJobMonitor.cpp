//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmJobMonitor.h"

#include "uJobDataList.h"

#include "uFrmJobControl.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TFrmJobMonitor *FrmJobMonitor;

#define LBL_NO      0
#define LBL_NAME    1
#define LBL_STATUS  2
#define LBL_SEQ     3
//#define LBL_START   4
//#define LBL_STOP  5

#define LBL_LEVEL   4

//---------------------------------------------------------------------------
__fastcall TFrmJobMonitor::TFrmJobMonitor(TComponent* Owner)
	: TForm(Owner)
{
	grdJob->Parent = this;
	grdJob->Align  = alClient;

	sOldFindStr = "";
	bFind       = false;

	stList = new TStringList;

	tmrMonitoring->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobMonitor::FormShow(TObject *Sender)
{
	InitGrid();
	LoadData();

	tmrMonitoring->Enabled = true;
}
//---------------------------------------------------------------------------

void TFrmJobMonitor::InitGrid()
{
	grdJob->ColCount = 5;
	grdJob->RowCount = 2;
	grdJob->FixedCols = 0;
	grdJob->DefaultRowHeight  = 25;
	grdJob->Font->Size = 10;

	grdJob->Cells[ LBL_NO         ]       [1] = "";
	grdJob->Cells[ LBL_NAME       ]       [1] = "";
	grdJob->Cells[ LBL_STATUS     ]       [1] = "";
	grdJob->Cells[ LBL_SEQ        ]       [1] = "";
	grdJob->Cells[ LBL_LEVEL      ]       [1] = "";

	grdJob->ColWidths[ LBL_NO         ] = 30;
	grdJob->ColWidths[ LBL_NAME       ] = 300;
	grdJob->ColWidths[ LBL_STATUS     ] = 90;
	grdJob->ColWidths[ LBL_LEVEL      ] = 70;

	grdJob->Options << goRowSelect;//true
	grdJob->Options >> goRangeSelect;//false;
	grdJob->Options << goEditing;//true

	grdJob->Cells[ LBL_NO         ]       [0] = "No";
	grdJob->Cells[ LBL_NAME       ]       [0] = "Name";
	grdJob->Cells[ LBL_STATUS     ]       [0] = "Status";
	grdJob->Cells[ LBL_SEQ        ]       [0] = "Seq";
	grdJob->Cells[ LBL_LEVEL      ]       [0] = "Level";

	grdJob->Options >> goEditing ;
	grdJob->Options << goRowSelect ;

//	    grdJob->Columns->Items[LBL_SEQ]->ColumnHAlignment         = taCenter;

	grdJob->OnDblClick        = grdJobDblClick;    //event;
}
//---------------------------------------------------------------------------

void TFrmJobMonitor::LoadData()
{
	stList->Clear() ;
	JobDataList->GetJobList(stList);

	int Row = 1;
	for (int nRow = 1; nRow <= stList->Count ; nRow++)
	{
		if (grdJob->RowCount <= Row)
			grdJob->RowCount++;

		String Name = stList->Strings[Row - 1];

		grdJob->Cells[ LBL_NO      ][Row]  = Row;
		grdJob->Cells[ LBL_NAME    ][Row]  = Name;

		switch(JobDataList->GetState(Name))
		{
			case jbsRun:
				grdJob->Cells[ LBL_STATUS     ][Row]    = "RUN";
				break;
			case jbsPause:
				grdJob->Cells[ LBL_STATUS     ][Row]    = "PAUSE";
				break;
			case jbsError:
				grdJob->Cells[ LBL_STATUS     ][Row]    = "ERROR";
				break;
			case jbsNone:
				grdJob->Cells[ LBL_STATUS     ][Row]    = "NONE";
				break;
		}

		grdJob->Cells[ LBL_SEQ     ][Row]  = IntToStr(JobDataList->GetSeq(Name));
		grdJob->Cells[ LBL_LEVEL   ][Row]  = IntToStr(JobDataList->GetLevel(Name));

		Row++;
	}

	stList->Clear();
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobMonitor::grdJobDblClick(TObject *Sender)
{
	sbtnJobControlClick(Sender);
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobMonitor::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrMonitoring->Enabled = false;
	delete stList;

	Action = caFree;
	FrmJobMonitor = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobMonitor::tmrMonitoringTimer(TObject *Sender)
{
	tmrMonitoring->Enabled = false;

	for (int i = 1; i < grdJob->RowCount ; i++)
	{
		String Name = grdJob->Cells[ LBL_NAME     ][i] ;
		if (Name == "")  return ;
		grdJob->Cells[ LBL_SEQ        ][i]    = IntToStr(JobDataList->GetSeq(Name));

		switch(JobDataList->GetState(Name))
		{
			case jbsRun:
				grdJob->Cells[ LBL_STATUS     ][i]    = "RUN";
				break;
			case jbsPause:
				grdJob->Cells[ LBL_STATUS     ][i]    = "PAUSE";
				break;
			case jbsError:
				grdJob->Cells[ LBL_STATUS     ][i]    = "ERROR";
				break;
			case jbsNone:
				grdJob->Cells[ LBL_STATUS     ][i]    = "NONE";
				break;
		}
	}

	tmrMonitoring->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobMonitor::btnCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobMonitor::sbtnJobControlClick(TObject *Sender)
{
	TFrmJobControl* FrmJob = new TFrmJobControl(this, grdJob->Cells[ LBL_NAME     ][grdJob->Row]);

	FrmJob->Show();
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobMonitor::sbtnFindJobClick(TObject *Sender)
{
	String sFindStr = edtFindJob->Text.UpperCase();
	String sOriStr = "";
	int    iFindIdx = 0;

	if( sFindStr == "" )
	{
		MessageDlg("Please input strings to find.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( sFindStr == sOldFindStr && bFind == true )
		iFindIdx = grdJob->Row + 1;
	else if( sFindStr == sOldFindStr && bFind == false )
		iFindIdx = grdJob->Row;
	else
		iFindIdx = 1;

	for( int row = iFindIdx; row < grdJob->RowCount; row++ )
	{
		sOriStr = grdJob->Cells[LBL_NAME][row].UpperCase();
		int nFindName = sOriStr.Pos(sFindStr);

		if(  nFindName > 0 )
		{
			grdJob->Row = row;
			bFind = true;
			break;
		}
		if( row == grdJob->RowCount - 1 )
		{
			sFindStr = "";
			String tmpStr = "Search string '" + sFindStr + "' not found";
			MessageDlg(tmpStr, mtInformation, TMsgDlgButtons() << mbOK, 0);
			bFind = false;
		}
	}

	sOldFindStr = sFindStr;
}
//---------------------------------------------------------------------------

void __fastcall TFrmJobMonitor::edtFindJobKeyDown(TObject *Sender, WORD &Key, TShiftState Shift)
{
	if( Key == 13 ) // 13 = Enter
	{
		sbtnFindJobClick(Sender);
	}
}
//---------------------------------------------------------------------------

