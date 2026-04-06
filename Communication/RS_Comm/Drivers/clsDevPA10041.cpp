//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "clsDevPA10041.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

__fastcall TDevPA10041::TDevPA10041()
{
	mName = "PA10041";
	// CmdName(Command Name) 정리
}
//---------------------------------------------------------------------------

__fastcall TDevPA10041::~TDevPA10041()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevPA10041::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";
    char Buf[12] = { 0x00, };
	if( Data->CmdName == "READ" )
	{
		Buf[0] = 0x00;
		Buf[1] = 0x00;
		Buf[2] = 0x00;
		Buf[3] = 0x00;
		Buf[4] = 0x00;
		Buf[5] = 0x06;
		Buf[6] = 0x01;
		Buf[7] = 0x04;
		Buf[8] = 0x00;
		Buf[9] = 0x00;
		Buf[10] = 0x00;
		Buf[11] = 0x04;
		Msg = Msg + Buf[0] + Buf[1] + Buf[2] + Buf[3] + Buf[4] + Buf[5] + Buf[6] + Buf[7] +
			  + Buf[8] + Buf[9] + Buf[10] + Buf[11] + Buf[12];

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevPA10041::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	int iLength = RecvMsg.Length();

	// RcvBuffer 길이 확인
	if (RecvMsg.Length() < 17) return false;

	// 특정 부분의 데이터 파싱
	AnsiString parsedData = RecvMsg.SubString(10, 8); // SubString은 1부터 시작합니다.

    // 16비트 값 계산
	std::vector<int> data = Calculate16BitValues(parsedData);

	Data->CmdName = "PV";
	Set_Value(Data, data[0]);

	Data->CmdName = "AVG";
	Set_Value(Data, data[1]);

	Data->CmdName = "MIN";
	Set_Value(Data, data[2]);

	Data->CmdName = "MAX";
	Set_Value(Data, data[3]);

	return true;
}
//---------------------------------------------------------------------------

String TDevPA10041::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	std::vector<S_PA1004_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address )
		{
			std::vector<S_PA1004_VALUE*>::iterator p = (*v)->Value.begin();

			while( p != (*v)->Value.end() )
			{
				if( (*p)->CmdName == Data->CmdName )
				{
					Value = (*p)->Value;
					return Value;
				}
				++p;
			}
		}
		++v;
	}

	return NULL;
}
//---------------------------------------------------------------------------

void TDevPA10041::Set_Value(S_COMM_DATA *Data, String Value)
{
	std::vector<S_PA1004_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address )
		{
			std::vector<S_PA1004_VALUE*>::iterator p = (*v)->Value.begin();

			while( p != (*v)->Value.end() )
			{
				if( (*p)->CmdName == Data->CmdName )
				{
					(*p)->Value = Value;
					return;
				}
				++p;
			}
		}
		++v;
	}

    // 데이터를 저장할 공간이 생성되있지 않으므로 생성하고 저장.
	Create(Data);

	v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address )
		{
			std::vector<S_PA1004_VALUE*>::iterator p = (*v)->Value.begin();

			while( p != (*v)->Value.end() )
			{
				if( (*p)->CmdName == Data->CmdName )
				{
					(*p)->Value = Value;
					return;
				}
				++p;
			}
		}
		++v;
	}
}
std::vector<int> TDevPA10041::Calculate16BitValues(AnsiString byteString)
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
