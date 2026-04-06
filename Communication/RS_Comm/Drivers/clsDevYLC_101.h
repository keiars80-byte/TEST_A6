//---------------------------------------------------------------------------

#ifndef clsDevYLC_101H
#define clsDevYLC_101H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------

struct S_YLC_VALUE
{
	String CmdName;
	String Value;
};

struct S_YLC_DATA_STORAGE
{
	int Addr;
	E_COMM_STATUS Status;
	std::vector<S_YLC_VALUE*> Value;
};

class TDevYLC_101 : public TRS232_Device
{
	private :

		std::vector <S_YLC_DATA_STORAGE*> mv_Data_Storage;

		void TDevYLC_101::Create(S_COMM_DATA *Data);
		void Init(S_COMM_DATA *Data);

		E_COMM_STATUS TDevYLC_101::Get_Status(S_COMM_DATA *Data);
		void 		  TDevYLC_101::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevYLC_101::Get_Value (S_COMM_DATA *Data);
		void          TDevYLC_101::Set_Value (S_COMM_DATA *Data, String Value);

		AnsiString    HexToDec(AnsiString Value);
		AnsiString    HexToDecComp(AnsiString Value);
		void          ScanDataSaveToFile(int Addr, String Power, String Bit, String Sensor);
		void          InitScanDataFile(int Addr);

	public :
		__fastcall TDevYLC_101();
		__fastcall ~TDevYLC_101();

		void __fastcall TDevYLC_101::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevYLC_101::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
