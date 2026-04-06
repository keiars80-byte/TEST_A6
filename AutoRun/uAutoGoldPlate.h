//---------------------------------------------------------------------------

#ifndef uAutoGoldPlateH
#define uAutoGoldPlateH
//---------------------------------------------------------------------------
#include "uJobDataList.h"
//---------------------------------------------------------------------------
class _AutoGoldPlate
{

public :


private:
	int RanDomValue;

	int FLCount ;
	int FCCount ;
    int FRCount ;
	int RLCount ;
	int RCCount ;
    int RRCount ;
    int MaxContact ;
	int CleaningCount;

	bool FLRun;
	bool FCRun;
    bool FRRun;
	bool RLRun;
	bool RCRun;
	bool RRRun;

public :
	_AutoGoldPlate();
	~_AutoGoldPlate();
	//void Alarm(String Code);
	void TesterDummy();


public  :
	void _fastcall GoldPlate(_JobData *Data);

};
//----------------------------------------------------------------------------
extern _AutoGoldPlate *AutoGoldPlate;
//----------------------------------------------------------------------------
#endif
