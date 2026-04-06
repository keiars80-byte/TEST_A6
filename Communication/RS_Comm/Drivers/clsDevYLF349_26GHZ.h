//---------------------------------------------------------------------------

#ifndef clsDevYLF349_26GHZH
#define clsDevYLF349_26GHZH

#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevYLF349_26GHZ : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_YLF349;
		AnsiString		  VALUE_YLF349; // Voltage
		AnsiString        VALUE_IDN;
		AnsiString        VALUE_STANDBY;
		AnsiString        VALUE_CURR;
		AnsiString        VALUE_ACURR;
		AnsiString        VALUE_PRF;
		AnsiString        VALUE_CNTS;
		AnsiString        VALUE_ONOFF;

		AnsiString        VALUE_PCUR;
        AnsiString        VALUE_APCUR;
		AnsiString        VALUE_MAXC;
		AnsiString        VALUE_SET_TEMP;
		AnsiString        VALUE_READ_TEMP;
		AnsiString        VALUE_SET_SHG_TEMP;
		AnsiString        VALUE_READ_SHG_TEMP;
		AnsiString        VALUE_SET_THG_TEMP;
		AnsiString        VALUE_READ_THG_TEMP;
		AnsiString        VALUE_PENER;
		AnsiString        VALUE_READ_SLEEP_MODE;
		AnsiString        VALUE_READ_PENER;
        AnsiString        VALUE_READ_BAS_TEMP;

		E_COMM_STATUS Get_Status(S_COMM_DATA *Data);
		void 		  Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevYLF349_26GHZ();
		__fastcall ~TDevYLF349_26GHZ();

		void __fastcall TDevYLF349_26GHZ::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevYLF349_26GHZ::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};

#endif
