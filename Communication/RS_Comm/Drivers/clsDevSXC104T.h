//---------------------------------------------------------------------------

#ifndef clsDevSXC104TH
#define clsDevSXC104TH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"

struct S_SXC104T_VALUE
{
	String Connect[10];
	String OverTime[10];
	String Alarm[10];
	String RunTime[10];
	String IONSTATE[10];
	String CntInterlockState;
	String CntRemoteState;
	String CntPowState;
	String CntAlarmState;
	String CntRunState;
};

class TDevSXC104T : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_SXC104T;

		DynamicArray<S_SXC104T_VALUE> VALUE_SXC104T;

		E_COMM_STATUS TDevSXC104T::Get_Status(S_COMM_DATA *Data);
		void 		  TDevSXC104T::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevSXC104T::Get_Value(S_COMM_DATA *Data);
		int MaxCount;
		TDateTime IONSTATE_Rev[5];
		int       IONSTATE_Check[5];
		bool      IonComState[5];
		void Init();
	public :
		__fastcall TDevSXC104T();
		__fastcall ~TDevSXC104T();

		void __fastcall TDevSXC104T::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevSXC104T::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};

#endif
