//---------------------------------------------------------------------------

#ifndef uDCMotorControlH
#define uDCMotorControlH
//---------------------------------------------------------------------------

#include "uComDevice.h"
#include "uDataObject.h"

enum E_PIN_AXIS
{
	PIN_NONE         = 0,

	PIN_FRONT_LEFT   = 1,
	PIN_FRONT_RIGHT  = 2,

	PIN_REAR_LEFT    = 3,
	PIN_REAR_RIGHT   = 4
};

//Pin Detect
struct S_PIN_DETECT
{
	int Speed_VeryLow;
	int Speed_Low;
	int Speed_Mid;
	int Speed_High;

	String FL_XP_Direct;
	String FL_XN_Direct;

    String FL_YP_Direct;
    String FL_YN_Direct;

	String FR_XP_Direct;
	String FR_XN_Direct;

	String FR_YP_Direct;
    String FR_YN_Direct;

	String RL_XP_Direct;
	String RL_XN_Direct;

	String RL_YP_Direct;
	String RL_YN_Direct;

	String RR_XP_Direct;
    String RR_XN_Direct;

	String RR_YP_Direct;
	String RR_YN_Direct;

	String FL_NO;
	String FR_NO;
	String RL_NO;
	String RR_NO;
};
const byte CMD_STX  = 0x02;
const byte CMD_ETX  = 0x03;
const byte CMD_PIN  = 0x1A;
//******* P8E Add *************
const byte CMD_PIN_SELECT         = 0x53;
const byte CMD_PIN_MOVE           = 0x4D;
const byte CMD_PIN_STOP           = 0x50;
const byte CMD_PIN_LIMIT          = 0x4C;
const byte CMD_PIN_MONITOR        = 0x51;
const byte CMD_PIN_MONITOR_REPLAY = 0x41;

const byte CMD_PIN_LIGHT		  = 0x49; // Kevin add 2014.11.05 : Pin Adjust Function
const byte CMD_PIN_LRA			  = 0x4C; // Kevin add 2014.11.05 : Pin LRA (진동 )
//---------------------------------------------------------------------------

class TDCMCTRL
{
private:
	TclsComDev*   COMM;
	String        FJogSpeed;


private :
	void InitCommData();

	void SetPinLight(E_PIN_AXIS Axis);                 // Kevin add 2014.11.05 : Pin Adjust Function

	void SetPinJog(E_PIN_AXIS Axis, String Direct);
	void SetPinSelect(E_PIN_AXIS Axis);
	void PinJogStop(bool OnOff);


public :
	S_PIN_DETECT  s_PIN_DETECT;


public :
	__fastcall TDCMCTRL();
	__fastcall ~TDCMCTRL();

	void PinDetectRead();
	void PinDetectWrite();

	TDataObject* DataPinAdjust;

	void SetPinLRA(E_PIN_AXIS Axis, int time, int intensity);  // Kevin add 2014.11.05 : Pin LRA (진동 )

	__property String      Speed                 = { read  = FJogSpeed , write = FJogSpeed };
	__property String      Move[E_PIN_AXIS Axis] = { write = SetPinJog                     };
	__property E_PIN_AXIS  SelectPin             = { write = SetPinSelect 			       };
	__property bool        Stop                  = { write = PinJogStop   				   };

	__property E_PIN_AXIS PinLight = { write = SetPinLight };   // Kevin add 2014.11.05 : Pin Adjust Function


};
//---------------------------------------------------------------------------
extern TDCMCTRL* DCMCTRL;
//---------------------------------------------------------------------------
#endif
