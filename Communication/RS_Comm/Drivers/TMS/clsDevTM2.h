//---------------------------------------------------------------------------

#ifndef clsDevTM2H
#define clsDevTM2H
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
#include "clsTMSTableMng.h"
#include "SyncObjs.hpp"             // Critical Section 사용하기위한 Header
//---------------------------------------------------------------------------

struct S_TMS_VALUE
{
	AnsiString PName;
	AnsiString Value;
	AnsiString Address;  // TM2의 파라미터의 레지스터 주소
};

struct S_DATA_STORAGE
{
	int Addr;
	int Chan;
	E_COMM_STATUS Status;
	std::vector<S_TMS_VALUE*> Value;
};

class TDevTM2 : public TRS232_Device
{
	private :
		E_COMM_STATUS TDevTM2::Get_Status(S_COMM_DATA *Data);
		void 		  TDevTM2::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevTM2::Get_Value (S_COMM_DATA *Data);
		void          TDevTM2::Set_Value (S_COMM_DATA *Data, String Value);

		void Set_Value( S_COMM_DATA *Data, int Addr, AnsiString Value);

		unsigned short CRC16(unsigned char *pushMsg, int usDataLen);
		bool CRCCheck(AnsiString tmpBuff);
		bool CRCCheck(int size, AnsiString msg);
		int	SizeCheck(AnsiString msg);

		void TDevTM2::Create(S_COMM_DATA *Data);
		void Init(S_COMM_DATA *Data);

		AnsiString MakeFunc(AnsiString addr);
		AnsiString MakeFunc(AnsiString addr, AnsiString value);

		std::vector<S_DATA_STORAGE*> mv_Data_Storage;
		TTmsMaptableMng* TMSMT_MNG;

		void DataAnalysis(S_COMM_DATA* ComData, AnsiString Address, AnsiString Function, AnsiString Byte, AnsiString Data);
		bool ExceptionCheck(int func, int startaddr);		
		S_TMS_MAPTABLE __fastcall Get_MapData(S_COMM_DATA* Data);

	public :
		__fastcall TDevTM2();
		__fastcall ~TDevTM2();

		void __fastcall TDevTM2::MakeMsg(S_COMM_DATA *ComData);
		bool __fastcall TDevTM2::AnalysisMsg(S_COMM_DATA *ComData, AnsiString RecvMsg);

		__property String         VALUE[S_COMM_DATA*] 	 = { read = Get_Value   };
		__property S_TMS_MAPTABLE MAP_DATA[S_COMM_DATA*] = { read = Get_MapData };
};
//---------------------------------------------------------------------------
#endif
