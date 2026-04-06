//---------------------------------------------------------------------------

#ifndef uThrLogObjectH
#define uThrLogObjectH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <SyncObjs.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TLogObject : public TThread
{
  typedef struct tagTHREADNAME_INFO
  {
    DWORD dwType;     // must be 0x1000
    LPCSTR szName;    // pointer to name (in user addr space)
    DWORD dwThreadID; // thread ID (-1=caller thread)
    DWORD dwFlags;    // reserved for future use, must be zero
  } THREADNAME_INFO;


private:
  void SetName();


protected:
	bool m_bExit;
	void __fastcall Execute();

	TCriticalSection* CrLog;

	String       mFileName;
	String       mCurrentFileName;
	String       mFormat;
	String       mPath;
	TFileStream* mFStream;
	int          mMaxFileSize; // Mega

	TLogObject*  mForwardObject;
	TStringList* mLogList;

	TMemo*       mViewMemo;
	bool         mViewEnable;
	int          mViewMaxLines;


protected:

	void         SetForward(TLogObject* LogObject);
	TLogObject*  GetForward();

	void    SetViewMaxLines(int MaxLines);
	int     GetViewMaxLines();

	void    SetMaxFileSize(int MaxLines);
	int     GetMaxFileSize();

	void    SetFileName(String name);  // filename property member
	String  GetFileName();             // filename property member

	void    SetPath(String name);  // Path property member
	String  GetPath();             // Path property member

	void    SetFormat(String formatdata); // Path property member
	String  GetFormat();                  // Path property member

	void    SetViewEnable(bool Enable);
	bool    GetViewEnable();

	void    SetViewMemo(TMemo* Compoent);  // UI 贸府侩 Memo 汲沥
	TMemo*  GetViewMemo();                 // UI 贸府侩 Memo

	void __fastcall SaveToFile(AnsiString StrLog);
	void __fastcall DateChange();
	String  GetLogPath();
	void __fastcall ExternalView(TObject *Sender);


public:
	__fastcall TLogObject(bool CreateSuspended);
	__fastcall ~TLogObject();

	void __fastcall AddLog(AnsiString StrLog);
	void __fastcall AddForwardLog(AnsiString StrLog);

	void __fastcall ViewSync();


	__property String       FileName     = { read = GetFileName     , write = SetFileName     };
	__property String       Format       = { read = GetFormat       , write = SetFormat       };
	__property TLogObject*  Forward      = { read = GetForward      , write = SetForward      };
	__property int          ViewMaxLines = { read = GetViewMaxLines , write = SetViewMaxLines };
	__property int          MaxFileSize  = { read = GetMaxFileSize  , write = SetMaxFileSize  };
	__property TMemo*       ViewMemo     = { read = GetViewMemo     , write = SetViewMemo     };
	__property bool         ViewEnable   = { read = GetViewEnable   , write = SetViewEnable   };


};
//---------------------------------------------------------------------------
#endif
