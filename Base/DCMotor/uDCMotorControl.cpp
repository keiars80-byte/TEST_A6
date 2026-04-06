//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uDCMotorControl.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TDCMCTRL* DCMCTRL;

__fastcall TDCMCTRL::TDCMCTRL()
{
	COMM = new TclsComDev();
	PinDetectRead();

	InitCommData();
	SetPinSelect(PIN_FRONT_LEFT);

	String Path = ExtractFilePath(Application->ExeName) + "\\ini\\";
	String FileName = "PinDetect.ini";
	DataPinAdjust = new TDataObject(Path,FileName);
}
//---------------------------------------------------------------------------

__fastcall TDCMCTRL::~TDCMCTRL()
{
	delete COMM;
	delete DataPinAdjust;
}
//---------------------------------------------------------------------------

void TDCMCTRL::InitCommData()
{
	COMM->CTRL->PortName = "DC_MOTOR";
	COMM->CTRL->Name     = "DC_MOTOR";
	COMM->CTRL->Addr     = 1;
	COMM->CTRL->Chan     = 0;

	COMM->Make_CommData();
}
//---------------------------------------------------------------------------

void TDCMCTRL::SetPinSelect(E_PIN_AXIS Axis)
{
	String sData;
	PinDetectRead();

	switch(Axis)
	{
		case PIN_FRONT_LEFT:
			sData = s_PIN_DETECT.FL_NO;
			break;

		case PIN_FRONT_RIGHT:
			sData = s_PIN_DETECT.FR_NO;
			break;

		case PIN_REAR_LEFT:
			sData = s_PIN_DETECT.RL_NO;
			break;

		case PIN_REAR_RIGHT:
			sData = s_PIN_DETECT.RR_NO;
			break;
	}
	COMM->Set_Value("SELECT_PIN",sData,pHigh);
}
//---------------------------------------------------------------------------

