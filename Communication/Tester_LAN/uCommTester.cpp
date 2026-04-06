//---------------------------------------------------------------------------

#pragma hdrstop

#include "uCommTester.h"

#include "uLogCommon.h"

#include <IniFiles.hpp>
#include <memory> // Smart Pointer 사용하기위해 포함


const char STX = 0x02;
const char ETX = 0x03;

//---------------------------------------------------------------------------
#pragma package(smart_init)

TCommTester *CommTester;

TCommTester::TCommTester()
{
	mpCR = new TCriticalSection;

	PMServer = NULL;
	PMClient = NULL;

	msErrorReason = "";
	msHostIP      = "";

	mbSimulation = false;

	mpCR->Enter();
	try
	{
		LoadConfig();

		if( mbSimulation )
		{
		    PMServer = new TpsmTminTCPServer(NULL);  // Server 생성
			PMServer->Port = miPort;
			PMServer->OnAccept = PMServerAccept;
		    PMServer->OnClose  = PMServerClose;
		    PMServer->OnData   = PMServerData;
			PMServer->OnError  = PMServerError;
			PMServer->Open();

			tmrSimulMED = new TTimer(NULL);
			tmrSimulMED->OnTimer = tmrSimulMEDTimer;
			tmrSimulMED->Interval = 100;
			tmrSimulMED->Enabled  = false;
			//------------------------------------

			msHostIP = "127.0.0.1";
		}

		// Prober가 Client가 된다.
		PMClient = new TpsmTminTCPClient(NULL);

		PMClient->Host 			= msHostIP;
		PMClient->Port 			= miPort;
		PMClient->OnConnect 	= PMClientConnect;
		PMClient->OnData 		= PMClientData;
		PMClient->OnClose 		= PMClientClose;

		tmrComm = new TTimer(NULL);
		tmrComm->OnTimer = tmrCommTimer;
		tmrComm->Interval = 1000;
		tmrComm->Enabled = true;

		mbConnected = false; // 연결상태 초기화
	}
	__finally
	{
		mpCR->Leave();
	}
}

TCommTester::~TCommTester()
{
	tmrComm->Enabled = false;

	if( tmrComm  ) delete tmrComm;
	if( PMServer ) delete PMServer;
	if( PMClient ) delete PMClient;

	if( mpCR     ) delete mpCR;
}
//---------------------------------------------------------------------------

