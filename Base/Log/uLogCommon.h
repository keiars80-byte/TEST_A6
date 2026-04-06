//---------------------------------------------------------------------------

#ifndef uLogCommonH
#define uLogCommonH

#include "uThrLogObject.h"

class TLogCommon
{
public :
	__fastcall TLogCommon();
	__fastcall ~TLogCommon();


};
extern TLogCommon* LogCommon;
//---------------------------------------------------------------------------

extern TLogObject *LogEqp;
extern TLogObject *LogVision;
extern TLogObject *LogTester;
extern TLogObject *LogCIM;
extern TLogObject *LogUI;
extern TLogObject *LogTime;
extern TLogObject *LogException;
extern TLogObject *LogAll;
extern TLogObject *LogMCC;
extern TLogObject *LogESD;




//---------------------------------------------------------------------------
#endif
