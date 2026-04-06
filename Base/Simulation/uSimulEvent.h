//---------------------------------------------------------------------------

#ifndef uSimulEventH
#define uSimulEventH
//---------------------------------------------------------------------------

#include "uHWEngineObject.h"
#include "uJobDataList.h"
//---------------------------------------------------------------------------

class TCylinderSensor
{
private :
	String CylinderSeneorName;

	bool   ChangeFlag;
	int    Delay;
	double tmTimeStamp;

	String   OnSolName;
	String   OffSolName;


public :
	__fastcall TCylinderSensor(String sCylSensorName, int iDelay, String sOnSolName, String sOffSolName);
	__fastcall ~TCylinderSensor();

	void __fastcall CylinderSensorEvent();


};
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
class TSimulEvent
{
private:
	TThreadList* CylSensorList;


private:
	void InitCylSensorList();
	void AddCylSensor(String sCylSensorName, int iDelay, String sOnSolName, String sOffSolName);

	void __fastcall SensorEvent_HeadSafty();
	// Loading / Unloading 시 Gantry 위치 확인(안전) 센서
	void __fastcall SensorEvent_RearGantry();

	void __fastcall SensorEvent_StageAngle();

	void __fastcall SensorEvent_AutoMode();

	void __fastcall SensorEvent_Lift();

	// Cylinder
	void __fastcall CylinderEvent();

	void __fastcall EventCheck(_JobData* Data);

	void __fastcall SetIO(String sIOName, bool bSet);

public:
	__fastcall TSimulEvent();
	__fastcall ~TSimulEvent();

	void __fastcall SetPowerSaftyIOOn();
	void __fastcall SetPowerSaftyIOOff();

	void __fastcall SetLoaderSaftyIOOn();
	void __fastcall SetLoaderSaftyIOOff();

	__property bool SET_IO[String] = { write = SetIO };

};
//---------------------------------------------------------------------------
extern TSimulEvent* SimulEvent;
#endif
