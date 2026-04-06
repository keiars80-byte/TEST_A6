//---------------------------------------------------------------------------

#ifndef clsDevTGW10H
#define clsDevTGW10H


#include "clsRS232_Device.h"

//---------------------------------------------------------------------------
class TDevTGW10 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_TGW10;
		AnsiString	  VALUE_TGW10[10];

		E_COMM_STATUS TDevTGW10::Get_Status(S_COMM_DATA *Data);
		void 		  TDevTGW10::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevTGW10::Get_Value(S_COMM_DATA *Data);
		WORD  CRC16 (const BYTE *nData, WORD wLength) ;

	public :
		__fastcall TDevTGW10();
		__fastcall ~TDevTGW10();

		void __fastcall TDevTGW10::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevTGW10::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------

#endif
