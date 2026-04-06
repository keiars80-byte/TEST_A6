//---------------------------------------------------------------------------

#ifndef uXMLOptionDataH
#define uXMLOptionDataH
//---------------------------------------------------------------------------
#include "uXMLDataObjectN.h"

class _XMLOptionData        : public _XMLDataObjectN
{

private :

public :
    _XMLOptionData();
    ~_XMLOptionData();

private :

public :
    bool GetOptionBool(String DataName) ;
    void SetOptionBool(String DataName, bool onoff) ;

public :

};

extern _XMLOptionData *OptionData;
#endif
