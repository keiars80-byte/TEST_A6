//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsRS232_Manager.h"

#include <IniFiles.hpp>
#include "uLogCommon.h"
#include "uHWCommon.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TCOMPORT* COMPORT;

__fastcall TCOMPORT::TCOMPORT()
//	: TThread()
{
	LstCOMPORT = new TThreadList;
	// 포트정보를 읽고 생성
	ReadUsePort();


	// 200310 Serial Comm Test

	JobDataList->Add("COMPORT_COMMUNI", jbl1, &COMMUNICATE );
	JobDataList->Start("COMPORT_COMMUNI");

	// 200310 Serial Comm Test End

}
//---------------------------------------------------------------------------

__fastcall TCOMPORT::~TCOMPORT()
{
	m_bExit = true;
//	WaitForSingleObject(this, 2000);

	ClosePortAll(true);

	LstCOMPORT->Clear();
	delete LstCOMPORT;

	COMPORT = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TCOMPORT::Execute()
{
	m_bExit = false;

//	do
//	{
//		::SleepEx(100, false);
//		Synchronize(COMMUNICATE_CTRL);
//	}
//	while(! m_bExit);
}
//---------------------------------------------------------------------------

void TCOMPORT::ReadUsePort()
{
	String Path = "", tmpLog = "";
	String FileName = "Serial.ini";
	String LIST = "";

	TIniFile *IniFile;

	TStringList *tmpData = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;
	
	tmpSeparators << ',';

	Path = ExtractFilePath(ParamStr(0)) + "\\Ini\\RS_Comm\\" + FileName;

	if( FileExists(Path) == false )
	{
		tmpLog = "[ERROR] : " + FileName + " not found.";
		LogEqp->AddLog(tmpLog);
		MessageDlg(tmpLog, mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	IniFile = new TIniFile(Path);

	LIST = IniFile->ReadString("USING_PORT", "LIST", "");

	ExtractStrings(tmpSeparators, tmpWhiteSpace, LIST.c_str(), tmpData);

	if( !HWCommon->Simulation )
	{
	    for( int i = 0; i < tmpData->Count; i++ )
		{
	    	OpenPort(Trim(tmpData->Strings[i]));
		}
	}

	delete tmpData;
	delete IniFile;
}
//---------------------------------------------------------------------------

// Thread로 돌릴 통신 함수
void _fastcall TCOMPORT::COMMUNICATE(_JobData *Data)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			tmpPort->Communicate();
		}
	}
	__finally
	{
		LstCOMPORT->UnlockList();
    }
}
//---------------------------------------------------------------------------

// Thread로 돌릴 통신 함수
void _fastcall TCOMPORT::COMMUNICATE_CTRL()
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			tmpPort->Communicate();
		}
	}
	__finally
	{
		LstCOMPORT->UnlockList();
    }
}
//---------------------------------------------------------------------------

void TCOMPORT::OpenPort (AnsiString PortName)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		bool ret = false;

		TRS232Object* tmpPort = NULL;

		// 동일이름의 인스턴스를 못찾을경우 새로운 인스턴스 생성하고 Open_Port를한다.
	    if( PortOpenCheck(PortName) == false )
	    {
			tmpPort = new TRS232Object(PortName);
			ret = tmpPort->Open_Port();

			if( ret ) tmpLst->Add(tmpPort);
			else      delete tmpPort;
		}
	}
	__finally
	{
		LstCOMPORT->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TCOMPORT::ClosePort (AnsiString PortName)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];

			if( tmpPort->PORTNAME == PortName )
			{
			    tmpPort->Close_Port();
			    delete tmpPort;
				break;
			}
		}
	}
	__finally
	{
		LstCOMPORT->UnlockList();
    }
}
//---------------------------------------------------------------------------

void TCOMPORT::ClosePortAll(bool Enable)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			delete tmpPort;
		}
	}
	__finally
	{
		LstCOMPORT->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TCOMPORT::Add_COM_Msg(AnsiString PortName, S_COMM_DATA* Data)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			if( tmpPort->PORTNAME == PortName )
			{
				tmpPort->Add_COM_Msg(Data);
				break;
			}
		}
	}
	__finally
	{
		LstCOMPORT->UnlockList();
	}
}
//---------------------------------------------------------------------------

TDateTime TCOMPORT::Get_ReplyTime(AnsiString PortName)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;
		TDateTime Time = Now();

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			if( tmpPort->PORTNAME == PortName )
			{
				Time = tmpPort->ReplyTime;
				return Time;
			}
		}

		return Now();
	}
	__finally
	{
		LstCOMPORT->UnlockList();
	}

	return Now();
}
//---------------------------------------------------------------------------

int TCOMPORT::Get_Msg_Count(AnsiString PortName)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;
		int Count = 0;

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			if( tmpPort->PORTNAME == PortName )
			{
				Count = tmpPort->MsgCount;
				return Count;
			}
		}

		return 0;
	}
	__finally
	{
		LstCOMPORT->UnlockList();
	}

	return 0;
}
//---------------------------------------------------------------------------

AnsiString TCOMPORT::Get_Value(AnsiString PortName, S_COMM_DATA* Data)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;
		AnsiString Value = "";

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			if( tmpPort->PORTNAME == PortName )
			{
				Value = tmpPort->VALUE[Data];
				return Value;
			}
		}

		return "";
	}
	__finally
	{
		LstCOMPORT->UnlockList();
	}

	return "";
}
//---------------------------------------------------------------------------

E_COMM_STATUS TCOMPORT::Get_Status(AnsiString PortName, S_COMM_DATA* Data)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;
		E_COMM_STATUS Status = stsNone;

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			if( tmpPort->PORTNAME == PortName )
			{
				Status = tmpPort->STATUS[Data];
				return Status;
			}
		}

		return stsNone;
	}
	__finally
	{
		LstCOMPORT->UnlockList();
	}

	return stsNone;
}
//---------------------------------------------------------------------------

bool TCOMPORT::PortOpenCheck(AnsiString PortName)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			if( tmpPort->PORTNAME == PortName )
			{
				return tmpPort->Connected;
			}
		}

		return false;
	}
	__finally
	{
		LstCOMPORT->UnlockList();
	}

	return false;
}
//---------------------------------------------------------------------------

String TCOMPORT::IonState(AnsiString PortName)
{
	TList* tmpLst = LstCOMPORT->LockList();

	try
	{
		TRS232Object* tmpPort = NULL;

		for( int i = 0; i < tmpLst->Count; i++ )
		{
			tmpPort = (TRS232Object*) tmpLst->Items[i];
			if( tmpPort->PORTNAME == PortName )
			{
				String tmpValue = IntToStr(tmpPort->IONIZERSTATE_1+tmpPort->IONIZERSTATE_2);
				return tmpValue;
			}
		}

		return "0";
	}
	__finally
	{
		LstCOMPORT->UnlockList();
	}

	return "0";
}

//---------------------------------------------------------------------------
