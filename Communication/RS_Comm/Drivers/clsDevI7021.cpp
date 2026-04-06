//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevI7021.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevI7021::TDevI7021()
{
	mName = "I7021";
	// CmdName(Command Name) 정리

	// VOLTAGE : 출력 VOLTAGE 반환

	// CURRENT : 출력 CURRENT 반환

	VALUE_I7021_V = 0;
	VALUE_I7021_C = 0;

	STATUS_I7021 = stsNone;
}
__fastcall TDevI7021::~TDevI7021()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevI7021::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";
	double Power = 0.0;

	if( Data->CmdName == "POWER" )
	{
		Msg = Msg + "$" + IntToHex(1, 2) + "8" + "0" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_POWER" )
	{
		Power = StrToFloatDef(Data->Value, 0.0);
		Msg = Msg + "#" + IntToHex(Data->Address,2) + FormatFloat("00.000", Power ) + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "CURRENT" )
	{
		//Msg = Msg + "$" + IntToHex(1, 2) + "8" + "0" + CR;

		//Data->Msg = Msg;
		//Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_CURRENT" )
	{
		//Power = StrToFloatDef(Data->Value, 0.0);
		//Msg = Msg + "#010" + FormatFloat("0.000", Power ) + CR;

		//Data->Msg = Msg;
		//Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevI7021::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";

	int nStart = 0;
	int nEnd   = 0;

	if( Data->CmdName == "POWER" )  // ex) (!01+01.000+CR)이 들어오면 Success
	{
		if( RecvMsg.Pos('!') > 0 && RecvMsg.Pos(CR) > 0 )
		{
			nStart  = RecvMsg.Pos('!');
			nEnd    = RecvMsg.Pos(CR) + 1;
			tmpData = RecvMsg.SubString(nStart, nEnd);

			tmpData = tmpData[5] + tmpData[6] + tmpData[7] + tmpData[8] + tmpData[9] + tmpData[10];
			tmpData = Trim(tmpData);

			VALUE_I7021_V = Trim(tmpData);
			STATUS_I7021  = stsGood;
			ret = true;
		}
	}
	else if( Data->CmdName == "SET_POWER" )
	{
		if( RecvMsg.Pos('>') > 0 && RecvMsg.Pos(CR) > 0 )  // (> + CR)가 들어오면 Success
		{
			nStart  = RecvMsg.Pos('>');
			nEnd    = RecvMsg.Pos(CR) + 1;
			tmpData = RecvMsg.SubString(nStart, nEnd);

			if( tmpData[1] == '>' )
			{
				VALUE_I7021_V = Data->Value;
				STATUS_I7021  = stsGood;
				ret = true;
			}
		}
	}
	else if( Data->CmdName == "CURRENT" )  // (Value + LF)가 들어오면 Success
	{
		//
	}
	else if( Data->CmdName == "SET_CURRENT" )
	{
    	//
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevI7021::Get_Value(S_COMM_DATA *Data)
{
	String tmp = "";

	if( Data->CmdName == "POWER" )
	{
		tmp = VALUE_I7021_V;
	}
	else if( Data->CmdName == "CURRENT" )
	{
		tmp = VALUE_I7021_C;
	}

	return tmp;
}

E_COMM_STATUS TDevI7021::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_I7021;
}

void TDevI7021::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_I7021 = Status;
}
//---------------------------------------------------------------------------