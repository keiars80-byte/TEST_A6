//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uMotor.h"

#include <memory>
#include "pmc4bpci.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TMotor  *Motor;

__fastcall TMotor::TMotor()
{
	LstMotor = new TThreadList;

	Mcx314Driver = new TMotorMcx314Driver();

	LoadData();
}
//---------------------------------------------------------------------------

__fastcall TMotor::~TMotor()
{
	Clear();
	delete LstMotor;
	delete Mcx314Driver;
}
//---------------------------------------------------------------------------

void TMotor::LoadData()
{
	Clear();

	String Path = ExtractFilePath(Application->ExeName);
    Path = Path + "MotorData.lst";

	std::auto_ptr <TStringList > stList(new TStringList);
	TStringList *SubList = new TStringList;

	SubList->StrictDelimiter = true;
	SubList->Delimiter = '\t';

    stList->LoadFromFile(Path);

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

			switch( SubList->Strings[3].ToInt() )
			{
				case 1 : tmpM->Axis = axis_1; break;
				case 2 : tmpM->Axis = axis_2; break;
				case 4 : tmpM->Axis = axis_3; break;
				case 8 : tmpM->Axis = axis_4; break;
			}
			tmpM->SV                   = SubList->Strings[4].ToDouble();
			tmpM->V                    = SubList->Strings[5].ToDouble();
			tmpM->MaxV                 = SubList->Strings[5].ToDouble();
			tmpM->AccTime              = SubList->Strings[6].ToDouble();
			tmpM->PulsePCoordinate     = SubList->Strings[7].ToDouble();
			tmpM->EncoderPCoordinate   = SubList->Strings[8].ToDouble();

			if(      SubList->Strings[9] == "mm"     ) tmpM->Coordinate = cooMM;
			else if( SubList->Strings[9] == "pulse"  ) tmpM->Coordinate = cooPulse;
			else if( SubList->Strings[9] == "Angle"  ) tmpM->Coordinate = cooRadian;
			else if( SubList->Strings[9] == "Micron" ) tmpM->Coordinate = cooMicron;
			else                                       tmpM->Coordinate = cooMM;  // default

			tmpM->PreHomeV      = SubList->Strings[10].ToDouble();
			tmpM->HomeSV        = SubList->Strings[11].ToDouble();
			tmpM->HomeV         = SubList->Strings[12].ToDouble();
			tmpM->HomeAcc       = SubList->Strings[13].ToDouble();
            tmpM->DecMode       = decEqual;
			tmpM->Home          = homNone;
			tmpM->Enabled       = false;

			if (SubList->Strings[14] == "Line")         tmpM->DrvMode = drvLine ;
			else if (SubList->Strings[14] == "S-Curve") tmpM->DrvMode = drvFullS;
			else                                        tmpM->DrvMode = drvLine ; // default

			if( SubList->Count > 15 )
			{
				if( SubList->Strings[15] == "ISA" )		 tmpM->BoardType = brdISA;
				else if( SubList->Strings[15] == "PCI" ) tmpM->BoardType = brdPCI;
				else                                     tmpM->BoardType = brdPCI;
			}
			else
			{
				tmpM->BoardType = brdPCI;
			}

			// JJangse 2018.06.18 : ProbePin XY Limit On/Off Change
			if( SubList->Count > 16 )
			{
				tmpM->HLimitType = StrToIntDef(SubList->Strings[16],0);
			}
			//-------------------------------------------------------

			tmpList->Add(tmpM);
		}
		delete SubList;
	}
	__finally
	{
		LstMotor->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TMotor::Open()
{
	TList *tmpList = LstMotor->LockList();

	try
	{
		for( int i = 0; i < tmpList->Count; i++ )
		{
			TMotorMcx314Parameter *tmpM = (TMotorMcx314Parameter*) tmpList->Items[i];
			Mcx314Driver->Init(tmpM);
		}
	}
	__finally
	{
		LstMotor->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TMotor::Clear()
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

TMotorMcx314Parameter* TMotor::FindMotor(String Name)
{
	TList *tmpList = LstMotor->LockList() ;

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

// Kevin add : to check enable status.
bool __fastcall TMotor::GetEnabled(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->Enabled;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutHome(String Name, _Home Mode)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);
	tmpM->Home = Mode;
}
//---------------------------------------------------------------------------

float __fastcall TMotor::GetReadlp(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	float ret = 0.0;
	long pos = Mcx314Driver->readlp(tmpM);
	ret = tmpM->PulseToCoordinate(pos);

	return ret;
}
//---------------------------------------------------------------------------

String __fastcall TMotor::GetReadlpFormat(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	long pos = Mcx314Driver->readlp(tmpM);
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

String __fastcall TMotor::GetReadepFormat(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	long pos = Mcx314Driver->readep(tmpM);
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

float __fastcall TMotor::GetReadep(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	float ret = 0.0;
	long pos = Mcx314Driver->readep(tmpM);
	ret = tmpM->EncoderToCoordinate(pos);
	return ret;
}
//---------------------------------------------------------------------------

bool __fastcall TMotor::GetIsMoving(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	bool t = false;
	t = Mcx314Driver->IsMoving(tmpM);
	return t;
}
//---------------------------------------------------------------------------

void TMotor::Move(String Name, float position)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	long pulse;

	Mcx314Driver->Init(tmpM);
	pulse = tmpM->CoordinateToPulse(position);
	Mcx314Driver->move_pulse(tmpM, pulse);
}
//---------------------------------------------------------------------------

void TMotor::MoveI(String Name, float position)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	long pulse;

	pulse = tmpM->CoordinateToPulse(position);
	Mcx314Driver->movei_pulse(tmpM, pulse);
}
//---------------------------------------------------------------------------

_Home __fastcall TMotor::GetHome(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->Home;
}
//---------------------------------------------------------------------------

void TMotor::InitAll()
{
	TList *tmpList = LstMotor->LockList() ;

    try
    {
        for(int i = 0; i < tmpList->Count; i++)
        {
            TMotorMcx314Parameter *tmpM = (TMotorMcx314Parameter *) tmpList->Items[i];
			Mcx314Driver->Init(tmpM);
		}
	}
    __finally
    {
        LstMotor->UnlockList();
	}
}
//---------------------------------------------------------------------------

_LimitMode __fastcall TMotor::GetLimit(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->LimitMode;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutLimit(String Name, _LimitMode Mode)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->LimitMode = Mode;
	Mcx314Driver->setWR2(tmpM);   // 변경내용 설정
}
//---------------------------------------------------------------------------

_DecMode __fastcall TMotor::GetDecMode(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->DecMode;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutDecMode(String Name, _DecMode Mode)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->DecMode = Mode;
	Mcx314Driver->setWR3(tmpM);   // 변경내용 설정
}
//---------------------------------------------------------------------------

bool __fastcall TMotor::GetSCurve(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	if (tmpM->DrvMode == drvFullS)  return true ;
	else  return false;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutSCurve(String Name, bool OnOff)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	OnOff ? tmpM->DrvMode = drvFullS : tmpM->DrvMode = drvLine;
	Mcx314Driver->setWR3(tmpM);  // SCurve 설정
	Mcx314Driver->SetParameter(tmpM);
}
//---------------------------------------------------------------------------

float __fastcall TMotor::GetPCom(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->ComP;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutPCom(String Name, float ComPos)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->ComP = ComPos;
	Mcx314Driver->compp(tmpM, tmpM->CoordinateToPulse(ComPos));
}
//---------------------------------------------------------------------------

float __fastcall TMotor::GetNCom(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->ComN;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutNCom(String Name, float ComPos)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->ComN = ComPos;
	Mcx314Driver->compm(tmpM, tmpM->CoordinateToPulse(ComPos));
}
//---------------------------------------------------------------------------

float __fastcall TMotor::GetDecPos(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->DecPos;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutDecPos(String Name, float Position)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->DecPos = Position;
	Mcx314Driver->decp(tmpM, tmpM->CoordinateToPulse(Position));
}
//---------------------------------------------------------------------------

float __fastcall TMotor::GetDecTime(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->DecTime;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutDecTime(String Name, float decTime)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

    tmpM->DecTime = decTime;
	Mcx314Driver->SetParameter(tmpM);
}
//---------------------------------------------------------------------------

float __fastcall TMotor::GetAccTime(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->AccTime;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutAccTime(String Name, float accTime)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->AccTime = accTime;
	Mcx314Driver->SetParameter(tmpM);
}
//---------------------------------------------------------------------------

float __fastcall TMotor::GetSpeed(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->V;
}
//---------------------------------------------------------------------------

void __fastcall TMotor::PutSpeed(String Name, float Speed)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->V = Speed;
	Mcx314Driver->SetParameter(tmpM);
}
//---------------------------------------------------------------------------

void  TMotor::lp(String Name, float pos)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	Mcx314Driver->lp(tmpM, tmpM->CoordinateToPulse(pos));
}
//---------------------------------------------------------------------------

void  TMotor::ep(String Name, float pos)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	Mcx314Driver->ep(tmpM, tmpM->CoordinateToPulse(pos));
}
//---------------------------------------------------------------------------

