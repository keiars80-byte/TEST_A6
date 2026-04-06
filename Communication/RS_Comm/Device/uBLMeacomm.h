//---------------------------------------------------------------------------

#ifndef uBLMeacommH
#define uBLMeacommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

class TclsBLMeaComm : public TclsComDev
{
	private :

		String HeadName;

		void TclsBLMeaComm::Make_CommData();

	public :
		__fastcall TclsBLMeaComm(int idx);
		__fastcall ~TclsBLMeaComm();

		void TclsBLMeaComm::ReadInfo();

		void _fastcall TclsBLMeaComm::AlwaysCommand();

};
//---------------------------------------------------------------------------
extern TclsBLMeaComm *BL_MEACOMM[MAX_BL_MEA];
//---------------------------------------------------------------------------


#endif
