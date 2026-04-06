//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uXMLAlarmDataList.h"

#include <memory>         // INI Files

#include "uLogCommon.h"
#include "uLogAlarmHistory.h"

#include "uJobDataList.h"

#include "uDMCIMComm.h"

#include "uXMLRunData.h"

#include "uFrmMain.h"

#include "uFrmAutoRun.h"
#include "uAutoRun.h"
#include "uDMCIMComm.h"
#include "uFrmPM_KR.h"
#include "uCommon.h"
//---------------------------------------------------------------------------
_XMLAlarmList *AlarmList;
_XMLAlarmList *WarningList;
#pragma package(smart_init)

_XMLAlarmList::_XMLAlarmList()
{
	LstAlarm = new TStringList;

	LastAlarmNode = NULL;
	LoadAlarmList();
}

_XMLAlarmList::~_XMLAlarmList()
{
	delete LstAlarm;
}
//---------------------------------------------------------------------------

void _XMLAlarmList::Init(String Category)
{
	DeleteItem("DATASECTION|ALARM","DATA");
}
//---------------------------------------------------------------------------

bool _XMLAlarmList::Alarm(String ID)
{
	if( ID == "" ) return true;

	CRSection->Acquire();

	bool bAlarmType = true;

	String sAlarmData;

	try
	{
		TStringList *lst = new TStringList;
		bool ret = FindAlarm(ID, lst);

		if( ret == false )
		{
			LogException->AddLog("Unknown Alarm ID : " + ID );
			ID = "9999";
			FindAlarm(ID, lst);
		}

		if (AlarmList->GetAlarmNode(ID) != NULL )  return  bAlarmType;

		String tmpLog;
		LogEqp->AddLog("Alarm---------------------------") ;
		LogEqp->AddLog("ID : " + lst->Strings[0]) ;
		LogEqp->AddLog("Heavy : " +  lst->Strings[2]);
		LogEqp->AddLog("Message : " + lst->Strings[1]) ;
		LogEqp->AddLog("--------------------------------") ;

		String sCode = "1";

		if( lst->Strings[2].UpperCase() == "TRUE" ) // Heavy Alarm
		{
			sCode = "1";
			lst->Strings[2] = "2";
			RunData->RunData["RUN"]["MODE"] = "NONE";
			CIM_STATE.EQPSTATE = eqsPause;
			if(CIM_STATE.e_Machine_Mode == mmNormal)  {	CIM_STATE.e_Machine_Mode = mmFault;	}
		}
		else
		{
			sCode = "5";
			lst->Strings[2] = "1";
			bAlarmType = false;
		}

		AddAlarmList(lst->Strings[0], lst->Strings[1], lst->Strings[2]);

		// JJangse 2019.05.23 : Warning Buzzer Modify
		if( lst->Strings[2] == "2" )
		{
			JobDataList->Start("BuzzerTowerAlarm");
			LogEqp->AddLog("Heavy-BuzzerTowerAlarm Job Start");
		}
		else
		{
			JobDataList->Start("BuzzerTowerWarning");
			LogEqp->AddLog("Light-BuzzerTowerWarning Job Start");
		}
//        JobDataList->Start("BuzzerTowerAlarm");

//		// ALLV,ALCD,ALID,ALTX
//		String sAlarmData = lst->Strings[2] + "," + sCode + "," + lst->Strings[0] + "," + lst->Strings[1];
		// ALCD,ALID,ALTX
		String sAlarmData = lst->Strings[0] + "," + sCode + "," +  lst->Strings[1];

		DMCIMComm->FireEvent("ALARM_SET","SET", sAlarmData);

		AutoRun->MachineStatusSend();

		SendMessage(MainForm->Handle, UM_ALARM, 0, 0);

		//jeonjaehoon 20181121 : When alarm event, auto run stop UI Change
		if( DMCIMComm->Connected )
		{
			SendMessage(frmAutoRun->Handle,UM_AUTORUN_STOP,NULL,NULL);
        }

		delete lst;
	}
    __finally
	{
		CRSection->Release();
	}

	return bAlarmType;
}
//---------------------------------------------------------------------------

