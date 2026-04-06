//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsDevTM2.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

template <class T>
void VectorClear(std::vector<T>& tmpObj)
{
	std::vector<T> obj;
	obj.swap(tmpObj);
}

__fastcall TDevTM2::TDevTM2()
{
	mName = "TM2";
	
	TMSMT_MNG	= new TTmsMaptableMng();
}

__fastcall TDevTM2::~TDevTM2()
{
	std::vector<S_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		std::vector<S_TMS_VALUE*>::iterator p = (*v)->Value.begin();

		while( p != (*v)->Value.end() )
		{
			delete (S_TMS_VALUE*)(*p);
			++p;
		}
		(*v)->Value.clear();
		VectorClear((*v)->Value);
		delete *v;
		++v;
	}
	mv_Data_Storage.clear();
	VectorClear(mv_Data_Storage);
}
//---------------------------------------------------------------------------

void TDevTM2::Create(S_COMM_DATA *Data)
{
	mv_Data_Storage.push_back(new S_DATA_STORAGE);
	mv_Data_Storage[mv_Data_Storage.size()-1]->Addr = Data->Address;
	mv_Data_Storage[mv_Data_Storage.size()-1]->Chan = Data->Channel;

	Init(Data);
}
//---------------------------------------------------------------------------

void TDevTM2::Init(S_COMM_DATA *Data)
{
	std::vector<S_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if((*v)->Addr == Data->Address && (*v)->Chan == Data->Channel )
		{
			std::vector<S_TMS_MAPTABLE*>::const_iterator p = TMSMT_MNG->MapData.begin();

			(*v)->Value.reserve(TMSMT_MNG->MapData.size());

			while( p != TMSMT_MNG->MapData.end() )
			{
				if( (*p)->Channel == "0" || (*p)->Channel == Data->Channel )
				{
					(*v)->Value.push_back(new S_TMS_VALUE);
					(*v)->Value[(*v)->Value.size()-1]->PName 	= (*p)->PName;
					(*v)->Value[(*v)->Value.size()-1]->Address 	= (*p)->Address;
					(*v)->Value[(*v)->Value.size()-1]->Value    = "";
				}
				++p;
			}
			std::vector<S_TMS_VALUE*>((*v)->Value).swap((*v)->Value);
			return;
		}
		++v;
	}
	std::vector<S_DATA_STORAGE*>(mv_Data_Storage).swap(mv_Data_Storage);
	return;
}
//---------------------------------------------------------------------------

S_TMS_MAPTABLE __fastcall TDevTM2::Get_MapData(S_COMM_DATA* Data)
{
	bool Find = false;

	std::vector<S_DATA_STORAGE*>::const_iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr == Data->Address && (*v)->Chan == Data->Channel )
		{
			Find = true;
			break;
		}
		++v;
	}

	if( Find == true )
	{
		S_TMS_MAPTABLE* tmp = TMSMT_MNG->MAP_DATA((*v)->Chan, Data->CmdName);
		return *tmp;
	}
	else
	{
		Create(Data);

		v = mv_Data_Storage.begin();

		while( v != mv_Data_Storage.end() )
    	{
    		if( (*v)->Addr == Data->Address && (*v)->Chan == Data->Channel )
			{
    			break;
    		}
			++v;
		}
		S_TMS_MAPTABLE* tmp = TMSMT_MNG->MAP_DATA((*v)->Chan, Data->CmdName);
		return *tmp;
	}
}
//---------------------------------------------------------------------------

String TDevTM2::Get_Value(S_COMM_DATA *Data)
{
	AnsiString Val = "";

	std::vector<S_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address && (*v)->Chan == Data->Channel )
		{
			std::vector<S_TMS_VALUE*>::iterator p = (*v)->Value.begin();

			while( p != (*v)->Value.end() )
			{
				if( (*p)->PName == Data->CmdName )
				{
					Val = (*p)->Value;
					return Val;
				}
				++p;
			}
		}
		++v;
	}
	return NULL;
}

