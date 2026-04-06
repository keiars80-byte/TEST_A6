//---------------------------------------------------------------------------
// JJangse 2018.07.12 : Accura - Utility Add
#pragma hdrstop

#include "uCommAccura.h"
#include "uJobDataList.h"
#include "uLogCommon.h"

#include <IniFiles.hpp>
#include <memory>
// Smart Pointer 사용하기위해 포함
//---------------------------------------------------------------------------

#pragma package(smart_init)

TCommAccura *CommAccura;
//---------------------------------------------------------------------------

uint64_t GetHexValue(long double f, unsigned bits, unsigned expBits)
{
	long double fNorm;
	int shift;
	long long sign, exp, significand;
	unsigned significandBits = bits - expBits - 1; // -1 for sign bit


	if (f == 0.0) return 0; // get this special case out of the way


	// check sign and begin normalization
	if (f < 0) { sign = 1; fNorm = -f; }
	else { sign = 0; fNorm = f; }


	// get the normalized form of f and track the exponent
	shift = 0;
	while(fNorm >= 2.0) { fNorm /= 2.0; shift++; }
	while(fNorm < 1.0) { fNorm *= 2.0; shift--; }
	fNorm = fNorm - 1.0;


	// calculate the binary form (non-float) of the significand data
	significand = fNorm * ((1LL<<significandBits) + 0.5f);


	// get the biased exponent
	exp = shift + ((1<<(expBits-1)) - 1); // shift + bias


	// return the final answer
	return (sign<<(bits-1)) | (exp<<(bits-expBits-1)) | significand;
}
//---------------------------------------------------------------------------

long double GetDoubleValue(uint64_t i, unsigned bits, unsigned expBits)
{
	long double result;
	long long shift;
	unsigned bias;
	unsigned significandBits = bits - expBits - 1; // -1 for sign bit


	if (i == 0) return 0.0;


	// pull the significand
	result = (i&((1LL<<significandBits)-1)); // mask
	result /= (1LL<<significandBits); // convert back to float
	result += 1.0f; // add the one back on


	// deal with the exponent
	bias = (1<<(expBits-1)) - 1;
	shift = ((i>>significandBits)&((1LL<<expBits)-1)) - bias;
	while(shift > 0) { result *= 2.0; shift--; }
	while(shift < 0) { result /= 2.0; shift++; }


	// sign it
	result *= (i>>(bits-1))&1? -1.0: 1.0;


	return result;
}
//---------------------------------------------------------------------------

//
#define GetHexValue_32(f) (GetHexValue((f), 32, 8))
#define GetDoubleValue_32(i) (GetDoubleValue((i), 32, 8))
#define GetHexValue_64(f) (GetHexValue((f), 64, 11))
#define GetDoubleValue_64(f) (GetDoubleValue((f), 64, 11))
//---------------------------------------------------------------------------

TCommAccura::TCommAccura()
{
	JobDataList->Add("SendBuffer"     , jbl1, &SendBuffer     );

	mpCR = new TCriticalSection;

	mpCR->Enter();

//	double d = 380.2, d2;
//	uint64_t di;
//
//	di = GetHexValue_32(d);  // hex value
//
//	di = 0x43055D90;
//	d2 = GetDoubleValue_32(di); // double value... converted hex value.

	try
	{
		LoadUtilityConfig();

		BufMsg = "";

		PC3 = new TpsmTminTCPClient(NULL);
		PC3->Host = "192.168.100.1";
		PC3->Port = 502;
		PC3->OnData = ReceiveDataPC3;
		PC3->OnConnect = OnConnect3;

		PC1 = new TpsmTminTCPClient(NULL);
		PC1->Host = "192.168.100.2";
		PC1->Port = 502;
		PC1->OnData = ReceiveDataPC1;
		PC1->OnConnect = OnConnect1;

		RecvOK = true;
		NowCmd = 0;

		InitData();

		PC3->Close();
		PC1->Close();
		//Sleep(10//00);

		PC3->Open();
		PC1->Open();

		JobDataList->Start("SendBuffer");	//2018.10.16 Add

	}
	__finally
	{
		mpCR->Leave();
	}
}
//---------------------------------------------------------------------------

TCommAccura::~TCommAccura()
{

}
//---------------------------------------------------------------------------

