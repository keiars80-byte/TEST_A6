//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevLS100.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevLS100::TDevLS100()
{
	mName = "LS100";
	// CmdName(Command Name) 정리
	//
	// MEASURE_PV : 현재값 측정
	// PV         : 현재값 반환

	VALUE_LS100  = 0;
	STATUS_LS100 = stsNone;
}
__fastcall TDevLS100::~TDevLS100()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevLS100::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";

	if( Data->CmdName == "PV" )
	{
		Msg = Msg + "MES" + CR + LF;

        Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevLS100::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";
	int nStart = 0;
	int nEnd   = 0;

	if( Data->CmdName == "PV" )
	{
		if( RecvMsg.Pos("OK00,CcPH") > 0 && RecvMsg.Pos(LF) > 0 )
		{
			nStart  = RecvMsg.Pos("OK00,CcPH");
			nEnd    = RecvMsg.Pos(LF);
			tmpData = RecvMsg.SubString(nStart+9, (nEnd- nStart)-9);

			tmpData = Trim(tmpData);

			if( !tmpData.Pos("Over") )
			{
				VALUE_LS100 = Trim(tmpData);
			}
			STATUS_LS100 = stsGood;
			ret = true;
		}
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevLS100::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	if(Data->CmdName == "PV" )
	{
		Value = VALUE_LS100;
	}

	return Value;
}

E_COMM_STATUS TDevLS100::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_LS100;
}

void TDevLS100::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_LS100 = Status;
}
//---------------------------------------------------------------------------
