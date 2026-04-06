//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevD3298F.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevD3298F::TDevD3298F()
{
	mName = "D3298F";
	// CmdName(Command Name) 정리
	//
	// MEASURE_PV : 현재값 측정
	// PV : 현재값 반환

	VALUE_D3298F  = 0;
	STATUS_D3298F = stsNone;
}
__fastcall TDevD3298F::~TDevD3298F()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevD3298F::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";

	if( Data->CmdName == "PV" )
	{
		Msg = Msg + "OR" + CR + LF;

        Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevD3298F::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";
	int nStart = 0;

	if( Data->CmdName == "PV" )
	{
		if( RecvMsg.Pos("OR") > 0 && RecvMsg.Pos(LF) > 0 )
		{
			nStart  = RecvMsg.Pos("OR") + 10;
			tmpData = RecvMsg.SubString(nStart, 7);

			if( !tmpData.Pos("Over") )
			{
				VALUE_D3298F = Trim(tmpData);
			}
			STATUS_D3298F = stsGood;
			ret = true;
		}
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevD3298F::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	if(Data->CmdName == "PV" )
	{
		Value = VALUE_D3298F;
	}

	return Value;
}

E_COMM_STATUS TDevD3298F::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_D3298F;
}

void TDevD3298F::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_D3298F = Status;
}
//---------------------------------------------------------------------------

