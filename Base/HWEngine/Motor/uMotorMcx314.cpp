//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uMotorMcx314.h"

#include "pmc4bpci.h"
#include <Math.hpp>
//---------------------------------------------------------------------------
#pragma package(smart_init)

TMotorMcx314Driver* Mcx314Driver;

void  __stdcall isr_sub()
{
}
//---------------------------------------------------------------------------

__fastcall TMotorMcx314Driver::TMotorMcx314Driver()
{
	Load();
}
//---------------------------------------------------------------------------

__fastcall TMotorMcx314Driver::~TMotorMcx314Driver()
{
	Free();
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::Load()
{
	hDriver = NULL;
	String tmp;
	tmp = ExtractFilePath(Application->ExeName) + "\\dlportio.dll" ;
	try
	{
		hDriver = LoadLibrary(tmp.c_str());
	}
	catch(...)
	{
		MessageBox(Application->Handle, L"Cannot Load IO Library", L"Error", MB_OK + MB_ICONERROR);
		Application->Terminate();
		return;
	}

	InB  = (INB)GetProcAddress((HMODULE)hDriver, "DlPortReadPortUchar");
	OutB = (OUTB)GetProcAddress((HMODULE)hDriver, "DlPortWritePortUchar");

	InW  = (INW)GetProcAddress((HMODULE)hDriver, "DlPortReadPortUshort");
	OutW = (OUTW)GetProcAddress((HMODULE)hDriver, "DlPortWritePortUshort");

	bool Fail = false;

	if (InB  == NULL) Fail = true;
	if (OutB == NULL) Fail = true;
	if (InW  == NULL) Fail = true;
	if (OutW == NULL) Fail = true;

	if (Fail)
	{
		MessageBox(Application->Handle, L"I/O Function Error", L"Error", MB_OK + MB_ICONERROR);
		FreeLibrary((HMODULE)hDriver);
		Application->Terminate();
	}
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::Free()
{
	FreeLibrary((HMODULE)hDriver);
}
//---------------------------------------------------------------------------

bool TMotorMcx314Driver::CloseCard(TMotorMcx314Parameter *Mcx314Para)
{
	bool ret = CloseCard_N(Mcx314Para->Addr);
	return ret;
}
//---------------------------------------------------------------------------

bool TMotorMcx314Driver::Init(TMotorMcx314Parameter *Mcx314Para)
{
	HANDLE ists;
	if( Mcx314Para->BoardType == brdPCI )
	{
		ists = OpenCard_N( Mcx314Para->Addr, isr_sub, 0, 0, 0 );

		if( ists == NULL )
		{
			String tmpMsg = "";
			tmpMsg = tmpMsg + "Name : " + Mcx314Para->Name +  "\nAddress : " + FloatToStr(Mcx314Para->Addr) + "\nAxis : " + IntToStr(Mcx314Para->Axis) + " sensing error";
			MessageBox(0, tmpMsg.w_str(), L"", MB_ICONWARNING|MB_OK);
			Mcx314Para->Enabled = false;
			return Mcx314Para->Enabled;
		}

		command( Mcx314Para, 0x0f );
		InWPCI( Mcx314Para->Addr, RR3 );
		OutWPCI( Mcx314Para->Addr, WR3, 0x0100 );
	}

	setWR1(Mcx314Para);
	setWR2(Mcx314Para);
	setWR3(Mcx314Para);
	SetParameter(Mcx314Para);

	Mcx314Para->Enabled = true;
	return Mcx314Para->Enabled;
}
//---------------------------------------------------------------------------

unsigned int TMotorMcx314Driver::InWPCI(int Bdno,long Port)
{
	unsigned int word;
	word=InW_N(Bdno,(unsigned short)Port);
	return word;
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::OutWPCI(int Bdno,unsigned short Port, unsigned int word)
{
	OutW_N(Bdno,(unsigned short)Port,(int)word);
}
//---------------------------------------------------------------------------

byte TMotorMcx314Driver::InBPCI(int Bdno,long Port)
{
	unsigned int iInW;
	iInW = InW_N(Bdno,Port);
	return (byte)(iInW&0xff);
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::OutBPCI(int Bdno,long Port, unsigned int byte)
{
	OutW_N(Bdno,Port,byte&0xff);
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::setWR1(TMotorMcx314Parameter *Mcx314Para)
{
	mcxWR1 WR_1;
	WR_1.Data = 0;

	wreg1(Mcx314Para, WR_1.Data);
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::setWR2(TMotorMcx314Parameter *Mcx314Para)
{
	/* mcxWR2 Register  */
	mcxWR2 WR_2;
	WR_2.Data = 0;
	// WR2의 S/W Limit 관련 레지스터 설정

	(Mcx314Para->LimitMode & limPositive) ? WR_2.Write.bSwLimitP = ON : WR_2.Write.bSwLimitP = OFF;
	(Mcx314Para->LimitMode & limNegative) ? WR_2.Write.bSwLimitN = ON : WR_2.Write.bSwLimitN = OFF;

	WR_2.Write.bHwLimitMode   = ON;       // H/W Limit 사용

	// JJangse 2018.06.18 : ProbePin XY Limit On/Off Change
//	WR_2.Write.bHwLimitLevelP = OFF;      // 입력레벨 ON : Hi Active , OFF : Low Active
//	WR_2.Write.bHwLimitLevelN = OFF;      // 입력레벨 ON : Hi Active , OFF : Low Active
	WR_2.Write.bHwLimitLevelP = Mcx314Para->HLimitType;      // 입력레벨 ON : Hi Active , OFF : Low Active
	WR_2.Write.bHwLimitLevelN = Mcx314Para->HLimitType;      // 입력레벨 ON : Hi Active , OFF : Low Active
	//-------------------------------------------------------

	WR_2.Write.bAlarmLevel    = ON;       // Alarm의 입력레벨 설정 ON : HI, OFF : Low
	WR_2.Write.bSwComMode     = OFF;      // S/W Limit 위치 , ON :Encoder위치 , OFF : 논리위치

	wreg2(Mcx314Para, WR_2.Data);
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::setWR3(TMotorMcx314Parameter *Mcx314Para)
{
	/* mcxWR3 Register */
	mcxWR3 WR_3;
	WR_3.Data = 0;

	(Mcx314Para->DrvMode & drvFullS ) ? WR_3.Write.bSACC   = ON : WR_3.Write.bSACC = OFF;
	(Mcx314Para->DecMode & decManual) ? WR_3.Write.bMANLD  = ON : WR_3.Write.bMANLD = OFF;
	(Mcx314Para->DecMode & decEqual ) ? WR_3.Write.bDSENSE = OFF : WR_3.Write.bDSENSE = ON;

	wreg3(Mcx314Para, WR_3.Data);
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::SetParameter(TMotorMcx314Parameter *Mcx314Para)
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

void TMotorMcx314Driver::wreg1(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
	SelectAxis(Mcx314Para);

	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR1, wdata);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR1, wdata);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::wreg2(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
	SelectAxis(Mcx314Para);

	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR2, wdata);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR2, wdata);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::wreg3(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
	SelectAxis(Mcx314Para);

	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR3, wdata);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR3, wdata);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::Reset(TMotorMcx314Parameter *Mcx314Para)
{
	OutW(Mcx314Para->Addr + WR0, 0x8000);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::command(TMotorMcx314Parameter *Mcx314Para, int cmd)
{
	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR0, (Mcx314Para->Axis << 8) + cmd);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR0, (Mcx314Para->Axis << 8) + cmd);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::command(TMotorMcx314Parameter *Mcx314Para, int axis, int cmd)
{
	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR0, (axis << 8) + cmd);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR0, (axis << 8) + cmd);
}
//----------------------------------------------------------------------------

WORD TMotorMcx314Driver::rreg0(TMotorMcx314Parameter *Mcx314Para)
{
	if( Mcx314Para->BoardType == brdISA )
		return InW(Mcx314Para->Addr + RR0);
	else
		return InWPCI(Mcx314Para->Addr, RR0);
}
//----------------------------------------------------------------------------

WORD TMotorMcx314Driver::rreg1(TMotorMcx314Parameter *Mcx314Para)
{
	SelectAxis(Mcx314Para);

	if( Mcx314Para->BoardType == brdISA )
		return InW(Mcx314Para->Addr + RR1);
	else
		return InWPCI(Mcx314Para->Addr, RR1);
}
//----------------------------------------------------------------------------

WORD TMotorMcx314Driver::rreg2(TMotorMcx314Parameter *Mcx314Para)
{
	SelectAxis(Mcx314Para);

	if( Mcx314Para->BoardType == brdISA )
		return InW(Mcx314Para->Addr + RR2);
	else
		return InWPCI(Mcx314Para->Addr, RR2);
}
//----------------------------------------------------------------------------

//Range ----------------------------------------------------------------------
// 속도를 40K PPS를 사용해야 할 경우 속도 설정범위가 1~8000 이므로 배율을
// 5로 하게 되면 8000 * 5 = 40000 이 되므로 8,000,000(= CONST)/ 5 = 1,600,000를
// Range로 결정하면 된다.
// ---------------------------------------------------------------------------
void TMotorMcx314Driver::range(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
    if (wdata > 8000000 || wdata < 16000 )
    {
		MessageDlg("Overflow - Range(16000 ~ 8000000) " + FloatToStr(wdata) ,
                   mtError, TMsgDlgButtons() << mbOK, 0);
        return ;
	}

	if( Mcx314Para->BoardType == brdISA )
	{
		OutW(Mcx314Para->Addr + WR7, (wdata >> 16) & 0xffff);
		OutW(Mcx314Para->Addr + WR6, wdata & 0xffff);
	}
	else
	{
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR7, (wdata >> 16) & 0xffff);
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata & 0xffff);
	}

	SelectAxis(Mcx314Para, SET_R);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::acac(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
    if (wdata > 65535)
    {
        MessageDlg("Overflow - Accelation(-) " + IntToStr(wdata) ,
                   mtError, TMsgDlgButtons() << mbOK, 0);
        return ;
    }

	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR6, wdata);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata);

	SelectAxis(Mcx314Para, SET_K);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::acc(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
    if (wdata > 8000)
    {
        MessageDlg("Overflow - Accelation(-) " + IntToStr(wdata) ,
                   mtError, TMsgDlgButtons() << mbOK, 0);
		return ;
	}

	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR6, wdata);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata);

	SelectAxis(Mcx314Para, SET_A);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::dec(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
    if (wdata > 8000)
    {
        MessageDlg("Overflow - Accelation(+) " + IntToStr(wdata) ,
                   mtError, TMsgDlgButtons() << mbOK, 0);
        return ;
    }
	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR6, wdata);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata);

    SelectAxis(Mcx314Para, SET_D);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::startv(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
    if (wdata > 8000)
    {
        MessageDlg("Overflow - Start Speed " + IntToStr(wdata) ,
                   mtError, TMsgDlgButtons() << mbOK, 0);
        return ;
    }

	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR6, wdata);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata);

    SelectAxis(Mcx314Para, SET_SV);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::speed(TMotorMcx314Parameter *Mcx314Para, int wdata)
{
    if (wdata > 8000)
    {
        MessageDlg("Overflow - Speed " + IntToStr(wdata) ,
                   mtError, TMsgDlgButtons() << mbOK, 0);
		return ;
	}

	if( Mcx314Para->BoardType == brdISA )
		OutW(Mcx314Para->Addr + WR6, wdata);
	else
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata);

    SelectAxis(Mcx314Para, SET_V);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::pulse(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	if( Mcx314Para->BoardType == brdISA )
	{
	    OutW(Mcx314Para->Addr + WR7, (wdata >> 16) & 0xffff);
		OutW(Mcx314Para->Addr + WR6, wdata & 0xffff);
	}
	else
	{
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR7, (wdata >> 16) & 0xffff);
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata & 0xffff);
	}

    SelectAxis(Mcx314Para, SET_P);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::decp(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	if( Mcx314Para->BoardType == brdISA )
	{
	    OutW(Mcx314Para->Addr + WR7, (wdata >> 16) & 0xffff);
		OutW(Mcx314Para->Addr + WR6, wdata & 0xffff);
	}
	else
	{
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR7, (wdata >> 16) & 0xffff);
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata & 0xffff);
	}

	SelectAxis(Mcx314Para, SET_DP);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::center(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	if( Mcx314Para->BoardType == brdISA )
	{
	    OutW(Mcx314Para->Addr + WR7, (wdata >> 16) & 0xffff);
		OutW(Mcx314Para->Addr + WR6, wdata & 0xffff);
	}
	else
	{
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR7, (wdata >> 16) & 0xffff);
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata & 0xffff);
	}

    SelectAxis(Mcx314Para, SET_C);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::lp(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	if( Mcx314Para->BoardType == brdISA )
	{
	    OutW(Mcx314Para->Addr + WR7, (wdata >> 16) & 0xffff);
		OutW(Mcx314Para->Addr + WR6, wdata & 0xffff);
	}
	else
	{
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR7, (wdata >> 16) & 0xffff);
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata & 0xffff);
	}

    SelectAxis(Mcx314Para, SET_LP);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::ep(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	if( Mcx314Para->BoardType == brdISA )
	{
	    OutW(Mcx314Para->Addr + WR7, (wdata >> 16) & 0xffff);
		OutW(Mcx314Para->Addr + WR6, wdata & 0xffff);
	}
	else
	{
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR7, (wdata >> 16) & 0xffff);
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata & 0xffff);
	}

    SelectAxis(Mcx314Para, SET_EP);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::compp(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	if( Mcx314Para->BoardType == brdISA )
	{
	    OutW(Mcx314Para->Addr + WR7, (wdata >> 16) & 0xffff);
		OutW(Mcx314Para->Addr + WR6, wdata & 0xffff);
	}
	else
	{
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR7, (wdata >> 16) & 0xffff);
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata & 0xffff);
	}

    SelectAxis(Mcx314Para, SET_CP);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::compm(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	if( Mcx314Para->BoardType == brdISA )
	{
	    OutW(Mcx314Para->Addr + WR7, (wdata >> 16) & 0xffff);
		OutW(Mcx314Para->Addr + WR6, wdata & 0xffff);
	}
	else
	{
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR7, (wdata >> 16) & 0xffff);
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata & 0xffff);
	}

    SelectAxis(Mcx314Para, SET_CM);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::accofst(TMotorMcx314Parameter *Mcx314Para, long wdata)
{
	if( Mcx314Para->BoardType == brdISA )
	{
	    OutW(Mcx314Para->Addr + WR7, (wdata >> 16) & 0xffff);
		OutW(Mcx314Para->Addr + WR6, wdata & 0xffff);
	}
	else
	{
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR7, (wdata >> 16) & 0xffff);
		OutWPCI((int)Mcx314Para->Addr, (unsigned short)WR6, wdata & 0xffff);
	}

	SelectAxis(Mcx314Para, SET_A0);
}
//----------------------------------------------------------------------------