int __fastcall TMotor::GetStopStatus(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	//_StopStatus ret = stoSucc;   // return8값 초기화
	int ret = stoSucc;   // return8값 초기화
	mcxRR1 tmp;
	tmp.Data = Mcx314Driver->rreg1(tmpM);

	if(tmp.Read.bLMTP  == ON) ret = ret | stoHWPLimit; // Positive HW Limit
	if(tmp.Read.bLMTN  == ON) ret = ret | stoHWNLimit; // Negative HW Limit
	if(tmp.Read.bALARM == ON) ret = ret | stoAlarm;    // Servo Alarm
	if(tmp.Read.bEMG   == ON) ret = ret | stoEmg;      // Emergency

	mcxRR2 tmp2;
	tmp2.Data = Mcx314Driver->rreg2(tmpM);

	if(tmp2.Read.bSLMTP == ON) ret = ret | stoSWPLimit; // Positive SW Limit
	if(tmp2.Read.bSLMTN == ON) ret = ret | stoSWNLimit; // Negative SW Limit

	return ret;
}

//---------------------------------------------------------------------------

void  TMotor::Stop(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);
	if( tmpM->Home == homIng )
	{
		tmpM->Home = homNone;
    }
	Mcx314Driver->stop(tmpM);
}
//---------------------------------------------------------------------------

void  TMotor::IStop(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	Mcx314Driver->istop(tmpM);
}
//---------------------------------------------------------------------------

void  TMotor::CMoveP(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	Mcx314Driver->command(tmpM, CDRIVE_P);
}
//---------------------------------------------------------------------------

