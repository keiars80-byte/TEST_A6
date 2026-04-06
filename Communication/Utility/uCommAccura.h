//---------------------------------------------------------------------------

#ifndef uCommAccuraH
#define uCommAccuraH

#include <System.Classes.hpp>
#include "uComm.hpp"
#include "uJobDataList.h"

//#define GetHexValue_32(f) (GetHexValue((f), 32, 8))
//#define GetDoubleValue_32(i) (GetDoubleValue((i), 32, 8))
//#define GetHexValue_64(f) (GetHexValue((f), 64, 11))
//#define GetDoubleValue_64(f) (GetDoubleValue((f), 64, 11))

//---------------------------------------------------------------------------
const int AcraNone=0;
/*
const int AcraP3_T_PW=10781;
const int AcraP3_I_PW=10509;
const int AcraP3_R_VOL=10011;
const int AcraP3_T_VOL=10015;
const int AcraP3_R_CUR=10051;
const int AcraP3_T_CUR=10055;

const int AcraP1_T_PW=10579;
const int AcraP1_I_PW=10509;
const int AcraP1_R_VOL=10011;
const int AcraP1_R_CUR=10505;
*/

const int AcraP3_T_PW=10781;
const int AcraP3_I_PW=10527;
const int AcraP3_R_VOL=10011;
const int AcraP3_T_VOL=10015;
const int AcraP3_R_CUR=10501;
const int AcraP3_T_CUR=10505;
const int AcraP3_R_LCUR=10601;

const int AcraP3_R_VOL_THD=10045;
const int AcraP3_I_VOL_THD=10047;
const int AcraP3_T_VOL_THD=10049;
const int AcraP3_R_CUR_TDD=10567;
const int AcraP3_I_CUR_TDD=10569;
const int AcraP3_T_CUR_TDD=10571;

const int AcraP1_T_PW=10579;
const int AcraP1_I_PW=10509;
const int AcraP1_R_VOL=10001;
const int AcraP1_R_CUR=10505;
const int AcraP1_R_LCUR=10665;

const int AcraP1_R_VOL_THD=10039;
const int AcraP1_R_CUR_TDD=10521;

struct _S_Accura
{
public:
	float      	fData       ;
};

class TCommAccura
{
private :

	TCriticalSection *mpCR;
	bool m_bUtilityUse;

	bool   m_bSimulationUtility;
	String m_sGPS_IP;
	String m_sGPS_PORT;
	String m_sUPS_IP;
	String m_sUPS_PORT;

	TpsmTminTCPClient* PC3;
	TpsmTminTCPClient* PC1;

	void __fastcall ReceiveDataPC3(TObject *Sender, int Socket);
	void __fastcall ReceiveDataPC1(TObject *Sender, int Socket);
	void __fastcall OnConnect1(TObject *Sender, int Socket);
	void __fastcall OnConnect3(TObject *Sender, int Socket);

	void __fastcall SendBuffer(_JobData* Data);
	void Send();


	int RecvOK;

	AnsiString BufMsg;

	int idx;

		int NowCmd;
	double valuedata[20];
	int CmdList[20];

	void InitData();

	void LoadUtilityConfig();
public :

	_S_Accura s_Accura[20];

	String m_sItemNameGps[13];
	String m_sItemNameUps[7];

	double GetUtilValue(int iValue){ return valuedata[iValue]; };
	String GetUtilNameGPS(int iValue){ return m_sItemNameGps[iValue]; };
	String GetUtilNameUPS(int iValue){ return m_sItemNameUps[iValue]; };

	TCommAccura();
	~TCommAccura();
};

extern TCommAccura *CommAccura;
#endif
