//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmAlarm_CSOT.h"

#include "uXMLAlarmDataList.h"

#include "uCommon.h"
#include "uHWEngineObject.h"
#include "uJobDataList.h"

#include "uDMCIMComm.h"

#include "uAutoRun.h"
#include "clsEMSInterlock.h"
#include "dm_FDC.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TFrmAlarmCSOT *FrmAlarmCSOT;
//---------------------------------------------------------------------------
__fastcall TFrmAlarmCSOT::TFrmAlarmCSOT(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TFrmAlarmCSOT::FormShow(TObject *Sender)
{
	Alarm();
}
//---------------------------------------------------------------------------

void __fastcall TFrmAlarmCSOT::FormClose(TObject *Sender, TCloseAction &Action)
{
	AlarmList->ResetAllAlarm();
//	JobDataList->Start("EMGCheck");
	Action = caFree;
	FrmAlarmCSOT = NULL;
}
//---------------------------------------------------------------------------
void __fastcall TFrmAlarmCSOT::Alarm()
{
	grdAlarm->ColCount = 5;
	grdAlarm->RowCount = 2;

	grdAlarm->ColWidths[0] = 180;
	grdAlarm->ColWidths[1] = 80;
	grdAlarm->ColWidths[2] = 80;
	grdAlarm->ColWidths[3] = 400;
	grdAlarm->ColWidths[4] = 50;

	grdAlarm->Cells[0][0] = "Time";
	grdAlarm->Cells[1][0] = "Level";
	grdAlarm->Cells[2][0] = "ID";
	grdAlarm->Cells[3][0] = "Text";
	grdAlarm->Cells[4][0] = "Confirm";

	int Count = AlarmList->GetChildCount("DATASECTION|ALARM");
//	if( Count == 0 )
//	{
//		Close();
//		return;
//	}

	grdAlarm->RowCount = Count + 1;
	int Index = 1;

	TiXmlElement *Node = AlarmList->GetNode("DATASECTION|ALARM");

	for( Node = Node->FirstChildElement();
			 Node;
			 Node = Node->NextSiblingElement() )
	{
		if (grdAlarm->HasButton(4,Index) == false)
		{
			grdAlarm->AddButton(4, Index, grdAlarm->ColWidths[4] - 2,grdAlarm->RowHeights[Index] - 2, "Confirm", haCenter, vaCenter) ;
		}
		grdAlarm->Cells[0][Index] = Node->Attribute("Time");
		grdAlarm->Cells[1][Index] = Node->Attribute("Heavy");
		grdAlarm->Cells[2][Index] = Node->Attribute("ID");
		grdAlarm->Cells[3][Index] = Node->Attribute("Message");
		String AlarmCheck = Node->Attribute("ID");
		if( AlarmCheck == "9010" || AlarmCheck == "9011" )
		{
         	FDC_DATA.DcolAlarm = "1";
        }
		AlarmList->LastAlarmNode = Node;
		Index++;
	}

	if( AlarmList->LastAlarmNode == NULL ) return;

	if( AlarmList->LastAlarmData["Heavy"].UpperCase() == "2" )
	{
		RunMode = Mode_None;

	    JobDataList->Stop("AutoRunSeq");
	    JobDataList->Stop("ModeLoading");
	    JobDataList->Stop("ModeUnloading");
	    JobDataList->Stop("ModeExchange");
	    JobDataList->Stop("MakeLoadReadyPos");
	    JobDataList->Stop("ModeAlign");

	    JobDataList->StopLevel(jbl10);
	    JobDataList->StopLevel(jbl9);

		HWEngine->AllStop(); // Kevin Add : AllStop Hardware on alarm
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmAlarmCSOT::grdAlarmButtonClick(TObject *Sender, int ACol, int ARow)   
{
	TAdvStringGrid* Grid = (TAdvStringGrid*) Sender;

	String TimeData = Grid->Cells[0][ARow];
	String IDData   = Grid->Cells[2][ARow];

	AlarmList->AlarmReset(IDData);
	Alarm();
}
//---------------------------------------------------------------------------

void __fastcall TFrmAlarmCSOT::grdAlarmCanEditCell(TObject *Sender, int ARow, int ACol,
          bool &CanEdit)
{
	if( ARow == 0 )
	{
		CanEdit = false ;
		return;
	}

	if( ACol == 4 ) CanEdit = true;
	else            CanEdit = false ;	
}
//---------------------------------------------------------------------------  

void __fastcall TFrmAlarmCSOT::btnCloseClick(TObject *Sender)
{
//	AlarmList->ResetAllAlarm();
	// Kevin Add 2015.01.14 : Sensor check add
	JobDataList->Start("ChkCDA");
	JobDataList->Start("ChkVAC");
	JobDataList->Start("ChkVIS");
	JobDataList->Start("ChkISOLATOR");
	// Kevin Add 2015.07.09 : FFU check add
//	JobDataList->Start("ChkFFU");

	EMSInterlock->mFireEvent = false;

    FDC_DATA.DcolAlarm = "0";

	if( EMSInterlock != NULL )
	{
		EMSInterlock->EMO_RESET = true;
	}

	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmAlarmCSOT::btnBuzzerOffClick(TObject *Sender)
{
	HWEngine->OnOff["BUZZER_1"]     = ioOff;
	HWEngine->OnOff["BUZZER_2"]     = ioOff;
	HWEngine->OnOff["BUZZER_3"]     = ioOff;
}
//---------------------------------------------------------------------------

void __fastcall TFrmAlarmCSOT::btnEmgRecoveryClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to execute EMG Recovery?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	if( JobDataList->GetState("PowerOnInit") != jbsRun )
	{
		JobDataList->Start("PowerOnInit");
	}
	else
	{
		MessageDlg("Emergency Recovery is already running!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
    }
}
//---------------------------------------------------------------------------


void __fastcall TFrmAlarmCSOT::grdAlarmClickCell(TObject *Sender, int ARow, int ACol)

{
	String AlarmName = grdAlarm->Cells[2][ARow];
	String sFileName = AlarmName + ".ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Data\\AlarmDesctription\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);

	}
	else
	{
		memDescription->Lines->Clear();
		TStringList *List = new TStringList();
		List->LoadFromFile(Path);
		for(int i = 0; i < List->Count; i++)
		{
			memDescription->Lines->Add(List->Strings[i]);
		}
		delete List;
    }
}
//---------------------------------------------------------------------------

