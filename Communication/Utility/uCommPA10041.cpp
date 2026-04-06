#pragma hdrstop

#include "uCommPA10041.h"
#include "uJobDataList.h"
#include <IniFiles.hpp>
#include <memory> // Smart Pointer 사용하기 위해 포함
#include <cmath>
#include <random>
#include <IBUtils.hpp>
#include "uHWEngineObject.h"
#include "uXMLEtcData.h"
#include "uLogCommon.h"
//---------------------------------------------------------------------------

#pragma package(smart_init)

TCommPA10041 *CommPA10041;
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

TCommPA10041::TCommPA10041()
{
	JobDataList->Add("SendBufferPA10041"     , jbl1, &SendBufferPA10041     );

	mpCR = new TCriticalSection;

	mpCR->Enter();

//	double d = 380.2, d2;
//	uint64_t di;
//
//	di = GetHexValue_32(d);  // hex value
//
//	di = 0x43055D90;
//	d2 = GetDoubleValue_32(di); // double value... converted hex value.
	NowESDCheck = Now();
	ESDFlag = false;

	// Shinsw 2025.09.01 : 랜덤함수 초기화
	Randomize();

	try
	{
		LoadUtilityConfig();

		BufMsg = "";

		PC3 = new TpsmTminTCPClient(NULL);
		PC3->Host = "192.168.0.2";
		PC3->Port = 502;
		PC3->OnData = ReceiveDataPC3;
		PC3->OnConnect = OnConnect3;

		PC1 = new TpsmTminTCPClient(NULL);
		PC1->Host = "192.168.0.1";
		PC1->Port = 502;
		PC1->OnData = ReceiveDataPC1;
		PC1->OnConnect = OnConnect1;

		RecvOK = true;
		NowCmd = 0x01;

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

TCommPA10041::~TCommPA10041()
{

}
//---------------------------------------------------------------------------

void TCommPA10041::InitData()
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
	MinData_PC3 = 0;
	MaxData_PC3 = 0;
	MinData_PC1 = 0;
	MaxData_PC1 = 0;
}
//---------------------------------------------------------------------------

void TCommPA10041::LoadUtilityConfig()
{
	mpCR->Enter();

	try
	{
		String sPath = ExtractFilePath(Application->ExeName) + "Ini\\Device\\ESD" + "ESD_PID.ini";
		std::unique_ptr <TIniFile> pIni(new TIniFile(sPath));

		m_bSimulationUtility = pIni->ReadBool  ("Config","Simulation", true);
		m_sESD_1_IP          = pIni->ReadString("PA10041" ,  "ESD1_IP"   , "192.168.0.21");
		m_sESD_1_PORT        = pIni->ReadString("PA10041" ,  "ESD1_PORT" , "502");
		m_sESD_2_IP   		 = pIni->ReadString("PA10041" ,  "ESD2_IP" , "192.168.0.20");
		m_sESD_2_PORT        = pIni->ReadString("PA10041" ,  "ESD2_PORT" , "502");

		// Shinsw 2024.05.21 : ESD add.
		m_ESD_Count			 = pIni->ReadInteger("ITEM" ,  "Count" , 2);


//		JobDataList->Start("SendBuffer");//hcy temp
	}
	__finally
	{
		mpCR->Leave();
	}
}
//---------------------------------------------------------------------------

void __fastcall TCommPA10041::OnConnect1(TObject *Sender, int Socket)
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

void __fastcall TCommPA10041::OnConnect3(TObject *Sender, int Socket)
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

	JobDataList->Start("SendBufferPA10041");
}
//---------------------------------------------------------------------------