void _XMLAlarmList::AlarmReset(String ID)
{
	TiXmlElement *Node = GetNode("DATASECTION|ALARM");

	for(     Node = Node->FirstChildElement();
			 Node;
			 Node = Node->NextSiblingElement() )
	{
		String sID = Node->Attribute("ID");

		if( sID == ID )
		{
		    TiXmlNode *ParentNode = Node->Parent();
			TiXmlElement *tmpNode = Node;

			TStringList *lst = new TStringList;
    		bool ret = FindAlarm(ID, lst);

    		if( ret == false )
    		{
    			LogException->AddLog("Unknown Alarm ID : " + ID );
    			ID = "9999";
				FindAlarm(ID, lst);
			}

			String sCode = "1";

			if( lst->Strings[2].UpperCase() == "TRUE" ) // Heavy Alarm
			{
				sCode = "1";
				lst->Strings[2] = "2";
				RunData->RunData["RUN"]["MODE"] = "NONE";
			}
			else
			{
				sCode = "5";
				lst->Strings[2] = "1";
			}

//			// ALLV,ALCD,ALID,ALTX
//			String sAlarmData = lst->Strings[2] + "," + sCode + "," + lst->Strings[0] + "," + lst->Strings[1];
			// ALLV,ALCD,ALID,ALTX
			String sAlarmData = lst->Strings[0] + "," + sCode + ","  + lst->Strings[1];

			DMCIMComm->FireEvent("ALARM_SET","RESET", sAlarmData);

			delete lst;

			if( LastAlarmNode == tmpNode ) LastAlarmNode = NULL;

			ParentNode->RemoveChild(tmpNode);
			Save();
			break;
		}
	}

	if( AlarmExist() == false )
	{
		CIM_STATE.EQPSTATE = eqsPause;
    }

	SendMessage(MainForm->Handle, UM_ALARM, 0, 0);
}
//---------------------------------------------------------------------------

void _XMLAlarmList::Warning(String ID)
{
    CRSection->Acquire() ;

	try
	{
		std::auto_ptr <TStringList > AlarmData(new TStringList);
	    AlarmData->LoadFromFile("Data\\WarningData.dat");
		TStringList *lst = new TStringList;

		String pattern;

	    pattern = Trim(ID) + ",[a-zA-Z0-9 ]+,[a-zA-Z0-9 ]+";

		String strMatch;

	    String tmpLog;
	    LogEqp->AddLog("Warning-------------------------") ;
	    LogEqp->AddLog("ID : " + lst->Strings[0]) ;
	    LogEqp->AddLog("Message : " + lst->Strings[1]) ;
	    LogEqp->AddLog("--------------------------------") ;
	    AddWarningList(lst->Strings[0], lst->Strings[1], lst->Strings[2]);

	    PostMessage(MainForm->Handle, UM_WARNING, 0, 0);
	    AlarmData->Clear();

		delete lst;
	}
    __finally
	{
		CRSection->Release();
	}
}
//---------------------------------------------------------------------------

void _XMLAlarmList::AddAlarmList(AnsiString ID, AnsiString Msg, AnsiString Heavy)
{
	TiXmlElement *tmpNode = AddItem("DATASECTION|ALARM","DATA");

	AnsiString Date  = FormatDateTime("YYYY/MM/DD hh:mm:ss", Now());

	tmpNode->SetAttribute("Time",  Date.c_str() );
	tmpNode->SetAttribute("ID",  ID.c_str());
	tmpNode->SetAttribute("Heavy",  Heavy.c_str());
	tmpNode->SetAttribute("Message",  Msg.c_str());

	Save();

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		AlarmHistory->AddLog( "[" + Date + "] [AUTO]" + ID + " - " + Msg) ;
	}
	else
	{
		AlarmHistory->AddLog( "[" + Date + "] " + ID + " - " + Msg) ;
    }
	LastAlarmNode = tmpNode;
}
//---------------------------------------------------------------------------

