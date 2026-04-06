//---------------------------------------------------------------------------

#ifndef clsDevESS6008H
#define clsDevESS6008H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"

//---------------------------------------------------------------------------

class TDevESS6008 : public TRS232_Device
{
	private :

//		std::vector <S_YLC_DATA_STORAGE*> mv_Data_Storage;

//		void TDevESS6008::Create(S_COMM_DATA *Data);
		void Init(S_COMM_DATA *Data);

		E_COMM_STATUS 	STATUS_ESS6008;

		double 		  	ESS6008_VOLT;
		double 			ESS6008_INTERVAL;
		int 			ESS6008_COUNT;

		E_COMM_STATUS TDevESS6008::Get_Status(S_COMM_DATA *Data);
		void 		  TDevESS6008::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevESS6008::Get_Value (S_COMM_DATA *Data);

	public :
		__fastcall TDevESS6008();
		__fastcall ~TDevESS6008();

		void __fastcall TDevESS6008::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevESS6008::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