void  TMotor::CMoveN(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	Mcx314Driver->command(tmpM, CDRIVE_N);
}
//---------------------------------------------------------------------------

void TMotor::HomeSearchEncoder(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	const int ERROR_SECTION = 99;
	mcxWR1 WR_1;
	mcxWR2 WR_2;
	mcxWR2 WR_3;

	switch(tmpM->HomeSEQ)
	{
		case 0 :
			if (tmpM->Home == homNone)
			{
				tmpM->Backup();
				//                mList[Index]->tmpV   = mList[Index]->V;
				//                mList[Index]->tmpAcc = mList[Index]->AccTime;
				//                mList[Index]->tmpSV  = mList[Index]->SV;

				tmpM->V = tmpM->JogV;
				Mcx314Driver->Init(tmpM);

				WR_1.Write.bIn1E = OFF;
				WR_1.Write.bIn1L = OFF;
				Mcx314Driver->wreg1(tmpM, WR_1.Data);
				tmpM->HomeSEQ++;
				tmpM->Home = homIng;
				// Home Search 를 위한 SW Limit 해제
				WR_2.Data = 0;
				WR_2.Write.bSwLimitP = OFF; // S/W Limit 해제
				WR_2.Write.bSwLimitN = OFF; // S/W Limit 해제

				Mcx314Driver->wreg2(tmpM, WR_2.Data);

			}
			break;

		case 1 :
			// Limit On까지 이동
			WR_1.Data = 0;
			WR_1.Write.bIn2E = ON;
			WR_1.Write.bIn2L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			for(int i = 0 ; i < 10000; i++);
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;

		case 2 :
			// Encoder Z(Home) 위치로 이동
			// Z상이 감지 되면 정지
			if( IsMoving[Name] ) break;

			tmpM->SV      = tmpM->HomeSV;
			tmpM->V       = tmpM->HomeV;
			tmpM->AccTime = tmpM->HomeAcc;
			Mcx314Driver->Init(tmpM);
			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);

			CMoveP(Name);
			tmpM->HomeSEQ++;
			break;

		case 3 :
			if( IsMoving[Name] ) break;
			WR_1.Data = 0;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ = 5;
			break;

		case 5 :    // Prepare
			// 속도 설정
			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ++;
			break;

		case 6 :    // Negative  이동
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;

		case 7 :
			// Positive 이동
			// 센서가 감지되지 않을동안 이동
			if( IsMoving[Name] ) break;
			//if (StopStatus[Index] != stoSucc) { Axis[Index]->HomeSEQ  = ERROR_SECTION;break; }
			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = ON;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			stemp = Readlp[Name];
			CMoveP(Name);
			tmpM->HomeSEQ++;
			break;

		case 8 :
			// 센서가 감지될 때까지 Negative 이동
			if( IsMoving[Name] ) break;
			etemp = Readlp[Name];
			if (StopStatus[Name] != stoSucc)
			{
				tmpM->HomeSEQ = ERROR_SECTION;
				break;
			}
			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;

		case 9 :
			if (IsMoving[Name]) break;
			//if (StopStatus[Index] != stoSucc) { Axis[Index]->HomeSEQ  = ERROR_SECTION; break; }
			tmpM->Home = homEnd;

			tmpM->Restore();
			//Axis[Index]->SV      = Axis[Index]->tmpSV;
			//Axis[Index]->AccTime = Axis[Index]->tmpAcc; // 속도
			//Axis[Index]->V       = Axis[Index]->tmpV;

			Mcx314Driver->Init(tmpM);
			lp(Name, 0);
			ep(Name, 0);
			return;

		case ERROR_SECTION :
			tmpM->Home = homError;
//			MessageDlg("Home Search Error ", mtWarning, TMsgDlgButtons() << mbOK, 0);
			tmpM->HomeSEQ = 0;
			//Axis[Index]->SV      = Axis[Index]->tmpSV;
			//Axis[Index]->AccTime = Axis[Index]->tmpAcc; // 속도
			//Axis[Index]->V       = Axis[Index]->tmpV;
			tmpM->Restore();

			Mcx314Driver->Init(tmpM);
			return;
	}
}
//---------------------------------------------------------------------------

