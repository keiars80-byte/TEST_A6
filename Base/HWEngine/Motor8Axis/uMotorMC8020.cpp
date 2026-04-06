//---------------------------------------------------------------------------

#pragma hdrstop

#include "uMotorMC8020.h"
#include "uMotorMC8082Driver.h"
#include "clsMcx314Register.h"
//---------------------------------------------------------------------------
TMotorMC8020 *MotorMC8020;

#pragma package(smart_init)

__fastcall TMotorMC8020::TMotorMC8020()
{
	OpenCardList.set_length(50);
	for (int i = 0; i < OpenCardList.Length; i++)
	{
		OpenCardList[i] = false;
	}

	MotorMC8020Driver = new TMotorMC8020Driver();

	LstMotor = new TThreadList;
	LoadData();
}
//---------------------------------------------------------------------------

__fastcall TMotorMC8020::~TMotorMC8020()
{
	Clear();

	delete LstMotor;
	LstMotor = NULL;

	delete MotorMC8020Driver;
	MotorMC8020Driver = NULL;
}
//---------------------------------------------------------------------------

void  TMotorMC8020::Stop(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);
	if( tmpM->Home == homIng )
	{
		tmpM->Home = homNone;
    }
	MotorMC8020Driver->stop(tmpM);
}
//---------------------------------------------------------------------------

void  TMotorMC8020::IStop(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	MotorMC8020Driver->istop(tmpM);
}
//---------------------------------------------------------------------------

TMotorMcx314Parameter* TMotorMC8020::FindMotor(String Name)
{
	TList *tmpList = LstMotor->LockList();

	TMotorMcx314Parameter *tmp ;

	try
	{
		for (int i = 0; i < tmpList->Count ; i++)
		{
			tmp = (TMotorMcx314Parameter *)tmpList->Items[i];
			if (tmp->Name == Name)
			{
				return tmp;
			}
		}
	}
	__finally
	{
		LstMotor->UnlockList();
	}

	return NULL;
}
//---------------------------------------------------------------------------

