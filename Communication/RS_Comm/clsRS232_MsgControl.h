//---------------------------------------------------------------------------

#ifndef clsRS232_MsgControlH
#define clsRS232_MsgControlH
//---------------------------------------------------------------------------

#include "u_RS232.h"
#include "clsRS232_Device.h"


#include "clsDevD3298F.h"
#include "clsDevT10.h"
#include "clsDevTM2.h"
#include "clsDevTES1307.h"
#include "clsDevYLC_101.h"
#include "clsDevDCMotor.h"
#include "clsDevCI_MCV100.h"
#include "clsDevI7107.h"
#include "clsDevKM50_C.h"
#include "clsDevTGW10.h"	// JJangse 2018.07.12 : TGW Add
#include "clsDevLV32.h"		//Shinbh 20200717	:	[add] EFU COMM
//#include "clsLV32.h"
#include "clsDevVSC108E.h"
#include "clsDevMLD4.h"
#include "clsDevESS6008.h"
#include "clsDevNEOS.h"
#include "clsDevPA10041.h"
#include "clsDevSXC104T.h"
#include "clsDevT10.h"
//---------------------------------------------------------------------------
class TRS232_MsgCtl
{
	private :

		TDevD3298F    *DevD3298F;
		TDevTES1307   *DevTES1307;
		TDevTM2       *DevTM2;
		TDevYLC_101   *DevYLC_101;
		TDevDCMotor   *DevDCMotor;
		TDevCI_MCV100 *DevCI_MCV100;
		TDevI7107     *DevI7107;
		TDevKM50C     *DevKM50C;
		TDevTGW10     *DevTGW10;		// JJangse 2018.07.12 : TGW Add
		TDevLV32	  *DevLV32;		//Shinbh 20200717	:	[add] EFU COMM
		TDevVSC108E   *DevVSC108E;
		TDevMLD4	  *DevMLD4;
		TDevPA10041   *DevPA10041;
		TDevNEOS	  *DevNEOS;
		TDevESS6008   *DevESS6008;
		TDevSXC104T   *DevSXC104T;
		TDevT10		  *DevT10;


	private :

		E_COMM_STATUS __fastcall GetStatus(S_COMM_DATA *Data);
		void          __fastcall SetStatus(S_COMM_DATA *Data, E_COMM_STATUS Status);

		String 		  __fastcall GetValue(S_COMM_DATA *Data);

		TList         *ComDevList;
		TRS232_Device* __fastcall FindDevice(AnsiString Name);
		void __fastcall AddDevice(TRS232_Device* tmp);

	public :
		__fastcall TRS232_MsgCtl();
		__fastcall ~TRS232_MsgCtl();

		void __fastcall GetMsg(S_COMM_DATA *Data);
		bool __fastcall ReceiveMsg(S_COMM_DATA *Data, const AnsiString RecvMsg);

		__property String        Value[S_COMM_DATA*]  = { read = GetValue };
		__property E_COMM_STATUS Status[S_COMM_DATA*] = { read = GetStatus, write = SetStatus };


};
//---------------------------------------------------------------------------
#endif
