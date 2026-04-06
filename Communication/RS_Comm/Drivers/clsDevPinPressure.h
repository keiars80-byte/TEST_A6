//---------------------------------------------------------------------------

#ifndef clsDevPinPressureH
#define clsDevPinPressureH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"


//---------------------------------------------------------------------------


class TDevPinPressure : public TRS232_Device
{
	private :
		String m_PressureValue;
		E_COMM_STATUS STATUS_PinPressure[2][1];
		AnsiString	  VALUE_PinPressure_V[2][1]; // Voltage


		E_COMM_STATUS TDevPinPressure::Get_Status(S_COMM_DATA *Data);
		void 		  TDevPinPressure::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String        TDevPinPressure::Get_Value(S_COMM_DATA *Data);
		AnsiString m_strTemp;
	public :

		__fastcall TDevPinPressure();
		__fastcall ~TDevPinPressure();

		void __fastcall TDevPinPressure::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevPinPressure::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);

};

//---------------------------------------------------------------------------
#endif
