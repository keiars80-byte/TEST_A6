//---------------------------------------------------------------------------

#pragma hdrstop

#include "MC8000P_DLL.h"
#include "uMotorMC8082.h"
#include <memory>
#include <Math.hpp>

//---------------------------------------------------------------------------
#pragma package(smart_init)

TMotorMC8020  *MotorMC8020;

__fastcall TMotorMC8020::TMotorMC8020()
{
	LstMotor = new TThreadList();
	LoadData();
}
//---------------------------------------------------------------------------

__fastcall TMotorMC8020::~TMotorMC8020()
{
	Clear();

	delete LstMotor;
	LstMotor = NULL;
}
//---------------------------------------------------------------------------

void TMotorMC8020::LoadData()
{
	Clear();

	String Path = ExtractFilePath(ParamStr(0));
    Path = Path + "MotorMC8020.lst";

	std::unique_ptr <TStringList > stList(new TStringList);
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

			if( SubList->Count > 16 )
			{
				if( SubList->Strings[16] == "X" ) 		tmpM->EdgeType = edgeX;
				else if( SubList->Strings[16] == "Y" ) 	tmpM->EdgeType = edgeY;
				else                                    tmpM->EdgeType = edgeNone;
			}

			tmpList->Add(tmpM);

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

	Nmc_CloseAll();

}
//---------------------------------------------------------------------------

