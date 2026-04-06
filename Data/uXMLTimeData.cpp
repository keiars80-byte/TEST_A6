//---------------------------------------------------------------------------


#pragma hdrstop

#include "uXMLTimeData.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

_XMLTimeData *TimeData;
//---------------------------------------------------------------------------

void _XMLTimeData::SetDataValue(String Category, String Name, String Attr, String Value)
{
	DefaultPath = "DATASECTION|" + Category;
	SetAttribute(DefaultPath, Name, Attr, Value);
}
//---------------------------------------------------------------------------

String _XMLTimeData::GetDataValue(String Category, String Name, String Attr)
{
	DefaultPath = "DATASECTION|" + Category;
	return GetAttribute(DefaultPath, Name, Attr);
}
//---------------------------------------------------------------------------

void _XMLTimeData::SetPropertyValue(String Category, String Name, String Attr, String Value)
{
	DefaultPath = "DATASECTION|" + Category;
	SetAttribute(DefaultPath, Name, Attr, Value);
}
//---------------------------------------------------------------------------

String _XMLTimeData::GetPropertyValue(String Category, String Name, String Attr)
{
	DefaultPath = "DATASECTION|" + Category;
	return GetAttribute(DefaultPath, Name, Attr);
}
//---------------------------------------------------------------------------
