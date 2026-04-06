//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevYLC_101.h"

#include <math.h>

//---------------------------------------------------------------------------

#pragma package(smart_init)

template <class T>
void VectorClear(std::vector<T>& tmpObj)
{
	std::vector<T> obj;
	obj.swap(tmpObj);
}

__fastcall TDevYLC_101::TDevYLC_101()
{
	mName = "YLC101";
}
__fastcall TDevYLC_101::~TDevYLC_101()
{
	mv_Data_Storage.clear();
	VectorClear(mv_Data_Storage);
}
//---------------------------------------------------------------------------

void TDevYLC_101::Create(S_COMM_DATA *Data)
{
	mv_Data_Storage.push_back(new S_YLC_DATA_STORAGE);
	mv_Data_Storage[mv_Data_Storage.size()-1]->Addr = Data->Address;

	Init(Data);
}
//---------------------------------------------------------------------------

void TDevYLC_101::Init(S_COMM_DATA *Data)
{
	std::vector<S_YLC_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if((*v)->Addr == Data->Address )
		{
			(*v)->Value.push_back(new S_YLC_VALUE);
			std::vector<S_YLC_VALUE*>::iterator p = (*v)->Value.end() - 1;
			(*p)->CmdName = Data->CmdName;
			std::vector<S_YLC_VALUE*>((*v)->Value).swap((*v)->Value);
			return;
		}
		++v;
	}
	std::vector<S_YLC_DATA_STORAGE*>(mv_Data_Storage).swap(mv_Data_Storage);
	return;
}
//---------------------------------------------------------------------------

String TDevYLC_101::Get_Value(S_COMM_DATA *Data)
{
	String Value = "";

	std::vector<S_YLC_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address )
		{
			std::vector<S_YLC_VALUE*>::iterator p = (*v)->Value.begin();

			while( p != (*v)->Value.end() )
			{
				if( (*p)->CmdName == Data->CmdName )
				{
					Value = (*p)->Value;
					return Value;
				}
				++p;
			}
		}
		++v;
	}

	return NULL;
}

void TDevYLC_101::Set_Value(S_COMM_DATA *Data, String Value)
{
	std::vector<S_YLC_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address )
		{
			std::vector<S_YLC_VALUE*>::iterator p = (*v)->Value.begin();

			while( p != (*v)->Value.end() )
			{
				if( (*p)->CmdName == Data->CmdName )
				{
					(*p)->Value = Value;
					return;
				}
				++p;
			}
		}
		++v;
	}

    // 데이터를 저장할 공간이 생성되있지 않으므로 생성하고 저장.
	Create(Data);

	v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address )
		{
			std::vector<S_YLC_VALUE*>::iterator p = (*v)->Value.begin();

			while( p != (*v)->Value.end() )
			{
				if( (*p)->CmdName == Data->CmdName )
				{
					(*p)->Value = Value;
					return;
				}
				++p;
			}
		}
		++v;
	}
}
//---------------------------------------------------------------------------

