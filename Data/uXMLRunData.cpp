//---------------------------------------------------------------------------


#pragma hdrstop

#include "uXMLRunData.h"

//---------------------------------------------------------------------------
_XMLRunData *RunData;

#pragma package(smart_init)

_XMLRunData::_XMLRunData()
{
	FirstNode = "RUNDATA";
}

Variant _XMLRunData::GetData( String Category, String Name)
{
	DefaultPath = Category;
	return GetAttribute(DefaultPath, Name, "Value");
}


void _XMLRunData::SetData( String Category, String Name, Variant Value)
{
	DefaultPath = Category;
	SetAttribute(DefaultPath, Name, "Value", Value);
}



