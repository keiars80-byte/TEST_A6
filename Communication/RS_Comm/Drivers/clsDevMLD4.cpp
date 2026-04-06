//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevMLD4.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevMLD4::TDevMLD4()
{
	mName = "MLD4";
	Init();
}
__fastcall TDevMLD4::~TDevMLD4()
{

}
//---------------------------------------------------------------------------

void TDevMLD4::Init()
{
	for(int i = 0; i < C_MLD4_MAX_ADDR; i++)
	{
		for(int j = 0; j < C_MLD4_MAX_CH; j++)
		{
			STATUS_MLD4[i][j] = stsNone;
			VALUE_MLD4[i][j].PV = 0;
			VALUE_MLD4[i][j].SV = 0;
			VALUE_MLD4[i][j].MV = 0;
			VALUE_MLD4[i][j].AT = false;
			VALUE_MLD4[i][j].RS = false;
		}
    }
}

#define C_MLD4_REG_PV 1
#define C_MLD4_REG_SV 6
#define C_MLD4_REG_MV 11
#define C_MLD4_REG_AT 41
#define C_MLD4_REG_RS 46

void __fastcall TDevMLD4::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";
	int DReg = 0;

	if( Data->Value == "" )
	{
		if( Data->CmdName == "PV" )
	    {
			DReg = 1 + Data->Channel;
		}
		else if( Data->CmdName == "SV" )
		{
			DReg = 6 + Data->Channel;
		}
		else if( Data->CmdName == "RH_MV" )
	    {
	    	DReg = 11 + Data->Channel;
		}
		else if( Data->CmdName == "ATE" )
		{
			DReg = 41 + Data->Channel;
		}
		else if( Data->CmdName == "RUN_STOP" )
		{
			DReg = 46;
		}

		else if (Data->CmdName == "DR")      	//kog add 2020.4.27
		{
			DReg = 164 +  100 * Data->Channel ;
		}

		if( DReg != 0 )
		{
			Msg = Msg + STX + FormatFloat("00",Data->Address) + "DRR,01," + FormatFloat("0000",DReg) + CR + LF;

			Data->Msg = Msg;
			Data->ReplyMsg = true;
		}
		else
		{
			Data->Msg = "";
			Data->ReplyMsg = false;
		}
	}
	else
	{
		String Value = "";

		if( Data->CmdName == "SV" )
		{
			float tmpValue = StrToFloat(Data->Value);

			DReg = 6 + Data->Channel;
			Value = IntToHex((int)tmpValue,4);
			Value = Value.SubString(Value.Length()-3,4);
		}
		else if( Data->CmdName == "ATE" )
		{
			DReg = 41 + Data->Channel;
			Value = IntToHex(StrToInt(Data->Value),4);
		}
		else if( Data->CmdName == "RUN_STOP" )
		{
			DReg = 46;

			//TM2  : RUN = 0 , STOP = 1
			//MLD4 : RUN = 1 , STOP = 0
			if( Data->Value == "0") Data->Value = "1";
			else					Data->Value = "0";
			Value = IntToHex(StrToInt(Data->Value),4);
		}
		else if( Data->CmdName == "DR" )
		{
			DReg = 164 + 100 * Data->Channel;
            Value = IntToHex(StrToInt(Data->Value),4);
		}
		else
		{
			Data->Msg = "";
			Data->ReplyMsg = false;
			return;
		}

		if( DReg != 0 )
		{
			Msg = Msg + STX + FormatFloat("00",Data->Address) + "DWR,01," + FormatFloat("0000",DReg) + "," + Value + CR + LF;

			Data->Msg = Msg;
			Data->ReplyMsg = true;
		}
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevMLD4::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(LF) > 0 )
	{
		if( RecvMsg.Pos("NG" ) > 0 )
		{

		}
		else
		{
			if( RecvMsg.Pos("DRR") > 0 )
			{
				int pos = RecvMsg.Pos("DRR");

				String Buf = RecvMsg.SubString(pos+7,4);
				String format = "0x";

				if( Buf.Pos("F") == 1 ) format = "0xFFFF";

				if( Data->CmdName == "PV" )
				{
					float tmpValue = StrToInt(format + Buf);
					VALUE_MLD4[Data->Address][Data->Channel].PV = tmpValue;
				}
				else if( Data->CmdName == "SV" )
		    	{
					int tmpValue = StrToInt(format + Buf);
					VALUE_MLD4[Data->Address][Data->Channel].SV = tmpValue;
		    	}
		    	else if( Data->CmdName == "RH_MV" )
				{
					float tmpValue = StrToInt(format + Buf);
					VALUE_MLD4[Data->Address][Data->Channel].MV = tmpValue;
		    	}
		    	else if( Data->CmdName == "ATE" )
		    	{
					int tmpValue = StrToInt(format + Buf);
					VALUE_MLD4[Data->Address][Data->Channel].AT = tmpValue == 0 ? false : true;
				}
				else if( Data->CmdName == "RUN_STOP" )
				{
					int tmpValue = StrToInt(format + Buf);
					VALUE_MLD4[Data->Address][Data->Channel].RS = tmpValue == 0 ? false : true;
		    	}
		    }
			else if( RecvMsg.Pos("DWR") > 0 )
			{

			}
		}
		ret = true;
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevMLD4::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	S_MLD4_PARAM TMP = VALUE_MLD4[Data->Address][Data->Channel];

	if( Data->CmdName == "PV" )
	{
		Value = FormatFloat("0.0",TMP.PV);
	}
	else if( Data->CmdName == "SV" )
	{
		Value = FormatFloat("0.0",TMP.SV);
	}
	else if( Data->CmdName == "RH_MV" )
	{
		Value = FormatFloat("0.0",TMP.MV);
	}
	else if( Data->CmdName == "ATE" )
	{
		Value = TMP.AT == true ? "1" : "0";
	}
	else if( Data->CmdName == "RUN_STOP" )
	{
        Value = TMP.RS == true ? "1" : "0";
    }

	return Value;
}

E_COMM_STATUS TDevMLD4::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_MLD4[Data->Address][Data->Channel];
}

void TDevMLD4::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_MLD4[Data->Address][Data->Channel] = Status;
}
//---------------------------------------------------------------------------

