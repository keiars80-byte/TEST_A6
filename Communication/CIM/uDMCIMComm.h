//---------------------------------------------------------------------------

#ifndef uDMCIMCommH
#define uDMCIMCommH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include "uComm.hpp"
#include "uJobDataList.h"

enum E_EQP_STATE { eqsPM=1, eqsBM=2, eqsPause=3, eqsIdle=4, eqsRun=5, eqsInit=6, eqsReady=7 };
// <Machine Mode>
// 1: Normal Mode
// 2: Force Clean Out Mode(Recovery Mode)
// 3: Skip Mode : Processing Skip
// 4: Cold Run Mode : Each machine just Transfer Glass without processing
// 5: TR Mode : Befor the process Inspection without glass.
enum E_MACHINE_MODE { mmNormal=1, mmFault=2, mmPM=3, mmTrans=4 , mmTR=5};//mmFCOut=2, mmSkip=3, mmTrans=4, mmTR=5 };

enum E_MACHINE_STATE { msNormal=1, msFault=2, msPM=3  };        //Not used

struct S_CIM_STATE
{
	E_EQP_STATE     EQPSTATE;
	E_EQP_STATE     EQPSTATE_OLD;

	E_MACHINE_MODE  e_Machine_Mode;
	E_MACHINE_MODE  e_Machine_Mode_OLD;
	E_MACHINE_MODE  e_Machine_Mode_CIM;

	E_MACHINE_STATE e_Machine_State;
	E_MACHINE_STATE e_Machine_State_OLD;

	bool CYCLESTOP;
};
extern S_CIM_STATE CIM_STATE;

struct S_GLASS_DATA
{
	String ItemName;
	String Value;
};

typedef void (__closure *TOnEvent)(String Data1, String Data2);

struct S_COMEvent
{
	String    EventName;
	String    Data1;
	String    Data2;
	bool      Enabled;
	TDateTime Time;
	TOnEvent  Event;
};
//---------------------------------------------------------------------------
class TDMCIMComm : public TDataModule
{
__published:	// IDE-managed Components
	void __fastcall DataModuleCreate(TObject *Sender);
	void __fastcall DataModuleDestroy(TObject *Sender);


private:	// Event Variables
	TOnEvent FOnEvent; //이벤트 핸들러
	TThreadList* LstEvent;  // 이벤트함수 포인터 리스트

	// Glass Data
	DynamicArray <S_GLASS_DATA> TempGlassData;
	DynamicArray <S_GLASS_DATA> NowGlassData;

	TpsmTminTCPClient *CIMClient;
	String m_ReceiveData;
	bool mbConnected;
	bool mbInterfacePossible;
	bool mbOnline;

	void __fastcall TimerFunc(TObject *Sender);
private:     // Event 처리 Function
	void InitEventList();   // 이벤트 함수 포인터 리스트 초기화
	void AddEvent(String sEventName ,TOnEvent Event); // 이벤트 함수 포인터 리스트에 추가
	void EventSetting();

//	void SetGlassData();
	void InitGlassData();

	void InitEvent();

	void DataDelimited(TStringList* token, String msg);

	// JJangse 2018.06.03 : Recipe List Request Modify
	String RCPVersionFind(String ppid);
	//----------------------------------------------


private: // TCP/IP 처리 Function
	// Client event
	void __fastcall CIMClientError(TObject *Sender, int Error, AnsiString Msg);
	void __fastcall CIMClientAccept(TObject *Sender, int Socket);
	void __fastcall CIMClientConnect(TObject *Sender, int Socket);
	void __fastcall CIMClientData(TObject *Sender, int Socket);
	void __fastcall CIMClientClose(TObject *Sender, int Socket);

	void PacketAnalysis(String msg);
	void Send(String EventName, String Data1, String Data2);

	void __fastcall CIMConnect(_JobData* Data);
	void __fastcall LoadingEnable(_JobData* Data);
	void __fastcall UnloadingEnable(_JobData* Data);
	void __fastcall OnlineScenario(_JobData* Data);

	String GetData(String sItem);
	void   SetData(String sItem, String sValue);

    TStringList* m_pMsgInfo;	        //HCY Add 12/11/2015: 248 XMTM ECS Function Declare
	void   LoadECSMessage();          //HCY Add 12/11/2015: 248 XMTM ECS Function Declare
	int    GetECSMessageCount();          //HCY Add 12/11/2015: 248 XMTM ECS Function Declare
	String ConvertECSMessage(String sMsg,bool bMsgType);	//HCY Add 12/11/2015: 248 XMTM ECS Function Declare
private:
	void SendLOAD_REQUEST(String Data1, String Data2);

