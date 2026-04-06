//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsLV32.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDevLV32::TDevLV32()
{
	Init();
	STATUS_LV32 = stsNone;
}

__fastcall TDevLV32::~TDevLV32()
{

}
//---------------------------------------------------------------------------

void TDevLV32::Init()
{
	String sFileName = "EFU_PID.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\EFU\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	TIniFile* IniFile = new TIniFile(Path);

	MaxCount = IniFile->ReadInteger("PID" , "MAX_EFU_COUNT"   		  ,  0);
	VALUE_LV32.Length = MaxCount;

	delete IniFile;
}

void __fastcall TDevLV32::MakeMsg(S_COMM_DATA *Data)
{
	String Msg = "";

	if( Data->CmdName == "PV" )
	{
		int end_idx = (MaxCount | 0x80);
		//jeonjaehoon 20190730 : EFU protocol change
//		int check_sum = (0x8A + 0x087 + 0x82 + 0x9F + 0x81 + end_idx) & 0xFF;
		int check_sum = (0x8A + 0x087 + 0x85 + 0x9F + 0x81 + end_idx) & 0xFF;

		// STX + MODE1(고정) + MODE2(고정) + LV32_ID + DPU_ID + START_ICU_ID + END_ICU_ID + Check_Sum + ETX;
//		Msg = Msg + STX + (char)0x8A + (char)0x87 + (char)0x82 + (char)0x9F + (char)0x81 + (char)end_idx + (char)check_sum + ETX;
		Msg = Msg + STX + (char)0x8A + (char)0x87 + (char)0x85 + (char)0x9F + (char)0x81 + (char)end_idx + (char)check_sum + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevLV32::AnalysisMsg(S_COMM_DATA *Data, String RecvMsg)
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
		if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(ETX) > 0 )
		{
			nStart  = RecvMsg.Pos(STX) + 5;
			nEnd    = RecvMsg.Pos(ETX) - 1;
			tmpData = RecvMsg.SubString(nStart, (nEnd - nStart));

			String tmp = "";

			while( tmpData.Length() )
			{
				tmp = tmpData.SubString(1,4);

				int idx = tmp.c_str()[0] ^ (char)0x80;

				if( idx > 0 && idx <= VALUE_LV32.Length )
				{
					VALUE_LV32[idx-1].PV = IntToStr( (int)tmp.c_str()[1] * 10);
					VALUE_LV32[idx-1].SV = IntToStr( (int)tmp.c_str()[3] * 10);

					int alarm = tmp.c_str()[2];

					VALUE_LV32[idx-1].Alarm.Remote 		= ( alarm >> 0 ) & 0x01;
					VALUE_LV32[idx-1].Alarm.PowerOff 	= ( alarm >> 3 ) & 0x01;
					VALUE_LV32[idx-1].Alarm.OverCurrent = ( alarm >> 5 ) & 0x01;
					VALUE_LV32[idx-1].Alarm.Motor 		= ( alarm >> 6 ) & 0x01;
					VALUE_LV32[idx-1].Alarm.Comm 		= ( alarm >> 7 ) & 0x01;
				}
				tmpData.Delete(1,4);
			}

			STATUS_LV32 = stsGood;
			ret = true;
		}
	}
	return ret;
}
//---------------------------------------------------------------------------


String TDevLV32::Get_Value(S_COMM_DATA *Data)
{
	String cmd = Data->CmdName.SubString(1,2);
	int idx    = StrToIntDef(Data->CmdName.SubString(3,1),1);

	String tmp = "";
	if( cmd == "PV" )
	{
		if( idx < 1 || idx > VALUE_LV32.Length)
		{
			tmp = "0";
		}
		else
		{
			tmp = VALUE_LV32[idx-1].PV;
		}
	}
	return tmp;
}


E_COMM_STATUS TDevLV32::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_LV32;
}

void TDevLV32::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_LV32 = Status;
}
//---------------------------------------------------------------------------
