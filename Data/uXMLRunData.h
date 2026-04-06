//---------------------------------------------------------------------------

#ifndef uXMLRunDataH
#define uXMLRunDataH
//---------------------------------------------------------------------------
#include "uXMLDataObjectN.h"
//---------------------------------------------------------------------------
class _XMLRunData  : public  _XMLDataObjectN
{
private :

	void  SetData(String Category, String Name, Variant Value);
	Variant GetData(String Category, String Name);


public :
	_XMLRunData();


public :
	__property Variant   RunData[String Category][String Name]  = {write = SetData            , read = GetData    };



};
//---------------------------------------------------------------------------
extern _XMLRunData *RunData;
//---------------------------------------------------------------------------
#endif
