//---------------------------------------------------------------------------


#pragma hdrstop

#include "uXMLPosData.h"
#include "uCommon.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)
_XMLPosData *PosData;

void _XMLPosData::SetDataValue(String Category, String Name, String Attr, String Value)
{

	DefaultPath = "DATASECTION|" + Category;
	SetAttribute(DefaultPath, Name, Attr, Value);

}

String _XMLPosData::GetDataValue(String Category, String Name, String Attr)
{

	DefaultPath = "DATASECTION|" + Category;
	return GetAttribute(DefaultPath, Name, Attr);

}


void _XMLPosData::SetPropertyValue(String Category, String Name, String Attr, String Value)
{

	DefaultPath = "DATASECTION|" + Category;
	SetAttribute(DefaultPath, Name, Attr, Value);

}

String _XMLPosData::GetPropertyValue(String Category, String Name, String Attr)
{
	DefaultPath = "DATASECTION|" + Category;
	return GetAttribute(DefaultPath, Name, Attr);

}


float _XMLPosData::GetPosData(String Category, String Name, String Attribute)
{
    float newPos = StrToFloat(Value[Category][Name][Attribute]);
    return newPos;

}

