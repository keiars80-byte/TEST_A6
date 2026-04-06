//---------------------------------------------------------------------------

#pragma hdrstop

#include "uMotorMC8020Parameter.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

//---------------------------------------------------------------------------

MotorMC8020Parameter::MotorMC8020Parameter()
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

MotorMC8020Parameter::~MotorMC8020Parameter()
{
    //
}
//---------------------------------------------------------------------------

void MotorMC8020Parameter::Backup()
{
	if (DataBackup == true) return;

    tmpSV = SV;
    tmpV =  V  ;
    tmpAcc = AccTime;
    tmpDec = DecTime;
    DataBackup = true;
}
//---------------------------------------------------------------------------

void MotorMC8020Parameter::Restore()
{
	if (DataBackup == false) return;

    SV = tmpSV;
    V = tmpV;
    AccTime = tmpAcc;
    DecTime = tmpDec;
    DataBackup = false;
}
//---------------------------------------------------------------------------

float MotorMC8020Parameter::EncoderToCoordinate(long pos)
{
    if(PulsePCoordinate == 0)
    {
        MessageDlg("Encoder / Coordinate is not set up.", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return 0;
    }

    switch(Coordinate)
    {
		case cooPulse  :	return pos;
		case cooMM     :    return EncoderToMM(pos);
		case cooInch   :    break;
		case cooRadian :    return EncoderToRadian(pos);
		case cooMicron :    return EncoderToMicron(pos);
        default :
            MessageDlg("Not Found Unit", mtWarning, TMsgDlgButtons() << mbOK, 0);
            break;
	}

    return 0.00;
}
//---------------------------------------------------------------------------

float MotorMC8020Parameter::PulseToCoordinate(long pos)
{
    if (PulsePCoordinate == 0)
    {
        MessageDlg("pulse / Coordinate Not Setting ", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return 0;
    }

    switch(Coordinate)
    {
		case cooPulse  :	return pos;
		case cooMM     :    return PulseToMM(pos);
		case cooInch   :    break;
		case cooRadian :    return PulseToRadian(pos);
        case cooMicron :    return PulseToMicron(pos);
        default :
            MessageDlg("Not Found Unit", mtWarning, TMsgDlgButtons() << mbOK, 0);
            break;
    }
    return 0.00;
}
//---------------------------------------------------------------------------

long MotorMC8020Parameter::CoordinateToPulse(float pos)
{
    if (PulsePCoordinate == 0)
    {
        MessageDlg("Pulse / Coordinate Not Setting", mtWarning, TMsgDlgButtons() << mbOK, 0);
        return 0;
	}

    switch(Coordinate)
    {
		case cooPulse  :	return (long)pos;
		case cooMM     :    return (long)MMToPulse(pos);
		case cooInch   :    break;
		case cooRadian :    return (long)RadianToPulse(pos);
		case cooMicron :    return (long)MicronToPulse(pos);
        default :
            MessageDlg("Not Found Unit", mtWarning, TMsgDlgButtons() << mbOK, 0);
            break;
    }
    return 0;
}
//---------------------------------------------------------------------------

float MotorMC8020Parameter::EncoderToMM(long pulse)
{
    return (float)( pulse / EncoderPCoordinate );
}
//---------------------------------------------------------------------------

long MotorMC8020Parameter::MMToEncoder(float mm)
{
    return mm * EncoderPCoordinate;
}
//---------------------------------------------------------------------------

float MotorMC8020Parameter::EncoderToMicron(long pulse)
{
    return (float)(pulse / EncoderPCoordinate);
}
//---------------------------------------------------------------------------

long MotorMC8020Parameter::MicronToEncoder(float mm)
{
    return mm * EncoderPCoordinate;
}
//---------------------------------------------------------------------------

float MotorMC8020Parameter::PulseToMM(long pulse)
{
	return (float)(pulse / PulsePCoordinate);
}
//---------------------------------------------------------------------------

long MotorMC8020Parameter::MMToPulse(float mm)
{
    return mm * PulsePCoordinate;
}
//---------------------------------------------------------------------------

float MotorMC8020Parameter::PulseToMicron(long pulse)
{
    return (float)(pulse / PulsePCoordinate) * 1000;
}
//---------------------------------------------------------------------------

long MotorMC8020Parameter::MicronToPulse(float mm)
{
	return mm * PulsePCoordinate / 1000.0;
}
//---------------------------------------------------------------------------

float MotorMC8020Parameter::PulseToRadian(long pulse)
{
    float Radian;
    Radian = 360.0 * (float)(pulse / PulsePCoordinate);

    return Radian;
}
//---------------------------------------------------------------------------

float MotorMC8020Parameter::EncoderToRadian(long pulse)
{
    float Radian;
    Radian = 360.0 * (float)(pulse / EncoderPCoordinate);

    return Radian;
}
//---------------------------------------------------------------------------

long MotorMC8020Parameter::RadianToEncoder(float Radian)
{
    long pos;
    pos = (float)( EncoderPCoordinate * ( Radian / 360.0 ));
    return pos;
}
//---------------------------------------------------------------------------

long MotorMC8020Parameter::RadianToPulse(float Radian)
{
    long pos;
    pos = (float)( PulsePCoordinate * ( Radian / 360.0 ));
    return pos;
}
//---------------------------------------------------------------------------

int MotorMC8020Parameter::BoganAxis()
{
    if (Axis == axis_1) return bogAxis1;
    if (Axis == axis_2) return bogAxis2;
    if (Axis == axis_3) return bogAxis3;
    if (Axis == axis_4) return bogAxis4;
    return bogAxis1;
}
//---------------------------------------------------------------------------
