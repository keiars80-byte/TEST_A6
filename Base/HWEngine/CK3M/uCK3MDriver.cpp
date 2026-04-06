// ---------------------------------------------------------------------------

#include <vcl.h>
#include <memory>
#include <IniFiles.hpp>

#pragma hdrstop

#include "winsock2.h"
#include "uCK3MDriver.h"
#include "uHWCommon.h" //cglim 20220829
// ---------------------------------------------------------------------------
#pragma package(smart_init)

TCK3MDriver *CK3MDriver;

__fastcall TCK3MDriver::TCK3MDriver() {
	// PowerPmacOpenRuntimeLink();
}
// ---------------------------------------------------------------------------

__fastcall TCK3MDriver::~TCK3MDriver() {
	DTKDisconnect(OpenDeviceID);
	DTKPowerPmacClose(OpenDeviceID);
}
// ---------------------------------------------------------------------------

bool TCK3MDriver::Open(int dwNumber) {

	try {
		int OpenReturnCode;

		DWORD adr = LoadSystem();

//
//		adr |= 192 << 24;
//		adr |= 168 << 16;
//		adr |= 0 << 8;
//		adr |= 200;

		bool m_open = DTKPowerPmacOpen(adr, DM_GPASCII);

		OpenReturnCode = DTKConnect(dwNumber);

		OpenDeviceID = dwNumber;

		//cglim 20220829
		if (HWCommon->Simulation == false
			&& (OpenReturnCode == 5 || OpenReturnCode == 11)) {
			DTKPowerPmacClose(dwNumber);
			String tmpLog = "CK3M Fail ID = " + IntToStr(OpenReturnCode);
			MessageDlg(tmpLog, mtWarning, TMsgDlgButtons() << mbOK, 0);
			return false;
		}

		return true;
	}
	catch (...) {
		return false;
	}

}

bool TCK3MDriver::Close(int dwDevice) {
	// if (DeviceOpen)  DeviceClose(dwDevice);
	// PowerPmacCloseRuntimeLink();
	// return true;

}

void TCK3MDriver::Stop(int Index) {

	String response;
	String Cmd;
	Cmd.sprintf(L"#%dJ/", Index);

	Command(Cmd);

	// try
	// {
	//
	// String str, response;
	// str.sprintf(L"#%dJ/", Index);
	// if(dwDevice == -1) return;
	// response = Command(dwDevice, str);
	//
	// if (response.Pos("ERR"))
	// {
	// return ;
	// }
	// }
	// catch(...)
	// {
	// //
	// }
}

void TCK3MDriver::swNLimit( int Index, float pos) {

	// String str, response;
	//
	// str.sprintf(L"I%d14=%.0f", Index, pos);
	// if(dwDevice == -1) return;
	// response = Command(dwDevice, str);
	//
	// if (response.Pos("ERR"))
	// {
	// return ;
	// }
	String Cmd;

//	Cmd.sprintf(L"Motor[%d].JogSpeed", Index);
	Cmd.sprintf(L"I%d14=%.0f", Index, pos);

	Command(Cmd);


}

void TCK3MDriver::swPLimit(int Index, float pos) {
	// String str, response;
	//
	// str.sprintf(L"I%d13=%.0f", Index, pos);
	// if(dwDevice == -1) return;
	//
	// response = Command(dwDevice, str);
	//
	// if (response.Pos("ERR"))
	// {
	// return ;
	// }

	String response;
	String Cmd;

//	Cmd.sprintf(L"Motor[%d].JogSpeed", Index);
	Cmd.sprintf(L"I%d13=%.0f", Index, pos);

	Command(Cmd);


}

void TCK3MDriver::Speed(int Index, float Speed) {

	String response;
	String Cmd;
	// Cmd.sprintf(L"I%d22=%.3f", Index, Speed);
	//cglim 20220831
	Cmd.sprintf(L"Motor[%d].JogSpeed=%.3f", Index, Speed);

	Command(Cmd);

	// //TODO: Add your source code here
	// String str, response;
	// str.sprintf(L"I%d22=%.3f", Index, Speed);
	//
	// if(dwDevice == -1) return;
	// response = Command(dwDevice, str);
	//
	// if (response.Pos("ERR"))
	// {
	// return ;
	// }
}

