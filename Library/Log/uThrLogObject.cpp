//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uThrLogObject.h"

#include <stdio.h>

#include <memory>
#include <IniFiles.hpp>

#pragma package(smart_init)
//---------------------------------------------------------------------------

//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
//
//      Synchronize(&UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall TLogObject::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------

__fastcall TLogObject::TLogObject(bool CreateSuspended)
	: TThread(CreateSuspended)
{
	mFormat     = "HH:NN:SS:zzz";
//	mPath       = ExtractFilePath(Application->ExeName) + "ProberLog\\";

	String spath = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(spath));
	mPath = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\ProberLog\\";

	mFileName   = "Default.Log" ;

	mViewEnable = false;

	mForwardObject = NULL;
	mViewMemo      = NULL;

	CrLog     = new TCriticalSection;
	mLogList  = new TStringList;
}
//---------------------------------------------------------------------------

__fastcall TLogObject::~TLogObject()
{
	m_bExit = true;
	WaitForSingleObject(this, 2000);

	if( mFStream ) delete mFStream;
	this->FreeOnTerminate = false;
	this->Terminate();
//	this->WaitFor();

	if( CrLog     ) delete CrLog;
	if( mLogList  ) delete mLogList;
}
//---------------------------------------------------------------------------

void TLogObject::SetName()
{
	THREADNAME_INFO info;
	info.dwType = 0x1000;
	info.szName = "LogObject";
	info.dwThreadID = -1;
	info.dwFlags = 0;

	__try
	{
		RaiseException( 0x406D1388, 0, sizeof(info)/sizeof(DWORD),(DWORD*)&info );
	}
	__except (EXCEPTION_CONTINUE_EXECUTION)
	{
		//
	}
}
//---------------------------------------------------------------------------

