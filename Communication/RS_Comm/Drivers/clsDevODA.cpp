//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevODA.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevODA::TDevODA()
{
	mName = "ODA";
	// CmdName(Command Name) 정리
	//
	// GET_STATE : 출력 ON/OFF 상태 반환
	// SET_STATE : 출력 ON/OFF 설정

	// GET_VOLTAGE : 출력 VOLTAGE 반환
	// SET_VOLTAGE : 출력 VOLTAGE 설정

	// GET_CURRENT : 출력 CURRENT 반환
	// SET_CURRENT : 출력 CURRENT 설정

	VALUE_ODA_S = 0;
	VALUE_ODA_V = 0;
	VALUE_ODA_C = 0;
	
	STATUS_ODA = stsNone;
}
__fastcall TDevODA::~TDevODA()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevODA::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";
	double Power = 0.0;

	if( Data->CmdName == "STATE" )
	{
		Msg = Msg + "OUTPut:STATe?" + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_STATE" )
	{
		Msg = Msg + "OUTPut:STATe " + Data->Value + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = false;
	}
	else if( Data->CmdName == "VOLTAGE" )
	{
		Msg = Msg + "SOURce:VOLTage?" + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_VOLTAGE" )
	{
		Power = StrToFloatDef(Data->Value, 0.0);
		Msg = Msg + "SOURce:VOLTage " + FormatFloat("00.000", Power ) + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = false;
	}
	else if( Data->CmdName == "CURRENT" )
	{
		Msg = Msg + "SOURce:CURRent?" + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_CURRENT" )
	{
		Power = StrToFloatDef(Data->Value, 0.0);
		Msg = Msg + "SOURce:CURRent " + FormatFloat("00.000", Power ) + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = false;
    }	
}
//---------------------------------------------------------------------------

bool __fastcall TDevODA::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";
	String sSign   = "";

	int nStart = 0;
	int nEnd   = 0;

	if( Data->CmdName == "STATE" )         // (0 + LF) or (1 + LF)가 들어오면 Success
	{
		if( RecvMsg.Pos(LF) > 1 )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(LF);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_ODA_S = Trim(tmpData);
			STATUS_ODA  = stsGood;
			ret = true;
		}
	}
	else if( Data->CmdName == "VOLTAGE" )  // (Value + LF)가 들어오면 Success
    {
		if( RecvMsg.Pos(LF) > 4 )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(LF);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_ODA_V = Trim(tmpData);   
			STATUS_ODA  = stsGood;
			ret = true;
        }
	}
	else if( Data->CmdName == "CURRENT" )  // (Value + LF)가 들어오면 Success
    {
		if( RecvMsg.Pos(LF) > 4 )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(LF);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_ODA_C = Trim(tmpData);   // Error 무시하고 0으로 대체
			STATUS_ODA  = stsGood;
			ret = true;
        }
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevODA::Get_Value(S_COMM_DATA *Data)
{
	String tmp = "";

	if( Data->CmdName == "STATE" )
	{
		tmp = VALUE_ODA_S;
	}
	else if( Data->CmdName == "VOLTAGE" )
	{
		tmp = VALUE_ODA_V;
	}
	else if( Data->CmdName == "CURRENT" )
	{
		tmp = VALUE_ODA_C;
	}

	return tmp;
}

E_COMM_STATUS TDevODA::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_ODA;
}

void TDevODA::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_ODA = Status;
}
//---------------------------------------------------------------------------