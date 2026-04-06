//---------------------------------------------------------------------------

#ifndef clsDevCI_MCV100H
#define clsDevCI_MCV100H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"

class TDevCI_MCV100 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_CI_MCV100;
		String		  VALUE_CODE;
		String        VALUE_READ_STATUS;

		E_COMM_STATUS TDevCI_MCV100::Get_Status(S_COMM_DATA *Data);
		void 		  TDevCI_MCV100::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevCI_MCV100::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevCI_MCV100();
		__fastcall ~TDevCI_MCV100();

		void __fastcall TDevCI_MCV100::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevCI_MCV100::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};

#endif

