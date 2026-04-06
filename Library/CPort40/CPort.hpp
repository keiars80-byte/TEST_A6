// CodeGear C++Builder
// Copyright (c) 1995, 2012 by Embarcadero Technologies, Inc.
// All rights reserved

// (DO NOT EDIT: machine generated header) 'CPort.pas' rev: 24.00 (Win32)

#ifndef CportHPP
#define CportHPP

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
#include <CPortTypes.hpp>	// Pascal unit

//-- user supplied -----------------------------------------------------------

namespace Cport
{
//-- type declarations -------------------------------------------------------
class DELPHICLASS TComLink;
class PASCALIMPLEMENTATION TComLink : public System::TObject
{
	typedef System::TObject inherited;
	
private:
	Cporttypes::TComSignalEvent FOnConn;
	Cporttypes::TRxBufEvent FOnRxBuf;
	Cporttypes::TRxBufEvent FOnTxBuf;
	System::Classes::TNotifyEvent FOnTxEmpty;
	System::Classes::TNotifyEvent FOnRxFlag;
	Cporttypes::TComSignalEvent FOnCTSChange;
	Cporttypes::TComSignalEvent FOnDSRChange;
	Cporttypes::TComSignalEvent FOnRLSDChange;
	System::Classes::TNotifyEvent FOnRing;
	Cporttypes::TComSignalEvent FOnTx;
	Cporttypes::TComSignalEvent FOnRx;
	
public:
	__property Cporttypes::TComSignalEvent OnConn = {read=FOnConn, write=FOnConn};
	__property Cporttypes::TRxBufEvent OnRxBuf = {read=FOnRxBuf, write=FOnRxBuf};
	__property Cporttypes::TRxBufEvent OnTxBuf = {read=FOnTxBuf, write=FOnTxBuf};
	__property System::Classes::TNotifyEvent OnTxEmpty = {read=FOnTxEmpty, write=FOnTxEmpty};
	__property System::Classes::TNotifyEvent OnRxFlag = {read=FOnRxFlag, write=FOnRxFlag};
	__property Cporttypes::TComSignalEvent OnCTSChange = {read=FOnCTSChange, write=FOnCTSChange};
	__property Cporttypes::TComSignalEvent OnDSRChange = {read=FOnDSRChange, write=FOnDSRChange};
	__property Cporttypes::TComSignalEvent OnRLSDChange = {read=FOnRLSDChange, write=FOnRLSDChange};
	__property System::Classes::TNotifyEvent OnRing = {read=FOnRing, write=FOnRing};
	__property Cporttypes::TComSignalEvent OnTx = {read=FOnTx, write=FOnTx};
	__property Cporttypes::TComSignalEvent OnRx = {read=FOnRx, write=FOnRx};
public:
	/* TObject.Create */ inline __fastcall TComLink(void) : System::TObject() { }
	/* TObject.Destroy */ inline __fastcall virtual ~TComLink(void) { }
	
};


class DELPHICLASS TComThread;
class DELPHICLASS TCustomComPort;
class PASCALIMPLEMENTATION TComThread : public System::Classes::TThread
{
	typedef System::Classes::TThread inherited;
	
private:
	TCustomComPort* FComPort;
	NativeUInt FStopEvent;
	Cporttypes::TComEvents FEvents;
	
protected:
	void __fastcall DispatchComMsg(void);
	void __fastcall DoEvents(void);
	virtual void __fastcall Execute(void);
	void __fastcall SendEvents(void);
	void __fastcall Stop(void);
	
public:
	__fastcall TComThread(TCustomComPort* AComPort);
	__fastcall virtual ~TComThread(void);
};


class DELPHICLASS TComTimeouts;
#pragma pack(push,4)
class PASCALIMPLEMENTATION TComTimeouts : public System::Classes::TPersistent
{
	typedef System::Classes::TPersistent inherited;
	
private:
	TCustomComPort* FComPort;
	int FReadInterval;
	int FReadTotalM;
	int FReadTotalC;
	int FWriteTotalM;
	int FWriteTotalC;
	void __fastcall SetComPort(TCustomComPort* const AComPort);
	void __fastcall SetReadInterval(const int Value);
	void __fastcall SetReadTotalM(const int Value);
	void __fastcall SetReadTotalC(const int Value);
	void __fastcall SetWriteTotalM(const int Value);
	void __fastcall SetWriteTotalC(const int Value);
	
protected:
	virtual void __fastcall AssignTo(System::Classes::TPersistent* Dest);
	
public:
	__fastcall TComTimeouts(void);
	__property TCustomComPort* ComPort = {read=FComPort};
	
__published:
	__property int ReadInterval = {read=FReadInterval, write=SetReadInterval, default=-1};
	__property int ReadTotalMultiplier = {read=FReadTotalM, write=SetReadTotalM, default=0};
	__property int ReadTotalConstant = {read=FReadTotalC, write=SetReadTotalC, default=0};
	__property int WriteTotalMultiplier = {read=FWriteTotalM, write=SetWriteTotalM, default=100};
	__property int WriteTotalConstant = {read=FWriteTotalC, write=SetWriteTotalC, default=1000};
public:
	/* TPersistent.Destroy */ inline __fastcall virtual ~TComTimeouts(void) { }
	
};

#pragma pack(pop)

class DELPHICLASS TComFlowControl;
#pragma pack(push,4)
class PASCALIMPLEMENTATION TComFlowControl : public System::Classes::TPersistent
{
	typedef System::Classes::TPersistent inherited;
	
private:
	TCustomComPort* FComPort;
	bool FOutCTSFlow;
	bool FOutDSRFlow;
	Cporttypes::TDTRFlowControl FControlDTR;
	Cporttypes::TRTSFlowControl FControlRTS;
	bool FXonXoffOut;
	bool FXonXoffIn;
	bool FDSRSensitivity;
	bool FTxContinueOnXoff;
	char FXonChar;
	char FXoffChar;
	void __fastcall SetComPort(TCustomComPort* const AComPort);
	void __fastcall SetOutCTSFlow(const bool Value);
	void __fastcall SetOutDSRFlow(const bool Value);
	void __fastcall SetControlDTR(const Cporttypes::TDTRFlowControl Value);
	void __fastcall SetControlRTS(const Cporttypes::TRTSFlowControl Value);
	void __fastcall SetXonXoffOut(const bool Value);
	void __fastcall SetXonXoffIn(const bool Value);
	void __fastcall SetDSRSensitivity(const bool Value);
	void __fastcall SetTxContinueOnXoff(const bool Value);
	void __fastcall SetXonChar(const char Value);
	void __fastcall SetXoffChar(const char Value);
	void __fastcall SetFlowControl(const Cporttypes::TFlowControl Value);
	Cporttypes::TFlowControl __fastcall GetFlowControl(void);
	
protected:
	virtual void __fastcall AssignTo(System::Classes::TPersistent* Dest);
	
public:
	__fastcall TComFlowControl(void);
	__property TCustomComPort* ComPort = {read=FComPort};
	
__published:
	__property Cporttypes::TFlowControl FlowControl = {read=GetFlowControl, write=SetFlowControl, stored=false, nodefault};
	__property bool OutCTSFlow = {read=FOutCTSFlow, write=SetOutCTSFlow, nodefault};
	__property bool OutDSRFlow = {read=FOutDSRFlow, write=SetOutDSRFlow, nodefault};
	__property Cporttypes::TDTRFlowControl ControlDTR = {read=FControlDTR, write=SetControlDTR, nodefault};
	__property Cporttypes::TRTSFlowControl ControlRTS = {read=FControlRTS, write=SetControlRTS, nodefault};
	__property bool XonXoffOut = {read=FXonXoffOut, write=SetXonXoffOut, nodefault};
	__property bool XonXoffIn = {read=FXonXoffIn, write=SetXonXoffIn, nodefault};
	__property bool DSRSensitivity = {read=FDSRSensitivity, write=SetDSRSensitivity, default=0};
	__property bool TxContinueOnXoff = {read=FTxContinueOnXoff, write=SetTxContinueOnXoff, default=0};
	__property char XonChar = {read=FXonChar, write=SetXonChar, default=17};
	__property char XoffChar = {read=FXoffChar, write=SetXoffChar, default=19};
public:
	/* TPersistent.Destroy */ inline __fastcall virtual ~TComFlowControl(void) { }
	
};

#pragma pack(pop)

class DELPHICLASS TComParity;
#pragma pack(push,4)
class PASCALIMPLEMENTATION TComParity : public System::Classes::TPersistent
{
	typedef System::Classes::TPersistent inherited;
	
private:
	TCustomComPort* FComPort;
	Cporttypes::TParityBits FBits;
	bool FCheck;
	bool FReplace;
	char FReplaceChar;
	void __fastcall SetComPort(TCustomComPort* const AComPort);
	void __fastcall SetBits(const Cporttypes::TParityBits Value);
	void __fastcall SetCheck(const bool Value);
	void __fastcall SetReplace(const bool Value);
	void __fastcall SetReplaceChar(const char Value);
	
protected:
	virtual void __fastcall AssignTo(System::Classes::TPersistent* Dest);
	
public:
	__fastcall TComParity(void);
	__property TCustomComPort* ComPort = {read=FComPort};
	
__published:
	__property Cporttypes::TParityBits Bits = {read=FBits, write=SetBits, nodefault};
	__property bool Check = {read=FCheck, write=SetCheck, default=0};
	__property bool Replace = {read=FReplace, write=SetReplace, default=0};
	__property char ReplaceChar = {read=FReplaceChar, write=SetReplaceChar, default=0};
public:
	/* TPersistent.Destroy */ inline __fastcall virtual ~TComParity(void) { }
	
};

#pragma pack(pop)

class DELPHICLASS TComBuffer;
#pragma pack(push,4)
class PASCALIMPLEMENTATION TComBuffer : public System::Classes::TPersistent
{
	typedef System::Classes::TPersistent inherited;
	
private:
	TCustomComPort* FComPort;
	int FInputSize;
	int FOutputSize;
	void __fastcall SetComPort(TCustomComPort* const AComPort);
	void __fastcall SetInputSize(const int Value);
	void __fastcall SetOutputSize(const int Value);
	
protected:
	virtual void __fastcall AssignTo(System::Classes::TPersistent* Dest);
	
public:
	__fastcall TComBuffer(void);
	__property TCustomComPort* ComPort = {read=FComPort};
	
__published:
	__property int InputSize = {read=FInputSize, write=SetInputSize, default=1024};
	__property int OutputSize = {read=FOutputSize, write=SetOutputSize, default=1024};
public:
	/* TPersistent.Destroy */ inline __fastcall virtual ~TComBuffer(void) { }
	
};

#pragma pack(pop)

class PASCALIMPLEMENTATION TCustomComPort : public System::Classes::TComponent
{
	typedef System::Classes::TComponent inherited;
	
private:
	bool FInputCountNotSupported;
	TComThread* FEventThread;
	bool FThreadCreated;
	NativeUInt FHandle;
	NativeUInt FWindow;
	int FUpdateCount;
	System::Classes::TList* FLinks;
	bool FTriggersOnRxChar;
	System::Classes::TThreadPriority FEventThreadPriority;
	bool FHasLink;
	bool FConnected;
	Cporttypes::TBaudRate FBaudRate;
	int FCustomBaudRate;
	System::UnicodeString FPort;
	Cporttypes::TStopBits FStopBits;
	Cporttypes::TDataBits FDataBits;
	bool FDiscardNull;
	char FEventChar;
	Cporttypes::TComEvents FEvents;
	TComBuffer* FBuffer;
	TComParity* FParity;
	TComTimeouts* FTimeouts;
	TComFlowControl* FFlowControl;
	Cporttypes::TSyncMethod FSyncMethod;
	Cporttypes::TStoredProps FStoredProps;
	Cporttypes::TRxCharEvent FOnRxChar;
	Cporttypes::TRxBufEvent FOnRxBuf;
	System::Classes::TNotifyEvent FOnTxEmpty;
	System::Classes::TNotifyEvent FOnBreak;
	System::Classes::TNotifyEvent FOnRing;
	Cporttypes::TComSignalEvent FOnCTSChange;
	Cporttypes::TComSignalEvent FOnDSRChange;
	Cporttypes::TComSignalEvent FOnRLSDChange;
	Cporttypes::TComErrorEvent FOnError;
	System::Classes::TNotifyEvent FOnRxFlag;
	System::Classes::TNotifyEvent FOnAfterOpen;
	System::Classes::TNotifyEvent FOnAfterClose;
	System::Classes::TNotifyEvent FOnBeforeOpen;
	System::Classes::TNotifyEvent FOnBeforeClose;
	System::Classes::TNotifyEvent FOnRx80Full;
	bool FReadAsyncExceptionsEnabled;
	int FReadAsyncErrorCount;
	unsigned FReadAsyncLastError;
	int FSyncWriteErrors;
	bool FOverlapped;
	bool __fastcall GetTriggersOnRxChar(void);
	void __fastcall SetTriggersOnRxChar(const bool Value);
	void __fastcall SetConnected(const bool Value);
	void __fastcall SetBaudRate(const Cporttypes::TBaudRate Value);
	void __fastcall SetCustomBaudRate(const int Value);
	void __fastcall SetComPort(const System::UnicodeString Value);
	void __fastcall SetStopBits(const Cporttypes::TStopBits Value);
	void __fastcall SetDataBits(const Cporttypes::TDataBits Value);
	void __fastcall SetDiscardNull(const bool Value);
	void __fastcall SetEventChar(const char Value);
	void __fastcall SetSyncMethod(const Cporttypes::TSyncMethod Value);
	void __fastcall SetEventThreadPriority(const System::Classes::TThreadPriority Value);
	void __fastcall SetParity(TComParity* const Value);
	void __fastcall SetTimeouts(TComTimeouts* const Value);
	void __fastcall SetBuffer(TComBuffer* const Value);
	void __fastcall SetFlowControl(TComFlowControl* const Value);
	bool __fastcall HasLink(void);
	void __fastcall TxNotifyLink(const char * Buffer, int Count);
	void __fastcall NotifyLink(Cporttypes::TComLinkEvent FLinkEvent);
	void __fastcall SendSignalToLink(Cporttypes::TComLinkEvent Signal, bool OnOff);
	void __fastcall CheckSignals(bool Open);
	void __fastcall WindowMethod(Winapi::Messages::TMessage &Message);
	void __fastcall CallAfterOpen(void);
	void __fastcall CallAfterClose(void);
	void __fastcall CallBeforeOpen(void);
	void __fastcall CallBeforeClose(void);
	void __fastcall CallRxChar(void);
	void __fastcall CallTxEmpty(void);
	void __fastcall CallBreak(void);
	void __fastcall CallRing(void);
	void __fastcall CallRxFlag(void);
	void __fastcall CallCTSChange(void);
	void __fastcall CallDSRChange(void);
	void __fastcall CallError(void);
	void __fastcall CallRLSDChange(void);
	void __fastcall CallRx80Full(void);
	void __fastcall SetOverlapped(const bool Value);
	
protected:
	virtual void __fastcall Loaded(void);
	DYNAMIC void __fastcall DoAfterClose(void);
	DYNAMIC void __fastcall DoAfterOpen(void);
	DYNAMIC void __fastcall DoBeforeClose(void);
	DYNAMIC void __fastcall DoBeforeOpen(void);
	DYNAMIC void __fastcall DoRxChar(int Count);
	DYNAMIC void __fastcall DoRxBuf(const char * Buffer, int Count);
	DYNAMIC void __fastcall DoTxEmpty(void);
	DYNAMIC void __fastcall DoBreak(void);
	DYNAMIC void __fastcall DoRing(void);
	DYNAMIC void __fastcall DoRxFlag(void);
	DYNAMIC void __fastcall DoCTSChange(bool OnOff);
	DYNAMIC void __fastcall DoDSRChange(bool OnOff);
	DYNAMIC void __fastcall DoError(Cporttypes::TComErrors Errors);
	DYNAMIC void __fastcall DoRLSDChange(bool OnOff);
	DYNAMIC void __fastcall DoRx80Full(void);
	virtual void __fastcall StoreRegistry(System::Win::Registry::TRegistry* Reg);
	virtual void __fastcall StoreIniFile(System::Inifiles::TIniFile* IniFile);
	virtual void __fastcall LoadRegistry(System::Win::Registry::TRegistry* Reg);
	virtual void __fastcall LoadIniFile(System::Inifiles::TIniFile* IniFile);
	virtual void __fastcall CreateHandle(void);
	virtual void __fastcall DestroyHandle(void);
	DYNAMIC void __fastcall ApplyDCB(void);
	DYNAMIC void __fastcall ApplyTimeouts(void);
	DYNAMIC void __fastcall ApplyBuffer(void);
	virtual void __fastcall SetupComPort(void);
	int __fastcall _WriteStrWrapper(const System::AnsiString Str);
	int __fastcall _WriteAsyncWrapper(const char * Buffer, int Count);
	bool __fastcall _SyncRead(char * Data, unsigned &aCount);
	bool __fastcall _SyncWrite(char * Data, unsigned size);
	
public:
	__fastcall virtual TCustomComPort(System::Classes::TComponent* AOwner);
	__fastcall virtual ~TCustomComPort(void);
	void __fastcall BeginUpdate(void);
	void __fastcall EndUpdate(void);
	void __fastcall StoreSettings(Cporttypes::TStoreType StoreType, System::UnicodeString StoreTo);
	void __fastcall LoadSettings(Cporttypes::TStoreType StoreType, System::UnicodeString LoadFrom);
	void __fastcall Open(void);
	void __fastcall Close(void);
	void __fastcall ShowSetupDialog(void);
	int __fastcall InputCount(void);
	int __fastcall OutputCount(void);
	Cporttypes::TComSignals __fastcall Signals(void);
	Winapi::Windows::TComStateFlags __fastcall StateFlags(void);
	void __fastcall SetDTR(bool OnOff);
	void __fastcall SetRTS(bool OnOff);
	void __fastcall SetXonXoff(bool OnOff);
	void __fastcall SetBreak(bool OnOff);
	void __fastcall ClearBuffer(bool Input, bool Output);
	Cporttypes::TComErrors __fastcall LastErrors(void);
	int __fastcall Write(const char * Buffer, int Count);
	int __fastcall WriteStr(const System::AnsiString Str);
	int __fastcall Read(char * Buffer, int Count);
	int __fastcall ReadStr(System::AnsiString &Str, int Count);
	int __fastcall WriteAsync(const char * Buffer, int Count, Cporttypes::PCPortAsync &AsyncPtr);
	int __fastcall WriteStrAsync(const System::AnsiString Str, Cporttypes::PCPortAsync &AsyncPtr);
	int __fastcall ReadAsync(char * &Buffer, int Count, Cporttypes::PCPortAsync &AsyncPtr);
	int __fastcall ReadStrAsync(System::AnsiString &Str, int Count, Cporttypes::PCPortAsync &AsyncPtr);
	int __fastcall WaitForAsync(Cporttypes::PCPortAsync &AsyncPtr);
	bool __fastcall IsAsyncCompleted(Cporttypes::PCPortAsync AsyncPtr);
	void __fastcall WaitForEvent(Cporttypes::TComEvents &Events, NativeUInt StopEvent, int Timeout);
	void __fastcall AbortAllAsync(void);
	void __fastcall TransmitChar(char Ch);
	void __fastcall RegisterLink(TComLink* AComLink);
	void __fastcall UnRegisterLink(TComLink* AComLink);
	__property NativeUInt Handle = {read=FHandle, nodefault};
	__property bool TriggersOnRxChar = {read=GetTriggersOnRxChar, write=SetTriggersOnRxChar, nodefault};
	__property System::Classes::TThreadPriority EventThreadPriority = {read=FEventThreadPriority, write=SetEventThreadPriority, nodefault};
	__property Cporttypes::TStoredProps StoredProps = {read=FStoredProps, write=FStoredProps, nodefault};
	__property bool Connected = {read=FConnected, write=SetConnected, default=0};
	__property Cporttypes::TBaudRate BaudRate = {read=FBaudRate, write=SetBaudRate, nodefault};
	__property int CustomBaudRate = {read=FCustomBaudRate, write=SetCustomBaudRate, nodefault};
	__property System::UnicodeString Port = {read=FPort, write=SetComPort};
	__property TComParity* Parity = {read=FParity, write=SetParity};
	__property Cporttypes::TStopBits StopBits = {read=FStopBits, write=SetStopBits, nodefault};
	__property Cporttypes::TDataBits DataBits = {read=FDataBits, write=SetDataBits, nodefault};
	__property bool DiscardNull = {read=FDiscardNull, write=SetDiscardNull, default=0};
	__property char EventChar = {read=FEventChar, write=SetEventChar, default=0};
	__property Cporttypes::TComEvents Events = {read=FEvents, write=FEvents, nodefault};
	__property TComBuffer* Buffer = {read=FBuffer, write=SetBuffer};
	__property TComFlowControl* FlowControl = {read=FFlowControl, write=SetFlowControl};
	__property TComTimeouts* Timeouts = {read=FTimeouts, write=SetTimeouts};
	__property Cporttypes::TSyncMethod SyncMethod = {read=FSyncMethod, write=SetSyncMethod, default=0};
	__property bool InputCountNotSupported = {read=FInputCountNotSupported, write=FInputCountNotSupported, nodefault};
	__property System::Classes::TNotifyEvent OnAfterOpen = {read=FOnAfterOpen, write=FOnAfterOpen};
	__property System::Classes::TNotifyEvent OnAfterClose = {read=FOnAfterClose, write=FOnAfterClose};
	__property System::Classes::TNotifyEvent OnBeforeOpen = {read=FOnBeforeOpen, write=FOnBeforeOpen};
	__property System::Classes::TNotifyEvent OnBeforeClose = {read=FOnBeforeClose, write=FOnBeforeClose};
	__property Cporttypes::TRxCharEvent OnRxChar = {read=FOnRxChar, write=FOnRxChar};
	__property Cporttypes::TRxBufEvent OnRxBuf = {read=FOnRxBuf, write=FOnRxBuf};
	__property System::Classes::TNotifyEvent OnTxEmpty = {read=FOnTxEmpty, write=FOnTxEmpty};
	__property System::Classes::TNotifyEvent OnBreak = {read=FOnBreak, write=FOnBreak};
	__property System::Classes::TNotifyEvent OnRing = {read=FOnRing, write=FOnRing};
	__property Cporttypes::TComSignalEvent OnCTSChange = {read=FOnCTSChange, write=FOnCTSChange};
	__property Cporttypes::TComSignalEvent OnDSRChange = {read=FOnDSRChange, write=FOnDSRChange};
	__property Cporttypes::TComSignalEvent OnRLSDChange = {read=FOnRLSDChange, write=FOnRLSDChange};
	__property System::Classes::TNotifyEvent OnRxFlag = {read=FOnRxFlag, write=FOnRxFlag};
	__property Cporttypes::TComErrorEvent OnError = {read=FOnError, write=FOnError};
	__property System::Classes::TNotifyEvent OnRx80Full = {read=FOnRx80Full, write=FOnRx80Full};
	__property bool ReadAsyncExceptionsEnabled = {read=FReadAsyncExceptionsEnabled, write=FReadAsyncExceptionsEnabled, nodefault};
	__property int ReadAsyncErrorCount = {read=FReadAsyncErrorCount, write=FReadAsyncErrorCount, nodefault};
	__property unsigned ReadAsyncLastError = {read=FReadAsyncLastError, write=FReadAsyncLastError, nodefault};
	__property bool Overlapped = {read=FOverlapped, write=SetOverlapped, nodefault};
	__property int SyncWriteErrors = {read=FSyncWriteErrors, nodefault};
};


class DELPHICLASS TComPort;
class PASCALIMPLEMENTATION TComPort : public TCustomComPort
{
	typedef TCustomComPort inherited;
	
__published:
	__property Connected = {default=0};
	__property BaudRate;
	__property Port = {default=0};
	__property Parity;
	__property StopBits;
	__property DataBits;
	__property DiscardNull = {default=0};
	__property EventChar = {default=0};
	__property Events;
	__property Buffer;
	__property FlowControl;
	__property Timeouts;
	__property SyncMethod = {default=0};
	__property OnAfterOpen;
	__property OnAfterClose;
	__property OnBeforeOpen;
	__property OnBeforeClose;
	__property OnRxChar;
	__property OnRxBuf;
	__property OnTxEmpty;
	__property OnBreak;
	__property OnRing;
	__property OnCTSChange;
	__property OnDSRChange;
	__property OnRLSDChange;
	__property OnRxFlag;
	__property OnError;
	__property OnRx80Full;
public:
	/* TCustomComPort.Create */ inline __fastcall virtual TComPort(System::Classes::TComponent* AOwner) : TCustomComPort(AOwner) { }
	/* TCustomComPort.Destroy */ inline __fastcall virtual ~TComPort(void) { }
	
};


typedef void __fastcall (__closure *TComStrEvent)(System::TObject* Sender, const System::UnicodeString Str);

typedef void __fastcall (__closure *TCustPacketEvent)(System::TObject* Sender, const System::UnicodeString Str, int &Pos);

class DELPHICLASS TComDataPacket;
class PASCALIMPLEMENTATION TComDataPacket : public System::Classes::TComponent
{
	typedef System::Classes::TComponent inherited;
	
private:
	TComLink* FComLink;
	TCustomComPort* FComPort;
	System::UnicodeString FStartString;
	System::UnicodeString FStopString;
	int FMaxBufferSize;
	int FSize;
	bool FIncludeStrings;
	bool FCaseInsensitive;
	bool FInPacket;
	System::UnicodeString FBuffer;
	TComStrEvent FOnPacket;
	TComStrEvent FOnDiscard;
	TCustPacketEvent FOnCustomStart;
	TCustPacketEvent FOnCustomStop;
	void __fastcall SetComPort(TCustomComPort* const Value);
	void __fastcall SetCaseInsensitive(const bool Value);
	void __fastcall SetSize(const int Value);
	void __fastcall SetStartString(const System::UnicodeString Value);
	void __fastcall SetStopString(const System::UnicodeString Value);
	void __fastcall RxBuf(System::TObject* Sender, const char * Buffer, int Count);
	void __fastcall CheckIncludeStrings(System::UnicodeString &Str);
	System::UnicodeString __fastcall Upper(const System::UnicodeString Str);
	void __fastcall EmptyBuffer(void);
	bool __fastcall ValidStop(void);
	
protected:
	virtual void __fastcall Notification(System::Classes::TComponent* AComponent, System::Classes::TOperation Operation);
	DYNAMIC void __fastcall DoDiscard(const System::UnicodeString Str);
	DYNAMIC void __fastcall DoPacket(const System::UnicodeString Str);
	DYNAMIC void __fastcall DoCustomStart(const System::UnicodeString Str, int &Pos);
	DYNAMIC void __fastcall DoCustomStop(const System::UnicodeString Str, int &Pos);
	virtual void __fastcall HandleBuffer(void);
	__property System::UnicodeString Buffer = {read=FBuffer, write=FBuffer};
	
public:
	__fastcall virtual TComDataPacket(System::Classes::TComponent* AOwner);
	__fastcall virtual ~TComDataPacket(void);
	void __fastcall AddData(const System::UnicodeString Str);
	
__published:
	__property TCustomComPort* ComPort = {read=FComPort, write=SetComPort};
	__property bool CaseInsensitive = {read=FCaseInsensitive, write=SetCaseInsensitive, default=0};
	__property bool IncludeStrings = {read=FIncludeStrings, write=FIncludeStrings, default=0};
	__property int MaxBufferSize = {read=FMaxBufferSize, write=FMaxBufferSize, default=1024};
	__property System::UnicodeString StartString = {read=FStartString, write=SetStartString};
	__property System::UnicodeString StopString = {read=FStopString, write=SetStopString};
	__property int Size = {read=FSize, write=SetSize, default=0};
	__property TComStrEvent OnDiscard = {read=FOnDiscard, write=FOnDiscard};
	__property TComStrEvent OnPacket = {read=FOnPacket, write=FOnPacket};
	__property TCustPacketEvent OnCustomStart = {read=FOnCustomStart, write=FOnCustomStart};
	__property TCustPacketEvent OnCustomStop = {read=FOnCustomStop, write=FOnCustomStop};
};


class DELPHICLASS TComStream;
#pragma pack(push,4)
class PASCALIMPLEMENTATION TComStream : public System::Classes::TStream
{
	typedef System::Classes::TStream inherited;
	
private:
	TCustomComPort* FComPort;
	
public:
	__fastcall TComStream(TCustomComPort* AComPort);
	virtual int __fastcall Read(void *Buffer, int Count)/* overload */;
	virtual int __fastcall Write(const void *Buffer, int Count)/* overload */;
	virtual int __fastcall Seek(int Offset, System::Word Origin)/* overload */;
public:
	/* TObject.Destroy */ inline __fastcall virtual ~TComStream(void) { }
	
/* Hoisted overloads: */
	
public:
	inline int __fastcall  Read(System::DynamicArray<System::Byte> Buffer, int Offset, int Count){ return System::Classes::TStream::Read(Buffer, Offset, Count); }
	inline int __fastcall  Read(System::DynamicArray<System::Byte> &Buffer, int Count){ return System::Classes::TStream::Read(Buffer, Count); }
	inline int __fastcall  Write(const System::DynamicArray<System::Byte> Buffer, int Offset, int Count){ return System::Classes::TStream::Write(Buffer, Offset, Count); }
	inline int __fastcall  Write(const System::DynamicArray<System::Byte> Buffer, int Count){ return System::Classes::TStream::Write(Buffer, Count); }
	inline __int64 __fastcall  Seek(const __int64 Offset, System::Classes::TSeekOrigin Origin){ return System::Classes::TStream::Seek(Offset, Origin); }
	
};

#pragma pack(pop)

class DELPHICLASS EComPort;
#pragma pack(push,4)
class PASCALIMPLEMENTATION EComPort : public System::Sysutils::Exception
{
	typedef System::Sysutils::Exception inherited;
	
public:
	System::Byte FCode;
	__fastcall EComPort(const System::UnicodeString Msg)/* overload */;
	__fastcall EComPort(System::UnicodeString port, System::Byte ACode)/* overload */;
	__property System::Byte Code = {read=FCode, write=FCode, nodefault};
public:
	/* Exception.CreateFmt */ inline __fastcall EComPort(const System::UnicodeString Msg, System::TVarRec const *Args, const int Args_Size) : System::Sysutils::Exception(Msg, Args, Args_Size) { }
	/* Exception.CreateRes */ inline __fastcall EComPort(NativeUInt Ident)/* overload */ : System::Sysutils::Exception(Ident) { }
	/* Exception.CreateRes */ inline __fastcall EComPort(System::PResStringRec ResStringRec)/* overload */ : System::Sysutils::Exception(ResStringRec) { }
	/* Exception.CreateResFmt */ inline __fastcall EComPort(NativeUInt Ident, System::TVarRec const *Args, const int Args_Size)/* overload */ : System::Sysutils::Exception(Ident, Args, Args_Size) { }
	/* Exception.CreateResFmt */ inline __fastcall EComPort(System::PResStringRec ResStringRec, System::TVarRec const *Args, const int Args_Size)/* overload */ : System::Sysutils::Exception(ResStringRec, Args, Args_Size) { }
	/* Exception.CreateHelp */ inline __fastcall EComPort(const System::UnicodeString Msg, int AHelpContext) : System::Sysutils::Exception(Msg, AHelpContext) { }
	/* Exception.CreateFmtHelp */ inline __fastcall EComPort(const System::UnicodeString Msg, System::TVarRec const *Args, const int Args_Size, int AHelpContext) : System::Sysutils::Exception(Msg, Args, Args_Size, AHelpContext) { }
	/* Exception.CreateResHelp */ inline __fastcall EComPort(NativeUInt Ident, int AHelpContext)/* overload */ : System::Sysutils::Exception(Ident, AHelpContext) { }
	/* Exception.CreateResHelp */ inline __fastcall EComPort(System::PResStringRec ResStringRec, int AHelpContext)/* overload */ : System::Sysutils::Exception(ResStringRec, AHelpContext) { }
	/* Exception.CreateResFmtHelp */ inline __fastcall EComPort(System::PResStringRec ResStringRec, System::TVarRec const *Args, const int Args_Size, int AHelpContext)/* overload */ : System::Sysutils::Exception(ResStringRec, Args, Args_Size, AHelpContext) { }
	/* Exception.CreateResFmtHelp */ inline __fastcall EComPort(NativeUInt Ident, System::TVarRec const *Args, const int Args_Size, int AHelpContext)/* overload */ : System::Sysutils::Exception(Ident, Args, Args_Size, AHelpContext) { }
	/* Exception.Destroy */ inline __fastcall virtual ~EComPort(void) { }
	
};

#pragma pack(pop)

class DELPHICLASS EComPortExt;
#pragma pack(push,4)
class PASCALIMPLEMENTATION EComPortExt : public EComPort
{
	typedef EComPort inherited;
	
private:
	int FWinCode;
	
public:
	__fastcall EComPortExt(System::UnicodeString port, System::Byte ACode, int AWinCode);
	__property int WinCode = {read=FWinCode, write=FWinCode, nodefault};
public:
	/* Exception.CreateFmt */ inline __fastcall EComPortExt(const System::UnicodeString Msg, System::TVarRec const *Args, const int Args_Size) : EComPort(Msg, Args, Args_Size) { }
	/* Exception.CreateRes */ inline __fastcall EComPortExt(NativeUInt Ident)/* overload */ : EComPort(Ident) { }
	/* Exception.CreateRes */ inline __fastcall EComPortExt(System::PResStringRec ResStringRec)/* overload */ : EComPort(ResStringRec) { }
	/* Exception.CreateResFmt */ inline __fastcall EComPortExt(NativeUInt Ident, System::TVarRec const *Args, const int Args_Size)/* overload */ : EComPort(Ident, Args, Args_Size) { }
	/* Exception.CreateResFmt */ inline __fastcall EComPortExt(System::PResStringRec ResStringRec, System::TVarRec const *Args, const int Args_Size)/* overload */ : EComPort(ResStringRec, Args, Args_Size) { }
	/* Exception.CreateHelp */ inline __fastcall EComPortExt(const System::UnicodeString Msg, int AHelpContext) : EComPort(Msg, AHelpContext) { }
	/* Exception.CreateFmtHelp */ inline __fastcall EComPortExt(const System::UnicodeString Msg, System::TVarRec const *Args, const int Args_Size, int AHelpContext) : EComPort(Msg, Args, Args_Size, AHelpContext) { }
	/* Exception.CreateResHelp */ inline __fastcall EComPortExt(NativeUInt Ident, int AHelpContext)/* overload */ : EComPort(Ident, AHelpContext) { }
	/* Exception.CreateResHelp */ inline __fastcall EComPortExt(System::PResStringRec ResStringRec, int AHelpContext)/* overload */ : EComPort(ResStringRec, AHelpContext) { }
	/* Exception.CreateResFmtHelp */ inline __fastcall EComPortExt(System::PResStringRec ResStringRec, System::TVarRec const *Args, const int Args_Size, int AHelpContext)/* overload */ : EComPort(ResStringRec, Args, Args_Size, AHelpContext) { }
	/* Exception.CreateResFmtHelp */ inline __fastcall EComPortExt(NativeUInt Ident, System::TVarRec const *Args, const int Args_Size, int AHelpContext)/* overload */ : EComPort(Ident, Args, Args_Size, AHelpContext) { }
	/* Exception.Destroy */ inline __fastcall virtual ~EComPortExt(void) { }
	
};

#pragma pack(pop)

//-- var, const, procedure ---------------------------------------------------
static const int WaitInfinite = int(-1);
static const System::Int8 CError_OpenFailed = System::Int8(0x1);
static const System::Int8 CError_WriteFailed = System::Int8(0x2);
static const System::Int8 CError_ReadFailed = System::Int8(0x3);
static const System::Int8 CError_InvalidAsync = System::Int8(0x4);
static const System::Int8 CError_PurgeFailed = System::Int8(0x5);
static const System::Int8 CError_AsyncCheck = System::Int8(0x6);
static const System::Int8 CError_SetStateFailed = System::Int8(0x7);
static const System::Int8 CError_TimeoutsFailed = System::Int8(0x8);
static const System::Int8 CError_SetupComFailed = System::Int8(0x9);
static const System::Int8 CError_ClearComFailed = System::Int8(0xa);
static const System::Int8 CError_ModemStatFailed = System::Int8(0xb);
static const System::Int8 CError_EscapeComFailed = System::Int8(0xc);
static const System::Int8 CError_TransmitFailed = System::Int8(0xd);
static const System::Int8 CError_ConnChangeProp = System::Int8(0xe);
static const System::Int8 CError_EnumPortsFailed = System::Int8(0xf);
static const System::Int8 CError_StoreFailed = System::Int8(0x10);
static const System::Int8 CError_LoadFailed = System::Int8(0x11);
static const System::Int8 CError_RegFailed = System::Int8(0x12);
static const System::Int8 CError_LedStateFailed = System::Int8(0x13);
static const System::Int8 CError_ThreadCreated = System::Int8(0x14);
static const System::Int8 CError_WaitFailed = System::Int8(0x15);
static const System::Int8 CError_HasLink = System::Int8(0x16);
static const System::Int8 CError_RegError = System::Int8(0x17);
static const System::Int8 CError_UNDEFINED = System::Int8(0x0);
extern PACKAGE System::UnicodeString __fastcall ComErrorMessage(int index);
extern PACKAGE void __fastcall CportInitAsync(Cporttypes::PCPortAsync &AsyncPtr);
extern PACKAGE void __fastcall CportDoneAsync(Cporttypes::PCPortAsync &AsyncPtr);
extern PACKAGE void __fastcall EnumComPorts(System::Classes::TStrings* Ports);
extern PACKAGE Cporttypes::TBaudRate __fastcall StrToBaudRate(System::UnicodeString Str);
extern PACKAGE Cporttypes::TStopBits __fastcall StrToStopBits(System::UnicodeString Str);
extern PACKAGE Cporttypes::TDataBits __fastcall StrToDataBits(System::UnicodeString Str);
extern PACKAGE Cporttypes::TParityBits __fastcall StrToParity(System::UnicodeString Str);
extern PACKAGE Cporttypes::TFlowControl __fastcall StrToFlowControl(System::UnicodeString Str);
extern PACKAGE System::UnicodeString __fastcall BaudRateToStr(Cporttypes::TBaudRate BaudRate);
extern PACKAGE int __fastcall BaudRateToInt(Cporttypes::TBaudRate BaudRate);
extern PACKAGE System::UnicodeString __fastcall StopBitsToStr(Cporttypes::TStopBits StopBits);
extern PACKAGE System::UnicodeString __fastcall DataBitsToStr(Cporttypes::TDataBits DataBits);
extern PACKAGE System::UnicodeString __fastcall ParityToStr(Cporttypes::TParityBits Parity);
extern PACKAGE System::UnicodeString __fastcall FlowControlToStr(Cporttypes::TFlowControl FlowControl);
}	/* namespace Cport */
#if !defined(DELPHIHEADER_NO_IMPLICIT_NAMESPACE_USE) && !defined(NO_USING_NAMESPACE_CPORT)
using namespace Cport;
#endif
#pragma pack(pop)
#pragma option pop

#pragma delphiheader end.
//-- end unit ----------------------------------------------------------------
#endif	// CportHPP
