//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevDCMotor.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

const char CMD_PIN  = 0x1A;
const char CMD_PIN_SELECT         = 0x53;
const char CMD_PIN_MOVE           = 0x4D;
const char CMD_PIN_STOP           = 0x50;
const char CMD_PIN_LIMIT          = 0x4C;
const char CMD_PIN_MONITOR        = 0x51;
const char CMD_PIN_MONITOR_REPLAY = 0x41;

// Kevin add 2014.11.05 : Pin LRA (진동 )
const char CMD_PIN_LIGHT		  = 0x49;
const char CMD_PIN_LRA			  = 0x4C;

__fastcall TDevDCMotor::TDevDCMotor()
{
	mName = "DC_MOTOR";
	// CmdName(Command Name) 정리
	//
	// MEASURE_PV : 현재값 측정
	// PV : 현재값 반환

//	VALUE_D3298F  = 0;
	STATUS_DCMOTOR = stsNone;
}
__fastcall TDevDCMotor::~TDevDCMotor()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevDCMotor::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";
	String tmpData = "";

	if( Data->CmdName == "SELECT_PIN" )
	{
		Msg = Msg + STX + CMD_PIN_SELECT + CMD_PIN + Data->Value + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	if( Data->CmdName == "MOVE_PIN" )
	{
		Msg = Msg + STX + CMD_PIN_MOVE + CMD_PIN + Data->Value + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	if( Data->CmdName == "STOP_PIN" )
	{
		Msg = Msg + STX + CMD_PIN_STOP + CMD_PIN + "000000000000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	if( Data->CmdName == "PIN_LRA" )
	{
		Msg = Msg + STX + CMD_PIN_LRA + CMD_PIN + Data->Value + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	if( Data->CmdName == "PIN_LIGHT" )
	{
		Msg = Msg + STX + CMD_PIN_LIGHT + CMD_PIN + Data->Value + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevDCMotor::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";
	int nStart = 0;
	int nEnd = 0;


	if( RecvMsg.Pos(ETX) > 0 && RecvMsg.Pos(STX) > 0 )
	{
		if( Data->CmdName == "SELECT_PIN" )
		{
			nStart = RecvMsg.Pos(CMD_PIN) + 1;
			nEnd   = RecvMsg.Pos(ETX);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_DC = tmpData;
		}
		ret = true;
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevDCMotor::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	if(Data->CmdName == "PIN" )
	{
		Value = VALUE_DC;
	}

	return Value;
}

E_COMM_STATUS TDevDCMotor::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_DCMOTOR;
}

void TDevDCMotor::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_DCMOTOR = Status;
}
//---------------------------------------------------------------------------
