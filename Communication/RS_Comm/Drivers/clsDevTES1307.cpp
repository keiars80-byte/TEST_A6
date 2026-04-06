//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevTES1307.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevTES1307::TDevTES1307()
{
	mName = "TES1307";
	// CmdName(Command Name) 정리


	VALUE_PV_T1  = 0;
	VALUE_PV_T2  = 0;
	STATUS_TES1307 = stsNone;
}
__fastcall TDevTES1307::~TDevTES1307()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevTES1307::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";

	/*
	if( Data->CmdName == "PV" )
	{
		Msg = Msg + "MES" + CR + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	*/

	// 물어보는 명령이 없음.
	Data->Msg = Msg;
	Data->ReplyMsg = false;
}
//---------------------------------------------------------------------------

bool __fastcall TDevTES1307::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	byte Byte6, Byte7; // T1
	byte Byte8, Byte9; // T2

	int Byte6_Shift_Bit, Byte6_Remain_Bit; // T1
	int Byte8_Shift_Bit, Byte8_Remain_Bit; // T2

	int Result_T1, Result_T2;

	if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(ETX) > 0 )
	{
		//if( RecvMsg.Length() != 10 || RecvMsg.Pos(STX) > RecvMsg.Pos(ETX) )
		//( RecvMsg.Pos(STX) > RecvMsg.Pos(ETX) )
		if( RecvMsg.Length() != 10 )
		{
	    	STATUS_TES1307 = stsBad;
	    	ret = true;
	    	return ret;
	    }

	   // T1 Value
	   Byte6 = RecvMsg[6];
	   Byte7 = RecvMsg[7];

	   Byte6_Shift_Bit = ( Byte6 & 0x0f ) << 8;
	   Result_T1 = (Byte6_Shift_Bit | Byte7);

	   Byte6_Remain_Bit = Byte6 & 0xf0;

	   switch( Byte6_Remain_Bit )
	   {
		   case 128 : VALUE_PV_T1 = IntToStr(Result_T1); break;
		   case 192 : VALUE_PV_T1 = "-" + IntToStr(Result_T1); break;
		   //case 240 : VALUE_PV_T1 = ""; break;
	   }

	   // T2 Value
	   Byte8 = RecvMsg[8];
	   Byte9 = RecvMsg[9];

	   Byte8_Shift_Bit = ( Byte8 & 0x0f ) << 8;
	   Result_T2 = (Byte8_Shift_Bit | Byte9);

	   Byte8_Remain_Bit = Byte8 & 0xf0;

	   switch( Byte8_Remain_Bit )
	   {
//		   case 128 : VALUE_PV_T2 = IntToStr(Result_T2); break;
//		   case 192 : VALUE_PV_T2 = "-" + IntToStr(Result_T2); break;
//		   case 240 : VALUE_PV_T2 = ""; break;
		   case 128 : VALUE_PV_T1 = IntToStr(Result_T2); break;
		   case 192 : VALUE_PV_T1 = "-" + IntToStr(Result_T2); break;
		   //case 240 : VALUE_PV_T1 = ""; break;
	   }

		STATUS_TES1307 = stsGood;
		ret = true;
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevTES1307::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	if( Data->CmdName == "PV" && Data->Channel == 1 )
	{
		Value = VALUE_PV_T1;
	}
	else if( Data->CmdName == "PV" && Data->Channel == 2 )
	{
		Value = VALUE_PV_T2;
    }

	return Value;
}

E_COMM_STATUS TDevTES1307::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_TES1307;
}

void TDevTES1307::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_TES1307 = Status;
}
//---------------------------------------------------------------------------