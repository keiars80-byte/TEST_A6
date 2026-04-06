//---------------------------------------------------------------------------

#ifndef uPinPressureCommH
#define uPinPressureCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

struct _S_PinPressure
{
public:
	int 	   	iChannel	;
	AnsiString 	sName   	;
	float      	fData       ;

	float       OutLimitH	;
	float       OutLimitL	;
	AnsiString	sOutUnit	;
	float       OutScaleH 	;
	float       OutScaleL 	;
	float       InScaleH  	;
	float       InScaleL  	;

};

//---------------------------------------------------------------------------
class TclsPinPressureComm : public TclsComDev
{

private :
	int m_Index;
	int miQty;


public :
	__fastcall TclsPinPressureComm(int idx);
	__fastcall ~TclsPinPressureComm();

	void TclsPinPressureComm::ReadInfo();

	void _fastcall TclsPinPressureComm::Set_Value(String CmdName);
	void _fastcall TclsPinPressureComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);

	void __fastcall TclsPinPressureComm::AlwaysCommand();
	TStringList* __fastcall Get_ValueList(String strCommand);

//	void __fastcall TclsPinPressureComm::SendCommand( String strCommand );       // 2021.09.30 EDIT BY OHBONG

	__property int iQty = { read = miQty };

	_S_PinPressure s_PinPressure[1];


};
//---------------------------------------------------------------------------
extern TclsPinPressureComm* PinPressureComm[MAX_PINPRESSURE];
#endif