	void SendLOAD_ENABLE(String Data1, String Data2);

	void SendLOAD_HAND_DOWN_COMPLETION_REPLY(String Data1, String Data2);

	void SendLOAD_COMPLETE_REPLY(String Data1, String Data2);

	void SendUNLOAD_REQUEST(String Data1, String Data2);

	void SendUNLOAD_ENABLE(String Data1, String Data2);

	void SendUNLOAD_HAND_UP_COMPLETION_REPLY(String Data1, String Data2);

	void SendUNLOAD_COMPLETE_REPLY(String Data1, String Data2);

	void SendINITIALIZE_REQUEST(String Data1, String Data2);

	void SendCOMMUNICATION(String Data1, String Data2);

	void SendALIVE_REPLY(String Data1, String Data2);

	void SendSTATE_REQUEST_ACK(String Data1, String Data2);

	void SendPROCESS_STATE_CHANGE_REPORT(String Data1, String Data2);
	void SendEQP_PARAMETER_REPORT(String Data1, String Data2);
	void SendSTATE_CHANGE_EVENT(String Data1, String Data2);
	void SendMCC_UPLOAD_REPORT(String Data1, String Data2);
	void SendEQP_STATE_CHANGE_REQ_ACK(String Data1, String Data2);

	void SendALARM_LIST_REQ_REPLY(String Data1, String Data2);
	void SendRECIPE_PATH_REQ_REPLY(String Data1, String Data2);
	void SendCIM_PARAMETER_REPLY(String Data1, String Data2);
	void SendSTAGE_GLASS_EXIST(String Data1, String Data2);

	void SendUSER_LOGIN(String Data1, String Data2);

	void SendGLASS_DATA_SEND_ACK(String Data1, String Data2);

	void SendLOST_GLASS_DATA_REQUEST(String Data1, String Data2);

	void SendGLASS_SCRAP(String Data1, String Data2);

	void SendALARM_SET(String Data1, String Data2);

	void SendRECIPE_LIST_REQ_REPLY(String Data1, String Data2);

	void SendCURRENT_RECIPE_CHANGE(String Data1, String Data2);

	void SendRECIPE_REPORT(String Data1, String Data2); // GVO 6G Not Use

	void SendBUZZER_REPLY(String Data1, String Data2);

	void SendGLASS_DATA_VALUE_FILE_REPORT(String Data1, String Data2);

	void SendTACTTIME_DV_DATA_VALUE_FILE_REPORT(String Data1, String Data2);//jeonjaehoon 20200406 : CIM TACTTIME_DV_DATA_VALUE_FILE_REPORT add

	void SendAUTO_MODE_CHANGE_EVENT(String Data1, String Data2);

	void SendTRACKING_DATA(String Data1, String Data2);

	void SendPROCESS_STATUS_SEND(String Data1, String Data2);

	void SendCIM_MESSAGE_ON_REPLY(String Data1, String Data2);

	void SendRECOVERY_GLASS_DATA_SEND_ACK(String Data1, String Data2);

	void SendSVID_SEND(String Data1, String Data2);

	void SendCIM_MODE_REPLY(String Data1, String Data2);

	void SendCVID_SEND(String Data1, String Data2);	// GVO 6G Not Use

	void SendCVID_REPORT_TIME_CHANGE_ACK(String Data1, String Data2);	// GVO 6G Not Use

	void SendRECIPE_PARAMETER_CHANGE_REPORT(String Data1, String Data2);

	void SendMACHINE_MODE_CHANGE_REPORT(String Data1, String Data2);

	void SendVCR_ENABLE_MODE_REPORT(String Data1, String Data2);

	void SendVCR_MODE_CHANGE_REQUEST_REPLY(String Data1, String Data2);

	void SendVCR_EVENT_REPORT(String Data1, String Data2);

	void SendJOB_DATA_CHANGE_REPORT(String Data1, String Data2);  // GVO 6G Not Use

	void SendRECIPE_PARAMETER_REQUEST_REPLY(String Data1, String Data2);

	void SendMACHINE_MODE_CHANGE_REQUEST_REPLY(String Data1, String Data2);

	void SendJOB_DATA_CHANGE_REQUEST(String Data1, String Data2); // GVO 6G Not Use

	void SendRECIPE_CHANGE_REPORT(String Data1, String Data2);