void TCK3MDriver::CMoveP(int Index) {

	String response;
	String Cmd;
	Cmd.sprintf(L"#%dJ+", Index);

	Command(Cmd);

	// try
	// {
	// char str[256], response[256];
	// memset(response, NULL, 256);
	// memset(str, NULL, 256);
	//
	// // Ix13 = Positive Limit
	// // Ix13 를 0으로 변경하면 SW Limit 해제
	// sprintf(str, "#%dJ+", Index);
	// String tmpStr = str;
	// if(dwDevice == -1) return;
	// DeviceGetResponse(dwDevice, response, 255, str);
	// }
	// catch(...)
	// {
	// //
	// }

}

String TCK3MDriver::retStrCMoveP(int dwDevice, int Index) {

	// if(dwDevice == -1) return "";
	// char str[256], response[256];
	// memset(response, NULL, 256);
	// memset(str, NULL, 256);
	//
	// // Ix13 = Positive Limit
	// // Ix13 를 0으로 변경하면 SW Limit 해제
	// sprintf(str, "#%dJ+", Index);
	// String tmpStr = str;
	// return tmpStr;

}

void TCK3MDriver::Move(int Index, int pos) {

	String response;
	String Cmd;
	Cmd.sprintf(L"#%dJ=%d", Index, pos);
//	Cmd.sprintf(L"Motor[%d].JogPos=%d", Index, pos);

	Command(Cmd);

	// try
	// {
	// String str;
	//
	// str.sprintf(L"#%dJ=%.0f", Index, pos);
	// if(dwDevice == -1) return;
	// Command(dwDevice, str);
	// }
	// catch(...)
	// {
	// //
	// }

}

String TCK3MDriver::retStrMove(int dwDevice, int Axis, float pos) {
	//
	// if(dwDevice == -1) return "";
	// String pCmd;
	// pCmd.sprintf(L"#%dJ=%f", Axis, pos);
	// return pCmd;

}

void TCK3MDriver::MoveR(int dwDevice, int Index, float pos) {
	//
	// String str;
	//
	// str.sprintf(L"#%dJ:%.0f", Index, pos);
	// if(dwDevice == -1) return;
	// Command(dwDevice, str);

}

void TCK3MDriver::CMoveN(int Index) {

	String response;
	String Cmd;
	Cmd.sprintf(L"#%dJ-", Index);

	Command(Cmd);

	// char str[256], response[256];
	// memset(response, NULL, 256);
	// memset(str, NULL, 256);
	//
	// // Ix13 = Positive Limit
	// // Ix13 를 0으로 변경하면 SW Limit 해제
	// if(dwDevice == -1) return;
	// sprintf(str, "#%dJ-", Index);
	// String tmpStr = str;
	//
	// DeviceGetResponse(dwDevice, response, 255, str);

}

String TCK3MDriver::retStrCMoveN(int dwDevice, int Index) {
	//
	// if(dwDevice == -1) return "";
	// char str[256], response[256];
	// memset(response, NULL, 256);
	// memset(str, NULL, 256);
	//
	// // Ix13 = Positive Limit
	// // Ix13 를 0으로 변경하면 SW Limit 해제
	// sprintf(str, "#%dJ-", Index);
	// String tmpStr = str;
	// return tmpStr;

}

void TCK3MDriver::AccTime(int Index, int acTime) {

	String response;
	String Cmd;
	Cmd.sprintf(L"Motor[%d].JogTa=%d", Index, acTime); // Ix120
	Cmd.sprintf(L"Motor[%d].JogTs=%d", Index, acTime / 2); // Ix121

	Command(Cmd);

	// char str[256], response[256];
	// memset(response, NULL, 256);
	// memset(str, NULL, 256);
	//
	// // Ix13 = Positive Limit
	// // Ix13 를 0으로 변경하면 SW Limit 해제
	// if(dwDevice == -1) return;
	// sprintf(str, "#%d20=%.0f", Index, acTime);
	// sprintf(str, "#%d21=%.0f", Index, acTime/2 );
	//
	// String tmpStr = str;
	//
	// DeviceGetResponse(dwDevice, response, 255, str);

	//
	// //TODO: Add your source code here
	//
	// String str, response;
	//
	// str.sprintf(L"I%d20=%.3f I%d21=%.3f", Index, acTime, Index, acTime / 2);
	//
	// if(dwDevice == -1) return;
	// response = Command(dwDevice, str);
	//
	// if (response.Pos("ERR"))
	// {
	// //MessageDlg("Error", mtWarning, TMsgDlgButtons() << mbOK, 0);
	// return ;
	// }

}

