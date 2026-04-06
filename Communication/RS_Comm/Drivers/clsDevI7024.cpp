//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevI7024.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevI7024::TDevI7024()
{
	mName = "I7024";
	// CmdName(Command Name) 정리

	// GET_VOLTAGE : 출력 VOLTAGE 반환
	// SET_VOLTAGE : 출력 VOLTAGE 설정

	// GET_CURRENT : 출력 CURRENT 반환
	// SET_CURRENT : 출력 CURRENT 설정

	for( int i = 0; i < 256; i++ )
	{
		for ( int j = 0; j < 4; j++ )
		{
		    VALUE_I7024_V[i][j] = 0;
		    VALUE_I7024_C[i][j] = 0;

			STATUS_I7024[i][j] = stsNone;
        }
	}
}
__fastcall TDevI7024::~TDevI7024()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevI7024::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";
	double Power = 0.0;

	if( Data->CmdName == "VOLTAGE" )
	{
		Msg = Msg + "$" + IntToHex(1, 2) + "8" + "0" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_VOLTAGE" )
	{
		Power = StrToFloatDef(Data->Value, 0.0);
		Msg = Msg + "#010" + FormatFloat("0.000", Power ) + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "CURRENT" )
	{
		//Msg = Msg + "SOURce:CURRent?" + LF;

		//Data->Msg = Msg;
		//Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_CURRENT" )
	{
		//Power = StrToFloatDef(Data->Value, 0.0);
		//Msg = Msg + "SOURce:CURRent " + FormatFloat("00.000", Power ) + LF;

		//Data->Msg = Msg;
		//Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevI7024::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";

	int nStart = 0;
	int nEnd   = 0;

	if( Data->CmdName == "VOLTAGE" ) // ex) (!01+01.000+CR)이 들어오면 Success
	{
		if( RecvMsg.Pos('!') > 0 && RecvMsg.Pos(CR) > 0 )
		{
			nStart  = RecvMsg.Pos('!');
			nEnd    = RecvMsg.Pos(CR) + 1;
			tmpData = RecvMsg.SubString(nStart, nEnd);

			tmpData = tmpData[5] + tmpData[6] + tmpData[7] + tmpData[8] + tmpData[9] + tmpData[10];
			tmpData = Trim(tmpData);

			VALUE_I7024_V[Data->Address][Data->Channel] = Trim(tmpData);
			STATUS_I7024[Data->Address][Data->Channel]  = stsGood;
			ret = true;
		}
	}
	else if( Data->CmdName == "SET_VOLTAGE" ) // (> + CR)가 들어오면 Success
	{
		if( RecvMsg.Pos('>') > 0 && RecvMsg.Pos(CR) > 0 )
		{
			nStart  = RecvMsg.Pos('>');
			nEnd    = RecvMsg.Pos(CR) + 1;
			tmpData = RecvMsg.SubString(nStart, nEnd);

			if( tmpData[1] == '>' )
			{
				VALUE_I7024_V[Data->Address][Data->Channel] = Data->Value;
				STATUS_I7024[Data->Address][Data->Channel]  = stsGood;
				ret = true;
			}
		}
	}
	else if( Data->CmdName == "CURRENT" )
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

String TDevI7024::Get_Value(S_COMM_DATA *Data)
{
	String tmp = "";

	if( Data->CmdName == "VOLTAGE" )
	{
		tmp = VALUE_I7024_V[Data->Address][Data->Channel];
	}
	else if( Data->CmdName == "CURRENT" )
	{
		tmp = VALUE_I7024_C[Data->Address][Data->Channel];
	}

	return tmp;
}

E_COMM_STATUS TDevI7024::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_I7024[Data->Address][Data->Channel];
}

void TDevI7024::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_I7024[Data->Address][Data->Channel] = Status;
}
//---------------------------------------------------------------------------