//---------------------------------------------------------------------------

#ifndef uCommTesterH
#define uCommTesterH
//---------------------------------------------------------------------------
#include "uComm.hpp"

#include <Vcl.ExtCtrls.hpp>

class S_TesterCommEvent
{
private:
	TStringList *mRcvMsgList;


public:
	S_TesterCommEvent()
	{
		mRcvMsgList = new TStringList;

		SendOK = false;
		RecvOK = false;
	};
	~S_TesterCommEvent()
	{
		mRcvMsgList->Clear();
		delete mRcvMsgList;
	};

	bool SendOK;
	bool RecvOK;

	void AddRcvMsg(String sMsg)
	{
    	mRcvMsgList->Add(sMsg);
	};

	void Init()
	{
		SendOK = false;
		RecvOK = false;

		mRcvMsgList->Clear();
	};

	String  GetRcvMsg(int iMsgNum)
	{
		if( mRcvMsgList->Count > iMsgNum )
		{
			return mRcvMsgList->Strings[iMsgNum];
		}
		else return "";
	};
};

enum E_CommTesterStatus
{
	sts_NONE=0,
	sts_OK=1,
	sts_NG=2,
	sts_WRONG_MSG=3,
};

//---------------------------------------------------------------------------
class TCommTester
{
private:
	AnsiString msHostIP;
	int  miPort;
	int  miClientSeq;
	bool mbConnected;
	bool mbSimulation;
	AnsiString msRcvBuffer;
	TCriticalSection *mpCR;
	TTimer *tmrComm;
	TTimer *tmrSimulMED;

	String mRevFirstMsg;
	String mRevSecondMsg;
	String mRevThirdMsg;
	String mRevFourthMsg;

	AnsiString msErrorReason;

private:
	void __fastcall tmrCommTimer(TObject *obj);

	void __fastcall tmrSimulMEDTimer(TObject *obj);
	void __fastcall StartSimulTimer(int iSocket);
	int  miSimulClientSocket;


private:
	// Tester Simulation Code
	//---------------------------------------------------------------------------
	TpsmTminTCPServer *PMServer;
	void __fastcall   PMServerAccept (TObject *Sender, int Socket);
	void __fastcall   PMServerData   (TObject *Sender, int Socket);
	void __fastcall   PMServerClose  (TObject *Sender, int Socket);
	void __fastcall   PMServerError  (TObject *Sender, int Error, AnsiString sMsg);
	void __fastcall   TesterSimulatorMessage(int iSocket, AnsiString sRecvMessage);
	//---------------------------------------------------------------------------


private:
	void __fastcall PMClientConnect (TObject *Sender, int Socket);
	void __fastcall PMClientData    (TObject *Sender, int Socket);
	void __fastcall PMClientClose   (TObject *Sender, int Socket);
	void __fastcall PacketAnalysis(AnsiString sTesterRcvData);

	void __fastcall LoadConfig();


public:

	TpsmTminTCPClient *PMClient;
	TCommTester();
	~TCommTester();

	S_TesterCommEvent CommMsg;

	void Send(AnsiString sSendData);


};
//---------------------------------------------------------------------------
extern TCommTester *CommTester;
#endif