void __fastcall TLogObject::Execute()
{
	m_bExit = false;
	SetName();
	//---- Place thread code here ----

	while( Terminated == false )
	{
		::SleepEx(10, false);

		try
		{
//			Synchronize(&ViewSync);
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
}
//---------------------------------------------------------------------------

TLogObject* TLogObject::GetForward()
{
	return mForwardObject;
}
//---------------------------------------------------------------------------

void TLogObject::SetForward(TLogObject* LogObject)
{
	mForwardObject = LogObject;
}
//---------------------------------------------------------------------------

String TLogObject::GetLogPath()
{
	WORD yy, mm, dd;

	DecodeDate(Now(), yy, mm, dd);

	String tPath;
	tPath = mPath + IntToStr(yy) + "\\" + IntToStr(mm) + "\\" + IntToStr(dd);

	return tPath;
}
//---------------------------------------------------------------------------

bool TLogObject::GetViewEnable()
{
	return mViewEnable;
}
//---------------------------------------------------------------------------

void TLogObject::SetViewEnable(bool Enable)
{
	if( Enable == true && mViewMemo   == NULL )
	{
		MessageDlg("Invalid MEMO", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	mViewEnable = Enable;
}
//---------------------------------------------------------------------------

int TLogObject::GetViewMaxLines()
{
	return mViewMaxLines;
}
//---------------------------------------------------------------------------

void TLogObject::SetViewMaxLines(int MaxLines)
{
	mViewMaxLines = MaxLines;
}
//---------------------------------------------------------------------------

String TLogObject::GetFormat()
{
	return mFormat;
}
//---------------------------------------------------------------------------

void TLogObject::SetFormat(String formatdata)
{
	mFormat = formatdata;
}
//---------------------------------------------------------------------------

String TLogObject::GetFileName()
{
	return mFileName;
}
//---------------------------------------------------------------------------

void TLogObject::SetFileName(String name)
{
	mFileName = name;
}
//---------------------------------------------------------------------------

int TLogObject::GetMaxFileSize()
{
	return mMaxFileSize;
}
//---------------------------------------------------------------------------

void TLogObject::SetMaxFileSize(int size)
{
	mMaxFileSize = size;
}
//---------------------------------------------------------------------------

TMemo* TLogObject::GetViewMemo()
{
	return mViewMemo;
}
//---------------------------------------------------------------------------

void TLogObject::SetViewMemo(TMemo* Compoent)
{
	mViewMemo = Compoent;

	if (mViewMemo != NULL)
	{
		mViewMemo->OnDblClick = ExternalView;
	}
}
//---------------------------------------------------------------------------

void __fastcall TLogObject::AddLog(AnsiString StrLog)
{
	CrLog->Enter();

	if( mFormat != "" )
	{
		StrLog = "[" + FormatDateTime(mFormat, Now()) + "]   " + StrLog;
	}

	if( mViewEnable == true )
	{
		mLogList->Add(StrLog);
	}

	SaveToFile(StrLog);

	ViewSync();

	CrLog->Leave();

	if( mForwardObject != NULL )
	{
		mForwardObject->AddForwardLog(StrLog);
	}
}
//---------------------------------------------------------------------------

void __fastcall TLogObject::AddForwardLog(AnsiString StrLog)
{
	CrLog->Enter();

	if( mViewEnable == true )
	{
		mLogList->Add(StrLog);
	}
	SaveToFile(StrLog);
//	ViewSync();

	CrLog->Leave();
}
//---------------------------------------------------------------------------

void __fastcall TLogObject::SaveToFile(AnsiString StrLog)
{
	DateChange();
	mFStream->Write(StrLog.c_str(), StrLog.Length()  ) ;
	mFStream->Write("\r\n", 2);
}
//---------------------------------------------------------------------------

void __fastcall TLogObject::DateChange()
{
	String tPath;

	tPath = GetLogPath();

	if (DirectoryExists(tPath) == false)
	{
		ForceDirectories(tPath);
	}

	String tName;
	tName = tPath + "\\" + mFileName;

	TFileStream *tempFs;

	if (Trim(tName) != Trim(mCurrentFileName))
    {
		if (mFStream != NULL)
        {
			delete mFStream;
            mFStream = NULL;
        }

		if (FileExists(tName) == false)
        {
			mFStream = new TFileStream(tName, fmCreate | fmShareDenyWrite    );
            mCurrentFileName =  tName ;
            delete mFStream;
            // 2012-04-23 JHCho
			// fmcreate 파일 생성시 외부에서 file을 열어 log를 볼수 없다.
            mFStream = new TFileStream(tName, fmOpenReadWrite | fmShareDenyWrite    );

        }
        else
        {
			mFStream = new TFileStream(tName, fmOpenReadWrite | fmShareDenyWrite    );
            mCurrentFileName =  tName ;
        }
        mFStream->Seek(0, soFromEnd );
    }

	if ((mFStream->Size >= mMaxFileSize * 1024 * 1024) && (mMaxFileSize != 0))
	{
        if (mFStream != NULL)
        {
            delete mFStream;
            mFStream = NULL;
        }

        // 지정한 용량을 초과하면 file 명 뒤에 HHMMSS 붙여 이름을 변경
		String newFileName = mCurrentFileName + "." + FormatDateTime("HHNNSS", Now());

		if (FileExists(newFileName) == true)
        {
            char ch[13];
			tmpnam(ch);
			// 변경한 이름이 중복 될 경우 임의의 13자리 문자열을 생성하여 이름 추가
			newFileName =   newFileName + "." + ch;
		}

		RenameFile(mCurrentFileName, newFileName);
		mFStream = new TFileStream(tName, fmCreate | fmShareDenyWrite    );
		delete mFStream;
		mFStream = new TFileStream(tName, fmOpenReadWrite | fmShareDenyWrite    );
		mFStream->Seek(0, soFromEnd );
	}
}
//---------------------------------------------------------------------------

void __fastcall TLogObject::ViewSync()
{
	try
	{
		if( mViewEnable == false ) return;
		if( mViewMemo   == NULL  )
		{
			return;
		}

		if( mLogList->Count > mViewMaxLines )
		{
			while( mLogList->Count > mViewMaxLines )
			{
				mLogList->Delete(0);
			}
		}

		if( mViewMemo->Text != mLogList->Text )
		{
			mViewMemo->Lines->BeginUpdate();
			mViewMemo->Clear();
			mViewMemo->Text  = mLogList->Text;
//			if( mLogList->Count > 19 ) {
			PostMessage(mViewMemo->Handle, WM_VSCROLL, SB_BOTTOM, 0);
//			}
			mViewMemo->Lines->EndUpdate();
		}
	}
	catch(...)
	{
//		mViewMemo->Clear();
	}
}
//---------------------------------------------------------------------------

void __fastcall TLogObject::ExternalView(TObject *Sender)
{
	AnsiString ExeCommand;
	AnsiString ExternalView = "notepad.exe %s";
	AnsiString Path = GetLogPath() + "\\" + mFileName;
	ExeCommand.sprintf(ExternalView.c_str(), Path);
	WinExec(ExeCommand.c_str(), SW_SHOW);
}
//---------------------------------------------------------------------------
