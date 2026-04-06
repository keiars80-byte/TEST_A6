//---------------------------------------------------------------------------

#ifndef uHWCommonH
#define uHWCommonH
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"

#include "uDataObject.h"
//---------------------------------------------------------------------------
class THWCommon
{
private :
	TCriticalSection *CSection; // Critical Section

	bool FSimulation;
	bool FFastSimulation;  // Kevin 2014.11.21 : Fast Simulation
	bool FIOReset;
	int  FMaxColumn;
	bool FTXRXLogEnable;

	int  FBoardCnt;
	int  FBoard_1_Num;
	int  FBoard_2_Num;
	int  FBoard_3_Num;
	int  FBoard_4_Num;
	int  FBoard_5_Num;
	int  FBoard_6_Num;
	int  FBoard_7_Num;
	int  FBoard_8_Num;
	int  FBoard_9_Num;
	int  FBoard_10_Num;    //kog add 2019.5.3 : Board Type Add

	bool FVisionPass;
	bool FGlassCheckPass;
	bool FCIMGlassSimulation;

	bool FTesterPass;

	bool FGripPass;
	String FKindOfMotor; //cglim 20220829
	int FGlassPassType;

private :
	bool GetSimulation();
	void SetSimulation(bool SimulModeOnOff);

	// Kevin 2014.11.21 : Fast Simulation
	bool GetFastSimulation();
	void SetFastSimulation(bool FastSimulModeOnOff);

	bool GetIOReset();
	void SetIOReset(bool Reset);

	int  GetMaxColumn();
	void SetMaxColumn(int MaxColumn);

	bool GetTXRXLogEnable();
	void SetTXRXLogEnable(bool Enable);

	int  GetBoardCnt();
	int  GetBoard_1_Num();
	int  GetBoard_2_Num();
	int  GetBoard_3_Num();
	int  GetBoard_4_Num();
	int  GetBoard_5_Num();
	int  GetBoard_6_Num();
	int  GetBoard_7_Num();
	int  GetBoard_8_Num();
	int  GetBoard_9_Num();
	int  GetBoard_10_Num();             //kog add 2019.5.3 : Board Type Add

	bool GetVisionPass();
	void SetVisionPass(bool VisionPass);

	bool GetGlassCheckPass();
	void SetGlassCheckPass(bool GlassCheckPass);

	bool GetCIMGlassSimulation();
	void SetCIMGlassSimulation(bool GlassSimulation);

	bool GetTesterPass();
	void SetTesterPass(bool TesterPass);

	bool GetGripPass();
	void SetGripPass(bool GripPass);

	int GetGlassPassType();
	void SetGlassPassType(int GlassPassType);

public :
	__fastcall THWCommon();
	__fastcall ~THWCommon();

	void LoadSysInfo();
	void SaveSysInfo();

	void AddItem(TAdvStringGrid* adsGrid);    // Item 추가
	void InsertItem(TAdvStringGrid* adsGrid); // Item 삽입
	void DeleteItem(TAdvStringGrid* adsGrid); // Item 삭제

	__property bool Simulation     = { read = GetSimulation     , write = SetSimulation     };
	__property bool FastSimulation = { read = GetFastSimulation , write = SetFastSimulation };  // Kevin 2014.11.21 : Fast Simulation
	__property bool IOReset        = { read = GetIOReset 	    , write = SetIOReset        };
	__property int  MaxColumn      = { read = GetMaxColumn      , write = SetMaxColumn      };
	__property bool TXRXLogEnable  = { read = GetTXRXLogEnable  , write = SetTXRXLogEnable  };

	__property bool VisionPass     = { read = GetVisionPass     , write = SetVisionPass     };
	__property bool GlassCheckPass = { read = GetGlassCheckPass , write = SetGlassCheckPass };

	__property bool CIMGlassSimulation = { read = GetCIMGlassSimulation , write = SetCIMGlassSimulation };
	__property bool TesterPass	   = { read = GetTesterPass, write = SetTesterPass };
	__property bool GripPass	   = { read = GetGripPass, write = SetGripPass };
	__property int  GlassPassType  = { read = GetGlassPassType 	, write = SetGlassPassType  };

	__property int  BoardCnt  = { read = GetBoardCnt };
	__property int  Board_1_Num = { read = GetBoard_1_Num };    //kog add 2019.5.3
	__property int  Board_2_Num = { read = GetBoard_2_Num };    //kog add 2019.5.3
	__property int  Board_3_Num = { read = GetBoard_3_Num };    //kog add 2019.5.3
	__property int  Board_4_Num = { read = GetBoard_4_Num };    //kog add 2019.5.3
	__property int  Board_5_Num = { read = GetBoard_5_Num };    //kog add 2019.5.3
	__property int  Board_6_Num = { read = GetBoard_6_Num };    //kog add 2019.5.3
	__property int  Board_7_Num = { read = GetBoard_7_Num };    //kog add 2019.5.3
	__property int  Board_8_Num = { read = GetBoard_8_Num };    //kog add 2019.5.3
	__property int  Board_9_Num = { read = GetBoard_9_Num };    //kog add 2019.5.3
	__property int  Board_10_Num = { read = GetBoard_10_Num };    //kog add 2019.5.3 : Board Type Add
	__property String KindOfMotor  = { read = FKindOfMotor }; //cglim 20220829

};
//---------------------------------------------------------------------------
extern THWCommon* HWCommon;
#endif
