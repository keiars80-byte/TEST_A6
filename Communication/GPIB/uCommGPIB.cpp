//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uCommGPIB.h"
#include "uLogCommon.h"

#include "uHWCommon.h"   // Kevin Simulation Mode
//---------------------------------------------------------------------------

#include <inifiles.hpp>
#include "ni488.h"

#pragma package(smart_init)

class TthrGPIB : TThread
{
private:
	void __fastcall Execute()
	{
		while(Terminated == false)
		{
			if( GPIB != NULL )
			{
//				Synchronize(&GPIB->Monitoring);
			}
			::SleepEx(30, false);	// 10 -> 30 // 200310
		}
	}
public:
	__fastcall TthrGPIB(bool CreateSuspended)
	{
		CoInitialize(NULL);
	}
	__fastcall ~TthrGPIB()
	{
		Terminate();
		CoUninitialize();
	}
};
//---------------------------------------------------------------------------
TthrGPIB* thrGPIB;
//---------------------------------------------------------------------------

_CommGPIB *GPIB;
//---------------------------------------------------------------------------

_CommGPIB::_CommGPIB()
{
	m_Connected = false;

	RcvList = new TStringList;
	CrSection = new TCriticalSection;

//	thrGPIB = new TthrGPIB(false);

	JobDataList->Add("Monitoring", jbl0, &Monitoring);
	JobDataList->Start("Monitoring");
}
//---------------------------------------------------------------------------

_CommGPIB::~_CommGPIB()
{
	if( thrGPIB ) delete thrGPIB;

	m_Connected = false;
	delete  RcvList;
	delete  CrSection ;
}
//---------------------------------------------------------------------------

void _CommGPIB::Open()
{
    Configuration("");

	m_ud = ibfind(m_GpibID.c_str());

	// Kevin Simulation Mode
	if( HWCommon->Simulation == true || HWCommon->TesterPass == true ) return;

	if (m_ud <= 0)
    {
		MessageDlg("GPIB open error.(ibfind)", mtError, TMsgDlgButtons() << mbOK, 0);
		return ;
	}

    ibonl (m_ud, 1);

    ibpad(m_ud  , m_PriID);      // primary id
    ibtmo(m_ud  , m_TimeOut);    // timeout
    ibeos(m_ud  , m_WriteEOI);   // end of string

    // All Mask Set
//  int mask = END| SRQI | RQS | CMPL | LOK | REM | CIC | ATN | TACS| LACS | DTAS | DCAS;
//    int mask = END  | CMPL | TIMO;

//  ibnotify(m_ud,mask, GPIBCallback,FrmGPIBComm);

	m_Connected = true;

    RcvBuffer = "";
}
//---------------------------------------------------------------------------