long TMotorMcx314Driver::readlp(TMotorMcx314Parameter *Mcx314Para)
{
    long a, d6, d7;
    SelectAxis(Mcx314Para, GET_LP);

	if( Mcx314Para->BoardType == brdISA )
	{
	    d6 = InW(Mcx314Para->Addr + RR6);
		d7 = InW(Mcx314Para->Addr + RR7);
		a = d6 + (d7 << 16);
	}
	else
	{
		d6 = InWPCI(Mcx314Para->Addr, RR6);
		d7 = InWPCI(Mcx314Para->Addr, RR7);
        a = d6 + (d7 << 16);
	}

    return a;
}
//----------------------------------------------------------------------------

long TMotorMcx314Driver::readep(TMotorMcx314Parameter *Mcx314Para)
{
    long a, d6, d7;
	SelectAxis(Mcx314Para, GET_EP);

	if( Mcx314Para->BoardType == brdISA )
	{
		d6 = InW(Mcx314Para->Addr + RR6);
		d7 = InW(Mcx314Para->Addr + RR7);
		a = d6 + (d7 << 16);
	}
	else
	{
		d6 = InWPCI(Mcx314Para->Addr, RR6);
		d7 = InWPCI(Mcx314Para->Addr, RR7);
		a = d6 + (d7 << 16);
	}

	return a;
}
//----------------------------------------------------------------------------