	void SendJOB_JUDGE_RESULT_REPORT(String Data1, String Data2);

	void SendRECIPE_VERSION_REQUEST(String Data1, String Data2);

	void SendALARM_SET_REQUEST_REPLY(String Data1, String Data2);

	void SendSHUTTER_STATUS(String Data1, String Data2);

	void SendPIN_STATUS(String Data1, String Data2);

	void SendARM_STATUS(String Data1, String Data2);

	void SendROBOT_JOB_READY(String Data1, String Data2);

	// GVO 6G Cim Spec not include these function below

	void SendINTERFACE_CANCEL(String Data1, String Data2);

	void SendRESTART_INTERFACE_REPLY(String Data1, String Data2);

	void SendIMAGE_UPLOAD(String Data1, String Data2);

	void SendINTERLOCK_SIGNAL(String Data1, String Data2); 	//jeonjaehoon 20171212 : CIM Interlock add

	void SendRECIPE_STATE_CHANGE_ACK(String Data1, String Data2);	//jeonjaehoon 20200403 : CIM RECIPE_STATE_CHANGE Add

	void SendEQP_PARAMETER_REQ_ACK(String Data1, String Data2);

	void SendPROCESS_STATE_CHANGE_ACK(String Data1, String Data2);

	void SendDCOLL_FAIL_REPLY(String Data1, String Data2);

	void SendABNORMAL_INTERFACE_REPLY(String Data1, String Data2);


private:
	void RecvLOAD_REQUEST_REPLY(String Data1, String Data2);

	void RecvLOAD_ENABLE_REPLY(String Data1, String Data2);

	void RecvLOAD_HAND_DOWN_COMPLETION(String Data1, String Data2);

	void RecvLOAD_COMPLETE(String Data1, String Data2);

	void RecvUNLOAD_REQUEST_REPLY(String Data1, String Data2);

	void RecvUNLOAD_ENABLE_REPLY(String Data1, String Data2);

	void RecvUNLOAD_HAND_UP_COMPLETION(String Data1, String Data2);

	void RecvUNLOAD_COMPLETE(String Data1, String Data2);

	void RecvABNORMAL_INTERFACE(String Data1, String Data2);

	void RecvCOMMUNICATION_ACK(String Data1, String Data2);

	void RecvALIVE(String Data1, String Data2);

	void RecvSTATE_REQUEST(String Data1, String Data2);

	void RecvSTATE_CHANGE_EVENT_REPLY(String Data1, String Data2);

	void RecvSTAGE_GLASS_EXIST_REPLY(String Data1, String Data2);

	void RecvUSER_LOGIN_REPLY(String Data1, String Data2);

	void RecvGLASS_DATA_SEND(String Data1, String Data2);

	void RecvLOST_GLASS_DATA_REQUEST_ACK(String Data1, String Data2);

	void RecvGLASS_SCRAP_ACK(String Data1, String Data2);

	void RecvALARM_SET_REPLY(String Data1, String Data2);

	void RecvRECIPE_LIST_REQ(String Data1, String Data2);

	void RecvCURRENT_RECIPE_CHANGE_ACK(String Data1, String Data2);

	void RecvRECIPE_REPORT_ACK(String Data1, String Data2); // GVO 6G Not Use

	void RecvBUZZER(String Data1, String Data2);

	void RecvGLASS_DATA_VALUE_FILE_REPORT_ACK(String Data1, String Data2);

	void RecvTACTTIME_DV_DATA_VALUE_FILE_REPORT_ACK(String Data1, String Data2); //jeonjaehoon 20200406 : CIM TACTTIME_DV_DATA_VALUE_FILE_REPORT add

	void RecvAUTO_MODE_CHANGE_EVENT_REPLY(String Data1, String Data2);

	void RecvTRACKING_DATA_REPLY(String Data1, String Data2);

	void RecvPROCESS_STATUS_SEND_REPLY(String Data1, String Data2);

	void RecvCIM_MESSAGE_ON(String Data1, String Data2);

	void RecvRECOVERY_GLASS_DATA_SEND(String Data1, String Data2);

	void RecvSVID_SEND_REPLY(String Data1, String Data2);

	void RecvCIM_MODE(String Data1, String Data2);

	void RecvCVID_SEND_REPLY(String Data1, String Data2); // GVO 6G Not Use

	void RecvCVID_REPORT_TIME_CHANGE(String Data1, String Data2); // GVO 6G Not Use

	void RecvRECIPE_PARAMETER_CHANGE_REPORT_REPLY(String Data1, String Data2);

