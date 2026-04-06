//---------------------------------------------------------------------------

#include <vcl.h>

#pragma hdrstop

#include "clsDevT10.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)
 __fastcall TDevT10::TDevT10()
{
	mName = "T10";
	// CmdName(Command Name) 정리
	//
	// MEASURE_PV : 현재값 측정
	// PV         : 현재값 반환
	// CONNECT    : 통신 연결

	VALUE_T10  = 0;
	STATUS_T10 = stsNone;
}
__fastcall TDevT10::~TDevT10()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevT10::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";

	if( Data->CmdName == "PV" )
	{
		Msg = Msg + STX + "00100200" + ETX + "00" + CR + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "CONNECT" )
	{
		Msg = Msg + STX + "99541   " + ETX + "13" + CR + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevT10::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";
	String sSign   = "";

	int nStart = 0;
	int nEnd   = 0;

	if( Data->CmdName == "PV" )
	{
		if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(LF) > 0 )
		{
			nStart  = RecvMsg.Pos(STX);
			nEnd    = RecvMsg.Pos(LF);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart)+1);

			sSign = tmpData.SubString(8,2);

			if( sSign  == "10")
			{
				tmpData = tmpData.SubString(11,2) + "." + tmpData.SubString(13,3);
				tmpData = Trim(tmpData);
			}
			else if( sSign == "20")
			{
				tmpData = tmpData.SubString(11,3) + "." + tmpData.SubString(14,2);
				tmpData = Trim(tmpData);
			}
			else if( sSign == "30")
			{
				tmpData = tmpData.SubString(11,4) + "." + tmpData.SubString(15,1);
				tmpData = Trim(tmpData);
			}
			else if( sSign == "40")
			{
				tmpData = tmpData.SubString(11,5);
				tmpData = Trim(tmpData);
			}
			else if( sSign == "50")
			{
				tmpData = tmpData.SubString(11,5);
				tmpData = Trim(tmpData) + "0";
			}
			else if( sSign == "60")
			{

			}
			
			VALUE_T10 = Trim(tmpData);
			STATUS_T10 = stsGood;
			ret = true;
		}
	}
	else if( Data->CmdName == "CONNECT" )
    {
		if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(LF) > 0 )
		{
			STATUS_T10 = stsGood;
			ret = true;
        }
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevT10::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	if(Data->CmdName == "PV" )
	{
		Value = VALUE_T10;
	}

	return Value;
}

E_COMM_STATUS TDevT10::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_T10;
}

void TDevT10::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_T10 = Status;
}
//---------------------------------------------------------------------------
