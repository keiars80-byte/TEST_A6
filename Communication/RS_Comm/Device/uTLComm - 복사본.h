//---------------------------------------------------------------------------

#ifndef uTLCommH
#define uTLCommH
//---------------------------------------------------------------------------
#include "uComDevice.h"

/*
SET_MODE
GET_PV
SET_POWER
SET_BIT
SET_SAFTY_RANGE
SET_TARGET_SENSOR
GET_POWER
GET_BIT
GET_SENSOR
GET_SAFTY_RANGE
GET_TARGET_SENSOR
GET_SM_PV
GET_MODE
GET_SAFTY_BIT
SET_ADC_READ_IVL
GET_ADC_READ_IVL
SET_MAX_POWER
GET_MAX_POWER
*/

class TclsTLComm : public TclsComDev
{
	private :

		void TclsTLComm::Make_CommData();

	public :

		__fastcall TclsTLComm(int idx);
		__fastcall ~TclsTLComm();

		void TclsTLComm::ReadInfo();

		void           _fastcall TclsTLComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio);

		void _fastcall TclsTLComm::AlwaysCommand();
};
//---------------------------------------------------------------------------
//extern TclsTLComm *TLCOMM[MAX_TL];
//---------------------------------------------------------------------------
#endif
