//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevI7107.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

__fastcall TDevI7107::TDevI7107()
{
	mName = "I7107";
	// CmdName(Command Name) 정리

	// GET_VOLTAGE : 출력 VOLTAGE 반환

	for( int i = 0; i < 10; i++ )
	{
		for ( int j = 0; j < 8; j++ )
		{
			VALUE_I7107_V[i][j] = 0;

			STATUS_I7107[i][j] = stsNone;
		}
	}
}
//---------------------------------------------------------------------------

__fastcall TDevI7107::~TDevI7107()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevI7107::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";

	if( Data->CmdName == "READ" )
	{
		Msg = Msg + "#" + FormatFloat("00",Data->Address) + CR;
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevI7107::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	int iLength = RecvMsg.Length();
	int iDataSize = 7;

//	unsigned char chartmp;
//	chartmp=sCmd[iLength-1];
//	if(chartmp!=CR) return;

//	if(iLength != 58){
//		return false;
//	}

	int nS = RecvMsg.Pos(">");	// 1 or more
	int nE = RecvMsg.Pos(CR);	// 58 or more
	if( 57 < iLength && 0 < nS && 57 < nE )
	{
		AnsiString sSub;
		int nI = 0;
		for( int i = 0; i < 8; i++ )
		{
			int j	= i *iDataSize +2; // 2, 9, 16, 23, 30, 37, 44, 51
			sSub    = RecvMsg.SubString(j, iDataSize);
			VALUE_I7107_V[Data->Address][i] = sSub;
			STATUS_I7107[Data->Address][i] = stsGood;
		}
	}

	return true;
}
//---------------------------------------------------------------------------

String TDevI7107::Get_Value(S_COMM_DATA *Data)
{
	String tmp = "";

	if( Data->CmdName == "VALUE" )
	{
		tmp = VALUE_I7107_V[Data->Address][Data->Channel];
	}

	return tmp;
}
//---------------------------------------------------------------------------

E_COMM_STATUS TDevI7107::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_I7107[Data->Address][Data->Channel];
}
//---------------------------------------------------------------------------

void TDevI7107::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_I7107[Data->Address][Data->Channel] = Status;
}
//---------------------------------------------------------------------------