void  TMotor::HomeSearchSensor(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	const int ERROR_SECTION = 99;

	mcxWR1 WR_1;
	mcxWR2 WR_2;
	mcxWR2 WR_3;

	switch(tmpM->HomeSEQ)
	{
		case 0 :
			if (tmpM->Home == homNone)
			{
				tmpM->Backup();
				tmpM->tmpV   = tmpM->V;
				tmpM->tmpAcc = tmpM->AccTime;
				tmpM->tmpSV  = tmpM->SV;
				tmpM->SV      = tmpM->HomeSV;
				tmpM->AccTime = tmpM->HomeAcc;                 // 속도
				tmpM->V       = tmpM->HomeV;
				Mcx314Driver->Init(tmpM);
				tmpM->HomeSEQ++;
				tmpM->Home = homIng;
				// Home Search 를 위한 SW Limit 해제
				WR_2.Data = 0;
				WR_2.Write.bSwLimitP = OFF; // S/W Limit 해제
				WR_2.Write.bSwLimitN = OFF; // S/W Limit 해제
				WR_2.Write.bHwLimitMode = OFF;
				Mcx314Driver->wreg2(tmpM, WR_2.Data);
			}
			break;
		case 1 :
			// Limit On까지 이동
			WR_1.Data = 0;
			WR_1.Write.bIn2E = ON;
			WR_1.Write.bIn2L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			for(int i = 0 ; i < 10000; i++);
			CMoveN(Name);
			tmpM->HomeSEQ = 3;
			break;
		case 2:
			//            // Encoder Z(Home) 위치로 이동
			//            // Z상이 감지 되면 정지
			//            if (IsMoving[Index]) break;
			//            WR_1.Data = 0;
			//            WR_1.Write.bIn1E = ON;
			//            WR_1.Write.bIn1L = OFF;
			//            Mcx314Driver->wreg1(mList[Index]->Addr,mList[Index]->Axis,WR_1.Data);
			//            CMoveP(Index);
			//            HomeSEQ++;
			break;
		case 3 :
			if( IsMoving[Name] ) break;
			WR_1.Data = 0;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ = 5;
			break;
		case 5 :    // Prepare
			// 속도 설정
			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ++;
			//tmpM->HomeSEQ = 7;
			break;
		case 6 :    // Negative  이동
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;
		case 7 :
			// Positive 이동
			// 센서가 감지되지 않을동안 이동
			if( IsMoving[Name] ) break;
			tmpM->SV      = tmpM->HomeSV  / 10;
			tmpM->AccTime = tmpM->HomeAcc / 10; // 속도
			tmpM->V       = tmpM->HomeV   / 10;

			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = ON;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			stemp = Readlp[Name];
			tmpM->HomeSEQ++;
//			Sleep(1000);
			break;

		case 8 :
			CMoveP(Name);
			tmpM->HomeSEQ++;
			break;

		case 9 :
			// 센서가 감지될 때까지 Negative 이동
			if( IsMoving[Name] ) break;
			etemp = Readlp[Name];
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ++;
			break;

		case 10 :
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;
		case 11 :
			if (IsMoving[Name]) break;
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			tmpM->Home = homEnd;

			tmpM->Restore();
			tmpM->SV      = tmpM->tmpSV;
			tmpM->AccTime = tmpM->tmpAcc;                 // 속도
			tmpM->V       = tmpM->tmpV;
			Mcx314Driver->Init(tmpM);
			lp(Name, 0);
			ep(Name, 0);
			break;
		case ERROR_SECTION :
			tmpM->Home = homError;
			//            MessageDlg("Home Search Error ", mtWarning, TMsgDlgButtons() << mbOK, 0);
			tmpM->Restore();
			Mcx314Driver->Init(tmpM);
			break;
	}
}
//---------------------------------------------------------------------------

void  TMotor::HomeSearchSensor3(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	const int ERROR_SECTION = 99;
	mcxWR1 WR_1;
	mcxWR2 WR_2;
	mcxWR2 WR_3;

	switch(tmpM->HomeSEQ)
	{
		case 0 :
			if (tmpM->Home == homNone)
			{
				tmpM->Backup();

				//mList[Index]->tmpV   = mList[Index]->V;
				//mList[Index]->tmpAcc = mList[Index]->AccTime;
				//mList[Index]->tmpSV  = mList[Index]->SV;

				tmpM->HomeSEQ = 5;
				tmpM->Home = homIng;
				// Home Search 를 위한 SW Limit 해제
				WR_2.Data = 0;
				WR_2.Write.bSwLimitP = OFF; // S/W Limit 해제
				WR_2.Write.bSwLimitN = OFF; // S/W Limit 해제
				WR_2.Write.bHwLimitMode = OFF;
				Mcx314Driver->wreg2(tmpM, WR_2.Data);
			}
			break;

		case 1 :
			// Limit On까지 이동
			WR_1.Data = 0;
			WR_1.Write.bIn2E = ON;
			WR_1.Write.bIn2L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			for(int i = 0 ; i < 10000; i++);
			CMoveN(Name);
			tmpM->HomeSEQ = 3;
			break;

		case 2 :
			//            // Encoder Z(Home) 위치로 이동
			//            // Z상이 감지 되면 정지
			//            if (IsMoving[Index]) break;
			//            WR_1.Data = 0;
			//            WR_1.Write.bIn1E = ON;
			//            WR_1.Write.bIn1L = OFF;
			//            Mcx314Driver->wreg1(mList[Index]->Addr,mList[Index]->Axis,WR_1.Data);
			//            CMoveP(Index);
			//            HomeSEQ++;
			break;

		case 3 :
			if( IsMoving[Name] ) break;
			WR_1.Data = 0;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ = 5;
			break;

		case 5 :    // Prepare
			// 속도 설정

			tmpM->SV      = tmpM->HomeSV;
			tmpM->AccTime = tmpM->HomeAcc;                 // 속도
			tmpM->V       = tmpM->HomeV;
			Mcx314Driver->Init(tmpM);

			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ++;
			//tmpM->HomeSEQ = 7;
			break;

		case 6 :    // Negative  이동
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;

		case 7 :
			// Positive 이동
			// 센서가 감지되지 않을동안 이동
			if( IsMoving[Name] ) break;
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = ON;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			stemp = Readlp[Name];
			tmpM->HomeSEQ++;
			break;

		case 8 :
			CMoveP(Name);
			tmpM->HomeSEQ++;
			break;

		case 9 :
			// 센서가 감지될 때까지 Negative 이동
			if( IsMoving[Name] ) break;
			etemp = Readlp[Name];
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			WR_1.Data = 0;
			WR_1.Write.bIn1E = ON;
			WR_1.Write.bIn1L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ++;
			break;

		case 10 :
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;

		case 11 :
			if( IsMoving[Name] ) break;
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			tmpM->Home = homEnd;

			tmpM->Restore();
			//mList[Index]->SV      = mList[Index]->tmpSV;
			//mList[Index]->AccTime = mList[Index]->tmpAcc; // 속도
			//mList[Index]->V       = mList[Index]->tmpV;
			Mcx314Driver->Init(tmpM);
			lp(Name, 0);
			ep(Name, 0);
			break;
		case ERROR_SECTION :
			tmpM->Home = homError;
			//MessageDlg("Home Search Error ", mtWarning, TMsgDlgButtons() << mbOK, 0);
			tmpM->Restore();
			Mcx314Driver->Init(tmpM);
			break;
	}
}
//---------------------------------------------------------------------------

