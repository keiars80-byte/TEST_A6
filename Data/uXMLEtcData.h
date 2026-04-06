//---------------------------------------------------------------------------

#ifndef uXMLEtcDataH
#define uXMLEtcDataH
//---------------------------------------------------------------------------
#include "uXMLDataObjectN.h"
//---------------------------------------------------------------------------

class _XMLEtcData : public _XMLDataObjectN
{

public :
    _XMLEtcData();
    ~_XMLEtcData();
    void Setdistance(String Name, double value);
    void Contact(String Name);
	String GetDistanceKm(String Name);
	int GlassCount();
	void GlassCountInc();
	float GetLinearDistance(String Name);
	float GetNaviData(String Name, String Value);
	void LoadNavi();

};
extern _XMLEtcData *EtcData;

#endif
