//---------------------------------------------------------------------------

#ifndef uComDeviceH
#define uComDeviceH
//---------------------------------------------------------------------------
#include "u_RS232.h"
#include "clsDevice_Manager.h"
#include "clsRS232_Manager.h"

class TclsComDev
{
protected :

//	TCriticalSection* CSection; 			 // Critical Section Component

    int Index;
	S_COMM_DATA *ComData_CTRL;   // 컨트롤러

public :
	__fastcall TclsComDev();
	__fastcall ~TclsComDev();

	S_CONTROLLER*  CTRL;
	bool COMM_USE;

	virtual void ReadInfo(){};

	virtual void Make_CommData();

	virtual String __fastcall Get_Value(String CmdName);
	virtual void   __fastcall Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);
	E_COMM_STATUS  __fastcall Get_Status ();

	virtual void __fastcall AlwaysCommand(){};
};
//---------------------------------------------------------------------------
#endif
