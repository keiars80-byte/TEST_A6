//---------------------------------------------------------------------------

#ifndef uJobDataH
#define uJobDataH
//---------------------------------------------------------------------------
#include <SyncObjs.hpp>
#include <System.Classes.hpp>

enum _sysJobLevel  {jbl0, jbl1, jbl2, jbl3, jbl4, jbl5, jbl6, jbl7, jbl8, jbl9, jbl10};
enum _sysJobState  {jbsNone, jbsRun, jbsError, jbsPause};
enum _sysState     {sstRun, sstPause, sstStop};

struct _varData
{
	String Name;
	Variant Var;
};

class _JobData;

/**
 @class  _JobData
 @brief  각 단위 작업을 처리하기 위한 class
		 각 동작을 작은 단위로 분리해서 각각 JobData 만들어 관리한다.
**/
typedef void __fastcall (__closure *JobFunction)(_JobData *Data);

class _JobData
{
private :
	TCriticalSection 	*JobCR;
	JobFunction 		Function;

	TDateTime           tmTimeStamp;
	double              tmTimeOut;

	TDateTime           DelayStamp;
	double              tmDelayOK;

	bool 				m_bCheckStartTime;
	TDateTime			m_dtCheckStartTime;

	TThreadList* varList;

private :
//	int  GetSeq();
//	void Jump(int newSeq);

public :
	_JobData(String Name, _sysJobLevel Level,JobFunction func);
	~_JobData();

	/**
	 @brief 현재 Sequence 변수
	*/
	int             Seq;


	/**
	 @brief JobName
	*/
	String          Name;

	/**
	 @brief JobLevel , jbl0~jbl4 까지는 중요하거나 항상 모니터링 해야 하는 부분
					   jbl5~jbl10 까지는 일반적인 동작을 나타낸다
	*/
	_sysJobLevel    jobLevel;

	/**
	 @brief 현재 Job run,stop,pause 등 상태를 나타내는 플래그
	*/

	_sysJobState    JobState;


private :
	void       FSetVariable(String Name, Variant var);
	Variant    FGetVariable(String Name);
	_varData*  FindVariable(String Name);

	void       FreeVarList();


public :

	void Start();
	void Stop();
	void Error();
	void Pause();
	void Resume();
	void Inc();

	void Execute();

	void Alarm(String Code);
	void Alarm(String Code, String JobName);

	void Warning(String Code);

	_sysJobState State()
	{
		return JobState;
	}

	void         AddVariable( String Name, Variant Data );
	void         DelVariable( String Name, Variant Data );

	void 		 SetJobFunction( JobFunction fnc );

	void SetTimeOut( double TimeOutValue );
	bool CheckTimeOut();

	void SetTimeCheck();
	int GetTimeCheck();

	void SetDelay( double TimeOutValue );
	bool CheckDelay();

	void GetVarList(TStringList* lst);

	__property Variant Variable[String Name] = {write = FSetVariable, read = FGetVariable};
//	__property int     Seq                   = { read = GetSeq, write = Jump };

};



#endif
