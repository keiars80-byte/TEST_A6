//---------------------------------------------------------------------------

#ifndef uAutoTesterH
#define uAutoTesterH
//---------------------------------------------------------------------------
#include "uJobDataList.h"

#include "uYESUtils.h"
//---------------------------------------------------------------------------

#define MAX_TESTER_RETRY 3
/**
@brief
*/

enum _MeaOption {meoNone, meoDark, meoPhoto, meoTemp, meoMulti} ;

struct S_TESTER_MEA_DATA
{

	float tmp_SubsiteX;
	float tmp_SubsiteY;

	String Item;
	String FL_Use;
	String FR_Use;
	String RL_Use;
	String RR_Use;
	String FL_SubSite;
	String FR_SubSite;
	String RL_SubSite;
	String RR_SubSite;

	String FL_OrgPosX;
	String FL_OrgPosY;
	String FR_OrgPosX;
	String FR_OrgPosY;
	String RL_OrgPosX;
	String RL_OrgPosY;
	String RR_OrgPosX;
	String RR_OrgPosY;

	String FL_GroupName;
	String FR_GroupName;
	String RL_GroupName;
	String RR_GroupName;

	String FL_DefPosX;
	String FL_DefPosY;
	String FR_DefPosX;
	String FR_DefPosY;
	String RL_DefPosX;
	String RL_DefPosY;
	String RR_DefPosX;
	String RR_DefPosY;

	String MMG_USE;

	bool MeaRetryFlag;
	int  MeaRetryCount;

	void Init()
	{
		Item="1";
		FL_Use="0";
		FR_Use="0";
		RL_Use="0";
		RR_Use="0";
		FL_SubSite="";
		FR_SubSite="";
		RL_SubSite="";
		RR_SubSite="";

		FL_OrgPosX="0";
		FL_OrgPosY="0";
		FR_OrgPosX="0";
		FR_OrgPosY="0";
		RL_OrgPosX="0";
		RL_OrgPosY="0";
		RR_OrgPosX="0";
		RR_OrgPosY="0";

		FL_GroupName="";
		FR_GroupName="";
		RL_GroupName="";
		RR_GroupName="";

		FL_DefPosX="0";
		FL_DefPosY="0";
		FR_DefPosX="0";
		FR_DefPosY="0";
		RL_DefPosX="0";
		RL_DefPosY="0";
		RR_DefPosX="0";
		RR_DefPosY="0";

		MMG_USE="M1";
	}
};

struct S_TESTER_MEA_RETRY_DATA
{
	bool MeaRetryFlag;
	int  MeaRetryCount;
	int  MeaRetryIdx;

	void Init()
	{
		MeaRetryFlag = false;
		MeaRetryCount = 0;
		MeaRetryIdx   = 0;
	};
};


struct S_TESTER_FDC_ROW_DATA
{
	String VS;
	String IS;
};

struct S_TESTER_FDC_DATA
{
	S_TESTER_FDC_ROW_DATA C_DATA[6];
	S_TESTER_FDC_ROW_DATA D_DATA[6];
	S_TESTER_FDC_ROW_DATA A_DATA[6];
	S_TESTER_FDC_ROW_DATA B_DATA[6];
};

struct S_TESTER_LEAKAGE_DATA
{
	String FL[12];
	String FR[12];
	String RL[12];
	String RR[12];

	void Init()
	{
		for(int i = 0; i < 12; i++)
		{
			FL[i] = 0;
			FR[i] = 0;
			RL[i] = 0;
			RR[i] = 0;
		}

	}
};


class _AutoTester
{

private :

    int TesterStatus;

	String ArmSelect;

    String GST_DATA;
	String MEA_DATA;
	String LST_DATA;

    String LEAK_DATA;

    /**
        @brief Glass 정보 파일을 생성
        @see GstPath
    */


    /**
        @brief 측정 포인트  정보 파일을 생성
    */

    void SaveMEA();
    void Alarm(String Code);

    /**
        @brief Tester 통신시 Time out 발생할 경우 재시도 횟수 Counter
    */

	int  RetryCount;
	int Cnt_TouchNum;

    // Kevin add : Copy Contact Images to Share folder of tester
    String mFL_ContactImageName;
    String mFR_ContactImageName;
    String mRL_ContactImageName;
    String mRR_ContactImageName;

	String RecvGPDData;

	String DefecTime;


private:
    void _fastcall TesterINI(_JobData *Data);
    void _fastcall TesterTST(_JobData *Data);
    void _fastcall TesterGST(_JobData *Data);
    void _fastcall TesterGED(_JobData *Data);
	void _fastcall TesterMEA(_JobData *Data);
	void _fastcall TesterINI_GST(_JobData *Data);

	void _fastcall TesterFDC(_JobData *Data);

	void _fastcall TesterLST(_JobData *Data);
	void _fastcall TesterLED(_JobData *Data);
	void _fastcall TesterINI_LST_GST(_JobData *Data);