bool TMotorMC8020::Init(TMotorMcx314Parameter *Mcx314Para)
{
	bool bRet = false;

	if ( OpenCardList.Length < Mcx314Para->Addr )
	{
		OpenCardList.set_length(Mcx314Para->Addr);
	}

	if (OpenCardList[Mcx314Para->Addr] == false )
	{
		Nmc_Open(Mcx314Para->Addr,false);
		OpenCardList[Mcx314Para->Addr] = true;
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
//	setWR1(Mcx314Para);
//	setWR2(Mcx314Para);
//	setWR3(Mcx314Para);
//	SetParameter(Mcx314Para);
//
//	Mcx314Para->Enabled = true;
//	return Mcx314Para->Enabled;

    return bRet;
}
//---------------------------------------------------------------------------

long TMotorMC8020::readlp(TMotorMcx314Parameter *Mcx314Para)
{

	long pos = 0;
	Nmc_Lp(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,pos);
	return pos;

}
//---------------------------------------------------------------------------

long TMotorMC8020::readep(TMotorMcx314Parameter *Mcx314Para)
{

	long pos = 0;
	Nmc_Ep(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,pos);
	return pos;

}
//---------------------------------------------------------------------------

bool TMotorMC8020::IsMoving(TMotorMcx314Parameter *Mcx314Para)
{
	int drv = 0;
	drv = Nmc_GetDriveStatus(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis);
	return drv;
}
//---------------------------------------------------------------------------

void TMotorMC8020::speed(TMotorMcx314Parameter *Mcx314Para, int wdata)
{

   Nmc_Speed(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);

}
//---------------------------------------------------------------------------

void TMotorMC8020::startv(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
   Nmc_StartSpd(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020::acc(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
   Nmc_Acc(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020::dec(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
   Nmc_Dec(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020::compp(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
   Nmc_CompP(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020::compn(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
   Nmc_CompM(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020::lp(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
   Nmc_Lp(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020::ep(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
   Nmc_Ep(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020::range(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	Nmc_Range(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020::move_pulse(TMotorMcx314Parameter *Mcx314Para, long pos)
{
	long curpos, movepos, tmppos;

    curpos = readlp(Mcx314Para);

	tmppos = pos - curpos;
	Nmc_Pulse(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,tmppos);

	int Cmd;
	if (tmppos > 0)
	{
		Cmd = CMD_F_DRV_M ;
	}
	else
	{
		Cmd = CMD_F_DRV_P ;

	}

	Nmc_Command(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,Cmd);

}
//---------------------------------------------------------------------------

void TMotorMC8020::movei_pulse(TMotorMcx314Parameter *Mcx314Para, long pos)
{

	Nmc_Pulse(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,pos);

	int Cmd;
	if (pos > 0)
	{
		Cmd = CMD_F_DRV_M ;
	}
	else
	{
		Cmd = CMD_F_DRV_P ;

	}

	Nmc_Command(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,Cmd);
}
//---------------------------------------------------------------------------

void TMotorMC8020::stop(TMotorMcx314Parameter *Mcx314Para)
{
	Nmc_Command(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,CMD_STOP_DEC);
}
//---------------------------------------------------------------------------

void TMotorMC8020::istop(TMotorMcx314Parameter *Mcx314Para)
{
	Nmc_Command(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,CMD_STOP_SUDDEN);
}
//---------------------------------------------------------------------------

void TMotorMC8020::CMoveP(TMotorMcx314Parameter *Mcx314Para)
{

	Nmc_Command(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,CMD_C_DRV_P);

}
//---------------------------------------------------------------------------

void TMotorMC8020::CMoveN(TMotorMcx314Parameter *Mcx314Para)
{
	Nmc_Command(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,CMD_C_DRV_M);
}
//---------------------------------------------------------------------------

void TMotorMC8020::SetParameter(TMotorMcx314Parameter *Mcx314Para)
{
	// Device Manual page 8 참고
	// 완전 S형 가감속
	long R, K, A ; //상수를 위한 변수 선언
	long MAG, ppsPsec2, ppsPsec; // 배율
	long V, SV;
	long decppsPsec;

	/* Pulse로 전환 */
	if ( Mcx314Para->Coordinate != cooMicron)
	{
		V  = Mcx314Para->CoordinateToPulse(Mcx314Para->V);
		SV = Mcx314Para->CoordinateToPulse(Mcx314Para->SV);
	}
	else
	{
		V = Mcx314Para->MMToPulse(Mcx314Para->V);
		SV = Mcx314Para->MMToPulse(Mcx314Para->SV) ;
	}
	MAG = Get_Mag(V); // 배열 계산

	R = Get_R(MAG);                 // Range 계산

	accofst(Mcx314Para, 0);
	range(Mcx314Para, R);       // Range 설정

	if (Mcx314Para->DrvMode == drvFullS)
	{
		/* Full S 가감속 사용시  */
		//ppsPsec = Get_Ac_FullS(V,mList[Index]->AccTime);
		ppsPsec = Get_Ac_FullS(V, SV, Mcx314Para->AccTime);
		ppsPsec2 = Get_AcAc_FullS(ppsPsec, Mcx314Para->AccTime);
		K = Get_K( ppsPsec2, MAG );
		acac(Mcx314Para, K);

		/* 개별 감속 사용시 감속도 계산 */
		if(Mcx314Para->DecMode == decIndividual)
			decppsPsec = Get_Ac_FullS(V, Mcx314Para->DecTime);
	}
	else
	{
		/* 직선 가감속 사용  */
		ppsPsec = Get_Ac_Line(V, SV, Mcx314Para->AccTime);
		/* 개별 감속 사용시감속도 계산 */
		if(Mcx314Para->DecMode == decIndividual)
			decppsPsec = Get_Ac_Line(V, SV, Mcx314Para->DecTime);
	}
	A = Get_AD( ppsPsec, MAG); // 가속값 계산
	acc(Mcx314Para, A);        // 가속도 값설정
	if (Mcx314Para->DecMode == decIndividual)           // 개별감속 사용시
	{
		long D = Get_AD( decppsPsec, MAG);               // 감속도 계산
		dec(Mcx314Para, D);     // 감속도 설정
	}
	startv(Mcx314Para, SV / MAG); // 초기속도 설정
	speed(Mcx314Para, V / MAG); // 속도 설정
}
//---------------------------------------------------------------------------

float TMotorMC8020::Get_Mag(float MaxSpeed) // Refrence : Manual 51P
{
    // 배율을 계산하는 함수임
	if (::Ceil(MaxSpeed / MC8020_MAX_SPEED) == 0) return 1;
	else return (Ceil(MaxSpeed / MC8020_MAX_SPEED) + 1);        //Ceil은 BCB에만 있는 함수로 보임
}
//----------------------------------------------------------------------------

float TMotorMC8020::Get_K(float ppsPsec2, float MAG) // Refrence : Manual 52P
{
	return Ceil( (62.5 * 1000000 * MAG) / (ppsPsec2));  //Ceil은 BCB에만 있는 함수로 보임
}
//---------------------------------------------------------------------------

float TMotorMC8020::Get_Ac_Line(float V, float SV, float acTimesec )
{
    float ppsPsec = 0.0;

	ppsPsec = (V - SV) / ( acTimesec) ;

    return ppsPsec;
}
//---------------------------------------------------------------------------

float TMotorMC8020::Get_AD(float ppsPsec, float MAG) // Refrence : Manual 52P
{
    // Get Const A(가속도) or D(감속도)
	float tmpmag = 0.0;

    if (MAG == 0 ) tmpmag = 1;
    else tmpmag = MAG;

    return Ceil(ppsPsec / (125 * tmpmag)); //Ceil은 BCB에만 있는 함수로 보임
}
//---------------------------------------------------------------------------

float TMotorMC8020::Get_R(float MAG) // Reference : Manual 51P
{
	return (MC8020_MAX_RANGE / MAG) ;
}
//---------------------------------------------------------------------------

void TMotorMC8020::accofst(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	Nmc_AccOfst(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020::acac(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
    if (wdata > 65535)
    {
        MessageDlg("Overflow - Accelation(-) " + IntToStr(wdata) ,
                   TMsgDlgType::mtError, TMsgDlgButtons() << TMsgDlgBtn::mbOK, 0);
        return ;
	}

	Nmc_Jerk(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

float TMotorMC8020::Get_Ac_FullS(float V, float acTimesec )
{
	float ppsPsec = 0.0;

    ppsPsec = (V / 2)  / ( acTimesec / 2 ) ;
    return ppsPsec;
}
//---------------------------------------------------------------------------

float TMotorMC8020::Get_Ac_FullS(float V, float SV, float acTimesec )
{
	float ppsPsec = 0.0;

//    ppsPsec = (V)  / ( acTimesec / 2 ) ;
    ppsPsec = (V - SV) / ( acTimesec / 2 ) ;

    return ppsPsec;
}
//---------------------------------------------------------------------------

float TMotorMC8020::Get_AcAc_FullS(float ppsPsec, float acTimesec )
{
	float ppsPsec2 = 0.0;

    ppsPsec2 = (ppsPsec)  / ( acTimesec / 2 ) ;

	return ppsPsec2;
}
//---------------------------------------------------------------------------

TMotorMcx314Parameter* TMotorMC8020::FindMotor(String Name)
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
