//---------------------------------------------------------------------------

#include <vcl.h>

#pragma hdrstop

#include "clsRS232.h"

#include "uLogCommon.h"
#include "uHWCommon.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TRS232Object::TRS232Object(AnsiString PortName)
{
	AnsiString tmpLog = "";

	Port_Name    = PortName;              // COM PORT 오픈정보 항목

	CSection     = new TCriticalSection();
	RS232_MsgCtl = new TRS232_MsgCtl();
	Init_COM_Msg(); 					// Initialize COM_Msg
	CPort = NULL;

	m_Connected	  = false;             // RS-232 Connection Status
	m_Send_Enable = true;              // RS-232 송신 가능 상태 ( 송신시 Enabled = false, 수신시 Enabled = true )

	m_ReceiveMsg = "";					// 응답 Message 저장 Buffer

	m_Send_Time  = Now();               // 송신 Time
	m_Reply_Time = Now();	            	// 응답 시간(송신한 시간으로 부터 응답하는데 까지 걸리는 시간)

	IONIZERSTATE_1 = 0;
	IONIZERSTATE_2 = 0;
}
//---------------------------------------------------------------------------

__fastcall TRS232Object::~TRS232Object()
{
	Init_COM_Msg(); 					// Initialize COM_Msg
	
	if( CSection ) delete CSection;

	if ( CPort != NULL )
	{
		Close_Port();
	}
	
	if( RS232_MsgCtl) delete RS232_MsgCtl;
}
//---------------------------------------------------------------------------

