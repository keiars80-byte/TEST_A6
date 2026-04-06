//---------------------------------------------------------------------------

#ifndef uHWCommonH
#define uHWCommonH
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"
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

	bool FVisionPass;
	bool FGlassCheckPass;
	bool FCIMGlassSimulation;

	bool FTesterPass;
	bool FSmark;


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

	bool GetVisionPass();
	void SetVisionPass(bool VisionPass);

	bool GetGlassCheckPass();
	void SetGlassCheckPass(bool GlassCheckPass);

	bool GetCIMGlassSimulation();
	void SetCIMGlassSimulation(bool GlassSimulation);

	bool GetTesterPass();
	void SetTesterPass(bool TesterPass);

	bool GetSmark();
	void SetSmark(bool Smark);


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
	__property int  GlassPassType  = { read = GetGlassPassType 	, write = SetGlassPassType  };

	__property bool CIMGlassSimulation = { read = GetCIMGlassSimulation , write = SetCIMGlassSimulation };
	__property bool TesterPass	   = { read = GetTesterPass, write = SetTesterPass };
	__property bool Smark          = { read = GetSmark, write = SetSmark };


};
//---------------------------------------------------------------------------
extern THWCommon* HWCommon;
#endif
