//---------------------------------------------------------------------------

#pragma hdrstop

#include "uJobData.h"

#include <DateUtils.hpp>

#include "uJobDataList.h"

#include "uXMLAlarmDataList.h"

#include "uLogCommon.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

_JobData::_JobData(String name, _sysJobLevel Level, JobFunction func)
{
	JobCR = new TCriticalSection;
	JobCR->Enter();
	try
	{
		varList = new TThreadList;
        assert(varList);
    }
	__finally
    {
		JobCR->Release();
	}
}

_JobData::~_JobData()
{
	FreeVarList();
	delete varList;

	delete JobCR;
}

void _JobData::FreeVarList()
{
	TList* List = varList->LockList();
	try
	{
		_varData *tmp;

		for (int i = 0; i < List->Count; i++)
		{
			tmp = (_varData *) List->Items[i];
			delete tmp;
			tmp = NULL;
		}

		List->Clear();
	}
	__finally
	{
		varList->UnlockList();
    }
}

void _JobData::AddVariable(String Name, Variant Data)
{
	TList* List = varList->LockList();

	try
    {
		_varData *tmp = new _varData;
        tmp->Name = Name;
        tmp->Var  = Data;
		List->Add(tmp);
    }
    __finally
	{
		varList->UnlockList();
    }
}

void _JobData::DelVariable(String Name, Variant Data)
{
	TList* List = varList->LockList();

	try
	{
		for (int i = 0; i < List->Count; i++)
		{
			_varData *tmp = (_varData *) List->Items[i];
			assert(tmp);
			if (tmp->Name == Name)
			{
				delete tmp;
				List->Delete(i);
			}
		}
	}
	__finally
	{
		varList->UnlockList();
	}
}


_varData* _JobData::FindVariable(String Name)
{
	TList* List = varList->LockList();
	try
    {
		for (int i = 0; i < List->Count; i++)
        {
			_varData *tmp = (_varData *) List->Items[i];
            assert(tmp);
            if (tmp->Name == Name)
            {
                return tmp;
            }
        }
        return NULL;
    }
	__finally
    {
		varList->UnlockList();
	}
	return NULL;
}


void _JobData::FSetVariable(String Name, Variant var)
{
//	JobCR->Enter();
	try
	{
		_varData *tmp = FindVariable(Name);
		if (tmp != NULL)
		{
			tmp->Var = var;
		}
	}
	__finally
	{
//      JobCR->Release();
	}
}


Variant _JobData::FGetVariable(String Name)
{
//obCR->Enter();
	try
	{

		_varData *tmp = FindVariable(Name);

		if (tmp != NULL)
		{
			return tmp->Var;
		}
		return NULL;
	}
	__finally
	{
//JobCR->Release();
	}
	return NULL;
}

void _JobData::Start()
{
//	JobCR->Enter();
    try
    {

		Seq = 0;
        JobState = jbsRun;
    }
    __finally
    {
//        JobCR->Release();
    }
}

void _JobData::Stop()
{
//	JobCR->Enter();
	try
	{

		Seq = 0;
		JobState = jbsNone;
	}
	__finally
	{
//        JobCR->Release();
    }
}

void _JobData::Pause()
{
//	JobCR->Enter();
	try
	{

		JobState = jbsPause;
	}
	__finally
	{
//        JobCR->Release();
    }
}

void _JobData::Error()
{
//	JobCR->Enter();
	try
	{
		JobState = jbsError;
	}
	__finally
	{
//        JobCR->Release();
	}
}

void _JobData::Resume()
{
//	JobCR->Enter();
	try
	{
		JobState = jbsRun;
	}
	__finally
	{
//        JobCR->Release();
    }
}


void _JobData::Inc()
{
//	JobCR->Enter();
	try
	{
		Seq++;
	}
	__finally
	{
//	   JobCR->Release();
    }
}

