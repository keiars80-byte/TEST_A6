//---------------------------------------------------------------------------

#ifndef uXMLTipCleaningH
#define uXMLTipCleaningH
//---------------------------------------------------------------------------
#include "uXMLDataObjectN.h"
//---------------------------------------------------------------------------

class _XMLTipCleaningData : public _XMLDataObjectN
{
public :
	void CountInc(String Name);


};
//---------------------------------------------------------------------------
extern _XMLTipCleaningData *TipCleaningData;
//---------------------------------------------------------------------------
#endif
