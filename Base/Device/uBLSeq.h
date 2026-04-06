//---------------------------------------------------------------------------

#ifndef uBLSeqH
#define uBLSeqH
//---------------------------------------------------------------------------
#include "clsDevice_Manager.h"
#include "uBLMea.h"
#include "AdvGrid.hpp"
//---------------------------------------------------------------------------

enum E_PID_STEP { STEP_NONE, STEP_UP, STEP_DOWN };

struct BLMap_Data
{
    double Nit;
    double Sensor;
    int    Bit;
};

struct S_MEA_VERICHK_DATA
{
	String BLNo;
	int Nit;
	int Mea;
	int Bit;
	int Sensor;
	int Power;
	String StableTime;
};

struct S_BLCAL_DATA
{
    String recipename;
	float nit;
	String gname;
	float posx;
	float posy;
	String pname;
	String ioname;
	float Index;
	float Theta;

	int   HeadID;

    float nposx;
	float nposy;
};

struct S_PID
{
	double SafeRange;
	double SafeTime;
	double PowerDelay;
	double OutTime;

	double Unit;
	double StepENG;
	double StartENG;
	double EndENG;

	double MinSafeENGRange;
	double MaxSafeENGRange;

	double MinSensorRnage;
	double MaxSensorRange;

	double TurningPoint_ENG[4];

	double HeadSensorOffset_1;
	double HeadSensorOffset_1_Small;
	double HeadSensorOffset_2;
	double HeadSensorOffset_2_Small;

	double T10HeadSensorOffset_1;
	double T10HeadSensorOffset_2;

	int    MinStepPower;
	int    MaxStepPower;
	int    StepPower;
	int    EndPower;
	int    StartPower;

	// Kevin add 2015.01.20 : B/L Safty Control
	int    PowerLevel;
	int    SafeCount;
};
//---------------------------------------------------------------------------

class TclsBLSeq
{
	// ReadInfo()에서 읽어들일 변수 선언
	private :

		void   SaveBitRangeData(String Type);
		void   ReadInfo();

		TIniFile* UniData;
		TStringList* UniMeaData;

	private :

		TCriticalSection 	*BLCR;

		int  m_HeadNum;

		bool m_Safty_Chk;

		E_RUN_MODE RUN_MODE;

		double m_NowENG;
		double m_RunSensor;

		int    m_StepPower;
		int    m_NowPower;

		int    m_NowBIT;

		int    PowerCount;

		int   m_SelectIllumi;

		E_PID_STEP NOW_STEP;
		E_PID_STEP PREV_STEP;

		S_BL_Data* BL_Data;
		TList* BL_DataList;
		TList* MapDataList_1;
		TList* MapDataList_2;
		TList* MeaVerichkData;

		TList* T10_MapDataList_1;
		TList* T10_MapDataList_2;

		S_BLCAL_DATA* BL_CALDATA;
		S_MEA_VERICHK_DATA* MEA_VERICHK_DATA;

		S_PID PID;

		String m_GroupName;
		String m_PadName;
		String m_RecipeName;
		String m_IOName;
		String m_PreIOName;

		int mBitChange;

		double TimeStamp_Mea;

		TStringList* SensorAvr;
		TStringList* EnergyAvr;
		double       Get_SersorAvr();
		double       Get_EnergyAvr();

		int m_SelectBLMEA;


	private :

		void _fastcall Calibration_Sequence(_JobData* JData);
		void _fastcall Measurement_Sequence(_JobData* JData);
		void _fastcall Make_MapData(_JobData* JData);

		void _fastcall BitRange_Search(_JobData* JData);
		void _fastcall BL_Stop(_JobData* JData);
		void _fastcall Point_Calibataion_SEQ(_JobData* JData);

		void _fastcall FL_MEA(_JobData* JData);
		void _fastcall FR_MEA(_JobData* JData);
		void _fastcall RL_MEA(_JobData* JData);
		void _fastcall RR_MEA(_JobData* JData);

		void _fastcall FL_MEASTOP(_JobData* JData);
		void _fastcall FR_MEASTOP(_JobData* JData);
		void _fastcall RL_MEASTOP(_JobData* JData);
		void _fastcall RR_MEASTOP(_JobData* JData);

		void _fastcall BLMEA_VERIFICATION(_JobData* JData);
		void _fastcall BLMEA_UniformityTest(_JobData* JData);

		void   Get_Power(String TYPE);
		double Get_StepENG();

		void        Add_Data(S_BL_Data* tmpData);
		S_BL_Data*  Get_Data(int Index);
		void        Init_Data(); // Kevin Fix 2015.01.05 : B/L Calibration memory leak fix

		bool   Get_MID_ENGData(double SetENG);

		double Get_Real_ENG();
		double ConvertRealENG(double ENG);

		String Get_ProcessState();

		void   File_Save();
		void   PointCal_Save();
		double Get_RealMapData(double Value, int Bit);

		double Get_IllumiRealMapData(double Value, int Bit);	//jeonjaehoon 20200310 : illuminance meter insert

		bool   MapDataLoad();
		void   MapDataSave();
		void   MapDataInit();

		//jeonjaehoon 20200310 : illuminance meter insert
		bool   IllumiMapDataLoad();
		void   IllumiMapDataInit();

		void   VeriChkInit();
		void   MeaVeriDataSave(int io);
		void   UniformityDataSave(String BLNo);

		bool   Get_TargetMapData(double Nit);
		int    m_CalIndex;
		int    m_UniIndex;
		int    m_UniMax;


	public :

		__fastcall TclsBLSeq();
		__fastcall ~TclsBLSeq();

		TList* BLCalDataList;
		void BLCalDataInit();

		TclsBLMea* BL_MEA[MAX_BL];

		void *BLCalGrid;
		TAdvStringGrid *adsBLCal;

		void AllOffIO();
		void HeadIOOff(int headnum);

		void InitBLBoard(); // Kevin Add 2015.10.21 : BL Board Init

		__property double NOW_ENG     = { read = m_NowENG     , write = m_NowENG     };
		__property int    NOW_BIT	  = { read = m_NowBIT	  , write = m_NowBIT	 };
		__property String RECIPE_NAME = { read = m_RecipeName , write = m_RecipeName };
		__property String GROUP_NAME  = { read = m_GroupName  , write = m_GroupName  };
		__property String PAD_NAME    = { read = m_PadName    , write = m_PadName    };
		__property double REAL_ENG    = { read = Get_Real_ENG };

		__property double MAP_DATA[double][int]     = { read = Get_RealMapData       };
		__property double T10_MAP_DATA[double][int] = { read = Get_IllumiRealMapData };

		__property double START_ENG  = { read = PID.StartENG };
		__property double END_ENG    = { read = PID.EndENG   };
		__property String IO_NAME    = { read = m_IOName  , write = m_IOName  };
		__property int    HEAD_ID    = { read = m_HeadNum , write = m_HeadNum };

		__property E_RUN_MODE  MODE  = { read = RUN_MODE     };

		__property String PROCESS_STATE = { read = Get_ProcessState };

		__property int    SELECT_MEA = { read = m_SelectBLMEA , write = m_SelectBLMEA};
		__property int    SELECT_ILLLU = { read = m_SelectIllumi , write = m_SelectIllumi};



};
//---------------------------------------------------------------------------
extern TclsBLSeq* BLSeq;
#endif
