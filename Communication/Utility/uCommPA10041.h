//---------------------------------------------------------------------------

#ifndef uCommPA10041H
#define uCommPA10041H

#include "uComm.hpp"
#include "uJobDataList.h"
#include <vector>
#include <numeric>

struct _S_PA10041
{
public:
	float	PV;
	float   AVG;
	float   MIN;
	float   MAX;
	float	RANGE;
	float	SLOPE;
	float	STD;
};

using namespace std;
//---------------------------------------------------------------------------
class TCommPA10041
{
private :

	TCriticalSection *mpCR;
	bool m_bUtilityUse;

	bool   m_bSimulationUtility;
	String m_sESD_1_IP;
	String m_sESD_1_PORT;
	String m_sESD_2_IP;
	String m_sESD_2_PORT;

	int m_ESD_Count;

	TpsmTminTCPClient* PC3;
	TpsmTminTCPClient* PC1;

	vector<double> vecResultPC1;
	vector<double> vecResultPC3;

	void __fastcall ReceiveDataPC3(TObject *Sender, int Socket);
	void __fastcall ReceiveDataPC1(TObject *Sender, int Socket);
	void __fastcall OnConnect1(TObject *Sender, int Socket);
	void __fastcall OnConnect3(TObject *Sender, int Socket);

	void __fastcall SendBufferPA10041(_JobData* Data);
	void Send();

    std::vector<int> Calculate16BitValues(AnsiString byteString);
	int RecvOK;

	AnsiString BufMsg;

	int idx;

	char NowCmd;
	double valuedata[12];
	int CmdList[12];

	void InitData();

	void LoadUtilityConfig();

	double slope(vector<double> &vecResult);
	double CalSTD(vector<double> &vecResult, double AVG);

	double MinData_PC3;
	double MaxData_PC3;
	double MinData_PC1;
	double MaxData_PC1;
public :

	_S_PA10041 s_PA10041[2];

	TCommPA10041();
	~TCommPA10041();

	__property int ESD_Count = { read = m_ESD_Count };

	TDateTime NowESDCheck;
	bool ESDFlag;
};

extern TCommPA10041 *CommPA10041;
#endif
