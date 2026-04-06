//---------------------------------------------------------------------------

#ifndef uThrSchedulerH
#define uThrSchedulerH
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

class _thScheduler : public TThread
{
private:
    int SleepTime;

private :
	void  FreeJobList();
	
public :

protected:
    void __fastcall Execute();
    void __fastcall JobExecute();


public:
    __fastcall _thScheduler(bool CreateSuspended);
    __fastcall ~_thScheduler();

	void SetSleepTime(int ms);

};
//---------------------------------------------------------------------------
extern _thScheduler *thScheduler ;
//---------------------------------------------------------------------------
#endif
