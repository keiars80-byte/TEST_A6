//---------------------------------------------------------------------------

#ifndef uTLCommH
#define uTLCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

class TclsTLComm : public TclsComDev
{
	private :

		String HeadName;
		void TclsTLComm::Make_CommData();

	public :

		__fastcall TclsTLComm(int idx);
		__fastcall ~TclsTLComm();

		void TclsTLComm::ReadInfo();

		void _fastcall TclsTLComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);

		void _fastcall TclsTLComm::AlwaysCommand();
};
//---------------------------------------------------------------------------
extern TclsTLComm *TLCOMM[MAX_TL];
//---------------------------------------------------------------------------
#endif