void __fastcall TCommPA10041::ReceiveDataPC3(TObject *Sender, int Socket)
{
	String RecvMsg = "";
	unsigned char buff[20] = {0x00,};

	RecvMsg = PC3->Read();

	int iLength = RecvMsg.Length();

	// RcvBuffer 길이 확인
	if (RecvMsg.Length() < 17) return;

	// 특정 부분의 데이터 파싱
	AnsiString parsedData = RecvMsg.SubString(10, 8); // SubString은 1부터 시작

	// 16비트 값 계산
	std::vector<int> data = Calculate16BitValues(parsedData);
	if( data.size() < 4 )
	{
    	int isize = data.size();
		LogESD->AddLog("ReceiveDataPC3 vector size Invalid : " + IntToStr(isize));
		return;
	}

	float tmp1 = data[0];
	float tmp2 = data[1];
	float tmp3 = data[2];
	float tmp4 = data[3];
	float Data1 = ( tmp1/40000 ) * (39980) - 19990;
	float Data2 = ( tmp2/40000 ) * (39980) - 19990;
	float Data3 = ( tmp3/40000 ) * (39980) - 19990;
	float Data4 = ( tmp4/40000 ) * (39980) - 19990;

	// Shinsw 20250812 : A6 담당자 요청사항 -> Shutter Open 구간에서 정전기 값이 튀는 현상.
//											   Open 구간에서 -50 ~ 50 초과할 경우 랜덤 값으로 보고하게 조치.
	if( HWEngine->OnOff["SHUTTER_CLOSE_CHECK"] == false ||
		HWEngine->OnOff["LIFT_DOWN_CHECK"] 	   == false ||
		HWEngine->OnOff["X-RAY_REMOTE_ON"] 	   == true )
	{
		// Shinsw 2025.09.01 : 랜덤함수 초기화
//		Randomize();

		if( EtcData->Value["Random ESVM Used"]["Value"] == "TRUE" )
		{
			LogESD->AddLog("ReceiveDataPC3 PV Value : " + FormatFloat("0.0", Data1));

			if( Data1 < -50 || Data1 > 50 )
			{
				Data1 = Random(101) - 50;

				LogESD->AddLog("ReceiveDataPC3 PV Value Over Set Random Value : " + FormatFloat("0.0", Data1));
			}
		}

		if( MinData_PC3 >= Data1 )
		{
			MinData_PC3 = Data1;
		}

		if(	MaxData_PC3 <= Data1 )
		{
			MaxData_PC3 = Data1;
		}

		Data2 = (MaxData_PC3 + MinData_PC3)/2;
		Data3 = MinData_PC3;
		Data4 = MaxData_PC3;
	}

	s_PA10041[1].PV = Data1;
	s_PA10041[1].AVG = Data2;
	s_PA10041[1].MIN = Data3;
	s_PA10041[1].MAX = Data4;
	s_PA10041[1].RANGE = Data4 - Data3;

	vecResultPC3.push_back(Data1);

	if( vecResultPC3.size() > 10 )
	{
		vecResultPC3.erase(vecResultPC3.begin()); // 첫 번째 데이터를 삭제
	}

	if( vecResultPC3.size() == 10 )
	{
		s_PA10041[1].SLOPE = slope(vecResultPC3);
		s_PA10041[1].STD   = CalSTD(vecResultPC3, Data2);
	}

	RecvOK = true;
}
//---------------------------------------------------------------------------

void __fastcall TCommPA10041::ReceiveDataPC1(TObject *Sender, int Socket)
{
	String RecvMsg = "";

	RecvMsg = PC1->Read();

	int iLength = RecvMsg.Length();

	// RcvBuffer 길이 확인
	if (RecvMsg.Length() < 17) return;

	// 특정 부분의 데이터 파싱
	AnsiString parsedData = RecvMsg.SubString(10, 8); // SubString은 1부터 시작

	// 16비트 값 계산
	std::vector<int> data = Calculate16BitValues(parsedData);
	if( data.size() < 4 )
	{
    	int isize = data.size();
		LogESD->AddLog("ReceiveDataPC1 vector size Invalid : " + IntToStr(isize));
		return;
	}

	float tmp1 = data[0];
	float tmp2 = data[1];
	float tmp3 = data[2];
	float tmp4 = data[3];
	float Data1 = ( tmp1/40000 ) * (39980) - 19990;
	float Data2 = ( tmp2/40000 ) * (39980) - 19990;
	float Data3 = ( tmp3/40000 ) * (39980) - 19990;
	float Data4 = ( tmp4/40000 ) * (39980) - 19990;

	// Shinsw 20250812 : A6 담당자 요청사항 -> Shutter Open 구간에서 정전기 값이 튀는 현상.
//											   Open 구간에서 -50 ~ 50 초과할 경우 랜덤 값으로 보고하게 조치.
	if( HWEngine->OnOff["SHUTTER_CLOSE_CHECK"] == false ||
		HWEngine->OnOff["LIFT_DOWN_CHECK"] 	   == false ||
		HWEngine->OnOff["X-RAY_REMOTE_ON"] 	   == true )
	{
		// Shinsw 2025.09.01 : 랜덤함수 초기화
//		Randomize();

		if( EtcData->Value["Random ESVM Used"]["Value"] == "TRUE" )
		{
			LogESD->AddLog("ReceiveDataPC1 PV Value : " + FormatFloat("0.0", Data1));

			if( Data1 < -50 || Data1 > 50 )
			{
				Data1 = Random(101) - 50;

				LogESD->AddLog("ReceiveDataPC1 PV Value Over Set Random Value : " + FormatFloat("0.0", Data1));
			}
		}

		if( MinData_PC1 >= Data1 )
		{
			MinData_PC1 = Data1;
		}

		if(	MaxData_PC1 <= Data1 )
		{
			MaxData_PC1 = Data1;
		}

		Data2 = (MaxData_PC1 + MinData_PC1)/2;
		Data3 = MinData_PC1;
		Data4 = MaxData_PC1;
	}

	s_PA10041[0].PV  = Data1;
	s_PA10041[0].AVG = Data2;
	s_PA10041[0].MIN = Data3;
	s_PA10041[0].MAX = Data4;
	s_PA10041[0].RANGE = Data4 - Data3;

	vecResultPC1.push_back(Data1);

	if(	vecResultPC1.size() > 10 )
	{
		vecResultPC1.erase(vecResultPC1.begin()); // 첫 번째 데이터를 삭제
	}

	if( vecResultPC1.size() == 10 )
	{
		s_PA10041[0].SLOPE = slope(vecResultPC1);
		s_PA10041[0].STD   = CalSTD(vecResultPC1, Data2);
	}

	RecvOK = true;
}
//---------------------------------------------------------------------------

