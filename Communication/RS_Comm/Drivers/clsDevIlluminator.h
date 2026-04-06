//---------------------------------------------------------------------------

#ifndef clsDevIlluminatorH
#define clsDevIlluminatorH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevIlluminator : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_Illuminator;
		String		  VALUE_Illuminator;
    	String		  ONOFF_Illuminator;

		E_COMM_STATUS TDevIlluminator::Get_Status(S_COMM_DATA *Data);
		void 		  TDevIlluminator::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevIlluminator::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevIlluminator();
		__fastcall ~TDevIlluminator();

		void __fastcall TDevIlluminator::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevIlluminator::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
