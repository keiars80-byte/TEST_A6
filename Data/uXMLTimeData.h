//---------------------------------------------------------------------------

#ifndef uXMLTimeDataH
#define uXMLTimeDataH
//---------------------------------------------------------------------------
#include "uXMLDataObjectN.h"

//---------------------------------------------------------------------------
class _XMLTimeData : public _XMLDataObjectN
{
private :
	void  SetDataValue (String Category, String Name , String Attr ,  String Value);
	String GetDataValue(String Category, String Name , String Attr );

	void  SetPropertyValue (String Category, String Name , String Attr ,  String Value);
	String GetPropertyValue(String Category, String Name , String Attr );


public :
	__property String   Value[String Category][String Name][String Attr]   = {write = SetDataValue            , read = GetDataValue    };
	__property String   Property[String Category][String Name][String Attr]   = {write = SetPropertyValue     , read = GetPropertyValue    };


};
//---------------------------------------------------------------------------
extern _XMLTimeData *TimeData;
//---------------------------------------------------------------------------
#endif
