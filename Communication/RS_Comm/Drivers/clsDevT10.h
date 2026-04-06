//---------------------------------------------------------------------------

#ifndef clsDevT10H
#define clsDevT10H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevT10 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_T10;
		AnsiString		  VALUE_T10;

		E_COMM_STATUS TDevT10::Get_Status(S_COMM_DATA *Data);
		void 		  TDevT10::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevT10::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevT10();
		__fastcall ~TDevT10();

		void __fastcall TDevT10::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevT10::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
