//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uLogAlarmHistory.h"

#include <memory>
#include <IniFiles.hpp>

//---------------------------------------------------------------------------

#pragma package(smart_init)

thAlarmHistory *AlarmHistory;
//---------------------------------------------------------------------------

__fastcall thAlarmHistory::thAlarmHistory(bool CreateSuspended)
    : TThread(CreateSuspended)
{
//    CreateSuspended = true;
	CrSection = new TCriticalSection;
    LogList = new TStringList;

    // default data set
//    mPath       = ExtractFilePath(Application->ExeName) + "ProberLog\\";
	String spath = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(spath));
	mPath = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\ProberLog\\";

	mFileName   = "AlarmHistory.Log" ;
	mfs         = NULL;
	mViewMemo   = NULL;
	FreeOnTerminate = false;
	mMaxLines = 500;
	mViewEnable   = false;

	// Need to check log file exist here.
	// if it has not, create log file
	// 180405 fixed by james
	if( DirectoryExists(mPath) == false )	ForceDirectories(mPath);
	if( true == FileExists(mPath + mFileName))
	{
		LogList->LoadFromFile(mPath + mFileName);
	}
	else
	{
		LogList->SaveToFile(mPath + mFileName);
	}
	//
	/* Original Code - 180405
	   LogList->LoadFromFile(mPath + mFileName);
	*/
}
//---------------------------------------------------------------------------

__fastcall thAlarmHistory::~thAlarmHistory()
{
	m_bExit = true;

	delete LogList;
	delete CrSection;
}
//---------------------------------------------------------------------------

void __fastcall thAlarmHistory::ViewSync()
{
	try
    {
        if (mViewEnable == false) return;
        if (mViewMemo   == NULL)
        {
			return;
        }

        if (LogList->Count > mMaxLines)
        {
            while(LogList->Count > mMaxLines)
            {
                LogList->Delete(0);
            }
        }

        if (mViewMemo->Text != LogList->Text )
        {
            mViewMemo->Lines->BeginUpdate();
            mViewMemo->Clear();
            mViewMemo->Text  = LogList->Text  ;
            PostMessage(mViewMemo->Handle, WM_VSCROLL, SB_BOTTOM, 0);
            mViewMemo->Lines->EndUpdate() ;
            SaveToFile();
        }
    }
    catch(...)
    {
        mViewMemo->Clear();
//        MessageDlg("Error ", mtWarning, TMsgDlgButtons() << mbOK, 0);
    }
}
//---------------------------------------------------------------------------

void thAlarmHistory::AddLog(String strLog)
{
	CrSection->Acquire();
	try
	{
    	LogList->Add(strLog);
        ViewSync();
	}
	__finally
	{
		CrSection->Release() ;
	}
}
//---------------------------------------------------------------------------

void    thAlarmHistory::SetViewMemo(TMemo* Compoent)
{
	mViewMemo = Compoent;
}
//---------------------------------------------------------------------------

TMemo*  thAlarmHistory::GetViewMemo()
{
	return mViewMemo;
}
//---------------------------------------------------------------------------

void    thAlarmHistory::SetView(bool Enable)
{
	if (Enable == true && mViewMemo   == NULL)
	{
		MessageDlg("Memo is not set.", mtWarning, TMsgDlgButtons() << mbOK, 0);

		return;
	}

	mViewEnable = Enable;
	mViewMemo->Lines-> LoadFromFile(mPath + mFileName);
}
//---------------------------------------------------------------------------

bool  thAlarmHistory::GetView()
{
	return mViewEnable;
}
//---------------------------------------------------------------------------

void __fastcall thAlarmHistory::SaveToFile()
{
	LogList->SaveToFile(mPath + mFileName);
}
//---------------------------------------------------------------------------

void __fastcall thAlarmHistory::Execute()
{
	m_bExit = false;

    //---- Place thread code here ----
    while(Terminated == false)
	{
		::SleepEx(100, false);

		try
		{
			//Synchronize(&ViewSync);
		}
		catch(Exception &e)
		{
            //
        }

		if( true == m_bExit )
		{
			this->Terminate();
			break;
        }
    };

	delete CrSection;

    LogList->Clear();
    delete LogList;
}
//---------------------------------------------------------------------------

