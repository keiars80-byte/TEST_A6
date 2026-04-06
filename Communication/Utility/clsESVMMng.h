//---------------------------------------------------------------------------

#ifndef clsESVMMngH
#define clsESVMMngH
//---------------------------------------------------------------------------
#include <vcl.h>

struct S_ESVM_DATA
{
	double sVolt;
	double tVolt;

	S_ESVM_DATA()
	{
		sVolt = 0;
		tVolt = 0;
	};
};

class TclsESVMMng
{
	private :
	public :
		TclsESVMMng();
		~TclsESVMMng();

		void MapDataInit();
		bool MapDataLoad();
		TList* MapDataList;
       	double Get_RealMapData(double Sensor);

	bool NotUse;
};

extern TclsESVMMng* ESVMMng;
#endif
