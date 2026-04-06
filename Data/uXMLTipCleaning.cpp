//---------------------------------------------------------------------------


#pragma hdrstop


#include "uXMLTipCleaning.h"

//---------------------------------------------------------------------------
_XMLTipCleaningData *TipCleaningData;

#pragma package(smart_init)

void _XMLTipCleaningData::CountInc(String Name)
{
	SetDefaultPath = "DATASECTION|TIPCLEANING"; // Kevin Modify : TipCleaning Error modify

    int Count = StrToIntDef(TipCleaningData->Value[Name]["Value"] , 0);
    Count ++;
	TipCleaningData->Value[Name]["Value"] = IntToStr(Count);

	this->Save();        // Kevin Modify : TipCleaning Error modify
}
//---------------------------------------------------------------------------

