//---------------------------------------------------------------------------

#ifndef clsDevDCMotorH
#define clsDevDCMotorH
//---------------------------------------------------------------------------
#include "clsRS232_Device.h"
//---------------------------------------------------------------------------
class TDevDCMotor : public TRS232_Device
{
	private :

		E_COMM_STATUS STATUS_DCMOTOR;

		AnsiString VALUE_DC;

		E_COMM_STATUS TDevDCMotor::Get_Status(S_COMM_DATA *Data);
		void 		  TDevDCMotor::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status);
		String		  TDevDCMotor::Get_Value(S_COMM_DATA *Data);

	public :
		__fastcall TDevDCMotor();
		__fastcall ~TDevDCMotor();

		void __fastcall TDevDCMotor::MakeMsg(S_COMM_DATA *Data);
		bool __fastcall TDevDCMotor::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg);
};
//---------------------------------------------------------------------------
#endif