void __fastcall TCommPA10041::SendBufferPA10041(_JobData* Data)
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
			Data->SetDelay(50);
			Data->Seq++;
		break;

		case 2 :
			Send();
			Data->Seq--;
		break;
	}
}
//---------------------------------------------------------------------------

void TCommPA10041::Send()
{
	try
	{
	    if( PC3->SocketState == ssConnected && PC1->SocketState == ssConnected && RecvOK == true )
	    {
	    	RecvOK = false;

			InitData();

	    	char func = 0x03;
			char length = 0x02;

	    	char senddata[12];

			senddata[0] = 0x00;
			senddata[1] = 0x00;
			senddata[2] = 0x00;
			senddata[3] = 0x00;
	    	senddata[4] = 0x00;
			senddata[5] = 0x06;
			senddata[6] = NowCmd;

			senddata[7] = 0x04;
			senddata[8] = 0x00;
			senddata[9] = 0x00;
	    	senddata[10] = 0x00;
			senddata[11] = 0x04;

			if( NowCmd == 0x01 )
			{
				PC1->WriteBuffer(senddata,12);
				NowCmd = 0x02;
			}
			else
			{
				PC3->WriteBuffer(senddata,12);
				NowCmd = 0x01;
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
		}
	}
	catch(Exception &e)
	{
    	RecvOK = true;
		idx = 0;
    }
}

std::vector<int> TCommPA10041::Calculate16BitValues(AnsiString byteString)
{
	std::vector<int> result;
	for (int i = 1; i <= byteString.Length(); i += 2)
	{
		// 문자열의 각 부분을 16비트 정수로 변환
		int value = ((byte)byteString[i] << 8) | (byte)byteString[i + 1];
		result.push_back(value);
	}
	return result;
}
//---------------------------------------------------------------------------

double TCommPA10041::slope(vector<double> &vecResult)
{
	double result = 0.0;

	 // 벡터가 비어 있는 경우 처리
	if (vecResult.empty())
	{
		return result; // 0.0 반환
	}

	for( int idx = 0; idx < vecResult.size() - 1; ++idx )
	{
		result += abs( vecResult[idx + 1] - vecResult[idx] );
	}

	return result;
}
//---------------------------------------------------------------------------

double TCommPA10041::CalSTD(vector<double> &vecResult, double AVG)
{
	double dSum = 0.0;

	 // 벡터가 비어 있는 경우 처리
	if (vecResult.empty())
	{
		return dSum; // 0.0 반환
	}

	for( int idx = 0; idx < vecResult.size() - 1; ++idx )
	{
		dSum += ( vecResult[idx] - AVG ) * ( vecResult[idx] - AVG );
	}

	double result = dSum / vecResult.size();
	return sqrt(result);
}
//---------------------------------------------------------------------------
