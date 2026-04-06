//---------------------------------------------------------------------------


#pragma hdrstop

#include "uLogMng.h"
#include <memory>
#include <DateUtils.hpp>

//---------------------------------------------------------------------------

#pragma package(smart_init)

TLogMng* LogMng;
//---------------------------------------------------------------------------

TLogMng::TLogMng()
{
	LogCheck = new TTimer(Application);
	LogCheck->Enabled = false;
	LogCheck->Interval = 60000;
	LogCheck->OnTimer = LogCheckTimer;
	SaveDay = 0;
	CheckCycle = 0;
}
//---------------------------------------------------------------------------

TLogMng::~TLogMng()
{
	LogCheck->Enabled = false;
	delete LogCheck;
}
//---------------------------------------------------------------------------

void __fastcall TLogMng::LogCheckTimer(TObject *Sender)
{
	LogCheck->Enabled = false;

	String checktime = FormatDateTime("HH", Now());

	TDateTime buftime = 0;

	if( CheckCycle == buftime )
	{
		if( checktime == "00" )
		{
			CheckCycle = Now();
			LogMng->Analysis(Now());
			LogMng->DeleteLog();
		}
	}
	else
	{
		if( SecondOfTheDay(Now() - CheckCycle) > (24 * 60 * 60 ) )
		{
			CheckCycle = Now();
			LogMng->Analysis(Now());
			LogMng->DeleteLog();
        } 
    }
	LogCheck->Enabled = true;
}
//---------------------------------------------------------------------------

void TLogMng::Analysis(TDateTime Time)
{
	String tmp = FormatDateTime("YYYY-MM-DD",Time);

//	TStringList* list = new TStringList;
	std::auto_ptr <TStringList> list(new TStringList);	//hcy Mod 2020-08-11 : out of memory

	list->StrictDelimiter = true;
	list->Delimiter = '-';
	list->DelimitedText = tmp;

	int year = list->Strings[0].ToIntDef(0);
	int month= list->Strings[1].ToIntDef(0);
	int day  = list->Strings[2].ToIntDef(0);

	double total = year * 365 + month * 30 + day - SaveDay;

	sDayInfo.Year 	= total / 365;
	sDayInfo.Month 	= (total - sDayInfo.Year * 365) / 30;
	sDayInfo.Day	= total - (sDayInfo.Year * 365) - (sDayInfo.Month * 30);
}
//---------------------------------------------------------------------------

void TLogMng::DeleteLog()
{
	if( SaveDay <= 0 )
	{
    	return;
    }
	String Path = LogPath;

	TSearchRec sr;

	int iAttributes = 0;

	iAttributes |= faReadOnly * true;
	iAttributes |= faHidden   * true;
	iAttributes |= faSysFile  * true;
	iAttributes |= faVolumeID * true;
	iAttributes |= faDirectory* true;
	iAttributes |= faArchive  * true;
	iAttributes |= faAnyFile  * true;

	if( FindFirst(Path + "*.*", iAttributes, sr) == 0 )
	{
		do
		{
			if( sr.Attr & faDirectory )
			{
				if( sr.Name != "." && sr.Name != ".." )
				{
					if( StrToIntDef(sr.Name,0) < sDayInfo.Year )
					{
						DeleteYear(Path + sr.Name + "\\", true);
						if( sr.Size == 0 ) RemoveDir(Path + sr.Name);
					}
					else if( StrToIntDef(sr.Name,0) == sDayInfo.Year )
					{
						DeleteYear(Path + sr.Name + "\\", false);
						if( sr.Size == 0 ) RemoveDir(Path + sr.Name);
                    }
				}
			}
		}
		while(FindNext(sr) == 0 );
		FindClose(sr);
	}
}
//---------------------------------------------------------------------------

void TLogMng::DeleteYear(String spath,  bool all)
{
	String Path = spath;

	TSearchRec sr;

	int iAttributes = 0;

	iAttributes |= faReadOnly * true;
	iAttributes |= faHidden   * true;
	iAttributes |= faSysFile  * true;
	iAttributes |= faVolumeID * true;
	iAttributes |= faDirectory* true;
	iAttributes |= faArchive  * true;
	iAttributes |= faAnyFile  * true;

	if( FindFirst(Path + "*.*", iAttributes, sr) == 0 )
	{
		do
		{
			if( sr.Attr & faDirectory )
			{
				if( sr.Name != "." && sr.Name != ".." )
				{
					if( all == true )
					{
						DeleteMonth(Path + sr.Name + "\\", true);
						if( sr.Size == 0 ) RemoveDir(Path + sr.Name);
					}
					else if( all == false )
					{
						if( StrToIntDef(sr.Name,0) < sDayInfo.Month )
						{
							DeleteMonth(Path + sr.Name + "\\", true);
							if( sr.Size == 0 ) RemoveDir(Path + sr.Name);
						}
						else if( StrToIntDef(sr.Name,0) == sDayInfo.Month )
						{
							DeleteMonth(Path + sr.Name + "\\", false);
							if( sr.Size == 0 ) RemoveDir(Path + sr.Name);
                        }
					}
				}
			}
		}
		while(FindNext(sr) == 0 );
		FindClose(sr);
	}
}
//---------------------------------------------------------------------------

void TLogMng::DeleteMonth(String spath,  bool all)
{
	String Path = spath;

	TSearchRec sr;

	int iAttributes = 0;

	iAttributes |= faReadOnly * true;
	iAttributes |= faHidden   * true;
	iAttributes |= faSysFile  * true;
	iAttributes |= faVolumeID * true;
	iAttributes |= faDirectory* true;
	iAttributes |= faArchive  * true;
	iAttributes |= faAnyFile  * true;

	if( FindFirst(Path + "*.*", iAttributes, sr) == 0 )
	{
		do
		{
			if( sr.Attr & faDirectory )
			{
				if( sr.Name != "." && sr.Name != ".." )
				{
					if( all == true )
					{
						DeleteDay(Path + sr.Name + "\\", true);
						if( sr.Size == 0 ) RemoveDir(Path + sr.Name);
					}
					else if( all == false )
					{
						if( StrToIntDef(sr.Name,0) < sDayInfo.Day )
						{
							DeleteDay(Path + sr.Name + "\\", true);
							if( sr.Size == 0 ) RemoveDir(Path + sr.Name);
						}
					}
				}
			}
		}
		while(FindNext(sr) == 0 );
		FindClose(sr);
	}
}
//---------------------------------------------------------------------------

void TLogMng::DeleteDay(String spath,  bool all)
{
	String Path = spath;

	TSearchRec sr;

	int iAttributes = 0;

	iAttributes |= faReadOnly * true;
	iAttributes |= faHidden   * true;
	iAttributes |= faSysFile  * true;
	iAttributes |= faVolumeID * true;
	iAttributes |= faDirectory* true;
	iAttributes |= faArchive  * true;
	iAttributes |= faAnyFile  * true;

	if( FindFirst(Path + "*.*", iAttributes, sr) == 0 )
	{
		do
		{
			if( sr.Attr & faAnyFile )
			{
				if( sr.Name != "." && sr.Name != ".." )
				{
					DeleteFile(Path + sr.Name);
				}
			}
		}
		while(FindNext(sr) == 0 );
		FindClose(sr);
	}
}
//---------------------------------------------------------------------------