void _CommGPIB::Configuration(String FileName)
{

	if (FileName == "")
    {
        FileName = "GPIB.ini" ;
    }

    String Path = ExtractFilePath(Application->ExeName) + "\\ini\\" + FileName;

    if ( FileExists(Path) == false )
    {
        MessageDlg("Can't find " + FileName , mtError, TMsgDlgButtons() << mbOK, 0);
//        Application->Terminate();
        return;
    }

	TIniFile *IniFile = new TIniFile(Path);

	String tName    = IniFile->ReadString  ("GPIB", "Name"     , "");
	String tPriID   = IniFile->ReadString  ("GPIB", "PRI-ID"   , "");
	String tSecID   = IniFile->ReadString  ("GPIB", "SEC-ID"   , "");
	String tTimeOut = IniFile->ReadString  ("GPIB", "TimeOut"  , "");
	m_ScanTime      = IniFile->ReadInteger ("GPIB", "ScanTime" , 100);

	String tEOSValue = IniFile->ReadString ("GPIB", "EOSValue" , "");


    m_WriteEOI          = IniFile->ReadBool ("GPIB", "WriteEOI"             , true  );
    m_ReadEOS           = IniFile->ReadBool ("GPIB", "ReadEOS"              , true  );
    m_WriteEOSEOI       = IniFile->ReadBool ("GPIB", "WriteEOSEOI"          , false );
    m_Write8BitCompare  = IniFile->ReadBool ("GPIB", "Write8BitCompare"     , false );
    String tReadWriteTimeOut  = IniFile->ReadString      ("GPIB", "ReadWriteTimeOut"    , "T300ms");   // default 3 sec

    delete IniFile;

    if (tTimeOut == "TNONE"     ) m_TimeOut = 0 ;
	if (tTimeOut == "T10us"     ) m_TimeOut = 1 ;
    if (tTimeOut == "T30us"     ) m_TimeOut = 2 ;
    if (tTimeOut == "T100us"    ) m_TimeOut = 3 ;
    if (tTimeOut == "T300us"    ) m_TimeOut = 4 ;
    if (tTimeOut == "T1ms"      ) m_TimeOut = 5;
    if (tTimeOut == "T3ms"      ) m_TimeOut = 6 ;
	if (tTimeOut == "T10ms"     ) m_TimeOut = 7 ;
	if (tTimeOut == "T30ms"     ) m_TimeOut = 8 ;
	if (tTimeOut == "T100ms"    ) m_TimeOut = 9 ;
	if (tTimeOut == "T300ms"    ) m_TimeOut = 10 ;
    if (tTimeOut == "T1s"       ) m_TimeOut = 11 ;
	if (tTimeOut == "T3s"       ) m_TimeOut = 12 ;
    if (tTimeOut == "T10s"      ) m_TimeOut = 13 ;
    if (tTimeOut == "T30s"      ) m_TimeOut = 14 ;
    if (tTimeOut == "T100s"     ) m_TimeOut = 15 ;
	if (tTimeOut == "T300s"     ) m_TimeOut = 16 ;
    if (tTimeOut == "T1000s"    ) m_TimeOut = 17 ;

    m_TimeOut = GetimeOutValue(tTimeOut);
	m_ReadWriteTimeOut = GetimeOutValue(tReadWriteTimeOut);

    m_PriID = tPriID.ToInt() ;
	m_SecID = tSecID.ToInt() ;
	m_EOSValue = tEOSValue ;
	m_GpibID  = tName;
}
//---------------------------------------------------------------------------

int _CommGPIB::GetimeOutValue(String TimeOutStr)
{
    int tmpStr = -1 ;

	if (TimeOutStr == "TNONE"       ) tmpStr = 0 ;
    if (TimeOutStr == "T10us"       ) tmpStr = 1 ;
    if (TimeOutStr == "T30us"       ) tmpStr = 2 ;
    if (TimeOutStr == "T100us"      ) tmpStr = 3 ;
    if (TimeOutStr == "T300us"      ) tmpStr = 4 ;
    if (TimeOutStr == "T1ms"        ) tmpStr = 5;
    if (TimeOutStr == "T3ms"        ) tmpStr = 6 ;
    if (TimeOutStr == "T10ms"       ) tmpStr = 7 ;
    if (TimeOutStr == "T30ms"       ) tmpStr = 8 ;
    if (TimeOutStr == "T100ms"      ) tmpStr = 9 ;
    if (TimeOutStr == "T300ms"      ) tmpStr = 10 ;
    if (TimeOutStr == "T1s"         ) tmpStr = 11 ;
    if (TimeOutStr == "T3s"         ) tmpStr = 12 ;
    if (TimeOutStr == "T10s"        ) tmpStr = 13 ;
    if (TimeOutStr == "T30s"        ) tmpStr = 14 ;
    if (TimeOutStr == "T100s"       ) tmpStr = 15 ;
    if (TimeOutStr == "T300s"       ) tmpStr = 16 ;
    if (TimeOutStr == "T1000s"      ) tmpStr = 17 ;

    if (tmpStr < 0 )
    {
		MessageDlg("Invalid GPIB Time Out Value", mtError, TMsgDlgButtons() << mbOK, 0);
    }

    return tmpStr;
}
//---------------------------------------------------------------------------