	void _fastcall TesterLST_GST(_JobData *Data);

	void _fastcall TesterINI_LST(_JobData *Data);


    void _fastcall TCPIP_TesterINI(_JobData *Data);
    void _fastcall TCPIP_TesterTST(_JobData *Data);
    void _fastcall TCPIP_TesterTMS(_JobData *Data);
    void _fastcall TCPIP_TesterRST(_JobData *Data);
    void _fastcall TCPIP_TesterGST(_JobData *Data);
    void _fastcall TCPIP_TesterMEA(_JobData *Data);
    void _fastcall TCPIP_TesterGED(_JobData *Data);
	void _fastcall TCPIP_TesterINI_GST(_JobData *Data);
	void _fastcall TCPIP_TesterINI_LST_GST(_JobData *Data);
	void _fastcall TCPIP_TesterLST_GST(_JobData *Data);
	void _fastcall TCPIP_TesterLEAK(_JobData *Data);
	void _fastcall TCPIP_TesterINI_RST(_JobData *Data);

	void _fastcall TCPIP_TesterINI_LST(_JobData *Data);

	void _fastcall TCPIP_TesterLST(_JobData *Data);
	void _fastcall TCPIP_TesterLED(_JobData *Data);

	void _fastcall TCPIP_TesterGED_LED(_JobData *Data);

    void GstDataLoad();
    void MeaDataLoad();


public :
    _AutoTester();
    ~_AutoTester();

    void SaveGST();

    /**
        @brief Lot 정보 파일을 생성
        @see LstPath
    */
    void SaveLST();

    /**
        @brief LACS,TACS 상태
    */
    bool CheckRun();

    /**
        @brief Gst,Lst path 등 ini file read
    */

    void ReadInfo();

    _MeaOption MeaOption;

    void SaveMea();
    //Shinbh 20190118   :   [Add] GPD Data Save
    void SaveGPD();
    String NowlotNo;
    String OldlotNo;
    String NowGlassID;
    String OldGlassID;
    int SheetCount;
    double ProcessTime;
    int Process_Time;

	void AddToList(TStringList* lst, String sData);

	String FDC_Upload_Path;

	S_TESTER_FDC_DATA FDC_DATA;
	S_TESTER_LEAKAGE_DATA sLEAK_DATA;

public :

    bool UseHead1;
    bool UseHead2;
    bool UseHead3;
    bool UseHead4;

    String GPDFile;
    String LPDFile;
    String GPDFileName;

    /**
        @brief 측정 타입 송신, Mea 송신시 사용
    */

    String MeaType;

    /**
        @brief Glass 정보 파일을 기록할 경로
    */

    String GstPath;
    String GpdPath;
    String RestartNo;

    bool Simulation;

    /**
        @brief Lot 정보 파일을 기록할 경로
        @see  LstPath

    */
    String LstPath;

    /**
        @brief 측정 데이터 생성시 삽입할 장비의 Module id
        @see  GstPath
    */

    String ModuleID;
    String UnitID;

    /**
        @brief 측정 타입 가져오기
    */

    String GetMea();

    /**
        @brief Lot end data 기록
        @see LstPath
    */

    void SaveLED();
    void SaveGED();
    /**
        @brief API 를 이용한 NFS 연결
        @see LstPath , GstPath
    */

    void NetDriveConnect(String targetname);

    // Kevin add : Copy Contact Images to Share folder of tester.
    String ImageCopyToTester(String Name, String Group, String SubSite);

    // Kevin add : Copy Contact Images to Share folder of tester
    __property String FL_ContactImageName = { read = mFL_ContactImageName, write = mFL_ContactImageName };
    __property String FR_ContactImageName = { read = mFR_ContactImageName, write = mFR_ContactImageName };
    __property String RL_ContactImageName = { read = mRL_ContactImageName, write = mRL_ContactImageName };
    __property String RR_ContactImageName = { read = mRR_ContactImageName, write = mRR_ContactImageName };

    String subsiteType;

    YESElapsedTime* MeasureTime ;

    void GetPPIDList(TStringList *sList, String path) ;

    int m_RetryCnt_Net;
    int m_RetryCnt;
    void __fastcall Reconnect_NetworkDrive()  ;
    void __fastcall Reconnect_NetworkDrive1() ;

    // Tester(Keithley)로 전송 하는 정보
    int  FMEA_ITEM;
    bool FFL_AXIS;
    bool FFR_AXIS;
    bool FRL_AXIS;
    bool FRR_AXIS;

    void LoadConfig();
    void SaveConfig();

    void NetDriveConnect2(String targetname);

    TStringList *GEDData;
	bool Online;

	S_TESTER_MEA_DATA sMEA_DATA;
	S_TESTER_MEA_RETRY_DATA sMEA_RETY_DATA;

	void FDCData_Load();
};
extern _AutoTester *AutoTester;
#endif

