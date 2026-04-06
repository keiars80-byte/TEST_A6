//---------------------------------------------------------------------------

#ifndef dm_FDCH
#define dm_FDCH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <DateUtils.hpp>

//---------------------------------------------------------------------------
class TTimeCheck
{
	private:
		TDateTime settime;
		double delay;
	public:
        TTimeCheck() { delay = 0; settime = Now(); };
		bool Check(){ return (MilliSecondOfTheDay(Now() - settime) > delay) ? true : false; };
		void Set(double time) { settime = Now(); delay = time;};
};

struct _FDC_DATA
{
	String EQP_IO;      //(9111) EQP_IO_SEND

 	String STG_LOAD_TIME;
	String STG_UNLOAD_TIME;
	String STG_PREALINE_TIME;
	String STG_SHUTTER_OC_TIME;
	String FL_GRP_SEARCH_OFFSET_X;
	String FL_GRP_SEARCH_OFFSET_Y;
	String FR_GRP_SEARCH_OFFSET_X;
	String FR_GRP_SEARCH_OFFSET_Y;
	String RL_GRP_SEARCH_OFFSET_X;
	String RL_GRP_SEARCH_OFFSET_Y;
	String RR_GRP_SEARCH_OFFSET_X;
	String RR_GRP_SEARCH_OFFSET_Y;
	String LIN_F_SPD;
	String LIN_R_SPD;
	String LIN_FL_POS_X;
	String LIN_FR_POS_X;
	String LIN_F_POS_Y;
	String LIN_RL_POS_X;
	String LIN_RR_POS_X;
	String LIN_R_POS_Y;
	String LIN_FLX_FOLLOW;
	String LIN_FRX_FOLLOW;
	String LIN_FLY_FOLLOW;
	String LIN_FRY_FOLLOW;
	String LIN_RLX_FOLLOW;
	String LIN_RRX_FOLLOW;
	String LIN_RLY_FOLLOW;
	String LIN_RRY_FOLLOW;

	int LIN_FOLLOW_CNT;
	//---------------------------------------------------------------------
	// JJangse 14.03.05 : FDC관련 Tester쪽 Data Upload건 (변경)
	// JJangse 14.02.17 : FDC 관련 작업1
	int TESTER_CNT;
//	String TESTER_ITEM[3][3];
//	String TESTER_VALUE[3][3];
	String TESTER_ITEM[8][6];
	String TESTER_VALUE[8][6];
	String TESTER_VERSION;
	//jeonjaehoon 20170714 : Tester FTP Upload fail 시 FDC로 보고(김경수대리요청)
	String TESTER_FDC_UPLOAD_SUCC;
	//---------------------------------------------------------------------

	//NONE,RUN,FIN,ERR
	String AUTOSEQ_CHART[20];        // JJangse 13.02.25 : Auto Sequence Chart관련 작업
	String AUTOSEQ_SUBCHART[20][20]; // JJangse 13.02.25 : Auto Sequence Chart관련 작업

	String LIFT_UP_TIME;	//jeonjaehoon 20161014 : FDC 관련 작업(liftpin up/down 시간 추가 - 유지훈S 요청)
	String LIFT_DOWN_TIME;	//jeonjaehoon 20161014 : FDC 관련 작업(liftpin up/down 시간 추가 - 유지훈S 요청)
	String LIFT_MID1_POS_TIME; //jeonjaehoon 20161109 : FDC 관련 작업(liftpin mid pos 시간 추가 - 유지훈S 요청)
	String LIFT_MID1_DELAY_TIME; //jeonjaehoon 20161109 : FDC 관련 작업(liftpin mid pos 시간 추가 - 유지훈S 요청)

	String DcolAlarm;

	String AccuraData[12];

};

class TdmFDC : public TDataModule
{
__published:	// IDE-managed Components
	void __fastcall DataModuleDestroy(TObject *Sender);

private:	// User declarations
	TThreadList	* LstFDC;
	TTimer		* tmrFDC;
	TFileStream	* FDC_FStream;

	String EqpIOReportStateOld;

	String m_sFDCValue;

	int EQPIOReportExceptionCount;

	struct _FDCData
	{
		String Number;		// FDC 갯수
		String ID;			// FDC ID
		String Name;		// FDC Name
		String Value;		// FDC 값
		String LowRange;	// FDC 값의 범위
		String HighRange;
		String Count;		// FDC 범위 초과 횟수
		String Enable;		// FDC Viewer Enable

		_FDCData()
		{
			Number  	= "";
			ID			= "";
			Name		= "";
			Value		= "";
			LowRange	= "";
			HighRange	= "";
			Count		= "";
			Enable		= "";
		};
	};

private:	// User declarations
	void __fastcall tmrFDCTimer(TObject *Sender);

	void Separate_Value(String Msg);
	void SetValue(String sList);

	void SV_Report(String StateMsg);

public:		// User declarations
	DynamicArray<String> bufValue;
	TTimeCheck* EFU_TIME;

	DynamicArray<String> SV_bufValue;

public:		// User declarations
	__fastcall TdmFDC(TComponent* Owner);

	void __fastcall FDCReport();
	void __fastcall Load_FDCData();
	void __fastcall Save_FDCData();
	void ClearFDCData();
};
//---------------------------------------------------------------------------
extern _FDC_DATA FDC_DATA;
extern PACKAGE TdmFDC *dmFDC;
//---------------------------------------------------------------------------
#endif