void TCommAccura::InitData()
{
/*
const int AcraP3_T_PW=11281;
const int AcraP3_I_PW=11026;
const int AcraP3_R_VOL=10011;
const int AcraP3_T_VOL=10015;
const int AcraP3_R_CUR=11001;
const int AcraP3_T_CUR=11005;

const int AcraP1_T_PW=10579;
const int AcraP1_I_PW=10509;
const int AcraP1_R_VOL=10011;
const int AcraP1_R_CUR=10505;
*/
	CmdList[0]  =AcraP3_T_PW		;
	CmdList[1]  =AcraP3_I_PW		;
	CmdList[2]  =AcraP3_R_VOL		;
	CmdList[3]  =AcraP3_T_VOL	;
	CmdList[4]  =AcraP3_R_CUR	;
	CmdList[5]  =AcraP3_T_CUR	;
	CmdList[6]  =AcraP3_R_LCUR	;

	CmdList[7] = AcraP3_R_VOL_THD;
	CmdList[8] = AcraP3_I_VOL_THD;
	CmdList[9] = AcraP3_T_VOL_THD;
	CmdList[10] = AcraP3_R_CUR_TDD;
	CmdList[11] = AcraP3_I_CUR_TDD;
	CmdList[12] = AcraP3_T_CUR_TDD;

	CmdList[13] =AcraP1_T_PW		;
	CmdList[14] =AcraP1_I_PW	;
	CmdList[15] =AcraP1_R_VOL	;
	CmdList[16] =AcraP1_R_CUR		;
	CmdList[17] =AcraP1_R_LCUR		;

	CmdList[18] = AcraP1_R_VOL_THD;
	CmdList[19] = AcraP1_R_CUR_TDD;
}
//---------------------------------------------------------------------------

void TCommAccura::LoadUtilityConfig()
{
	mpCR->Enter();

	try
	{
		String sPath = ExtractFilePath(Application->ExeName) + "Ini\\" + "Utility.ini";
		std::unique_ptr <TIniFile> pIni(new TIniFile(sPath));

		m_bSimulationUtility = pIni->ReadBool  ("Config","Simulation", true);
		m_sGPS_IP            = pIni->ReadString("ACCURA" ,  "GPS_IP"   , "192.168.100.1");
		m_sGPS_PORT          = pIni->ReadString("ACCURA" ,  "GPS_PORT" , "502");
		m_sUPS_IP   		 = pIni->ReadString("ACCURA" ,  "UPS_IP" , "192.168.100.2");
		m_sUPS_PORT          = pIni->ReadString("ACCURA" ,  "UPS_PORT" , "502");

		for(int i=0;i<13; i++)
		{
			m_sItemNameGps[i]  = pIni->ReadString("ITEM_GPS" ,  ("NAME" + IntToStr(i+1)) , "");
		}

		for(int i=0;i<7; i++)
		{
			m_sItemNameUps[i]  = pIni->ReadString("ITEM_UPS" ,  ("NAME" + IntToStr(i+1)) , "");
		}

//		JobDataList->Start("SendBuffer");//hcy temp
	}
	__finally
	{
		mpCR->Leave();
	}
}
//---------------------------------------------------------------------------

void __fastcall TCommAccura::OnConnect1(TObject *Sender, int Socket)
{
	int a = 0;

//2018.10.16 Add
//	InitData();
//	char func = 0x03;
//	String staddr = IntToHex(CmdList[NowCmd]-1,4);
//	char length = 0x02;
//
//	char senddata[12];
//
//	senddata[0] = 0x00;
//	senddata[1] = 0x01;
//	senddata[2] = 0x00;
//	senddata[3] = 0x00;
//	senddata[4] = 0x00;
//	senddata[5] = 0x06;
//	senddata[6] = 0x01;
//
//	senddata[7] = func;
//	senddata[8] = StrToInt("0x" + staddr.SubString(1,2));
//	senddata[9] = StrToInt("0x" + staddr.SubString(3,2));
//	senddata[10] = 0x00;
//	senddata[11] = length;
//
//	PC1->WriteBuffer(senddata,12);
}
//---------------------------------------------------------------------------

void __fastcall TCommAccura::OnConnect3(TObject *Sender, int Socket)
{
	PC1->Open();

//2018.10.16 Add
//	InitData();
//	char func = 0x03;
//	String staddr = IntToHex(CmdList[NowCmd]-1,4);
//	char length = 0x02;
//
//	char senddata[12];
//
//	senddata[0] = 0x00;
//	senddata[1] = 0x01;
//	senddata[2] = 0x00;
//	senddata[3] = 0x00;
//	senddata[4] = 0x00;
//	senddata[5] = 0x06;
//	senddata[6] = 0x01;
//
//	senddata[7] = func;
//	senddata[8] = StrToInt("0x" + staddr.SubString(1,2));
//	senddata[9] = StrToInt("0x" + staddr.SubString(3,2));
//	senddata[10] = 0x00;
//	senddata[11] = length;
//
//	PC3->WriteBuffer(senddata,12);

	JobDataList->Start("SendBuffer");
}
//---------------------------------------------------------------------------

