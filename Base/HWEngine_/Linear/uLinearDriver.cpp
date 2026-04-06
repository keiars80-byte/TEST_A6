//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uLinearDriver.h"

#include "runtime.h"
#include "winsock2.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TLinearDriver *LinearDriver;

__fastcall TLinearDriver::TLinearDriver()
{

}
//---------------------------------------------------------------------------

__fastcall TLinearDriver::~TLinearDriver()
{
	CloseRuntimeLink();
}
//---------------------------------------------------------------------------

bool TLinearDriver::Open(int dwNumber)
{
	OpenRuntimeLink();

	try
	{
		bool m_open = DeviceOpen(dwNumber);

	    if(!m_open)
		{
			if( DeviceOpen(dwNumber) == false )
			{
				CloseRuntimeLink();
				MessageDlg("PMAC Fail", mtWarning, TMsgDlgButtons() << mbOK, 0);
				return false;
			}
	    }

		return true;
	}
	catch(...)
	{
    	return false;
	}
}

bool TLinearDriver::Close(int dwDevice)
{
	if (DeviceOpen)  DeviceClose(dwDevice);
    CloseRuntimeLink();
    return true;
}

void TLinearDriver::Stop(int dwDevice, int Index)
{
	try
	{
		String str, response;
		str.sprintf(L"#%dJ/", Index);
		if(dwDevice == -1) return;

		if( OpenLoop(dwDevice, Index) ==  true) return;	//jeonjaehoon 20180724 : jog command openloop add

		response = Command(dwDevice, str);

		if (response.Pos("ERR"))
		{
			return ;
		}
	}
	catch(...)
	{
		//
    }
}

void TLinearDriver::swNLimit(int dwDevice, int Index, float pos)
{

    String str, response;

	str.sprintf(L"I%d14=%.0f", Index, pos);
    if(dwDevice == -1) return;
	response = Command(dwDevice, str);

    if (response.Pos("ERR"))
	{
        return ;
	}
}

void TLinearDriver::swPLimit(int dwDevice, int Index, float pos)
{
    String str, response;

	str.sprintf(L"I%d13=%.0f", Index, pos);
    if(dwDevice == -1) return;

	response = Command(dwDevice, str);

	if (response.Pos("ERR"))
	{
		return ;
	}
}


void TLinearDriver::Speed(int dwDevice, int Index, float Speed)
{
    //TODO: Add your source code here
    String str, response;
	str.sprintf(L"I%d22=%.3f", Index, Speed);

    if(dwDevice == -1) return;
    response = Command(dwDevice, str);

    if (response.Pos("ERR"))
	{
        return ;
    }
}



void TLinearDriver::CMoveP(int dwDevice, int Index)
{
	try
	{
		char str[256], response[256];
		memset(response, NULL, 256);
		memset(str, NULL, 256);

		if( OpenLoop(dwDevice, Index) ==  true) return;	//jeonjaehoon 20180724 : jog command openloop add

		// Ix13 = Positive Limit
		// Ix13 를 0으로 변경하면 SW Limit 해제
		sprintf(str, "#%dJ+", Index);
		String tmpStr = str;
		if(dwDevice == -1) return;
		DeviceGetResponse(dwDevice, response, 255, str);
	}
	catch(...)
	{
		//
	}

}

String TLinearDriver::retStrCMoveP(int dwDevice, int Index)
{

    if(dwDevice == -1) return "";
    char str[256], response[256];
    memset(response, NULL, 256);
    memset(str, NULL, 256);

    // Ix13 = Positive Limit
    // Ix13 를 0으로 변경하면 SW Limit 해제
	sprintf(str, "#%dJ+", Index);
    String tmpStr = str;
    return tmpStr;
}


void TLinearDriver::Move(int dwDevice, int Index, float pos)
{
	try
	{
		String str;

		str.sprintf(L"#%dJ=%.0f", Index, pos);
		if( OpenLoop(dwDevice, Index) ==  true) return;	//jeonjaehoon 20180724 : jog command openloop add
		if(dwDevice == -1) return;
		Command(dwDevice, str);
	}
	catch(...)
	{
		//
	}

}

String TLinearDriver::retStrMove(int dwDevice, int Axis, float pos)
{

	if(dwDevice == -1) return "";
	String pCmd;
	pCmd.sprintf(L"#%dJ=%f", Axis, pos);
	return pCmd;
}



