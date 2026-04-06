//---------------------------------------------------------------------------


#pragma hdrstop

#include "uXMLSpeedData.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

_XMLSpeedData *SpeedData;

void _XMLSpeedData::SetDataValue(String Category, String Name, String Attr, String Value)
{
	DefaultPath = "DATASECTION|" + Category;
	SetAttribute(DefaultPath, Name, Attr, Value);
}

String _XMLSpeedData::GetDataValue(String Category, String Name, String Attr)
{
	DefaultPath = "DATASECTION|" + Category;
	return GetAttribute(DefaultPath, Name, Attr);
}


void _XMLSpeedData::SetPropertyValue(String Category, String Name, String Attr, String Value)
{
	DefaultPath = "DATASECTION|" + Category;
	SetAttribute(DefaultPath, Name, Attr, Value);
}

String _XMLSpeedData::GetPropertyValue(String Category, String Name, String Attr)
{
	DefaultPath = "DATASECTION|" + Category;
	return GetAttribute(DefaultPath, Name, Attr);
}