void TMotorMC8020::LoadData()
{
	Clear();

	String Path = ExtractFilePath(ParamStr(0));
    Path = Path + "MotorMC8020.lst";

	std::unique_ptr <TStringList > stList(new TStringList);
	if(false == FileExists(Path) )
	{
        return;
	}

	stList->LoadFromFile(Path);

	TStringList *SubList = new TStringList;
	SubList->StrictDelimiter = true;
	SubList->Delimiter = '\t';

	TList *tmpList = LstMotor->LockList() ;

    try
	{
		String sData;

		for (int nRow = 1; nRow < stList->Count ; nRow++)
        {
			TMotorMcx314Parameter *tmpM = new TMotorMcx314Parameter();

			SubList->Clear();

			if( Trim(stList->Strings[nRow]) == "" ) continue; // Data가 빈공간은 패스 ~

			SubList->DelimitedText = Trim(stList->Strings[nRow]);

			tmpM->Name                 = SubList->Strings[1];
			tmpM->Addr                 = SubList->Strings[2].ToInt();
			tmpM->IcNo                 = SubList->Strings[3].ToInt();

			switch( SubList->Strings[4].ToInt() )
			{
				case 1 : tmpM->Axis = axis_1; break;
				case 2 : tmpM->Axis = axis_2; break;
				case 4 : tmpM->Axis = axis_3; break;
				case 8 : tmpM->Axis = axis_4; break;
			}
			tmpM->SV                   = SubList->Strings[5].ToDouble();
			tmpM->V                    = SubList->Strings[6].ToDouble();
			tmpM->MaxV                 = SubList->Strings[6].ToDouble();
			tmpM->AccTime              = SubList->Strings[7].ToDouble();
			tmpM->PulsePCoordinate     = SubList->Strings[8].ToDouble();
			tmpM->EncoderPCoordinate   = SubList->Strings[9].ToDouble();

			if(      SubList->Strings[10] == "mm"     ) tmpM->Coordinate = cooMM;
			else if( SubList->Strings[10] == "pulse"  ) tmpM->Coordinate = cooPulse;
			else if( SubList->Strings[10] == "Angle"  ) tmpM->Coordinate = cooRadian;
			else if( SubList->Strings[10] == "Micron" ) tmpM->Coordinate = cooMicron;
			else                                       tmpM->Coordinate = cooMM;  // default

			tmpM->PreHomeV      = SubList->Strings[11].ToDouble();
			tmpM->HomeSV        = SubList->Strings[12].ToDouble();
			tmpM->HomeV         = SubList->Strings[13].ToDouble();
			tmpM->HomeAcc       = SubList->Strings[14].ToDouble();
            tmpM->DecMode       = decEqual;
			tmpM->Home          = homNone;
			tmpM->Enabled       = false;

			if 		(SubList->Strings[15] == "Line"		) tmpM->DrvMode = drvLine ;
			else if (SubList->Strings[15] == "S-Curve"	) tmpM->DrvMode = drvFullS;
			else                                          tmpM->DrvMode = drvLine ; // default

			if( SubList->Count > 16 )
			{
				if		( SubList->Strings[16] == "ISA" ) tmpM->BoardType = brdISA;
				else if	( SubList->Strings[16] == "PCI" ) tmpM->BoardType = brdPCI;
				else                                      tmpM->BoardType = brdPCI;
			}
			else
			{
				tmpM->BoardType = brdPCI;
			}

			if( SubList->Count > 17 )
			{
				if		( SubList->Strings[17] == "X" ) tmpM->EdgeType = edgeX;
				else if	( SubList->Strings[17] == "Y" ) tmpM->EdgeType = edgeY;
				else                                    tmpM->EdgeType = edgeNone;
			}

			if( SubList->Count > 18 )
			{
				if(SubList->Strings[18] == 0)
				{
					tmpM->HLimitType = HLimitModeOff;
				}
				else
				{
					tmpM->HLimitType = HLimitModeOn;
				}
			}

			if( SubList->Count > 19 )
			{
				if(SubList->Strings[19] == 0)
				{
					tmpM->PulseMode = PulseModeOff;
				}
				else
				{
					tmpM->PulseMode = PulseModeOn;
				}
			}

			tmpList->Add(tmpM);

			Init(tmpM );
		}
		delete SubList;
		SubList = NULL;
	}
	__finally
	{
		LstMotor->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TMotorMC8020::Clear()
{
	TList *tmpList = LstMotor->LockList() ;

	try
	{
		// Motor List 삭제
		for(int i = 0; i < tmpList->Count; i++)
		{
			TMotorMcx314Parameter *tmp = (TMotorMcx314Parameter *)tmpList->Items[i];
            delete tmp;
        }

        tmpList->Clear();
	}
    __finally
    {
		LstMotor->UnlockList();
	}
}
//---------------------------------------------------------------------------

bool TMotorMC8020::Init(TMotorMcx314Parameter *Mcx314Para)
{
//	if ( OpenCardList.Length < Mcx314Para->Addr )
//	{
//		OpenCardList.set_length(Mcx314Para->Addr);
//	}

	if (OpenCardList[Mcx314Para->Addr] == false )
	{
		OpenCardList[Mcx314Para->Addr] = true;
		MotorMC8020Driver->Open(Mcx314Para->Addr);
	}

//	HANDLE ists;
//	if( Mcx314Para->BoardType == brdPCI )
//	{
//		ists = OpenCard_N( Mcx314Para->Addr, isr_sub, 0, 0, 0 );
//
//		if( ists == NULL )
//		{
//			String tmpMsg = "";
//			tmpMsg = tmpMsg + "Name : " + Mcx314Para->Name +  "\nAddress : " + FloatToStr(Mcx314Para->Addr) + "\nAxis : " + IntToStr(Mcx314Para->Axis) + " sensing error";
//			MessageBox(0, tmpMsg.w_str(), L"", MB_ICONWARNING|MB_OK);
//			Mcx314Para->Enabled = false;
//			return Mcx314Para->Enabled;
//		}
//
//		command( Mcx314Para, 0x0f );
//		InWPCI( Mcx314Para->Addr, RR3 );
//		OutWPCI( Mcx314Para->Addr, WR3, 0x0100 );
//	}
//
	MotorMC8020Driver->setWR1(Mcx314Para);
	MotorMC8020Driver->setWR2(Mcx314Para);
	MotorMC8020Driver->setWR3(Mcx314Para);
	MotorMC8020Driver->SetParameter(Mcx314Para);
//
	Mcx314Para->Enabled = true;
	return Mcx314Para->Enabled;
}
//---------------------------------------------------------------------------

float __fastcall TMotorMC8020::GetReadlp(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	float ret = 0.0;
	long pos = MotorMC8020Driver->readlp(tmpM);
	ret = tmpM->PulseToCoordinate(pos);

	return ret;
}
//---------------------------------------------------------------------------

String __fastcall TMotorMC8020::GetReadlpFormat(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	long pos = MotorMC8020Driver->readlp(tmpM);
	float tmpReturnPos = tmpM->PulseToCoordinate(pos);
	if (tmpM->PositionFormat == "") return FloatToStr(tmpReturnPos);

	try
	{
		String tmpPos = FormatFloat(tmpM->PositionFormat, tmpReturnPos);
		return tmpPos;
	}
	catch(...)
	{
		return FloatToStr(tmpReturnPos);
	}
}
//---------------------------------------------------------------------------

bool __fastcall TMotorMC8020::GetPositiveLimitOn(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	//_StopStatus ret = stoSucc;   // return8값 초기화
	mcxRR1 tmp;
	tmp.Data = MotorMC8020Driver->rreg1(tmpM);

	if(tmp.Read.bLMTP  == ON) return true;
	else return false;

}
//---------------------------------------------------------------------------

bool __fastcall TMotorMC8020::GetNegativeLimitOn(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	//_StopStatus ret = stoSucc;   // return8값 초기화
	mcxRR1 tmp;
	tmp.Data = MotorMC8020Driver->rreg1(tmpM);

	if(tmp.Read.bLMTN  == ON) return true;
	else return false;

}
//---------------------------------------------------------------------------

String __fastcall TMotorMC8020::GetReadepFormat(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	long pos = MotorMC8020Driver->readep(tmpM);
	float tmpReturnPos = tmpM->EncoderToCoordinate(pos);
	if (tmpM->PositionFormat == "") return FloatToStr(tmpReturnPos);

	try
	{
		String tmpPos = FormatFloat(tmpM->PositionFormat, tmpReturnPos);
		return tmpPos;
	}
	catch(...)
	{
		return FloatToStr(tmpReturnPos);
	}
}
//---------------------------------------------------------------------------

float __fastcall TMotorMC8020::GetReadep(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	float ret = 0.0;
	long pos = MotorMC8020Driver->readep(tmpM);
	ret = tmpM->EncoderToCoordinate(pos);
	return ret;
}
//---------------------------------------------------------------------------

bool __fastcall TMotorMC8020::GetIsMoving(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	bool t = false;
	t = MotorMC8020Driver->IsMoving(tmpM);
	return t;
}
//---------------------------------------------------------------------------

float __fastcall TMotorMC8020::GetSpeed(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->V;
}
//---------------------------------------------------------------------------

void __fastcall TMotorMC8020::PutSpeed(String Name, float Speed)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->V = Speed;
	MotorMC8020Driver->SetParameter(tmpM);
}
//---------------------------------------------------------------------------

void  TMotorMC8020::lp(String Name, float pos)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	MotorMC8020Driver->lp(tmpM, tmpM->CoordinateToPulse(pos));
}
//---------------------------------------------------------------------------

