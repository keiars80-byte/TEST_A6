//---------------------------------------------------------------------------

#ifndef clsDevTES1307H
#define clsDevTES1307H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevTES1307 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_TES1307;
		AnsiString		  VALUE_PV_T1;
		AnsiString        VALUE_PV_T2;

		E_COMM_STATUS TDevTES1307::Get_Status(S_COMM_DATA *Data);
		void 		  TDevTES1307::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevTES1307::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevTES1307();
		__fastcall ~TDevTES1307();

		void __fastcall TDevTES1307::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevTES1307::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
