
#ifndef clsDevPA10041H
#define clsDevPA10041H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"

//---------------------------------------------------------------------------

struct S_PA1004_VALUE
{
	String CmdName;
	String Value;
};

struct S_PA1004_DATA_STORAGE
{
	int Addr;
	E_COMM_STATUS Status;
	std::vector<S_PA1004_VALUE*> Value;
};

class TDevPA10041 : public TRS232_Device
{
	private :

		std::vector <S_PA1004_DATA_STORAGE*> mv_Data_Storage;
//		E_COMM_STATUS TDevPA10041::Get_Status(S_COMM_DATA *Data);
//		void 		  TDevPA10041::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  Get_Value(S_COMM_DATA *Data);
		void          Set_Value (S_COMM_DATA *Data, String Value);

		std::vector<int> Calculate16BitValues(AnsiString byteString);

	public :
		__fastcall TDevPA10041();
		__fastcall ~TDevPA10041();

		void __fastcall MakeMsg(S_COMM_DATA *Data);
		bool __fastcall AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
