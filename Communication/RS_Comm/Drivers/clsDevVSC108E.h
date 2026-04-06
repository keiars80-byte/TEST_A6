//---------------------------------------------------------------------------

#ifndef clsDevVSC108EH
#define clsDevVSC108EH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"

struct S_VSC108E_VALUE
{
	String Connect[10];
	String OverTime[10];
	String Alarm[10];
	String RunTime[10];
	String IONSTATE[10];
};

class TDevVSC108E : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_VSC108E;

		DynamicArray<S_VSC108E_VALUE> VALUE_VSC108E;

		E_COMM_STATUS TDevVSC108E::Get_Status(S_COMM_DATA *Data);
		void 		  TDevVSC108E::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevVSC108E::Get_Value(S_COMM_DATA *Data);
		int MaxID;
		int MaxCount;
		TDateTime IONSTATE_Rev[5];
		int       IONSTATE_Check[5];
		bool      IonComState[5];
		void Init();
	public :
		__fastcall TDevVSC108E();
		__fastcall ~TDevVSC108E();

		void __fastcall TDevVSC108E::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevVSC108E::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};

#endif
