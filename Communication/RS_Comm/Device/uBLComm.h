//---------------------------------------------------------------------------

#ifndef uBLCommH
#define uBLCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

class TclsBLComm : public TclsComDev
{
	private :

		String HeadName;
		void TclsBLComm::Make_CommData();
		void   Delete_CommData();

	public :

		__fastcall TclsBLComm(int idx);
		__fastcall ~TclsBLComm();

		void TclsBLComm::ReadInfo();

		void _fastcall TclsBLComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);

		void _fastcall TclsBLComm::AlwaysCommand();
		
};
//---------------------------------------------------------------------------
extern TclsBLComm *BLCOMM[MAX_BL];
//---------------------------------------------------------------------------


#endif
