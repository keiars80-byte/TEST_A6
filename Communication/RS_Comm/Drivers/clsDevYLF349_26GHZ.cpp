//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevYLF349_26GHZ.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

__fastcall TDevYLF349_26GHZ::TDevYLF349_26GHZ()
{
	mName = "YLF349";
	// CmdName(Command Name) 정리
	//
	// GET_STATE : 출력 ON/OFF 상태 반환
	// SET_STATE : 출력 ON/OFF 설정

	// GET_VOLTAGE : 출력 VOLTAGE 반환
	// SET_VOLTAGE : 출력 VOLTAGE 설정

	// GET_CURRENT : 출력 CURRENT 반환
	// SET_CURRENT : 출력 CURRENT 설정

	STATUS_YLF349 = stsNone;
}
__fastcall TDevYLF349_26GHZ::~TDevYLF349_26GHZ()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevYLF349_26GHZ::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";
	double Power = 0.0;

	if( Data->CmdName == "IDN" )
	{
		Msg = Msg + "*IDN?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "ON" )
	{
		Msg = Msg + "ON" + CR;

        VALUE_ONOFF = "ON";
		Data->Msg = Msg;
		Data->ReplyMsg = false;
	}
	else if( Data->CmdName == "OFF" )
	{
		Msg = Msg + "OFF" + CR;

		VALUE_ONOFF = "OFF";
		Data->Msg = Msg;
		Data->ReplyMsg = false;
	}
	else if( Data->CmdName == "SET_STANDBY" )
	{
		Msg = Msg + "MODE:STBY " + Data->Value + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = false;
	}
	else if( Data->CmdName == "GET_STANDBY" )
	{
		Msg = Msg + "MODE:STBY?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_CURRENT" )
	{
		double current = StrToFloatDef(Data->Value, 0.0);
		Msg = Msg + "DIOD1:CURR " + FormatFloat("0.0", current ) + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = false;
	}
	else if( Data->CmdName == "GET_CURRENT" )
	{
		Msg = Msg + "DIOD1:CURR?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_ACURRENT" )
	{
		Msg = Msg + "READ:DIOD1:CURR?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_PCUR" )
	{
		double pcur = StrToFloatDef(Data->Value, 0.0);
		Msg = Msg + "PCUR " + FormatFloat("0.0", pcur ) + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_PCUR" )
	{
		Msg = Msg + "PCUR?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_APCUR" )
	{
		Msg = Msg + "READ:PCUR?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_SHGTEMP" )
	{
		Msg = Msg + "CONT:SHG:TEMP?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_ASHGTEMP" )
	{
		Msg = Msg + "READ:SHG:TEMP?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_THGTEMP" )
	{
		Msg = Msg + "CONT:THG:TEMP?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_ATHGTEMP" )
	{
		Msg = Msg + "READ:THG:TEMP?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_DIOD1TEMP" )
	{
		Msg = Msg + "DIOD1:TEMP?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_ADIOD1TEMP" )
	{
		Msg = Msg + "READ:DIOD1:TEMP?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_PRF" )
	{
		double prf = StrToFloatDef(Data->Value, 0.0);
		Msg = Msg + "QSW:PRF " + FormatFloat("0.0", prf ) + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_PRF" )
	{
		Msg = Msg + "QSW:PRF?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_DIOD1_HOUR" )
	{
		Msg = Msg + "READ:DIOD1:HOUR?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName== "GET_CNTS" )
	{
		Msg = Msg + "READ:QSW:CNTS?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName== "GET_SLEEP" )
	{
		Msg = Msg + "MODE:SLEEP?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName== "GET_PENER" )
	{
		Msg = Msg + "READ:PENER?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName== "GET_BASTEMP" )
	{
		Msg = Msg + "READ:HEAD:BAS:TEMP?" + CR;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevYLF349_26GHZ::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	if( RecvMsg.Pos(CR) > 1 && RecvMsg.Pos(LF) > 1)
	{
	    String tmpData = "";
	    String sSign   = "";

	    int nStart = 0;
	    int nEnd   = 0;

		if( Data->CmdName == "IDN" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_IDN = Trim(tmpData);
			STATUS_YLF349	  = stsGood;
			ret = true;
		}
	    else if( Data->CmdName == "GET_STANDBY" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_STANDBY = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
	    else if( Data->CmdName == "SET_CURRENT" )
		{
			STATUS_YLF349  = stsGood;
			ret = true;
	    }
	    else if( Data->CmdName == "GET_CURRENT" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_CURR = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
	    }
		else if( Data->CmdName == "GET_ACURRENT" )
	    {
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_ACURR = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
	    }
	    else if( Data->CmdName == "SET_PCUR" )
	    {
			STATUS_YLF349  = stsGood;
			ret = true;
	    }
		else if( Data->CmdName == "GET_PCUR" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_PCUR = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "GET_APCUR" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_APCUR = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "GET_SHGTEMP" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_SET_SHG_TEMP = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "GET_ASHGTEMP" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_READ_SHG_TEMP = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "GET_THGTEMP" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_SET_THG_TEMP = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "GET_ATHGTEMP" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_READ_THG_TEMP = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "GET_DIOD1TEMP" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_SET_TEMP = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "GET_ADIOD1TEMP" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_READ_TEMP = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "SET_PRF" )
		{
		}
		else if( Data->CmdName == "GET_PRF" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 2;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_PRF = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName == "GET_DIOD1_HOUR" )
		{
		}
		else if( Data->CmdName == "GET_CNTS" )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 5;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_CNTS = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName== "GET_SLEEP" )
	    {
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 5;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_READ_SLEEP_MODE = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
	    }
	    else if( Data->CmdName== "GET_PENER" )
	    {
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 5;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_READ_PENER = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
		}
		else if( Data->CmdName== "GET_BASTEMP" )
	    {
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR) - 5;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			VALUE_READ_BAS_TEMP = Trim(tmpData);
			STATUS_YLF349  = stsGood;
			ret = true;
	    }
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevYLF349_26GHZ::Get_Value(S_COMM_DATA *Data)
{
	String tmp = "";

	if(Data->CmdName == "GET_CURRENT" )
	{
		tmp = VALUE_CURR;
	}
	else if( Data->CmdName == "GET_ACURRENT" )
	{
        tmp = VALUE_ACURR;
    }
	else if( Data->CmdName == "GET_PRF" )
	{
        tmp = VALUE_PRF;
	}
	else if( Data->CmdName == "GET_CNTS" )
	{
        tmp= VALUE_CNTS;
	}
	else if( Data->CmdName == "GET_ONOFF" )
	{
        tmp = VALUE_ONOFF;
	}
	else if( Data->CmdName == "GET_PCUR" )
	{
		tmp = VALUE_PCUR;
	}
	else if( Data->CmdName == "GET_APCUR" )
	{
		tmp = VALUE_APCUR;
	}
	else if( Data->CmdName == "GET_SHGTEMP" )
	{
		tmp = VALUE_SET_SHG_TEMP;
	}
	else if( Data->CmdName == "GET_ASHGTEMP" )
	{
		tmp = VALUE_READ_SHG_TEMP;
	}
	else if( Data->CmdName == "GET_THGTEMP" )
	{
		tmp = VALUE_SET_THG_TEMP;
	}
	else if( Data->CmdName == "GET_ATHGTEMP" )
	{
		tmp = VALUE_READ_THG_TEMP;
	}
	else if( Data->CmdName == "GET_DIOD1TEMP" )
	{
		tmp = VALUE_SET_TEMP;
	}
	else if( Data->CmdName == "GET_ADIOD1TEMP" )
	{
		tmp = VALUE_READ_TEMP;
	}
	else if( Data->CmdName == "GET_SLEEP" )
	{
		tmp = VALUE_READ_SLEEP_MODE;
	}
	else if( Data->CmdName == "GET_PENER" )
	{
		tmp = VALUE_READ_PENER;
	}
	else if( Data->CmdName == "GET_BASTEMP" )
	{
		tmp = VALUE_READ_BAS_TEMP;
	}
	return tmp;
}

E_COMM_STATUS TDevYLF349_26GHZ::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_YLF349;
}

void TDevYLF349_26GHZ::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_YLF349 = Status;
}
