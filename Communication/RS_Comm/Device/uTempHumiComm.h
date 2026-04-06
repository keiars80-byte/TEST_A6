//---------------------------------------------------------------------------

#ifndef uTempHumiCommH
#define uTempHumiCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

class TclsTempHumiComm : public TclsComDev
{
private :
	int m_nNo;
	String _NO;

private :
	void Make_CommData();

public :
	__fastcall TclsTempHumiComm(int nNo);
	__fastcall ~TclsTempHumiComm();

	void ReadInfo();
	void __fastcall Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);
	void __fastcall AlwaysCommand();

};
//---------------------------------------------------------------------------
extern TclsTempHumiComm * TempHumiComm[4];
//---------------------------------------------------------------------------
#endif