void __fastcall TCommAccura::ReceiveDataPC3(TObject *Sender, int Socket)
{
	String sHLog = "[uCommAccura][ReciveDataPC1] - ";
	String sLog = "";

	unsigned char buff[20] = {0x00,};

	PC3->ReadBuffer(buff,20);

	AnsiString tmp = "";

	tmp += IntToHex(buff[9],2);
	tmp += IntToHex(buff[10],2);
	tmp += IntToHex(buff[11],2);
	tmp += IntToHex(buff[12],2);
	//		  + buff[10] + buff[11] + buff[12];
	uint64_t di = StrToInt("0x" + tmp);
	double d2 = GetDoubleValue_32(di); // double value... converted hex value.

	if( NowCmd == 0 || NowCmd == 13 ) d2 = di;

	valuedata[NowCmd] = d2;

	try
	{
		s_Accura[NowCmd].fData = valuedata[NowCmd];
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Accura Exception : " + e.Message + FormatFloat("0.0000000000", s_Accura[NowCmd].fData) ;
		LogException->AddLog(sLog);
	}

//	s_Accura[NowCmd].fData = valuedata[NowCmd];

	NowCmd++;
	NowCmd = NowCmd % 20;
	RecvOK = true;
}
//---------------------------------------------------------------------------

void __fastcall TCommAccura::ReceiveDataPC1(TObject *Sender, int Socket)
{
	String sHLog = "[uCommAccura][ReciveDataPC1] - ";
	String sLog = "";

	unsigned char buff[20] = {0x00,};

	PC1->ReadBuffer(buff,20);

	AnsiString tmp = "";

	tmp += IntToHex(buff[9],2);
	tmp += IntToHex(buff[10],2);
	tmp += IntToHex(buff[11],2);
	tmp += IntToHex(buff[12],2);
	//		  + buff[10] + buff[11] + buff[12];
	uint64_t di = StrToInt("0x" + tmp);


	double d2 = GetDoubleValue_32(di); // double value... converted hex value.

	if( NowCmd == 0 || NowCmd == 13 ) d2 = di;

	valuedata[NowCmd] = d2;

	try
	{
		s_Accura[NowCmd].fData = valuedata[NowCmd];
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Accura Exception : " + e.Message + FormatFloat("0.0000000000", s_Accura[NowCmd].fData) ;
		LogException->AddLog(sLog);
	}

//	s_Accura[NowCmd].fData = valuedata[NowCmd];

	NowCmd++;
	NowCmd = NowCmd % 20;
	RecvOK = true;
}
//---------------------------------------------------------------------------

void __fastcall TCommAccura::SendBuffer(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			Data->SetDelay(3000);
			Data->Seq++;
		break;

		case 1 :
			if( Data->CheckDelay() == false ) break;

//			if( PC3->SocketState != ssOpen  )
			if( PC3->SocketState != ssConnected )	//2018.10.16 Add
			{
				PC3->Close();	//2018.10.16 Add
				PC3->Open();
				Data->Seq--;
				break;
			}
//			if( PC1->SocketState != ssOpen  )
			if( PC1->SocketState != ssConnected )	//2018.10.16 Add
			{
				PC1->Close();	//2018.10.16 Add
				PC1->Open();
				Data->Seq--;
				break;
			}
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			Send();
			Data->Seq--;
		break;
	}
}
//---------------------------------------------------------------------------

void TCommAccura::Send()
{
	try
	{
	    if( PC3->SocketState == ssConnected && PC1->SocketState == ssConnected && RecvOK == true )
	    {
	    	RecvOK = false;

	    	InitData();

	    	char func = 0x03;
			String staddr = IntToHex(CmdList[NowCmd]-1,4);
			char length = 0x02;

	    	char senddata[12];

			senddata[0] = 0x00;
			senddata[1] = 0x01;
			senddata[2] = 0x00;
			senddata[3] = 0x00;
			senddata[4] = 0x00;
			senddata[5] = 0x06;
			senddata[6] = 0x01;


	    	senddata[7] = func;
	    	senddata[8] = StrToInt("0x" + staddr.SubString(1,2));
	    	senddata[9] = StrToInt("0x" + staddr.SubString(3,2));
	    	senddata[10] = 0x00;
	    	senddata[11] = length;

			if( NowCmd < 13 )
			{
				PC3->WriteBuffer(senddata,12);
			}
			else
			{
				PC1->WriteBuffer(senddata,12);
			}
			idx = 0;
		}
		else if( PC3->SocketState != ssConnected && PC1->SocketState != ssConnected)
		{
			RecvOK = true;
			idx = 0;
		}

		idx++;

		if( idx > 100 )
		{
			RecvOK = true;
			NowCmd++;
		}
	}
	catch(Exception &e)
	{
    	RecvOK = true;
		idx = 0;
    }
}
//---------------------------------------------------------------------------



















