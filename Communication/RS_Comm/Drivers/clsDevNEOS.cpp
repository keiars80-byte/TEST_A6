//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevNEOS.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevNEOS::TDevNEOS()
{
	mName = "NEOS";

	/*
		Total Device 3 ea
		Addr 1 : Electronic Machine Box
		Addr 2 : I/O Box
		Addr 3 : OP Table
	*/
	for(int i=0; i<3; i++)
	{
		for(int j=0; j<2; j++)
		{
//			VALUE_NEOS[i][j] = 0;
			STATUS_NEOS[i][j] = stsNone;
			VALUE_NEOS[i][j].Temp 		= 0;
			VALUE_NEOS[i][j].Humidity 	= 0;
			VALUE_NEOS[i][j].T_WARN     = 0;
			VALUE_NEOS[i][j].T_ALARM    = 0;
			VALUE_NEOS[i][j].WARN_DVA   = 0;
		}
	}
}
//---------------------------------------------------------------------------

__fastcall TDevNEOS::~TDevNEOS()
{
	//
}
//---------------------------------------------------------------------------

void __fastcall TDevNEOS::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";
	char szSend[18];
	
	if( Data->CmdName == "PV" )
	{
		szSend[ 0] = 0x53;	// STX
		szSend[ 1] = 0x00;	// MSB - LENGTH
		szSend[ 2] = 0x0C;	// LSB - LENGTH
		szSend[ 3] = 0x05;	// MSB - CMD
		szSend[ 4] = 0x01;	// LSB - CMD
		szSend[ 5] = 0x01;	// CODE
		szSend[ 6] = 0x00;	// COUNT - Fixed
		szSend[ 7] = (char)Data->Address-1;	// DATA0 - ID
		szSend[ 8] = 0x00;	// DATA1
		szSend[ 9] = 0x00;	// DATA2
		szSend[10] = 0x00;	// DATA3
		szSend[11] = 0x00;	// DATA4
		szSend[12] = 0x00;	// DATA5
		szSend[13] = 0x00;	// DATA6
		szSend[14] = 0x00;	// DATA7
		szSend[15] = 0x00;	// MSB - Checksum
		szSend[16] = 0x13 + (char)Data->Address-1;	// LSB - Checksum
		szSend[17] = 0x45;	// ETX

		Msg = Msg + szSend[0] + szSend[1] + szSend[2] + szSend[3] + szSend[4] + szSend[5] + szSend[6] + szSend[7] + szSend[8] +
					szSend[9] + szSend[10] + szSend[11] + szSend[12] + szSend[13] + szSend[14] + szSend[15] + szSend[16] + szSend[17];

		Data->Msg = Msg;

		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevNEOS::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;
	float sTmp[5];
//	AnsiString sSub = "";

	int stx = RecvMsg.Pos((char)0x53);
	int etx = RecvMsg.Pos((char)0x45);

	if( stx > 0 && etx > 0 )
	{
		for(int i = 0; i<5;i++)
		{
			AnsiString t1 = IntToHex(RecvMsg.c_str()[(i*2)+11],2);
			AnsiString t2 = IntToHex(RecvMsg.c_str()[(i*2)+12],2);

			if( t2.Length() > 2 ) t2 = t2.SubString(7,2);

			AnsiString tt = t1 + t2;
			float tmp = StrToIntDef("0x"+tt,1);
			sTmp[i]	 = tmp/100;
		}

		STATUS_NEOS[Data->Address-1][Data->Channel] = stsGood;
		VALUE_NEOS[Data->Address-1][Data->Channel].Temp 	= sTmp[0];
		VALUE_NEOS[Data->Address-1][Data->Channel].Humidity = sTmp[1];
		VALUE_NEOS[Data->Address-1][Data->Channel].T_WARN 	= sTmp[2];
		VALUE_NEOS[Data->Address-1][Data->Channel].T_ALARM 	= sTmp[3];
		VALUE_NEOS[Data->Address-1][Data->Channel].WARN_DVA = sTmp[4];
		ret = true;
	}

	return ret;
}
//---------------------------------------------------------------------------

E_COMM_STATUS TDevNEOS::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_NEOS[Data->Address-1][Data->Channel];
}
//---------------------------------------------------------------------------

void TDevNEOS::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_NEOS[Data->Address-1][Data->Channel] = Status;
}
//---------------------------------------------------------------------------

String TDevNEOS::Get_Value (S_COMM_DATA *Data)
{
	String sRet = "";

	S_NEOS_PARAM TMP = VALUE_NEOS[Data->Address-1][Data->Channel];
	if( Data->CmdName == "PV" )  			{  sRet = FormatFloat("0.0",TMP.Temp); }
	else if( Data->CmdName == "HUMIDITY" )  {  sRet = FormatFloat("0.0",TMP.Humidity); }
	else if( Data->CmdName == "WARNING" )  	{  sRet = FormatFloat("0.0",TMP.T_WARN); }
	else if( Data->CmdName == "ALARM" )  	{  sRet = FormatFloat("0.0",TMP.T_ALARM); }
	else if( Data->CmdName == "WARN_DVA" )  {  sRet = FormatFloat("0.0",TMP.WARN_DVA); }

	return sRet;
}
//---------------------------------------------------------------------------
