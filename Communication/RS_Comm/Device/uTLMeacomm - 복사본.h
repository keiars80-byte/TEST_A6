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
		__fastcall TclsTLMeaComm(int DevNumber);
		__fastcall ~TclsTLMeaComm();

		void TclsTLMeaComm::ReadInfo();

};
//---------------------------------------------------------------------------
//extern TclsTLMeaComm *TL_MEACOMM[MAX_TL];
//---------------------------------------------------------------------------


#endif