void  TMotor::HomeSearchSensor2(String Name)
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

			Mcx314Driver->Init(tmpM);

			tmpM->HomeSEQ++;
			tmpM->Home = homIng;
			// Home Search 를 위한 SW Limit 해제
			WR_2.Data = 0;
			WR_2.Write.bSwLimitP = OFF; // S/W Limit 해제
			WR_2.Write.bSwLimitN = OFF; // S/W Limit 해제

            // jhcho 6/29/2018
			WR_2.Write.bHwLimitLevelP = tmpM->HLimitType;      // 입력레벨 ON : Hi Active , OFF : Low Active
			WR_2.Write.bHwLimitLevelN = tmpM->HLimitType;      // 입력레벨 ON : Hi Active , OFF : Low Active

			Mcx314Driver->wreg2(tmpM, WR_2.Data);
//              }
			break;

		case 1 : // Negative Limt까지 빠른 속도로 이동
			// Limit On까지 이동
			WR_1.Data = 0;
			WR_1.Write.bIn2E = ON;

			if (tmpM->HLimitType == 0)
			{
				WR_1.Write.bIn2L = OFF;
			}
			else
			{
				WR_1.Write.bIn2L = ON;
            }
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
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
			//Mcx314Driver->wreg1(mList[Index]->Addr,mList[Index]->Axis,WR_1.Data);
			//CMoveP(Index);
			//HomeSEQ++;
			break;

		case 3 :
			if (IsMoving[Name]) break;
			WR_1.Data = 0;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ = 5;
			break;

		case 5 :    // Prepare
			// 속도 설정
			tmpM->SV      = tmpM->HomeSV;
			tmpM->AccTime = tmpM->HomeAcc; // 속도
			tmpM->V       = tmpM->HomeV;
			Mcx314Driver->Init(tmpM);

			WR_1.Data = 0;
//			WR_1.Write.bIn2E = ON;
//			WR_1.Write.bIn2L = OFF;

			WR_1.Write.bIn2E = ON;

			if (tmpM->HLimitType == 0)
			{
				WR_1.Write.bIn2L = OFF;
			}
			else
			{
				WR_1.Write.bIn2L = ON;
			}

			Mcx314Driver->wreg1(tmpM, WR_1.Data);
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
//			WR_1.Write.bIn2E = ON;
//			WR_1.Write.bIn2L = ON;

			WR_1.Write.bIn2E = ON;

			if (tmpM->HLimitType == 0)
			{
				WR_1.Write.bIn2L = ON;
			}
			else
			{
				WR_1.Write.bIn2L = OFF;
			}

			Mcx314Driver->wreg1(tmpM, WR_1.Data);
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
//			WR_1.Write.bIn2E = ON;
//			WR_1.Write.bIn2L = OFF;

			WR_1.Write.bIn2E = ON;
			if (tmpM->HLimitType == 0)
			{
				WR_1.Write.bIn2L = OFF;
			}
			else
			{
				WR_1.Write.bIn2L = ON;
			}

			Mcx314Driver->wreg1(tmpM, WR_1.Data);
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
			Mcx314Driver->Init(tmpM);

			lp(Name, 0);
			ep(Name, 0);
			break;

		case ERROR_SECTION :
			tmpM->Home = homError;
			//MessageDlg("Home Search Error ", mtWarning, TMsgDlgButtons() << mbOK, 0);
			tmpM->Restore();
			Mcx314Driver->Init(tmpM);
			break;
	}
}
//---------------------------------------------------------------------------

