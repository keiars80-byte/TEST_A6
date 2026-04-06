//---------------------------------------------------------------------------

#ifndef uTLMeacommH
#define uTLMeacommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

class TclsTLMeaComm : public TclsComDev
{
	private :

		void TclsTLMeaComm::Make_CommData();

	public :
		__fastcall TclsTLMeaComm(int idx);
		__fastcall ~TclsTLMeaComm();

		void TclsTLMeaComm::ReadInfo();

		void _fastcall TclsTLMeaComm::AlwaysCommand() ;

};
//---------------------------------------------------------------------------
extern TclsTLMeaComm *TL_MEACOMM[MAX_TL];
//---------------------------------------------------------------------------


#endif