// Server 상태가 문제가 생기면 연결 해제 후 자동 재 설정하는 Timer
void __fastcall TCommTester::tmrCommTimer(TObject *obj)
{
	tmrComm->Enabled = false;

	static double dTimeStamp = GetCurrentTime();

	static TSocketState  PMClientSocketState=ssOpen;

	if( PMClient != NULL )
	{
		switch( miClientSeq )
		{
			case 0:
				if( GetCurrentTime() - dTimeStamp < 1000 ) break;
				PMClient->Open();
				miClientSeq++;
			break;

			case 1:
				if( PMClient->SocketState != ssConnected )
				{
					PMClient->Close();
					dTimeStamp = GetCurrentTime();
					miClientSeq = 0;
				}
				if( PMClientSocketState != PMClient->SocketState )
				{
					if( PMClient->SocketState == ssConnected )
					{
					}
				}
				PMClientSocketState = PMClient->SocketState;
			break;

			default:
				miClientSeq = 0;
			break;
		}
	}

	tmrComm->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TCommTester::tmrSimulMEDTimer(TObject *obj)
{
	tmrSimulMED->Enabled = false;

	static iTick = 0;

	iTick++;

	if( iTick == 10 ) // 100 mm Interval ( 1 Sec )
	{
		iTick = 0;

		AnsiString Msg1 = (char)STX;
		Msg1 += "MED,OK";
		Msg1 += (char)ETX;
		PMServer->Write(miSimulClientSocket,Msg1);
		tmrSimulMED->Enabled = false;
		return;
	}

	tmrSimulMED->Enabled = true;
}

void __fastcall TCommTester::LoadConfig()
{
	mpCR->Enter();
	try
	{
		String sPath = ExtractFilePath(Application->ExeName) + "Ini\\" + "Tester.ini";
	    std::unique_ptr <TIniFile> pIni(new TIniFile(sPath));

		msHostIP          =  pIni->ReadString ("TESTER" ,  "Host IP"   , "192.168.100.100");
		miPort            =  pIni->ReadInteger("TESTER" ,  "Port" , 13000);
		mbSimulation      =  pIni->ReadInteger("CONFIG" ,  "Simulation" , 0);
	}
	__finally
	{
		mpCR->Leave();
	}
}
//---------------------------------------------------------------------------

void __fastcall TCommTester::PMServerAccept(TObject *Sender, int Socket)
{
	AnsiString msg = "";

	msg = PMServer->SocketToAddress(Socket);
	LogTester->AddLog("Prober connected : " + msg);

	miSimulClientSocket = Socket;
}

void __fastcall TCommTester::PMServerClose(TObject *Sender, int Socket)
{
	AnsiString msg = "";
	msg = PMServer->SocketToAddress(Socket);
	LogTester->AddLog("Prober disconnected : " + msg);
}

void __fastcall TCommTester::PMServerData(TObject *Sender, int Socket)
{
	String sRecvMsg;
	sRecvMsg = PMServer->Read(Socket);
	TesterSimulatorMessage(Socket,sRecvMsg);
}

void __fastcall TCommTester::PMServerError(TObject *Sender, int Error, AnsiString sMsg)
{
	LogTester->AddLog("Server Exception : " + IntToStr(Error) + "," + sMsg);
}
//---------------------------------------------------------------------------

void __fastcall TCommTester::PacketAnalysis(AnsiString sTesterRcvData)
{           
	std::unique_ptr <TStringList> pToken(new TStringList);
	pToken->StrictDelimiter = true;
	pToken->CommaText = sTesterRcvData;

	CommMsg.RecvOK = true;

	for( int i = 0; i < pToken->Count; i++ )
	{
		CommMsg.AddRcvMsg(pToken->Strings[i]);
	}
}
//---------------------------------------------------------------------------

void TCommTester::Send(AnsiString sSendData)
{
	if( PMClient == NULL ) return;

	mpCR->Enter();
	try
	{
		if( mbConnected )
		{
			CommMsg.Init();

			LogTester->AddLog("[P->T] " + sSendData);
			sSendData.sprintf("%c%s%c",STX,sSendData.c_str(),ETX);

			PMClient->Write(sSendData);

			CommMsg.SendOK = true;
			CommMsg.RecvOK = false;
		}
	}
	__finally
	{
		mpCR->Leave();
	}
}
//---------------------------------------------------------------------------

void __fastcall TCommTester::TesterSimulatorMessage(int iSocket, AnsiString sRecvMessage)
{
	AnsiString sHeader;
	static AnsiString sRecvSimulCmd = "";
	int iSTXPos = 0;
	int iETXPos = 0;
	AnsiString vcmd = "";
	AnsiString Msg  = "";
	AnsiString Msg1 = "";
	sRecvSimulCmd += sRecvMessage;

	std::unique_ptr <TStringList> psList(new TStringList);
	psList->Clear();
	psList->StrictDelimiter=true;

	while(1)
	{
		iSTXPos = 0;
		iETXPos = 0;
		for( int i = 1; i<= sRecvSimulCmd.Length(); i++ )
		{
			if(sRecvSimulCmd[i]==STX)
			{
				iSTXPos=i;
				break;
			}
		}
		for( int i=1; i <=sRecvSimulCmd.Length(); i++ )
		{
			if( sRecvSimulCmd[i] == ETX )
			{
				iETXPos = i;
				break;
			}
		}
		if( iSTXPos == 0 ) break;
		if( iETXPos == 0 ) break;

		if( iETXPos > iSTXPos )
		{
			vcmd = "";
			for( int i = iSTXPos+1; i < iETXPos; i++ )
			{
				vcmd += sRecvSimulCmd[i];
			}
			psList->CommaText=vcmd;
			sHeader=psList->Strings[0];
			sHeader=Trim(sHeader);
			if		( sHeader =="INI" ) Msg = psList->Strings[0] + "," + "OK";
			else if ( sHeader =="TST" ) Msg = psList->Strings[0] + ",1";
			else if ( sHeader =="TMS" ) Msg = psList->Strings[0] + "," + "OK";
			else if ( sHeader =="GST" ) Msg = psList->Strings[0] + "," + "OK";
			else if ( sHeader =="MEA" ) Msg = psList->Strings[0] + "," + "OK";
			else if ( sHeader =="GED" ) Msg = psList->Strings[0] + "," + "OK";
			else if ( sHeader =="RST" ) Msg = psList->Strings[0] + "," + "OK";
			Msg1 = (char)STX;
			Msg1 += Msg;
			Msg1 += (char)ETX;

			PMServer->Write(iSocket,Msg1);
			sRecvSimulCmd.Delete(1,iETXPos);

			if ( sHeader =="MEA" ) tmrSimulMED->Enabled = true;
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TCommTester::PMClientConnect(TObject *Sender, int Socket)
{
	LogTester->AddLog("[Tester(Server)] Connected.");

	mbConnected = true;
}

void __fastcall TCommTester::PMClientData(TObject *Sender, int Socket)
{
	AnsiString sMsg = "";
	AnsiString vcmd = "";

	sMsg = PMClient->Read();

	if( sMsg == "" ) return;
	Trim(sMsg);

	msRcvBuffer = msRcvBuffer + sMsg;

	int iSTXPos;
	int iETXPos;

	while(1)
	{
		iSTXPos = 0;
		iETXPos = 0;
		for(int i = 1; i <= msRcvBuffer.Length(); i++ )
		{
			if( msRcvBuffer[i]== STX )
			{
				iSTXPos = i;
				break;
			}
		}
		for(int i = 1; i <= msRcvBuffer.Length(); i++ )
		{
			if( msRcvBuffer[i] == ETX )
			{
				iETXPos = i;
				break;
			}
		}
		if( iSTXPos == 0 ) break;
		if( iETXPos == 0 ) break;
		if( iETXPos < iSTXPos )break;
		if(iETXPos>iSTXPos)
		{
			vcmd = "";
			for(int i = iSTXPos+1; i < iETXPos; i++ )
			{
				vcmd += msRcvBuffer[i];
			}
			LogTester->AddLog("[T->P] " + vcmd);
			PacketAnalysis(vcmd);
			msRcvBuffer.Delete(1,iETXPos);
		}
	}
}

void __fastcall TCommTester::PMClientClose(TObject *Sender, int Socket)
{
	String msg = "";
	msg = PMClient->SocketToAddress(Socket);
	PMClient->Close();

	mbConnected = false;

	LogTester->AddLog("Client connection removed from IP : " + msg);
}
//---------------------------------------------------------------------------