void _JobData::Alarm(String Code)
{
//	JobCR->Enter();
	try
	{
//		AlarmList->Alarm(Code);
//		JobState = jbsError;

		LogEqp->AddLog("[Alarm][" + Name + "] Seq No : "+IntToStr(Seq) );
		bool bAlarmType = AlarmList->Alarm(Code);

		if( bAlarmType )JobState = jbsError;
	}
	__finally
	{
//		JobCR->Release();
	}

////    JobCR->Enter();
//    try
//    {
//        AlarmList->Alarm(Code);
//        Error();
//
//    }
//    __finally
//    {
////        JobCR->Release();
//    }
}

void _JobData::Warning(String Code)
{
//// JobCR->Enter();
//    try
//    {
//        AlarmList->Warning(Code);
//    }
//    __finally
//    {
////      JobCR->Release();
//    }
}

void _JobData::Alarm(String Code, String JobName)
{
//	JobCR->Enter();
	try
	{
		JobState = jbsError;
	}
	__finally
	{
//		JobCR->Release();
	}

////    JobCR->Enter();
//    try
//    {
//        AlarmList->Alarm(Code, JobName);
//    }
//    __finally
//    {
////        JobCR->Release();
//    }

}

//void _JobData::Jump(int newSeq)
//{
//	JobCR->Enter();
//	try
//	{
//		Seq = newSeq;
//	}
//	__finally
//	{
//	   JobCR->Release();
//    }
//}
//
//
//int _JobData::GetSeq()
//{
//	return Seq;
//}

void _JobData::SetJobFunction( JobFunction fnc )
{
	Function = fnc;
}

void _JobData::Execute()
{
	try
	{
		if( JobState == jbsRun ) Function(this);
	}
	catch(Exception &e)
	{
		String tmpErrorLog = "[Job Name] " + this->Name + " Seq : " + IntToStr( this->Seq );
		LogException->AddLog(tmpErrorLog);
		LogException->AddLog("	Error Msg : " + e.Message);
//		Error();
	}
}

bool _JobData::CheckTimeOut()
{
//	JobCR->Enter();
	try
	{
		double timeData;
		TDateTime tmp = Now() - tmTimeStamp;
		double dd = MilliSecondOfTheDay(tmp);
		if( dd > tmTimeOut )
		{
			return true;
		}
		return false;
	}
	__finally
	{
//		JobCR->Release();
	}
	return false;
}

void _JobData::SetTimeOut(double TimeOutValue)
{
//	JobCR->Enter();
	try
	{
		tmTimeStamp = Now();
		tmTimeOut   = TimeOutValue;
	}
	__finally
	{
//		JobCR->Release();
	}
}

bool _JobData::CheckDelay()
{
//	JobCR->Enter();
	try
	{
		double timeData;
		TDateTime tmp = Now() - DelayStamp;
		double dd = MilliSecondOfTheDay(tmp);
		if( dd > tmDelayOK )
		{
			return true;
		}
		return false;
	}
	__finally
	{
//		JobCR->Release();
	}
	return false;
}

void _JobData::SetDelay(double TimeOutValue)
{
//	JobCR->Enter();
	try
	{
		DelayStamp = Now();
		tmDelayOK   = TimeOutValue;
	}
	__finally
	{
//		JobCR->Release();
	}
}

void _JobData::GetVarList(TStringList* lst)
{
	TList* List = varList->LockList();
	try
	{
		for (int i = 0; i < List->Count; i++)
		{
			_varData *tmp = (_varData *) List->Items[i];
			assert(tmp);
			lst->Add(tmp->Name);
		}
	}
	__finally
	{
		varList->UnlockList();
	}
}
void _JobData::SetTimeCheck()
{
	m_dtCheckStartTime = Now();
	m_bCheckStartTime = true;
}

int _JobData::GetTimeCheck()
{
	String sTmp = "";
	int iTmp=0;

	if( m_bCheckStartTime )
	{
		iTmp = MilliSecondOfTheDay( Now() - m_dtCheckStartTime );
//		sTmp = FormatDateTime("NN:SS.ZZZ", (Now() - m_dtCheckStartTime) );
//		m_bCheckStartTime = false;
		return iTmp;
	}

	return -1;
}
//---------------------------------------------------------------------------