	void RecvMACHINE_MODE_CHANGE_REPORT_REPLY(String Data1, String Data2);

	void RecvVCR_ENABLE_MODE_REPORT_REPLY(String Data1, String Data2);

	void RecvVCR_MODE_CHANGE_REQUEST(String Data1, String Data2);

	void RecvVCR_EVENT_REPORT_REPLY(String Data1, String Data2);

	void RecvJOB_DATA_CHANGE_REPORT_REPLY(String Data1, String Data2); // GVO 6G Not Use

	void RecvRECIPE_PARAMETER_REQUEST(String Data1, String Data2);

	void RecvMACHINE_MODE_CHANGE_REQUEST(String Data1, String Data2);

	void RecvJOB_DATA_CHANGE_REQUEST_REPLY(String Data1, String Data2); // GVO 6G Not Use

	void RecvRECIPE_CHANGE_REPORT_REPLY(String Data1, String Data2);

	void RecvJOB_JUDGE_RESULT_REPORT_REPLY(String Data1, String Data2);

	void RecvRECIPE_VERSION_REQUEST_REPLY(String Data1, String Data2);

	void RecvALARM_SET_REQUEST(String Data1, String Data2);

	void RecvSHUTTER_STATUS_REPLY(String Data1, String Data2);

	void RecvPIN_STATUS_REPLY(String Data1, String Data2);

	void RecvARM_STATUS_REPLY(String Data1, String Data2);

	// GVO 6G Cim Spec not include these function below

	void RecvINTERFACE_CANCEL_REPLY(String Data1, String Data2);

	void RecvALARM_RESET_REPLY(String Data1, String Data2);

	void RecvRESTART_INTERFACE(String Data1, String Data2);

	void RecvIMAGE_UPLOAD_ACK(String Data1, String Data2);

	void RecvRECIPE_STATE_CHANGE(String Data1, String Data2);	//jeonjaehoon 20200403 : CIM RECIPE_STATE_CHANGE Add

	void RecvPROCESS_STATE_CHANGE(String Data1, String Data2);

	void RecvEQP_PARAMETER_REPORT_REPLY(String Data1, String Data2);

	void RecvGLASS_DATA_VALUE_FILE_REPORT_REPLY(String Data1, String Data2);

	void RecvGLASS_SCRAP_REPLY(String Data1, String Data2);

	void RecvEQP_PARAMETER_REQ(String Data1, String Data2);

	void RecvEQP_STATE_CHANGE_REQ(String Data1, String Data2);

	void RecvALARM_LIST_REQ(String Data1, String Data2);

	void RecvRECIPE_PATH_REQ(String Data1, String Data2);
	void RecvCIM_PARAMETER(String Data1, String Data2);

	void RecvPROCESS_STATE_CHANGE_REPORT_REPLY(String Data1, String Data2);
	void RecvMCC_UPLOAD_REPORT_REPLY(String Data1, String Data2);

	void RecvDCOLL_FAIL(String Data1, String Data2);
	void RecvROBOT_JOB_READY_REPLY(String Data1, String Data2);

public:		// User declarations
	__fastcall TDMCIMComm(TComponent* Owner);

	S_COMEvent* FindEvent(String sEventName);                 // 이벤트 함수 포인터 리턴
	void FireEvent(String Code, String Data1, String Data2);  // 이벤트 발생 함수
	void GetEventList(TStringList* lst);
	void LoadGlassData(); // For Program Restart
	String FindPPID(String idx);

	void __fastcall SetConnect(bool connection);

//	void LoadECSMessage();
	String IsValidRecipeName(String sName);	//HCY Add 2/21/2018 : CheckPPID Name Validation

	int    GetGlassDataCount();
	String GetItemName(int iIndex);

	String MsgForWaiting;


	__property bool Connected         = { read = mbConnected  };
	__property bool InterfacePossible = { read = mbInterfacePossible , write = mbInterfacePossible };
	__property bool Online            = { read = mbOnline  };

	__property String GlassData[String sItemName] = { read = GetData , write = SetData };

	void CopyRunData();
	void SendLotDCOL(String Data1, String Data2);
	void RecvLotDCOL_REPLY(String Data1, String Data2);

	void SendGLSDCOL(String Data1, String Data2);
	void RecvGLSDCOL_REPLY(String Data1, String Data2);

	void SetGlassData();

};
//---------------------------------------------------------------------------
extern PACKAGE TDMCIMComm *DMCIMComm;
//---------------------------------------------------------------------------
#endif
