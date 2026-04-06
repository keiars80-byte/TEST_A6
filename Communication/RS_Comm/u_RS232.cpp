//---------------------------------------------------------------------------

#include <vcl.h>

#pragma hdrstop

#include "u_RS232.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

const char STX  = 0x02;
const char ETX  = 0x03;
const char SUB  = 0x1A;
const char ENT  = 0x0D;
const char LF   = 0x0A;
const char CR   = 0x0D;
const char BUF  = 0x20;
const char ACK  = 0x06;
const char NAK  = 0x15;
const char ZERO = 0x00;

const char ENQ  = 0x05;
const char GD	= 0x7b;