String TCK3MDriver::Command(AnsiString pcmd) { //

	char tmpresponse[1024];

	int ireturn = DTKGetResponseA(OpenDeviceID, pcmd.c_str(),
		tmpresponse, 1024);
	String Response = Trim(tmpresponse);

	return Response;

}

bool TCK3MDriver::OnSwPLimit(int Index) {

	// if(dwDevice == -1) return false;
	// String str, response;
	// str.sprintf(L"M%d31", Index);
	//
	// response = Command(dwDevice, str);
	//
	// if (response.Pos(L"ERR"))
	// {
	// return 0;
	// }
	//
	// if (response.Pos("1") > 0) return true;
	// else return false;
	String response;
	String Cmd;
	Cmd.sprintf(L"Motor[%d].PlusLimit", Index);

	response = GetMotorStatus(Cmd);
	if (Trim(response) == "1")
		return true;
	else
		return false;
}

bool TCK3MDriver::OnSwNLimit(int Index) {
	//
	// if(dwDevice == -1) return false;
	// String str, response;
	// str.sprintf(L"M%d32", Index);
	//
	// response = Command(dwDevice, str);
	//
	// if (response.Pos(L"ERR"))
	// {
	// return 0;
	// }
	//
	// if (response.Pos("1") > 0) return true;
	// else return false;

	String response;
	String Cmd;
	Cmd.sprintf(L"Motor[%d].MinusLimit", Index);

	response = GetMotorStatus(Cmd);
	if (Trim(response) == "1")
		return true;
	else
		return false;

}

bool TCK3MDriver::IsHome(int Index) {
	String response;
	String Cmd;
	Cmd.sprintf(L"Motor[%d].HomeComplete", Index);

	response = GetMotorStatus(Cmd);
	if (Trim(response) == "1")
		return true;
	else
		return false;

	// if(dwDevice == -1) return true;

	//
	// try
	// {
	//
	// String str, response;
	// str.sprintf(L"M%d45", Index);
	//
	// response = Command(dwDevice, str);
	//
	// if (response.Pos(L"ERR"))
	// {
	// return false;
	// }
	//
	// if (response.Pos(L"1") > 0) return true;
	// else return false;
	// }
	// catch(...)
	// {
	// return false;
	// }

}

bool TCK3MDriver::IsRunning(int dwDevice, int nCoordinate) {
	//
	// if(dwDevice == -1) return false;
	//
	// String str, response;
	// // UMAC = M5x80, PMAC = Mx80
	// str.sprintf(L"M5%d80", nCoordinate);
	//
	// response = Command(dwDevice, str);
	//
	// if (response.Pos(L"ERR"))
	// {
	// return 0;
	// }
	//
	// if (response.Pos(L"1") > 0) return true;
	// else return false;

}

bool TCK3MDriver::OnRunningError(int dwDevice, int nCoordinate) {

	// if(dwDevice == -1) return false;
	//
	// String str, response;
	// str.sprintf(L"M%d82", nCoordinate);
	//
	// response = Command(dwDevice, str);
	//
	// if (response.Pos(L"ERR"))
	// {
	// return 0;
	// }
	//
	// if (response.Pos(L"1") > 0) return true;
	// else return false;

}

float TCK3MDriver::GetSpeed(int Index) {

	String response;
	String Cmd;

	float speed = 0;

	Cmd.sprintf(L"Motor[%d].JogSpeed", Index);

	response = GetMotorStatus(Cmd);

	try {
		speed = StrToFloatDef(response, 0.00);
	}
	catch (...) {
		speed = 0.0;
	}

	return speed;

}

//cglim 20220923
float TCK3MDriver::GetPosError(int Index) {

	String response;
	String Cmd;

	float PosError = 0;

	Cmd.sprintf(L"Motor[%d].PosError", Index);

	response = GetMotorStatus(Cmd);

	try {
		PosError = StrToFloatDef(response, 0.00);
	}
	catch (...) {
		PosError = 0.0;
	}

	return PosError;

}
//---------------------------------------------------------------------------


