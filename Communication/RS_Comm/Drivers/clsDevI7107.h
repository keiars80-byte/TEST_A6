//---------------------------------------------------------------------------

#ifndef clsDevI7107H
#define clsDevI7107H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"

//---------------------------------------------------------------------------
class TDevI7107 : public TRS232_Device
{
	private :
		E_COMM_STATUS STATUS_I7107[10][8];
		AnsiString	  VALUE_I7107_V[10][8]; // Voltage

		E_COMM_STATUS Get_Status(S_COMM_DATA *Data);
		void 		  Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevI7107();
		__fastcall ~TDevI7107();

		void __fastcall MakeMsg(S_COMM_DATA *Data);
		bool __fastcall AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
