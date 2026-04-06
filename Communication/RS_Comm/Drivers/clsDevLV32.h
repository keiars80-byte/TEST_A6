//---------------------------------------------------------------------------

#ifndef clsDevLV32H
#define clsDevLV32H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
#include <IniFiles.hpp>
struct LV32_ALARM
{
	//1 정상. 0 알람
	bool Comm;

	//1 알람. 0 정상.
	bool Motor;
	bool OverCurrent;
	bool PowerOff;

	//1 Local, 0 Remote
	bool Remote;
};

struct LV32_VALUE
{
	String PV;
	String SV;

	LV32_ALARM Alarm;
};

class TDevLV32 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_LV32;
		DynamicArray<LV32_VALUE> VALUE_LV32;

		E_COMM_STATUS TDevLV32::Get_Status(S_COMM_DATA *Data);
		void 		  TDevLV32::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevLV32::Get_Value(S_COMM_DATA *Data);
    	int MaxCount;

		void Init();

		int OldPV;

	public :
		__fastcall TDevLV32();
		__fastcall ~TDevLV32();

		void __fastcall TDevLV32::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevLV32::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
