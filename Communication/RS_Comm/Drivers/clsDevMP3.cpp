//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevMP3.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevMP3::TDevMP3()
{
	mName = "MP3";
	// CmdName(Command Name) 정리
	//
	// PV     : 현재값 반환

	for( int i = 0; i < 100; i++ )
	{
		VALUE_MP3[i]  = 0;
		STATUS_MP3[i] = stsNone;
	}
}
__fastcall TDevMP3::~TDevMP3()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevMP3::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";

	if( Data->CmdName == "PV" && Data->Value == "" )
	{
		Msg = Msg + STX + FormatFloat("00", Data->Address) + "R18" + ETX + ZERO;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevMP3::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";
	int nStart = 0;
	int nEnd   = 0;

	if( Data->CmdName == "PV" && Data->Value == "" )
	{
		if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(ETX) > 0 )
		{
			nStart  = RecvMsg.Pos(STX);
			nEnd    = RecvMsg.Pos(ETX);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart) + 1);

			if( tmpData.Length() < 14 )
			{
				return ret = false;
			}

			switch( tmpData[8] )
			{
				case 0x30 : tmpData = tmpData.SubString(9,3) + "." + tmpData.SubString(12,3); break;
				case 0x31 : tmpData = tmpData.SubString(9,4) + "." + tmpData.SubString(13,2); break;
				case 0x32 : tmpData = tmpData.SubString(9,5) + "." + tmpData.SubString(14,1); break;
				case 0x33 : tmpData = tmpData.SubString(9,6); break;
			}

			VALUE_MP3[Data->Address]  = Trim(tmpData);
			STATUS_MP3[Data->Address] = stsGood;
			ret = true;
		}
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevMP3::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	if( Data->CmdName == "PV" )
	{
		Value = VALUE_MP3[Data->Address];
	}

	return Value;
}

E_COMM_STATUS TDevMP3::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_MP3[Data->Address];
}

void TDevMP3::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_MP3[Data->Address] = Status;
}
//---------------------------------------------------------------------------
