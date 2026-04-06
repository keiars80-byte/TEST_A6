//---------------------------------------------------------------------------

#ifndef dm_MCCH
#define dm_MCCH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
/*
#include "IdExplicitTLSClientServerBase.hpp"
#include <IdBaseComponent.hpp>
#include <IdComponent.hpp>
#include <IdFTP.hpp>
#include <IdTCPClient.hpp>
#include <IdTCPConnection.hpp>
*/
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "FileModify.cpp"
#include <hash_map>

#define ON     1
#define OFF    0

#define _SUCC  1
#define _FAIL  0
#define _ING   2

#define MAX_ITEM 2000
#define MAX_NAME 2000

#define MAX_ITEM1 2000

using namespace std;

const double CNT_ONE_HOUR1 = 0.041666666666666666666666666666667; // 1시간
const double CNT_ONE_MIN1  = 0.000694444444444444444444444444444; // 1분
const double CNT_ONE_SEC1  = 1.157407407407e-5;//1초
const double CNT_ONE_MILI1 = 1.1574074074074074074074074074074e-8;//1milisecond

struct S_MCC
{
	int	   Time;

	bool   Enable;
	bool   flag;

	String IP;
	String Path;
	String NetPath;
	String ID;
	String PW;
	String filename;

	//MCC_LIST.csv  형식 : No,Type,Name,From,To
	int    Item_Cnt;       // Item count
	int    No[MAX_ITEM];   // Item Number
	String Type[MAX_ITEM]; // Item Type
	String Name[MAX_ITEM]; // Item Name
	String From[MAX_ITEM]; // Item From
	String To[MAX_ITEM];   // Item To

	// JJangse 15.02.25 : MCC관련 작업
	String MCountUsed[MAX_ITEM];// Item Count Used X,O
	int MCC_Item_Cnt[MAX_ITEM1]; //반복적으로 진행되는 Item 뒤에 Count 용

	String Unit[MAX_ITEM];

	//파일 만들기 관련
	String LogFileFullName_T;
	String LogFileFullName_I;
	String LogFileDate;


};
//---------------------------------------------------------------------------
//------- Host로부터 받은 Glass Data
struct S_GLASS
{
	String EQP_ID;
	String STEP_ID;
	String GLASS_ID;
	String LOT_ID;
	String PPID;
};
//---------------------------------------------------------------------------
struct S_NAME
{
	String DirName[MAX_NAME];
	String FileName[MAX_NAME];
};
//---------------------------------------------------------------------------
extern S_MCC      s_MCC;
extern S_NAME     s_Name;
extern S_GLASS    s_GLASS;
//---------------------------------------------------------------------------

struct eqstr
{
	bool operator()(const wchar_t* s1, const wchar_t* s2) const
	{
		return wcscmp(s1, s2) == 0;
	}
};
struct s_MccParam
{
	String Name;
	String Value;
	String Unit;
};

class TdmMCC : public TDataModule
{
__published:	// IDE-managed Components
	TTimer *tmrMCC;
	void __fastcall DataModuleDestroy(TObject *Sender);
	void __fastcall tmrMCCTimer(TObject *Sender);

private:	// User declarations
	int TotalMinTime;

	TDateTime StartTime, TimeNow;
	TDateTime TotalTimeDelay;

public:		// User declarations
	bool MCCUsed;
	String EQP_Name;

	__fastcall TdmMCC(TComponent* Owner);

	bool MCCNetReConnect();       ///< MCC Share Folder Reconnect
	bool FolderExist(String path); ///< 폴더 존재 여부

	void MCCInit();
	void MCCRead();
	void MCCWrite();

	void MCCFtpSend();
	void MCCListFileLoad(); ///< MCC List file Load

	void SaveMCCLogFile(String time, String ActionName, String flag);
	void __fastcall MCCLogFileFirstMake(String DateOld, String DateNew);
	
	bool MCCFtpConnectConfirm(String path, String sampletime, String ip, String id, String pw);

	TStringList* MccLog_T;
	TStringList* MccLog_I;
	TStringList* MccLog_IDX;

	void ILogMake();
	TDateTime ILogTime;

	void MCCItemCountInit(); // JJangse 15.02.25 : MCC관련 작업

	int iComma;
	String Data1,Data2;

	hash_map<const wchar_t*, s_MccParam, hash<const wchar_t*>,eqstr> MccList_I;

	void ILogValueSet(String name, String Value);
    void ILogSet();
	void FDC_LoadData();


	TCriticalSection 	*CrMcc;
	DynamicArray<String> FDCValue;
};
//---------------------------------------------------------------------------
extern void SaveMCCLog(String ALHL, String Type, String ALID, String ALTX);
extern void SaveMCCLog(String msg, String proc);
extern PACKAGE TdmMCC *dmMCC;
//---------------------------------------------------------------------------
#endif
