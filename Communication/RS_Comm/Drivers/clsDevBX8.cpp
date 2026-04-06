//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevBX8.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)
__fastcall TDevBX8::TDevBX8()
{
	mName = "BX8";

	// CmdName(Command Name) 정리
	//
	// GET_VALUE  : PV, SV, MVOUT, PID 반환
	// GET_PV	  : PV 반환
	// GET_SV	  : SV 반환
	// RH_MV || RC_MV  : MVOUT(출력량) 반환
	// GET_PID    : PID 반환

	// SV	      : SET VALUE(Target Value)
	// O_TYPE     : 1 - DIRECT, 0 - REVERSE

	for( int i = 0; i < 100; i++ )
	{
		VALUE_BX8_PV[i]    = 0;
		VALUE_BX8_SV[i]    = 0;
		VALUE_BX8_MVOUT[i] = 0;
		VALUE_BX8_PID[i]   = 0;

		STATUS_BX8[i] = stsNone;
	}
}
__fastcall TDevBX8::~TDevBX8()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevBX8::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";
	AnsiString hexTemp = "";
	float  Temp_SV = 0.0;

	if( Data->CmdName == "PV" )
	{
		// 04 	: Command 갯수
		// 0001 : NPV  ( 현재 동작 온도 )
		// 0002 : NSV  ( 현재 Setting 온도 )
		// 0005 : MVOUT( 현재 출력량(%) )
		// 0008 : NPID ( 현재 PID 번호 )

		Msg = Msg + STX + FormatFloat("00", Data->Address) + "DRR,04,0001,0002,0005,0008" + CR + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SV" )
	{
		Temp_SV = StrToFloatDef(Data->Value, 0.0)/10;
		hexTemp = DecToCommand(Temp_SV);
		Msg = Msg + STX + FormatFloat("00", Data->Address) + "DWS,02,0300,0000," + hexTemp + CR + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "O_TYPE" && Data->Value == 0 )
	{
		Msg = Msg + STX + FormatFloat("00", Data->Address) + "DWS,01,0601,0000" + CR + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "O_TYPE" && Data->Value == 1 )
	{
		Msg = Msg + STX + FormatFloat("00", Data->Address) + "DWS,01,0601,0001" + CR + LF;

		Data->Msg = Msg;
		Data->ReplyMsg = true;		
    }
}
//---------------------------------------------------------------------------

