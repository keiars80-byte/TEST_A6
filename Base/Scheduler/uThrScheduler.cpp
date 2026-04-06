//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uThrScheduler.h"
#include "uJobDataList.h"

#pragma package(smart_init)
//---------------------------------------------------------------------------

//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
///
//      Synchronize(&UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall thScheduler::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------

_thScheduler *thScheduler ;

__fastcall _thScheduler::_thScheduler(bool CreateSuspended)
    : TThread(CreateSuspended)
{
	FreeOnTerminate = true;
	SleepTime = 30;	// 10 -> 30 // 200310

//	JobDataList = new _JobDataList;

//	CoInitialize(NULL);
}

void _thScheduler::SetSleepTime(int ms)
{
	SleepTime = ms;
}
//---------------------------------------------------------------------------
void __fastcall _thScheduler::Execute()
{
	//---- Place thread code here ----
	while(Terminated == false)
	{
		::SleepEx(SleepTime, false);
		Synchronize(&JobExecute);
		//Application->ProcessMessages();
	}
}
//---------------------------------------------------------------------------

__fastcall _thScheduler::~_thScheduler()
{
//	delete JobDataList;

//	CoUninitialize();
}
//---------------------------------------------------------------------------

void __fastcall _thScheduler::JobExecute()
{
	JobDataList->Execute();
}
//---------------------------------------------------------------------------

