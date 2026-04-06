//---------------------------------------------------------------------------

#ifndef clsDevMLD4H
#define clsDevMLD4H

#include "clsRS232_Device.h"
//---------------------------------------------------------------------------

#define C_MLD4_MAX_ADDR 10
#define C_MLD4_MAX_CH 4

struct S_MLD4_PARAM
{
	double PV;
	double SV;
	double MV;
	bool   AT;
	bool   RS;
};

class TDevMLD4 : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_MLD4[C_MLD4_MAX_ADDR][C_MLD4_MAX_CH];
		S_MLD4_PARAM  VALUE_MLD4[C_MLD4_MAX_ADDR][C_MLD4_MAX_CH];

		E_COMM_STATUS TDevMLD4::Get_Status(S_COMM_DATA *Data);
		void 		  TDevMLD4::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevMLD4::Get_Value(S_COMM_DATA *Data);


		void Init();
	public :
		__fastcall TDevMLD4();
		__fastcall ~TDevMLD4();

		void __fastcall TDevMLD4::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevMLD4::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
