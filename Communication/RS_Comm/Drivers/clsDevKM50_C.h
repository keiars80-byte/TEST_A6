//---------------------------------------------------------------------------

#ifndef clsDevKM50_CH
#define clsDevKM50_CH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"

struct _S_KM50_C_Command_Format
{
	char 	   	STX		 	   ;
	AnsiString 	NodeNum	 	   ;
	AnsiString 	SubAddr	 	   ;
	AnsiString 	ServiceID	   ;
	AnsiString  MRC      	   ;
	AnsiString  SRC      	   ;
	AnsiString  VariableType   ;
	AnsiString  ReadStartAddrs ;
	AnsiString  BitPosition	   ;
	AnsiString  NumberOfElement;
	char 		ETX		 	   ;
	char 		BCC		 	   ;
};


//---------------------------------------------------------------------------
class TDevKM50C : public TRS232_Device
{
	private :

		_S_KM50_C_Command_Format Command_Format;

		E_COMM_STATUS STATUS_KM50C[10][60];
		AnsiString	  VALUE_KM50C[10][60];

		E_COMM_STATUS TDevKM50C::Get_Status(S_COMM_DATA *Data);
		void 		  TDevKM50C::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevKM50C::Get_Value(S_COMM_DATA *Data);


	public :
		__fastcall TDevKM50C();
		__fastcall ~TDevKM50C();

		void __fastcall TDevKM50C::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevKM50C::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
