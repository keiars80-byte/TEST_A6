// CodeGear C++Builder
// Copyright (c) 1995, 2012 by Embarcadero Technologies, Inc.
// All rights reserved

// (DO NOT EDIT: machine generated header) 'CPortTypes.pas' rev: 24.00 (Win32)

#ifndef CporttypesHPP
#define CporttypesHPP

#pragma delphiheader begin
#pragma option push
#pragma option -w-      // All warnings off
#pragma option -Vx      // Zero-length empty class member 
#pragma pack(push,8)
#include <System.hpp>	// Pascal unit
#include <SysInit.hpp>	// Pascal unit
#include <Winapi.Windows.hpp>	// Pascal unit
#include <Winapi.Messages.hpp>	// Pascal unit
#include <System.Classes.hpp>	// Pascal unit
#include <System.SysUtils.hpp>	// Pascal unit
#include <System.IniFiles.hpp>	// Pascal unit
#include <System.Win.Registry.hpp>	// Pascal unit

//-- user supplied -----------------------------------------------------------

namespace Cporttypes
{
//-- type declarations -------------------------------------------------------
typedef char * TCPortBytes;

typedef char TCPortChar;

typedef System::UnicodeString TPort;

enum TBaudRate : unsigned char { brCustom, br110, br300, br600, br1200, br2400, br4800, br9600, br14400, br19200, br38400, br56000, br57600, br115200, br128000, br256000 };

enum TStopBits : unsigned char { sbOneStopBit, sbOne5StopBits, sbTwoStopBits };

enum TDataBits : unsigned char { dbFive, dbSix, dbSeven, dbEight };

enum TParityBits : unsigned char { prNone, prOdd, prEven, prMark, prSpace };

enum TDTRFlowControl : unsigned char { dtrDisable, dtrEnable, dtrHandshake };

enum TRTSFlowControl : unsigned char { rtsDisable, rtsEnable, rtsHandshake, rtsToggle };

enum TFlowControl : unsigned char { fcHardware, fcSoftware, fcNone, fcCustom };

enum TComEvent : unsigned char { evRxChar, evTxEmpty, evRxFlag, evRing, evBreak, evCTS, evDSR, evError, evRLSD, evRx80Full };

typedef System::Set<TComEvent, TComEvent::evRxChar, TComEvent::evRx80Full>  TComEvents;

enum TComSignal : unsigned char { csCTS, csDSR, csRing, csRLSD };

typedef System::Set<TComSignal, TComSignal::csCTS, TComSignal::csRLSD>  TComSignals;

enum TComError : unsigned char { ceFrame, ceRxParity, ceOverrun, ceBreak, ceIO, ceMode, ceRxOver, ceTxFull };

typedef System::Set<TComError, TComError::ceFrame, TComError::ceTxFull>  TComErrors;

enum TSyncMethod : unsigned char { smThreadSync, smWindowSync, smDisableEvents };

enum TStoreType : unsigned char { stRegistry, stIniFile };

enum TStoredProp : unsigned char { spBasic, spFlowControl, spBuffer, spTimeouts, spParity, spOthers };

typedef System::Set<TStoredProp, TStoredProp::spBasic, TStoredProp::spOthers>  TStoredProps;

enum TComLinkEvent : unsigned char { leConn, leCTS, leDSR, leRLSD, leRing, leRx, leTx, leTxEmpty, leRxFlag };

typedef void __fastcall (__closure *TRxCharEvent)(System::TObject* Sender, int Count);

typedef void __fastcall (__closure *TRxBufEvent)(System::TObject* Sender, const char * Buffer, int Count);

typedef void __fastcall (__closure *TComErrorEvent)(System::TObject* Sender, TComErrors Errors);

typedef void __fastcall (__closure *TComSignalEvent)(System::TObject* Sender, bool OnOff);

enum TOperationKind : unsigned char { okWrite, okRead };

struct DECLSPEC_DRECORD TCPortAsync
{
public:
	_OVERLAPPED Overlapped;
	TOperationKind Kind;
	char *Data;
	int Size;
};


typedef TCPortAsync *PCPortAsync;

//-- var, const, procedure ---------------------------------------------------
extern PACKAGE System::UnicodeString __fastcall ComErrorsToStr(TComErrors Errors);
}	/* namespace Cporttypes */
#if !defined(DELPHIHEADER_NO_IMPLICIT_NAMESPACE_USE) && !defined(NO_USING_NAMESPACE_CPORTTYPES)
using namespace Cporttypes;
#endif
#pragma pack(pop)
#pragma option pop

#pragma delphiheader end.
//-- end unit ----------------------------------------------------------------
#endif	// CporttypesHPP
