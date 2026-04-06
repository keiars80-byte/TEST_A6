//---------------------------------------------------------------------------

#pragma hdrstop

#include "uDMCIMComm.h"

#include "uJobDataList.h"
#include <IniFiles.hpp>

#include "uLogCommon.h"
#include "uXMLRunData.h"
#include "uHWEngineObject.h"
#include "uHWCommon.h"
#include "uAutoStage.h"
#include "uJobDataList.h"
#include "uXMLAlarmDataList.h"
#include "uXMLPPID_4Head2.h"
#include "uXMLPosData.h"
#include "uFrmAutoRun.h"
#include "uXMLOptionData.h"
#include "uAutoStage.h"
#include "uCommon.h"
#include "uFrmAutoRun.h"
#include "uAutoTester.h"	// JJangse 20180726 : About LOTSTART
#include "uAutoEvent.h"
#include "RegularExpressions.hpp"
#include <memory>
#include "dm_MCC.h"
#include "uXMLPosData.h"
#include "uAutoRun.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma classgroup "System.Classes.TPersistent"
#pragma resource "*.dfm"

S_CIM_STATE CIM_STATE;

TDMCIMComm *DMCIMComm;
//---------------------------------------------------------------------------
__fastcall TDMCIMComm::TDMCIMComm(TComponent* Owner)
	: TDataModule(Owner)
{
	JobDataList->Add("CIMConnect"     , jbl10, &CIMConnect     	);
	JobDataList->Add("LoadingEnable"  , jbl10, &LoadingEnable  	);
	JobDataList->Add("UnloadingEnable", jbl10, &UnloadingEnable	);
	JobDataList->Add("OnlineScenario" , jbl10, &OnlineScenario	);

	LstEvent = new TThreadList;

	EventSetting();

	mbInterfacePossible = false;
	mbConnected         = false;
	mbOnline            = false;

	CIM_STATE.CYCLESTOP = false;

	PPIDSubSetup1  = new _XMLPPID4Head2;	// JJangse 2018.06.03 : Recipe List Request Modify

//	CIM_STATE.e_Machine_Mode = mmNormal;
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::DataModuleCreate(TObject *Sender)
{
	AutoEvent->EQ_PARAM = "0,0,0,0";

	m_ReceiveData = "";
	m_pMsgInfo = new TStringList();

	try
	{
		LoadECSMessage();
		LoadGlassData();

		if(CIMClient == NULL)
		{
			CIMClient = new TpsmTminTCPClient(NULL);
		}

		CIMClient->OnConnect = CIMClientConnect;
		CIMClient->OnData	 = CIMClientData;
		CIMClient->OnClose 	 = CIMClientClose;
		CIMClient->OnError 	 = CIMClientError;

		// Kevin : CIM Connection
//		SetConnect(true);
	}
	catch(Exception &e)
	{
		LogCIM->AddLog("[CIM] Server start error occurred. " + e.Message);
	}
}
//---------------------------------------------------------------------------

void TDMCIMComm::EventSetting()
{
	// Send Event
	AddEvent( "COMMUNICATION"                           , &SendCOMMUNICATION                     );	//ok
	AddEvent( "STATE_CHANGE_EVENT"                      , &SendSTATE_CHANGE_EVENT                ); //*OK
	AddEvent( "PROCESS_STATE_CHANGE_REPORT"             , &SendPROCESS_STATE_CHANGE_REPORT		 );   //CIM MSG CODE : 1043
	AddEvent( "EQP_PARAMETER_REPORT"          		    , &SendEQP_PARAMETER_REPORT				 );
	AddEvent( "GLASS_DATA_VALUE_FILE_REPORT"            , &SendGLASS_DATA_VALUE_FILE_REPORT      );
	AddEvent( "GLASS_SCRAP"                             , &SendGLASS_SCRAP                       );
	AddEvent( "LOAD_ENABLE"                             , &SendLOAD_ENABLE                       );
	AddEvent( "UNLOAD_ENABLE"                           , &SendUNLOAD_ENABLE                     );
	AddEvent( "ALARM_SET"                               , &SendALARM_SET                         );
	AddEvent( "RECIPE_CHANGE_REPORT"                    , &SendRECIPE_CHANGE_REPORT              ); //ok
	AddEvent( "MCC_UPLOAD_REPORT"                       , &SendMCC_UPLOAD_REPORT                 );
	AddEvent( "ROBOT_JOB_READY"                         , &SendROBOT_JOB_READY                  );

	AddEvent( "ALIVE_REPLY"                             , &SendALIVE_REPLY                       );
	AddEvent( "STATE_REQUEST_ACK"                       , &SendSTATE_REQUEST_ACK                 );
	AddEvent( "EQP_PARAMETER_REQ_ACK"                   , &SendEQP_PARAMETER_REQ_ACK             );
	AddEvent( "EQP_STATE_CHANGE_REQ_ACK"                , &SendEQP_STATE_CHANGE_REQ_ACK          );
	AddEvent( "PROCESS_STATE_CHANGE_ACK"                , &SendPROCESS_STATE_CHANGE_ACK          );
	AddEvent( "BUZZER_REPLY"                            , &SendBUZZER_REPLY                      );
	AddEvent( "GLASS_DATA_SEND_ACK"                     , &SendGLASS_DATA_SEND_ACK               );
	AddEvent( "LOAD_COMPLETE_REPLY"                     , &SendLOAD_COMPLETE_REPLY               );
	AddEvent( "UNLOAD_COMPLETE_REPLY"                   , &SendUNLOAD_COMPLETE_REPLY             );
	AddEvent( "ALARM_LIST_REQ_REPLY"                    , &SendALARM_LIST_REQ_REPLY              );
	AddEvent( "RECIPE_PATH_REQ_REPLY"                   , &SendRECIPE_PATH_REQ_REPLY             );
	AddEvent( "CIM_PARAMETER_REPLY"                     , &SendCIM_PARAMETER_REPLY               );
	AddEvent( "DCOLL_FAIL_REPLY"                        , &SendDCOLL_FAIL_REPLY                  );//jeonjaehoon 20220309 : D-Coll fail add


	// Receive Event
	AddEvent( "ALIVE"                                	, &RecvALIVE                             ); 	//ok
	AddEvent( "STATE_REQUEST"                        	, &RecvSTATE_REQUEST                     );     //ok
	AddEvent( "EQP_PARAMETER_REQ"                       , &RecvEQP_PARAMETER_REQ                 );		//ok
	AddEvent( "EQP_STATE_CHANGE_REQ"                    , &RecvEQP_STATE_CHANGE_REQ              );
	AddEvent( "PROCESS_STATE_CHANGE"            		, &RecvPROCESS_STATE_CHANGE );
	AddEvent( "BUZZER"                            		, &RecvBUZZER                            );
	AddEvent( "GLASS_DATA_SEND"                     	, &RecvGLASS_DATA_SEND                   );
	AddEvent( "LOAD_COMPLETE"                    		, &RecvLOAD_COMPLETE                     );
	AddEvent( "UNLOAD_COMPLETE"                   		, &RecvUNLOAD_COMPLETE                   );
	AddEvent( "ALARM_LIST_REQ"                    		, &RecvALARM_LIST_REQ                    );
	AddEvent( "RECIPE_PATH_REQ"                   		, &RecvRECIPE_PATH_REQ                   );
	AddEvent( "CIM_PARAMETER"                     		, &RecvCIM_PARAMETER                     );

	AddEvent( "COMMUNICATION_ACK"                       , &RecvCOMMUNICATION_ACK                 );
	AddEvent( "STATE_CHANGE_EVENT_REPLY"                , &RecvSTATE_CHANGE_EVENT_REPLY          );
	AddEvent( "PROCESS_STATE_CHANGE_REPORT_REPLY"       , &RecvPROCESS_STATE_CHANGE_REPORT_REPLY );
	AddEvent( "EQP_PARAMETER_REPORT_REPLY"          	, &RecvEQP_PARAMETER_REPORT_REPLY		 );
	AddEvent( "GLASS_DATA_VALUE_FILE_REPORT_REPLY"      , &RecvGLASS_DATA_VALUE_FILE_REPORT_REPLY);
	AddEvent( "GLASS_SCRAP_REPLY"                       , &RecvGLASS_SCRAP_REPLY                 );
	AddEvent( "LOAD_ENABLE_REPLY"                       , &RecvLOAD_ENABLE_REPLY                 );
	AddEvent( "UNLOAD_ENABLE_REPLY"                     , &RecvUNLOAD_ENABLE_REPLY               );
	AddEvent( "ALARM_SET_REPLY"                         , &RecvALARM_SET_REPLY                   );
	AddEvent( "RECIPE_CHANGE_REPORT_REPLY"              , &RecvRECIPE_CHANGE_REPORT_REPLY        );
	AddEvent( "MCC_UPLOAD_REPORT_REPLY"                 , &RecvMCC_UPLOAD_REPORT_REPLY           );
	AddEvent( "DCOLL_FAIL"                              , &RecvDCOLL_FAIL                        );//jeonjaehoon 20220309 : D-Coll fail add
    AddEvent( "ROBOT_JOB_READY_REPLY"                         , &RecvROBOT_JOB_READY_REPLY                  );
	// JHCho 2024/04/03
	AddEvent( "LOAD_REQUEST"                                	, &SendLOAD_REQUEST              ); 	//ok
	AddEvent( "UNLOAD_REQUEST"                                	, &SendUNLOAD_REQUEST            ); 	//ok

	AddEvent( "LOAD_REQUEST_REPLY"                            	, &RecvLOAD_REQUEST_REPLY              ); 	//ok
	AddEvent( "UNLOAD_REQUEST_REPLY"                          	, &RecvUNLOAD_REQUEST_REPLY            ); 	//ok

	AddEvent( "CIM_ABNORMAL"                          	, &RecvABNORMAL_INTERFACE            ); 	//ok
	AddEvent( "CIM_ABNORMAL_REPLY"                    	, &SendABNORMAL_INTERFACE_REPLY      ); 	//ok
	AddEvent( "SVID_SEND"                    	, &SendSVID_SEND      ); 	//ok
	AddEvent( "SVID_SEND_REPLY"                    	, &RecvSVID_SEND_REPLY      ); 	//ok

	AddEvent( "LOT_DCOL"                    	, &SendLotDCOL      ); 	//ok
	AddEvent( "LOT_DCOL_REPLY"                    	, &RecvLotDCOL_REPLY      ); 	//ok

	AddEvent( "GLS_DCOL"                    	, &SendGLSDCOL      ); 	//ok
	AddEvent( "GLS_DCOL_REPLY"                    	, &RecvGLSDCOL_REPLY      ); 	//ok



}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::DataModuleDestroy(TObject *Sender)
{
	InitEventList();
	delete LstEvent;
	delete PPIDSubSetup1;	// JJangse 2018.06.03 : Recipe List Request Modify

	if( CIMClient != NULL )
	{
		mbOnline    = false;
		mbConnected = false;
		delete CIMClient;
		CIMClient = NULL;
	}
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::SetConnect(bool Value)
{
	String sPath = ExtractFilePath(Application->ExeName) + "\\Ini\\CIMConfig.ini";
	std::auto_ptr <TIniFile> IniFile(new TIniFile(sPath));

	AnsiString Host = IniFile->ReadString("CIM","Host IP","127.0.0.1");
	AnsiString PortNo = IniFile->ReadString("CIM","Port","7000");

	switch( Value )
	{
		case true :
			JobDataList->Start("CIMConnect");
//			try
//			{
//				CIMClient->Close();
//
//				CIMClient->Host = Host;
//				CIMClient->Port = PortNo;
//				CIMClient->Name = Name;
//				CIMClient->Open();
//				if( CIMClient->SocketState == ssConnected )
//				{
//					mbConnected = true;
//				}
//			}
//			catch(Exception &e)
//			{
//				CIMTempIF->AddLog("CIM Server connection error occurred : " + e.Message);
//				mbConnected = false;
//			}
		break;

		case false :
			if( CIMClient == NULL )return;
			CIMClient->Close();
			// 180506 fixed by JJangse
			//JobDataList->Start("BuzzerTowerOffline");
			//
			mbOnline    = false;
			mbConnected = false;
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::CIMConnect(_JobData* Data)
{
	String sPath = ExtractFilePath(Application->ExeName) + "Ini\\CIMConfig.ini";
	std::auto_ptr <TIniFile> IniFile(new TIniFile(sPath));

	AnsiString Host = IniFile->ReadString("CIM","Host IP","127.0.0.1");
	AnsiString PortNo = IniFile->ReadString("CIM","Port","7000");

	switch( Data->Seq )
	{
		case 0 :
			CIMClient->Close();

			Data->SetTimeOut(1000);
			Data->Inc();
		break;

		case 1 :
			if( Data->CheckTimeOut() == true )
			{
				try
				{
					CIMClient->Host = Host;
					CIMClient->Port = PortNo;
					CIMClient->Name = Name;
					CIMClient->Open();
				}
				catch(Exception &e)
				{
					LogCIM->AddLog("CIM Server connection error occurred : " + e.Message);
					// 180506 fixed by JJangse
					//JobDataList->Start("BuzzerTowerOffline");
					//
					mbConnected = false;
				}
				Data->Inc();
				Data->SetTimeOut(2000);
			}
		break;

		case 2 :
			if( Data->CheckTimeOut() == true )
			{
				// 180506 fixed by JJangse
				//JobDataList->Start("BuzzerTowerOnline");
				//
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::CIMClientError(TObject *Sender, int Error, AnsiString Msg)
{
	mbConnected = false;
	LogCIM->AddLog("[CIM] Server Exception : "+IntToStr(Error)+","+Msg);
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::CIMClientClose(TObject *Sender, int Socket)
{
	String msg = "";

	msg = CIMClient->SocketToAddress(Socket);
	mbConnected = false;
	mbOnline = false;

	LogCIM->AddLog("[CIM] Client Connection removed from IP : " + msg);
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::CIMClientConnect(TObject *Sender, int Socket)
{
	String msg = "";
	msg = CIMClient->SocketToAddress(Socket);
	LogCIM->AddLog("[CIM] Client Connection established from IP : " + msg);

	msg = CIMClient->SocketToPort(Socket);
	LogCIM->AddLog("[CIM] Client Connection established from Port : " + msg);

	mbConnected = true;
	mbOnline    = false;

	DMCIMComm->FireEvent("COMMUNICATION","OK","");
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::CIMClientData(TObject *Sender, int Socket)
{
	int nLength = 0;
	int nTailPos = 0;
	String msg = "";

	msg = CIMClient->Read();
	msg = msg.Trim();

	m_ReceiveData = m_ReceiveData + msg;

	while(m_ReceiveData.Length() > 0)
	{
		nTailPos = m_ReceiveData.Pos("#");
		if(nTailPos > 0)
		{
			String sData = m_ReceiveData.SubString(1, nTailPos);
			PacketAnalysis(sData);
			m_ReceiveData.Delete(1, nTailPos);
		}
		else
		{
			break;
		}
	}

	nLength = m_ReceiveData.Length();
	if(nLength >= 5000)
	{
		m_ReceiveData = "";
	}
}
//---------------------------------------------------------------------------

void TDMCIMComm::PacketAnalysis(String msg)
{
	TStringList* token = new TStringList;

//	DataDelimited(token,msg);

	token->StrictDelimiter = true;
	token->Delimiter = '|';
	token->DelimitedText = msg.SubString(1,msg.Pos("#")-1);

	String tmpName  = "";
	String tmpData1 = "";
	String tmpData2 = "";

	int index = 0;

	while( index < token->Count )
	{
		if( index == 0 )
		{
			tmpName  = token->Strings[0];
			tmpData1 = "";
			tmpData2 = "";
		}
		else if( index == 1 ) tmpData1 = token->Strings[1];
		else if( index == 2 ) tmpData2 = token->Strings[2];

		++index;
	}
	token->Clear();
	delete token;

	if( tmpName != "MCC_UPLOAD_REPORT_REPLY" && tmpName != "SVID_SEND_REPLY" )
	{
		LogCIM->AddLog("RECV : " + msg);
    }
	FireEvent(tmpName, tmpData1, tmpData2);
//	FireEvent(tmpName, tmpData1, tmpData2);
}
//---------------------------------------------------------------------------

void TDMCIMComm::InitEventList()
{
	TList* tmpList = LstEvent->LockList();

	try
	{
		S_COMEvent* tmpEvent;

		for( int i = 0; i < tmpList->Count; i++ )
		{
			tmpEvent = (S_COMEvent*) tmpList->Items[i];
			delete tmpEvent;
			tmpEvent = NULL;
		}

		tmpList->Clear();
	}
	__finally
	{
		LstEvent->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TDMCIMComm::AddEvent(String sEventName ,TOnEvent Event)
{
	TList* tmpList = LstEvent->LockList();

	try
	{
		S_COMEvent* tmpEvent = new S_COMEvent();

		tmpEvent->EventName = sEventName;
		tmpEvent->Event     = Event;

		tmpList->Add(tmpEvent);
	}
	__finally
	{
        LstEvent->UnlockList();
    }
}
//---------------------------------------------------------------------------

S_COMEvent* TDMCIMComm::FindEvent(String sEventName)
{
	TList* tmpList = LstEvent->LockList();

	try
	{
		for( int i = 0; i < tmpList->Count; i++ )
		{
			S_COMEvent* tmpEvent = (S_COMEvent*) tmpList->Items[i];
			if( tmpEvent->EventName == sEventName )
			{
				return tmpEvent;
			}
		}

		return NULL;
	}
	__finally
	{
		LstEvent->UnlockList();
	}

	return NULL;
}
//---------------------------------------------------------------------------

void TDMCIMComm::InitEvent()
{

	TList* tmpList = LstEvent->LockList();

	try
	{
		for( int i = 0; i < tmpList->Count; i++ )
		{
			S_COMEvent* tmpEvent = (S_COMEvent*) tmpList->Items[i];
			tmpEvent->Enabled = false;
		}

	}
	__finally
	{
		LstEvent->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TDMCIMComm::GetEventList(TStringList* lst)
{
	TList* tmplst = LstEvent->LockList();
	S_COMEvent* tmpEvent = NULL;

	try
	{
		for( int i = 0; i < tmplst->Count; i++ )
		{
			tmpEvent = (S_COMEvent*) tmplst->Items[i];
			lst->Add(tmpEvent->EventName);
		}
	}
	__finally
	{
		LstEvent->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TDMCIMComm::FireEvent(String sEventName, String Data1, String Data2)
{
	try
	{
		S_COMEvent* tmpEvent = FindEvent(sEventName);

		if( tmpEvent )
	    {
			tmpEvent->Data1 = Data1;
			tmpEvent->Data2 = Data2;
			tmpEvent->Enabled = true;
			tmpEvent->Time = Now();

			FOnEvent = tmpEvent->Event;
			FOnEvent(Data1, Data2);
	    }
	    else
		{
			String tmpLog = "[" + sEventName + "] skip function .";
			LogEqp->AddLog(tmpLog);
		}
	}
	catch(Exception &e)
	{
		String tmpStr = "[Exception] Event Name : " + sEventName;
		LogCIM->AddLog(tmpStr);
		tmpStr = "[Exception] Event Data1 : " + Data1;
		LogCIM->AddLog(tmpStr);
		tmpStr = "[Exception] Event Data2 : " + Data2;
		LogCIM->AddLog(tmpStr);
		tmpStr = "[Exception] Message : " + e.Message;
		LogCIM->AddLog(tmpStr);
	}
}
//---------------------------------------------------------------------------

void TDMCIMComm::LoadGlassData()
{
	String sPath = ExtractFilePath(Application->ExeName) + "Data\\GlassData.dat";
	std::auto_ptr <TStringList> stList(new TStringList);
	std::auto_ptr <TStringList> stListSub(new TStringList);
	stList->Clear();
	stList->LoadFromFile(sPath);
	stListSub->Clear();
	stListSub->StrictDelimiter = true;

	TempGlassData.Length = 0;
	NowGlassData.Length  = 0;

	for( int i = 0; i < stList->Count; i++ )
	{
		TempGlassData.Length += 1;
		stListSub->CommaText = stList->Strings[i];
		TempGlassData[TempGlassData.Length-1].ItemName = stListSub->Strings[0];
		TempGlassData[TempGlassData.Length-1].Value    = "";

		NowGlassData.Length += 1;
		NowGlassData[NowGlassData.Length-1].ItemName = stListSub->Strings[0];
		NowGlassData[NowGlassData.Length-1].Value    = stListSub->Strings[1];
	}
}
//---------------------------------------------------------------------------

void TDMCIMComm::SetGlassData()
{
	std::auto_ptr <TStringList> stList(new TStringList);
	stList->Clear();
	for( int i = 0; i < TempGlassData.Length; i++ )
	{
		NowGlassData[i].Value = TempGlassData[i].Value.Trim();
		stList->Add(NowGlassData[i].ItemName + "," + NowGlassData[i].Value);
//		TempGlassData[i].Value = ""; // 다음 정보를 위해 미리 초기화
	}

	String sPath = ExtractFilePath(Application->ExeName) + "Data\\GlassData.dat";
	stList->SaveToFile(sPath);

	// Shinsw 2024.09.06 : Set Glass Data.
	if( DMCIMComm->GlassData["CST_TYPE_A"] == "TSP" ) // OCTA CST
	{
		AutoRun->SetGlassInfo("A");
		//A Glass RunData Set
		if( DMCIMComm->GlassData["PPID_A"] == "" )   //A Glass가 Dummy Glass 일 경우(조건은 바뀔수 있음)
		{                                                // B Glass가 Dummy Glass가 아닐 경우 B Glass set
			AutoRun->SetGlassInfo("B");                        //B Glass RunData Set
		}
	}
	else
	{
		AutoRun->SetGlassInfo("A");                            //A Glass RunData Set
	}
}
//---------------------------------------------------------------------------

void TDMCIMComm::InitGlassData()
{
	std::auto_ptr <TStringList> stList(new TStringList);
	stList->Clear();

	for( int i = 0; i < NowGlassData.Length; i++ )
	{
		NowGlassData[i].Value = "";
		stList->Add(NowGlassData[i].ItemName + "," + NowGlassData[i].Value.Trim());
	}
	String sPath = ExtractFilePath(Application->ExeName) + "Data\\GlassData.dat";
	stList->SaveToFile(sPath);
}
//---------------------------------------------------------------------------
//HCY Add 12/11/2015: 248 XMTM ECS Function Impletmet
void TDMCIMComm::LoadECSMessage()
{
//	String Path = ExtractFilePath(Application->ExeName);
//	Path = Path + "EcsMsg.lst";
//
//	m_pMsgInfo->LoadFromFile(Path);
//
//	if( !FileExists(Path) ) m_pMsgInfo = NULL ;
}
//HCY Add 12/11/2015: 248 XMTM ECS Function Impletmet
int TDMCIMComm::GetECSMessageCount()
{
	if( m_pMsgInfo == NULL ) return 0;

	return m_pMsgInfo->Count;
}
//HCY Add 12/11/2015: 248 XMTM ECS Function Impletmet
String TDMCIMComm::ConvertECSMessage(String sMsg,bool bMsgType)
{
	String sTmp = "";

	TStringList* sSubList = new TStringList;
	sSubList->StrictDelimiter = true;
	sSubList->Delimiter = ',';
	sSubList->Clear();

	if( m_pMsgInfo == NULL )
	{
		delete sSubList;
		return NULL;
	}

	for( int i = 0; i < m_pMsgInfo->Count; i++ )
	{
		if( Trim(m_pMsgInfo->Strings[i]) == "" ) continue; // Data가 빈공간은 패스 ~

		sSubList->DelimitedText = Trim( m_pMsgInfo->Strings[i] );

		if( bMsgType == true )
		{
			if( sMsg == sSubList->Strings[0] ) sTmp = sSubList->Strings[1];
		}
		else
		{
			if( sMsg == sSubList->Strings[1] ) sTmp = sSubList->Strings[0];
		}
	}

	delete sSubList;
	return sTmp;
}
void TDMCIMComm::Send(String Name, String Data1, String Data2)
{
	String sendmsg = "";

	S_COMEvent* tmpEvent = FindEvent(Name);

	if( tmpEvent )
	{
		tmpEvent->Data1 = Data1;
		tmpEvent->Data2 = Data2;
		tmpEvent->Enabled = true;
		tmpEvent->Time = Now();
	}

	sendmsg = Name;
//	if( tmpName.Pos("#") > 0 ) tmpName.SubString(1,tmpName.Pos("#") - 1);	//HCY Add 12/11/2015: 248 XMTM ECS Function Impletmet
//	sendmsg = ConvertECSMessage(Name,true); //HCY Add 12/11/2015: 248 XMTM ECS Function Impletmet

//	if( Data1 != "" )
//	{
//		sendmsg = sendmsg + "|" + Data1;
//	}
//	else
//	{
//		sendmsg = sendmsg + "|";
//	}
//
//	if( Data2 != "" )
//	{
//		sendmsg = sendmsg + "|" + Data2;
//	}
//	else
//	{
//		sendmsg = sendmsg + "|";
//	}

	if( Data1 != "" || Data1 != NULL)
	{
		sendmsg = sendmsg + "|" + Data1;
	}

	if( Data2 != "" )
	{
		sendmsg = sendmsg + "|" + Data2;
	}

	sendmsg = sendmsg + "#";

	if( mbConnected == true )
	{
		CIMClient->Write(sendmsg);
//		if(Name.Pos("MCC") > 0 )  	{LogMCC->AddLog("SEND : [" + Name + "]" + sendmsg);}
//		else						{LogEqp->AddLog("SEND : [" + Name + "]" + sendmsg);} //Shinbh	20201126	:	[Modify] MCC Log Separate
//		LogMcc->AddLog("SEND : [" + Name + "]" + sendmsg);
	}
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::LoadingEnable(_JobData* Data)
{
	S_COMEvent* tmp1;
	S_COMEvent* tmp2;
	String sCode = "";

	// CSOT T3 Array와 TEG 에서 변경없이 쓰기위해 중간 Interface 맞추기위해 사용
//	if( CIMTempIF->CheckLoaderInSaftyPIO() == false )
//	{
//		CIMTempIF->AlarmSet("51003");
//		DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");
//		Data->Error();
//		return;
//	}

	switch( Data->Seq )
	{
		case 0 :
			InitEvent();

			MsgForWaiting = "";

			FireEvent("LOAD_REQUEST","","");
//            // 180504 added by james
//			HWEngine->OnOff["LEFT_STAGE_ACESS_POSSIBLE"] = ioOn;
			//
			Data->Seq++;
		break;

		case 1 :
			if( MsgForWaiting != "LOAD_REQUEST_REPLY" )
			{
				MsgForWaiting = "LOAD_REQUEST_REPLY";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("LOAD_REQUEST");
			tmp2  = FindEvent("LOAD_REQUEST_REPLY");
			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Seq++;
			}

//			Data->Seq++;
		break;

		case 2 :
			if( MsgForWaiting != "GLASS_DATA_SEND" )
			{
				MsgForWaiting = "GLASS_DATA_SEND";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("GLASS_DATA_SEND");
			tmp2  = FindEvent("GLASS_DATA_SEND_ACK");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;
				JobDataList->Start("LightCurtainMuting_On");
				if( tmp2->Data1 == "X" )
				{
					Data->Alarm("2053");
					return;
				}

				Data->Seq++;
    		}
		break;

		case 3 :
			//if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOn");
			if( MsgForWaiting != "LOAD_ENABLE_REPLY" )

			FireEvent("LOAD_ENABLE","","");
			Data->Seq++;
		break;

		case 4 :
			if( MsgForWaiting != "LOAD_ENABLE_REPLY" )
			{
				MsgForWaiting = "LOAD_ENABLE_REPLY";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("LOAD_ENABLE");
			tmp2  = FindEvent("LOAD_ENABLE_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
    			tmp1->Enabled = false;
				tmp2->Enabled = false;

//				CIM_STATE.EQPSTATE = eqsReady;

				SetGlassData();
				LogEqp->AddLog("LoadingEnable Load_Enable SetGlassData");

				Data->Seq = 6;
			}
		break;

		case 5 :
		{
			if( MsgForWaiting != "LOAD_HAND_DOWN_COMPLETION" )
			{
				MsgForWaiting = "LOAD_HAND_DOWN_COMPLETION";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("LOAD_HAND_DOWN_COMPLETION");
			tmp2  = FindEvent("LOAD_HAND_DOWN_COMPLETION_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true)
			{
				if( AutoStage->CheckGlassExist() == true  )
				{
//					DMCIMComm->FireEvent("STAGE_GLASS_EXIST","O","");
					SetGlassData();
					LogEqp->AddLog("LoadingEnable Load_Hand_Down_Comp SetGlassData");
//                    AutoTester->LOTStartCheckFileSave();	// JJangse 20180726 : About LOTSTART

				    tmp1->Enabled = false;
				    tmp2->Enabled = false;

					Data->Seq++;
				}
			}
		}
		break;

		case 6 :
		{
			if( MsgForWaiting != "LOAD_COMPLETE" )
			{
				MsgForWaiting = "LOAD_COMPLETE";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("LOAD_COMPLETE");
			tmp2  = FindEvent("LOAD_COMPLETE_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				tmp1  = FindEvent("STATE_CHANGE_EVENT");
				tmp2  = FindEvent("STATE_CHANGE_EVENT_REPLY");
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Seq++;

				Data->SetDelay(1500);

				SaveMCCLog("X_ROBOT_ARM_CHECK_L","START");
				SaveMCCLog("X_ROBOT_ARM_CHECK_R","START");

				SaveMCCLog("X_GLS_EXIT_CHECK","START");
				SaveMCCLog("X_GLS_EXIT_CHECK","END");

				SaveMCCLog("X_ROBOT_ARM_CHECK_L","END");
				SaveMCCLog("X_ROBOT_ARM_CHECK_R","END");

//				if( HWCommon->Simulation == true )
//				{
//                    AutoStage->SimulGlassSensor(ioOn);
//                }
			}

			if( AutoStage->CheckRobotArmIn() == true )
			{
				if(HWEngine->IOExist["X-RAY_REMOTE_ON"] == true && HWEngine->OnOff["X-RAY_REMOTE_ON"] != ioOn)
				{
					HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOn;
					LogEqp->AddLog("[X-RAY IONIZER] IONIZER ON");
				}
			}
			else
			{
				if(HWEngine->IOExist["X-RAY_REMOTE_ON"] == true && HWEngine->OnOff["X-RAY_REMOTE_ON"] != ioOff)
				{
					HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
					LogEqp->AddLog("[X-RAY IONIZER] IONIZER OFF");
				}
			}
		}
		break;

		case 7 :
			if( Data->CheckDelay() == false ) break;

			CIM_STATE.EQPSTATE = eqsRun;

			Data->Seq++;
		break;

		case 8 :
//			if( MsgForWaiting != "STATE_CHANGE_EVENT_REPLY" )
//			{
//				MsgForWaiting = "STATE_CHANGE_EVENT_REPLY";
//				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
//			}
//
//			tmp1  = FindEvent("STATE_CHANGE_EVENT");
//			tmp2  = FindEvent("STATE_CHANGE_EVENT_REPLY");
//
//			if( tmp1->Enabled == true && tmp2->Enabled == true )
//			{
//				tmp1->Enabled = false;
//				tmp2->Enabled = false;

				Data->Seq++;
//			}
		break;

		case 9 :
//			if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");
			// 180504 added by james
//			HWEngine->OnOff["LEFT_STAGE_ACESS_POSSIBLE"] = ioOff;
			//
			HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"] = ioOff;                          //Shinbh	20230418	:	[add] Light Curtain Muting Seq
			HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"] = ioOff;
			LogEqp->AddLog("[Light Curtain Muting] OFF");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::UnloadingEnable(_JobData* Data)
{
	S_COMEvent* tmp1;
	S_COMEvent* tmp2;

	// CSOT T3 Array와 TEG 에서 변경없이 쓰기위해 중간 Interface 맞추기위해 사용
//	if( CIMTempIF->CheckLoaderInSaftyPIO() == false )
//	{
//		CIMTempIF->AlarmSet("51003");
//		DMCIMComm->FireEvent("INITIALIZE_REQUEST","","");
//		Data->Error();
//		return;
//	}

	switch( Data->Seq )
	{
		case 0 :
			InitEvent();

			MsgForWaiting = "";

			Data->Seq = 4;
		break;

		case 1 :
			Data->Seq++;
		break;

		case 2 :
			Data->Seq++;
		break;

		case 3 :
			Data->Seq++;
		break;

		case 4 :
			FireEvent("UNLOAD_REQUEST","","");
//            // 180504 added by james
//			HWEngine->OnOff["LEFT_STAGE_ACESS_POSSIBLE"] = ioOn;
			//
    		Data->Seq++;
		break;

		case 5 :
			if( MsgForWaiting != "UNLOAD_REQUEST_REPLY" )
			{
				MsgForWaiting = "UNLOAD_REQUEST_REPLY";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("UNLOAD_REQUEST");
			tmp2  = FindEvent("UNLOAD_REQUEST_REPLY");

    		if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Seq++;
    		}
		break;

		case 6 :
			if( MsgForWaiting != "GLASS_DATA_SEND" )
			{
				MsgForWaiting = "GLASS_DATA_SEND";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("GLASS_DATA_SEND");
			tmp2  = FindEvent("GLASS_DATA_SEND_ACK");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				JobDataList->Start("LightCurtainMuting_On");

    			tmp1->Enabled = false;
				tmp2->Enabled = false;

    			if( tmp2->Data1 == "X" )
    			{
    				Data->Alarm("2053");
    				return;
    			}

				if( tmp1->Data1 == "X" )
				{
    				//UNLOAD
					Data->Seq++;
				}
				else if( tmp1->Data1 == "O" )
				{
					//Exchange
					Data->Seq = 14;
				}
    		}
		break;

		case 7 :
//			if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOn");
			//HEEHO : 20201224
			if(HWEngine->IOExist["X-RAY_REMOTE_ON"] == true )
			{
				HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOn;
				LogEqp->AddLog("[X-RAY IONIZER] IONIZER ON");
			}

//			CIM_STATE.EQPSTATE = eqsReady;

			FireEvent("UNLOAD_ENABLE","","");
			Data->Seq++;
		break;

		case 8 :
			if( MsgForWaiting != "UNLOAD_ENABLE_REPLY" )
			{
				MsgForWaiting = "UNLOAD_ENABLE_REPLY";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("UNLOAD_ENABLE");
			tmp2  = FindEvent("UNLOAD_ENABLE_REPLY");

    		if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
    			tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Seq = 10;
				SaveMCCLog("X_ROBOT_ARM_CHECK_L","START");
				SaveMCCLog("X_ROBOT_ARM_CHECK_R","START");
    		}
		break;

		case 9 :
			if( MsgForWaiting != "UNLOAD_HAND_UP_COMPLETION" )
			{
				MsgForWaiting = "UNLOAD_HAND_UP_COMPLETION";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("UNLOAD_HAND_UP_COMPLETION");
			tmp2  = FindEvent("UNLOAD_HAND_UP_COMPLETION_REPLY");

    		if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				if( AutoStage->CheckGlassNotExist() == true )
				{
//					DMCIMComm->FireEvent("STAGE_GLASS_EXIST","X","");

					InitGlassData();

					tmp1->Enabled = false;
					tmp2->Enabled = false;

					Data->Seq++;
				}
    		}
		break;

		case 10 :

			if( MsgForWaiting != "UNLOAD_COMPLETE" )
			{
				MsgForWaiting = "UNLOAD_COMPLETE";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("UNLOAD_COMPLETE");
			tmp2  = FindEvent("UNLOAD_COMPLETE_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				tmp1  = FindEvent("STATE_CHANGE_EVENT");
				tmp2  = FindEvent("STATE_CHANGE_EVENT_REPLY");
				tmp1->Enabled = false;
				tmp2->Enabled = false;

//				if( HWCommon->Simulation == true )
//				{
//					AutoStage->SimulGlassSensor(ioOff);
//				}
				

				SaveMCCLog("X_ROBOT_ARM_CHECK_L","END");
				SaveMCCLog("X_ROBOT_ARM_CHECK_R","END");

				if( AutoStage->CheckGlassNotExist() == true )	InitGlassData();

				SetGlassData();
				LogEqp->AddLog("UnloadingEnable Unload_Comp SetGlassData");

				if (CIM_STATE.CYCLESTOP == true )     //CIM MSG CODE : 1043
				{
					Data->Stop();
					SendMessage(frmAutoRun->Handle,UM_AUTORUN_STOP,NULL,NULL);
					break;
				}

				//UNLOAD
				Data->Seq = 11;

				Data->SetDelay(1000);
				break;
			}
			tmp1  = FindEvent("LOAD_COMPLETE");
			tmp2  = FindEvent("LOAD_COMPLETE_REPLY");

		   if( tmp1->Enabled == true && tmp2->Enabled == true )
		   {
		   	tmp1->Enabled = false;
		   	tmp2->Enabled = false;

		   	if (CIM_STATE.CYCLESTOP == true )     //CIM MSG CODE : 1043
		   	{
		   		Data->Stop();
		   		SendMessage(frmAutoRun->Handle,UM_AUTORUN_STOP,NULL,NULL);
		   		break;
			}
//			if( HWCommon->Simulation == true )
//			{
//				AutoStage->SimulGlassSensor(ioOff);
//			}
		   	//EXCHANGE
		   	Data->Seq = 13;

		   	Data->SetDelay(1500);

		   	break;
		   }

		break;

		case 11 :
			if( Data->CheckDelay() == false ) break;

			CIM_STATE.EQPSTATE = eqsIdle;

			//HEEHO : 20201224
			if(HWEngine->IOExist["X-RAY_REMOTE_ON"] == true )
			{
				HWEngine->OnOff["X-RAY_REMOTE_ON"] = ioOff;
				LogEqp->AddLog("[X-RAY IONIZER] IONIZER OFF");
			}
			Data->Seq = 19;
		break;

		case 12 :
			if( MsgForWaiting != "STATE_CHANGE_EVENT_REPLY" )
			{
				MsgForWaiting = "STATE_CHANGE_EVENT_REPLY";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("STATE_CHANGE_EVENT");
			tmp2  = FindEvent("STATE_CHANGE_EVENT_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Seq++;
			}
		break;

		case 13 :
			if( Data->CheckDelay() == false ) break;

			CIM_STATE.EQPSTATE = eqsRun;

			Data->Stop();
		break;

		case 14 :
			//EXCHANGE
//			if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOn");

			FireEvent("UNLOAD_ENABLE","","");

    		Data->Seq++;
		break;

		case 15 :
			if( MsgForWaiting != "UNLOAD_ENABLE_REPLY" )
			{
				MsgForWaiting = "UNLOAD_ENABLE_REPLY";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("UNLOAD_ENABLE");
			tmp2  = FindEvent("UNLOAD_ENABLE_REPLY");

    		if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Seq = 18;
			}
		break;

		case 16 :
			if( MsgForWaiting != "UNLOAD_HAND_UP_COMPLETION" )
			{
				MsgForWaiting = "UNLOAD_HAND_UP_COMPLETION";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("UNLOAD_HAND_UP_COMPLETION");
			tmp2  = FindEvent("UNLOAD_HAND_UP_COMPLETION_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
    		{
				DMCIMComm->FireEvent("STAGE_GLASS_EXIST","X","");

				InitGlassData();

				tmp1->Enabled = false;
				tmp2->Enabled = false;

//				CIM_STATE.EQPSTATE = eqsIdle;

				Data->Seq++;
			}
		break;

		case 17 :
			if( MsgForWaiting != "LOAD_HAND_DOWN_COMPLETION" )
			{
				MsgForWaiting = "LOAD_HAND_DOWN_COMPLETION";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("LOAD_HAND_DOWN_COMPLETION");
			tmp2  = FindEvent("LOAD_HAND_DOWN_COMPLETION_REPLY");

    		if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				if( AutoStage->CheckGlassExist() == true )
				{
					SetGlassData();
					LogEqp->AddLog("UnloadingEnable Load_Hand_Down SetGlassData");

				    tmp1->Enabled = false;
				    tmp2->Enabled = false;

				    CIM_STATE.EQPSTATE = eqsRun;

					Data->Seq++;
                }
			}
		break;

		case 18 :
			if( MsgForWaiting != "UNLOAD_COMPLETE" )
			{
				MsgForWaiting = "UNLOAD_COMPLETE";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("UNLOAD_COMPLETE");
			tmp2  = FindEvent("UNLOAD_COMPLETE_REPLY");

    		if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

//				if(OptionData->GetOptionBool("PIN IONIZER") == true) JobDataList->Start("IonizerOff");
                // 180504 added by james
//				HWEngine->OnOff["LEFT_STAGE_ACESS_POSSIBLE"] = ioOff;

				CIM_STATE.EQPSTATE = eqsRun;

//				Data->Stop();
				Data->Seq++;
			}
		break;

		case 19 :
//			tmp1  = FindEvent("STATE_CHANGE_EVENT");
//			tmp2  = FindEvent("STATE_CHANGE_EVENT_REPLY");
//
//			if( tmp1->Enabled == true && tmp2->Enabled == true )
//			{
//				tmp1->Enabled = false;
//				tmp2->Enabled = false;
//
//				Data->Seq++;
//			}
			Data->Seq++;
		break;

		case 20 :
			HWEngine->OnOff["LIGHT_CURTAIN_MUTING_A"] = ioOff;                          //Shinbh	20230418	:	[add] Light Curtain Muting Seq
			HWEngine->OnOff["LIGHT_CURTAIN_MUTING_B"] = ioOff;
			LogEqp->AddLog("[Light Curtain Muting] OFF");
        	Data->Stop();
		break;

	}
}
//---------------------------------------------------------------------------

void __fastcall TDMCIMComm::OnlineScenario(_JobData* Data)
{
	S_COMEvent* tmp1;
	S_COMEvent* tmp2;

	TiXmlElement *Node = NULL;

	switch( Data->Seq )
	{
		case 0:
			tmp2  = FindEvent("STAGE_GLASS_EXIST_REPLY");
			tmp2->Enabled = false;

			if( AutoStage->CheckGlassExist() == true )
        	{
				FireEvent("STAGE_GLASS_EXIST","O","");
        	}
			else
        	{
        		FireEvent("STAGE_GLASS_EXIST","X","");
			}

			// 180505 added by james
			frmAutoRun->fnCimInfReady();
			//

			Data->Inc();
		break;

		case 1:
			tmp1  = FindEvent("STAGE_GLASS_EXIST");
			tmp2  = FindEvent("STAGE_GLASS_EXIST_REPLY");
			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Inc();
			}
		break;

		case 2:
			for( int i = 0; i < AlarmList->GetAlarmCount(); i++ )
			{
				Node = AlarmList->GetNode("DATASECTION|ALARM");

				for( Node = Node->FirstChildElement();
						 Node;
						 Node = Node->NextSiblingElement() )
				{
					DMCIMComm->FireEvent("ALARM_SET","SET", Node->Attribute("ID"));
				}
			}

			tmp1  = FindEvent("ALARM_SET_REPLY");
			tmp1->Enabled = false;

			// Alarm 존재시 알람 보고.
			Data->Inc();
		break;

		case 3:
			if( AlarmList->AlarmExist() == true )
			{
//				if( tmp1->Enabled == false ) break;
				Data->Error();
				break;
            }
			// Alarm Reply 체크
			Data->Inc();
		break;

		case 4:
			tmp2  = FindEvent("CURRENT_RECIPE_CHANGE_ACK");
			tmp2->Enabled = false;

			FireEvent("CURRENT_RECIPE_CHANGE",this->GlassData["PPID"],this->GlassData["PPID"]);
			Data->Inc();
		break;

		case 5:
			tmp1  = FindEvent("CURRENT_RECIPE_CHANGE");
			tmp2  = FindEvent("CURRENT_RECIPE_CHANGE_ACK");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Inc();
			}
		break;

		case 6:
			// Recipe Report?????
			FireEvent("USER_LOGIN",UserData.Name,"");
			Data->Inc();
		break;

		case 7:
			Data->Inc();
		break;

		case 8:
			tmp2  = FindEvent("AUTO_MODE_CHANGE_EVENT_REPLY");
			tmp2->Enabled = false;

			if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				FireEvent("AUTO_MODE_CHANGE_EVENT","2","");
			}
			else
			{
				FireEvent("AUTO_MODE_CHANGE_EVENT","1","");
			}
			Data->Inc();
		break;

		case 9:
			tmp1  = FindEvent("AUTO_MODE_CHANGE_EVENT");
			tmp2  = FindEvent("AUTO_MODE_CHANGE_EVENT_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Inc();
			}
		break;

		case 10:
			// VCR Enable Mode Report
			//jeonjaehoon 20171221 : OnlineScenario vcr enable mode report add
			tmp2  = FindEvent("VCR_ENABLE_MODE_REPORT_REPLY");
			tmp2->Enabled = false;
			FireEvent("VCR_ENABLE_MODE_REPORT",PosData->GetAttribute("DATASECTION|VCR", "MODE", "Value"),PosData->GetAttribute("DATASECTION|VCR", "READ_FAIL_OPTION", "Value"));

			Data->Inc();
		break;

		case 11:
			//jeonjaehoon 20171221 : OnlineScenario vcr enable mode report add
			tmp1  = FindEvent("VCR_ENABLE_MODE_REPORT");
			tmp2  = FindEvent("VCR_ENABLE_MODE_REPORT_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Inc();
			}
		break;

		case 12:
//			// Machine Mode Chagne Report
//			//jeonjaehoon 20171221 : OnlineScenario Machine Mode report add
//			tmp2  = FindEvent("MACHINE_MODE_CHANGE_REPORT_REPLY");
//			tmp2->Enabled = false;
//			FireEvent("MACHINE_MODE_CHANGE_REPORT",IntToStr(CIM_STATE.e_Machine_Mode),"");

			Data->Inc();
		break;

		case 13:
			//jeonjaehoon 20171221 : OnlineScenario Machine Mode report add
			tmp1  = FindEvent("MACHINE_MODE_CHANGE_REPORT");
			tmp2  = FindEvent("MACHINE_MODE_CHANGE_REPORT_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Inc();
			}
		break;

		// JJangse 2018.06.01 : Online - UserLogin Add (case 14~15)
		case 14:
			tmp2  = FindEvent("USER_LOGIN_REPLY");
			tmp2->Enabled = false;
			FireEvent("USER_LOGIN",UserData.Name,UserData.Level);

			Data->Inc();
		break;

		case 15:
			tmp1  = FindEvent("USER_LOGIN");
			tmp2  = FindEvent("USER_LOGIN_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Inc();
			}
		break;
		//-------------------------------------------------------

		case 16:
			// Communication
			tmp1  = FindEvent("COMMUNICATION_ACK");
			tmp1->Enabled = false;

			tmp2  = FindEvent("RECIPE_LIST_REQ");
			tmp2->Enabled = false;

			DMCIMComm->FireEvent("COMMUNICATION","OK","");
			Data->Inc();
		break;

		case 17:
			tmp1  = FindEvent("COMMUNICATION");
			tmp2  = FindEvent("COMMUNICATION_ACK");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Inc();
			}
		break;

		case 18:
			if( MsgForWaiting != "RECIPE_LIST_REQ" )
			{
				MsgForWaiting = "RECIPE_LIST_REQ";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("ALIVE");
			tmp1->Enabled = false;

			tmp2  = FindEvent("ALIVE_REPLY");
			tmp2->Enabled = false;

			tmp1  = FindEvent("RECIPE_LIST_REQ");
			tmp2  = FindEvent("RECIPE_LIST_REQ_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				Data->Inc();
			}
		break;

		case 19:
			if( MsgForWaiting != "ALIVE" )
			{
				MsgForWaiting = "ALIVE";
				LogCIM->AddLog("Wait Message From CIM : " + MsgForWaiting);
			}

			tmp1  = FindEvent("ALIVE");
			tmp2  = FindEvent("ALIVE_REPLY");

			if( tmp1->Enabled == true && tmp2->Enabled == true )
			{
				tmp1->Enabled = false;
				tmp2->Enabled = false;

				mbOnline = true;
				Data->Stop();
			}
		break;
    }
}
//--------------------------------------------------------------------------


//      /////  //////  //        //  /////
//    ///      //      ////      //  //   //
//   ///       //      //  //    //  //    //
//   //////    /////   //    //  //  //    //
//       ///   //      //      ////  //  ///
//   /////     //////  //        //  /////


void TDMCIMComm::SendLOAD_REQUEST(String Data1, String Data2)
{
	Send("LOAD_REQUEST","","");

	// EQ to Cim :
	// glass insert request
	// Cim change a ReceiveAble Bit On
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendLOAD_ENABLE(String Data1, String Data2)
{
	Send("LOAD_ENABLE","","");

	// EQ to Cim :
	// EQ send a message to cim after finish H/W action
	// when EQ receive glass data from cim.
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendLOAD_HAND_DOWN_COMPLETION_REPLY(String Data1, String Data2)
{
	Send("LOAD_HAND_DOWN_COMPLETION_REPLY","","");

	// EQ apply and save curret received data from cim.
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendLOAD_COMPLETE_REPLY(String Data1, String Data2)
{
	Send("LOAD_COMPLETE_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendUNLOAD_REQUEST(String Data1, String Data2)
{
	Send("UNLOAD_REQUEST","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendUNLOAD_ENABLE(String Data1, String Data2)
{
	Send("UNLOAD_ENABLE","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendUNLOAD_HAND_UP_COMPLETION_REPLY(String Data1, String Data2)
{
	Send("UNLOAD_HAND_UP_COMPLETION_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendUNLOAD_COMPLETE_REPLY(String Data1, String Data2)
{
	Send("UNLOAD_COMPLETE_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendINITIALIZE_REQUEST(String Data1, String Data2)
{
	Send("INITIALIZE_REQUEST","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendCOMMUNICATION(String Data1, String Data2)
{
	// Data1 : O or X
	// Data2 : None
	// Format : COMMUNICATION|O#
	Send("COMMUNICATION", Data1, "");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendALIVE_REPLY(String Data1, String Data2)
{
	Send("ALIVE_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendSTATE_REQUEST_ACK(String Data1, String Data2)
{
	Send("STATE_REQUEST_ACK",Data1,Data2);
}


void TDMCIMComm::SendEQP_PARAMETER_REQ_ACK(String Data1, String Data2)
{
	Send("EQP_PARAMETER_REQ_ACK",Data1,Data2);
}
void TDMCIMComm::SendEQP_STATE_CHANGE_REQ_ACK(String Data1, String Data2)
{
	Send("EQP_STATE_CHANGE_REQ_ACK",Data1,Data2);
}

void TDMCIMComm::RecvEQP_PARAMETER_REPORT_REPLY(String Data1, String Data2)
{

}

void TDMCIMComm::RecvGLASS_DATA_VALUE_FILE_REPORT_REPLY(String Data1, String Data2)
{

}
void TDMCIMComm::RecvGLASS_SCRAP_REPLY(String Data1, String Data2)
{

}

void TDMCIMComm::SendALARM_LIST_REQ_REPLY(String Data1, String Data2)
{
	Send("ALARM_LIST_REQ_REPLY",Data1,Data2);
}
void TDMCIMComm::SendRECIPE_PATH_REQ_REPLY(String Data1, String Data2)
{
	Send("RECIPE_PATH_REQ_REPLY",Data1,Data2);
}
void TDMCIMComm::SendCIM_PARAMETER_REPLY(String Data1, String Data2)
{
	Send("CIM_PARAMETER_REPLY",Data1,Data2);
}
//--------------------------------------------------------------------------
void TDMCIMComm::SendPROCESS_STATE_CHANGE_REPORT(String Data1, String Data2)
{
	if( Data1 == "1" )  { Data1 = "SETUP"; 		Data2 = "0"; }
	if( Data1 == "3" )	{ Data1 = "PAUSE";		Data2 = AlarmList->GetAlarmList(); }
	if( Data1 == "4" )  { Data1 = "IDLE"; 		Data2 = "0"; }
	if( Data1 == "5" )  { Data1 = "EXCUTING"; 	Data2 = "0"; }
	if( Data1 == "6" )  { Data1 = "INIT"; 		Data2 = "0"; }
//	if( Data1 == "3" )  { Data1 = "PAUSE"; 		Data2 = "0"; }

	Send("PROCESS_STATE_CHANGE_REPORT",Data1,Data2);
}
void TDMCIMComm::SendEQP_PARAMETER_REPORT(String Data1, String Data2)
{
	Send("EQP_PARAMETER_REPORT",Data1,Data2);
}

void TDMCIMComm::SendMCC_UPLOAD_REPORT(String Data1, String Data2)
{
	Send("MCC_UPLOAD_REPORT",Data1,Data2);
}

//--------------------------------------------------------------------------
void TDMCIMComm::SendSTATE_CHANGE_EVENT(String Data1, String Data2)
{
	if( Data1 == "1" )  { Data1 = "NORMAL"; Data2 = "0"; }
	if( Data1 == "2" )	{ Data1 = "FAULT";	Data2 = AlarmList->GetAlarmList(); }
//	if( Data1 == "3" )  { Data1 = "PM"; 	Data2 = "0"; }

	Send("STATE_CHANGE_EVENT",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendSTAGE_GLASS_EXIST(String Data1, String Data2)
{
	// Data1 : O or X
	// Data2 : None
	// Format : STAGE_GLASS_EXIST|O#

	Send("STAGE_GLASS_EXIST",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendUSER_LOGIN(String Data1, String Data2)
{
	// Data1 : OperID
	// Data2 : None
	// Format : USER_LOGIN|ADMIN#

	Send("USER_LOGIN",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendGLASS_DATA_SEND_ACK(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None

	Send("GLASS_DATA_SEND_ACK","","");

	for( int i = 0; i < TempGlassData.Length; i++ )
	{
		if( TempGlassData[i].ItemName == "PPID" &&
			TempGlassData[i].Value != this->GlassData["PPID"])
		{
			FireEvent("CURRENT_RECIPE_CHANGE",TempGlassData[i].Value,TempGlassData[i].Value);
			break;
		}
	}
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendLOST_GLASS_DATA_REQUEST(String Data1, String Data2)
{
	// Data1 : P or I ( P: CST SEQ No or SLT SEQ No , I: GLASS ID )
	// Data2 : Cassette Sequence No, Slot Sequence No or GLASS ID
	// Format : LOST_GLASS_DATA_REQUEST|P|2002,20#

	Send("LOST_GLASS_DATA_REQUEST",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendGLASS_SCRAP(String Data1, String Data2)
{
	// Data1 : GLASS ID
	// Data2 : ScrapCode
	// Format : GLASS_SCRAP|GLSID001|9100#

	Send("GLASS_SCRAP",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendALARM_SET(String Data1, String Data2)
{
	// Data1 : 0 or 1 ( 0:Reset, 1:Set )
	// Data2 : ALLV,ALCD,ALID,ALTX
	// Format : ALARM_SET|1|allv,alcd,alid,altx#

	Send("ALARM_SET",Data1,Data2);
}
void TDMCIMComm::SendPROCESS_STATE_CHANGE_ACK(String Data1, String Data2)
{
	Send("PROCESS_STATE_CHANGE_ACK",Data1,Data2);
}

//--------------------------------------------------------------------------

void TDMCIMComm::SendRECIPE_LIST_REQ_REPLY(String Data1, String Data2)
{
// JJangse 2018.06.03 : Recipe List Request Modify    (OLD)
/*
	// Data1 : Recipe Count
	// Data2 : Recipe List(Ex: 1100100...)
	// Format : RECIPE_LIST_REQ_REPLY|16|110001001111010100000000000000000...#

	// Call File list in Folder
	String path = "";
	path = ExtractFilePath(Application->ExeName) + "PPID\\*.xml" ;
	String sPath2 = ExtractFilePath(Application->ExeName) + "PPID\\";

	TSearchRec sr;
	int iAttributes = 0;
	iAttributes |= faReadOnly  * true;
	iAttributes |= faHidden    * true;
	iAttributes |= faSysFile   * true;
	iAttributes |= faVolumeID  * true;
	iAttributes |= faDirectory * true;
	iAttributes |= faArchive   * true;
	iAttributes |= faAnyFile   * true;

	char cRecipe[1000] = {0,};

	if( FindFirst(path, iAttributes, sr) == 0 )
	{
		// Recipe ID = 0~999
		do
		{
			int iExtLength     = ExtractFileExt(sr.Name).Length();
			String sRecipe     = sr.Name.SubString(1,sr.Name.Length()- iExtLength);
			String sRecipe_idx = sRecipe.SubString(0,sRecipe.Pos(",")-1);

			if( sRecipe_idx.Length() >= 1  &&        // 확장자 제외 1~3 글자
				sRecipe_idx.Length() <= 3  &&        // 확장자 제외 1~3 글자
				sRecipe_idx.ToIntDef(-1) != -1 )     // 이름에 숫자가 아닌 값 제외.
			{
				cRecipe[sRecipe_idx.ToInt()] = 1;
			}
		}
		while( FindNext(sr) == 0 );

		FindClose(sr);
	}

	String sRecipeList = "";
	int    iRecipeCount = 0;

	for( int i = 0; i < 1000; i++ )
	{
		if( cRecipe[i] == 1 ) iRecipeCount++;
		sRecipeList += IntToStr(cRecipe[i]);
	}
	Send("RECIPE_LIST_REQ_REPLY",iRecipeCount,sRecipeList);
*/

// JJangse 2018.06.03 : Recipe List Request Modify      (NEW)
	// Data1 : Recipe Count
	// Data2 : RecipeName_Version,,,,,,
	// Format : RECIPE_LIST_REQ_REPLY|16|1_20,2_5,5_2,...#

	// Call File list in Folder
	String path = "";
	path = ExtractFilePath(Application->ExeName) + "PPID\\*.xml" ;
	String sPath2 = ExtractFilePath(Application->ExeName) + "PPID\\";

	TSearchRec sr;
	int iAttributes = 0;
	iAttributes |= faReadOnly  * true;
	iAttributes |= faHidden    * true;
	iAttributes |= faSysFile   * true;
	iAttributes |= faVolumeID  * true;
	iAttributes |= faDirectory * true;
	iAttributes |= faArchive   * true;
	iAttributes |= faAnyFile   * true;

	char cRecipe[10000] = {0,};

	int iRecipeCnt = 0;
	String sRcpName[10000];
	String sRcpText[10000];
	String sRcpVersion[10000];

	if( FindFirst(path, iAttributes, sr) == 0 )
	{
		// Recipe ID = 0~999
		do
		{
			int iExtLength     = ExtractFileExt(sr.Name).Length();
			String sRecipe     = sr.Name.SubString(1,sr.Name.Length()- iExtLength);
			String sRecipe_idx = sRecipe.SubString(0,sRecipe.Pos(",")-1);

			int iComma = sRecipe.Pos(",");

			if( sRecipe_idx.Length() >= 1  &&        // 확장자 제외 1~3 글자
				sRecipe_idx.Length() <= 3  &&        // 확장자 제외 1~3 글자
				sRecipe_idx.ToIntDef(-1) != -1 )     // 이름에 숫자가 아닌 값 제외.
			{
				cRecipe[sRecipe_idx.ToInt()] = 1;
				sRcpName[iRecipeCnt] 		= sRecipe_idx;
				sRcpText[iRecipeCnt] 		= sRecipe.SubString(iComma+1,sRecipe.Length());
				sRcpVersion[iRecipeCnt] 	= RCPVersionFind(sRecipe);
				iRecipeCnt++;
			}
		}
		while( FindNext(sr) == 0 );

		FindClose(sr);
	}

	String sRecipeList = "";
	int    iRecipeCount = 0;

	for( int i = 0; i < iRecipeCnt; i++ )
	{
		if( i != iRecipeCnt-1 )
		{
//			sRecipeList += sRcpName[i] + "_" + sRcpText[i] + "_" + sRcpVersion[i] + ",";
			sRecipeList += sRcpName[i] + "_" + sRcpVersion[i] + ",";
		}
		else
		{
//			sRecipeList += sRcpName[i] + "_" + sRcpText[i] + "_" + sRcpVersion[i];
			sRecipeList += sRcpName[i] + "_" + sRcpVersion[i];
        }
	}
	Send("RECIPE_LIST_REQ_REPLY",iRecipeCount,sRecipeList);
}
//--------------------------------------------------------------------------
// JJangse 2018.06.03 : Recipe List Request Modify
String TDMCIMComm::RCPVersionFind(String ppid)
{
	String sVersion = "1";

	if( PPIDSubSetup1->Open("PPID\\" + ppid + ".xml") == false )
	{
		return sVersion;
	}

	sVersion = PPIDSubSetup1->GetVersion(ppid);

	return sVersion;
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendCURRENT_RECIPE_CHANGE(String Data1, String Data2)
{
	// Data1 : PPID
	// Data2 : RECIPE_ID
	// Format : CURRENT_RECIPE_CHANGE#

	RunData->RunData["RUN"]["CURRENT_RECIPE_ID"] = Data1;

	Send("CURRENT_RECIPE_CHANGE",RunData->RunData["RUN"]["CURRENT_RECIPE_ID"],RunData->RunData["RUN"]["CURRENT_RECIPE_ID"]);
	RunData->Save();
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendRECIPE_REPORT(String Data1, String Data2)
{
	// Data1 : C or M or D
	// Data2 : PPID,RECIPE_ID,RECIPE_VersionNo(YYMMDDHHNNSS)
	// Format : RECIPE_REPORT#

	Send("RECIPE_REPORT",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendBUZZER_REPLY(String Data1, String Data2)
{
	// Data1 : 0 or 1 or 2 or 3	( 0:Buzzer OFF, 1,2,3:Each Buzzer ON )
	// Data2 : None
	// Format : BUZZER|0#

	Send("BUZZER_REPLY","","");
}

void TDMCIMComm::SendABNORMAL_INTERFACE_REPLY(String Data1, String Data2)
{
	// Data1 : 0 or 1 or 2 or 3	( 0:Buzzer OFF, 1,2,3:Each Buzzer ON )
	// Data2 : None
	// Format : BUZZER|0#


	Send("CIM_ABNORMAL_REPLY","","");
}



//--------------------------------------------------------------------------

void TDMCIMComm::SendGLASS_DATA_VALUE_FILE_REPORT(String Data1, String Data2)
{
	// Data1 : Path
	// Data2 : None
	// Format : GLASS_DATA_VALUE_FILE_REPORT|C:\Temp#

	Send("GLASS_DATA_VALUE_FILE_REPORT",Data1,Data2);
}
//--------------------------------------------------------------------------
//jeonjaehoon 20200406 : CIM TACTTIME_DV_DATA_VALUE_FILE_REPORT add
void TDMCIMComm::SendTACTTIME_DV_DATA_VALUE_FILE_REPORT(String Data1, String Data2)
{
	// Data1 : Path
	// Data2 : None
	// Format : TACTTIME_DV_DATA_VALUE_FILE_REPORT|C:\Temp#

	Send("TACTTIME_DV_DATA_VALUE_FILE_REPORT",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendAUTO_MODE_CHANGE_EVENT(String Data1, String Data2)
{
	// Data1 : 1 or 2  ( 1:Manual Mode , 2:Auto Mode )
	// Data2 : None
	// Format : AUTO_MODE_CHANGE_EVENT|1#

	Send("AUTO_MODE_CHANGE_EVENT",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendTRACKING_DATA(String Data1, String Data2)
{
	// Data1 : 0 or 1 or 2 or 3 ( 0:No glass, 1:Processed In EQ, 2:Abnormal Processed In EQ, 3:Skip )
	// Data2 : None
	// Format : TRACKING_DATA|3#

	Send("TRACKING_DATA",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendPROCESS_STATUS_SEND(String Data1, String Data2)
{
	// Data1 : 1 or 2 or 3 ( 1:Process Start, 2:Process End, 3:Abort )
	// Data2 : None
	// Format : PROCESS_STATUS_SEND|1#

	Send("PROCESS_STATUS_SEND",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendCIM_MESSAGE_ON_REPLY(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None
	// Format : CIM_MESSAGE_ON_REPLY#

	Send("CIM_MESSAGE_ON_REPLY",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendRECOVERY_GLASS_DATA_SEND_ACK(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None
	// Format :RECOVERY_GLASS_DATA_SEND_ACK#

	Send("RECOVERY_GLASS_DATA_SEND_ACK",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendSVID_SEND(String Data1, String Data2)
{
	// Data1 : Count
	// Data2 : data1,data2,data3
	// Format : SVID_SEND#

	Send("SVID_SEND",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendCIM_MODE_REPLY(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None
	// Format : CIM_MODE_REPLY#

	Send("CIM_MODE_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendCVID_SEND(String Data1, String Data2)
{
	// Data1 : Count
	// Data2 : data1,data2,data3
	// Format : CVID_SEND#

	Send("CVID_SEND",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendCVID_REPORT_TIME_CHANGE_ACK(String Data1, String Data2)
{
	// Data1 : O or X
	// Data2 : None
	// Format : CVID_REPORT_TIME_CHANGE|O#

	Send("CVID_REPORT_TIME_CHANGE_ACK",Data1,"");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendRECIPE_PARAMETER_CHANGE_REPORT(String Data1, String Data2)
{
	// Data1 : Recipe_ID
	// Data2 : count,Param1,Param2,...,Param(n-1),Param(n)
	// Format : RECIPE_PARAMETER_CHANGE_REPORT|67|5,11,22,33,44,55#

	String path = ExtractFilePath(Application->ExeName) + "Ini\\" + "RecipeParameter.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	int iCount = iniF->ReadInteger("Recipe_Parameter","Count",0);
	String sSection = "";
	String sParameter = "";

	if( iCount == 0 ) return;

	std::auto_ptr <_XMLPPID4Head2 > PPID(new _XMLPPID4Head2);
	String sPath = "\\PPID\\";
	PPID->Open(sPath + FindPPID(Data1) + ".xml");

	Data2 = IntToStr(iCount) + ",";
	for( int i = 1; i <= iCount; i++ )
	{
		sSection   = iniF->ReadString("Data"+IntToStr(i), "Section"  , "");
		sParameter = iniF->ReadString("Data"+IntToStr(i), "Parameter", "");
		Data2      = Data2 + PPID->GetAttribute(sSection, sParameter, "Value") + ",";
	}

	Data2 = Data2.SubString(1, Data2.Length()-1);
	Send("RECIPE_PARAMETER_CHANGE_REPORT",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendMACHINE_MODE_CHANGE_REPORT(String Data1, String Data2)
{
	// Data1 : MachineMode
	// Data2 : None
	// Format : MACHINE_MOVE_CHANGE_REPORT|1#

	// MachineMode
	// 1: Normal Mode
	// 2: Force Clean Out Mode(Recovery Mode)
	// 3: Skip Mode : Processing Skip
	// 4: Cold Run Mode : Each machine just Transfer Glass without processing
	// 5: TR Mode : Before the process Inspection without glass

	Send("MACHINE_MODE_CHANGE_REPORT",Data1,"");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendVCR_ENABLE_MODE_REPORT(String Data1, String Data2)
{
	// Data1 : VCR MODE(1/2) - ( 1:Enable , 2:Disable )
	// Data2 : Read Fail Option (1/2) - ( 1:Key-In mode , 2:Skip mode )
	// Format : VCR_ENABLE_MODE_REPORT|1|1#

	Send("VCR_ENABLE_MODE_REPORT",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendVCR_MODE_CHANGE_REQUEST_REPLY(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None
	// Format : VCR_MODE_CHANGE_REQUEST_REPLY#

	Send("VCR_MODE_CHANGE_REQUEST_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendVCR_EVENT_REPORT(String Data1, String Data2)
{
	// Data1 : VCR reading GLASS ID ( or Key in ID )
	// Data2 : GLASS ID,CST SEQ No,SLT SEQ No,Reject Flag(Glass Changer),VCR Result
	// Format : CVR_EVENT_REPORT|GLSID05|GLSID01,1001,15,0,1#
	// <Reject Flag Glass Changer> 0: GlassID and Reading Glass Same , 1:GlassID and Reading Glass Mismatch
	// <VCR Result> 1:VCR Reading OK , 2:VCR Reading Fail

	Send("VCR_EVENT_REPORT",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendJOB_DATA_CHANGE_REPORT(String Data1, String Data2)
{
	// Data1 : O
	// Data2 : GLASSCODE_LOTNO,GLASSCODE_SLOTNO,GLASS_ID,RECIPE_ID
	// Format : JOB_DATA_CHANGE_REPORT#

	if( Data1 == "O" )
	{
		std::auto_ptr <TStringList> stList(new TStringList);
		stList->Clear();
		stList->StrictDelimiter = true;
		stList->CommaText = Data2;

		for( int i = 0; i < TempGlassData.Length; i++ )
		{
			TempGlassData[i].Value = stList->Strings[i];
		}
	}

	SetGlassData();
	LogEqp->AddLog("SendJob_Data_Change SetGlassData");

	Send("JOB_DATA_CHANGE_REPORT",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendRECIPE_PARAMETER_REQUEST_REPLY(String Data1, String Data2)
{
	// Data1 : RECIPE_ID
	// Data2 : count,Param1,Param2,....,Param(n-1),Param(n)
	// Format : RECIPE_PARAMETER_REQUEST_REPLY|2|6,11,22,33,44,55,66#

	String path = ExtractFilePath(Application->ExeName) + "Ini\\" + "RecipeParameter.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	int iCount = iniF->ReadInteger("Recipe_Parameter","Count",0);
	String sSection = "";
	String sParameter = "";

	if( iCount == 0 ) return;

	std::auto_ptr <_XMLPPID4Head2 > PPID(new _XMLPPID4Head2);
	String sPath = "\\PPID\\";

	PPID->Open(sPath + FindPPID(Data1) + ".xml");

	Data2 = IntToStr(iCount) + ",";
	for( int i = 1; i <= iCount; i++ )
	{
		sSection   = iniF->ReadString("Data"+IntToStr(i), "Section"  , "");
		sParameter = iniF->ReadString("Data"+IntToStr(i), "Parameter", "");		
		Data2      = Data2 + PPID->GetAttribute(sSection, sParameter, "Value") + ",";
	}

	Data2 = Data2.SubString(1, Data2.Length()-1);
	Send("RECIPE_PARAMETER_REQUEST_REPLY",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendMACHINE_MODE_CHANGE_REQUEST_REPLY(String Data1, String Data2)
{
	// Data1 : O or X
	// Data2 : None
	// Format : MACHINE_MODE_CHANGE_REQUEST_REPLY|O#

	Send("MACHINE_MODE_CHANGE_REQUEST_REPLY",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendJOB_DATA_CHANGE_REQUEST(String Data1, String Data2)
{
	// Data1 : O
	// Data2 : Glass_Lot_No,Glass_Slot_No,GlassId,RecipeId
	// Format : JOB_DATA_CHANGE_REQUEST|O|....#

	Send("JOB_DATA_CHANGE_REQUEST",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendJOB_JUDGE_RESULT_REPORT(String Data1, String Data2)
{
	// Data1 : PPCINFO
	// Data2 :  RECIPE_ID,USERID,RecipeVersion,Parameter count,Param1,Param2,..,Param(n-1),Param(n)
	// Format : JOB_JUDGE_RESULT_REPORT|1|99,UserID,2,5,12,34,56,78,90#
	// <PPCINFO>
	// 1:Created (a new PPID is Created and registerd)
	// 2:Modified (some parameters of a PPID are modified)
	// 3:Deleted (any PPID is deleted)
	// 4:Changed (EQ sets up any PPID which diferenct from current PPID)

	Send("JOB_JUDGE_RESULT_REPORT",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendRECIPE_VERSION_REQUEST(String Data1, String Data2)
{
	 // Data1 : RECIPE_ID
	 // Data2 : None
	 // Format : RECIPE_VERSION_REQUEST|1#

	 Send("RECIPE_VERSION_REQUEST",Data1,"");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendALARM_SET_REQUEST_REPLY(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None
	// Format : ALARM_SET_REQUEST_REPLY#

	Send("ALARM_SET_REQUEST_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendSHUTTER_STATUS(String Data1, String Data2)
{
	// Data1 : 0-Close, 1-Open
	// Data2 : None
	// Format : SHUTTER_STATUS|0#

	Send("SHUTTER_STATUS",Data1,"");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendPIN_STATUS(String Data1, String Data2)
{
	// Data1 : 0-Down, 1-Up
	// Data2 : None
	// Format : PIN_STATUS|0#

	Send("PIN_STATUS",Data1,"");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendARM_STATUS(String Data1, String Data2)
{
	// Data1 : 0-Not Detect, 1-Detected
	// Data2 : None
	// Format : ARM_STATUS|0#

	Send("ARM_STATUS",Data1,"");
}
//--------------------------------------------------------------------------

// GVO 6G Not Used these function below

void TDMCIMComm::SendRECIPE_CHANGE_REPORT(String Data1, String Data2)
{
	Send("RECIPE_CHANGE_REPORT",Data1,Data2);

//	// Send("RECIPE_CHANGE_REPORT","CCODE","RECIPE_ID,USER_ID,count,PARAM1,PARAM2,,,,PARAMn-1");
//	// CCODE= 1:Created, 2:Modified, 3:Delete, 4:Changed(not use), 5:PARAM=WHTM G6 BC TEG EIP Tag Map_V1.0.2 RECIPE ITEM Tap read
//	// need parameter data
//
//	String sPPID = Data2.SubString(0, Data2.Pos(',') -1);
//
//	String path = ExtractFilePath(Application->ExeName) + "Ini\\" + "RecipeParameter.ini";
//	std::auto_ptr <TIniFile > iniF(new TIniFile(path));
//
//	int iCount = iniF->ReadInteger("Recipe_Parameter","Count",0);
//	String sSection = "";
//	String sParameter = "";
//
//	if( iCount == 0 ) return;
//
//	std::auto_ptr <_XMLPPID4Head2 > PPID(new _XMLPPID4Head2);
//	String sPath = "\\PPID\\";
//
//	PPID->Open(sPath + FindPPID(sPPID) + ".xml");
//
//	Data2 += "," + IntToStr(iCount) + ",";
//	for( int i = 1; i <= iCount; i++ )
//	{
//		sSection   = iniF->ReadString("Data"+IntToStr(i), "Section"  , "");
//		sParameter = iniF->ReadString("Data"+IntToStr(i), "Parameter", "");
//		Data2      = Data2 + PPID->GetAttribute(sSection, sParameter, "Value") + ",";
//	}
//
//	Data2 = Data2.SubString(1, Data2.Length()-1);
//
//	Send("RECIPE_CHANGE_REPORT",Data1,Data2);
}
//--------------------------------------------------------------------------
//jeonjaehoon 20200403 : CIM RECIPE_STATE_CHANGE Add
void TDMCIMComm::SendRECIPE_STATE_CHANGE_ACK(String Data1, String Data2)
{
	Send("RECIPE_STATE_CHANGE_ACK","O","");
}

//--------------------------------------------------------------------------

void TDMCIMComm::SendINTERFACE_CANCEL(String Data1, String Data2)
{
	Send("INTERFACE_CANCEL","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendRESTART_INTERFACE_REPLY(String Data1, String Data2)
{
	Send("RESTART_INTERFACE_REPLY",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendIMAGE_UPLOAD(String Data1, String Data2)
{
	Send("IMAGE_UPLOAD",Data1,Data2);
}
//--------------------------------------------------------------------------

//jeonjaehoon 20171212 : CIM Interlock add
void TDMCIMComm::SendINTERLOCK_SIGNAL(String Data1, String Data2)
{
	Send("INTERLOCK_SIGNAL",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::SendROBOT_JOB_READY(String Data1, String Data2)
{
	Send("ROBOT_JOB_READY",Data1,Data2);
}
//--------------------------------------------------------------------------

// GVO 6G Not Used these functions until here

//   ////    /////   ///  /////  //  //    //  /////
//   //  //  //    //     //          //  //   //
//   ////    ////  //     ////   //    ////    ////
//   //  //  /////   ///  /////  //     //     /////

void TDMCIMComm::RecvLOAD_REQUEST_REPLY(String Data1, String Data2)
{
	// EQ to CIM
	// Data1 : None
	// Data2 : None
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvLOAD_ENABLE_REPLY(String Data1, String Data2)
{
	// EQ to CIM
	// Data1 : None
	// Data2 : None
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvLOAD_HAND_DOWN_COMPLETION(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None

	FireEvent("LOAD_HAND_DOWN_COMPLETION_REPLY","","");

	if( HWCommon->CIMGlassSimulation == true )
	{
		HWEngine->OnOff["GLASS_EXIST_CHECK_1"] = ioOn;
		HWEngine->OnOff["GLASS_EXIST_CHECK_2"] = ioOn;
		HWEngine->OnOff["GLASS_EXIST_CHECK_3"] = ioOn;
		HWEngine->OnOff["GLASS_EXIST_CHECK_4"] = ioOn;
		HWEngine->OnOff["GLASS_EXIST_CHECK_5"] = ioOn;
		HWEngine->OnOff["GLASS_EXIST_CHECK_6"] = ioOn;
	}

	if( AutoStage->CheckGlassExist() == true )
	{
		FireEvent("STAGE_GLASS_EXIST","O","");
	}
	else
	{
		FireEvent("STAGE_GLASS_EXIST","X","");
	}
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvLOAD_COMPLETE(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None
	FireEvent("LOAD_COMPLETE_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvUNLOAD_REQUEST_REPLY(String Data1, String Data2)
{
	// EQ to CIM
	// Data1 : None
	// Data2 : None
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvUNLOAD_ENABLE_REPLY(String Data1, String Data2)
{
	// EQ to CIM
	// Data1 : None
	// Data2 : None
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvUNLOAD_HAND_UP_COMPLETION(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None

	FireEvent("UNLOAD_HAND_UP_COMPLETION_REPLY","","");

	if( HWCommon->CIMGlassSimulation == true )
	{
	    HWEngine->OnOff["GLASS_EXIST_CHECK_1"] = ioOff;
		HWEngine->OnOff["GLASS_EXIST_CHECK_2"] = ioOff;
		HWEngine->OnOff["GLASS_EXIST_CHECK_3"] = ioOff;
		HWEngine->OnOff["GLASS_EXIST_CHECK_4"] = ioOff;
		HWEngine->OnOff["GLASS_EXIST_CHECK_5"] = ioOff;
		HWEngine->OnOff["GLASS_EXIST_CHECK_6"] = ioOff;
	}

	if( AutoStage->CheckGlassExist() == true )
	{
		FireEvent("STAGE_GLASS_EXIST","O","");
	}
	else
	{
		FireEvent("STAGE_GLASS_EXIST","X","");
	}
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvUNLOAD_COMPLETE(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None

	FireEvent("UNLOAD_COMPLETE_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvABNORMAL_INTERFACE(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None

//	SendMessage(frmAutoRun->Handle,UM_AUTORUN_STOP,NULL,NULL);

	AlarmList->Alarm("9000");
	FireEvent("CIM_ABNORMAL_REPLY","","");

}
//---------------------------------------------------------------------------

void TDMCIMComm::RecvCOMMUNICATION_ACK(String Data1, String Data2)
{
	// Data1 : O or X ( Return Value from EQ )
	// Data2 : None
	// Format : COMMUNICATION_ACK|O#

//	// Kevin CIM temp
//	if( Data1 == "O" )
//	{
////		mbConnected = true;
//	}
//	else if( Data1 == "X" )
//	{
////		mbConnected = false;
//	}
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvALIVE(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None

	FireEvent("ALIVE_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvSTATE_REQUEST(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None

	switch( CIM_STATE.EQPSTATE )
	{
		case 1 : Data1 = "SETUP"; 	  break; //PM
		case 2 : Data1 = "EXCUTING";  break; //BM
		case 3 : Data1 = "PAUSE"; 	  break; //PAUSE
		case 4 : Data1 = "IDLE"; 	  break; //IDLE
		case 5 : Data1 = "EXCUTING";  break; //RUN
		case 6 : Data1 = "INIT";	  break;
	}
	switch( CIM_STATE.e_Machine_Mode )
	{
		case 1 : Data2 = "NORMAL"; 	  break; //Normal
		case 2 : Data2 = "FAULT"; 	  break;  //Fault
		case 3 : Data2 = "PM"; 		  break;     //PM
	}

	FireEvent("STATE_REQUEST_ACK",Data1,Data2);

//	JobDataList->Start("OnlineScenario");
}
void TDMCIMComm::RecvEQP_PARAMETER_REQ(String Data1, String Data2)
{
	Data1 = AutoEvent->EQ_PARAM;
	FireEvent("EQP_PARAMETER_REQ_ACK",Data1,Data2);
}
void TDMCIMComm::RecvEQP_STATE_CHANGE_REQ(String Data1, String Data2)
{
//	if( Data1 == "NORMAL")
//	if( Data1 == "PM")
	FireEvent("EQP_STATE_CHANGE_REQ_ACK",Data1,"NG");
}
void TDMCIMComm::RecvPROCESS_STATE_CHANGE(String Data1, String Data2)           //CIM MSG CODE : 1043
{
	// JHCho 2024/04/03 ToDo List
	// STATE change (PM,NORMAL) 기능 추가 되어야 함

	if( Data2 == "PAUSE" )             // Autorun 중지
	{
		//Stop
		SendMessage(frmAutoRun->Handle,UM_AUTORUN_STOP,NULL,NULL);

		FireEvent("PROCESS_STATE_CHANGE_ACK",Data1,"OK");
	}
	if( Data2 == "CYCLESTOP" )         // 다음 글라스 부터 Autorun 중지
	{
		CIM_STATE.CYCLESTOP = true;
		FireEvent("PROCESS_STATE_CHANGE_ACK",Data1,"OK");
	}

	//EXCUTING ,READY, INIT, ETC ... hcy temp
	else if( Data2 != "PAUSE" )        // Autorun 재개
	{
		CIM_STATE.CYCLESTOP = false;
		SendMessage(frmAutoRun->Handle,UM_AUTORUN_START,NULL,NULL);
		FireEvent("PROCESS_STATE_CHANGE_ACK",Data1,"OK");
	}
}
void TDMCIMComm::RecvALARM_LIST_REQ(String Data1, String Data2)
{
	FireEvent("ALARM_LIST_REQ_REPLY",IntToStr(AlarmList->GetAlarmCount()), AlarmList->GetAlarmList() );
}
void TDMCIMComm::RecvRECIPE_PATH_REQ(String Data1, String Data2)
{
	Data1 = ExtractFilePath(Application->ExeName) + "PPID\\";
	FireEvent("RECIPE_PATH_REQ_REPLY",Data1,Data2);
}
void TDMCIMComm::RecvCIM_PARAMETER(String Data1, String Data2)
{
	FireEvent("CIM_PARAMETER_REPLY",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvSTATE_CHANGE_EVENT_REPLY(String Data1, String Data2)
{
	// EQ to CIM
	// Data1 : None
	// Data2 : None
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvSTAGE_GLASS_EXIST_REPLY(String Data1, String Data2)
{
	// EQ to CIM
	// Data1 : None
	// Data2 : None
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvUSER_LOGIN_REPLY(String Data1, String Data2)
{
	// EQ to CIM
	// Data1 : None
	// Data2 : None
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvGLASS_DATA_SEND(String Data1, String Data2)
{
	// Data1 : O or X
	// Data2 : Glass Data
	// Format : GLASS_DATA_SEND|O|PROD1,OPERID,LOTTEST00001,1,GLASSID,25,20,2520,F,3,1,1,100,,,#
	// Format : GLASS_DATA_SEND|X|,,,,,,,,,,,,,,,,,,,,#
	// Product ID, Operation ID, LOT ID, PPID, Glass ID, Cassette Sequence No, Slot Sequence No,
	// Glass Code, Slot Position, Cutting Sequence No, Glass Judge Code, Glass Grade Code,
	// Processing Flag, Glass Size Code, Glass Thinkness Code, Glass Type, LOT Code, Processing COunt,
	// Inspection Flag, Skip Flag, Inline FO Data
//    TStringList * stList = NULL;
  	std::auto_ptr <TStringList> stList(new TStringList);
	try
	{
		if( Data1 == "O" )
		{
			std::auto_ptr <TStringList> stList(new TStringList);
//			stList = new TStringList();
			stList->Clear();
			stList->StrictDelimiter = true;
			stList->CommaText = Data2;

			for( int i = 0; i < TempGlassData.Length; i++ )
			{
				TempGlassData[i].Value = stList->Strings[i];
			}
            //sbh tmp
			SetGlassData();
			LogEqp->AddLog("RecvGLASS_DATA_SEND SetGlassData");

//			if( NULL != stList )
//			{
//				stList->Clear();
//				delete stList;
//				stList = NULL;
//			}
		}
		else
		{
			for( int i = 0; i < TempGlassData.Length; i++ )
			{
				TempGlassData[i].Value = "";
            }
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("[TDMCIMComm][Exception] RecvGLASS_DATA_SEND : " + e.Message);
	}

	FireEvent("GLASS_DATA_SEND_ACK","O","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvLOST_GLASS_DATA_REQUEST_ACK(String Data1, String Data2)
{
	try
	{
		// Kevin CIM temp
		// IF Nak 시 ( Data1 == "X" ) 인 경우 처리????
		if( Data1 == "O" )
		{
			std::auto_ptr <TStringList> stList(new TStringList);
			stList->Clear();
			stList->StrictDelimiter = true;

			stList->CommaText = Data2;

			for( int i = 0; i < TempGlassData.Length; i++ )
	    	{
				TempGlassData[i].Value = stList->Strings[i];
			}

			SetGlassData();
			LogEqp->AddLog("RecvLOST_GLASS_DATA_REQUEST_ACK SetGlassData");
		}
	}
	catch(Exception &e)
	{
		LogCIM->AddLog("[Exception] RecvLOST_GLASS_DATA_REQUEST_ACK : " + e.Message);
	}
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvGLASS_SCRAP_ACK(String Data1, String Data2)
{
	if( Data1 == "O" )
	{
		InitGlassData();

    	if( HWCommon->CIMGlassSimulation == true )
    	{
    		HWEngine->OnOff["GLASS_EXIST_CHECK_1"] = ioOff;
    		HWEngine->OnOff["GLASS_EXIST_CHECK_2"] = ioOff;
    		HWEngine->OnOff["GLASS_EXIST_CHECK_3"] = ioOff;
    		HWEngine->OnOff["GLASS_EXIST_CHECK_4"] = ioOff;
    		HWEngine->OnOff["GLASS_EXIST_CHECK_5"] = ioOff;
    		HWEngine->OnOff["GLASS_EXIST_CHECK_6"] = ioOff;
    	}
    }
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvALARM_SET_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvRECIPE_LIST_REQ(String Data1, String Data2)
{
	FireEvent("RECIPE_LIST_REQ_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvCURRENT_RECIPE_CHANGE_ACK(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvRECIPE_REPORT_ACK(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------
//jeonjaehoon 20200403 : CIM RECIPE_STATE_CHANGE Add
void TDMCIMComm::RecvRECIPE_STATE_CHANGE(String Data1, String Data2)
{
	String sPPID = Data1.SubString(0, Data2.Pos(',') -1);
	std::auto_ptr <_XMLPPID4Head2 > PPID(new _XMLPPID4Head2);
	String sPath = "\\PPID\\";

	PPID->Open(sPath + FindPPID(sPPID) + ".xml");

	if( Data2 == "0" ) // Disable
	{
		PPID->SetAttribute("DATASECTION|GENERAL|FUNCTION" , "RecipeUseEnable", "Value",  "False" );
	}
	else	//Enable
	{
		PPID->SetAttribute("DATASECTION|GENERAL|FUNCTION" , "RecipeUseEnable", "Value",  "True" );
	}

	FireEvent("RECIPE_STATE_CHANGE_ACK","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvBUZZER(String Data1, String Data2)
{
	// Data1 = 0, 1 ,2, 3
	int iData = StrToIntDef(Data1,0);

	switch( iData )
	{
		case 0 :
			HWEngine->OnOff["BUZZER_1"] = ioOff;
			HWEngine->OnOff["BUZZER_2"] = ioOff;
			HWEngine->OnOff["BUZZER_3"] = ioOff;
			break;

		case 1 :
			HWEngine->OnOff["BUZZER_1"] = ioOn;
			HWEngine->OnOff["BUZZER_2"] = ioOff;
			HWEngine->OnOff["BUZZER_3"] = ioOff;
			break;

		case 2 :
			HWEngine->OnOff["BUZZER_1"] = ioOff;
			HWEngine->OnOff["BUZZER_2"] = ioOn;
			HWEngine->OnOff["BUZZER_3"] = ioOff;
			break;

		case 3 :
			HWEngine->OnOff["BUZZER_1"] = ioOff;
			HWEngine->OnOff["BUZZER_2"] = ioOff;
			HWEngine->OnOff["BUZZER_3"] = ioOn;
			break;
	}

	FireEvent("BUZZER_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvGLASS_DATA_VALUE_FILE_REPORT_ACK(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------
//jeonjaehoon 20200406 : CIM TACTTIME_DV_DATA_VALUE_FILE_REPORT add
void TDMCIMComm::RecvTACTTIME_DV_DATA_VALUE_FILE_REPORT_ACK(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvAUTO_MODE_CHANGE_EVENT_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvTRACKING_DATA_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvPROCESS_STATUS_SEND_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvCIM_MESSAGE_ON(String Data1, String Data2)
{
//	// CSOT T3 Array와 TEG 에서 변경없이 쓰기위해 중간 Interface 맞추기위해 사용
//	if( Data1 == "O" )
//	{
//		JobDataList->Start("BuzzerTowerCIMMessage");
//	}
//	else
//	{
//		JobDataList->Stop("BuzzerTowerCIMMessage");
//	}
	FireEvent("CIM_MESSAGE_ON_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvRECOVERY_GLASS_DATA_SEND(String Data1, String Data2)
{
	try
	{
		std::auto_ptr <TStringList> stList(new TStringList);
		stList->Clear();
		stList->StrictDelimiter = true;

		stList->CommaText = Data2;

		for( int i = 0; i < TempGlassData.Length; i++ )
		{
			TempGlassData[i].Value = stList->Strings[i];
		}

		SetGlassData();
		LogEqp->AddLog("RecvRECOVERY_GLASS_DATA_SEND SetGlassData");

		FireEvent("RECOVERY_GLASS_DATA_SEND_ACK","","");
	}
	catch(Exception &e)
	{
		LogCIM->AddLog("[Exception] RecvRECOVERY_GLASS_DATA_SEND : " + e.Message);
	}
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvSVID_SEND_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvCIM_MODE(String Data1, String Data2)
{
	if( Data1 == "1" ) {
		PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_BC_CONN	, 0);
		frmAutoRun->m_bBcConnOn = true;
	}
	else if( Data1 == "2" ) {
		PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_BC_DISCON, 0);
		frmAutoRun->m_bBcConnOff = true;
	}
	
	FireEvent("CIM_MODE_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvCVID_SEND_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvCVID_REPORT_TIME_CHANGE(String Data1, String Data2)
{
	String strMsg;
	// Enable : 1, Disable : 2
		 if( Data1 == "1" )	strMsg = "Enable";
	else if( Data1 == "2" )	strMsg = "Disable";

	short int nReportTime = StrToIntDef(Data2, 0);

	FireEvent("CVID_REPORT_TIME_CHANGE_ACK","O", "");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvRECIPE_PARAMETER_CHANGE_REPORT_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvMACHINE_MODE_CHANGE_REPORT_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvVCR_ENABLE_MODE_REPORT_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvPROCESS_STATE_CHANGE_REPORT_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}

void TDMCIMComm::RecvVCR_MODE_CHANGE_REQUEST(String Data1, String Data2)
{
	int iData1 = Data1.ToIntDef(-1);
	if( !(iData1 == 1 || iData1 == 2) )
	{
		LogCIM->AddLog("Invalid Value Data1 : " + Data1);
		return;
	}

	int iData2 = Data2.ToIntDef(-1);
	if( !(iData2 == 1 || iData2 == 2) )
	{
		LogCIM->AddLog("Invalid Value Data2 : " + Data2);
		return;
	}

	PosData->SetAttribute("DATASECTION|VCR", "MODE", "Value", IntToStr(iData1));
	PosData->SetAttribute("DATASECTION|VCR", "READ_FAIL_OPTION", "Value", IntToStr(iData2));

	FireEvent("VCR_MODE_CHANGE_REQUEST_REPLY","","");

	DMCIMComm->FireEvent("VCR_ENABLE_MODE_REPORT",PosData->GetAttribute("DATASECTION|VCR", "MODE", "Value"),PosData->GetAttribute("DATASECTION|VCR", "READ_FAIL_OPTION", "Value"));
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvVCR_EVENT_REPORT_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvJOB_DATA_CHANGE_REPORT_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvRECIPE_PARAMETER_REQUEST(String Data1, String Data2)
{
	// Data1 : RECIPE_ID
	// Data2 : RECIPE VERSION, PARAMETER_COUNT, Count, Sub Unit No. Measure,
	// Format : RECIPE_PARAMTER_REQUEST

	FireEvent("RECIPE_PARAMETER_REQUEST_REPLY",Data1,Data2);
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvMACHINE_MODE_CHANGE_REQUEST(String Data1, String Data2)
{
	int iData = Data1.ToIntDef(-1);
	if( iData == -1 || iData > 5 )
	{
		LogCIM->AddLog("Invalid Value Data1 : " + Data1);
		return;
	}

	if( AutoStage->CheckGlassExist() == false )
	{
		// Kevin CIM temp : 모드 변경이 불가능한 경우에 대한 예외처리가 없음.
		if( Data1 == "1" || Data1 == "5" )
		{
			// 1 : Normal Mode
			// 5 : TR Mode = Before the process Inspection without glass.
			//CIM_STATE.e_Machine_Mode = StrToInt(Data1);
			CIM_STATE.e_Machine_Mode_CIM = StrToInt(Data1);

			if( false == g_nMcChangeMode )
			{
            	// TODO: Nothing.
			}
			else
			{
				// 180410 fixed by james
             	String Path = ExtractFilePath(Application->ExeName);
				Path += "\\Data\\CIM_STATE.dat";

				TStringList * tMcMode = new TStringList;
				tMcMode->StrictDelimiter = true;
				tMcMode->Delimiter = '=';
				tMcMode->Clear();

				//tMcMode->Strings["Machine_Mode"] = Data1;
				tMcMode->Add("Machine_Mode=" + Data1);
				//tMcMode->Text = Data1;
				tMcMode->SaveToFile(Path);

				delete tMcMode;
				//
			}

			FireEvent("MACHINE_MODE_CHANGE_REQUEST_REPLY","O","");
			return;
		}
	}

	FireEvent("MACHINE_MODE_CHANGE_REQUEST_REPLY","X","");

	// YES 요청으로 상시 Nack 치도록.
	// Spec 상 Message 로 인한 변경이 불가피할 경우는 Normal 과 TR 만 사용.
    // 180403 fixed by james
    //FireEvent("MACHINE_MODE_CHANGE_REQUEST_REPLY","","");
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvJOB_DATA_CHANGE_REQUEST_REPLY(String Data1, String Data2)
{
	String sGlassData = "";

	if( Data1 == "O" )
	{
		std::auto_ptr <TStringList> stList(new TStringList);
		stList->Clear();
		stList->StrictDelimiter = true;
		stList->CommaText = Data2;

		for( int i = 0; i < TempGlassData.Length; i++ )
		{
			TempGlassData[i].Value = stList->Strings[i];
			sGlassData = sGlassData + TempGlassData[i].Value + ",";
		}

		sGlassData = sGlassData.SubString(1,sGlassData.Length()-1);

		SetGlassData();
		LogEqp->AddLog("RecvJOB_DATA_CHANGE_REQUEST_REPLY SetGlassData");
	}

	FireEvent("JOB_DATA_CHANGE_REQUEST_REPLY",Data1,"");

	if( Data1 == "O" ) DMCIMComm->FireEvent("JOB_DATA_CHANGE_REPORT",Data1,sGlassData);
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvJOB_JUDGE_RESULT_REPORT_REPLY(String Data1, String Data2)
{
//
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvRECIPE_VERSION_REQUEST_REPLY(String Data1, String Data2)
{
	// Data1 : RECIPE_ID
	// Data2 : RecipeVersion,Parameter counter
	// Format : RECIPE_VERSION_REQUEST_REPLY|O|1,3,5#


}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvALARM_SET_REQUEST(String Data1, String Data2)
{
	if( Data1 == "0" )
	{
		AlarmList->AlarmReset(Data2);
	}
	else if( Data1 == "1" )
	{
		AlarmList->Alarm(Data2);
	}
//	if( Data1 == "1" ) CIMTempIF->AlarmSet(Data2);  // CSOT T3 Array와 TEG 에서 변경없이 쓰기위해 중간 Interface 맞추기위해 사용
//	else if( Data1 == "0" ) CIMTempIF->AlarmReset(Data2);  // CSOT T3 Array와 TEG 에서 변경없이 쓰기위해 중간 Interface 맞추기위해 사용
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvSHUTTER_STATUS_REPLY(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None
	// Format : SHUTTER_STATUS_REPLY#
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvPIN_STATUS_REPLY(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None
	// Format : PIN_STATUS_REPLY#
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvARM_STATUS_REPLY(String Data1, String Data2)
{
	// Data1 : None
	// Data2 : None
	// Format : ARM_STATUS_REPLY#
}
//--------------------------------------------------------------------------

// GVO 6G Not Used these function below

void TDMCIMComm::RecvRECIPE_CHANGE_REPORT_REPLY(String Data1, String Data2)
{

}
void TDMCIMComm::RecvMCC_UPLOAD_REPORT_REPLY(String Data1, String Data2)
{

}

//--------------------------------------------------------------------------

void TDMCIMComm::RecvINTERFACE_CANCEL_REPLY(String Data1, String Data2)
{

}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvALARM_RESET_REPLY(String Data1, String Data2)
{

}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvRESTART_INTERFACE(String Data1, String Data2)
{
	if( Data1 == "LOAD" )
	{
		JobDataList->Start("LoadingEnable");
	}
	else if( Data1 == "UNLOAD" )
	{
		JobDataList->Start("UnloadingEnable");
	}
	else
	{
		LogCIM->AddLog("Invalid data1 : " + Data1);
	}
}
//--------------------------------------------------------------------------

void TDMCIMComm::RecvIMAGE_UPLOAD_ACK(String Data1, String Data2)
{
//
}
//--------------------------------------------------------------------------

//jeonjaehoon 20220309 : D-Coll fail add
void TDMCIMComm::RecvDCOLL_FAIL(String Data1, String Data2)
{
	if( PosData->Value["ETC"]["DcollFailHeavyAlarm"]["Value"] == "TRUE" )
	{
		AlarmList->Alarm("9010");
	}
	else
	{
		AlarmList->Alarm("9011");
	}
	FireEvent("DCOLL_FAIL_REPLY",Data1,Data2);
}
//--------------------------------------------------------------------------
 void TDMCIMComm::RecvROBOT_JOB_READY_REPLY(String Data1, String Data2)
{

}

void TDMCIMComm::SendDCOLL_FAIL_REPLY(String Data1, String Data2)
{
	Send("DCOLL_FAIL_REPLY","","");
}
//--------------------------------------------------------------------------

// GVO 6G Not Used these functions until here

int TDMCIMComm::GetGlassDataCount()
{
	return NowGlassData.Length;
}
//---------------------------------------------------------------------------

String TDMCIMComm::GetItemName(int iIndex)
{
	return NowGlassData[iIndex].ItemName;
}
//--------------------------------------------------------------------------

String TDMCIMComm::GetData(String sItem)
{
	for( int i = 0; i < NowGlassData.Length; i++ )
	{
		if( NowGlassData[i].ItemName == sItem )
		{
			 return NowGlassData[i].Value;
		}
	}
	return "";
}
//---------------------------------------------------------------------------

void TDMCIMComm::SetData(String sItem, String sValue)
{
	for( int i = 0; i < NowGlassData.Length; i++ )
	{
		if( NowGlassData[i].ItemName == sItem )
		{
			 NowGlassData[i].Value = sValue;
			 return;
		}
	}
}
//---------------------------------------------------------------------------
//HCY Add 2/21/2018 : CheckPPID Name Validation
String TDMCIMComm::IsValidRecipeName(String sName)
{
	if( sName.Length() > 16 )
	{
//		return "Invalid Recipe ID Length( Should be 16 )";
		return "Invalid PPID Length( Should be made by ascii format 16 bytes)";
	}

//	if( UpperCase(sName).Pos("I") || UpperCase(sName).Pos("O") || UpperCase(sName).Pos(" ") )
//	{
//		return "Invalid Recipe ID( cannot have i or o or space )";
//	}

	TMatchCollection tmc =TRegEx::Matches(UpperCase(sName),"[0-9,A-Z,_]");

	if( tmc.Count != sName.Length() )
	{
		return "PPID name only include Alphabet, Number, Underbar ";
	}

	return "";
}

void TDMCIMComm::DataDelimited(TStringList* token, String msg)
{
	String sbuf = "";
	msg = msg.SubString(1,msg.Pos("#")-1);

	while( msg != "" )
	{
		if( msg.c_str()[0] != NULL )
		{
			sbuf += msg.c_str()[0];
		}
		else
		{
			sbuf += "";
		}
		msg.Delete(1,1);
	}

	msg = sbuf;

	while( msg != "" )
	{
		if( msg.Pos("|") > 0 )
		{
			token->Add(msg.SubString(1,msg.Pos("|")-1));
			msg.Delete(1,msg.Pos("|"));
		}
		else
		{
			token->Add(msg);
			msg.Delete(1,msg.Length());
		}
	}
}

String TDMCIMComm::FindPPID(String idx)
{
	String path = "";
	path = ExtractFilePath(Application->ExeName) + "PPID\\*.xml" ;
	String sPath2 = ExtractFilePath(Application->ExeName) + "PPID\\";

	TSearchRec sr;
	int iAttributes = 0;
	iAttributes |= faReadOnly  * true;
	iAttributes |= faHidden    * true;
	iAttributes |= faSysFile   * true;
	iAttributes |= faVolumeID  * true;
	iAttributes |= faDirectory * true;
	iAttributes |= faArchive   * true;
	iAttributes |= faAnyFile   * true;

	if( FindFirst(path, iAttributes, sr) == 0 )
	{
		// Recipe ID = 0~999
		do
		{
			int iExtLength     = ExtractFileExt(sr.Name).Length();
			String sRecipe     = sr.Name.SubString(1, sr.Name.Pos(".xml")-1);//.SubString(1,sr.Name.Length()- iExtLength);
			String sRecipe_idx = sRecipe.SubString(0,sRecipe.Pos(",")-1);

//			if( StrToInt(idx) == StrToInt(sRecipe_idx) )
			if( idx == sRecipe)
			{
				FindClose(sr);
				return sRecipe;
			}
		}
		while( FindNext(sr) == 0 );
		FindClose(sr);
	}
	else
	{
		AlarmList->Alarm("2053");
		return "";
	}

	return "";
}


void TDMCIMComm::CopyRunData()
{
	RunData->RunData["GLASS"]["PPID_A"]  			    	= GetData("PPID_A");
	RunData->RunData["GLASS"]["PPID_B"]  			    	= GetData("PPID_B");

	RunData->RunData["GLASS"]["CST_TYPE_A"]			    	= GetData("CST_TYPE_A");
	RunData->RunData["GLASS"]["CST_TYPE_B"]			    	= GetData("CST_TYPE_B");

	RunData->RunData["GLASS"]["CST_TYPE"]			    	= GetData("CST_TYPE_A");
}


void TDMCIMComm::SendLotDCOL(String Data1, String Data2)
{
	Send("LOT_DCOL",Data1,Data2);
}


void TDMCIMComm::RecvLotDCOL_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}

void TDMCIMComm::SendGLSDCOL(String Data1, String Data2)
{
	Send("GLS_DCOL",Data1,Data2);
}


void TDMCIMComm::RecvGLSDCOL_REPLY(String Data1, String Data2)
{
	// EQ to CIM
}
