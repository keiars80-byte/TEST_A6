//---------------------------------------------------------------------------

#ifndef clsRS232_DeviceH
#define clsRS232_DeviceH
//---------------------------------------------------------------------------
#include "u_RS232.h"
#include <vector>
//---------------------------------------------------------------------------
class TRS232_Device
{
	private :

	protected :
		virtual E_COMM_STATUS Get_Status(S_COMM_DATA *Data){E_COMM_STATUS tmp; return tmp;};
		virtual void 		  Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status){};
		virtual String		  Get_Value(S_COMM_DATA *Data){String tmp; return tmp;};
		virtual void          Set_Value(S_COMM_DATA *Data, String Value){};
		virtual void          Create(S_COMM_DATA *Data){};

		String mName;

	public :
		virtual void __fastcall MakeMsg(S_COMM_DATA *Data){};
		virtual bool __fastcall AnalysisMsg(S_COMM_DATA *Data, const AnsiString RecvMsg){bool tmp; return tmp;};


		__property E_COMM_STATUS  STATUS[S_COMM_DATA*] = { read  = Get_Status , write = Set_Status };
		__property String		  VALUE[S_COMM_DATA*]  = { read  = Get_Value  };
		__property S_COMM_DATA*   CREATE			   = { write = Create     };
		__property String         Name                 = { read  = mName      };
};
//---------------------------------------------------------------------------
#endif
