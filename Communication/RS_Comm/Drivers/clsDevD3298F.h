//---------------------------------------------------------------------------

#ifndef clsDevD3298FH
#define clsDevD3298FH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevD3298F : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_D3298F;
		AnsiString		  VALUE_D3298F;

		E_COMM_STATUS TDevD3298F::Get_Status(S_COMM_DATA *Data);
		void 		  TDevD3298F::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevD3298F::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevD3298F();
		__fastcall ~TDevD3298F();

		void __fastcall TDevD3298F::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevD3298F::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