void  TMotorMC8020::ep(String Name, float pos)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	MotorMC8020Driver->ep(tmpM, tmpM->CoordinateToPulse(pos));
}
//---------------------------------------------------------------------------

_LimitMode __fastcall TMotorMC8020::GetLimit(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->LimitMode;
}
//---------------------------------------------------------------------------

void __fastcall TMotorMC8020::PutLimit(String Name, _LimitMode Mode)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->LimitMode = Mode;
	MotorMC8020Driver->setWR2(tmpM);   // 변경내용 설정
}
//---------------------------------------------------------------------------

void TMotorMC8020::Move(String Name, float position)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	long pulse;

	MotorMC8020Driver->Init(tmpM);
	pulse = tmpM->CoordinateToPulse(position);
	MotorMC8020Driver->move_pulse(tmpM, pulse);
}
//---------------------------------------------------------------------------

void TMotorMC8020::MotorInit(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);
	MotorMC8020Driver->Init(tmpM);
}

void TMotorMC8020::MoveI(String Name, float position)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	long pulse;

	pulse = tmpM->CoordinateToPulse(position);
	MotorMC8020Driver->movei_pulse(tmpM, pulse);
}
//---------------------------------------------------------------------------

void TMotorMC8020::GetMotorList(TStringList* motorlist)
{
	TList *tmpList = LstMotor->LockList() ;

	try
	{
		TMotorMcx314Parameter *tmpInfo;

		for (int i = 0; i < tmpList->Count ; i++)
		{
			tmpInfo = (TMotorMcx314Parameter *) tmpList->Items[i];
	    	String tmpStr = Trim(tmpInfo->Name );
			if( tmpStr != "" ) motorlist->Add(tmpStr);
		}
	}
	__finally
	{
		LstMotor->UnlockList();
    }
}
//---------------------------------------------------------------------------

