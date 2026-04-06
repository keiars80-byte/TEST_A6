//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uJobEndMessage.h"

#include "uJobDataList.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

_JobEndCheck *JobEndCheck;

_JobEndCheck::_JobEndCheck()
{
	WorkingList = new TList ;
}

_JobEndCheck::~_JobEndCheck()
{
	delete WorkingList;
}

void _JobEndCheck::AddMsg(String Name, String Message)
{
	_ExeCheck1 *tmp = new _ExeCheck1;
	tmp->Name = Name;
	tmp->Message = Message;
	WorkingList->Add(tmp);
}

void _JobEndCheck::Execute()
{
	for (int i = 0; i < WorkingList->Count; i++)
	{
		_ExeCheck1 *tmp = (_ExeCheck1 *) WorkingList->Items[i];

		if (JobDataList->Exist(tmp->Name) == true)
		{
			if (JobDataList->GetState(tmp->Name) == jbsNone)
			{
				WorkingList->Delete(i);
				MessageDlg(tmp->Message, mtInformation, TMsgDlgButtons() << mbOK, 0);
				return;
			}
			if (JobDataList->GetState(tmp->Name) == jbsError)
			{
				WorkingList->Delete(i);
            }
			return;
		}
	}
}
