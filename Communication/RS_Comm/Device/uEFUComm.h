//---------------------------------------------------------------------------

#ifndef uEFUCommH
#define uEFUCommH
//---------------------------------------------------------------------------

#include "uComDevice.h"


class TclsEFUComm : public TclsComDev
{
	private :

//		void TclsEFUComm::Make_CommData();

	public :

		__fastcall TclsEFUComm();
		__fastcall ~TclsEFUComm();

		void TclsEFUComm::ReadInfo();

//		void _fastcall TclsEFUComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);

		void _fastcall TclsEFUComm::AlwaysCommand();
		int MAX_EFU_COUNT;
		
};
//---------------------------------------------------------------------------
extern TclsEFUComm *EFUCOMM;
//---------------------------------------------------------------------------

#endif
