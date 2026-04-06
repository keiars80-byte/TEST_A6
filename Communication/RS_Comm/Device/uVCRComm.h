//---------------------------------------------------------------------------

#ifndef uVCRCommH
#define uVCRCommH
//---------------------------------------------------------------------------

#include "uComDevice.h"

class TclsVCRComm : public TclsComDev
{
	private :

		void  TclsVCRComm::Make_CommData();


	public :
		__fastcall TclsVCRComm(int DevNumber);
		__fastcall ~TclsVCRComm();

		void TclsVCRComm::ReadInfo();


};
//---------------------------------------------------------------------------
extern TclsVCRComm *VCRCOMM[MAX_VCR];
//---------------------------------------------------------------------------

#endif