void _XMLAlarmList::ResetAllAlarm()
{
	TiXmlElement *Node = GetNode("DATASECTION|ALARM");

	/*
	// Original Code
	while( Node = Node->FirstChildElement() )
	{
		AlarmReset(Node->Attribute("ID"));
		Node = GetNode("DATASECTION|ALARM");
	}
	*/

	// 180411 fixed by james
	while( Node->FirstChildElement() )
	{
		AlarmReset(Node->FirstChildElement()->Attribute("ID"));
		Node = GetNode("DATASECTION|ALARM");
	}
	CIM_STATE.e_Machine_Mode = mmNormal;
	//
}
//---------------------------------------------------------------------------

void _XMLAlarmList::AddWarningList(AnsiString ID, AnsiString Msg, AnsiString Heavy)
{
	TiXmlElement *tmpNode = AddItem("DATASECTION|WARNING","DATA");

	AnsiString Date  = FormatDateTime("YYYY-MM-DD hh:mm:ss", Now());

	tmpNode->SetAttribute("Name"	, Date.c_str());
	tmpNode->SetAttribute("ID"		, ID.c_str());
	tmpNode->SetAttribute("Heavy"	, Heavy.c_str());
	tmpNode->SetAttribute("Message"	, Msg.c_str());

	Save();
	LastWarningNode  = tmpNode;
}
//---------------------------------------------------------------------------

String _XMLAlarmList::GetLastAlarmDataValue(AnsiString Attr)
{
	Attr = Trim(Attr);
	return LastAlarmNode->Attribute(Attr.c_str());
}
//---------------------------------------------------------------------------

String _XMLAlarmList::GetLastWarningDataValue(AnsiString Attr)
{
	Attr = Trim(Attr);
	return LastWarningNode->Attribute(Attr.c_str());
}
//---------------------------------------------------------------------------

bool _XMLAlarmList::AlarmExist()
{
	int Count = GetChildCount("DATASECTION|ALARM");

	if (Count > 0 ) return true;
	else return false;
}
//---------------------------------------------------------------------------

int  _XMLAlarmList::GetAlarmCount()
{
	TiXmlElement *Node = GetNode("DATASECTION|ALARM");
	int i = 0;

	for( Node = Node->FirstChildElement();
			 Node;
			 Node = Node->NextSiblingElement() )
	{
		i++;
	}

	return i;
}
//---------------------------------------------------------------------------

bool _XMLAlarmList::FindAlarm(String ID, TStringList* lst)
{
	lst->StrictDelimiter = true;
	lst->Delimiter = ',';

	for( int i = 0; i < LstAlarm->Count; i++ )
	{
		lst->CommaText = LstAlarm->Strings[i];

		if( ID == lst->Strings[0] )
		{
			return true;
		}
	}
	return false;
}

String _XMLAlarmList::GetAlarmList()
{
	String sName = "";
	TiXmlElement *Node = GetNode("DATASECTION|ALARM");

	for( Node = Node->FirstChildElement();
			 Node;
			 Node = Node->NextSiblingElement() )
	{
		if( sName == "" ) sName = Node->Attribute("ID");
		else			  sName = sName + "," + Node->Attribute("ID");
	}

	return sName;
}
//---------------------------------------------------------------------------

void _XMLAlarmList::LoadAlarmList()
{
	LstAlarm->Clear();

	String Path = ExtractFilePath(Application->ExeName) ;
	Path = Path + "Data\\AlarmData.dat";
	LstAlarm->LoadFromFile(Path);
}
//---------------------------------------------------------------------------

TiXmlElement* _XMLAlarmList::GetAlarmNode(String ID)
{
	TiXmlElement *Node = GetNode("DATASECTION|ALARM");

	for( Node = Node->FirstChildElement();
			 Node;
			 Node = Node->NextSiblingElement() )
	{
		String sID = Node->Attribute("ID");

		if( sID == ID )
		{
			return Node;
		}
	}

	return NULL;
}
//---------------------------------------------------------------------------