String _CommGPIB::Read()
{
	CrSection->Acquire();
	try
    {
        char tmpData[1024 + 1];
        memset(tmpData, NULL, 1024);
        ibtmo(m_ud, m_ReadWriteTimeOut);
        ibrd(m_ud, tmpData, 1024);
        ibtmo(m_ud, m_TimeOut);
        String ret = tmpData;
        if (ret != "")
        {
            LogTester->AddLog("[GPIB] Read Data : " + ret) ;
        }
        return ret;
    }
    __finally
    {
		CrSection->Release() ;
	}
	return "";
}
//---------------------------------------------------------------------------

void _CommGPIB::Write(AnsiString cmd)
{
	try
	{
		LogTester->AddLog("[GPIB] Write Data : " + cmd) ;

		ibtmo(m_ud, m_ReadWriteTimeOut);

		//ibtmo(m_ud, m_ReadWriteTimeOut);
		ibtmo(m_ud, T1s);
		ibwrt(m_ud, cmd.c_str(), cmd.Length());
		ibtmo(m_ud, T300ms);
	}
    __finally
    {
    }

}
//---------------------------------------------------------------------------
//void __fastcall _CommGPIB::Monitoring()
void __fastcall _CommGPIB::Monitoring(_JobData* Data)
{
	int localIbsta;

	try
	{
		if( m_Connected == false ) return;
        String rTmp;

		ibwait( m_ud, 0 );
        localIbsta = ibsta;

		if (localIbsta & ERR )  rTmp != "" ? rTmp += "/ERR"    : rTmp = "ERR"  ;
		if (localIbsta & TIMO)  rTmp != "" ? rTmp += "/TIMO"   : rTmp = "TIMO" ;
		if (localIbsta & END )  rTmp != "" ? rTmp += "/END"    : rTmp = "END"  ;
        if (localIbsta & SRQI)  rTmp != "" ? rTmp += "/SRQI"   : rTmp = "SRQI" ;
		if (localIbsta & RQS )  rTmp != "" ? rTmp += "/RQS"    : rTmp = "RQS"  ;
		if (localIbsta & CMPL)  rTmp != "" ? rTmp += "/CMPL"   : rTmp = "CMPL" ;
        if (localIbsta & LOK )  rTmp != "" ? rTmp += "/LOK"    : rTmp = "LOK"  ;
		if (localIbsta & REM )  rTmp != "" ? rTmp += "/REM"    : rTmp = "REM"  ;
		if (localIbsta & CIC )  rTmp != "" ? rTmp += "/CIC"    : rTmp = "CIC"  ;
		if (localIbsta & ATN )  rTmp != "" ? rTmp += "/ATN"    : rTmp = "ATN"  ;
		if (localIbsta & TACS)  rTmp != "" ? rTmp += "/TACS"   : rTmp = "TACS" ;
		if (localIbsta & LACS)  rTmp != "" ? rTmp += "/LACS"   : rTmp = "LACS" ;
		if (localIbsta & DTAS)  rTmp != "" ? rTmp += "/DTAS"   : rTmp = "DTAS" ;
		if (localIbsta & DCAS)  rTmp != "" ? rTmp += "/DCAS"   : rTmp = "DCAS" ;

//        if ((!(localIbsta & ATN)) && (ibsta & TACS))  fTACSOn = true;
//        else fTACSOn = false;
//        if ((!(localIbsta & ATN)) && (ibsta & LACS))  fLACSOn = true;
//        else fLACSOn = false;

        if ((!(localIbsta & ATN)) && (localIbsta & TACS))  fTACSOn = true;
        else fTACSOn = false;

        if ((!(localIbsta & ATN)) && (localIbsta & LACS))  fLACSOn = true;
		else fLACSOn = false;

//      if (localIbsta & LACS) fLACSOn = true; else fLACSOn = false;
//      if (localIbsta & TACS) fTACSOn = true; else fTACSOn = false;

        short lines;
        iblines( m_ud, &lines );

		if( lines & ValidSRQ )
        {
			if( lines & BusSRQ )
            {
                fSRQEmpty = false;
				rTmp += "/SRQ Exist";
            }
            else
            {
				fSRQEmpty = true;
				rTmp += "/SRQ Empty";
            }
		}

        if (logBuffer != rTmp)
        {
            logBuffer = rTmp;
			LogTester->AddLog("[GPIB] " + logBuffer) ;
		}

    	if (fLACSOn == true)   // 수신가능할때 바로 데이터 수신
    	{
//    		Read2();
    	}

    	if (fTACSOn == true)   // 보낼수있을때 몽땅 송신한다.
    	{
    		if( SndBuffer != ""  )
    		{
    			Write(SndBuffer);
    			SndBuffer = "";
    		}
    	}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[_CommGPIB][Exception] RecvGLASS_DATA_SEND : " + e.Message);
	}
}
//---------------------------------------------------------------------------

