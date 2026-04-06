//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uYESUtils.h"
#include "DateUtils.hpp"

//---------------------------------------------------------------------------

#pragma package(smart_init)

YESTimeOut::YESTimeOut()
{
	CheckFlag = false;	
}

YESTimeOut::~YESTimeOut()
{
}

void YESTimeOut::SetTime(int time)
{
	TimeStamp = Now();
	TimeOutData = time;
	CheckFlag = true;
}

void YESTimeOut::Release()
{
	CheckFlag = false;
}

void YESTimeOut::Reset()
{
	SetTime(TimeOutData);
}

bool YESTimeOut::CheckTimeOutMilisec()
{

	TDateTime tmp = Now() - TimeStamp;

	double dd = MilliSecondOfTheDay  (tmp);

	if (dd > TimeOutData)
	{
		return true;
	}
	else
	{
		return false;
    }
}

bool YESTimeOut::CheckTimeOutSecond()
{

	TDateTime tmp = Now() - TimeStamp;

	double dd = SecondOfTheDay  (tmp);

	if (dd > TimeOutData)
	{
		return true;
	}
	else
	{
		return false;
    }
}

bool YESTimeOut::CheckTimeOutMinute()
{
	TDateTime tmp = Now() - TimeStamp;

	double dd = MinuteOfTheDay   (tmp);

	if (dd > TimeOutData)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool YESTimeOut::CheckTimeOutHour()
{
	TDateTime tmp = Now() - TimeStamp;

	double dd = HourOfTheDay    (tmp);

	if (dd > TimeOutData)
	{
		return true;
	}
	else
	{
		return false;
	}
}


YESElapsedTime::YESElapsedTime()
{
	mRunFlag = false;
}

YESElapsedTime::~YESElapsedTime()
{

}

TDateTime YESElapsedTime::GetElapsedTime()
{

	TDateTime tmpDateTime;
	if (mRunFlag == true)
	{
    	tmpDateTime = Now() - mTimeStamp;
	}

	return tmpDateTime;
	
}

void YESElapsedTime::Start()
{
	mRunFlag = true;
	mTimeStamp = Now();
}

void YESElapsedTime::Stop()
{
	mRunFlag = false;

}