void  TMotor::HomeSearchSensor4(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	const int ERROR_SECTION = 99;

    mcxWR1 WR_1;
	mcxWR2 WR_2;
    mcxWR2 WR_3;

	switch(tmpM->HomeSEQ)
	{
		case 0 :
			if (tmpM->Home == homNone)
			{
				tmpM->Backup();

				//mList[Index]->tmpV   = mList[Index]->V;
				//mList[Index]->tmpAcc = mList[Index]->AccTime;
				//mList[Index]->tmpSV  = mList[Index]->SV;

				tmpM->V = tmpM->JogV;
				Mcx314Driver->Init(tmpM);

				tmpM->HomeSEQ++;
				tmpM->Home = homIng;
				// Home Search 를 위한 SW Limit 해제
				WR_2.Data = 0;
				WR_2.Write.bSwLimitP = OFF; // S/W Limit 해제
				WR_2.Write.bSwLimitN = OFF; // S/W Limit 해제
				Mcx314Driver->wreg2(tmpM, WR_2.Data);
			}
			break;

		case 1 : // Negative Limt까지 빠른 속도로 이동
			// Limit On까지 이동
			WR_1.Data = 0;
			WR_1.Write.bIn2E = ON;
			WR_1.Write.bIn2L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			for(int i = 0 ; i < 10000; i++);
			CMoveP(Name);
			tmpM->HomeSEQ = 3;
			break;

		case 2:
			// Encoder Z(Home) 위치로 이동
			// Z상이 감지 되면 정지
			//if (IsMoving[Index]) break;
			//WR_1.Data = 0;
			//WR_1.Write.bIn1E = ON;
			//WR_1.Write.bIn1L = OFF;
			//Mcx314Driver->wreg1(mList[Index]->Addr,mList[Index]->Axis,WR_1.Data);
			//CMoveP(Index);
			//HomeSEQ++;
			break;

		case 3 :
			if (IsMoving[Name]) break;
			WR_1.Data = 0;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ = 5;
			break;

		case 5 :    // Prepare
			// 속도 설정
			tmpM->SV      = tmpM->HomeSV;
			tmpM->AccTime = tmpM->HomeAcc;                 // 속도
			tmpM->V       = tmpM->HomeV;
			Mcx314Driver->Init(tmpM);

			WR_1.Data = 0;
			WR_1.Write.bIn2E = ON;
			WR_1.Write.bIn2L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ++;
			break;

		case 6 :    // Home Velocity로 Negative 이동
			CMoveP(Name);
			tmpM->HomeSEQ++;
			break;

		case 7 :
			if (IsMoving[Name]) break;
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			WR_1.Data = 0;
			WR_1.Write.bIn2E = ON;
			WR_1.Write.bIn2L = ON;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			stemp = Readlp[Name];
			tmpM->HomeSEQ++;
			break;

		case 8 :
			// Positive 이동
			// 센서가 감지되지 않을동안 이동
			CMoveN(Name);
			tmpM->HomeSEQ++;
			break;

		case 9 :
			if(IsMoving[Name]) break;
			etemp = Readlp[Name];
			//if (StopStatus[Index] != stoSucc) { HomeSEQ  = ERROR_SECTION;break; }
			WR_1.Data = 0;
			WR_1.Write.bIn2E = ON;
			WR_1.Write.bIn2L = OFF;
			Mcx314Driver->wreg1(tmpM, WR_1.Data);
			tmpM->HomeSEQ++;
			break;

		case 10 :
			// 센서가 감지될 때까지 Negative 이동
			CMoveP(Name);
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
			Mcx314Driver->Init(tmpM);
			lp(Name, 0);
			ep(Name, 0);
			break;

		case ERROR_SECTION :
			tmpM->Home = homError;
			//MessageDlg("Home Search Error ", mtWarning, TMsgDlgButtons() << mbOK, 0);
			tmpM->Restore();
			Mcx314Driver->Init(tmpM);
			break;
	}
}
//---------------------------------------------------------------------------

void TMotor::BoganAxis(int Axis1, int Axis2, bool Mode)
{
//  if ( CheckIndex(Axis1) == false
//    || CheckIndex(Axis2) == false ) return;
//
//  TMotorMcx314Parameter *tmpM1 = (TMotorMcx314Parameter *) mList->Items[Axis1];
//  TMotorMcx314Parameter *tmpM2 = (TMotorMcx314Parameter *) mList->Items[Axis2];
//
//  if (tmp1->Addr != tmp2->Addr)
//  {
//      MessageDlg("Interpolation axis error.", mtError, TMsgDlgButtons() << mbOK, 0);
//      return;
//  }
//
//  Mcx314Driver->BoganAxis(tmp1->Addr, tmp1->BoganAxis(), tmp2->BoganAxis(), Mode);

}
//---------------------------------------------------------------------------

void TMotor::BoganAxis(int Axis1, int Axis2, int Axis3, bool Mode)
{
//  if( CheckIndex(Axis1) == false ||
//      CheckIndex(Axis2) == false ||
//      CheckIndex(Axis3) == false ) return;
//
//  TMotorMcx314Parameter *tmpM1 = (TMotorMcx314Parameter *) mList->Items[Axis1];
//  TMotorMcx314Parameter *tmpM2 = (TMotorMcx314Parameter *) mList->Items[Axis2];
//  TMotorMcx314Parameter *tmpM3 = (TMotorMcx314Parameter *) mList->Items[Axis3];
//
//  long tmpAddr;
//
//  tmpAddr = tmp1->Addr;
//
//  if (tmpAddr != tmp2->Addr) goto Error;
//  if (tmpAddr != tmp3->Addr) goto Error;
//
//  Mcx314Driver->BoganAxis(tmp1->Addr, tmp1->BoganAxis(),
//                                  tmp2->BoganAxis(),
//                                  tmp3->BoganAxis(), Mode);
//  return;
//
//Error :
//      MessageDlg("Interpolation axis error.", mtError, TMsgDlgButtons() << mbOK, 0);
//      return;

}
//---------------------------------------------------------------------------

void TMotor::BoganMove(int Axis1, int Axis2, float Pos1, float Pos2)
{
//  if ( CheckIndex(Axis1) == false ||
//       CheckIndex(Axis2) == false) return;
//
//  TMotorMcx314Parameter *tmpM1 = (TMotorMcx314Parameter *) mList->Items[Axis1];
//  TMotorMcx314Parameter *tmpM2 = (TMotorMcx314Parameter *) mList->Items[Axis2];
//
//  if (tmp1->Addr != tmp2->Addr)
//  {
//      MessageDlg("Interpolation axis error.", mtError, TMsgDlgButtons() << mbOK, 0);
//      return;
//  }
//
//  moveb( tmp1->Addr, tmp1->Axis, tmp2->Axis ,
//         tmp1->CoordinateToPulse(Pos1), tmp1->CoordinateToPulse(Pos2) );

}
//---------------------------------------------------------------------------

