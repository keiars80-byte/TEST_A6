//---------------------------------------------------------------------------

#ifndef uJobDataListH
#define uJobDataListH

#include "uJobData.h"
//---------------------------------------------------------------------------

class _JobDataList
{
	private :
		void FSetVariable(String Name, String varName, Variant Var);
		Variant FGetVariable(String Name, String varName);

		void       FreeJobList();


	protected:
		TThreadList* 		JobList;
		TList*       		RunList;


	public :
		_JobDataList() ;
		~_JobDataList();


	public :
		void Add(String Name, _sysJobLevel Level,JobFunction fnc);
		_sysJobLevel GetLevel(String Name) ;
		_sysJobState GetState(String Name) ;
		void GetJobList(TStringList *lst)  ;
		_JobData*    		Find(String Name);

		void Start(String Name)			   ;
		void Stop(String Name)             ;
		void Resume(String Name)           ;
		void Pause(String Name)            ;
		void Error(String Name)            ;
		void Execute()                     ;
		void SetSeq(String Name, int Seq)  ;
		int  GetSeq(String Name)           ;

		bool Exist(String Name)			   ;

		void AllStop()					   ;
		void StopLevel(_sysJobLevel jobLevel);
		void StopBelowLevel(_sysJobLevel jobLevel);
		void SetLevel(String Name, _sysJobLevel jobLevel);

		void AddVariable(String Name, String varName, Variant Data);
		void AllStopExceptName(String Name, _sysJobLevel jobLevel);

		__property Variant Variable[String Name][String varName] = { read = FGetVariable, write = FSetVariable };


};
extern _JobDataList *JobDataList;
#endif
