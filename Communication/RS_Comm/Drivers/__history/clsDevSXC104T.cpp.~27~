//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "clsDevSXC104T.h"

#include <memory>         // INI Files
#include <IniFiles.hpp>
#include "uLogCommon.h"
#include "uHWEngineObject.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

 __fastcall TDevSXC104T::TDevSXC104T()
{
	mName = "SXC104T";
	// CmdName(Command Name) 정리
	//
	// MEASURE_PV : 현재값 측정
	// PV         : 현재값 반환
	// CONNECT    : 통신 연결

	Init();
	STATUS_SXC104T = stsNone;
}
//---------------------------------------------------------------------------

__fastcall TDevSXC104T::~TDevSXC104T()
{

}
//---------------------------------------------------------------------------

void TDevSXC104T::Init()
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

	MaxCount = IniFile->ReadInteger("PID" , "MAX_UNIT"   		  ,  0);
	VALUE_SXC104T.Length = MaxCount;
}
//---------------------------------------------------------------------------

void __fastcall TDevSXC104T::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";
	AnsiString Token = "";
	AnsiString tmp = "";

	if( Data->CmdName == "READ" )
	{
		char check_sum = 0;

//		Token = Token + "A9,REQ," + IntToStr(Data->Address);
		Token = Token + "ZB,REQ," + IntToStr(Data->Address);

		for(int i = 0; i < Token.Length(); i++)
		{
				check_sum ^= Token.c_str()[i];
		}
//		tmp.sprintf("%.2x",check_sum);
		tmp.sprintf("%.2X",check_sum);

//		Msg = Msg + "$A9,REQ," + IntToStr(Data->Address) +  "*" + tmp + (char)0x0D + (char)0x0A;
		Msg = Msg + "$ZB,REQ," + IntToStr(Data->Address) +  "*" + tmp + (char)0x0D + (char)0x0A;
		Data->Msg = Msg;

		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevSXC104T::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	AnsiString tmpData = "";

	int nStart  = 0;
	int nEnd    = 0;
	int nLength = 0;

	float  ConvertData = 0;
	AnsiString buf = "";
	String a = "";
	String b = "";
	String c = "";
	String d = "";

	if( RecvMsg.Pos("$") > 0 && RecvMsg.Pos((char)0x0D) > 0 && RecvMsg.Pos((char)0x0A) > 0 )
	{
		if( RecvMsg.Pos((char)0x0A) < RecvMsg.Pos("$") )
		{
			RecvMsg = RecvMsg.SubString(RecvMsg.Pos("$"),RecvMsg.Length()-RecvMsg.Pos("$"));
		}
		if( Data->CmdName == "READ" )
		{
//			buf = RecvMsg.SubString(7,RecvMsg.Pos("*")-8);
			buf = RecvMsg.SubString(RecvMsg.Pos("$")+6,RecvMsg.Pos("*")-8);

			for(int i = 0; i < MaxCount+1; i++)
			{
				a  			= buf.SubString(1+(i*12),1);
				b 			= buf.SubString(3+(i*12),1);
				c 	  		= buf.SubString(5+(i*12),1);
				d  			= buf.SubString(7+(i*12),5);

				VALUE_SXC104T[Data->Address-1].Connect[i]  			= a;
				VALUE_SXC104T[Data->Address-1].OverTime[i] 			= b;
				VALUE_SXC104T[Data->Address-1].Alarm[i] 	  		= c;
				VALUE_SXC104T[Data->Address-1].RunTime[i]  			= d;
			}

			VALUE_SXC104T[Data->Address-1].CntInterlockState 	= buf.SubString(12+(3*12),1);
			VALUE_SXC104T[Data->Address-1].CntRemoteState  		= buf.SubString(14+(3*12),1);
			VALUE_SXC104T[Data->Address-1].CntPowState  		= buf.SubString(16+(3*12),1);
			VALUE_SXC104T[Data->Address-1].CntAlarmState  		= buf.SubString(18+(3*12),1);
			VALUE_SXC104T[Data->Address-1].CntRunState  		= buf.SubString(20+(3*12),1);

			IONSTATE_Rev[Data->Address-1] = Now();
			STATUS_SXC104T = stsGood;
// /			IONComm[Data->Address-1]->RecieveFlag = true;
			ret = true;
		}
	}
	return ret;
}
//---------------------------------------------------------------------------

String TDevSXC104T::Get_Value(S_COMM_DATA *Data)
{
	AnsiString cmd = Data->CmdName.SubString(1,Data->CmdName.Pos("_")-1);
	int idx    = StrToIntDef(Data->CmdName.SubString(Data->CmdName.Pos("_")+1,Data->CmdName.Length()),1);

	String tmp = "";

	if( idx > 0 && idx <= MaxCount + 1 )
//	if( idx > 0 && idx < MaxCount + 1 )
	{
		if( cmd == "CONNECT" )
		{
//			tmp = VALUE_SXC104T[idx-1].Connect;
			tmp = VALUE_SXC104T[Data->Address-1].Connect[idx-1];
		}
		else if( cmd == "OVERTIME" )
		{
//			tmp = VALUE_SXC104T[idx-1].OverTime;
			tmp = VALUE_SXC104T[Data->Address-1].OverTime[idx-1];
		}
		else if( cmd == "ALARM" )
		{
//			tmp = VALUE_SXC104T[idx-1].Alarm;
			tmp = VALUE_SXC104T[Data->Address-1].Alarm[idx-1];
		}
		else if( cmd == "RUNTIME" )
		{
//			tmp = IntToStr(StrToIntDef(VALUE_SXC104T[idx-1].RunTime,0));
			tmp = IntToStr(StrToIntDef(VALUE_SXC104T[Data->Address-1].RunTime[idx-1],0));
		}

	}
	return tmp;
}
//---------------------------------------------------------------------------

E_COMM_STATUS TDevSXC104T::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_SXC104T;
}
//---------------------------------------------------------------------------

void TDevSXC104T::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_SXC104T = Status;
}
//---------------------------------------------------------------------------
