//---------------------------------------------------------------------------

#ifndef uI7107CommH
#define uI7107CommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

struct _S_7107
{
public:
	int 	   	iChannel	;
	AnsiString 	sName   	;
	float      	fData       ;
	float       fPeak       ;

	float       OutLimitH	;
	float       OutLimitL	;
	AnsiString	sOutUnit	;
	float       OutScaleH 	;
	float       OutScaleL 	;
	float       InScaleH  	;
	float       InScaleL  	;

	_S_7107()
	{
		iChannel 	= 0;
		sName		= "";
		fData		= 0;

		OutLimitH	= 0;
		OutLimitL	= 0;
		sOutUnit	= "";
		OutScaleH	= 0;
		OutScaleL	= 0;
		InScaleH	= 0;
        InScaleL	= 0;
	};
};
//---------------------------------------------------------------------------

class TclsI7107Comm : public TclsComDev
{
private :
	int mIndex;
	int miQty;
	int m_nCnt;
	float m_fESDData;
	float m_fESDData_Old;

public :
	__fastcall TclsI7107Comm(int idx);
	__fastcall ~TclsI7107Comm();

	void ReadInfo();

	void __fastcall AlwaysCommand();

	__property int iQty = { read = miQty };

	_S_7107 s_7107[9];

};
//---------------------------------------------------------------------------
extern TclsI7107Comm* I7107Comm[10];
#endif
