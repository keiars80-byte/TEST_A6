//---------------------------------------------------------------------------

#ifndef clsDevBX8H
#define clsDevBX8H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevBX8 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_BX8[100];
		
		String		  VALUE_BX8_PV[100];
		String		  VALUE_BX8_SV[100];
		String		  VALUE_BX8_MVOUT[100];
		String		  VALUE_BX8_PID[100];
		String        VALUE_BX8_O_TYPE[100];

		String        TEMP_RX[50];

		E_COMM_STATUS TDevBX8::Get_Status(S_COMM_DATA *Data);
		void 		  TDevBX8::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevBX8::Get_Value(S_COMM_DATA *Data);

		AnsiString    DecToCommand(float Temp);  // 10진수를 16진수로 변형후 통신 Protocol에 맞게 변형하여 Return

	public :
		__fastcall TDevBX8();
		__fastcall ~TDevBX8();

		void __fastcall TDevBX8::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevBX8::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
