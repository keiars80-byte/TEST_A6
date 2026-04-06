//---------------------------------------------------------------------------

#ifndef uAutoEtcH
#define uAutoEtcH
//---------------------------------------------------------------------------
#include "uJobDataList.h"
//---------------------------------------------------------------------------

class _AutoEtc
{
private :


private :
	// Kevin add 2014.11.05 : Pin LRA (Áøµ¿ )
	void __fastcall FLPinLRA(_JobData* Data);
	void __fastcall FRPinLRA(_JobData* Data);
	void __fastcall RLPinLRA(_JobData* Data);
	void __fastcall RRPinLRA(_JobData* Data);

	void __fastcall TestAlarm(_JobData *Data);


public :
	__fastcall _AutoEtc();
	__fastcall ~_AutoEtc();


};
//---------------------------------------------------------------------------
extern _AutoEtc *AutoEtc;
#endif