void  TMotorMC8020::CMoveP(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	MotorMC8020Driver->CMoveP(tmpM);
}
//---------------------------------------------------------------------------

void  TMotorMC8020::CMoveN(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	MotorMC8020Driver->CMoveN(tmpM);
}
//---------------------------------------------------------------------------

float __fastcall TMotorMC8020::GetStartSpeed(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->SV;
}
//---------------------------------------------------------------------------

void  __fastcall TMotorMC8020::PutStartSpeed(String Name, float Speed)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->SV = Speed;
	MotorMC8020Driver->SetParameter(tmpM);
}
//---------------------------------------------------------------------------

float __fastcall TMotorMC8020::GetDecTime(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->DecTime;
}
//---------------------------------------------------------------------------

void __fastcall TMotorMC8020::PutDecTime(String Name, float decTime)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

    tmpM->DecTime = decTime;
	MotorMC8020Driver->SetParameter(tmpM);
}
//---------------------------------------------------------------------------

float __fastcall TMotorMC8020::GetAccTime(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->AccTime;
}
//---------------------------------------------------------------------------

void __fastcall TMotorMC8020::PutAccTime(String Name, float accTime)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->AccTime = accTime;
	MotorMC8020Driver->SetParameter(tmpM);
}
//---------------------------------------------------------------------------

bool __fastcall TMotorMC8020::GetEnabled(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->Enabled;
}
//---------------------------------------------------------------------------

_Home __fastcall TMotorMC8020::GetHome(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->Home;
}
//---------------------------------------------------------------------------

void __fastcall TMotorMC8020::PutHome(String Name, _Home Mode)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);
	tmpM->Home = Mode;
}
//---------------------------------------------------------------------------

void TMotorMC8020::HomeSequence()
{
	TList *tmpList = LstMotor->LockList() ;

    try
	{
        for (int i = 0; i < tmpList->Count ; i++)
        {
			TMotorMcx314Parameter *tmpM = (TMotorMcx314Parameter *) tmpList->Items[i];
			if (tmpM->Home == homIng) HomeSearchSensor2(tmpM->Name) ;
        }
    }
    __finally
    {
		LstMotor->UnlockList();
	}
}
//---------------------------------------------------------------------------