void TMotor::BoganMove(int Axis1, int Axis2, int Axis3, float Pos1, float Pos2, float Pos3)
{
//  if ( CheckIndex(Axis1) == false ||
//       CheckIndex(Axis2) == false ||
//       CheckIndex(Axis3) == false ) return;
//
//  TMotorMcx314Parameter *tmpM1 = (TMotorMcx314Parameter *) mList->Items[Axis1];
//  TMotorMcx314Parameter *tmpM2 = (TMotorMcx314Parameter *) mList->Items[Axis2];
//  TMotorMcx314Parameter *tmpM3 = (TMotorMcx314Parameter *) mList->Items[Axis3];
//
//  long tmpAddr;
//
//  tmpAddr = tmp1->Addr;
//
//  if (tmpAddr != tmp2->Addr) goto Error;
//  if (tmpAddr != tmp3->Addr) goto Error;
//
//  moveb( tmp1->Addr, tmp1->Axis, tmp2->Axis, tmp3->Axis,
//         tmp1->CoordinateToPulse(Pos1),
//         tmp1->CoordinateToPulse(Pos2),
//         tmp1->CoordinateToPulse(Pos3) );
//
//Error:
//      MessageDlg("Interpolation axis error.", mtError, TMsgDlgButtons() << mbOK, 0);
//      return;

}
//---------------------------------------------------------------------------

void TMotor::Circle(int Axis1, int Axis2, float CX, float CY, float EndX, float EndY, int TW)
{
//  if ( CheckIndex(Axis1) == false ||
//       CheckIndex(Axis2) == false) return;
//
//  TMotorMcx314Parameter *tmpM1 = (TMotorMcx314Parameter *) mList->Items[Axis1];
//  TMotorMcx314Parameter *tmpM2 = (TMotorMcx314Parameter *) mList->Items[Axis2];
//
//  if (tmp1->Addr != tmp2->Addr)
//  {
//      MessageDlg("Interpolation axis error.", mtError, TMsgDlgButtons() << mbOK, 0);
//      return;
//  }
//
//  circle( tmp1->Addr, tmp1->Axis, tmp2->Axis,
//          tmp1->CoordinateToPulse(CX), tmp2->CoordinateToPulse(CY),
//          tmp1->CoordinateToPulse(EndX), tmp2->CoordinateToPulse(EndY), TW );

}
//---------------------------------------------------------------------------

int __fastcall TMotor::GetBoganStatus(int Index)
{
//  mcxRR0 tmp;
//  TMotorMcx314Parameter *tmpMM = (TMotorMcx314Parameter *) mList->Items[Index];
//
//  tmp.Data = Mcx314Driver->rreg0(tmpM->Addr, tmpM->Axis);
//
//  int ret = bogNone;
//
//  if(tmp.Read.bIDrv  == ON) ret = ret | bogDrive; // Positive HW Limit
//  if(tmp.Read.bCNext == ON) ret = ret | bogNext;  // Negative HW Limit
//
//  return ret;
	return 0;
}
//---------------------------------------------------------------------------

byte TMotor::In0(int Index)
{

//  TMotorMcx314Parameter *tmpMM = (TMotorMcx314Parameter *) mList->Items[Index];
//
//  byte tmp = IOIn(tmpM->Addr,tmpM->Axis);
//  return tmp & 0x02;
   return 0x00;
}
//---------------------------------------------------------------------------

int TMotor::Count()
{
	TList *tmpList = LstMotor->LockList() ;

	try
    {

		return (tmpList->Count );
    }
    __finally
    {
		LstMotor->UnlockList();
	}
   	return 0;
}
//---------------------------------------------------------------------------

void TMotor::Backup()
{
	TList *tmpList = LstMotor->LockList() ;

    try
    {

        for(int i = 0; i < tmpList->Count; i++)
        {
            TMotorMcx314Parameter *tmpM = (TMotorMcx314Parameter *) tmpList->Items[i];
            tmpM->Backup();
        }
    }
    __finally
    {
		LstMotor->UnlockList();
	}

}
//---------------------------------------------------------------------------

