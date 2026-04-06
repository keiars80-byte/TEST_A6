//---------------------------------------------------------------------------

#ifndef uTCCommH
#define uTCCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

class TclsTCComm : public TclsComDev
{
	private :

		void TclsTCComm::Make_CommData();

	public :

		__fastcall TclsTCComm(int idx);
		__fastcall ~TclsTCComm();

		void TclsTCComm::ReadInfo();

		void           _fastcall TclsTCComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);

		void _fastcall TclsTCComm::AlwaysCommand();
};
//---------------------------------------------------------------------------
extern TclsTCComm *TCCOMM[MAX_TC];
//---------------------------------------------------------------------------

#endif
