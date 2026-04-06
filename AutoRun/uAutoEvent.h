//---------------------------------------------------------------------------

#ifndef uAutoEventH
#define uAutoEventH
//---------------------------------------------------------------------------
#include "uJobDataList.h"
#include "uHWEngineObject.h"
#define SHUTTER_OK 	0x01
#define LIFT_OK 	0x02
#define GLASS_OK    0x04
#define STAGE_OK	0x08
#define ALL_OK		0x0f
#define INTERLOCK_OK 0x0B
struct S_EQP_STATE
{
	_IOOnOff ioShutterOn;
	bool     bLiftUp;
	bool     bLinearLoadingPosSafty;
	bool     bStageSafty;
};
//---------------------------------------------------------------------------

struct S_UTILDATA
{
	String Name;
	float *Value;
};

class _AutoEvent
{

private :
	S_EQP_STATE s_Now_EQP_STATE;
	S_EQP_STATE s_Old_EQP_STATE;

	bool mIndexPIOManualControl;

	bool Flag_IFStateChange;  // Kevin add report EQP Status to CIM

	int m_iLampCount[3];
    int m_iEqpStatus;
	int m_iEqpStatusOld;
private :
	void __fastcall ReportEQPStatusToCIM(_JobData *Data);  // Kevin add report EQP Status to CIM

	void __fastcall TowerLampEvent(_JobData *Data);

	TDate       CurDate;

	double mFormerCheckTime;
	int  miCheckInterval;

	void __fastcall ManageEnergyData(_JobData *Data);
	void __fastcall X_Ray_Ionizer_Interlock(_JobData *Data);
	void CheckRecordPath();
	void ReadEnergyDataConfigFile();
	void MakeRecordFile();
	void SaveRecordData();
	void GetUtilityItemValue(String sItemName, float** value);

	String MakeSVIDData();

	void SetIO(String sIOName, bool bSET);

public :

	// Kevin 2017.01.16 : Energy Data Management
	TCriticalSection *mpCR;
	//TStringList *UtilityList;
	DynamicArray<S_UTILDATA> UtilData;

	DynamicArray<String> FDCValue;

public :
	__fastcall _AutoEvent();
	__fastcall ~_AutoEvent();


	void InitEQP_STATE();
	void __fastcall ReportSVData(_JobData *Data);
	void __fastcall PIO_Watch(_JobData *Data);

    String m_sEQParameter;
	bool PIOTest; // Kevin PIO Test

	void SetEQPStatus(int iState, bool bOnOff);
	void __fastcall ReportFDCData(_JobData *Data);

	__property int LAMP_COUNT_YELLOW = { read = m_iLampCount[0] };
	__property int LAMP_COUNT_GREEN  = { read = m_iLampCount[1] };
	__property int LAMP_COUNT_RED 	 = { read = m_iLampCount[2] };

	__property String EQ_PARAM       = { read = m_sEQParameter, write=m_sEQParameter   };
	__property bool SET_IO[String]	 = { write = SetIO	};
};
//---------------------------------------------------------------------------
extern _AutoEvent *AutoEvent;
#endif
