//---------------------------------------------------------------------------

#ifndef uAutoTipCleaningH
#define uAutoTipCleaningH
//---------------------------------------------------------------------------
#include "uJobDataList.h"
//---------------------------------------------------------------------------

class _AutoTipCleaning
{

public :


private:

    int ContactCount;
	int RanDomValueX;
	int RanDomValueY;
	int RanDomWeight;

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

	bool PIN_LRA;
	int  LRATime;
	int  LRAIntensity;

	TStringList* 	TipHistory;


public :
    _AutoTipCleaning();
    ~_AutoTipCleaning();
	void Alarm(String Code);



public  :
	void _fastcall TipCleaning(_JobData *Data);
	void _fastcall CameraReadyTipCleaning(_JobData *Data);

	void _fastcall TipCleaning_2(_JobData *Data);
	void _fastcall CameraReadyTipCleaning_2(_JobData *Data);

};

extern _AutoTipCleaning *AutoTipCleaning;

#endif
