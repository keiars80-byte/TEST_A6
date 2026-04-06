//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uLinear.h"
#include "uLinearDriver.h"
#include <memory>
//---------------------------------------------------------------------------
#pragma package(smart_init)

TLinear* Linear;

__fastcall TLinear::TLinear()
{
	LstLinear = new TThreadList;

	LinearDriver = new TLinearDriver;

	LoadData();

	ID = 0;

	FOpened = false;
}
//---------------------------------------------------------------------------

bool TLinear::Open()
{
	FOpened = LinearDriver->Open(ID);
	return FOpened;
}
//---------------------------------------------------------------------------

void TLinear::Close()
{
	if( FOpened ) LinearDriver->Close(ID);
	FOpened = false;
}
//---------------------------------------------------------------------------

__fastcall TLinear::~TLinear()
{
	Clear();
	delete LstLinear;

	Close();
	delete LinearDriver;
}
//---------------------------------------------------------------------------

void TLinear::Clear()
{
	TList *tmpList = LstLinear->LockList();

	try
	{
		for(int i = 0; i < tmpList->Count; i++)
		{
			_LinearData *tmp = (_LinearData *)tmpList->Items[i];
			delete tmp;
        }

        tmpList->Clear();
	}
    __finally
	{
		LstLinear->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TLinear::LoadData()
{
    Clear();

    String Path = ExtractFilePath(Application->ExeName);
    Path = Path + "LinearData.lst";

	std::auto_ptr <TStringList > stList(new TStringList);

	TStringList *SubList = new TStringList;

	SubList->StrictDelimiter = true;
	SubList->Delimiter = '\t';

	stList->LoadFromFile(Path);

	TList *tmpList = LstLinear->LockList() ;

	try
	{
		for (int nRow = 1; nRow < stList->Count ; nRow++)
        {
            _LinearData *tmp = new _LinearData();

			SubList->Clear();

			if( Trim(stList->Strings[nRow]) == "" ) continue; // Data가 빈공간은 패스 ~

			SubList->DelimitedText = Trim(stList->Strings[nRow]);

            tmp->Name                 = SubList->Strings[1];
            tmp->AxisNo               = SubList->Strings[2].ToInt() ;
            tmp->MaxV                 = SubList->Strings[3].ToInt();
            tmp->AccTime              = SubList->Strings[4].ToDouble() ;
            tmp->CstToMicro           = SubList->Strings[5].ToDouble() ;
            tmpList->Add(tmp);
		}
		delete SubList;
	}
	__finally
	{
		LstLinear->UnlockList();
	}
}
//---------------------------------------------------------------------------

_LinearData* TLinear::FindLinear(String Name)
{
	TList *tmpList = LstLinear->LockList() ;

	_LinearData *tmp = NULL;

	try
	{
		for (int i = 0; i < tmpList->Count ; i++)
		{
			tmp = (_LinearData *)tmpList->Items[i];
			if (tmp->Name == Name)
			{
				return tmp;
			}
		}
		return NULL;
	}
	__finally
	{
		LstLinear->UnlockList();
	}

	return NULL;
}
//---------------------------------------------------------------------------

String TLinear::Command(String Cmd)
{
	return LinearDriver->Command(ID, Cmd);
}
//---------------------------------------------------------------------------

void TLinear::CMoveP(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	LinearDriver->CMoveP(ID, tmp->AxisNo);
}
//---------------------------------------------------------------------------

void TLinear::CMoveN(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	LinearDriver->CMoveN(ID, tmp->AxisNo);
}
//---------------------------------------------------------------------------

bool TLinear::GetIsMoving(String Name)
{
	_LinearData *tmp = FindLinear(Name);

//	return !LinearDriver->Inposition(ID, tmp->AxisNo);

	bool bCheckLinearMoving1 = LinearDriver->Inposition( ID, tmp->AxisNo ); //Inposition 0 : Moving 1 : stop
	bool bCheckLinearMoving2 = LinearDriver->DesiredVelocity(ID, tmp->AxisNo); //DesiredVelocity 0 : Moving 1 : Stop

	if( bCheckLinearMoving1 == true && bCheckLinearMoving2 == true ) return false;
	else															 return true;

}
//---------------------------------------------------------------------------

bool TLinear::IsHome(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	return LinearDriver->IsHome(ID, tmp->AxisNo);
}
//---------------------------------------------------------------------------

void TLinear::SetSpeed(String Name, float speed)
{
	_LinearData *tmp = FindLinear(Name);

	speed = speed * tmp->CstToMicro;
	return LinearDriver->Speed(ID, tmp->AxisNo, speed);
}
//---------------------------------------------------------------------------

float TLinear::GetSpeed(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	float Speed = LinearDriver->GetSpeed(ID, tmp->AxisNo);
	Speed = Speed / tmp->CstToMicro;
	return Speed;
}
//---------------------------------------------------------------------------

void TLinear::Move(String Name, float pos)
{
	_LinearData *tmp = FindLinear(Name);

	return LinearDriver->Move(ID, tmp->AxisNo, UMToCts(Name, pos));
}
//---------------------------------------------------------------------------

bool TLinear::GetAmpFault(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	return LinearDriver->AmpFault(ID, tmp->AxisNo);
}
//---------------------------------------------------------------------------

bool TLinear::GetFollowingError(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	return LinearDriver->FollowingError(ID, tmp->AxisNo);
}
//---------------------------------------------------------------------------

bool TLinear::OpenLoop(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	return LinearDriver->OpenLoop(ID, tmp->AxisNo);
}
//---------------------------------------------------------------------------

float TLinear::GetReadlp(String Name)
{
		_LinearData *tmp = FindLinear(Name);

	float posData = 0.0;

	posData = LinearDriver->ReadCts(ID, tmp->AxisNo);
	posData = CtsToUM(Name, posData);
	return posData;
}
//---------------------------------------------------------------------------

float TLinear::CtsToUM(String Name, float cts)
{
	_LinearData *tmp = FindLinear(Name);

	return   cts / tmp->CstToMicro;
}
//---------------------------------------------------------------------------

float TLinear::UMToCts(String Name, float um)
{
	_LinearData *tmp = FindLinear(Name);

	return   um * tmp->CstToMicro;
}
//---------------------------------------------------------------------------

void TLinear::Stop(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	return LinearDriver->Stop(ID, tmp->AxisNo);
}
//---------------------------------------------------------------------------

bool TLinear::Exist(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	if( tmp != NULL )
	{
		return true;
	}
	else
	{
		return false;
	}
}
//---------------------------------------------------------------------------

float TLinear::GetMaxV(String Name)
{
	_LinearData *tmp = FindLinear(Name);

	return tmp->MaxV ;
}
//---------------------------------------------------------------------------

bool TLinear::IsMovingAll()
{
	TList *tmpList = LstLinear->LockList() ;

	_LinearData *tmp ;

    try
    {
        for (int i = 0; i < tmpList->Count ; i++)
        {
			if (IsMoving[tmp->Name] == true)
			{
				return true;
			}
		}
	}
	__finally
	{
		LstLinear->UnlockList();
	}
	return false;
}
//---------------------------------------------------------------------------

float   TLinear::GetAccTime(String Name)
{
	return 0;
}
//---------------------------------------------------------------------------

void    TLinear:: SetAccTime(String Name, float time)
{
	_LinearData *tmp = FindLinear(Name);

	return LinearDriver->AccTime(ID, tmp->AxisNo, time);
}
//---------------------------------------------------------------------------

void TLinear::GetLinearList(TStringList* motorlist)
{
	TList *tmpList = LstLinear->LockList() ;

	try
	{
		_LinearData *tmpInfo;

		for (int i = 0; i < tmpList->Count ; i++)
		{
			tmpInfo = (_LinearData *) tmpList->Items[i];
	    	String tmpStr = Trim(tmpInfo->Name );
			if( tmpStr != "" ) motorlist->Add(tmpStr);
		}
	}
	__finally
	{
		LstLinear->UnlockList();
    }
}
//---------------------------------------------------------------------------

