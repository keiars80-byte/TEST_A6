//---------------------------------------------------------------------------

#ifndef uLogAlarmHistoryH
#define uLogAlarmHistoryH
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
class thAlarmHistory : public TThread
{
private:
	bool m_bExit;

protected:
    TCriticalSection *CrSection;
    TStringList *LogList;
    TFileStream *mfs;
    String  mPath;
    String  mFileName;
    String  mCurrentFileName;
    TMemo*  mViewMemo;
    bool    mViewEnable;
    int     mMaxLines;

protected:
    void __fastcall SaveToFile();
    void __fastcall Execute();
    void __fastcall   ViewSync();
    void    SetViewMemo(TMemo* Compoent) ;  // UI 贸府侩 Memo 汲沥
    TMemo*  GetViewMemo() ;                 // UI 贸府侩 Memo
    void    SetView(bool Enable) ;
    bool    GetView() ;


public :
	__fastcall thAlarmHistory(bool CreateSuspended);
	__fastcall ~thAlarmHistory();
    void AddLog(String strLog);

public :
    __property TMemo*         ViewMemo    = {write = SetViewMemo        , read = GetViewMemo    };
    __property bool           ViewEnable  = {write = SetView            , read = GetView    };

};
extern thAlarmHistory *AlarmHistory;
#endif
