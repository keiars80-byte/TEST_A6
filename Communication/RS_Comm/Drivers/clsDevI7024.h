//---------------------------------------------------------------------------

#ifndef clsDevI7024H
#define clsDevI7024H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevI7024 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_I7024[256][4];
		AnsiString		  VALUE_I7024_V[256][4]; // Voltage
		AnsiString		  VALUE_I7024_C[256][4]; // Current

		E_COMM_STATUS TDevI7024::Get_Status(S_COMM_DATA *Data);
		void 		  TDevI7024::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevI7024::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevI7024();
		__fastcall ~TDevI7024();

		void __fastcall TDevI7024::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevI7024::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