void TRS232Object::ReadPortInfo()
{
	AnsiString Path = "", tmpStr = "", FileName = "Serial.ini";
	TIniFile *IniFile;

	Path = ExtractFilePath(ParamStr(0)) + "\\Ini\\RS_Comm\\" + FileName;

	if( FileExists(Path) == false )
	{
		tmpStr = FileName + " file not found.";
		LogEqp->AddLog( tmpStr );
		MessageDlg(tmpStr, mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	IniFile = new TIniFile(Path);

	Port            = IniFile->ReadString  ( Port_Name, "Port"   	      , "COM1" 	    );
	BaudRate	   	= IniFile->ReadString  ( Port_Name, "BaudRate"   	  , "9600" 	    );
	Parity      	= IniFile->ReadString  ( Port_Name, "Parity"     	  , "None" 	    );
	DataBits    	= IniFile->ReadString  ( Port_Name, "DataBits"   	  , "8"	  	    );
	StopBits    	= IniFile->ReadString  ( Port_Name, "StopBits"   	  , "1"	  	    );
	FlowControl		= IniFile->ReadString  ( Port_Name, "FlowControl"	  , "rtsToggle" );

	Default_TimeOut	= IniFile->ReadInteger ( Port_Name, "TimeOut"  	  	  , 1 	        );
	Default_Delay 	= IniFile->ReadInteger ( Port_Name, "Delay_Time" 	  , 100   	    );

	TimeOut    = Default_TimeOut;
	Delay_Time = Default_Delay;

	delete IniFile;

	LogEqp->AddLog( "Read Port Information : { " + Port + " : " + Port_Name + " } ");
}

bool __fastcall TRS232Object::Open_Port()
{
	try
	{
		ReadPortInfo();          			// 포트정보 Read

		CPort = new TComPort(NULL);         // Comport 객체 생성

	    assert(CPort);

		CPort->OnRxChar     = On_CPortRxChar;

		CPort->Port         = Port;
		CPort->BaudRate     = StrToBaudRate ( BaudRate );
		CPort->Parity->Bits = StrToParity   ( Parity   );
		CPort->DataBits     = StrToDataBits ( DataBits );
		CPort->StopBits     = StrToStopBits ( StopBits );

		if( FlowControl == "rtsToggle" )
		{
			CPort->FlowControl->ControlRTS = rtsToggle;
		}
		else if( FlowControl == "rtsHandshake" )
		{
			CPort->FlowControl->ControlRTS = rtsHandshake;
		}
    	else if( FlowControl == "rtsEnable")
    	{
    		CPort->FlowControl->ControlRTS  = rtsEnable;
    	}		
		else if( FlowControl == "rtsDisable")
		{
			CPort->FlowControl->ControlRTS  = rtsDisable;
		}

		CPort->Open();

		if( CPort->Connected == true )
		{
			m_Connected = true;
			LogEqp->AddLog( "COMPORT OPEN : { " + Port + " : " + Port_Name + " } SUCCESS" );
			return m_Connected;
		}
	}
	catch(Exception &e)
	{
		AnsiString tmpStr = "";

		m_Connected = false;

		tmpStr = "Exception Error - TRS232Object::Open_Port() : " + e.Message;
		LogException->AddLog( tmpStr );
		tmpStr = "[ERROR] COMPORT OPEN : { " + Port + " : " + Port_Name + " } FAIL";
		LogEqp->AddLog( tmpStr );
		MessageDlg(tmpStr, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return m_Connected;
	}
	return m_Connected;
}

void __fastcall TRS232Object::Close_Port()
{
	try
	{
		if( CPort != NULL )
		{
			if( CPort->Connected == true )
			{
				CPort->Close();
            }
			delete CPort;
			CPort = NULL;
			m_Connected = false;
			LogEqp->AddLog( "COMPORT CLOSE : { " + Port + " : " + Port_Name + " } SUCCESS" );
		}
	}
	catch(Exception &e)
	{
		AnsiString tmpStr = "";

		tmpStr = "Exception Error - TRS232Object::Close_Port() : " + e.Message;
		LogException->AddLog( tmpStr );
		tmpStr = "[ERROR] COMPORT CLOSE : { " + Port + " : " + Port_Name + " } FAIL";
		LogEqp->AddLog( tmpStr );
		MessageDlg(tmpStr, mtWarning, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TRS232Object::On_CPortRxChar(TObject *Sender, int Count)
{
	AnsiString tmpStr = "";

	try
	{
		bool  CommOK = false;

		CPort->ReadStr(tmpStr, Count);

		m_ReceiveMsg += tmpStr;

		if( m_ReceiveMsg.IsEmpty() == false )
		{
			CommOK = RS232_MsgCtl->ReceiveMsg(&s_COMM_DATA, m_ReceiveMsg);

	    	if( CommOK == stsGood ) Set_CommOK(true);
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog( "[Exception] " + Port + " : " + Port_Name
									  + "::On_CPortRxChar() : " + e.Message );
		LogException->AddLog( "[Exception] " + Port + " : " + Port_Name
									  + "::On_CPortRxChar() - Message : " + m_ReceiveMsg );
	}
}
//---------------------------------------------------------------------------

//**************************************************************************//
//************* Message 저장을 위한 Dynamic Array 관련 함수 ****************//
// Message List 초기화
void __fastcall TRS232Object::Init_COM_Msg()
{
	try
	{
		CSection->Acquire();

		s_COMM_DATA.Msg  	 = "";  	// Clear
		s_COMM_DATA.DevName  = "";  	// Clear
		s_COMM_DATA.CmdName	 = "";		// Clear
		s_COMM_DATA.Priority = pLow;    // Clear
		s_COMM_DATA.ReplyMsg = false;   // Clear
		s_COMM_DATA.Address	 = 0;   	// Clear
		s_COMM_DATA.Channel	 = 0;   	// Clear
		s_COMM_DATA.TimeOut	 = 0;   	// Clear
		s_COMM_DATA.Delay	 = 0;   	// Clear

		for( int i = 0; i < DATA_Array.Length; i++ )
		{
			DATA_Array[i].Msg  	 	= "";
			DATA_Array[i].DevName 	= "";
			DATA_Array[i].CmdName   = "";
			DATA_Array[i].Priority  = pLow;
			DATA_Array[i].ReplyMsg 	= false;
			DATA_Array[i].Address 	= 0;
			DATA_Array[i].Channel 	= 0;
			DATA_Array[i].Value     = 0;
			DATA_Array[i].TimeOut   = 0;
			DATA_Array[i].Delay     = 0;
		}

		DATA_Array.Length = 0;
	}
	__finally
	{
		CSection->Release();
	}
}
//---------------------------------------------------------------------------

// Message List에서 Message 전달 ( 전달된 Message는 제거됨 )
void __fastcall TRS232Object::Get_COM_Msg(S_COMM_DATA *Data)
{
	try
	{
		CSection->Acquire();

		if( DATA_Array.Length > 0 )
		{
			Data->Msg      = DATA_Array[0].Msg;
			Data->DevName  = DATA_Array[0].DevName;
			Data->CmdName  = DATA_Array[0].CmdName;
			Data->Priority = DATA_Array[0].Priority;
			Data->ReplyMsg = DATA_Array[0].ReplyMsg;
			Data->Address  = DATA_Array[0].Address;
			Data->Channel  = DATA_Array[0].Channel;
			Data->Value    = DATA_Array[0].Value;
			Data->TimeOut  = DATA_Array[0].TimeOut;
			Data->Delay    = DATA_Array[0].Delay;

			DATA_Array     = DATA_Array.CopyRange(1, DATA_Array.Length - 1);
		}
	}
	__finally
	{
		CSection->Release();
	}
}
//---------------------------------------------------------------------------

// Message List에 Message 추가
void __fastcall TRS232Object::Add_COM_Msg(S_COMM_DATA *Data)
{
	try
	{
		CSection->Acquire();

		RS232_MsgCtl->GetMsg(Data);

		bool Higher = false;

		int Index = 0;
		int tmpIndex = 0;

		if( DATA_Array.Length < 1 )
		{
			DATA_Array.Length += 1;
			DATA_Array[DATA_Array.Length - 1].Msg 	   = Data->Msg;
			DATA_Array[DATA_Array.Length - 1].DevName  = Data->DevName;
			DATA_Array[DATA_Array.Length - 1].CmdName  = Data->CmdName;
			DATA_Array[DATA_Array.Length - 1].Priority = Data->Priority;
			DATA_Array[DATA_Array.Length - 1].ReplyMsg = Data->ReplyMsg;
			DATA_Array[DATA_Array.Length - 1].Address  = Data->Address;
			DATA_Array[DATA_Array.Length - 1].Channel  = Data->Channel;
			DATA_Array[DATA_Array.Length - 1].Value    = Data->Value;
			DATA_Array[DATA_Array.Length - 1].TimeOut  = Data->TimeOut;
			DATA_Array[DATA_Array.Length - 1].Delay    = Data->Delay;
		}
		else
		{
			DATA_Array.Length += 1;
        }

		while( Index < DATA_Array.Length - 1 && Data->Priority != pLow )
		{
			if( DATA_Array[Index].Priority < Data->Priority )
			{
				Higher = true;

				tmpDATA_Array =  DATA_Array.CopyRange(Index, DATA_Array.Length - (Index+1));
				DATA_Array    =  DATA_Array.CopyRange(0, DATA_Array.Length - 1);

				DATA_Array.Length += 1;

				DATA_Array[Index].Msg 	   = Data->Msg;
				DATA_Array[Index].DevName  = Data->DevName;
				DATA_Array[Index].CmdName  = Data->CmdName;
				DATA_Array[Index].Priority = Data->Priority;
				DATA_Array[Index].ReplyMsg = Data->ReplyMsg;
				DATA_Array[Index].Address  = Data->Address;
				DATA_Array[Index].Channel  = Data->Channel;
				DATA_Array[Index].Value    = Data->Value;
				DATA_Array[Index].TimeOut  = Data->TimeOut;
				DATA_Array[Index].Delay    = Data->Delay;

				for( int i = Index+1; i < DATA_Array.Length; i++)
				{
					DATA_Array[i].Msg      = tmpDATA_Array[tmpIndex].Msg;
					DATA_Array[i].DevName  = tmpDATA_Array[tmpIndex].DevName;
					DATA_Array[i].CmdName  = tmpDATA_Array[tmpIndex].CmdName;
					DATA_Array[i].Priority = tmpDATA_Array[tmpIndex].Priority;
					DATA_Array[i].ReplyMsg = tmpDATA_Array[tmpIndex].ReplyMsg;
					DATA_Array[i].Address  = tmpDATA_Array[tmpIndex].Address;
					DATA_Array[i].Channel  = tmpDATA_Array[tmpIndex].Channel;
					DATA_Array[i].Value    = tmpDATA_Array[tmpIndex].Value;
					DATA_Array[i].TimeOut  = tmpDATA_Array[tmpIndex].TimeOut;
					DATA_Array[i].Delay    = tmpDATA_Array[tmpIndex].Delay;
					++tmpIndex;
				}

				break;
			}
			++Index;
			tmpIndex = 0;
		}

		if( Higher == false )
		{
			DATA_Array[DATA_Array.Length - 1].Msg 	   = Data->Msg;
			DATA_Array[DATA_Array.Length - 1].DevName  = Data->DevName;
			DATA_Array[DATA_Array.Length - 1].CmdName  = Data->CmdName;
			DATA_Array[DATA_Array.Length - 1].Priority = Data->Priority;
			DATA_Array[DATA_Array.Length - 1].ReplyMsg = Data->ReplyMsg;
			DATA_Array[DATA_Array.Length - 1].Address  = Data->Address;
			DATA_Array[DATA_Array.Length - 1].Channel  = Data->Channel;
			DATA_Array[DATA_Array.Length - 1].Value    = Data->Value;
			DATA_Array[DATA_Array.Length - 1].TimeOut  = Data->TimeOut;
			DATA_Array[DATA_Array.Length - 1].Delay    = Data->Delay;
		}
	}
	__finally
	{
		CSection->Release();
	}
}
//---------------------------------------------------------------------------

const int __fastcall TRS232Object::Get_COM_Msg_Count()
{
	int count = 0;

	try
	{
		CSection->Acquire();

		count = DATA_Array.Length;
	}
	__finally
	{
		CSection->Release();
	}
	return count;
}
//---------------------------------------------------------------------------
//**************************************************************************//
//**************************************************************************//

void __fastcall TRS232Object::Communicate()
{
	try
	{
		if( m_Connected == true )
		{
			if( m_Send_Enable )
			{
				Load_Msg();
			}
			else
			{
				TimeOut_Check();
			}
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog( "[Exception] " + Port + " : " + Port_Name
									  + "::Communicate() : " + e.Message );
	}
}
//---------------------------------------------------------------------------

void __fastcall TRS232Object::TimeOut_Check()
{
	double tmpTime = MilliSecondOfTheDay(Now() - m_Send_Time);

	if( tmpTime > TimeOut )
	{
		RS232_MsgCtl->Status[&s_COMM_DATA] = stsBad;

		//jeonjaehoon 20210927 : tmp
		if( s_COMM_DATA.DevName != "VSC108E" )
		{
			LogEqp->AddLog( "{ " + Port + " : " + s_COMM_DATA.DevName
						 + " } " + "(Addr:" + s_COMM_DATA.Address + ",Chan:"
						 + s_COMM_DATA.Channel + ",Cmd:" + s_COMM_DATA.CmdName + ") Communication Timeout - Recovery" );
        }

		if( s_COMM_DATA.DevName == "VSC108E" && s_COMM_DATA.Address == 1 )  IONIZERSTATE_1++;
		if( s_COMM_DATA.DevName == "VSC108E" && s_COMM_DATA.Address == 2 )  IONIZERSTATE_2++;

		Set_CommOK(false); // 통신 가능상태로 복구시키기위해
	}
}
//---------------------------------------------------------------------------

void __fastcall TRS232Object::Load_Msg()
{
	double tmpTime1 = MilliSecondOfTheDay(Now() - m_Reply_Time);
	double tmpTime2 = MilliSecondOfTheDay(Now() - m_Send_Time );
	
	if( tmpTime1 > Delay_Time && tmpTime2 > Delay_Time )
	{
		if( MsgCount > 0 ) 	    			// Message List에 송신할 Message가 있는경우
		{
			// 송신 Message Data를 읽어옴
			Get_COM_Msg(&s_COMM_DATA);

			Send_Msg();
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TRS232Object::Send_Msg()
{
	CSection->Acquire();
	try
	{
		m_ReceiveMsg   = "";          			// Message Buffer 초기화

		m_Send_Time    = Now();					// 보내는 시간 저장

		RS232_MsgCtl->Status[&s_COMM_DATA] = stsWaiting;

		if( s_COMM_DATA.TimeOut == 0 )
		{
			TimeOut = Default_TimeOut;
		}
		else
		{
			TimeOut = s_COMM_DATA.TimeOut;
		}

		if( s_COMM_DATA.Delay == 0 )
		{
			Delay_Time = Default_Delay;
		}
		else
		{
			Delay_Time = s_COMM_DATA.Delay;
		}

		if( HWCommon->TXRXLogEnable == true )
		{
			AnsiString tmpLog = "[TX] " + s_COMM_DATA.Msg;
//			LogSerialData->AddLog(tmpLog);
		}

		CPort->WriteStr(s_COMM_DATA.Msg);

		switch( s_COMM_DATA.ReplyMsg )
		{
			case true  : m_Send_Enable = false; break; // 응답 Message를 받거나 Timeout 처리 할때까지 송신 불가능 상태 만듦.
			case false : m_Send_Enable = true; Set_CommOK(true); break; // 응답 Message가 없는 Command 처리 : 응답 Message와 상관없으므로 바로 송신 가능상태 만듦.
		}
	}
	__finally
	{
		CSection->Release();
	}
}
//---------------------------------------------------------------------------

void __fastcall TRS232Object::Set_CommOK(bool OK)
{
	CSection->Acquire();
	try
	{
	    s_COMM_DATA.Msg  	 = "";  	// Clear
	    //s_COMM_DATA.DevName  = "";  	// Clear
	    //s_COMM_DATA.CmdName	 = "";		// Clear
	    //s_COMM_DATA.Priority = pLow;    // Clear
	    //s_COMM_DATA.ReplyMsg = false;   // Clear
	    //s_COMM_DATA.Address	 = 0;   	// Clear
	    //s_COMM_DATA.Channel	 = 0;   	// Clear
	    //s_COMM_DATA.Delay    = 0;       // Clear
	    //s_COMM_DATA.TimeOut  = 0;       // Clear

	    if( OK == true )
	    {
	    	if( HWCommon->TXRXLogEnable == true )
	    	{
	    		AnsiString tmpLog = "[RX] " + m_ReceiveMsg + " - OK";
//	    		LogSerialData->AddLog(tmpLog);
			}

			if( s_COMM_DATA.DevName == "VSC108E" && s_COMM_DATA.Address == 1 )  IONIZERSTATE_1 = 0;
			if( s_COMM_DATA.DevName == "VSC108E" && s_COMM_DATA.Address == 2 )  IONIZERSTATE_2 = 0;

	    	RS232_MsgCtl->Status[&s_COMM_DATA] = stsGood;
	    }
	    else
		{
	    	if( HWCommon->TXRXLogEnable == true )
	    	{
	    		AnsiString tmpLog = "[RX] " + m_ReceiveMsg + " - NG";
//	    		LogSerialData->AddLog(tmpLog);
	    	}
	    	RS232_MsgCtl->Status[&s_COMM_DATA] = stsBad;
	    }

	    m_ReceiveMsg  = "";                          // Message Buffer 초기화
	    m_Reply_Time  = Now() - m_Send_Time;         // 응답시간 저장
		m_Send_Enable = true;                       // 통신가능 상태 Flag = true
	}
	__finally
	{
		CSection->Release();
	}
}
//---------------------------------------------------------------------------

E_COMM_STATUS __fastcall TRS232Object::Get_Comm_Status(S_COMM_DATA *Data)
{
	CSection->Acquire();
	try
	{
	    E_COMM_STATUS STATUS = stsNone;

		STATUS = RS232_MsgCtl->Status[Data];

		return STATUS;
	}
	__finally
	{
		CSection->Release();
	}

	return stsNone;
}

AnsiString __fastcall TRS232Object::Get_Value(S_COMM_DATA *Data)
{
	CSection->Acquire();
	try
	{
	    AnsiString Value = "";

		Value = RS232_MsgCtl->Value[Data];

		return Value;
	}
	__finally
	{
		CSection->Release();
	}

	return "";
}
//---------------------------------------------------------------------------

