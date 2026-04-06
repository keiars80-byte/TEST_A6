//---------------------------------------------------------------------------


#pragma hdrstop

#include "uJobDataList.h"
#include "uLogCommon.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)
_JobDataList *JobDataList;

_JobDataList::_JobDataList()
{
//	CoInitialize(NULL);

	JobList = new TThreadList;
	assert(JobList != NULL);
	RunList = new TList;

}
//---------------------------------------------------------------------------

_JobDataList::~_JobDataList()
{
	FreeJobList();
	RunList->Clear();

	delete JobList;
	JobList = NULL;

	delete RunList;
	RunList = NULL;

//	CoUninitialize();
}
//---------------------------------------------------------------------------

void _JobDataList::FreeJobList()
{
	TList* List = JobList->LockList();
	try
	{
		_JobData *tmp;

		for (int i = 0; i < List->Count; i++)
		{
			tmp = (_JobData *) List->Items[i];
			delete tmp;
			tmp = NULL;
		}

		List->Clear();
	}
	__finally
	{
		JobList->UnlockList();
	}
}

void _JobDataList::Add(String Name, _sysJobLevel Level,JobFunction fnc)
{
	TList *List = JobList->LockList();
	try
	{
		_JobData *tmp = new _JobData(Name,Level,fnc);
		tmp->JobState   = jbsNone;
		tmp->jobLevel   = Level;
		tmp->Seq        = 0;
		tmp->Name       = Name;
		tmp->SetJobFunction(fnc);
		List->Add( tmp );
	}
	__finally
	{
		JobList->UnlockList();
	}
}
//---------------------------------------------------------------------------

_JobData* _JobDataList::Find(String Name)
{
	TList *List = JobList->LockList();
	try
	{
		try
		{
		    _JobData *tmp;
		    for (int i = 0; i < List->Count; i++)
			{
		    	tmp = (_JobData *) List->Items[i];
		    	if (tmp->Name == Name )
				{
					return tmp;
		    	}
		    }
			return NULL;
		}
		catch(Exception &e)
    	{
			LogException->AddLog("[JobDataList][Find] " + e.Message);
		}
	}
	__finally
	{
		JobList->UnlockList();
	}
	return NULL;
}
//---------------------------------------------------------------------------

_sysJobLevel _JobDataList::GetLevel(String Name)
{
	_JobData *tmp;
	tmp = Find(Name);
	assert(tmp != NULL);
	return tmp->jobLevel ;
}
//---------------------------------------------------------------------------

_sysJobState _JobDataList::GetState(String Name)
{
	try
	{
		_JobData *tmp = Find(Name);
		if( tmp == NULL )
		{
			LogException->AddLog("[JobDataList][GetState] " + Name + " : null ");
			return jbsNone;
		}

		assert(tmp != NULL);
		return tmp->JobState;
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][GetState] " + e.Message);
	}

	return jbsNone;
}
//---------------------------------------------------------------------------

void _JobDataList::Start(String Name)
{
	try
	{
		_JobData *tmp = Find(Name);
		if( tmp != NULL )
		{
			tmp->Start() ;
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][Start] " + e.Message);
	}
}
//---------------------------------------------------------------------------

void _JobDataList::Stop(String Name)
{
	try
    {
        _JobData *tmp;
		tmp = Find(Name);
		if( tmp != NULL )
		{
			if( tmp->State() == jbsError ) return;
			tmp->Stop();
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][Stop] " + e.Message);
	}
}
//---------------------------------------------------------------------------

void _JobDataList::Resume(String Name)
{
	try
    {
        _JobData *tmp;
		tmp = Find(Name);
		if( tmp != NULL )
		{
			tmp->Resume() ;
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][Resume] " + e.Message);
	}
}
//---------------------------------------------------------------------------

void _JobDataList::Pause(String Name)
{
	try
	{
		_JobData *tmp = NULL;
		tmp = Find(Name);
		if( tmp != NULL )
		{
			tmp->Pause() ;
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][Pause] " + e.Message);
	}
}
//---------------------------------------------------------------------------

void _JobDataList::SetSeq(String Name, int Seq)
{
	try
	{
		_JobData *tmp;
		tmp = Find(Name);
		if( tmp != NULL )
		{
			tmp->Seq = Seq;
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][SetSeq] " + e.Message);
	}
}
//---------------------------------------------------------------------------

int _JobDataList::GetSeq(String Name)
{
	try
	{
		_JobData *tmp;
		tmp = Find(Name);
		if( tmp != NULL )
		{
			return tmp->Seq;
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][GetSeq] " + e.Message);
	}
	return 0;
}
//---------------------------------------------------------------------------

void _JobDataList::Error(String Name)
{
	try
	{
		_JobData *tmp;
		tmp = Find(Name);
		if( tmp != NULL )
		{
			tmp->Error() ;
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][GetSeq] " + e.Message);
	}
}
//---------------------------------------------------------------------------