void  TMotorMC8020::HomeSearchSensor2(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	const int ERROR_SECTION = 99;

	mcxWR1 WR_1;
	mcxWR2 WR_2;
	mcxWR2 WR_3;
	switch(tmpM->HomeSEQ)
	{
		case 0 :
//              if (tmpM->Home == homNone)
//              {
			tmpM->Backup();

			//mList[Index]->tmpV   = mList[Index]->V;
			//mList[Index]->tmpAcc = mList[Index]->AccTime;
			//mList[Index]->tmpSV  = mList[Index]->SV;

			tmpM->V = tmpM->PreHomeV;

			MotorMC8020Driver->Init(tmpM);

			tmpM->HomeSEQ++;
			tmpM->Home = homIng;
			// Home Search 를 위한 SW Limit 해제
			WR_2.Data = 0;
			WR_2.Write.bSwLimitP = OFF; // S/W Limit 해제
			WR_2.Write.bSwLimitN = OFF; // S/W Limit 해제

			WR_2.Write.bHwLimitLevelP = tmpM->HLimitType;      // 입력레벨 ON : Hi Active , OFF : Low Active
			WR_2.Write.bHwLimitLevelN = tmpM->HLimitType;      // 입력레벨 ON : Hi Active , OFF : Low Active
			//check leejk 20220316 add:pulseMode
			WR_2.Write.bPulseMode = tmpM->PulseMode;

			MotorMC8020Driver->wreg2(tmpM, WR_2.Data);
//              }
			break;

		case 1 : // Negative Limt까지 빠른 속도로 이동
			// Limit On까지 이동
			WR_1.Data = 0;
			if( tmpM->HLimitType == 1 )
			{
				WR_1.Write.bIn1E = ON;
				WR_1.Write.bIn1L = ON;
			}
			else
			{
				WR_1.Write.bIn1E = ON;
				WR_1.Write.bIn1L = OFF;
			}
			MotorMC8020Driver->wreg1(tmpM, WR_1.Data);
			for(int i = 0 ; i < 10000; i++);
			CMoveN(Name);
			tmpM->HomeSEQ = 3;
			break;

		case 2:
			// Encoder Z(Home) 위치로 이동
			// Z상이 감지 되면 정지
			//if (IsMoving[Index]) break;
			//WR_1.Data = 0;
			//WR_1.Write.bIn1E = ON;
			//WR_1.Write.bIn1L = OFF;
			//MotorMC8020Driver->wreg1(mList[Index]->Addr,mList[Index]->Axis,WR_1.Data);
			//CMoveP(Index);
			//HomeSEQ++;
			break;

		case 3 :
			if (IsMoving[Name]) break;
			WR_1.Data = 0;
			MotorMC8020Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ = 5;
			break;

		case 5 :    // Prepare
			// 속도 설정
			tmpM->SV      = tmpM->HomeSV;
			tmpM->AccTime = tmpM->HomeAcc; // 속도
			tmpM->V       = tmpM->HomeV;
			MotorMC8020Driver->Init(tmpM);

			WR_1.Data = 0;
			if( tmpM->HLimitType == 1 )
			{
				WR_1.Write.bIn1E = ON;
				WR_1.Write.bIn1L = ON;
			}
			else
			{
				WR_1.Write.bIn1E = ON;
				WR_1.Write.bIn1L = OFF;
            }
			MotorMC8020Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ++;
			break;

		case 6 :    // Home Velocity로 Negative 이동
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;

		case 7 :
			if (IsMoving[Name]) break;
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			WR_1.Data = 0;
			if( tmpM->HLimitType == 1 )
			{
            	WR_1.Write.bIn1E = ON;
				WR_1.Write.bIn1L = OFF;
			}
			else
			{
				WR_1.Write.bIn1E = ON;
				WR_1.Write.bIn1L = ON;
			}
			MotorMC8020Driver->wreg1(tmpM, WR_1.Data);
			stemp = Readlp[Name];
			tmpM->HomeSEQ++;
			break;

		case 8 :
			// Positive 이동
			// 센서가 감지되지 않을동안 이동
			CMoveP(Name);
			tmpM->HomeSEQ++;
			break;

		case 9 :
			if(IsMoving[Name]) break;
			etemp = Readlp[Name];
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			WR_1.Data = 0;
			if( tmpM->HLimitType == 1 )
			{
            			WR_1.Write.bIn1E = ON;
				WR_1.Write.bIn1L = ON;
			}
			else
			{
				WR_1.Write.bIn1E = ON;
				WR_1.Write.bIn1L = OFF;
           		}
			MotorMC8020Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ++;
			break;

		case 10 :
			// 센서가 감지될 때까지 Negative 이동
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;

		case 11 :
			if (IsMoving[Name]) break;
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			tmpM->Home = homEnd;

			tmpM->Restore();
			//mList[Index]->SV      = mList[Index]->tmpSV;
			//mList[Index]->AccTime = mList[Index]->tmpAcc;                 // 속도
			//mList[Index]->V       = mList[Index]->tmpV;
			MotorMC8020Driver->Init(tmpM);

			lp(Name, 0);
			ep(Name, 0);
			break;

		case ERROR_SECTION :
			tmpM->Home = homError;
			//MessageDlg("Home Search Error ", mtWarning, TMsgDlgButtons() << mbOK, 0);
			tmpM->Restore();
			MotorMC8020Driver->Init(tmpM);
			break;
	}
}
//---------------------------------------------------------------------------

