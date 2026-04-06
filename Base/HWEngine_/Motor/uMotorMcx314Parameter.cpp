//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uMotorMcx314Parameter.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TMotorMcx314Parameter::TMotorMcx314Parameter()
{
	Coordinate = cooNone;
    DrvMode    = drvNone;
    PulsePCoordinate = 0;
    EncoderPCoordinate = 0;
    LimitMode = limNone;
    DecMode   = decNone;
    ComP = 0;
    ComN = 0;
    SV = 0;
    V = 1;
    MaxV = 0;
    AccTime = 0.1 ;
    DecTime = 0.1 ;
    Home = homNone;
    PositionFormat = "##0.00000";
    HomeSEQ = 0;
	DataBackup = false;

	Enabled = false; // Kevin add : to check enable status.
}
//---------------------------------------------------------------------------

TMotorMcx314Parameter::~TMotorMcx314Parameter()
{

}
//---------------------------------------------------------------------------

void TMotorMcx314Parameter::Backup()
{
    if (DataBackup == true) return;
    tmpSV = SV;
    tmpV =  V  ;
    tmpAcc = AccTime;
    tmpDec = DecTime;
    DataBackup = true;
}
//---------------------------------------------------------------------------

void TMotorMcx314Parameter::Restore()
{
    if (DataBackup == false) return;
    SV = tmpSV;
    V = tmpV;
    AccTime = tmpAcc;
    DecTime = tmpDec;
    DataBackup = false;
}
//---------------------------------------------------------------------------
/*
void  __fastcall TMotorMcx314Parameter::PutPCom(float pos)
{
//    if (!(LimitMode & limPLimit))
//        MessageDlg("Positive Limit  ¼³Á¤ ¾ÈµÊ", mtError, TMsgDlgButtons() << mbOK, 0);
    ComP = pos;
} */
//---------------------------------------------------------------------------
/*
void  __fastcall TMotorMcx314Parameter::PutNCom(float pos)
{
//    if (!(LimitMode & limNLimit))
//        MessageDlg("Negative Limit  ¼³Á¤ ¾ÈµÊ", mtError, TMsgDlgButtons() << mbOK, 0);
    ComN = pos;
} */
//---------------------------------------------------------------------------

float TMotorMcx314Parameter::EncoderToCoordinate(long pos)
{
    if(PulsePCoordinate == 0)
    {
        MessageDlg("Encoder / Coordinate is not set up.", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return 0;
    }

    switch(Coordinate)
    {
        case cooPulse  :
            return pos;
        case cooMM     :
            return EncoderToMM(pos);
        case cooInch   :
            break;
        case cooRadian :
            return EncoderToRadian(pos);
        case cooMicron :
            return EncoderToMicron(pos);
        default :
            MessageDlg("Not Found Unit", mtWarning, TMsgDlgButtons() << mbOK, 0);
            break;
    }
    return 0.00;
}
//---------------------------------------------------------------------------

float TMotorMcx314Parameter::PulseToCoordinate(long pos)
{
    if (PulsePCoordinate == 0)
    {
        MessageDlg("pulse / Coordinate Not Setting ", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return 0;
    }

    switch(Coordinate)
    {
        case cooPulse  :
            return pos;
        case cooMM     :
            return PulseToMM(pos);
        case cooInch   :
            break;
        case cooRadian :
            return PulseToRadian(pos);
        case cooMicron :
            return PulseToMicron(pos);
        default :
            MessageDlg("Not Found Unit", mtWarning, TMsgDlgButtons() << mbOK, 0);
            break;
    }
    return 0.00;
}
//---------------------------------------------------------------------------

long TMotorMcx314Parameter::CoordinateToPulse(float pos)
{
    if (PulsePCoordinate == 0)
    {
        MessageDlg("Pulse / Coordinate Not Setting", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return 0;
    }
    switch(Coordinate)
    {
        case cooPulse  :
            return (long)pos;
        case cooMM     :
            return (long)MMToPulse(pos);
        case cooInch   :
            break;
        case cooRadian :
            return (long)RadianToPulse(pos);
        case cooMicron :
            return (long)MicronToPulse(pos);
        default :
            MessageDlg("Not Found Unit", mtWarning, TMsgDlgButtons() << mbOK, 0);
            break;
    }
    return 0;
}
//---------------------------------------------------------------------------

float TMotorMcx314Parameter::EncoderToMM(long pulse)
{
    return ((float)pulse) / EncoderPCoordinate;
}
//---------------------------------------------------------------------------

long TMotorMcx314Parameter::MMToEncoder(float mm)
{
    return mm * EncoderPCoordinate;
}
//---------------------------------------------------------------------------

float TMotorMcx314Parameter::EncoderToMicron(long pulse)
{
    return ((float)pulse) / EncoderPCoordinate;
}
//---------------------------------------------------------------------------

long TMotorMcx314Parameter::MicronToEncoder(float mm)
{
    return mm * EncoderPCoordinate;
}
//---------------------------------------------------------------------------

float TMotorMcx314Parameter::PulseToMM(long pulse)
{
    return (float)pulse / PulsePCoordinate;
}
//---------------------------------------------------------------------------

long TMotorMcx314Parameter::MMToPulse(float mm)
{
    return mm * PulsePCoordinate;
}
//---------------------------------------------------------------------------

float TMotorMcx314Parameter::PulseToMicron(long pulse)
{
    return (float)((pulse / PulsePCoordinate) * 1000);
}
//---------------------------------------------------------------------------

long TMotorMcx314Parameter::MicronToPulse(float mm)
{
    return mm * PulsePCoordinate / 1000.;
}
//---------------------------------------------------------------------------

float TMotorMcx314Parameter::PulseToRadian(long pulse)
{
    float Radian;
    Radian = 360.0 * ((float)pulse / PulsePCoordinate);

    return Radian;
}
//---------------------------------------------------------------------------

float TMotorMcx314Parameter::EncoderToRadian(long pulse)
{
    float Radian;
    Radian = 360.0 * ((float)pulse / EncoderPCoordinate);

    return Radian;
}
//---------------------------------------------------------------------------

long TMotorMcx314Parameter::RadianToEncoder(float Radian)
{
    long pos;
    pos = (float) EncoderPCoordinate * ( Radian / 360.0 );
    return pos;
}
//---------------------------------------------------------------------------

long TMotorMcx314Parameter::RadianToPulse(float Radian)
{
    long pos;
    pos = (float) PulsePCoordinate * ( Radian / 360.0 );
    return pos;
}
//---------------------------------------------------------------------------

int TMotorMcx314Parameter::BoganAxis()
{
    if (Axis == axis_1) return bogAxis1;
    if (Axis == axis_2) return bogAxis2;
    if (Axis == axis_3) return bogAxis3;
    if (Axis == axis_4) return bogAxis4;
    return bogAxis1;
}
//---------------------------------------------------------------------------
