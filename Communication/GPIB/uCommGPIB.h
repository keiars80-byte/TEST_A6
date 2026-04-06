//---------------------------------------------------------------------------

#ifndef uCommGPIBH
#define uCommGPIBH
//---------------------------------------------------------------------------
#include "uJobDataList.h"

class _CommGPIB
{

private :
	bool        m_Connected;

    String      m_GpibID    ; //!<  GPIB Nane
    int         m_PriID     ; //!<  Primary ID
    int         m_SecID     ; //!<  Secondary ID
    int         m_ScanTime  ;
    int         m_TimeOut   ; //!<  Time Out
    int         m_BaseMsgNo ;
    int         m_ud        ;
    String      m_EOSValue  ;

    bool        m_WriteEOI      ;
    bool        m_ReadEOS       ;
    bool        m_WriteEOSEOI   ;
    bool        m_Write8BitCompare;
    int         m_ReadWriteTimeOut;

    bool        fSRQEmpty;
    bool        fTACSOn;
    bool        fLACSOn;
    bool        fWriting;
    String      logBuffer;
    TStringList *RcvList;


	String      RcvBuffer;
	AnsiString  SndBuffer;
	int         GetimeOutValue(String TimeOutStr);

    bool GetLACS();
	bool GetTACS();
    bool GetSRQ();
    int  GetRcvCount();
    int  GetSndCount();

	void AddBuffer(String str);

    bool WriteFlag;

	TCriticalSection *CrSection;

	void __fastcall Monitoring(_JobData* Data);

public :
    _CommGPIB();
    ~_CommGPIB();

    bool ReadFlag;


	void    Open();
	void    Configuration(String FileName);
	String  Read()  ;
	String  Read2()  ;
	void    Write2(AnsiString cmd) ;
    void    Write(AnsiString cmd) ;


//	void  __fastcall Monitoring();

	void    WriteSrq(int Srq);
	String  GetRcvData();
	void    AddWriteBuffer(String cmd);

	__property bool LACS  = {read = GetLACS};
	__property bool TACS  = {read = GetTACS};
	__property bool SRQ   = {read = GetSRQ};
	__property int  RcvCount = {read = GetRcvCount};
	__property int  SndCount = {read = GetSndCount};
	__property bool Connected = { read = m_Connected };
};

extern _CommGPIB *GPIB;
#endif