void TMotorMC8020::StartHome(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->Home = homIng;
	tmpM->HomeSEQ = 0;
}
//---------------------------------------------------------------------------

void  TMotorMC8020::EdgeSet(String Name, int IONo, bool enable)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

//var
    mcxWR1 WR_1;
	WR_1.Data = 0;
//end;

	if( tmpM->BoardType == brdPCI )
	{
		if(enable)
		{
			WR_1.Write.bIn3L = OFF;
			WR_1.Write.bIn3E = ON;
			WR_1.Write.bIn4L = OFF;
			WR_1.Write.bIn4E = ON;
		}
		else
		{
			WR_1.Write.bIn3L = OFF;
			WR_1.Write.bIn3E = OFF;
			WR_1.Write.bIn4L = OFF;
			WR_1.Write.bIn4E = OFF;
		}
	}
	else
	{
	    switch( IONo )
		{
	    	case 3 :

	    		if(enable)
	    		{
					WR_1.Write.bIn3L = OFF;//zzangmin 즉시   정   지
	    			WR_1.Write.bIn3E = ON;//zzangmin
	    		}
	    		else
	    		{
	    			WR_1.Write.bIn3L = OFF;//zzangmin 즉시   정   지
	    			WR_1.Write.bIn3E = OFF;//zzangmin
	    		}

				break;

	    	case 4 :

	    		if(enable)
				{
	    			WR_1.Write.bIn4L = OFF;
	    			WR_1.Write.bIn4E = ON;
	    		}
	    		else
				{
	    			WR_1.Write.bIn4L = OFF;
	    			WR_1.Write.bIn4E = OFF;
	    		}
	    		break;
		}
	}

	MotorMC8020Driver->wreg1( tmpM, WR_1.Data );
}
//---------------------------------------------------------------------------

bool  TMotorMC8020::EdgeGet(String Name, int IONo)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

//var
	bool ret6 = true;//edge
//end
	mcxRR4 tmp4;

	switch( tmpM->Axis )
	{
		case 1:
		case 2:
			tmp4.Data = MotorMC8020Driver->rreg4(tmpM);
			break;
		case 4 :
		case 8 :
			tmp4.Data =  MotorMC8020Driver->rreg5(tmpM);
			break;
	}

	if( tmpM->BoardType == brdPCI )
	{
		if( tmpM->EdgeType == edgeY )
		{
			if( tmp4.Read.bYIN3 == OFF )
			{
				ret6 = true;
			}
			else
			{
				ret6 = false;
			}
		}
		else if( tmpM->EdgeType == edgeX )
		{
			if( tmp4.Read.bXIN3 == OFF )
			{
				ret6 = true;
			}
			else
			{
				ret6 = false;
			}
		}
		switch( IONo )
			{
//				case ONEPIN :
//				case TEGPIN :
				{
//					if( Name == "PROBE_PIN")
					{
						//check bYIN2 -> XIN2 change
//						if( tmp4.Read.bXIN2 == OFF )
						if( tmp4.Read.bYIN2 == OFF )
							ret6 = true;
						else
							ret6 = false;
					}
//					if( Name == "CAMERA")
//					{
//						if( tmp4.Read.bXIN2 == OFF )
//							ret6 = true;
//						else
//							ret6 = false;
//					}
				}
				break;
			}
	}
	else
	{
	    switch( IONo )
		{
			case 3 :

				if( tmpM->EdgeType == edgeY )
				{
					if( tmp4.Read.bYIN2 == OFF )
					{
						ret6 = true;
					}
					else
					{
						ret6 = false;
					}
				}
				else if( tmpM->EdgeType == edgeX )
				{
					if( tmp4.Read.bYIN2 == OFF )
					{
						ret6 = true;
					}
					else
					{
						ret6 = false;
					}
				}
				break;

			case 4 :

				if( tmpM->EdgeType == edgeY )
				{
					if( tmp4.Read.bYIN3 == OFF )
					{
						ret6 = true;
					}
					else
					{
						ret6 = false;
					}
				}
				else if( tmpM->EdgeType == edgeX )
				{
					if( tmp4.Read.bYIN3 == OFF )
					{
						ret6 = true;
					}
					else
					{
						ret6 = false;
					}
				}
				break;
		}
	}

	return ret6;
}
//---------------------------------------------------------------------------
