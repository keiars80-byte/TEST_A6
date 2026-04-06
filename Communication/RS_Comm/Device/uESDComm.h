//---------------------------------------------------------------------------

#ifndef uESDCommH
#define uESDCommH
//---------------------------------------------------------------------------

#include "uComDevice.h"


class TclsESDComm : public TclsComDev
{
	private :

//		void TclsESDComm::Make_CommData();

	public :

		__fastcall TclsESDComm();
		__fastcall ~TclsESDComm();

		void TclsESDComm::ReadInfo();

//		void _fastcall TclsESDComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);

		void _fastcall TclsESDComm::AlwaysCommand();
		int MAX_ESD_COUNT;

};
//---------------------------------------------------------------------------
extern TclsESDComm *ESDComm;
//---------------------------------------------------------------------------

#endif
