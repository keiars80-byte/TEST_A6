// CodeGear C++Builder
// Copyright (c) 1995, 2012 by Embarcadero Technologies, Inc.
// All rights reserved

// (DO NOT EDIT: machine generated header) 'uComm.pas' rev: 24.00 (Win32)

#ifndef UcommHPP
#define UcommHPP

#pragma delphiheader begin
#pragma option push
#pragma option -w-      // All warnings off
#pragma option -Vx      // Zero-length empty class member 
#pragma pack(push,8)
#include <System.hpp>	// Pascal unit
#include <SysInit.hpp>	// Pascal unit
#include <Winapi.Windows.hpp>	// Pascal unit
#include <Winapi.WinSock.hpp>	// Pascal unit
#include <System.SysUtils.hpp>	// Pascal unit
#include <System.Classes.hpp>	// Pascal unit
#include <Winapi.Messages.hpp>	// Pascal unit
#include <Vcl.Forms.hpp>	// Pascal unit

//-- user supplied -----------------------------------------------------------

namespace Ucomm
{
//-- type declarations -------------------------------------------------------
enum TSocketState : unsigned char { ssNotStarted, ssClosed, ssConnected, ssListening, ssOpen };

typedef void __fastcall (__closure *TOnError)(System::TObject* Sender, int Error, System::AnsiString Msg);

typedef void __fastcall (__closure *TOnData)(System::TObject* Sender, NativeInt Socket);

typedef void __fastcall (__closure *TOnAccept)(System::TObject* Sender, NativeInt Socket);

typedef void __fastcall (__closure *TOnConnect)(System::TObject* Sender, NativeInt Socket);

typedef void __fastcall (__closure *TOnClose)(System::TObject* Sender, NativeInt Socket);

typedef System::StaticArray<System::Byte, 1024> TReadBuffer;

class DELPHICLASS TpsmTminClientList;
#pragma pack(push,4)
class PASCALIMPLEMENTATION TpsmTminClientList : public System::TObject
{
	typedef System::TObject inherited;
	
public:
	NativeInt operator[](int Index) { return Sockets[Index]; }
	
private:
	System::Classes::TList* FSockets;
	
protected:
	NativeInt __fastcall GetSockets(int Index);
	int __fastcall GetCount(void);
	
public:
	__fastcall TpsmTminClientList(void);
	__fastcall virtual ~TpsmTminClientList(void);
	bool __fastcall Add(NativeInt Socket);
	void __fastcall Delete(NativeInt Socket);
	void __fastcall Clear(void);
	int __fastcall IndexOf(NativeInt Socket);
	__property NativeInt Sockets[int Index] = {read=GetSockets/*, default*/};
	__property int Count = {read=GetCount, nodefault};
};

#pragma pack(pop)

class DELPHICLASS TpsmTminCustomWSocket;
class PASCALIMPLEMENTATION TpsmTminCustomWSocket : public System::Classes::TComponent
{
	typedef System::Classes::TComponent inherited;
	
private:
	System::AnsiString FVersion;
	System::AnsiString FDescription;
	System::AnsiString FSystemStatus;
	int FMaxSockets;
	int FMaxUDPSize;
	int FProtocol;
	int FType;
	TReadBuffer FReadBuffer;
	NativeInt FLocalSocket;
	TSocketState FSocketState;
	int FLastError;
	TOnError FOnError;
	
protected:
	void __fastcall SocketError(int Error);
	System::AnsiString __fastcall LastErrorDesc(void);
	System::AnsiString __fastcall GetLocalHostAddress(void);
	System::AnsiString __fastcall GetLocalHostName(void);
	void __fastcall SocketClose(NativeInt &Socket, HWND Handle);
	int __fastcall SocketQueueSize(NativeInt Socket);
	void __fastcall SocketWrite(NativeInt Socket, int Flag, System::AnsiString Data);
	System::AnsiString __fastcall SocketRead(NativeInt Socket, int Flag);
	int __fastcall SocketWriteBuffer(NativeInt Socket, void * Buffer, int Size, int Flag);
	int __fastcall SocketReadBuffer(NativeInt Socket, void * Buffer, int Size, int Flag);
	void __fastcall SocketWriteTo(NativeInt Socket, int Flag, System::AnsiString Data, sockaddr_in &SockAddrIn);
	System::AnsiString __fastcall SocketReadFrom(NativeInt Socket, int Flag, sockaddr_in &SockAddrIn);
	int __fastcall SocketWriteBufferTo(NativeInt Socket, void * Buffer, int Size, int Flag, sockaddr_in &SockAddrIn);
	int __fastcall SocketReadBufferFrom(NativeInt Socket, void * Buffer, int Size, int Flag, sockaddr_in &SockAddrIn);
	
public:
	__fastcall virtual TpsmTminCustomWSocket(System::Classes::TComponent* AOwner);
	__fastcall virtual ~TpsmTminCustomWSocket(void);
	bool __fastcall GetSockAddrIn(System::AnsiString Host, System::AnsiString Port, sockaddr_in &SockAddrIn);
	bool __fastcall GetAnySockAddrIn(System::AnsiString Port, sockaddr_in &SockAddrIn);
	bool __fastcall GetBroadcastSockAddrIn(System::AnsiString Port, sockaddr_in &SockAddrIn);
	System::AnsiString __fastcall SockAddrInToName(const sockaddr_in &SockAddrIn);
	System::AnsiString __fastcall SockAddrInToAddress(const sockaddr_in &SockAddrIn);
	System::AnsiString __fastcall SockAddrInToPort(const sockaddr_in &SockAddrIn);
	System::AnsiString __fastcall SocketToName(NativeInt Socket);
	System::AnsiString __fastcall SocketToAddress(NativeInt Socket);
	System::AnsiString __fastcall SocketToPort(NativeInt Socket);
	System::AnsiString __fastcall PeerToName(NativeInt Socket);
	System::AnsiString __fastcall PeerToAddress(NativeInt Socket);
	System::AnsiString __fastcall PeerToPort(NativeInt Socket);
	__property System::AnsiString Version = {read=FVersion};
	__property System::AnsiString Description = {read=FDescription};
	__property System::AnsiString SystemStatus = {read=FSystemStatus};
	__property int MaxSockets = {read=FMaxSockets, nodefault};
	__property int MaxUDPSize = {read=FMaxUDPSize, nodefault};
	__property NativeInt LocalSocket = {read=FLocalSocket, nodefault};
	__property TSocketState SocketState = {read=FSocketState, nodefault};
	__property int LastError = {read=FLastError, nodefault};
	__property System::AnsiString LocalHostAddress = {read=GetLocalHostAddress};
	__property System::AnsiString LocalHostName = {read=GetLocalHostName};
	
__published:
	__property TOnError OnError = {read=FOnError, write=FOnError};
};


class DELPHICLASS TpsmTminTCPClient;
class PASCALIMPLEMENTATION TpsmTminTCPClient : public TpsmTminCustomWSocket
{
	typedef TpsmTminCustomWSocket inherited;
	
private:
	HWND FHandle;
	System::AnsiString FHost;
	System::AnsiString FPort;
	TOnData FOnData;
	TOnConnect FOnConnect;
	TOnClose FOnClose;
	
protected:
	void __fastcall WndProc(Winapi::Messages::TMessage &AMsg);
	void __fastcall OpenConnection(NativeInt Socket, System::Word Error);
	void __fastcall IncommingData(NativeInt Socket, System::Word Error);
	void __fastcall CloseConnection(NativeInt Socket, System::Word Error);
	System::AnsiString __fastcall GetPeerAddress(void);
	System::AnsiString __fastcall GetPeerPort(void);
	
public:
	__fastcall virtual TpsmTminTCPClient(System::Classes::TComponent* AOwner);
	__fastcall virtual ~TpsmTminTCPClient(void);
	void __fastcall Open(void);
	void __fastcall Close(void);
	System::AnsiString __fastcall Peek(void);
	void __fastcall Write(System::AnsiString Data);
	System::AnsiString __fastcall Read(void);
	int __fastcall WriteBuffer(void * Buffer, int Size);
	int __fastcall ReadBuffer(void * Buffer, int Size);
	__property HWND Handle = {read=FHandle, nodefault};
	__property System::AnsiString PeerAddress = {read=GetPeerAddress};
	__property System::AnsiString PeerPort = {read=GetPeerPort};
	
__published:
	__property System::AnsiString Host = {read=FHost, write=FHost};
	__property System::AnsiString Port = {read=FPort, write=FPort};
	__property TOnData OnData = {read=FOnData, write=FOnData};
	__property TOnConnect OnConnect = {read=FOnConnect, write=FOnConnect};
	__property TOnClose OnClose = {read=FOnClose, write=FOnClose};
};


class DELPHICLASS TpsmTminTCPServer;
class PASCALIMPLEMENTATION TpsmTminTCPServer : public TpsmTminCustomWSocket
{
	typedef TpsmTminCustomWSocket inherited;
	
private:
	HWND FHandle;
	System::AnsiString FPort;
	TOnData FOnData;
	TOnAccept FOnAccept;
	TOnClose FOnClose;
	TpsmTminClientList* FClients;
	
protected:
	void __fastcall WndProc(Winapi::Messages::TMessage &AMsg);
	void __fastcall OpenConnection(NativeInt Socket, System::Word Error);
	void __fastcall IncommingData(NativeInt Socket, System::Word Error);
	void __fastcall CloseConnection(NativeInt Socket, System::Word Error);
	
public:
	__fastcall virtual TpsmTminTCPServer(System::Classes::TComponent* AOwner);
	__fastcall virtual ~TpsmTminTCPServer(void);
	void __fastcall Open(void);
	void __fastcall Close(void);
	System::AnsiString __fastcall Peek(NativeInt Socket);
	void __fastcall Write(NativeInt Socket, System::AnsiString Data);
	System::AnsiString __fastcall Read(NativeInt Socket);
	int __fastcall WriteBuffer(NativeInt Socket, void * Buffer, int Size);
	int __fastcall ReadBuffer(NativeInt Socket, void * Buffer, int Size);
	void __fastcall Disconnect(NativeInt Socket);
	__property HWND Handle = {read=FHandle, nodefault};
	__property TpsmTminClientList* Clients = {read=FClients};
	
__published:
	__property System::AnsiString Port = {read=FPort, write=FPort};
	__property TOnData OnData = {read=FOnData, write=FOnData};
	__property TOnAccept OnAccept = {read=FOnAccept, write=FOnAccept};
	__property TOnClose OnClose = {read=FOnClose, write=FOnClose};
};


class DELPHICLASS TpsmTminUDPClient;
class PASCALIMPLEMENTATION TpsmTminUDPClient : public TpsmTminCustomWSocket
{
	typedef TpsmTminCustomWSocket inherited;
	
private:
	HWND FHandle;
	System::AnsiString FHost;
	System::AnsiString FPort;
	TOnData FOnData;
	
protected:
	void __fastcall WndProc(Winapi::Messages::TMessage &AMsg);
	void __fastcall IncommingData(NativeInt Socket, System::Word Error);
	System::AnsiString __fastcall GetPeerAddress(void);
	System::AnsiString __fastcall GetPeerPort(void);
	
public:
	__fastcall virtual TpsmTminUDPClient(System::Classes::TComponent* AOwner);
	__fastcall virtual ~TpsmTminUDPClient(void);
	void __fastcall Open(void);
	void __fastcall Close(void);
	System::AnsiString __fastcall Peek(void);
	void __fastcall Write(System::AnsiString Data);
	System::AnsiString __fastcall Read(void);
	int __fastcall WriteBuffer(void * Buffer, int Size);
	int __fastcall ReadBuffer(void * Buffer, int Size);
	__property HWND Handle = {read=FHandle, nodefault};
	__property System::AnsiString PeerAddress = {read=GetPeerAddress};
	__property System::AnsiString PeerPort = {read=GetPeerPort};
	
__published:
	__property System::AnsiString Host = {read=FHost, write=FHost};
	__property System::AnsiString Port = {read=FPort, write=FPort};
	__property TOnData OnData = {read=FOnData, write=FOnData};
};


class DELPHICLASS TpsmTminUDPServer;
class PASCALIMPLEMENTATION TpsmTminUDPServer : public TpsmTminCustomWSocket
{
	typedef TpsmTminCustomWSocket inherited;
	
private:
	HWND FHandle;
	System::AnsiString FPort;
	TOnData FOnData;
	
protected:
	void __fastcall WndProc(Winapi::Messages::TMessage &AMsg);
	void __fastcall IncommingData(NativeInt Socket, System::Word Error);
	
public:
	__fastcall virtual TpsmTminUDPServer(System::Classes::TComponent* AOwner);
	__fastcall virtual ~TpsmTminUDPServer(void);
	void __fastcall Open(void);
	void __fastcall Close(void);
	System::AnsiString __fastcall Peek(NativeInt Socket, sockaddr_in &SockAddrIn);
	void __fastcall Write(NativeInt Socket, System::AnsiString Data, sockaddr_in &SockAddrIn);
	System::AnsiString __fastcall Read(NativeInt Socket, sockaddr_in &SockAddrIn);
	int __fastcall WriteBuffer(NativeInt Socket, void * Buffer, int Size, sockaddr_in &SockAddrIn);
	int __fastcall ReadBuffer(NativeInt Socket, void * Buffer, int Size, sockaddr_in &SockAddrIn);
	__property HWND Handle = {read=FHandle, nodefault};
	
__published:
	__property System::AnsiString Port = {read=FPort, write=FPort};
	__property TOnData OnData = {read=FOnData, write=FOnData};
};


//-- var, const, procedure ---------------------------------------------------
static const System::Word WM_ASYNCSELECT = System::Word(0x401);
static const System::Word READ_BUFFER_SIZE = System::Word(0x400);
static const System::Int8 MAX_LOOP = System::Int8(0x64);
extern PACKAGE void __fastcall Register(void);
}	/* namespace Ucomm */
#if !defined(DELPHIHEADER_NO_IMPLICIT_NAMESPACE_USE) && !defined(NO_USING_NAMESPACE_UCOMM)
using namespace Ucomm;
#endif
#pragma pack(pop)
#pragma option pop

#pragma delphiheader end.
//-- end unit ----------------------------------------------------------------
#endif	// UcommHPP