bool TMotorMcx314Driver::IsMoving(TMotorMcx314Parameter *Mcx314Para)
{
	int axis = Mcx314Para->Axis;
	if( Mcx314Para->BoardType == brdISA )
		return (InW(Mcx314Para->Addr + RR0) & axis );
	else
		return (InWPCI(Mcx314Para->Addr, RR0) & axis );
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::SelectAxis( TMotorMcx314Parameter *Mcx314Para )
{
	byte axis = Mcx314Para->Axis;
	if( Mcx314Para->BoardType == brdISA )
		OutW( Mcx314Para->Addr + WR0, (axis << 8 ) + SET_NOP );
	else
		OutWPCI( (int)Mcx314Para->Addr, (unsigned short)WR0, (axis << 8 ) + SET_NOP );
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::SelectAxis( TMotorMcx314Parameter *Mcx314Para, int op)
{
	byte axis = Mcx314Para->Axis;
	if( Mcx314Para->BoardType == brdISA )
		OutW( Mcx314Para->Addr + WR0, (axis << 8 ) + op );
	else
		OutWPCI( (int)Mcx314Para->Addr, (unsigned short)WR0, (axis << 8 ) + op );
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::movei_pulse(TMotorMcx314Parameter *Mcx314Para, long pos)
{
	if (pos > 0)
    {
		pulse(Mcx314Para, pos);
        command(Mcx314Para, IDRIVE_P);
    }
    else if (pos < 0 )
    {
        pulse(Mcx314Para, -pos);
        command(Mcx314Para, IDRIVE_N);
    }
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::move_pulse(TMotorMcx314Parameter *Mcx314Para, long pos)
{
	long curpos, movepos, tmppos;

    curpos = readlp(Mcx314Para);

    tmppos = pos - curpos;

    if (tmppos > 0)
    {
        pulse(Mcx314Para, tmppos);
		command(Mcx314Para, IDRIVE_P);
    }
    else if (tmppos < 0 )
    {
		pulse(Mcx314Para, -tmppos);
		command(Mcx314Para, IDRIVE_N);
	}
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::stop(TMotorMcx314Parameter *Mcx314Para)
{
	command(Mcx314Para, GRD_STOP);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::istop(TMotorMcx314Parameter *Mcx314Para)
{
	command(Mcx314Para, IMD_STOP);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::drive_hold(TMotorMcx314Parameter *Mcx314Para )
{
    // Motor를 hold 시키고 Drive 명령을 주면 모터는 Free가 호출될 때까지
    // 이동하지 않는다.
    command(Mcx314Para, DRIVE_HOLD);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::drive_free(TMotorMcx314Parameter *Mcx314Para )
{
    // drive_hold 와 함께 사용된다.
    command(Mcx314Para, DRIVE_FREE);
}
//----------------------------------------------------------------------------

float TMotorMcx314Driver::Get_R(float MAG) // Reference : Manual 51P
{
	return (MAX_RANGE / MAG) ;
}
//----------------------------------------------------------------------------

float TMotorMcx314Driver::Get_Mag(float MaxSpeed) // Refrence : Manual 51P
{
    // 배율을 계산하는 함수임
	if (Ceil(MaxSpeed / MAX_SPEED) == 0) return 1;
	else return (Ceil(MaxSpeed / MAX_SPEED) + 1);        //Ceil은 BCB에만 있는 함수로 보임
}
//----------------------------------------------------------------------------

float TMotorMcx314Driver::Get_K(float ppsPsec2, float MAG) // Refrence : Manual 52P
{
	return Ceil( (62.5 * 1000000 * MAG) / (ppsPsec2));  //Ceil은 BCB에만 있는 함수로 보임
}
//----------------------------------------------------------------------------

// A(=가속도) 와 D(=감속도)는 구하는 공식이 같음
float TMotorMcx314Driver::Get_AD(float ppsPsec, float MAG) // Refrence : Manual 52P
{
    // Get Const A(가속도) or D(감속도)
	float tmpmag = 0.0;

    if (MAG == 0 ) tmpmag = 1;
    else tmpmag = MAG;

    return Ceil(ppsPsec / (125 * tmpmag)); //Ceil은 BCB에만 있는 함수로 보임
}
//----------------------------------------------------------------------------

float TMotorMcx314Driver::Get_SV(float pps, float MAG) // Refrence : Manual 53P
{
    // Get Const SV
    return Ceil(pps / MAG) ; //Ceil은 BCB에만 있는 함수로 보임
}
//----------------------------------------------------------------------------

float TMotorMcx314Driver::Get_V(float pps, float MAG) // Refrence : Manual 53P
{
    // Get Const V
	return Ceil(pps / MAG) ;  //Ceil은 BCB에만 있는 함수로 보임
}
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// Full S Curve 일 경우의 지정된 시간내에 속도(V) 까지 가속해야 할경우
// 필요한 pps / sec의 값을 구한다.
//----------------------------------------------------------------------------
float TMotorMcx314Driver::Get_Ac_FullS(float V, float acTimesec )
{
	float ppsPsec = 0.0;

    ppsPsec = (V / 2)  / ( acTimesec / 2 ) ;
    return ppsPsec;
}
//---------------------------------------------------------------------------

float TMotorMcx314Driver::Get_Ac_FullS(float V, float SV, float acTimesec )
{
	float ppsPsec = 0.0;

//    ppsPsec = (V)  / ( acTimesec / 2 ) ;
    ppsPsec = (V - SV) / ( acTimesec / 2 ) ;

    return ppsPsec;
}
//---------------------------------------------------------------------------

float TMotorMcx314Driver::Get_AcAc_FullS(float ppsPsec, float acTimesec )
{
	float ppsPsec2 = 0.0;

    ppsPsec2 = (ppsPsec)  / ( acTimesec / 2 ) ;

	return ppsPsec2;
}
//---------------------------------------------------------------------------

float TMotorMcx314Driver::Get_Ac_PartS(float V, float acTimesec )
{
	float ppsPsec = 0.0;

	ppsPsec = V / ( acTimesec / 3 ) ;

    return ppsPsec;
}
//---------------------------------------------------------------------------

float TMotorMcx314Driver::Get_AcAc_PartS(float ppsPsec, float acTimesec )
{
	float ppsPsec2 = 0.0;

    ppsPsec2 = ppsPsec / ( acTimesec / 3 ) ;

	return ppsPsec2;
}
//---------------------------------------------------------------------------

float TMotorMcx314Driver::Get_Ac_Line(float V, float SV, float acTimesec )
{
    float ppsPsec = 0.0;

	ppsPsec = (V - SV) / ( acTimesec) ;

    return ppsPsec;
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::BoganAxis(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, bool Mode )
{
    // 2축 보간

    mcxWR5 WR_5;

	WR_5.Data = 0;
	WR_5.Write.bAxis1 = Mcx314Para1->Axis;
	WR_5.Write.bAxis2 = Mcx314Para2->Axis;

    Mode ? WR_5.Write.bLSPD  = ON : WR_5.Write.bLSPD  = OFF; // 선속일정모드

	if( Mcx314Para1->BoardType == brdISA )
		OutW(Mcx314Para1->Addr + WR5, WR_5.Data);
	else
		OutWPCI(Mcx314Para1->Addr, WR5, WR_5.Data);
}
//----------------------------------------------------------------------------

void TMotorMcx314Driver::BoganAxis(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, TMotorMcx314Parameter *Mcx314Para3, bool Mode)
{
    // 3축보간
    mcxWR5 WR_5;
    WR_5.Data = 0;
	WR_5.Write.bAxis1 = Mcx314Para1->Axis;
	WR_5.Write.bAxis2 = Mcx314Para2->Axis;
	WR_5.Write.bAxis3 = Mcx314Para3->Axis;
	Mode ? WR_5.Write.bLSPD  = 3 : WR_5.Write.bLSPD  = OFF; // 선속일정모드

	if( Mcx314Para1->BoardType == brdISA )
		OutW(Mcx314Para1->Addr + WR5, WR_5.Data);
	else
		OutWPCI(Mcx314Para1->Addr, WR5, WR_5.Data);
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::moveb(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, long pos1, long pos2)
{
	long curpos, movepos, tmppos;

	curpos = readlp(Mcx314Para1);
    tmppos = pos1 - curpos;
	(tmppos > 0) ? pulse(Mcx314Para1, tmppos) : pulse(Mcx314Para1, -tmppos);

	curpos = readlp(Mcx314Para2);
	tmppos = pos2 - curpos;
	(tmppos > 0) ? pulse(Mcx314Para2, tmppos) : pulse(Mcx314Para2, -tmppos);

	command(Mcx314Para1, SET_NOP, BOGAN_2AXIS);
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::moveb(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, TMotorMcx314Parameter *Mcx314Para3, long pos1, long pos2, long pos3)
{
    long curpos, movepos, tmppos;

	curpos = readlp(Mcx314Para1);
	tmppos = pos1 - curpos;
	(tmppos > 0) ? pulse(Mcx314Para1, tmppos) : pulse(Mcx314Para1, -tmppos);

	curpos = readlp(Mcx314Para2);
	tmppos = pos2 - curpos;
	(tmppos > 0) ? pulse(Mcx314Para2, tmppos) : pulse(Mcx314Para2, -tmppos);

	curpos = readlp(Mcx314Para3);
	tmppos = pos3 - curpos;
	(tmppos > 0) ? pulse(Mcx314Para3, tmppos) : pulse(Mcx314Para3, -tmppos);

	command(Mcx314Para1, SET_NOP, BOGAN_3AXIS);
}
//---------------------------------------------------------------------------

void TMotorMcx314Driver::circle(TMotorMcx314Parameter *Mcx314Para1, TMotorMcx314Parameter *Mcx314Para2, long centerx,
                          long centery, long endx, long endy , int TW)
{
	long curpos, movepos, tmppos;

	curpos = readlp(Mcx314Para1);
	tmppos = endx - curpos;
	(tmppos > 0) ? pulse(Mcx314Para1, tmppos) : pulse(Mcx314Para1, -tmppos);

    curpos = readlp(Mcx314Para2);
    tmppos = endy - curpos;
    (tmppos > 0) ? pulse(Mcx314Para2, tmppos) : pulse(Mcx314Para2, -tmppos);

	center(Mcx314Para1, centerx);
	center(Mcx314Para2, centery);

	command(Mcx314Para1, SET_NOP, TW);
}
//---------------------------------------------------------------------------

byte TMotorMcx314Driver::IOIn(TMotorMcx314Parameter *Mcx314Para)
{

    // 2003-11-06
    // 범용 IO Read 추가 , JHCho
    DWORD Data;
	Data = InW( Mcx314Para->Addr + RR4);
	byte tmp;
	switch(Mcx314Para->Axis)
    {
		case AXIS_1 :
		break;

		case AXIS_2 :
			if( Mcx314Para->BoardType == brdISA )
				Data = InW( Mcx314Para->Addr + RR4);
			else
				Data = InWPCI( Mcx314Para->Addr, RR4);
		break;

		case AXIS_3 :
			tmp = Data >> 0 ;
		break;

		case AXIS_4 :
			if( Mcx314Para->BoardType == brdISA )
				Data = InW( Mcx314Para->Addr + RR5);
			else
				Data = InWPCI( Mcx314Para->Addr, RR5);

			tmp = Data >> 8 ;
		break;
    }

    return tmp & 0xff ;
}
//---------------------------------------------------------------------------

WORD TMotorMcx314Driver::rreg3(TMotorMcx314Parameter *Mcx314Para)
{
	SelectAxis(Mcx314Para);

	if( Mcx314Para->BoardType == brdISA )
		return InW(Mcx314Para->Addr + RR3);
	else
		return InWPCI(Mcx314Para->Addr , RR3);
}
//---------------------------------------------------------------------------

WORD TMotorMcx314Driver::rreg4(TMotorMcx314Parameter *Mcx314Para)
{
	SelectAxis(Mcx314Para);

	if( Mcx314Para->BoardType == brdISA )
		return InW(Mcx314Para->Addr + RR4);
	else
		return InWPCI(Mcx314Para->Addr , RR4);
}
//---------------------------------------------------------------------------

WORD TMotorMcx314Driver::rreg5(TMotorMcx314Parameter *Mcx314Para)
{
	SelectAxis(Mcx314Para);
	if( Mcx314Para->BoardType == brdISA )
		return InW(Mcx314Para->Addr + RR5);
	else
		return InWPCI(Mcx314Para->Addr , RR5);
}
//---------------------------------------------------------------------------

