//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevSPECTRUM.h"

#include <IniFiles.hpp>

//---------------------------------------------------------------------------

#pragma package(smart_init)
#pragma package(smart_init)

__fastcall TDevSPECTRUM::TDevSPECTRUM()
{
	mName = "SPECTRUM";
	// CmdName(Command Name) 정리

	// SYNC_WL      : Syncronize Wave Length with Spetrum
	// SYNC_MIN_ENG : Syncronize Minimum Energy with Spectrum
	// SYNC_MAX_ENG : Syncronize Maximum Energy with Spectrum

	// START,WL,ENG : START Spectrum(,뒤의 WL 그리고 WL, 뒤의 ENG 값으로 동작 실행
	// STOP			: STOP Spectrum
	// ILLUMI,PWR   : Illuminator Mode로 사용(,뒤에 Power 값을 보낸다)

	// PWL		    : 현재 Wave Length 반환
	// PENG		    : 현재 Energy 반환
	// STATE        : 현재 Spectrum 동작 상태 반환
	//                ( START = 동작 시작 상태, STOP = 동작 중지 상태, STABLE = 동작 안정화 상태, ILLUMI = illuminator로 사용상태 )

	VALUE_SPEC_PENG = 0;      // Spectrum Present Energy Value
	SPEC_STATE      = "STOP"; // 현재 Spectrum 동작 상태

	for( int i = 0; i < 9; i++ )
	{
		s_SPECTRUM[i].WL 	 = 0;
		s_SPECTRUM[i].MinENG = 0;
		s_SPECTRUM[i].MaxENG = 0;
	}

	STATUS_SPEC = stsNone; // 통신상태 None
}
__fastcall TDevSPECTRUM::~TDevSPECTRUM()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevSPECTRUM::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";

	if( Data->CmdName == "SYNC_WL" )
	{
		Msg = Msg + STX + "SYNC_WL" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SYNC_MIN_ENG" )
	{
		Msg = Msg + STX + "SYNC_MIN_ENG" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SYNC_MAX_ENG" )
	{
		Msg = Msg + STX + "SYNC_MAX_ENG" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "START" )
	{
		Msg = Msg + STX + "START," + Data->Value + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "STOP" )
	{
		Msg = Msg + STX + "STOP" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "ILLUMI" )
	{
		Msg = Msg + STX + "ILLUMI," + Data->Value + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
    }
}
//---------------------------------------------------------------------------

bool __fastcall TDevSPECTRUM::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";

	if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(ETX) > 0 )
	{
	    //------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
	    TStringList *Recv_Data = new TStringList;
	    Sysutils::TSysCharSet tmpSeparators;
	    Sysutils::TSysCharSet tmpWhiteSpace;
	    //------------------------------------------------------------------

	    tmpSeparators << ',';

	    //처음문장부터 종결자 까지 RecvMsg를 tmpData에 넣음
	    tmpData = RecvMsg.SubString(RecvMsg.Pos(STX), RecvMsg.Pos(ETX));
	    tmpData = Trim(tmpData);

	    ExtractStrings(tmpSeparators, tmpWhiteSpace, tmpData.c_str(), Recv_Data);


	    if( Recv_Data->Strings[0] == "START" )
	    {
	    	SPEC_STATE       = Recv_Data->Strings[0];
	    	VALUE_SPEC_PWL   = Recv_Data->Strings[1];
	    	VALUE_SPEC_PENG  = Recv_Data->Strings[2];

	    	ret = true;
	    }
	    else if( Recv_Data->Strings[0] == "STOP" )
	    {
	    	SPEC_STATE       = Recv_Data->Strings[0];

	    	ret = true;
	    }
	    else if( Recv_Data->Strings[0] == "STABLE" )
	    {
	    	SPEC_STATE       = Recv_Data->Strings[0];

	    	ret = true;
	    }
	    else if( Recv_Data->Strings[0] == "ILLUMI" )
	    {
	    	SPEC_STATE       = Recv_Data->Strings[0];
			VALUE_SPEC_PWL   = 0;
			VALUE_SPEC_PENG  = Recv_Data->Strings[1];

			ret = true;
	    }
	    else if( Recv_Data->Strings[0] == "SYNC_WL" )
	    {
	    	for( int i = 1; i < Recv_Data->Count; i++ )
	    	{
	    		s_SPECTRUM[i-1].WL = Trim(Recv_Data->Strings[i]);
	    	}

	    	ret = true;
	    	SaveToFile_WL();
	    }
	    else if( Recv_Data->Strings[0] == "SYNC_MIN_ENG" )
	    {
	    	for( int i = 1; i < Recv_Data->Count; i++ )
	    	{
	    		s_SPECTRUM[i-1].MinENG = Trim(Recv_Data->Strings[i]);
	    	}

	    	ret = true;
	    	SaveToFile_MIN_ENG();
	    }
	    else if( Recv_Data->Strings[0] == "SYNC_MAX_ENG" )
		{
	    	for( int i = 1; i < Recv_Data->Count; i++ )
	    	{
	    		s_SPECTRUM[i-1].MaxENG = Trim(Recv_Data->Strings[i]);
	    	}

	    	ret = true;
	    	SaveToFile_MAX_ENG();
	    }

		delete Recv_Data;
	}

	return ret;
}
//---------------------------------------------------------------------------

