//---------------------------------------------------------------------------

#ifndef uHCCommH
#define uHCCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

class TclsHCComm : public TclsComDev
{
	private :

		void TclsHCComm::Make_CommData();

		String HeadName;


	public :

		bool Safty_Chk;

		__fastcall TclsHCComm(int idx);
		__fastcall ~TclsHCComm();

		void TclsHCComm::ReadInfo();

		void _fastcall TclsHCComm::AlwaysCommand();

};
//---------------------------------------------------------------------------
extern TclsHCComm *HCCOMM[MAX_HC];
//---------------------------------------------------------------------------

#endif
