//---------------------------------------------------------------------------

#ifndef uBLPowCommH
#define uBLPowCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

class TclsBLPowComm : public TclsComDev
{
	private :

		void TclsBLPowComm::Make_CommData();

	public :

		__fastcall TclsBLPowComm(int idx);
		__fastcall ~TclsBLPowComm();

		void TclsBLPowComm::ReadInfo();

		void _fastcall TclsBLPowComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);

		void _fastcall TclsBLPowComm::AlwaysCommand();
		
};
//---------------------------------------------------------------------------
extern TclsBLPowComm *BLPOWCOMM[100];
//---------------------------------------------------------------------------


#endif
