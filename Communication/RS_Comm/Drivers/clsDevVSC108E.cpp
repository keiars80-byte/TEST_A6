//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "clsDevVSC108E.h"

#include <memory>         // INI Files
#include <IniFiles.hpp>

//---------------------------------------------------------------------------
#pragma package(smart_init)

 __fastcall TDevVSC108E::TDevVSC108E()
{
	mName = "VSC108E";
	// CmdName(Command Name) 정리
	//
	// MEASURE_PV : 현재값 측정
	// PV         : 현재값 반환
	// CONNECT    : 통신 연결

	Init();
	STATUS_VSC108E = stsNone;
}
//---------------------------------------------------------------------------

__fastcall TDevVSC108E::~TDevVSC108E()
{

}
//---------------------------------------------------------------------------

void TDevVSC108E::Init()
{
	AnsiString sFileName = "Ionizer_PID.ini";

	AnsiString Path = ExtractFilePath(ParamStr(0));
	Path = Path + "Ini\\Device\\Ionizer\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", TMsgDlgType::mtError, TMsgDlgButtons() << TMsgDlgBtn::mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	MaxID = IniFile->ReadInteger("PID" , "MAX_UNIT"   		  ,  0);
	MaxCount = IniFile->ReadInteger("PID" , "MAX_UNIT_1ADD"   		  ,  0);
	VALUE_VSC108E.Length = MaxID;
}
//---------------------------------------------------------------------------

void __fastcall TDevVSC108E::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";
	AnsiString Token = "";
	AnsiString tmp = "";

	if( Data->CmdName == "READ" )
	{
		char check_sum = 0;

//		Token = Token + "AM,REQ," + IntToStr(Data->Address);
		Token = Token + "ZB,REQ," + IntToStr(Data->Address);

		for(int i = 0; i < Token.Length(); i++)
		{
				check_sum ^= Token.c_str()[i];
		}
		tmp.sprintf("%.2X",check_sum);

// 		Msg = Msg + "$AM,REQ," + IntToStr(Data->Address) +  "*" + tmp + (char)0x0D + (char)0x0A;
		Msg = Msg + "$ZB,REQ,"+ IntToStr(Data->Address) + "*" + tmp + (char)0x0D + (char)0x0A;
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevVSC108E::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{	bool ret = false;

	AnsiString tmpData = "";

	int nStart  = 0;
	int nEnd    = 0;
	int nLength = 0;

	float  ConvertData = 0;
	AnsiString buf = "";

	if( RecvMsg.Pos("$") > 0 && RecvMsg.Pos((char)0x0D) > 0 && RecvMsg.Pos((char)0x0A) > 0 )
	{
		if( RecvMsg.Pos((char)0x0A) < RecvMsg.Pos("$") )
		{
			RecvMsg = RecvMsg.SubString(RecvMsg.Pos("$"),RecvMsg.Length()-RecvMsg.Pos("$"));
        }
		if( Data->CmdName == "READ" )
		{
			buf = RecvMsg.SubString(RecvMsg.Pos("$")+6,RecvMsg.Pos("*")-8);

			for(int i = 0; i < MaxCount; i++)
			{
				String con 		= buf.SubString(1+(i*12),1);
				String over 	= buf.SubString(3+(i*12),1);
				String alarm 	= buf.SubString(5+(i*12),1);
				String RunTime 	= buf.SubString(7+(i*12),5);
				VALUE_VSC108E[Data->Address-1].Connect[i]  = buf.SubString(1+(i*12),1);
				VALUE_VSC108E[Data->Address-1].OverTime[i] = buf.SubString(3+(i*12),1);
				VALUE_VSC108E[Data->Address-1].Alarm[i]    = buf.SubString(5+(i*12),1);
				VALUE_VSC108E[Data->Address-1].RunTime[i]  = buf.SubString(7+(i*12),5);
			}
			IONSTATE_Rev[Data->Address-1] = Now();
			STATUS_VSC108E = stsGood;
			ret = true;
		}
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevVSC108E::Get_Value(S_COMM_DATA *Data)
{
	AnsiString cmd = Data->CmdName.SubString(1,Data->CmdName.Pos("_")-1);
	int idx    = StrToIntDef(Data->CmdName.SubString(Data->CmdName.Pos("_")+1,Data->CmdName.Length()),1);

	String tmp = "";

	if( idx > 0 && idx < MaxCount + 1 )
	{
		if( cmd == "CONNECT" )
		{
			tmp = VALUE_VSC108E[Data->Address-1].Connect[idx-1];
		}
		else if( cmd == "OVERTIME" )
		{
			tmp = VALUE_VSC108E[Data->Address-1].OverTime[idx-1];
		}
		else if( cmd == "ALARM" )
		{
			tmp = VALUE_VSC108E[Data->Address-1].Alarm[idx-1];
		}
		else if( cmd == "RUNTIME" )
		{
			tmp = IntToStr(StrToIntDef(VALUE_VSC108E[Data->Address-1].RunTime[idx-1],0));
		}
		else if( cmd == "COMSTATE" )
		{
			IONSTATE_Check[Data->Address-1] = Now() - IONSTATE_Rev[Data->Address-1];
			if( IONSTATE_Check[Data->Address-1] > 15 )
			{
				tmp = VALUE_VSC108E[Data->Address-1].IONSTATE[idx-1] = "NG";
			}
			else
			{
				tmp = VALUE_VSC108E[Data->Address-1].IONSTATE[idx-1] = "OK";
			}
		}
	}
//	else
//	{
//		tmp = "0";
//	}

	return tmp;
}
//---------------------------------------------------------------------------

E_COMM_STATUS TDevVSC108E::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_VSC108E;
}
//---------------------------------------------------------------------------

void TDevVSC108E::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_VSC108E = Status;
}
//---------------------------------------------------------------------------
