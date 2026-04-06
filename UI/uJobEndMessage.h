//---------------------------------------------------------------------------

#ifndef uJobEndMessageH
#define uJobEndMessageH
//---------------------------------------------------------------------------
struct _ExeCheck1
{
    String Name;
    String Message;
};

class _JobEndCheck
{

private :
	TList *WorkingList;

public :
	_JobEndCheck()  ;
	~_JobEndCheck() ;
	void AddMsg(String Name, String Message);
	void Execute();
	
};

extern _JobEndCheck *JobEndCheck;

#endif
