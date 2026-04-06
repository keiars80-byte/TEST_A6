//---------------------------------------------------------------------------

#ifndef clsDevLS100H
#define clsDevLS100H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevLS100 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_LS100;
		AnsiString		  VALUE_LS100;

		E_COMM_STATUS TDevLS100::Get_Status(S_COMM_DATA *Data);
		void 		  TDevLS100::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevLS100::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevLS100();
		__fastcall ~TDevLS100();

		void __fastcall TDevLS100::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevLS100::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
