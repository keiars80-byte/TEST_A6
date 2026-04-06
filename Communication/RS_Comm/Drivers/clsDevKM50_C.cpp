//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevKM50_C.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

__fastcall TDevKM50C::TDevKM50C()
{
	mName = "KM50_C";
	// CmdName(Command Name) 정리

	// GET_VOLTAGE : 출력 VOLTAGE 반환

	for( int i = 0; i < 10; i++ )
	{
		for ( int j = 0; j < 60; j++ )
		{
			VALUE_KM50C[i][j] = 0;

			STATUS_KM50C[i][j] = stsNone;
		}
	}
}
__fastcall TDevKM50C::~TDevKM50C()
{

}
//---------------------------------------------------------------------------

void __fastcall TDevKM50C::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";

	if( Data->CmdName == "READ" )
	{
		Command_Format.STX				= STX;
		Command_Format.NodeNum.sprintf("%02d",Data->Address);
		Command_Format.SubAddr			= "00";
		Command_Format.ServiceID		= "0" ;
		Command_Format.MRC	        	= "01";         //Main Request Code
		Command_Format.SRC	        	= "01";         //Sub  Request Code
		Command_Format.VariableType		= "C8";
		Command_Format.BitPosition		= "00";
		Command_Format.ETX				= ETX;

		//------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
		TStringList *sData = new TStringList;
		sData->StrictDelimiter = true;
		sData->Delimiter       = ',';
		sData->DelimitedText   = Data->Value;
		//------------------------------------------------------------------


		AnsiString sndCmdFrm;
//		Command_Format.ReadStartAddrs = IntToHex( StrToInt(sData->Strings[0]),4 );
//		Command_Format.NumberOfElement = IntToHex( StrToInt(sData->Strings[1]),4 );
		Command_Format.ReadStartAddrs.sprintf("%04X" ,StrToInt(sData->Strings[0]));  //0000
		Command_Format.NumberOfElement.sprintf("%04X",StrToInt(sData->Strings[1]));  //0009
		sndCmdFrm.sprintf("%c%s%s%s%s%s%s%s%s%s%c"
							,Command_Format.STX
							,Command_Format.NodeNum
							,Command_Format.SubAddr
							,Command_Format.ServiceID
							,Command_Format.MRC
    						,Command_Format.SRC
    						,Command_Format.VariableType
    						,Command_Format.ReadStartAddrs
    						,Command_Format.BitPosition
							,Command_Format.NumberOfElement
    						,Command_Format.ETX
    	);

		byte ctmp;
    	Command_Format.BCC=sndCmdFrm[2];
    	for(int i=3;i<=sndCmdFrm.Length();i++){
    		ctmp=sndCmdFrm[i];
    		Command_Format.BCC =ctmp ^ Command_Format.BCC;            //xor
    	}
		sndCmdFrm.sprintf("%c%s%s%s%s%s%s%s%s%s%c%c"
							,Command_Format.STX
    						,Command_Format.NodeNum
							,Command_Format.SubAddr
    						,Command_Format.ServiceID
    						,Command_Format.MRC
							,Command_Format.SRC
							,Command_Format.VariableType
							,Command_Format.ReadStartAddrs
							,Command_Format.BitPosition
    						,Command_Format.NumberOfElement
    						,Command_Format.ETX
    						,Command_Format.BCC
    	);

		delete sData;
		Msg = sndCmdFrm;
		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
}
//---------------------------------------------------------------------------

bool __fastcall TDevKM50C::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
//	int temp = 0;
	AnsiString tmp_str = "";

	AnsiString str = RecvMsg;
	int ilen=str.Length();
//	int NodeNum = 0;

//		tmp_str = "0x" + str.SubString(72, 8);
//		temp = StrToInt(tmp_str);

//		if( ( temp / 10.) > 65.5) return ;    //over range

	Command_Format.NodeNum = Trim(str.SubString(2, 2));

	//------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
	std::auto_ptr <TStringList > sData(new TStringList);
	sData->StrictDelimiter = true;
	sData->Delimiter       = ',';
	sData->DelimitedText   = Data->Value;
	//------------------------------------------------------------------

	AnsiString tmp = "";
	int jump = 15;

	int iReadStartChan = StrToIntDef(sData->Strings[0],0);
	int iNumberOfElement = StrToIntDef(sData->Strings[1],0);

	if(ilen  < iNumberOfElement*8 ) return false;

	int frData[10]={0,};
	int   irdCnt=0;
	for( int i = 0; i < iNumberOfElement; i++ )
	{
		if( jump+1+i*8+8 > str.Length() ) break;
		irdCnt++;
		tmp      =Trim(str.SubString(jump + 1+i*8, 8));
		frData[i]=StrToInt("0x" + tmp);
		STATUS_KM50C[Data->Address][iReadStartChan+i] = stsGood;
		VALUE_KM50C[Data->Address][iReadStartChan+i] = IntToStr( frData[i] );
	}

	return true;
}
//---------------------------------------------------------------------------

String TDevKM50C::Get_Value(S_COMM_DATA *Data)
{
	String tmp = "";

	if( Data->CmdName == "VALUE" )
	{
		tmp = VALUE_KM50C[Data->Address][Data->Channel];
	}

	return tmp;
}

E_COMM_STATUS TDevKM50C::Get_Status(S_COMM_DATA *Data)
{
	return STATUS_KM50C[Data->Address][Data->Channel];
}

void TDevKM50C::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	STATUS_KM50C[Data->Address][Data->Channel] = Status;
}
//---------------------------------------------------------------------------