void TMotor::Restore()
{
	TList *tmpList = LstMotor->LockList() ;

    try
	{
        for(int i = 0; i < tmpList->Count; i++)
        {

            TMotorMcx314Parameter *tmpM = (TMotorMcx314Parameter *) tmpList->Items[i];
            tmpM->Restore();
        }
    }
    __finally
    {
		LstMotor->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TMotor::Reset(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	Mcx314Driver->Reset(tmpM);
}
//---------------------------------------------------------------------------

void TMotor::AllStop()
{
	TList *tmpList = LstMotor->LockList() ;

    try
	{
        for(int i = 0; i < tmpList->Count; i++)
        {
            TMotorMcx314Parameter *tmpM = (TMotorMcx314Parameter *) tmpList->Items[i];
            Stop(tmpM->Name);
        }
    }
    __finally
	{
		LstMotor->UnlockList();
	}
}
//---------------------------------------------------------------------------

void TMotor::StartHome(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->Home = homIng;
	tmpM->HomeSEQ = 0;
}
//---------------------------------------------------------------------------

void  TMotor::EdgeSet(int Index, bool Value)
{
//var
    mcxWR1 WR_1;
    WR_1.Data = 0;

	switch( Index )
	{
		case EDGE_REAL :

			if(Value)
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

		case EDGE_TEG :

			if(Value)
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
//---------------------------------------------------------------------------

bool  TMotor::GetMotorIO(String Name, _MotorIO InputNo)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	bool  ret6 = true;//edge
	mcxRR4 tmp4;

	tmp4.Data = Mcx314Driver->rreg4(tmpM);

	switch( InputNo )
	{
		case mioNo1 :   // Homing 전용으로 사용한다.
			if( tmp4.Read.bYIN0 == OFF )
				ret6 = true;
			else
				ret6 = false;
			break;

		case mioNo2 :
			if( tmp4.Read.bYIN1 == OFF )
				ret6 = true;
			else
				ret6 = false;
			break;
		case mioNo3 :
			if( tmp4.Read.bYIN2 == OFF )
				ret6 = true;
			else
				ret6 = false;
			break;
		case mioNo4 :
			if( tmp4.Read.bYIN3 == OFF )
				ret6 = true;
			else
				ret6 = false;
			break;

	}
	return ret6;
}
//---------------------------------------------------------------------------

bool  TMotor::EdgeGet(int Index)
{
//var
    bool  ret6 = true;//edge
//end
	mcxRR4 tmp4;

	switch( Index )
	{
		case EDGE_REAL :

			if( tmp4.Read.bYIN2 == OFF )
			{
				ret6 = true;
			}
			else
			{
				ret6 = false;
			}
			break;

		case EDGE_TEG :

			if( tmp4.Read.bYIN3 == OFF )
			{
				ret6 = true;
			}
			else
			{
				ret6 = false;
			}

			break;
	}
	return ret6;
}

//---------------------------------------------------------------------------

float TMotor::GetMaxV(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

   return tmpM->MaxV;
}
//---------------------------------------------------------------------------

bool __fastcall TMotor::GetPositiveLimitOn(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	//_StopStatus ret = stoSucc;   // return8값 초기화
	mcxRR1 tmp;
	tmp.Data = Mcx314Driver->rreg1(tmpM);

	if(tmp.Read.bLMTP  == ON) return true;
	else return false;
}
//---------------------------------------------------------------------------

bool __fastcall TMotor::GetNegativeLimitOn(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	//_StopStatus ret = stoSucc;   // return8값 초기화
	mcxRR1 tmp;
	tmp.Data = Mcx314Driver->rreg1(tmpM);

	if(tmp.Read.bLMTN  == ON) return true;
	else return false;
}
//---------------------------------------------------------------------------

void TMotor::HomeSequence()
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

float __fastcall TMotor::GetStartSpeed(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	return tmpM->SV;
}
//---------------------------------------------------------------------------

void  __fastcall TMotor::PutStartSpeed(String Name, float Speed)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

	tmpM->SV = Speed;
	Mcx314Driver->SetParameter(tmpM);
}
//---------------------------------------------------------------------------

void  TMotor::EdgeSet(String Name, int IONo, bool enable)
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
			WR_1.Write.bIn4L = OFF;
			WR_1.Write.bIn4E = ON;
		}
		else
		{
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

	Mcx314Driver->wreg1( tmpM, WR_1.Data );
}
//---------------------------------------------------------------------------

bool  TMotor::EdgeGet(String Name, int IONo)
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
			tmp4.Data = Mcx314Driver->rreg4(tmpM);
			break;
		case 4 :
		case 8 :
			tmp4.Data = Mcx314Driver->rreg5(tmpM);
			break;
	}

	if( tmpM->BoardType == brdPCI )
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
	else
	{
	    switch( IONo )
		{
	    	case 3 :

	    		if( tmp4.Read.bYIN2 == OFF )
	    		{
	    			ret6 = true;
	    		}
	    		else
	    		{
	    			ret6 = false;
	    		}
	    		break;

	    	case 4 :

	    		if( tmp4.Read.bYIN3 == OFF )
	    		{
	    			ret6 = true;
	    		}
	    		else
	    		{
	    			ret6 = false;
	    		}
	    		break;
		}
	}

	return ret6;
}
//---------------------------------------------------------------------------

// Kevin 2015.10.02 Add : Index Motor Hardware limit
bool  TMotor::GetMotorEMG(String Name)
{
	TMotorMcx314Parameter *tmpM = FindMotor(Name);

//var
	bool  ret6 = true;//edge
//end

	mcxRR2 tmp2;

	tmp2.Data = Mcx314Driver->rreg2( tmpM);

	if( tmp2.Read.bEMG == ON )
	{
		ret6 = true;
	}
	else
	{
		ret6 = false;
	}

	return ret6;
}
//---------------------------------------------------------------------------

bool TMotor::IsMovingAll()
{
	TList *tmpList = LstMotor->LockList() ;

	TMotorMcx314Parameter *tmpM ;

    try
    {
		for (int i = 0; i < tmpList->Count ; i++)
        {
			tmpM = (TMotorMcx314Parameter *)tmpList->Items[i];
			if (IsMoving[tmpM->Name] == true ) return true;
        }
	}
    __finally
    {
		LstMotor->UnlockList();
    }

	return false;
}
//---------------------------------------------------------------------------

void TMotor::GetMotorList(TStringList* motorlist)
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
