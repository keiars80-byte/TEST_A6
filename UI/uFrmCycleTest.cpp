//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmCycleTest.h"

#include "uLogCommon.h"
#include "uHWEngineObject.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include "uAutoVision.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmCycleTest *frmCycleTest;

static String gname;
static String pname;
//---------------------------------------------------------------------------

__fastcall TfrmCycleTest::TfrmCycleTest(TComponent* Owner)
    : TForm(Owner)
{
	JobList = new TStringList;

	JobDataList->Add("VisionTest2", jbl10, &VisionTest2);

	Delay = 0;
}
//---------------------------------------------------------------------------

void __fastcall TfrmCycleTest::tmrRunTimer(TObject *Sender)
{
	switch(Seq)
	{
		case 0 :
			index = 0;
			Seq++;
			Current = 1;
			tmrRun->Interval = 200;
			LogEqp->AddLog("Cycle test start---------");
			break;

		case 1:
			if (JobDataList->GetState(JobList->Strings[index]) != jbsNone ) break;
			JobDataList->Start(JobList->Strings[index]);
			Seq++;
			break;

		case 2:
			if (JobDataList->GetState(JobList->Strings[index]) != jbsNone ) break;
			SetTimeOut(StrToFloatDef(Edit7->Text,100));
			tmrRun->Interval = 200;
            Seq++;
            break;

		case 3 :
			if( CheckTimeOut() == false ) break;
			tmrRun->Interval = 200;
			index++;
			if (index  < JobList->Count )
            {
				Seq = 1;
            }
            else
				Seq++;
            break;

        case 4 :
            edtCount->Text = IntToStr(Current);
            if (Current >= MaxCount)
            {
				tmrRun->Enabled = false;
				LogEqp->AddLog("Cycle test finished---------");
            }
            Current++;
            index = 0;
            Seq = 1;
			break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmCycleTest::Button1Click(TObject *Sender)
{
	JobList->Clear();

	if( rgHead->ItemIndex == 0 )
	{
		vheadx = "FRONT_LEFT_HEAD";
		vheady = "FRONT_GANTRY";
	}
	else if( rgHead->ItemIndex == 1 )
	{
		vheadx = "FRONT_CENTER_HEAD";
		vheady = "FRONT_GANTRY";
	}
	else if( rgHead->ItemIndex == 2 )
	{
		vheadx = "FRONT_RIGHT_HEAD";
		vheady = "FRONT_GANTRY";
	}
	else if( rgHead->ItemIndex == 3 )
	{
		vheadx = "REAR_LEFT_HEAD";
		vheady = "REAR_GANTRY";
	}
	else if( rgHead->ItemIndex == 4 )
	{
		vheadx = "REAR_CENTER_HEAD";
		vheady = "REAR_GANTRY";
	}
	else if( rgHead->ItemIndex == 5 )
	{
		vheadx = "REAR_RIGHT_HEAD";
		vheady = "REAR_GANTRY";
	}

    if (chkShutterOpen->Checked)    JobList->Add("ShutterOpen");
    if (chkStagePush->Checked)      JobList->Add("MoveToLoadingPos");
    if (chkLiftUp->Checked)         JobList->Add("LiftUp");
	if (chkLiftDown->Checked)       JobList->Add("LiftDown");
    if (chkStagePull->Checked)      JobList->Add("MoveToTestingPos");
	if (chkShutterClose->Checked)   JobList->Add("ShutterClose");


	if (chkPreAlign->Checked)		JobList->Add("PreAlign");

	if( chkVisionTest->Checked)     JobList->Add("VisionTest2");

	vtdelay = StrToIntDef(Edit7->Text,0);
    Seq = 0;

	tmrRun->Enabled = true;

    MaxCount = edtMax->Text.ToInt();

}
//---------------------------------------------------------------------------

void __fastcall TfrmCycleTest::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrRun->Enabled = false;

    Action = caFree;
    delete JobList;
}
//---------------------------------------------------------------------------

void __fastcall TfrmCycleTest::Button3Click(TObject *Sender)
{
	if( rgHead->ItemIndex == 0 )
	{
		vheadx = "FRONT_LEFT_HEAD";
		vheady = "FRONT_GANTRY";
	}
	else if( rgHead->ItemIndex == 1 )
	{
		vheadx = "FRONT_CENTER_HEAD";
		vheady = "FRONT_GANTRY";
	}
	else if( rgHead->ItemIndex == 2 )
	{
		vheadx = "FRONT_RIGHT_HEAD";
		vheady = "FRONT_GANTRY";
	}
	else if( rgHead->ItemIndex == 3 )
	{
		vheadx = "REAR_LEFT_HEAD";
		vheady = "REAR_GANTRY";
	}
	else if( rgHead->ItemIndex == 4 )
	{
		vheadx = "REAR_CENTER_HEAD";
		vheady = "REAR_GANTRY";
	}
	else if( rgHead->ItemIndex == 5 )
	{
		vheadx = "REAR_RIGHT_HEAD";
		vheady = "REAR_GANTRY";
	}

	Edit1->Text = FloatToStr(HWEngine->ReadLP[vheadx]);
	Edit2->Text = FloatToStr(HWEngine->ReadLP[vheady]);

	visiontestx1 = StrToFloatDef(Edit1->Text,0);
	visiontesty1 = StrToFloatDef(Edit2->Text,0);
}
//---------------------------------------------------------------------------

void __fastcall TfrmCycleTest::Button4Click(TObject *Sender)
{
	if( rgHead->ItemIndex == 0 )
	{
		vheadx = "FRONT_LEFT_HEAD";
		vheady = "FRONT_GANTRY";
	}
	else if( rgHead->ItemIndex == 1 )
	{
		vheadx = "FRONT_CENTER_HEAD";
		vheady = "FRONT_GANTRY";
	}
	else if( rgHead->ItemIndex == 2 )
	{
		vheadx = "FRONT_RIGHT_HEAD";
		vheady = "FRONT_GANTRY";
	}
	else if( rgHead->ItemIndex == 3 )
	{
		vheadx = "REAR_LEFT_HEAD";
		vheady = "REAR_GANTRY";
	}
	else if( rgHead->ItemIndex == 4 )
	{
		vheadx = "REAR_CENTER_HEAD";
		vheady = "REAR_GANTRY";
	}
	else if( rgHead->ItemIndex == 5 )
	{
		vheadx = "REAR_RIGHT_HEAD";
		vheady = "REAR_GANTRY";
	}

	Edit3->Text = FloatToStr(HWEngine->ReadLP[vheadx]);
	Edit4->Text = FloatToStr(HWEngine->ReadLP[vheady]);

	visiontestx2 = StrToFloatDef(Edit3->Text,0);
	visiontesty2 = StrToFloatDef(Edit4->Text,0);
}
//---------------------------------------------------------------------------

void _fastcall TfrmCycleTest::VisionTest2(_JobData* JData)
{
	String Log = "";

	switch( JData->Seq )
	{
		case 0 :

			if( vheadx == "FRONT_LEFT_HEAD" )
			{
				gname = "FLGroupSearch";
				pname = "FLPadSearch";
			}
			else if( vheadx == "FRONT_RIGHT_HEAD" )
			{
				gname = "FRGroupSearch";
				pname = "FRPadSearch";
			}
			else if( vheadx == "REAR_LEFT_HEAD" )
			{
				gname = "RLGroupSearch";
				pname = "RLPadSearch";
			}
			else if( vheadx == "REAR_RIGHT_HEAD" )
			{
				gname = "RRGroupSearch";
				pname = "RRPadSearch";
			}

			HWEngine->Move[vheadx] = visiontestx1;
			HWEngine->Move[vheady] = visiontesty1;
			JData->Seq++;
		break;

		case 1 :

			if( HWEngine->IsMoving[vheadx] == true ||
				HWEngine->IsMoving[vheady]    == true )
			{
				break;
			}
			Log = "";
			Log = "Linear Move Position1";
			LogVision->AddLog(Log);
			Log = "";
			Log = "X : " + FloatToStr(HWEngine->ReadLP[vheadx]);
			Log = Log + "  Y : " + FloatToStr(HWEngine->ReadLP[vheady]) ;
			LogVision->AddLog(Log);

			JData->SetTimeOut(vtdelay);
			JData->Seq++;
		break;

		case 2 :

			if( JData->CheckTimeOut() == false ) break;

			JobDataList->Start(gname);

			JData->Seq++;
		break;

		case 3 :


			if( JobDataList->GetState(gname) == jbsRun ) break;

			JData->Seq++;
		break;

		case 4 :

			HWEngine->Move[vheadx] = HWEngine->ReadLP[vheadx] + AutoVision->XPos[cmrFL];
			HWEngine->Move[vheady] = HWEngine->ReadLP[vheady] + AutoVision->YPos[cmrFL];
			JData->Seq++;
		break;

		case 5 :

			if( HWEngine->IsMoving[vheadx] == true ||
				HWEngine->IsMoving[vheady]    == true )
			{
				break;
			}
			Log = "";
			Log = "Position1 Vision Offset Move";
			LogVision->AddLog(Log);
			Log = "";
			Log = "X : " + FloatToStr(HWEngine->ReadLP[vheadx]);
			Log = Log + "  Y : " + FloatToStr(HWEngine->ReadLP[vheady]) ;
			LogVision->AddLog(Log);

			JData->Seq++;
		break;

		case 6 :

			HWEngine->Move[vheadx] = visiontestx2;
			HWEngine->Move[vheady] = visiontesty2;
			JData->Seq++;
		break;

		case 7 :

			if( HWEngine->IsMoving[vheadx] == true ||
				HWEngine->IsMoving[vheady]    == true )
			{
				break;
			}
			Log = "";
			Log = "Linear Move Position2";
			LogVision->AddLog(Log);
			Log = "";
			Log = "X : " + FloatToStr(HWEngine->ReadLP[vheadx]);
			Log = Log + "  Y : " + FloatToStr(HWEngine->ReadLP[vheady]) ;
			LogVision->AddLog(Log);

			JData->SetTimeOut(vtdelay);

			JData->Seq++;
		break;

		case 8 :

			if( JData->CheckTimeOut() == false ) break;
			JobDataList->Start(pname);
			JData->Seq++;
		break;

		case 9 :

			if( JobDataList->GetState(pname) == jbsRun ) break;

			JData->Seq++;
		break;

		case 10 :

			HWEngine->Move[vheadx] = HWEngine->ReadLP[vheadx] + AutoVision->XPos[cmrFL];
			HWEngine->Move[vheady] = HWEngine->ReadLP[vheady] + AutoVision->YPos[cmrFL];
			JData->Seq++;
		break;

		case 11 :

			if( HWEngine->IsMoving[vheadx] == true ||
				HWEngine->IsMoving[vheady]    == true )
			{
				break;
			}
			Log = "";
			Log = "Position2 Vision Offset Move";
			LogVision->AddLog(Log);
			Log = "";
			Log = "X : " + FloatToStr(HWEngine->ReadLP[vheadx]);
			Log = Log + "  Y : " + FloatToStr(HWEngine->ReadLP[vheady]) ;
			LogVision->AddLog(Log);
			JData->Stop();
		break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmCycleTest::Button2Click(TObject *Sender)
{
	tmrRun->Enabled = false;	
}
//---------------------------------------------------------------------------

void __fastcall TfrmCycleTest::FormShow(TObject *Sender)
{
	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void TfrmCycleTest::SetTimeOut(int Time)
{
	TimeStamp = GetCurrentTime();
	Delay     = Time;
}
//---------------------------------------------------------------------------

bool TfrmCycleTest::CheckTimeOut()
{
	if( GetCurrentTime() - TimeStamp > Delay ) return true;
	else                                       return false;
}
//---------------------------------------------------------------------------