void TDCMCTRL::PinJogStop(bool OnOff)
{
	if( OnOff ) COMM->Set_Value("STOP_PIN","",pHigh);
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin Adjust Function
void TDCMCTRL::SetPinLight(E_PIN_AXIS Axis)
{
	String sPinNo = "";
	String sData = "";
	String sPinSelect = "";

	switch(Axis)
	{
		case PIN_NONE :
			sData = "0";
		break;

		case PIN_FRONT_LEFT :
			sData = s_PIN_DETECT.FL_NO;
		break;

		case PIN_FRONT_RIGHT :
			sData = s_PIN_DETECT.FR_NO;
		break;

		case PIN_REAR_LEFT :
			sData = s_PIN_DETECT.RL_NO;
		break;

		case PIN_REAR_RIGHT :
			sData = s_PIN_DETECT.RR_NO;
		break;
	}

	COMM->Set_Value("PIN_LIGHT",sData,pHigh);
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin LRA (Áøµ¿ )
// time : 1 ~ 9( 1 per 0.5 sec ) , intensity : 1 ~ 99 %
void TDCMCTRL::SetPinLRA(E_PIN_AXIS Axis, int time, int intensity)
{
	String sData = "";
	String sAxis, stime, sintensity;

	switch( Axis )
	{
		case PIN_FRONT_LEFT :
			sAxis = s_PIN_DETECT.FL_NO;
		break;

		case PIN_FRONT_RIGHT :
			sAxis = s_PIN_DETECT.FR_NO;
		break;

		case PIN_REAR_LEFT :
			sAxis = s_PIN_DETECT.RL_NO;
		break;

		case PIN_REAR_RIGHT :
			sAxis = s_PIN_DETECT.RR_NO;
		break;
	}

	if( time < 1 || time > 9 ) return;
	stime.sprintf(L"%0.1d",time);

	if( intensity < 1 || intensity > 99 ) return;
	sintensity.sprintf(L"%0.2d",intensity);

	sData = sAxis + stime + sintensity;
	COMM->Set_Value("PIN_LRA",sData,pHigh);
}
//---------------------------------------------------------------------------

void TDCMCTRL::SetPinJog(E_PIN_AXIS Axis, String Direct)
{
	String sDirection, sData;
    PinDetectRead();
	
	switch(Axis)
	{
		case PIN_FRONT_LEFT:

			if( Direct == "XP" )
			{
				sDirection = s_PIN_DETECT.FL_XP_Direct + "0";
			}
			else if( Direct == "YP" )
			{
				sDirection = "0" + s_PIN_DETECT.FL_YP_Direct;
			}
			else if( Direct == "XN" )
			{
				sDirection = s_PIN_DETECT.FL_XN_Direct + "0";
			}
			else if( Direct == "YN" )
			{
				sDirection = "0" + s_PIN_DETECT.FL_YN_Direct;
			}
			else if( Direct == "XPYP" )
			{
				sDirection = s_PIN_DETECT.FL_XP_Direct + s_PIN_DETECT.FL_YP_Direct;
			}
			else if( Direct == "XPYN" )
			{
				sDirection = s_PIN_DETECT.FL_XP_Direct + s_PIN_DETECT.FL_YN_Direct;
			}
			else if( Direct == "XNYP" )
			{
				sDirection = s_PIN_DETECT.FL_XN_Direct + s_PIN_DETECT.FL_YP_Direct;
			}
			else if( Direct == "XNYN" )
			{
				sDirection = s_PIN_DETECT.FL_XN_Direct + s_PIN_DETECT.FL_YN_Direct;
			}
			break;

		case PIN_FRONT_RIGHT:

			if( Direct == "XP" )
			{
				sDirection = s_PIN_DETECT.FR_XP_Direct + "0";
			}
			else if( Direct == "YP" )
			{
				sDirection = "0" + s_PIN_DETECT.FR_YP_Direct;
			}
			else if( Direct == "XN" )
			{
				sDirection = s_PIN_DETECT.FR_XN_Direct + "0";
			}
			else if( Direct == "YN" )
			{
				sDirection = "0" + s_PIN_DETECT.FR_YN_Direct;
			}
			else if( Direct == "XPYP" )
			{
				sDirection = s_PIN_DETECT.FR_XP_Direct + s_PIN_DETECT.FR_YP_Direct;
			}
			else if( Direct == "XPYN" )
			{
				sDirection = s_PIN_DETECT.FR_XP_Direct + s_PIN_DETECT.FR_YN_Direct;
			}
			else if( Direct == "XNYP" )
			{
				sDirection = s_PIN_DETECT.FR_XN_Direct + s_PIN_DETECT.FR_YP_Direct;
			}
			else if( Direct == "XNYN" )
			{
				sDirection = s_PIN_DETECT.FR_XN_Direct + s_PIN_DETECT.FR_YN_Direct;
			}
			break;

		case PIN_REAR_LEFT:

			if( Direct == "XP" )
			{
				sDirection = s_PIN_DETECT.RL_XP_Direct + "0";
			}
			else if( Direct == "YP" )
			{
				sDirection = "0" + s_PIN_DETECT.RL_YP_Direct;
			}
			else if( Direct == "XN" )
			{
				sDirection = s_PIN_DETECT.RL_XN_Direct + "0";
			}
			else if( Direct == "YN" )
			{
				sDirection = "0" + s_PIN_DETECT.RL_YN_Direct;
			}
			else if( Direct == "XPYP" )
			{
				sDirection = s_PIN_DETECT.RL_XP_Direct + s_PIN_DETECT.RL_YP_Direct;
			}
			else if( Direct == "XPYN" )
			{
				sDirection = s_PIN_DETECT.RL_XP_Direct + s_PIN_DETECT.RL_YN_Direct;
			}
			else if( Direct == "XNYP" )
			{
				sDirection = s_PIN_DETECT.RL_XN_Direct + s_PIN_DETECT.RL_YP_Direct;
			}
			else if( Direct == "XNYN" )
			{
				sDirection = s_PIN_DETECT.RL_XN_Direct + s_PIN_DETECT.RL_YN_Direct;
			}
			break;

		case PIN_REAR_RIGHT:

			if( Direct == "XP" )
			{
				sDirection = s_PIN_DETECT.RR_XP_Direct + "0";
			}
			else if( Direct == "YP" )
			{
				sDirection = "0" + s_PIN_DETECT.RR_YP_Direct;
			}
			else if( Direct == "XN" )
			{
				sDirection = s_PIN_DETECT.RR_XN_Direct + "0";
			}
			else if( Direct == "YN" )
			{
				sDirection = "0" + s_PIN_DETECT.RR_YN_Direct;
			}
			else if( Direct == "XPYP" )
			{
				sDirection = s_PIN_DETECT.RR_XP_Direct + s_PIN_DETECT.RR_YP_Direct;
			}
			else if( Direct == "XPYN" )
			{
				sDirection = s_PIN_DETECT.RR_XP_Direct + s_PIN_DETECT.RR_YN_Direct;
			}
			else if( Direct == "XNYP" )
			{
				sDirection = s_PIN_DETECT.RR_XN_Direct + s_PIN_DETECT.RR_YP_Direct;
			}
			else if( Direct == "XNYN" )
			{
				sDirection = s_PIN_DETECT.RR_XN_Direct + s_PIN_DETECT.RR_YN_Direct;
			}
			break;
	}

	FJogSpeed.sprintf(L"%0.5d", StrToIntDef(FJogSpeed,0));
	sData = sDirection + FJogSpeed + FJogSpeed;
	COMM->Set_Value("MOVE_PIN",sData,pHigh);
}
//---------------------------------------------------------------------------

void TDCMCTRL::PinDetectRead()
{
	String Path = ExtractFilePath(Application->ExeName) + "\\ini\\PinDetect.ini";
	TIniFile *IniFile = new TIniFile(Path);

	s_PIN_DETECT.Speed_VeryLow = IniFile->ReadInteger("Speed", "VeryLow", 0);
	s_PIN_DETECT.Speed_Low     = IniFile->ReadInteger("Speed", "Low"    , 0);
    s_PIN_DETECT.Speed_Mid     = IniFile->ReadInteger("Speed", "Mid"    , 0);
    s_PIN_DETECT.Speed_High    = IniFile->ReadInteger("Speed", "High"   , 0);

	s_PIN_DETECT.FL_XP_Direct = IniFile->ReadString("Direction", "FLeftXP" , 0);
	s_PIN_DETECT.FL_XN_Direct = IniFile->ReadString("Direction", "FLeftXN" , 0);
	s_PIN_DETECT.FL_YP_Direct = IniFile->ReadString("Direction", "FLeftYP" , 0);
	s_PIN_DETECT.FL_YN_Direct = IniFile->ReadString("Direction", "FLeftYN" , 0);
	s_PIN_DETECT.FR_XP_Direct = IniFile->ReadString("Direction", "FRightXP", 0);
	s_PIN_DETECT.FR_XN_Direct = IniFile->ReadString("Direction", "FRightXN", 0);
	s_PIN_DETECT.FR_YP_Direct = IniFile->ReadString("Direction", "FRightYP", 0);
    s_PIN_DETECT.FR_YN_Direct = IniFile->ReadString("Direction", "FRightYN", 0);
    s_PIN_DETECT.RL_XP_Direct = IniFile->ReadString("Direction", "RLeftXP" , 0);
    s_PIN_DETECT.RL_XN_Direct = IniFile->ReadString("Direction", "RLeftXN" , 0);
	s_PIN_DETECT.RL_YP_Direct = IniFile->ReadString("Direction", "RLeftYP" , 0);
	s_PIN_DETECT.RL_YN_Direct = IniFile->ReadString("Direction", "RLeftYN" , 0);
	s_PIN_DETECT.RR_XP_Direct = IniFile->ReadString("Direction", "RRightXP", 0);
    s_PIN_DETECT.RR_XN_Direct = IniFile->ReadString("Direction", "RRightXN", 0);
    s_PIN_DETECT.RR_YP_Direct = IniFile->ReadString("Direction", "RRightYP", 0);
    s_PIN_DETECT.RR_YN_Direct = IniFile->ReadString("Direction", "RRigthYN", 0);

	s_PIN_DETECT.FL_NO = IniFile->ReadString("Number", "FrontLeft" , 0);
	s_PIN_DETECT.FR_NO = IniFile->ReadString("Number", "FrontRight", 0);
	s_PIN_DETECT.RL_NO = IniFile->ReadString("Number", "RearLeft"  , 0);
	s_PIN_DETECT.RR_NO = IniFile->ReadString("Number", "RearRight" , 0);

	delete IniFile;
}
//---------------------------------------------------------------------------

void TDCMCTRL::PinDetectWrite()
{
    String Path = ExtractFilePath(Application->ExeName) + "\\Ini\\PinDetect.ini";
    TIniFile *IniFile = new TIniFile(Path);

    IniFile->WriteInteger("Speed", "VeryLow", s_PIN_DETECT.Speed_VeryLow);
    IniFile->WriteInteger("Speed", "Low"    , s_PIN_DETECT.Speed_Low    );
    IniFile->WriteInteger("Speed", "Mid"    , s_PIN_DETECT.Speed_Mid    );
    IniFile->WriteInteger("Speed", "High"   , s_PIN_DETECT.Speed_High   );

    IniFile->WriteString("Direction", "FLeftXP" , s_PIN_DETECT.FL_XP_Direct);
	IniFile->WriteString("Direction", "FLeftXN" , s_PIN_DETECT.FL_XN_Direct);
    IniFile->WriteString("Direction", "FLeftYP" , s_PIN_DETECT.FL_YP_Direct);
    IniFile->WriteString("Direction", "FLeftYN" , s_PIN_DETECT.FL_YN_Direct);
	IniFile->WriteString("Direction", "FRightXP", s_PIN_DETECT.FR_XP_Direct);
    IniFile->WriteString("Direction", "FRightXN", s_PIN_DETECT.FR_XN_Direct);
    IniFile->WriteString("Direction", "FRightYP", s_PIN_DETECT.FR_YP_Direct);
    IniFile->WriteString("Direction", "FRightYN", s_PIN_DETECT.FR_YN_Direct);
	IniFile->WriteString("Direction", "RLeftXP" , s_PIN_DETECT.RL_XP_Direct);
	IniFile->WriteString("Direction", "RLeftXN" , s_PIN_DETECT.RL_XN_Direct);
	IniFile->WriteString("Direction", "RLeftYP" , s_PIN_DETECT.RL_YP_Direct);
	IniFile->WriteString("Direction", "RLeftYN" , s_PIN_DETECT.RL_YN_Direct);
	IniFile->WriteString("Direction", "RRightXP", s_PIN_DETECT.RR_XP_Direct);
	IniFile->WriteString("Direction", "RRightXN", s_PIN_DETECT.RR_XN_Direct);
    IniFile->WriteString("Direction", "RRightYP", s_PIN_DETECT.RR_YP_Direct);
    IniFile->WriteString("Direction", "RRigthYN", s_PIN_DETECT.RR_YN_Direct);

    IniFile->WriteString("Number", "FrontLeft" , s_PIN_DETECT.FL_NO);
	IniFile->WriteString("Number", "FrontRight", s_PIN_DETECT.FR_NO);
	IniFile->WriteString("Number", "RearLeft"  , s_PIN_DETECT.RL_NO);
	IniFile->WriteString("Number", "RearRight" , s_PIN_DETECT.RR_NO);
	//**************************************************************************************************

	delete IniFile;
}
//---------------------------------------------------------------------------