void TLinearDriver::MoveR(int dwDevice, int Index, float pos)
{

	String str;

	str.sprintf(L"#%dJ:%.0f", Index, pos);

	if( OpenLoop(dwDevice, Index) ==  true) return;	//jeonjaehoon 20180724 : jog command openloop add

	if(dwDevice == -1) return;
	Command(dwDevice, str);

}

void TLinearDriver::CMoveN(int dwDevice, int Index)
{

	char str[256], response[256];
	memset(response, NULL, 256);
	memset(str, NULL, 256);

	if( OpenLoop(dwDevice, Index) ==  true) return;	//jeonjaehoon 20180724 : jog command openloop add

	// Ix13 = Positive Limit
	// Ix13 를 0으로 변경하면 SW Limit 해제
	if(dwDevice == -1) return;
	sprintf(str, "#%dJ-", Index);
	String tmpStr = str;

	DeviceGetResponse(dwDevice, response, 255, str);

}

String TLinearDriver::retStrCMoveN(int dwDevice, int Index)
{

		if(dwDevice == -1) return "";
		char str[256], response[256];
		memset(response, NULL, 256);
		memset(str, NULL, 256);

		// Ix13 = Positive Limit
		// Ix13 를 0으로 변경하면 SW Limit 해제
		sprintf(str, "#%dJ-", Index);
		String tmpStr = str;
		return tmpStr;

}


void TLinearDriver::AccTime(int dwDevice, int Index, float acTime)
{
//    char str[256], response[256];
//    memset(response, NULL, 256);
//    memset(str, NULL, 256);
//
//    // Ix13 = Positive Limit
//    // Ix13 를 0으로 변경하면 SW Limit 해제
//    if(dwDevice == -1) return;
//  sprintf(str, "#%d20=%.0f", Index, acTime);
//  sprintf(str, "#%d21=%.0f", Index, acTime/2 );
//
//  String tmpStr = str;
//
//    DeviceGetResponse(dwDevice, response, 255, str);


    //TODO: Add your source code here

	String str, response;

	str.sprintf(L"I%d20=%.3f I%d21=%.3f", Index, acTime, Index, acTime / 2);

	if(dwDevice == -1) return;
	response = Command(dwDevice, str);

	if (response.Pos("ERR"))
	{
		//MessageDlg("Error", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return ;
	}

}

String TLinearDriver::Command(int dwDevice, String pcmd)
{
	char response[256];
	char Send[256];


	if(dwDevice == -1) return "0";

	String tmp = L"";

	try
	{
		//memset(response,NULL,255);

		for(int i = 0; i < 256; i++)
		{
			Send[i] = 0x00;
			response[i] = 0x00;
		}
		for(int i = 0; i < pcmd.Length(); i++)
		{
			Send[i] = pcmd[i + 1];
			if(i >= 200) break;
		}

		//if (pcmd.Length() > 255) DebugBreak();
		if( pcmd.Pos("^") > 0 )
		{
			pcmd = pcmd.SubString(2,pcmd.Length());
			char cmd = StrToIntDef(pcmd,0);
			DeviceGetControlResponse(dwDevice, response, 255, cmd);
		}
		else
		{
			DeviceGetResponse(dwDevice, response, 255, Send);
		}
		tmp = response;
		tmp = Trim(tmp);
		return tmp;
	}
	catch(...)
	{
		return "";
	}
}

bool TLinearDriver::OnSwPLimit(int dwDevice, int Index)
{

    if(dwDevice == -1) return false;
    String str, response;
	str.sprintf(L"M%d31", Index);

    response = Command(dwDevice, str);

    if (response.Pos(L"ERR"))
	{
		return 0;
    }

    if (response.Pos("1") > 0) return true;
    else return false;
}

bool TLinearDriver::OnSwNLimit(int dwDevice, int Index)
{

    if(dwDevice == -1) return false;
    String str, response;
	str.sprintf(L"M%d32", Index);

    response = Command(dwDevice, str);

	if (response.Pos(L"ERR"))
	{
        return 0;
	}

    if (response.Pos("1") > 0) return true;
    else return false;

}


bool TLinearDriver::IsHome(int dwDevice, int Index)
{

    if(dwDevice == -1) return true;

	try
	{

		String str, response;
		str.sprintf(L"M%d45", Index);

		response = Command(dwDevice, str);

		if (response.Pos(L"ERR"))
		{
			return false;
		}

		if (response.Pos(L"1") > 0) return true;
		else return false;
	}
	catch(...)
	{
		return false;
    }

}


