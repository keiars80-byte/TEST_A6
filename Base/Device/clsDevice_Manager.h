//---------------------------------------------------------------------------

#ifndef clsDevice_ManagerH
#define clsDevice_ManagerH
//---------------------------------------------------------------------------

#include "uJobDataList.h"

#define MAX_BL 1
#define MAX_BL_IO_NUM 1
#define MAX_BL_MEA 1
#define MAX_TC -1
#define MAX_TL 4
#define MAX_HC 4
#define MAX_VCR 1
#define MAX_I7107 1
#define MAX_KM50_C 0
#define MAX_TGW10 4	// JJangse 2018.07.12 : TGW Add
#define MAX_G9SP 1 //Shinbh 20200717	:	[add] PLC MAP History
#define MAX_EFU 1  //Shinbh 20200717	:	[add] EFU COMM
#define MAX_IONIZER 3
#define MAX_TEMPHUMI 4
#define MAX_ESD 1
#define MAX_ION 3

enum E_RUN_MODE { RUN_NONE, RUN_CAL, RUN_MEA, RUN_STOP };

//---------------------------------------------------------------------------
class TclsDevManager
{
	private :

		void CreateDevice();
		void DeleteDevice();

		void __fastcall ALWAYS_COMM_LIGHT(_JobData* JData);
		void __fastcall ALWAYS_COMM_THERMAL(_JobData* JData);
		void __fastcall ALWAYS_COMM_UTILITY(_JobData* JData);
		void __fastcall ALWAYS_COMM_TGW(_JobData* JData);
		void __fastcall ALWAYS_COMM_G9SP(_JobData* JData);      //Shinbh 20200717	:	[add] PLC MAP History
		void __fastcall ALWAYS_COMM_EFU(_JobData* JData);       //Shinbh 20200717	:	[add] EFU COMM
		void __fastcall ALWAYS_COMM_ION(_JobData* JData);
		void __fastcall ALWAYS_COMM_TEMPHUMI(_JobData* JData);
		void __fastcall ALWAYS_COMM_ESD(_JobData* JData);


	public :
		__fastcall TclsDevManager();
		__fastcall ~TclsDevManager();


};
//---------------------------------------------------------------------------
extern TclsDevManager* DEVICE_MNG;
//---------------------------------------------------------------------------
#endif