void _JobDataList::AllStop()
{
	TList *List = JobList->LockList();

	try
	{
		_JobData *tmp;
		for (int i = 0; i < List->Count; i++)
		{
			tmp = (_JobData *) List->Items[i];
            tmp->Stop();
        }
    }
	__finally
	{
		JobList->UnlockList();
	}
}
//---------------------------------------------------------------------------

void _JobDataList::AddVariable(String Name, String varName, Variant Data)
{
	try
	{
		_JobData *tmp;
		tmp = Find(Name);
		if( tmp != NULL )
		{
			tmp->AddVariable(varName, Data);
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][AddVariable] " + e.Message);
	}
}
//---------------------------------------------------------------------------

void _JobDataList::AllStopExceptName(String Name, _sysJobLevel jobLevel)
{
	TList *List = JobList->LockList();

	try
	{
		_JobData *tmp;
		for( int i = 0; i < List->Count; i++ )
		{
			tmp = ( _JobData *) List->Items[i];
			if( tmp->jobLevel == jobLevel )
			{
				if( tmp->Name != Name )
				{
					tmp->Stop();
				}
			}
		}
	}
	__finally
	{
		JobList->UnlockList();
	}
}
//---------------------------------------------------------------------------

Variant _JobDataList::FGetVariable(String Name, String varName)
{
	try
	{
		_JobData *tmp;
		tmp = Find(Name);
		if( tmp != NULL )
		{
			return tmp->Variable[varName];
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][FGetVariable] " + e.Message);
	}
	return NULL;
}
//---------------------------------------------------------------------------

void _JobDataList::FSetVariable(String Name, String varName, Variant Var)
{
	try
	{
		_JobData *tmp;
		tmp = Find(Name);
		if( tmp != NULL )
		{
			tmp->Variable[varName] = Var;
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][FSetVariable] " + e.Message);
	}
}
//---------------------------------------------------------------------------

void _JobDataList::StopLevel(_sysJobLevel jobLevel)
{
	TList *List = JobList->LockList();
	try
	{
		_JobData *tmp;
		for (int i = 0; i < List->Count; i++)
		{
			tmp = (_JobData *) List->Items[i];
			if (tmp->jobLevel == jobLevel )
			{
				tmp->Stop();
			}
		}
	}
	__finally
	{
		JobList->UnlockList();
	}
}
//---------------------------------------------------------------------------

void _JobDataList::StopBelowLevel(_sysJobLevel jobLevel)
{
	TList *List = JobList->LockList();
	try
	{
		_JobData *tmp;
		for (int i = 0; i < List->Count; i++)
		{
			tmp = (_JobData *) List->Items[i];
			if (tmp->jobLevel >= jobLevel )
			{
				tmp->Stop();
			}
		}
	}
	__finally
	{
		JobList->UnlockList();
	}
}
//---------------------------------------------------------------------------

void _JobDataList::SetLevel(String Name, _sysJobLevel jobLevel)
{
	try
    {
        _JobData *tmp;
        tmp = Find(Name);

        if (tmp != NULL)
        {
            assert(tmp != NULL);
            tmp->jobLevel = jobLevel;
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][FGetVariable] " + e.Message);
	}
}
//---------------------------------------------------------------------------

void _JobDataList::Execute()
{
	TList *List = JobList->LockList();

	_JobData *tmp;

	RunList->Clear();

	try
	{
		RunList->Clear();
		for (int i = 0; i < List->Count; i++)
		{
			tmp = (_JobData *) List->Items[i];

			if (tmp->State() == jbsRun)
			{
				RunList->Add(tmp);
			}
		}

	}
	__finally
	{
		JobList->UnlockList();
	}

	for (int i = 0; i < RunList->Count; i++)
	{
		tmp = (_JobData *) RunList->Items[i];
		if (tmp->State() == jbsRun)
		{
			tmp->Execute();
		}
	}

	RunList->Clear();
}
//---------------------------------------------------------------------------

void _JobDataList::GetJobList(TStringList *lst)
{
    TList *List = JobList->LockList();

    try
    {
        for (int i = 0; i < List->Count; i++)
        {
			_JobData *tmp;
			tmp = (_JobData *) List->Items[i];
            lst->Add(tmp->Name) ;
		}
    }
	__finally
    {
		JobList->UnlockList();
	}
}
//---------------------------------------------------------------------------

bool _JobDataList::Exist(String Name)
{
	try
	{
		_JobData *tmp;
		tmp = Find(Name);
		if (tmp == NULL)
			return false;
		else
			return true;
	}
	catch(Exception &e)
	{
		LogException->AddLog("[JobDataList][Exist] " + e.Message);
	}
	return jbsNone;
}

