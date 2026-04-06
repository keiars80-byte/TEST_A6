//---------------------------------------------------------------------------

#ifndef clsDevODAH
#define clsDevODAH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevODA : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_ODA;
		AnsiString		  VALUE_ODA_V; // Voltage
		AnsiString		  VALUE_ODA_C; // Current
		AnsiString		  VALUE_ODA_S; // State(On or Off)

		E_COMM_STATUS TDevODA::Get_Status(S_COMM_DATA *Data);
		void 		  TDevODA::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevODA::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevODA();
		__fastcall ~TDevODA();

		void __fastcall TDevODA::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevODA::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
