//---------------------------------------------------------------------------

#ifndef clsDevNEOSH
#define clsDevNEOSH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"

struct S_NEOS_PARAM
{
	float Temp;
	float Humidity;
	float T_WARN; 	//온도경고 기준값
	float T_ALARM; 	//알람온도 기준값
    float WARN_DVA; //편차경고 기준값
};

class TDevNEOS : public TRS232_Device
{
private :
	E_COMM_STATUS STATUS_NEOS[4][2];
	S_NEOS_PARAM VALUE_NEOS[4][2];

	E_COMM_STATUS Get_Status(S_COMM_DATA *Data);
	void 		  Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
	String		  Get_Value (S_COMM_DATA *Data);

public :
	__fastcall TDevNEOS();
	__fastcall ~TDevNEOS();

	void __fastcall MakeMsg(S_COMM_DATA *Data);
	bool __fastcall AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
#endif