bool __fastcall TDevBX8::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";

	String tmpStrPV    = "";
	String tmpStrSV    = "";
	String tmpStrMVOUT = "";
	String tmpStrPID   = "";

	int    nStart = 0, nEnd = 0, nLength = 0;
	int    nPID = 0;
	short  nTempPV = 0, nTempSV = 0, nTempMVOUT = 0;
	double dTempPV = 0, dTempSV = 0, dTempMVOUT = 0;

	if( RecvMsg.Pos(STX)> 0 && RecvMsg.Pos(CR) > 0 && RecvMsg.Pos(LF) > 0 ) // CR or LF
	{
		tmpData = RecvMsg;

		nStart = RecvMsg.Pos(STX);
		nEnd   = RecvMsg.Pos(CR);
		tmpData  = RecvMsg.SubString(nStart, (nEnd - nStart) + 1);

		nLength = tmpData.Length();

		for(int i = 1; i < 50; i++)
		{
			TEMP_RX[i-1] = "";
		}
		for(int i =1; i <= nLength; i++)
		{
			TEMP_RX[i-1] = tmpData[i];
		}

		tmpData = TEMP_RX[7] + TEMP_RX[8];

		if( tmpData == "OK" )
		{
			STATUS_BX8[Data->Address] = stsGood;
			ret = true;
		}
		else if( tmpData == "NG" )
		{
			STATUS_BX8[Data->Address] = stsBad;
			ret = true;
			return ret;
		}
		else
		{
			STATUS_BX8[Data->Address] = stsBad;
			ret = false;
			return ret;
		}

		if( Data->CmdName == "PV" )
		{
//			tmpStrPV 	= RecvMsg[11] + RecvMsg[12] + RecvMsg[13] + RecvMsg[14];
//			tmpStrSV 	= RecvMsg[16] + RecvMsg[17] + RecvMsg[18] + RecvMsg[19];
//			tmpStrMVOUT = RecvMsg[21] + RecvMsg[22] + RecvMsg[23] + RecvMsg[24];
//			tmpStrPID	= RecvMsg[26] + RecvMsg[27] + RecvMsg[28] + RecvMsg[29];

    		tmpStrPV 	= TEMP_RX[10] + TEMP_RX[11] + TEMP_RX[12] + TEMP_RX[13];
    		tmpStrSV 	= TEMP_RX[15] + TEMP_RX[16] + TEMP_RX[17] + TEMP_RX[18];
    		tmpStrMVOUT = TEMP_RX[20] + TEMP_RX[21] + TEMP_RX[22] + TEMP_RX[23];
    		tmpStrPID	= TEMP_RX[25] + TEMP_RX[26] + TEMP_RX[27] + TEMP_RX[28];

			if( tmpStrPV != NULL )
			{
				nTempPV	   = StrToIntDef("0x" + tmpStrPV, 0);
				nTempSV    = StrToIntDef("0x" + tmpStrSV, 0);
				nTempMVOUT = StrToIntDef("0x" + tmpStrMVOUT, 0);
				nPID	   = StrToIntDef("0x" + tmpStrPID, 0);

				dTempPV = nTempPV * 0.1;
				dTempSV = nTempSV * 0.1;
				dTempMVOUT = (nTempMVOUT % 10) * 0.1;
				dTempMVOUT = (nTempMVOUT / 10) + dTempMVOUT;

				VALUE_BX8_PV   [Data->Address] = dTempPV;
				VALUE_BX8_SV   [Data->Address] = dTempSV;
				VALUE_BX8_MVOUT[Data->Address] = dTempMVOUT;
				VALUE_BX8_PID  [Data->Address] = nPID;
			}
		}
	}
	else if( Data->CmdName == "O_TYPE" )
	{
		VALUE_BX8_O_TYPE[Data->Address] = Data->Value;
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevBX8::Get_Value(S_COMM_DATA *Data)
{
	String tmp;

	if( Data->CmdName == "PV" )
	{
		tmp = VALUE_BX8_PV[Data->Address]*10;
	}
	else if( Data->CmdName == "SV" )
	{
		tmp = VALUE_BX8_SV[Data->Address]*10;
	}
	else if( Data->CmdName == "RH_MV" || Data->CmdName == "RC_MV" )
	{
		tmp = VALUE_BX8_MVOUT[Data->Address]*10;
	}
	else if( Data->CmdName == "GET_PID" )
	{
		tmp = VALUE_BX8_PID[Data->Address];
	}
	else if( Data->CmdName == "O_TYPE" )
	{
		tmp = VALUE_BX8_O_TYPE[Data->Address];
	}
	return tmp;
}

E_COMM_STATUS TDevBX8::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_BX8[Data->Address];
}

void TDevBX8::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_BX8[Data->Address] = Status;
}
//---------------------------------------------------------------------------

// 10진수를 16진수로 변형후 통신 Protocol에 맞게 변형하여 Return
AnsiString TDevBX8::DecToCommand(float Temp)
{
	int Decimal = 0;
	float nTemp = 0.0;
	String hex = "";

	nTemp = Temp * 10;
	Decimal = nTemp;

	if( Decimal >= 0 ) // 양수 일 경우
	{
		hex = IntToHex(Decimal, 4);
	}
	else               // 음수 일 경우
	{
		hex = IntToHex(Decimal, 4);
		// 음수이면 Protocol에서 4Byte만을 사용 하므로 뒤에 4자리만 사용한다.
		hex = hex.SubString(hex.Length() - 3, hex.Length());
	}

	return hex;
}
//---------------------------------------------------------------------------