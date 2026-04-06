//---------------------------------------------------------------------------

#ifndef clsDevI7021H
#define clsDevI7021H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevI7021 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_I7021;
		AnsiString		  VALUE_I7021_V; // Voltage
		AnsiString		  VALUE_I7021_C; // Current

		E_COMM_STATUS TDevI7021::Get_Status(S_COMM_DATA *Data);
		void 		  TDevI7021::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevI7021::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevI7021();
		__fastcall ~TDevI7021();

		void __fastcall TDevI7021::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevI7021::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
