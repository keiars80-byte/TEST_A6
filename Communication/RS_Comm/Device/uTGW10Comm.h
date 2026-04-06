//---------------------------------------------------------------------------

#ifndef uTGW10CommH
#define uTGW10CommH
//---------------------------------------------------------------------------
#include "uComDevice.h"
class TclsTGW10Comm : public TclsComDev
{

private :
	void  TclsTGW10Comm::Make_CommData();

public :
	__fastcall TclsTGW10Comm(int DevNumber);
	__fastcall ~TclsTGW10Comm();

	void TclsTGW10Comm::ReadInfo();

	void __fastcall TclsTGW10Comm::AlwaysCommand();
};
//---------------------------------------------------------------------------
extern TclsTGW10Comm* TGW10Comm[MAX_TGW10];
#endif