bool TCK3MDriver::OnAmpFaultError(int dwDevice, int nCoordinate) { //
	// try
	// {
	// if(dwDevice == -1) return false;
	//
	// String str, response;
	// str.sprintf(L"M%d90", nCoordinate);
	//
	// response = Command(dwDevice, str);
	//
	// if (response.Pos(L"ERR"))
	// {
	// return false;
	// }
	//
	// if (response.Pos(L"1") > 0) return true;
	// else return false;
	// }
	// catch(...)
	// {
	// return false;
	// }
}

float TCK3MDriver::CtsToMM(float cts) {

	return cts * PCO_CTSTOMM;

}

float TCK3MDriver::CtsToUM(float cts) {

	return cts * PCO_CTSTOUM;

}

float TCK3MDriver::MMToCts(float cts) {

	return cts * PCO_MMTOCTS;

}

float TCK3MDriver::UMToCts(float cts) {

	return cts * PCO_UMTOCTS;

}

float TCK3MDriver::CtsToAngle(float cts) {
	//
	////    return cts*PCO_CTSTOANGLE;
	//
	// float Angle;
	// Angle = 360.0 * ((float)(cts) / PCO_CTSTOANGLE);
	//
	// return Angle ;

}

float TCK3MDriver::AngleToCts(float Angle) {
	// float pos;
	// pos = (float) PCO_CTSTOANGLE * ( Angle / 360. );
	// return pos;
}

float TCK3MDriver::Readlp(int Index) {

	float cts = ReadCts(Index);

	try {
		cts = CtsToUM(cts);
	}
	catch (...) {
		cts = 0.0;
	}

	return cts;

	// if(dwDevice == -1) return 1.0;
	//
	// String str, response;
	// //str.sprintf("M%d62", Index);
	// str.sprintf(L"#%dP", Index);
	//
	// response = Command(dwDevice, str);
	//
	// String tmp = response;
	//
	// if (response.Pos(L"ERR"))
	// {
	// return false;
	// }
	//
	////    tmp = tmp.SubString(1,tmp.Length() -1);
	//
	// if(tmp == "") tmp = "0";
	//
	// float cts;
	//
	// try
	// {
	// cts = StrToFloatDef(tmp, 0.00);
	//
	//
	// cts = CtsToUM(cts);
	// }
	// catch(...)
	// {
	// cts = 0.0;
	// }
	// return cts;
}

float TCK3MDriver::ReadCts(int Index) {

	String response;
	String Cmd;
	Cmd.sprintf(L"#%dP", Index);

	response = Command(Cmd);

	float cts;

	try {
		cts = StrToFloatDef(response, 0.00);
	}
	catch (...) {
		cts = 0.0;
	}

	return cts;

}

String TCK3MDriver::ReadlpFormat(int Index) {

	// if(dwDevice == -1) return "";
	float pos = Readlp(Index);
	String tmp;
	tmp = FormatFloat("########0.0", pos);
	return tmp;

}

String TCK3MDriver::ReadlpAngle(int dwDevice, int Index) {

	// if(dwDevice == -1) return "";
	//
	// String str, response;
	// //str.sprintf("M%d62", Index);
	// str.sprintf(L"#%dP", Index);
	//
	// response = Command(dwDevice, str);
	//
	// String tmp = response;
	//
	// if (response.Pos(L"ERR"))
	// {
	// //MessageDlg("Error", mtWarning, TMsgDlgButtons() << mbOK, 0);
	// return 0;
	// }
	//
	// if (tmp == "")
	// {
	// tmp = "ERROR";
	// return tmp ;
	// }
	//
	// tmp = tmp.SubString(1, tmp.Length() - 1);
	//
	// try
	// {
	// float cts = StrToFloat(tmp);
	// cts = CtsToAngle(cts);
	// tmp = FormatFloat("####0.0000", cts);
	// return tmp;
	// }
	// catch(...)
	// {
	// }
	//
	// tmp = "ERROR";
	// return tmp ;

}

void TCK3MDriver::ExeMotion(int dwDevice, int nCoordinate, int MotionPlg) {

	// if(dwDevice == -1) return;
	//
	// String str, response;
	// str.sprintf(L"&%d b%d r", nCoordinate, MotionPlg);
	//
	// response = Command(dwDevice, str);
	//
	// if (response.Pos(L"ERR"))
	// {
	// return ;
	// }
	//
	// return ;

}

