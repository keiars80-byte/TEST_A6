//---------------------------------------------------------------------------

#ifndef uXMLAlarmDataListH
#define uXMLAlarmDataListH
//---------------------------------------------------------------------------
#include "uXMLDataObjectN.h"
//---------------------------------------------------------------------------

class _XMLAlarmList : public _XMLDataObjectN
{
private :
	TiXmlElement    *LastWarningNode;

	TStringList *LstAlarm;

//	void AddAlarmList(AnsiString Code, AnsiString Msg, AnsiString Heavy);
	void AddWarningList(AnsiString Code, AnsiString Msg, AnsiString Heavy);
	String GetLastAlarmDataValue(AnsiString Attr);
	String GetLastWarningDataValue(AnsiString Attr);

public :
	_XMLAlarmList();
	~_XMLAlarmList();

	TiXmlElement    *LastAlarmNode;

	void LoadAlarmList();
	void Init(String Category);
	bool Alarm(String Code);
	void AlarmReset(String Code);
	void Warning(String Code);
	void Alarm(String Code, String JobName);
	void Warning(String Code, String JobName);
	__property String   LastAlarmData[AnsiString Attr]    = {read = GetLastAlarmDataValue    };
	__property String   LastWarningData[AnsiString Attr]  = {read = GetLastWarningDataValue    };

	bool FindAlarm(String Code, TStringList* lstAlarm);

	bool AlarmExist();

	int  GetAlarmCount();

	TiXmlElement* GetAlarmNode(String Code);

	void AddAlarmList(AnsiString Code, AnsiString Msg, AnsiString Heavy);
	void ResetAllAlarm();
	String GetAlarmList();
	bool SameAlarmCheck(String Code);
};
extern _XMLAlarmList *AlarmList;
extern _XMLAlarmList *WarningList;
#endif