void TDevTM2::Set_Value(S_COMM_DATA *Data, String Value)
{
	std::vector<S_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address && (*v)->Chan == Data->Channel )
		{
			std::vector<S_TMS_VALUE*>::iterator p = (*v)->Value.begin();
                                                  
			while( p != (*v)->Value.end() )
			{
				if( (*p)->PName == Data->CmdName )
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
		if( (*v)->Addr  == Data->Address && (*v)->Chan == Data->Channel )
		{
			std::vector<S_TMS_VALUE*>::iterator p = (*v)->Value.begin();

			while( p != (*v)->Value.end() )
			{
				if( (*p)->PName == Data->CmdName )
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

AnsiString TDevTM2::MakeFunc(AnsiString name)
{
	int tmp = StrToIntDef(name.SubString(1,1), 0);

	AnsiString result = "";

	switch( tmp )
	{
		case 0 :
			result = "1";
		break;

		case 1 :
			result = "2";
		break;

		case 3 :
			result = "4";
		break;

		case 4 :
            result = "3";
		break;
	}
	return result;
}

AnsiString TDevTM2::MakeFunc(AnsiString name, AnsiString value)
{
	AnsiString result = "6";

	return result;
}
//---------------------------------------------------------------------------

void __fastcall TDevTM2::MakeMsg(S_COMM_DATA *ComData)
{
	AnsiString Msg = "";
	unsigned short crc	= 0x0000;
	S_TMS_MAPTABLE tmp = Get_MapData(ComData);
	AnsiString cAddress = FormatFloat("00000", tmp.Address.ToDouble()-1);
	char cmsg[8] = { 0x00, };

	cmsg[0]	= StrToIntDef("0x" + IntToStr(ComData->Address),0);
	
	if( ComData->Value == "" )
	{
		cmsg[1]	= StrToIntDef("0x" + MakeFunc(cAddress),0);
	}
	else
	{
		cmsg[1]	= StrToIntDef("0x" + MakeFunc(cAddress, ComData->Value),0);
	}

	cAddress = IntToHex(cAddress.SubString(2,4).ToIntDef(0),4);

	cmsg[2]	= StrToIntDef("0x"+cAddress.SubString(1,2),0);
	cmsg[3]	= StrToIntDef("0x"+cAddress.SubString(3,2),0);

	if( ComData->Value == "" )
	{
		cmsg[4]	= 0x00;
		cmsg[5]	= 0x01;
	}
	else
	{
		AnsiString sendvalue  = IntToHex(StrToIntDef(ComData->Value.Delete(ComData->Value.Pos("."),1),0),4);

	    //IntToHex 함수 특성상 음수는 8Byte 처리
	    if( sendvalue.Length() == 8 )
	    {
	    	cmsg[4]	= StrToIntDef("0x"+sendvalue.SubString(5,2),0);
	    	cmsg[5]	= StrToIntDef("0x"+sendvalue.SubString(7,2),0);
	    }
	    else
		{
	    	cmsg[4]	= StrToIntDef("0x"+sendvalue.SubString(1,2),0);
	    	cmsg[5]	= StrToIntDef("0x"+sendvalue.SubString(3,2),0);
		}
	}

	crc = CRC16(cmsg, 6);

	cmsg[6] = (unsigned char)(crc&0x00FF);
	cmsg[7] = (unsigned char)((crc>>8)&0x00FF);

	Msg = Msg + cmsg[0] + cmsg[1] + cmsg[2] + cmsg[3] + cmsg[4] + cmsg[5] + cmsg[6] + cmsg[7];

	ComData->Msg = Msg;
	ComData->ReplyMsg = true;
}
//---------------------------------------------------------------------------

int	TDevTM2::SizeCheck(AnsiString msg)
{
	AnsiString tmp = "";

	if( msg.c_str()[1] != 0x06 )
	{
		tmp = tmp + IntToHex((unsigned char)msg.c_str()[2],2);
		int size = StrToIntDef("0x"+tmp,0);

		return size + 5;
	}
	else
	{
		return 8;
	}
}

bool TDevTM2::CRCCheck(int size, AnsiString msg)
{
	unsigned short crc =  0x0000;
	unsigned short getcrc = 0x0000;

	AnsiString tmp = msg.SubString(size-1,2);

	crc = tmp.c_str()[1]&0xFF;
	crc = crc<<8;
	crc = crc + (tmp.c_str()[0]&0xFF);

	getcrc = CRC16(msg.SubString(1, size-2).c_str(), size-2);

	if( getcrc == crc )
	{
		return true;
	}

	return false;
}
//---------------------------------------------------------------------------

bool __fastcall TDevTM2::AnalysisMsg(S_COMM_DATA *ComData, AnsiString RecvMsg)
{
	bool ret = false;
	//국번 (1byte)
	AnsiString Address  = "";
	AnsiString Function = "";
	AnsiString Byte		= "";
	AnsiString Data		= "";

	//for 0x06 function
	AnsiString sAddress = "";

	// 명령 (1byte)
	// Data Byte (1byte)
	// Data
	// CRC (2byte)

	int tmp = SizeCheck(RecvMsg);

	if( RecvMsg.Length() >= tmp )
	{
		if( CRCCheck(tmp, RecvMsg) == true )
		{
			Address = Address + IntToHex((unsigned char)RecvMsg.c_str()[0],2);
			Function = Function + IntToHex((unsigned char)RecvMsg.c_str()[1],2);

			if( Function != "06" )
			{
				Byte	 = Byte + IntToHex((unsigned char)RecvMsg.c_str()[2],2);
				Data	 = RecvMsg.SubString(4, tmp-5);
			}
			else
			{
				Byte = Byte + IntToHex((unsigned char)RecvMsg.c_str()[2],2);
				Byte = Byte + IntToHex((unsigned char)RecvMsg.c_str()[3],2);

				Data = RecvMsg.SubString(5,tmp-6);
			}

			DataAnalysis(ComData, Address, Function, Byte, Data);

			ret = true;
		}
		else
		{
			ret = false;
		}
	}

	return ret;
}
//---------------------------------------------------------------------------

void TDevTM2::Set_Value(S_COMM_DATA *Data, int Addr, AnsiString Value)
{
	std::vector<S_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address && (*v)->Chan == Data->Channel )
		{
			std::vector<S_TMS_VALUE*>::iterator p = (*v)->Value.begin();

			while( p != (*v)->Value.end() )
			{
				if( (*p)->Address ==  Addr )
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

void TDevTM2::DataAnalysis(S_COMM_DATA* ComData, AnsiString Address, AnsiString Function, AnsiString Byte, AnsiString Data)
{
	int index = StrToIntDef("0x"+Byte,0);
	int func  = StrToIntDef("0x"+Function,0);
	int tmp = 0;

	AnsiString tmpbuf = "";
	int tmpValue = 0;
	AnsiString tmpAddr = "";
	AnsiString buf = "";

	tmpAddr = tmpAddr + IntToHex((unsigned char)ComData->Msg.c_str()[2],2);
	tmpAddr = tmpAddr + IntToHex((unsigned char)ComData->Msg.c_str()[3],2);

	int StartAddr = StrToIntDef("0x"+tmpAddr,0);

	if( func == 1 )
	{
		StartAddr = StartAddr + 00000;
		while( tmp < index )
		{
			Set_Value(ComData, IntToStr(StrToIntDef("0x"+IntToHex((unsigned char)Data.c_str()[tmp],1),0)) );
			++tmp;
		}
	}
	else if( func == 2 )
	{
		StartAddr = StartAddr + 10000;

		while( tmp < index)
		{
			++tmp;
		}
	}
	else if( func == 3 || func == 4)
	{
		if( func == 3 ) StartAddr = StartAddr + 40000;
		else if( func == 4 ) StartAddr = StartAddr + 30000;

		int AddrOffset = 0 ;
		while( tmp < index )
		{
			buf    = "";
			tmpbuf = "";
			tmpbuf = tmpbuf + IntToHex((unsigned char)Data.c_str()[tmp],2);
			tmpbuf = tmpbuf + IntToHex((unsigned char)Data.c_str()[tmp+1],2);
			tmpValue = StrToIntDef("0x"+tmpbuf,0);

			if( ExceptionCheck(func, StartAddr + AddrOffset+1) == true )
			{
				int bit = 0x0001;

				for( int i = 0; i < 10; i++)
				{
					if( tmpValue & bit ) buf.Insert("1",0);
					else buf.Insert("0",0);
					bit = bit << 1;
				}
			}
			else
			{
				if( tmpValue & 0x8000 ) tmpValue = tmpValue - (0xFFFF + 1);
				buf = IntToStr(tmpValue);
			}

			Set_Value(ComData, buf);

			AddrOffset++;
			tmp = tmp + 2;
		}
	}
	else if( func == 6 )
	{
		StartAddr = index + 40000;

		tmpbuf = "";
		tmpbuf = tmpbuf + IntToHex((unsigned char)Data.c_str()[0],2);
		tmpbuf = tmpbuf + IntToHex((unsigned char)Data.c_str()[1],2);
		tmpValue = StrToIntDef("0x"+tmpbuf,0);

		if( tmpValue & 0x8000 ) tmpValue = tmpValue - (0xFFFF + 1);

		Set_Value(ComData, IntToStr(tmpValue));
	}
}

bool TDevTM2::ExceptionCheck(int func, int startaddr)
{
	if( func == 4 && startaddr == 31025 )
	{
		return true;
	}
	return false;
}

E_COMM_STATUS TDevTM2::Get_Status(S_COMM_DATA *Data)
{
	E_COMM_STATUS ret = stsNone;

	std::vector<S_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address && (*v)->Chan == Data->Channel )
		{
			ret = (*v)->Status;
			break;
		}
		++v;
	}

	return ret;
}

void TDevTM2::Set_Status(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	std::vector<S_DATA_STORAGE*>::iterator v = mv_Data_Storage.begin();

	while( v != mv_Data_Storage.end() )
	{
		if( (*v)->Addr  == Data->Address && (*v)->Chan == Data->Channel )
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
		if( (*v)->Addr  == Data->Address && (*v)->Chan == Data->Channel )
		{
			(*v)->Status = Status;
			return;
		}
		++v;
	}
}
//---------------------------------------------------------------------------


 #define POLYNORMAL 0xA001
 unsigned short TDevTM2::CRC16(unsigned char *nData, int wLength)
 {
	static const unsigned short wCRCTable[] =
	{
    	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, 0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
    	0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, 0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
    	0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40, 0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
    	0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641, 0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
    	0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240, 0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
    	0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41, 0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
    	0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, 0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
    	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640, 0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
    	0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240, 0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
    	0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, 0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
    	0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41, 0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
    	0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640, 0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
    	0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241, 0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
    	0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40, 0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
    	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, 0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
		0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, 0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040
	};

	unsigned char nTemp;
	unsigned short wCRCWord = 0xFFFF;
	while(wLength--)
	{
		nTemp = *nData++^wCRCWord;
		wCRCWord >>= 8;
		wCRCWord ^= wCRCTable[nTemp];
	}
	return wCRCWord;
 }
