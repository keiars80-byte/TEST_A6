//---------------------------------------------------------------------------
// JJangse 2018.07.12 : GoldPlate
#pragma hdrstop

#include "uXMLGoldPlate.h"
//---------------------------------------------------------------------------
_XMLGoldPlateData *GoldPlateData;

#pragma package(smart_init)

void _XMLGoldPlateData::CountInc(String Name)
{
	SetDefaultPath = "DATASECTION|GOLDPLATE";

	int Count = StrToIntDef(GoldPlateData->Value[Name]["Value"] , 0);
	Count ++;
	GoldPlateData->Value[Name]["Value"] = IntToStr(Count);

	this->Save();
}
//---------------------------------------------------------------------------