void __fastcall TDevYLC_101::MakeMsg(S_COMM_DATA *Data)
{
	AnsiString Msg = "";
	int iValue = StrToIntDef(Data->Value, 0);
	AnsiString sValue = "";
	AnsiString sAddress = IntToHex(Data->Address,2);

	if( Data->CmdName == "SET_MODE" )
	{
		sValue = IntToHex(iValue,4);
		sValue = sValue.LowerCase();
		Msg = Msg + STX + sAddress + "10" + sValue + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_PV" )
	{
		Msg = Msg + STX + sAddress + "11" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_POWER" )
	{
		sValue = IntToHex(iValue,4);
		sValue = sValue.LowerCase();
		Msg = Msg + STX + sAddress + "12" + sValue + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_BIT" )
	{
		sValue = IntToHex(iValue,4);
		sValue = sValue.LowerCase();
		Msg = Msg + STX + sAddress + "13" + sValue + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_SAFTY_RANGE" )
	{
		sValue = IntToHex(iValue,4);
		sValue = sValue.LowerCase();
		Msg = Msg + STX + sAddress + "14" + sValue + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_TARGET_SENSOR" )
	{
        iValue = iValue;
		sValue = IntToHex(iValue,4);
		sValue = sValue.LowerCase();
		Msg = Msg + STX + sAddress + "15" + sValue + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_POWER" )
	{
		Msg = Msg + STX + sAddress + "16" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_BIT" )
	{
		Msg = Msg + STX + sAddress + "17" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_SENSOR" )
	{
		Msg = Msg + STX + sAddress + "18" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_SAFTY_RANGE" )
	{
		Msg = Msg + STX + sAddress + "19" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_TARGET_SENSOR" )
	{
		Msg = Msg + STX + sAddress + "1a" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_SM_PV" )
	{
		Msg = Msg + STX + sAddress + "1b" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_MODE" )
	{
		Msg = Msg + STX + sAddress + "1c" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_SAFTY_BIT" )
	{
		Msg = Msg + STX + sAddress + "1d" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_ADC_READ_IVL" )
	{
		sValue = IntToHex(iValue,4);
		sValue = sValue.LowerCase();
		Msg = Msg + STX + sAddress + "1e" + sValue + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_ADC_READ_IVL" )
	{
		Msg = Msg + STX + sAddress + "1f" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_MAX_POWER" )
	{
		sValue = IntToHex(iValue,4);
		sValue = sValue.LowerCase();
		Msg = Msg + STX + sAddress + "20" + sValue + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_MAX_POWER" )
	{
		Msg = Msg + STX + sAddress + "21" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_SAFE_COUNT" )
	{
		sValue = IntToHex(iValue,4);
		sValue = sValue.LowerCase();
		Msg = Msg + STX + sAddress + "22" + sValue + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "SET_POW_LEVEL" )
	{
		sValue = IntToHex(iValue,4);
		sValue = sValue.LowerCase();
		Msg = Msg + STX + sAddress + "23" + sValue + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_SAFE_COUNT" )
	{
		Msg = Msg + STX + sAddress + "24" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_POW_LEVEL" )
	{
		Msg = Msg + STX + sAddress + "25" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}
	else if( Data->CmdName == "GET_WHOLE_VALUE" )
	{
		Msg = Msg + STX + sAddress.LowerCase() + "30" + "0000" + ETX;

		Data->Msg = Msg;
		Data->ReplyMsg = true;
	}

}
//---------------------------------------------------------------------------

bool __fastcall TDevYLC_101::AnalysisMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;

	String tmpData = "";
	int nStart = 0;
	int Count = 0;

	//------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
	std::auto_ptr <TStringList > Recv_Data(new TStringList);
	Recv_Data->StrictDelimiter = true;
	Recv_Data->Delimiter       = ',';

	std::auto_ptr <TStringList > Recv_Data_1(new TStringList);
	Recv_Data_1->StrictDelimiter = true;
	Recv_Data_1->Delimiter       = ',';
	//------------------------------------------------------------------

	try
	{
		if( RecvMsg.Pos(STX) > 0 && RecvMsg.Pos(ETX) > 0 )
	    {
	    	nStart = RecvMsg.Pos(STX) + 1;
	    	Count = RecvMsg.Pos(ETX);
	    	tmpData = RecvMsg.SubString(nStart,Count - 2);

	    	if( tmpData == NAK )
	    	{
				Set_Status(Data, stsBad);
	    		return false;
	    	}
	    	else if( Data->CmdName == "GET_PV" )
	    	{
				tmpData = Trim(tmpData);
				Recv_Data->DelimitedText = tmpData;

	    		Data->CmdName = "POWER";
	    		Set_Value(Data, HexToDec(Recv_Data->Strings[0]));

	    		Data->CmdName = "BIT";
	    		Set_Value(Data, HexToDec(Recv_Data->Strings[1]));

	    		Data->CmdName = "SENSOR";
	    		Set_Value(Data, HexToDecComp(Recv_Data->Strings[2]));
	    	}
	    	else if( Data->CmdName == "GET_POWER" )
	    	{
	    		Data->CmdName = "POWER";
	    		Set_Value(Data, HexToDec(tmpData));
	    	}
	    	else if( Data->CmdName == "GET_BIT" )
	    	{
	    		Data->CmdName = "BIT";
	    		Set_Value(Data, HexToDec(tmpData[4]));
	    	}
	    	else if( Data->CmdName == "GET_SENSOR" )
	    	{
	    		Data->CmdName = "SENSOR";
//	    		Set_Value(Data, HexToDec(tmpData));
				Set_Value(Data, HexToDecComp(tmpData));
			}
			else if( Data->CmdName == "GET_SAFTY_RANGE" )
	    	{
	    		Data->CmdName = "SAFTY_RANGE";
	    		Set_Value(Data, HexToDec(tmpData[4]));
	    	}
	    	else if( Data->CmdName == "GET_TARGET_SENSOR" )
	    	{
	    		Data->CmdName = "TARGET_SENSOR";
	    		Set_Value(Data, HexToDec(tmpData));
			}
	    	else if( Data->CmdName == "GET_SM_PV" )
	    	{
				tmpData = Trim(tmpData);
				Recv_Data->DelimitedText = tmpData;

	    		Data->CmdName = "BIT";
	    		Set_Value(Data, HexToDec(Recv_Data->Strings[0]));

	    		Data->CmdName = "SENSOR";
				// Kevin Sensor Mode시 PV로 읽을때 Sensor 값만 유일하게 10진수로 들어오기때문에 이렇게 수정
				Set_Value(Data, StrToInt(Recv_Data->Strings[1]));
	    	}
	    	else if( Data->CmdName == "GET_SAFTY_BIT" )
	    	{
	    		Data->CmdName = "SAFTY_BIT";
	    		Set_Value(Data, HexToDec(tmpData[4]));
	    	}
	    	else if( Data->CmdName == "GET_MODE" )
			{
				tmpData = tmpData[4];
				Data->CmdName = "MODE";
				switch( tmpData.ToInt() )
	    		{
	    			case 0 : Set_Value(Data, "MANUAL_MODE"); break;
	    			case 1 : Set_Value(Data, "AUTO_MODE"  ); break;
	    			case 2 : Set_Value(Data, "SENSOR_MODE"); break;
					case 3 : Set_Value(Data, "NONE_MODE"  ); break;
	    		}
	    	}
	    	else if( Data->CmdName == "SET_MODE" && Data->Value == "3" )
	    	{
//	    		InitScanDataFile(Data->Address);
//
//				tmpSeparators << ']';
//				tmpWhiteSpace << '[';
//				tmpData = Trim(tmpData);
//				ExtractStrings(tmpSeparators, tmpWhiteSpace, tmpData.c_str(), Recv_Data);
//				for( int i = 0; i < Recv_Data->Count; i++ )
//				{
//					tmpSeparators << ',';
//
//					ExtractStrings(tmpSeparators, tmpWhiteSpace, tmpData.c_str(), Recv_Data_1);
//
//					ScanDataSaveToFile( Data->Address,
//	    								HexToDec(Recv_Data_1->Strings[0]),
//										Recv_Data_1->Strings[1],
//										HexToDecComp(Recv_Data_1->Strings[2]) );
//
//					Recv_Data_1->Delete(0);
//					Recv_Data_1->Delete(0);
//					Recv_Data_1->Delete(0);
//				}
	    	}
	    	else if( Data->CmdName == "GET_ADC_READ_IVL" )
	    	{
	    		Data->CmdName = "ADC_READ_IVL";
	    		Set_Value(Data, HexToDec(tmpData[4]));
	    	}
	    	else if( Data->CmdName == "GET_MAX_POWER" )
	    	{
	    		Data->CmdName = "MAX_POWER";
	    		Set_Value(Data, HexToDec(tmpData));
	    	}
	    	else if( Data->CmdName == "GET_SAFE_COUNT" )
	    	{
	    		Data->CmdName = "SAFE_COUNT";
	    		Set_Value(Data, HexToDec(tmpData));
	    	}
	    	else if( Data->CmdName == "GET_POW_LEVEL" )
			{
	    		Data->CmdName = "POW_LEVEL";
	    		Set_Value(Data, HexToDec(tmpData));
			}
			else if( Data->CmdName == "GET_WHOLE_VALUE" )
			{
				tmpData = Trim(tmpData);
				Recv_Data->DelimitedText = tmpData;
				AnsiString tmpAdress;
				tmpAdress = Recv_Data->Strings[0];
				Data->Address = strtoll(tmpAdress.c_str(),NULL,16);

				Data->CmdName = "POWER";
				Set_Value(Data, HexToDec(Recv_Data->Strings[2]));

				Data->CmdName = "BIT";
				Set_Value(Data, HexToDec(Recv_Data->Strings[3]));

				Data->CmdName = "SENSOR";
				Set_Value(Data, HexToDecComp(Recv_Data->Strings[4]));

				Data->CmdName = "SAFTY_RANGE";
				Set_Value(Data, HexToDec(Recv_Data->Strings[5]));

				Data->CmdName = "TARGET_SENSOR";
				Set_Value(Data, HexToDec(Recv_Data->Strings[6]));

				tmpData = Recv_Data->Strings[7];
				Data->CmdName = "MODE";
				switch( tmpData.ToInt() )
	    		{
	    			case 0 : Set_Value(Data, "MANUAL_MODE"); break;
	    			case 1 : Set_Value(Data, "AUTO_MODE"  ); break;
	    			case 2 : Set_Value(Data, "SENSOR_MODE"); break;
					case 3 : Set_Value(Data, "NONE_MODE"  ); break;
				}

				Data->CmdName = "SAFTY_BIT";
				Set_Value(Data, HexToDec(Recv_Data->Strings[8]));

				Data->CmdName = "ADC_READ_IVL";
				Set_Value(Data, HexToDec(Recv_Data->Strings[9]));

				Data->CmdName = "MAX_POWER";
				Set_Value(Data, HexToDec(Recv_Data->Strings[10]));

				Data->CmdName = "SAFE_COUNT";
				Set_Value(Data, HexToDec(Recv_Data->Strings[11]));

				Data->CmdName = "POW_LEVEL";
				Set_Value(Data, HexToDec(Recv_Data->Strings[12]));

			}

			Set_Status(Data, stsGood);
			ret = true;
		}
	}
	catch(...)
	{
		return false;
	}

	return ret;
}
//---------------------------------------------------------------------------

E_COMM_STATUS TDevYLC_101::Get_Status(S_COMM_DATA *Data)
{
	std::vector<S_YLC_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address )
		{
			return (*v)->Status;
		}
		++v;
	}

	return stsNone;
}

void TDevYLC_101::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	std::vector<S_YLC_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address )
		{
			(*v)->Status = Status;
			return;
		}
		++v;
	}

	Create(Data);

	v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address )
		{
         	(*v)->Status = Status;
		}
		++v;
	}
}
//---------------------------------------------------------------------------

AnsiString TDevYLC_101::HexToDec(AnsiString Value)
{
	String tmp = "";
	int  tmp_1 = 0;

	tmp_1 = StrToIntDef("0x" + Value,0);
	tmp = IntToStr(tmp_1);

	return tmp;
}

AnsiString TDevYLC_101::HexToDecComp(AnsiString Value)
{
	String tmp = "";
	int  tmp_1 = 0;

	tmp_1 = StrToIntDef("0x" + Value,0);
	tmp = IntToStr(tmp_1/256);

	return tmp;
}
//---------------------------------------------------------------------------

void TDevYLC_101::ScanDataSaveToFile(int Addr, String Power, String Bit, String Sensor)
{
	TStringList* stList = new TStringList();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "\\Data\\" + "ScanData_" + IntToStr(Addr) + ".csv";

	if( FileExists(Path) )
	{
		stList->LoadFromFile(Path);
	}

	String tmp = Power + "," + Bit + "," + Sensor + ",";

	stList->Add(tmp);
	stList->SaveToFile(Path);    // 리스트내용 파일에 저장

	delete stList;
}
//---------------------------------------------------------------------------

void TDevYLC_101::InitScanDataFile(int Addr)
{
	TStringList* stList = new TStringList();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "\\Data\\" + "ScanData_" + IntToStr(Addr) + ".csv";

	// 파일이 존재하면 지우고, 파일이 없으면 새파일 생성
	if( FileExists(Path) == true ) DeleteFile(Path);

	stList->Clear();

	String tmp = "POWER, BIT, SENSOR,";
	stList->Add(tmp);
	stList->SaveToFile(Path);    // 리스트내용 파일에 저장
	delete stList;
}
//---------------------------------------------------------------------------

