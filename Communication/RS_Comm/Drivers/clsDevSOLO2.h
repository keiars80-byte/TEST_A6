//---------------------------------------------------------------------------

#ifndef clsDevSOLO2H
#define clsDevSOLO2H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevSOLO2 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_SOLO2;
		AnsiString		  VALUE_SOLO2;
		AnsiString        VALUE_SOLO2_WL;

		E_COMM_STATUS TDevSOLO2::Get_Status(S_COMM_DATA *Data);
		void 		  TDevSOLO2::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevSOLO2::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevSOLO2();
		__fastcall ~TDevSOLO2();

		void __fastcall TDevSOLO2::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevSOLO2::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
