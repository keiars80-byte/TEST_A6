//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "clsDevESS6008.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

__fastcall TDevESS6008::TDevESS6008()
{
	mName = "ESS6008";

	STATUS_ESS6008 = stsNone;

	ESS6008_VOLT  		= 0;
	ESS6008_COUNT  		= 0;
	ESS6008_INTERVAL  	= 0;
}
__fastcall TDevESS6008::~TDevESS6008()
{

}
void __fastcall TDevESS6008::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";
	AnsiString hexTemp = "";
	float  Temp_SV = 0.0;

	if( Data->CmdName == "SET_ENQ")
	{
     	Msg = Msg + STX + ENQ + ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
    }
	else if( Data->CmdName == "SET_PN" )
	{
		Msg = Msg + STX + "PC" + Data->Value + ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_START" )
	{
		Msg = Msg + STX + "CA" + ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_STOP" )
	{
		Msg = Msg + STX + "CB" + ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
    }
	else if( Data->CmdName == "SET_VOLT" )
	{
		Temp_SV = StrToFloatDef(Data->Value, 0.0);

		if( Temp_SV < 0 )
		{
			Temp_SV = Temp_SV * -1;
		}

		Msg = Msg + STX + "PD" + FormatFloat("0", Temp_SV * 100 ) +ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_INTERVAL")
	{
		Temp_SV = StrToFloatDef(Data->Value, 0.0);

		Msg = Msg + STX + "PF"  + FormatFloat("0",Temp_SV * 10) + ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_COUNT" )
	{
		Msg = Msg + STX + "PE" + Data->Value + ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_VOLT" )
	{
		Msg = Msg + STX + "QD" + ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_COUNT" )
	{
		Msg = Msg + STX + "QE" + Data->Value + ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_INTERVAL" )
	{
		Msg = Msg + STX + "QF" + Data->Value + ETX + GD;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}

bool __fastcall TDevESS6008::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";
	int nStart = 0;
	int Count = 0;

	//------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
	TStringList *Recv_Data   = new TStringList;
	TStringList *Recv_Data_1 = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;
	//------------------------------------------------------------------

	try
	{
		if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(ETX) > 0 )
	    {
			nStart  = RecvMsg.Pos(STX) + 1;
			Count   = RecvMsg.Pos(ETX);
			tmpData = RecvMsg.SubString(nStart,Count - 2);

			if( Data->CmdName == "GET_VOLT" )
	    	{
//	    		tmpSeparators << ',';
//				tmpData = Trim(tmpData);
//				ExtractStrings(tmpSeparators, tmpWhiteSpace, tmpData.c_str(), Recv_Data);

				tmpData = tmpData.SubString(tmpData.Pos("D")+1, tmpData.Length());
				tmpData = Trim(tmpData);

				ESS6008_VOLT = StrToFloatDef(tmpData,0);
			}
			else if( Data->CmdName == "GET_COUNT"  )
			{
				tmpData = tmpData.SubString(tmpData.Pos("E")+1, tmpData.Length());
				tmpData = Trim(tmpData);

				ESS6008_COUNT = StrToFloatDef(tmpData,0);
			}
			else if( Data->CmdName == "GET_INTERVAL"  )
			{
				tmpData = tmpData.SubString(tmpData.Pos("F")+1, tmpData.Length());
				tmpData = Trim(tmpData);

				ESS6008_INTERVAL = StrToIntDef(tmpData,0);
			}
		}
		ret = true;
	}
	catch(...)
	{
		if( Recv_Data  ) delete Recv_Data;
		if( Recv_Data_1) delete Recv_Data_1;
		return false;
	}

	if( Recv_Data  ) delete Recv_Data;
	if( Recv_Data_1) delete Recv_Data_1;

	return ret;
}
//---------------------------------------------------------------------------
String TDevESS6008::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	if( Data->CmdName == "GET_VOLT" )
	{
		Value = FormatFloat("0.00",ESS6008_VOLT / 100);
	}
	else if( Data->CmdName == "GET_COUNT" )
	{
		Value = IntToStr( ESS6008_COUNT );
	}
	else if( Data->CmdName == "GET_INTERVAL" )
	{
		Value = FormatFloat("0.0", ESS6008_INTERVAL / 10 );
	}

	return Value;
}

E_COMM_STATUS TDevESS6008::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_ESS6008;
}

void TDevESS6008::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_ESS6008 = Status;
}

