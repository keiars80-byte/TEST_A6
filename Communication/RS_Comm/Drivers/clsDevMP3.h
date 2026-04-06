//---------------------------------------------------------------------------

#ifndef clsDevMP3H
#define clsDevMP3H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevMP3 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_MP3[100];
		AnsiString		  VALUE_MP3[100];

		E_COMM_STATUS TDevMP3::Get_Status(S_COMM_DATA *Data);
		void 		  TDevMP3::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevMP3::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevMP3();
		__fastcall ~TDevMP3();

		void __fastcall TDevMP3::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevMP3::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
