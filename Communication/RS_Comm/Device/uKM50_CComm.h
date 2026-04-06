//---------------------------------------------------------------------------

#ifndef uKM50_CCommH
#define uKM50_CCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

#include "uJobDataList.h"

struct _S_KM50_C
{
public:
	int 	   iChannel	;
	AnsiString sName   	;
	AnsiString VariableType;
	float      fData    ;

	float       OutLimitH	;
	float       OutLimitL	;
	AnsiString	sOutUnit	;
	float       OutScaleH 	;
	float       OutScaleL 	;
	float       InScaleH  	;
	float       InScaleL  	;

	bool        bMass		;
};
//---------------------------------------------------------------------------

class TclsKM50_CComm : public TclsComDev
{
private :
	int mIndex;
	int miQty;

public :
	__fastcall TclsKM50_CComm(int idx);
	__fastcall ~TclsKM50_CComm();

	void ReadInfo();

	void __fastcall AlwaysCommand();

	__property int iQty = { read = miQty };

	_S_KM50_C   s_KM50_C[10];

};
//---------------------------------------------------------------------------
extern TclsKM50_CComm* KM50_CComm[10];
#endif
