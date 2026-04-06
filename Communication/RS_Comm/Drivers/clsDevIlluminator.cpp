//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevIlluminator.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)


 __fastcall TDevIlluminator::TDevIlluminator()
{
	mName = "ILLUMINATOR";
	// CmdName(Command Name) 정리
	//
	// MEASURE_PV : 현재값 측정
	// PV         : 현재값 반환
	// CONNECT    : 통신 연결

	VALUE_Illuminator  = 0;
	STATUS_Illuminator = stsNone;
	ONOFF_Illuminator = "OFF";
}
__fastcall TDevIlluminator::~TDevIlluminator()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevIlluminator::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";
    double Power;
	if( Data->CmdName == "SET_POWER" )
	{
		Power = StrToFloatDef(Data->Value, 0);
		Msg = Msg + STX + FormatFloat("0", Data->Address) + FormatFloat("000",Power) + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_POWER" )
	{
		Msg = Msg + STX + FormatFloat("0", Data->Address) + "RET" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	if( Data->CmdName == "SET_ON" )
	{
		Msg = Msg + STX + FormatFloat("0", Data->Address) + FormatFloat("0", Data->Address) + "ON" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	if( Data->CmdName == "SET_OFF" )
	{
		Msg = Msg + STX + FormatFloat("0", Data->Address) + "OFF" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_ONOFF" )
	{
		Msg = Msg + STX + FormatFloat("0", Data->Address) + FormatFloat("0", Data->Address) + "RT" + ETX;// + "13" + CR + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}

}
//---------------------------------------------------------------------------

bool __fastcall TDevIlluminator::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";
	String sSign   = "";

	int nStart = 0;
	int Count = 0;
	
	if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(ETX) > 0 )
	{
		nStart = RecvMsg.Pos(STX) + 1;
		Count = RecvMsg.Pos(ETX);
		tmpData = RecvMsg.SubString(nStart,Count - 1);

		if( tmpData == NAK )
		{
			Set_Status(Data, stsBad);
			return false;
		}

		if( Data->CmdName == "GET_POWER" )
		{
			tmpData = RecvMsg.SubString(nStart+1,3);
			VALUE_Illuminator  = tmpData;
			STATUS_Illuminator = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "GET_ONOFF" )
		{
			tmpData = RecvMsg.SubString(nStart+2,2);
			if( tmpData == "ON")	ONOFF_Illuminator = "ON";
			else                    ONOFF_Illuminator = "OFF";
			STATUS_Illuminator = stsGood;
			ret = true;

		}
		else
		{
			STATUS_Illuminator = stsGood;
			ret = true;
		}
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevIlluminator::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	if(Data->CmdName == "POWER" )
	{
		Value = VALUE_Illuminator;
	}
	else if( Data->CmdName == "ONOFF")
	{
		Value = ONOFF_Illuminator;
	}

	return Value;
}

E_COMM_STATUS TDevIlluminator::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_Illuminator;
}

void TDevIlluminator::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_Illuminator = Status;
}
//---------------------------------------------------------------------------