bool TLinearDriver::IsRunning(int dwDevice, int nCoordinate)
{

    if(dwDevice == -1) return false;

    String str, response;
    // UMAC = M5x80, PMAC = Mx80
	str.sprintf(L"M5%d80", nCoordinate);

    response = Command(dwDevice, str);

	if (response.Pos(L"ERR"))
	{
		return 0;
    }

	if (response.Pos(L"1") > 0) return true;
    else return false;

}

bool TLinearDriver::OnRunningError(int dwDevice, int nCoordinate)
{

    if(dwDevice == -1) return false;

    String str, response;
	str.sprintf(L"M%d82", nCoordinate);

    response = Command(dwDevice, str);

	if (response.Pos(L"ERR"))
    {
        return 0;
    }

	if (response.Pos(L"1") > 0) return true;
    else return false;

}

float TLinearDriver::GetSpeed(int dwDevice, int Index)
{

    if(dwDevice == -1) return 1.0;
    String str, response;
	str.sprintf(L"I%d22", Index);

    response = Command(dwDevice, str);

	if (response.Pos(L"ERR"))
	{
        return 0;
    }

    response = Trim(response);
	return StrToFloat(response);

}

bool TLinearDriver::OnAmpFaultError(int dwDevice, int nCoordinate)
{
	try
	{
		if(dwDevice == -1) return false;

		String str, response;
		str.sprintf(L"M%d90", nCoordinate);

		response = Command(dwDevice, str);

		if (response.Pos(L"ERR"))
		{
			return false;
		}

		if (response.Pos(L"1") > 0) return true;
		else return false;
	}
	catch(...)
	{
		return false;
	}
}

float TLinearDriver::CtsToMM(float cts)
{
    return cts * PCO_CTSTOMM;


}

float TLinearDriver::CtsToUM(float cts)
{

    return cts * PCO_CTSTOUM;


}


float TLinearDriver::MMToCts(float cts)
{
    return cts * PCO_MMTOCTS;


}

float TLinearDriver::UMToCts(float cts)
{
    return cts * PCO_UMTOCTS;


}

float TLinearDriver::CtsToAngle(float cts)
{

//    return cts*PCO_CTSTOANGLE;

    float Angle;
	Angle = 360.0 * ((float)(cts) / PCO_CTSTOANGLE);

    return Angle ;
}

float TLinearDriver::AngleToCts(float Angle)
{
    float pos;
    pos = (float) PCO_CTSTOANGLE * ( Angle / 360. );
    return pos;
}

float  TLinearDriver::Readlp(int dwDevice, int Index)
{
	if(dwDevice == -1) return 1.0;

	String str, response;
	//str.sprintf("M%d62", Index);
	str.sprintf(L"#%dP", Index);

	response = Command(dwDevice, str);

	String tmp = response;

	if (response.Pos(L"ERR"))
	{
		return false;
	}

//    tmp = tmp.SubString(1,tmp.Length() -1);

	if(tmp == "") tmp = "0";

	float cts;

	try
	{
		cts = StrToFloatDef(tmp, 0.00);


		cts = CtsToUM(cts);
	}
	catch(...)
	{
		cts = 0.0;
	}
	return cts;
}

float  TLinearDriver::ReadCts(int dwDevice, int Index)
{
	if(dwDevice == -1) return 0;

	String str, response;
	str.sprintf(L"#%dP", Index);

	response = Command(dwDevice, str);

	String tmp = response;

	if (response.Pos(L"ERR"))
	{
		//MessageDlg("Error", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return 0;
	}

	tmp = Trim(tmp);

//    tmp = tmp.SubString(1, tmp.Length() - 1);

	float cts = StrToFloatDef(tmp,0);
	return cts;

}

String TLinearDriver::ReadlpFormat(int dwDevice, int Index)
{

    if(dwDevice == -1) return "";
    float pos = Readlp(dwDevice, Index);
    String tmp;
	tmp = FormatFloat("########0.0000", pos);
    return tmp;
}

