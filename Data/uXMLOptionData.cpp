//---------------------------------------------------------------------------


#pragma hdrstop

#include "uXMLOptionData.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

_XMLOptionData *OptionData;

_XMLOptionData::_XMLOptionData()
{
	FirstNode = "PROBER";
}

_XMLOptionData::~_XMLOptionData()
{
}


bool _XMLOptionData::GetOptionBool(String DataName)
{

	DefaultPath = "OPTION";
	String tBool = GetAttribute(DefaultPath, DataName, "Value");

	if (UpperCase(tBool) == "TRUE") return true;
		return false;

}


void _XMLOptionData::SetOptionBool(String DataName, bool onoff)
{

	DefaultPath = "OPTION";

	String Value;
	if (onoff == true)
	{
		Value = "TRUE";
	}
	else
	{
		Value = "FALSE";
    }

	SetAttribute(DefaultPath, DataName, "Value", Value);

}