void TCK3MDriver::ExeMotion(int dwDevice, int nCoordinate, int QVar, float Pos,
	int MotionPlg) {
	// if(dwDevice == -1) return;
	// String pCmd;
	// // Q 변수 설정
	// float tmpPos = MMToCts(Pos);
	// pCmd.sprintf(L"&%d Q%d=%.0f", nCoordinate, QVar, tmpPos);
	// Command(dwDevice, pCmd);
	//
	// // Motion Program Run
	// ExeMotion(dwDevice, nCoordinate, MotionPlg);

}

bool TCK3MDriver::ChkHome(int Index) {
	String response;
	String Cmd;
	Cmd.sprintf(L"Motor[%d].HomeComplete", Index);

	response = GetMotorStatus(Cmd);
	if (Trim(response) == "1")
		return true;
	else
		return false;

}

bool TCK3MDriver::IsPLCRun()
{

	String Cmd;
	String response ;

	for (int i = 1; i < 31; i++)
	{
		Cmd.sprintf(L"PLC[%d].Active",i);
		response = GetMotorStatus(Cmd);
		if ( Trim(response) == "1") return true;
	}

}

void TCK3MDriver::EncoderFollow(int dwDevice, int Index, int OnOff) {
	// if(dwDevice == -1) return;
	// String pCmd;
	//
	// pCmd.sprintf(L"I%d06=%d", Index, OnOff);
	// Command(dwDevice, pCmd);

}

bool TCK3MDriver::AmpFault(int Index) {

	String response;
	String Cmd;
	Cmd.sprintf(L"Motor[%d].AmpFault", Index);

	response = GetMotorStatus(Cmd);
	if (Trim(response) == "1")
		return true;
	else
		return false;

}

bool TCK3MDriver::FollowingError(int Index) { //

	String response;
	String Cmd;
	Cmd.sprintf(L"Motor[%d].FeFatal", Index);

	response = GetMotorStatus(Cmd);
	if (Trim(response) == "1")
		return true;
	else
		return false;

}

bool TCK3MDriver::OpenLoop(int Index) { //
	String response;
	String Cmd;
	Cmd.sprintf(L"Motor[%d].ClosedLoop", Index);

	response = GetMotorStatus(Cmd);

	if (Trim(response) == "0")
		return true;
	else
		return false;

}

bool TCK3MDriver::OnError(int dwDevice, int Index) {
	// if(dwDevice == -1) return false;
	// if (AmpFault(dwDevice, Index) == true ) return true;
	// if (OpenLoop(dwDevice, Index) == true ) return true;
	// if (FollowingError(dwDevice, Index) == true ) return true;
	// return false;

}

bool TCK3MDriver::Inposition(int Index) {

	String response;
	String Cmd;
	Cmd.sprintf(L"Motor[%d].InPos", Index);

	response = GetMotorStatus(Cmd);

	// response = response.SubString(Cmd.Length() + 2, response.Length()) ;
	if (Trim(response) == "1")
		return true;
	else
		return false;

}

// motor status read
String TCK3MDriver::GetMotorStatus(AnsiString pcmd) { //

	char tmpresponse[1024];

	int ireturn = DTKGetResponseA(OpenDeviceID, pcmd.c_str(),
		tmpresponse, 1024);
	String Response = Trim(tmpresponse);

	Response = Response.SubString(pcmd.Length() + 2, Response.Length());
	return Response;

}

DWORD TCK3MDriver::LoadSystem()
{

	String Path = ExtractFilePath(Application->ExeName) + "Ini\\CK3M.ini";

	std::unique_ptr<TIniFile>IniFile(new TIniFile(Path));

	IPAddress = IniFile->ReadString("SYSTEM", "IP", "");

	std::unique_ptr<TStringList> tSubString(new TStringList());

	tSubString->StrictDelimiter = true;
	tSubString->Delimiter = '.';
	tSubString->DelimitedText = IPAddress ;

	DWORD tIP = 0;

	for (int i = 0; i < tSubString->Count; i++)
	{

		String SubIP = tSubString->Strings[i];
		tIP |= StrToInt(SubIP) << 8 * (3 - i);

	}

//		adr |= 192 << 24;
//		adr |= 168 << 16;
//		adr |= 0 << 8;
//		adr |= 200;


    return tIP;
}