String TLinearDriver::ReadlpAngle(int dwDevice, int Index)
{

    if(dwDevice == -1) return "";

    String str, response;
    //str.sprintf("M%d62", Index);
	str.sprintf(L"#%dP", Index);

    response = Command(dwDevice, str);

    String tmp = response;

	if (response.Pos(L"ERR"))
    {
        //MessageDlg("Error", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return 0;
    }

    if (tmp == "")
    {
        tmp = "ERROR";
        return tmp ;
    }

    tmp = tmp.SubString(1, tmp.Length() - 1);

    try
    {
        float cts = StrToFloat(tmp);
        cts = CtsToAngle(cts);
        tmp = FormatFloat("####0.0000", cts);
        return tmp;
    }
    catch(...)
    {
    }

    tmp = "ERROR";
    return tmp ;

}

void TLinearDriver::ExeMotion(int dwDevice, int nCoordinate, int MotionPlg)
{

    if(dwDevice == -1) return;

    String str, response;
	str.sprintf(L"&%d b%d r", nCoordinate, MotionPlg);

    response = Command(dwDevice, str);

	if (response.Pos(L"ERR"))
    {
        return ;
    }

    return ;

}

void TLinearDriver::ExeMotion(int dwDevice, int nCoordinate, int QVar,  float Pos, int MotionPlg)
{
    if(dwDevice == -1) return;
    String pCmd;
    // Q 변수 설정
    float tmpPos = MMToCts(Pos);
	pCmd.sprintf(L"&%d Q%d=%.0f", nCoordinate, QVar, tmpPos);
    Command(dwDevice, pCmd);

    // Motion Program Run
    ExeMotion(dwDevice, nCoordinate, MotionPlg);

}

bool TLinearDriver::ChkHome(int dwDevice, int Index)
{
    if(dwDevice == -1) return true;
    String pCmd;
	pCmd.sprintf(L"M%d45", Index);
    String tmp = Command(dwDevice, pCmd);
    if (tmp.Pos("1") > 0 ) return true;
    else return false;

}

bool TLinearDriver::IsPLCRun(int dwDevice)
{

    if(dwDevice == -1) return false;
    return DeviceIsAnyPLCRunning(dwDevice) ;
}


void TLinearDriver::EncoderFollow(int dwDevice, int Index, int OnOff)
{
    if(dwDevice == -1) return;
    String pCmd;

	pCmd.sprintf(L"I%d06=%d", Index, OnOff);
    Command(dwDevice, pCmd);

}


bool TLinearDriver::AmpFault(int dwDevice, int Index)
{
    if(dwDevice == -1) return false;
    String pCmd;

    /* Open Loop */
	pCmd.sprintf(L"M%d43", Index);
    pCmd = Command(dwDevice, pCmd);

    if (pCmd.Pos("1") > 0) return true;
    else return false;
}


bool TLinearDriver::FollowingError(int dwDevice, int Index)
{
    if(dwDevice == -1) return false;
    String pCmd;
    /* Followirng Error */
	pCmd.sprintf(L"M%d42", Index);
    pCmd = Command(dwDevice, pCmd);

    if (pCmd.Pos("1") > 0) return true;
    else return false;

}

bool TLinearDriver::OpenLoop(int dwDevice, int Index)
{
    if(dwDevice == -1) return false;
    String pCmd;
    /* Open Loop */
	pCmd.sprintf(L"M%d38", Index);
	pCmd = Command(dwDevice, pCmd);

    if (pCmd.Pos("1") > 0) return true;
    else return false;
}


bool TLinearDriver::OnError(int dwDevice, int Index)
{
    if(dwDevice == -1) return false;
    if (AmpFault(dwDevice, Index) == true ) return true;
    if (OpenLoop(dwDevice, Index) == true ) return true;
    if (FollowingError(dwDevice, Index) == true ) return true;
    return false;

}

bool TLinearDriver::Inposition(int dwDevice, int Index)
{
	if(dwDevice == -1) return true;
	String str, response;
	str.sprintf(L"M%d%d", Index, 40);
	response = Command(dwDevice, str);
	if (response.Pos("ERR"))
	{
		return false;
	}
	if (response.Pos("1") > 0) return true;
	return false;
}
bool TLinearDriver::DesiredVelocity(int dwDevice, int Index)
{
	if(dwDevice == -1) return true;
	String str, response;
	str.sprintf(L"M%d%d", Index, 33);
	response = Command(dwDevice, str);
	if (response.Pos("ERR"))
	{
		return false;
	}
	if (response.Pos("1") > 0) return true;
	return false;
}
