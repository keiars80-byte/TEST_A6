//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmRepeatTest.h"

#include "uJobDataList.h"
#include "uLogCommon.h"

#include "uXMLPosData.h"

#include "uLanguageConvertor.h"  // Kevin add : Language convertor

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmRepeatTest *FrmRepeatTest;
//---------------------------------------------------------------------------
__fastcall TFrmRepeatTest::TFrmRepeatTest(TComponent* Owner)
	: TForm(Owner)
{
	JobList = new TStringList;
	tmrRun->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::FormShow(TObject *Sender)
{
	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;
	JobDataList->Stop("RepeatIndexMotor");
	if( JobList ) delete JobList;

	Action = caFree;
	FrmRepeatTest = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::sbtnStopClick(TObject *Sender)
{
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	for( int i = 0; i < JobList->Count; i++ )
	{
		JobDataList->Stop(JobList->Strings[i]);
	}
	JobDataList->Stop("RepeatIndexMotor");
	JobList->Clear();
	Seq = 0;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button2Click(TObject *Sender)
{
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	JobList->Clear();

	Seq = 0;
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);

	JobList->Add("GuidePush");
	JobList->Add("GuidePull");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button3Click(TObject *Sender)
{
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	JobList->Clear();

	Seq = 0;
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);

	JobList->Add("AlignPush");
	JobList->Add("AlignPull");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button6Click(TObject *Sender)
{
	JobDataList->Variable["PreAlign_Manual"]["Type"] = "TwoGlass";
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	JobList->Clear();

	Seq = 0;
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);

	JobList->Add("GuidePush");
	JobList->Add("AlignPush");

	JobList->Add("GuidePull");
	JobList->Add("AlignPull");

	tmrRun2->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button7Click(TObject *Sender)
{
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	Seq = 0;
	JobList->Clear();
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);
	JobList->Add("PreAlign");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button5Click(TObject *Sender)
{
	JobDataList->Variable["PreAlign_Manual"]["Type"] = "TwoGlass";
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	JobList->Clear();

	Seq = 0;
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);
	JobDataList->Stop("ClampUp");
    JobDataList->Stop("ClampDown");
	JobList->Add("ClampUp");
	JobList->Add("ClampDown");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::tmrRunTimer(TObject *Sender)
{
	tmrRun->Enabled = false;

	switch(Seq)
	{
		case 0 :
			index = 0;
			Seq++;
			Current = 1;
			tmrRun->Interval = 200;
			LogEqp->AddLog("Repeat test start---------");
			break;

		case 1:
			if (JobDataList->GetState(JobList->Strings[index]) != jbsNone ) break;
			JobDataList->Start(JobList->Strings[index]);
			Seq++;
			break;

		case 2:
			if (JobDataList->GetState(JobList->Strings[index]) != jbsNone ) break;
			SetTimeOut(StrToFloatDef(edtDelay->Text,100));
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
			pnlCount->Caption = IntToStr(Current);
			LogEqp->AddLog("[Repeat Test] Count :" + IntToStr(Current) + " / " + IntToStr(MaxCount));
			if (Current >= MaxCount)
            {
				tmrRun->Enabled = false;
				LogEqp->AddLog("Repeat test finished---------");
				Seq = 0;
				return;
			}

			
			Current++;
			index = 0;
			Seq = 1;
			break;
	}

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::tmrRun2Timer(TObject *Sender)
{
	tmrRun2->Enabled = false;

	switch(Seq)
	{
		case 0 :
			index = 0;
			Seq++;
			Current = 1;
			tmrRun2->Interval = 200;
			LogEqp->AddLog("Repeat test start---------");
			break;

		case 1:
			if (JobDataList->GetState(JobList->Strings[index]) != jbsNone ) break;
			if (JobDataList->GetState(JobList->Strings[index+1]) != jbsNone ) break;
			JobDataList->Start(JobList->Strings[index]);
			JobDataList->Start(JobList->Strings[index+1]);
			Seq++;
			break;

		case 2:
			if (JobDataList->GetState(JobList->Strings[index]) != jbsNone ) break;
			if (JobDataList->GetState(JobList->Strings[index+1]) != jbsNone ) break;
			SetTimeOut(StrToFloatDef(edtDelay->Text,100));
			tmrRun2->Interval = 200;
			Seq++;
			break;

		case 3 :
			if( CheckTimeOut() == false ) break;
			tmrRun2->Interval = 200;
            index+=2;
            if (index  < JobList->Count )
			{
				Seq = 1;
			}
			else
				Seq++;
			break;

		case 4 :
			pnlCount->Caption = IntToStr(Current);
			if (Current >= MaxCount)
            {
				tmrRun2->Enabled = false;
				LogEqp->AddLog("Repeat test finished---------");
				Seq = 0;
				return;
			}
            Current++;
			index = 0;
			Seq = 1;
			break;
	}

	tmrRun2->Enabled = true;
}
//---------------------------------------------------------------------------

void TFrmRepeatTest::SetTimeOut(int Time)
{
	TimeStamp = GetCurrentTime();
	Delay     = Time;
}
//---------------------------------------------------------------------------

bool TFrmRepeatTest::CheckTimeOut()
{
	if( GetCurrentTime() - TimeStamp > Delay ) return true;
	else                                       return false;
}
//---------------------------------------------------------------------------


void __fastcall TFrmRepeatTest::Button1Click(TObject *Sender)
{
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	JobList->Clear();

	Seq = 0;
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);

	JobList->Add("LiftUp");
	JobList->Add("LiftDown");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button4Click(TObject *Sender)
{
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	JobList->Clear();

	Seq = 0;
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);

	JobList->Add("ShutterOpen");
	JobList->Add("ShutterClose");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------


void __fastcall TFrmRepeatTest::Button8Click(TObject *Sender)
{
	LogEqp->AddLog("Index Repeat test strat ---------");
	JobDataList->Variable["RepeatIndexMotor"]["NewPos_0"]   = PosData->Value["STAGE_POS"]["Angle 0"  ]["Value"];
	JobDataList->Variable["RepeatIndexMotor"]["NewPos_180"] = PosData->Value["STAGE_POS"]["Angle 180"]["Value"];
	JobDataList->Start("RepeatIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button9Click(TObject *Sender)
{
	LogEqp->AddLog("Index Repeat test stop ---------");
	JobDataList->Stop("RepeatIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button10Click(TObject *Sender)
{
 	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	JobList->Clear();

	Seq = 0;
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);

	JobList->Add("MakeRunReadyPos");
	JobList->Add("MakeLoadReadyPos");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button11Click(TObject *Sender)
{
	JobDataList->Variable["PreAlign_Manual"]["Type"] = "Full_Glass";
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	Seq = 0;
	JobList->Clear();
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);
	JobList->Add("PreAlign_Manual");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button12Click(TObject *Sender)
{
	JobDataList->Variable["PreAlign_Manual"]["Type"] = "TwoGlass";
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	Seq = 0;
	JobList->Clear();
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);
	JobList->Add("PreAlign_Manual");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button13Click(TObject *Sender)
{
	JobDataList->Variable["PreAlign_Manual"]["Type"] = "One_HalfGlass";
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	Seq = 0;
	JobList->Clear();
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);
	JobList->Add("PreAlign_Manual");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmRepeatTest::Button14Click(TObject *Sender)
{
	JobDataList->Variable["PreAlign_Manual"]["Type"] = "Two_HalfGlass";
	tmrRun->Enabled = false;
	tmrRun2->Enabled = false;

	Seq = 0;
	JobList->Clear();
	Delay = edtDelay->Text.ToIntDef(0);
	MaxCount = edtCount->Text.ToIntDef(0);
	JobList->Add("PreAlign_Manual");

	tmrRun->Enabled = true;
}
//---------------------------------------------------------------------------

