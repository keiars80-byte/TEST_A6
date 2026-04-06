//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevCI_MCV100.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

 __fastcall TDevCI_MCV100::TDevCI_MCV100()
{
	mName = "CI_MCV100";

	VALUE_CODE  = "";
	VALUE_READ_STATUS = "NONE";
	STATUS_CI_MCV100 = stsNone;
}
__fastcall TDevCI_MCV100::~TDevCI_MCV100()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevCI_MCV100::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";

	if( Data->CmdName == "READ" )
	{
		VALUE_READ_STATUS = "NONE";
		VALUE_CODE        = "";
        Msg.sprintf("%cP%c%c%c", 0x1b, 0x00, 0xff, 0x0d);
        Data->Msg = Msg;
        Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevCI_MCV100::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;
	AnsiString Buff = RecvMsg;
	int DataLength = 0;
	String a = "";
		int Pos = 0;
//				Pos = cmd.Pos(",");
//				Src = cmd.SubString(Pos+1,cmd.Length());

	if( Data->CmdName == "READ" )
	{
		AnsiString tmp = Buff[1];
		int CRPos = Buff.Pos(CR) ;

		int Pos = Buff.Pos("V");

		if( CRPos == 0 ) return ret;
		if( tmp == "V" )
		{
			//jeonjaehoon 20171214 : VCR modify
			DataLength = Buff.Length();
//			DataLength = StrToInt(Buff.SubString(Buff.Pos("V")+1,2));

			if (Buff.Length() >= CRPos )
			{
				VALUE_CODE = Trim(Buff.SubString(4,12));
				VALUE_READ_STATUS = "OK";
				STATUS_CI_MCV100  = stsGood;
				ret = true;
			}
		}
		else if( tmp == "R" )
		{
			VALUE_READ_STATUS = "NG";
			VALUE_CODE        = "";
			STATUS_CI_MCV100  = stsGood;
			ret = true;
		}
	}
	return ret;
}
//---------------------------------------------------------------------------

String TDevCI_MCV100::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	if( Data->CmdName == "READ" )
	{
		Value = VALUE_READ_STATUS;
	}
	else if( Data->CmdName == "CODE" )
	{
		Value = VALUE_CODE;
	}

	return Value;
}

E_COMM_STATUS TDevCI_MCV100::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_CI_MCV100;
}

void TDevCI_MCV100::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_CI_MCV100 = Status;
}