String TDevSPECTRUM::Get_Value(S_COMM_DATA *Data)
{
	String tmp = "";

	if( Data->CmdName == "PWL" )
	{
		tmp = VALUE_SPEC_PWL;
	}
	else if( Data->CmdName == "PENG" )
	{
		tmp = VALUE_SPEC_PENG;
	}
	else if( Data->CmdName == "STATE" )
	{
		tmp = SPEC_STATE;
	}

	return tmp;
}

E_COMM_STATUS TDevSPECTRUM::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_SPEC;
}

void TDevSPECTRUM::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_SPEC = Status;
}
//---------------------------------------------------------------------------

void TDevSPECTRUM::SaveToFile_WL()
{
	String Path = "";
	String FileName = "";
	String tmpStr1 = "";

	//******************** System Information ********************
	FileName = "Spectrum.ini";

	Path = ExtractFilePath(Application->ExeName) + "Ini\\Device\\Spectrum\\" + FileName;

	if( FileExists(Path) == false )
	{
		tmpStr1 = FileName + " file not found.";
		MessageDlg(tmpStr1, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile *IniFile = new TIniFile(Path);

	for( int i = 0; i < 9; i++ )
	{
		tmpStr1 = "Filter_" + IntToStr(i+1);
		IniFile->WriteString(tmpStr1, "WaveLength", s_SPECTRUM[i].WL);
	}

	delete IniFile;
}

void TDevSPECTRUM::SaveToFile_MIN_ENG()
{
	String Path = "";
	String FileName = "";
	String tmpStr1 = "";

	//******************** System Information ********************
	FileName = "Spectrum.ini";

	Path = ExtractFilePath(Application->ExeName) + "Ini\\Device\\Spectrum\\" + FileName;

	if( FileExists(Path) == false )
	{
		tmpStr1 = FileName + " file not found.";
		MessageDlg(tmpStr1, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile *IniFile = new TIniFile(Path);

	for( int i = 0; i < 9; i++ )
	{
		tmpStr1 = "Filter_" + IntToStr(i+1);
		IniFile->WriteString(tmpStr1, "MinENG", s_SPECTRUM[i].MinENG);
	}

	delete IniFile;
}

void TDevSPECTRUM::SaveToFile_MAX_ENG()
{
	String Path = "";
	String FileName = "";
	String tmpStr1 = "";

	//******************** System Information ********************
	FileName = "Spectrum.ini";

	Path = ExtractFilePath(Application->ExeName) + "Ini\\Device\\Spectrum\\" + FileName;

	if( FileExists(Path) == false )
	{
		tmpStr1 = FileName + " file not found.";
		MessageDlg(tmpStr1, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile *IniFile = new TIniFile(Path);

	for( int i = 0; i < 9; i++ )
	{
		tmpStr1 = "Filter_" + IntToStr(i+1);
		IniFile->WriteString(tmpStr1, "MaxENG", s_SPECTRUM[i].MaxENG);
	}

	delete IniFile;
}
//---------------------------------------------------------------------------
