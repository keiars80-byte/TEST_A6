//---------------------------------------------------------------------------

#include "clsMcx314Register.h"
#include "MC8000P_DLL.h"
#include "uMotorMC8082Driver.h"
#include <memory>
#include <Math.hpp>

#pragma hdrstop
//#include "uCommonDef.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

TMotorMC8020Driver  *MotorMC8020Driver;

__fastcall TMotorMC8020Driver::TMotorMC8020Driver()
{
	OpenCardList.set_length(50);
}
//---------------------------------------------------------------------------

__fastcall TMotorMC8020Driver::~TMotorMC8020Driver()
{
	Nmc_CloseAll();
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::Clear()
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

bool TMotorMC8020Driver::Init(TMotorMcx314Parameter *Mcx314Para)
{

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
	setWR1(Mcx314Para);
	setWR2(Mcx314Para);
	setWR3(Mcx314Para);
	SetParameter(Mcx314Para);

	Mcx314Para->Enabled = true;
	return Mcx314Para->Enabled;

	Nmc_CompM (Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, 9999999);
	Nmc_CompP (Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, 9999999);

}
//---------------------------------------------------------------------------

long TMotorMC8020Driver::readlp(TMotorMcx314Parameter *Mcx314Para)
{
	// Logical Position Counter Reading
	long pos = 0;
//	SelectAxis(Mcx314Para);
	pos = Nmc_ReadLp(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis);
	return pos;
}
//---------------------------------------------------------------------------

long TMotorMC8020Driver::readep(TMotorMcx314Parameter *	Mcx314Para)
{
    // Real Position Counter Reading
	long pos = 0;
//	SelectAxis(Mcx314Para);
	pos = Nmc_ReadEp(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis);
	return pos;

}
//---------------------------------------------------------------------------

bool TMotorMC8020Driver::IsMoving(TMotorMcx314Parameter *Mcx314Para)
{
    // Drive Status Reading
	int drv = 0;
//	SelectAxis(Mcx314Para);
	drv = Nmc_GetDriveStatus(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis);
	return drv;
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::speed(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	// Drive Speed Setting
//  SelectAxis(SelectAxis);
	Nmc_Speed(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::startv(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
    // Initial Speed Setting
	Nmc_StartSpd(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::acc(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
    // Acceleration Setting
	Nmc_Acc(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::dec(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
    // Deceleration Setting
	Nmc_Dec(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::compp(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	// COMP+  Register Setting
	Nmc_CompP(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::compn(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
    // COMP- Register Setting
	Nmc_CompM(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::lp(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
    // Logical Position Counter Setting
	Nmc_Lp(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::ep(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
    // Real Position Counter Setting
	Nmc_Ep(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::range(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
    // Range Setting
	Nmc_Range(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::move_pulse(TMotorMcx314Parameter *Mcx314Para, long pos)
{
	long curpos, movepos, tmppos;

	curpos = readlp(Mcx314Para);

	tmppos = pos - curpos;
    // Output Pulse Number/Interpolation Finish Posint Setting
	Nmc_Pulse(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,abs(tmppos));

	int Cmd;
	if (tmppos > 0)
	{
		Cmd = CMD_F_DRV_P ;
	}
	else
	{
		Cmd = CMD_F_DRV_M ;
	}
	//jeonjaehoon 20201214 : Before moving command, you must send an evasive command.(???? ? ?? ?? ?? ????)
	Nmc_Command(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,68);//0x44
	// Execute the command of the specified axis
	Nmc_Command(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,Cmd);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::movei_pulse(TMotorMcx314Parameter *Mcx314Para, long pos)
{
    // Output Pulse Number/Interpolation Finish Point Setting
	Nmc_Pulse(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,abs(pos));

	int Cmd;
	if (pos > 0)
	{
		Cmd = CMD_F_DRV_P;
	}
	else
	{
		Cmd = CMD_F_DRV_M ;
	}
    // Execute the command of the specified axis
	Nmc_Command(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, Cmd);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::stop(TMotorMcx314Parameter *Mcx314Para)
{
//	SelectAxis(Mcx314Para);
	// Execute the command of the specified axis
	Nmc_Command(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, CMD_STOP_DEC);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::istop(TMotorMcx314Parameter *Mcx314Para)
{
//	SelectAxis(Mcx314Para);
	// Execute the command of the specified axis
	Nmc_Command(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, CMD_STOP_SUDDEN);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::CMoveP(TMotorMcx314Parameter *Mcx314Para)
{
//	SelectAxis(Mcx314Para);
	// Execute the command of the specified axis
	//jeonjaehoon 20201214 : Before moving command, you must send an evasive command.(???? ? ?? ?? ?? ????)
	Nmc_Command(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, 68);//0x44
	Nmc_Command(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, CMD_C_DRV_P);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::CMoveN(TMotorMcx314Parameter *Mcx314Para)
{
	// SelectAxis(Mcx314Para);
	// Execute the command of the specified axis
	//jeonjaehoon 20201214 : Before moving command, you must send an evasive command.(???? ? ?? ?? ?? ????)
	Nmc_Command(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, 68);//0x44
	Nmc_Command(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, CMD_C_DRV_M);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::SetParameter(TMotorMcx314Parameter *Mcx314Para)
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
		V  	= Mcx314Para->CoordinateToPulse(Mcx314Para->V);
		SV 	= Mcx314Para->CoordinateToPulse(Mcx314Para->SV);
	}
	else
	{
		V 	= Mcx314Para->MMToPulse(Mcx314Para->V);
		SV 	= Mcx314Para->MMToPulse(Mcx314Para->SV);
	}
	MAG = Get_Mag(V); 	// 배열 계산
	R 	= Get_R(MAG);	// Range 계산

	accofst(Mcx314Para, 0);
	range(Mcx314Para, R);       // Range 설정

	if (Mcx314Para->DrvMode == drvFullS)
	{
		/* Full S 가감속 사용시  */
		//ppsPsec = Get_Ac_FullS(V,mList[Index]->AccTime);
		ppsPsec 	= Get_Ac_FullS(V, SV, Mcx314Para->AccTime);
		ppsPsec2 	= Get_AcAc_FullS(ppsPsec, Mcx314Para->AccTime);
		K = Get_K( ppsPsec2, MAG );
		acac(Mcx314Para, K);

		/* 개별 감속 사용시 감속도 계산 */
		if(Mcx314Para->DecMode == decIndividual) {
			decppsPsec = Get_Ac_FullS(V, Mcx314Para->DecTime);
        }
	}
	else
	{
		/* 직선 가감속 사용  */
		ppsPsec = Get_Ac_Line(V, SV, Mcx314Para->AccTime);
		/* 개별 감속 사용시감속도 계산 */
		if(Mcx314Para->DecMode == decIndividual) {
			decppsPsec = Get_Ac_Line(V, SV, Mcx314Para->DecTime);
        }
	}
	A = Get_AD( ppsPsec, MAG); // 가속값 계산
	acc(Mcx314Para, A);        // 가속도 값설정
	if (Mcx314Para->DecMode == decIndividual)           // 개별감속 사용시
	{
		long D = Get_AD( decppsPsec, MAG);               // 감속도 계산
		dec(Mcx314Para, D);     // 감속도 설정
	}
	else dec(Mcx314Para, A);

	long svv = SV / MAG;
	long vvv = V / MAG;

	startv(Mcx314Para, svv); // 초기속도 설정
	speed(Mcx314Para, vvv); // 속도 설정
}
//---------------------------------------------------------------------------

float TMotorMC8020Driver::Get_Mag(float MaxSpeed) // Refrence : Manual 51P
{
	// 배율을 계산하는 함수임
	float fValue = ::Ceil(MaxSpeed / MC8020_MAX_SPEED);
	if ( fValue == 0) return 1;

	return fValue + 1;        //Ceil은 BCB에만 있는 함수로 보임
}
//----------------------------------------------------------------------------

float TMotorMC8020Driver::Get_K(float ppsPsec2, float MAG) // Refrence : Manual 52P
{
	if( ppsPsec2 == 0 ) ppsPsec2 = 13774;	// Speed 0.1
	float fValue = Ceil( (62.5 * 1000000 * MAG) / (ppsPsec2));  //Ceil은 BCB에만 있는 함수로 보임

    return fValue;
}
//---------------------------------------------------------------------------

float TMotorMC8020Driver::Get_Ac_Line(float V, float SV, float acTimesec )
{
    float ppsPsec = 0.0;

    if( acTimesec <= 0 )    acTimesec = 1;
	ppsPsec = (V - SV) / ( acTimesec) ;

    return ppsPsec;
}
//---------------------------------------------------------------------------

float TMotorMC8020Driver::Get_AD(float ppsPsec, float MAG) // Refrence : Manual 52P
{
    // Get Const A(가속도) or D(감속도)
	float tmpmag = 0.0;

    if (MAG == 0 ) 	tmpmag = 1;
	else 			tmpmag = MAG;

    return Ceil(ppsPsec / (125 * tmpmag)); //Ceil은 BCB에만 있는 함수로 보임
}
//---------------------------------------------------------------------------

float TMotorMC8020Driver::Get_R(float MAG) // Reference : Manual 51P
{
    if( MAG == 0 ) MAG = 1;
	float fValue = (MC8020_MAX_RANGE / MAG);

	return fValue;
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::accofst(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
    // Acceleration Counter Offsetting
	Nmc_AccOfst(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::acac(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
    if (wdata > 65535)
	{
//		_bSetErr = true;
        wdata = 60000;
//        MessageDlg("Overflow - Accelation(-) " + IntToStr(wdata) ,
//                   TMsgDlgType::mtError, TMsgDlgButtons() << TMsgDlgBtn::mbOK, 0);
        return ;
	}

    // Jerk Setting
	Nmc_Jerk(Mcx314Para->Addr,Mcx314Para->IcNo,Mcx314Para->Axis,wdata);
}
//---------------------------------------------------------------------------

float TMotorMC8020Driver::Get_Ac_FullS(float V, float acTimesec )
{
	float ppsPsec = 0.0;

    ppsPsec = (V / 2)  / ( acTimesec / 2 ) ;
    return ppsPsec;
}
//---------------------------------------------------------------------------

float TMotorMC8020Driver::Get_Ac_FullS(float V, float SV, float acTimesec )
{
	float ppsPsec = 0.0;

//    ppsPsec = (V)  / ( acTimesec / 2 ) ;
	ppsPsec = (V - SV) / ( acTimesec / 2 ) ;

	return ppsPsec;
}
//---------------------------------------------------------------------------

float TMotorMC8020Driver::Get_AcAc_FullS(float ppsPsec, float acTimesec )
{
	float ppsPsec2 = 0.0;

    ppsPsec2 = (ppsPsec)  / ( acTimesec / 2 ) ;

	return ppsPsec2;
}
//---------------------------------------------------------------------------

TMotorMcx314Parameter* TMotorMC8020Driver::FindMotor(String Name)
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

void TMotorMC8020Driver::Open(int No)
{
   bool flag = 	Nmc_Open(No,false);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::setWR1(TMotorMcx314Parameter *Mcx314Para)
{
	mcxWR1 WR_1;
	WR_1.Data = 0;

	wreg1(Mcx314Para, WR_1.Data);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::setWR2(TMotorMcx314Parameter *Mcx314Para)
{
	/* mcxWR2 Register  */
	mcxWR2 WR_2;
	WR_2.Data = 0;
	// WR2의 S/W Limit 관련 레지스터 설정

	if( (Mcx314Para->LimitMode & limPositive) ) WR_2.Write.bSwLimitP = ON;
	else                                        WR_2.Write.bSwLimitP = OFF;
	if( (Mcx314Para->LimitMode & limNegative) ) WR_2.Write.bSwLimitN = ON;
	else                                        WR_2.Write.bSwLimitN = OFF;
//	(Mcx314Para->LimitMode & limPositive) ? WR_2.Write.bSwLimitP = ON : WR_2.Write.bSwLimitP = OFF;
//	(Mcx314Para->LimitMode & limNegative) ? WR_2.Write.bSwLimitN = ON : WR_2.Write.bSwLimitN = OFF;

	WR_2.Write.bHwLimitMode   = OFF;       // H/W Limit 사용
//	WR_2.Write.bHwLimitLevelP = OFF;      // 입력레벨 ON : Hi Active , OFF : Low Active
//	WR_2.Write.bHwLimitLevelN = OFF;      // 입력레벨 ON : Hi Active , OFF : Low Active

	WR_2.Write.bHwLimitLevelP = Mcx314Para->HLimitType;      // 입력레벨 ON : Hi Active , OFF : Low Active
	WR_2.Write.bHwLimitLevelN = Mcx314Para->HLimitType;      // 입력레벨 ON : Hi Active , OFF : Low Active

	//check leejk 20220316 add:pulseMode
	WR_2.Write.bPulseMode = Mcx314Para->PulseMode;

	WR_2.Write.bAlarmLevel    = ON;       // Alarm의 입력레벨 설정 ON : HI, OFF : Low
	WR_2.Write.bSwComMode     = OFF;      // S/W Limit 위치 , ON :Encoder위치 , OFF : 논리위치

	wreg2(Mcx314Para, WR_2.Data);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::setWR3(TMotorMcx314Parameter *Mcx314Para)
{
	/* mcxWR3 Register */
	mcxWR3 WR_3;
	WR_3.Data = 0;

	if( (Mcx314Para->DrvMode & drvFullS ) ) WR_3.Write.bSACC   = ON;
	else                                    WR_3.Write.bSACC   = OFF;
	if( (Mcx314Para->DecMode & decManual) ) WR_3.Write.bMANLD  = ON;
	else                                    WR_3.Write.bMANLD  = OFF;
	if( (Mcx314Para->DecMode & decEqual ) ) WR_3.Write.bDSENSE = OFF;
	else                                    WR_3.Write.bDSENSE = ON;
//	(Mcx314Para->DrvMode & drvFullS ) ? WR_3.Write.bSACC   = ON : WR_3.Write.bSACC = OFF;
//	(Mcx314Para->DecMode & decManual) ? WR_3.Write.bMANLD  = ON : WR_3.Write.bMANLD = OFF;
//	(Mcx314Para->DecMode & decEqual ) ? WR_3.Write.bDSENSE = OFF : WR_3.Write.bDSENSE = ON;

	wreg3(Mcx314Para, WR_3.Data);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::wreg1(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
//	SelectAxis(Mcx314Para);
	// WR1 (Mode Register 1)
	Nmc_WriteReg1(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, wdata);
}
//----------------------------------------------------------------------------

void TMotorMC8020Driver::wreg2(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
//	SelectAxis(Mcx314Para);
	// WR2 (Mode Register 2)
	Nmc_WriteReg2(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, wdata);
}
//----------------------------------------------------------------------------

void TMotorMC8020Driver::wreg3(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
//	SelectAxis(Mcx314Para);
	// WR3 (Mode Register 3)
	Nmc_WriteReg3(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, wdata);
}
//---------------------------------------------------------------------------

WORD TMotorMC8020Driver::rreg0(TMotorMcx314Parameter *Mcx314Para)
{
	// RR0 (Main Status Register)
	return Nmc_ReadReg0(Mcx314Para->Addr, Mcx314Para->IcNo);
}
//----------------------------------------------------------------------------

WORD TMotorMC8020Driver::rreg1(TMotorMcx314Parameter *Mcx314Para)
{
	// RR1 (Status Register 1)
	return Nmc_ReadReg1(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis);
}
//----------------------------------------------------------------------------

WORD TMotorMC8020Driver::rreg2(TMotorMcx314Parameter *Mcx314Para)
{
	// RR2 (Status Register 2)
	return Nmc_ReadReg2(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis);
}
//---------------------------------------------------------------------------

WORD TMotorMC8020Driver::rreg4(TMotorMcx314Parameter *Mcx314Para)
{
	// RR4 (Input Register 1)
	return Nmc_ReadReg4(Mcx314Para->Addr, Mcx314Para->IcNo);
}
//---------------------------------------------------------------------------

WORD TMotorMC8020Driver::rreg5(TMotorMcx314Parameter *Mcx314Para)
{
	// RR5 (Input Register 2)
	return Nmc_ReadReg5(Mcx314Para->Addr,Mcx314Para->IcNo);
}
//---------------------------------------------------------------------------

void TMotorMC8020Driver::SelectAxis( TMotorMcx314Parameter *Mcx314Para )
{
	byte axis = Mcx314Para->Axis;

	// WR2 (Mode Register 2)
	Nmc_WriteReg2(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, (axis << 8 ) + SET_NOP);
}
//----------------------------------------------------------------------------

void TMotorMC8020Driver::SelectAxis( TMotorMcx314Parameter *Mcx314Para, int op)
{
	byte axis = Mcx314Para->Axis;

	// WR2 (Mode Register 2)
	Nmc_WriteReg2(Mcx314Para->Addr, Mcx314Para->IcNo, Mcx314Para->Axis, (axis << 8 ) + op );
}
//---------------------------------------------------------------------------