bool _CommGPIB::GetLACS()
{
    return fLACSOn;
}
//---------------------------------------------------------------------------

bool _CommGPIB::GetTACS()
{
    return fTACSOn;
}
//---------------------------------------------------------------------------

bool _CommGPIB::GetSRQ()
{
	return !fSRQEmpty;
}
//---------------------------------------------------------------------------

int  _CommGPIB::GetRcvCount()
{
	return RcvBuffer.Length() ;
}
//---------------------------------------------------------------------------

int  _CommGPIB::GetSndCount()
{
    if (SndBuffer == "")
        return 0;
    else
        return 1;
}
//---------------------------------------------------------------------------

String  _CommGPIB::GetRcvData()
{
	CrSection->Acquire();
	try
	{

		String tmp  = RcvBuffer ;
		RcvBuffer = "";
		return  tmp;
	}
	__finally
	{
		CrSection->Release() ;
	}
	return "";
}
//---------------------------------------------------------------------------

void _CommGPIB::AddBuffer(String str)
{
	CrSection->Acquire();
	try
	{
		if (str != "")
		{
			RcvBuffer += str;
		}
	}
	__finally
	{
		CrSection->Release() ;
	}


}
//---------------------------------------------------------------------------

void    _CommGPIB::WriteSrq(int Srq)
{
	CrSection->Acquire();
	try
	{

		LogTester->AddLog("[GPIB] Send SRQ : 0x" + IntToHex(Srq, 2) + " , " + IntToStr(Srq) ) ;
		ibrsv(m_ud, Srq);
	}
	__finally
	{
		CrSection->Release() ;
	}
	
}
//---------------------------------------------------------------------------

void   _CommGPIB::AddWriteBuffer(String cmd)
{
	CrSection->Acquire();
	try
	{

		SndBuffer += cmd;
//		Write(SndBuffer);
//		SndBuffer = "";
    }
	__finally
	{
		CrSection->Release() ;
	}

}
//---------------------------------------------------------------------------

String _CommGPIB::Read2()
{
    try
	{
		if( fLACSOn == false ) return "";

        char tmpData[1024 + 1];
		memset(tmpData, NULL, 1024+1);
		ibtmo(m_ud, T300ms);
		ibrd(m_ud, tmpData, 1024);
        ibtmo(m_ud, m_TimeOut);
		String ret = tmpData;
		if (ret != "")
		{
			LogTester->AddLog("[GPIB] Read Data : " + ret) ;
//			AddBuffer(ret); // Kevin 2016.04.04 Modify : GPIB 통신 때문에 Software 느려짐 현상 수정.
		}
		return ret;
    }
    __finally
    {
        ReadFlag = false;
	}
	return "";
}
//---------------------------------------------------------------------------

void _CommGPIB::Write2(AnsiString cmd)
{
    try
    {
        LogTester->AddLog("[GPIB] Write Data : " + cmd) ;

		ibtmo(m_ud, m_ReadWriteTimeOut);
		ibtmo(m_ud, T1s);
        ibwrt(m_ud, cmd.c_str(), cmd.Length());
        ibtmo(m_ud, m_TimeOut);
    }
    __finally
	{
        WriteFlag = false;
    }
}
//---------------------------------------------------------------------------
