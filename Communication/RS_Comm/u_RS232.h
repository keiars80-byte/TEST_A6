//---------------------------------------------------------------------------

#ifndef u_RS232H
#define u_RS232H
//---------------------------------------------------------------------------

extern const char STX;
extern const char ETX;
extern const char SUB;
extern const char ENT;
extern const char LF;
extern const char CR;
extern const char BUF;
extern const char ACK;
extern const char NAK;
extern const char ZERO;

extern const char ENQ;
extern const char GD;

// 통신상태 enum
enum E_COMM_STATUS
{
	stsNone,       // communication status None
	stsGood,       // communication status good
	stsBad,        // communication status Bad
	stsWaiting     // communication status Waiting for reply
};

// 통신 우선순위
enum E_COMM_PRIORITY
{
	pLow,		   // communication priority low
	pMid,          // communication priority middle
	pHigh          // communication priority high
};

struct S_COMM_DATA
{
	String			DevName;      // 통신 장치 이름
	String			CmdName;      // 통신 명령 이름
	E_COMM_PRIORITY Priority;     // 통신 우선 순위
	int			    Address;      // 통신 주소
	int 		    Channel;      // 통신 채널
	String		    Value;        // 통신 적용 값 ( Read 명령시 ""로 처리해서 보낼것)

	AnsiString		Msg;          // 통신 장치에 보낼 message
	bool			ReplyMsg;     // 통신 장치에 송신시 통신장치로 부터의 응답 유/무( 응답 Message가 있을경우 true, 없을경우 false )

	int             TimeOut;      // 통신 타임아웃
	int             Delay;		  // 통신에서 한명령 처리하고 다음명령을 처리하기전 딜레이시간
};

struct S_CONTROLLER
{
	String PortName;
	String Name;
	int    Addr;
	int    Chan;
};

//---------------------------------------------------------------------------
#endif
