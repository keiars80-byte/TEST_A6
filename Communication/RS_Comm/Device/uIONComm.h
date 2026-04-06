//---------------------------------------------------------------------------

#ifndef uIONCommH
#define uIONCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

class TclsIONComm : public TclsComDev
{

private :
	int mIndex;

public :

    int MAX_UNIT;
	__fastcall TclsIONComm(int idx);
	__fastcall ~TclsIONComm();

	void TclsIONComm::ReadInfo();

	void __fastcall TclsIONComm::AlwaysCommand();

};
//---------------------------------------------------------------------------
extern TclsIONComm* IONComm[MAX_ION];

#endif
