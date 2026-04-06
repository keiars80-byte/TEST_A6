//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevSOLO2.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevSOLO2::TDevSOLO2()
{
	mName = "SOLO2";
	// CmdName(Command Name) 정리
	//
	// PV : 현재값 측정 및 측정값 반환
	// WL : 현재 Wave Length 반환
	// SET_SCALE  : SOLO2의 기준 스케일값 설정 ("Auto"으로 설정시 오토 SCALE 모드)
	// SET_WL	  : 설정값으로 Output Wave Length 설정
	// GET_WL     : 설정된 Wave Length값 반환

	VALUE_SOLO2  = 0;   
	STATUS_SOLO2 = stsNone;
}

__fastcall TDevSOLO2::~TDevSOLO2()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevSOLO2::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";

	if( Data->CmdName == "PV" )
	{
		Msg = Msg + "*CVU" + ENT;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_WL" )
	{
		Msg = Msg + "*SWA " + Data->Value + ENT;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_SCALE" )
	{
		Msg = Msg + "*SSA " + "Auto" + ENT;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevSOLO2::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";

	int nStart  = 0;
	int nEnd    = 0;
	int nLength = 0;

	float  ConvertData = 0;
	String ConvertStr = "";	

	if( Data->CmdName == "PV" )
	{
		if( RecvMsg.Pos(CR) > 0 && RecvMsg.Pos(LF) > 0 )
		{
			nStart  = 17;
			nEnd    = RecvMsg.Pos(CR);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));
			nLength = tmpData.Length();

			if( nLength == 12 )
			{
				ConvertData = tmpData.ToDouble();
				ConvertStr  = FormatFloat("0.000", ConvertData * 1000000.0 );
				VALUE_SOLO2  = Trim(ConvertStr);
				STATUS_SOLO2 = stsGood;
				ret = true;
			}
			else
			{
				VALUE_SOLO2 = "0";
				STATUS_SOLO2 = stsBad;
				ret = false;
            }


		}
	}
	else if( Data->CmdName == "SET_WL" )
	{
		if( RecvMsg.Pos(CR) > 0 && RecvMsg.Pos(LF) > 0 )
		{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));	

			if( tmpData == "ACK" )
			{
                VALUE_SOLO2_WL = Data->Value;
				STATUS_SOLO2 = stsGood;
				ret = true;
			}			
		}
	}
	else if( Data->CmdName == "SET_SCALE" )
	{
		if( RecvMsg.Pos(CR) > 0 && RecvMsg.Pos(LF) > 0 )
	   	{
			nStart  = 1;
			nEnd    = RecvMsg.Pos(CR);
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			if( tmpData == "ACK" )
			{
			    STATUS_SOLO2 = stsGood;
				ret = true;
            }
		}
	}	

	return ret;
}
//---------------------------------------------------------------------------

String TDevSOLO2::Get_Value(S_COMM_DATA *Data)
{
	String tmp = "";

	if( Data->CmdName == "PV" )
	{
		tmp = VALUE_SOLO2 * 6.25 ;
	}
	else if( Data->CmdName == "WL" )
	{
		tmp = VALUE_SOLO2_WL;
	}

	return tmp;
}

E_COMM_STATUS TDevSOLO2::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_SOLO2;
}

void TDevSOLO2::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_SOLO2 = Status;
}
//---------------------------------------------------------------------------

