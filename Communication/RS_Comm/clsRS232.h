//---------------------------------------------------------------------------

#ifndef clsRS232H
#define clsRS232H
//---------------------------------------------------------------------------

#include "SyncObjs.hpp"             // Critical Section 사용하기위한 Header
#include "CPort.hpp"                // CPort Header
#include <DateUtils.hpp>

#include "u_RS232.h"
#include "clsRS232_MsgControl.h"

//---------------------------------------------------------------------------

class TRS232Object
{
	private:
		TCriticalSection *CSection; 			 // Critical Section Component
		TComPort *CPort;

		TRS232_MsgCtl *RS232_MsgCtl;

		AnsiString Port_Name;                      // Port를 사용중인 Item Name ( ex. ODA_1 )
		AnsiString Port;
		AnsiString BaudRate;
		AnsiString Parity;
		AnsiString DataBits;
		AnsiString StopBits;
		AnsiString FlowControl;

		double TimeOut;                  	    // Communication Time Out
		double Delay_Time;					    // Communication Delay 시간
		double Default_TimeOut;
		double Default_Delay;

		void   ReadPortInfo();                  // Read Comport information

		S_COMM_DATA s_COMM_DATA;                // Message 저장을 위한 구조체 선언
		DynamicArray <S_COMM_DATA> DATA_Array;  // Message 저장 구조체에 대한  Dynamic Array 선언
		DynamicArray <S_COMM_DATA> tmpDATA_Array;  // Message 저장 구조체에 대한  Dynamic Array 선언

        S_COMM_DATA DATA1;

		AnsiString m_ReceiveMsg;                  	// 응답 Message 저장 Buffer

		bool m_Connected;                       // RS-232 Port 연결상태 ( 연결시 = true, 끊길시 = false )
		bool m_Send_Enable;                  	// RS-232 송신 가능 상태 ( 송신시 Enabled = false, 수신시 Enabled = true )

		TDateTime m_Send_Time;                	// 송신 Time
		TDateTime m_Reply_Time;             	// 응답 시간

		void __fastcall 	 Init_COM_Msg();     				// Message List 초기화
		void __fastcall 	 Get_COM_Msg(S_COMM_DATA *Data);   // Message List에서 Message Return ( Return Message는 Message List로부터 삭제됨 )
		const int __fastcall Get_COM_Msg_Count();            	// Message List에 Message Count

		void __fastcall On_CPortRxChar(TObject *Sender, int Count); // CPort Message 수신 Event
		void __fastcall Set_CommOK(bool OK);

		void __fastcall Send_Msg();   			// Send Message
		void __fastcall Load_Msg();				// Meessage 로딩
		void __fastcall TimeOut_Check();		// 통신 Time out 검사 함수

		AnsiString        __fastcall Get_Value(S_COMM_DATA *Data);
		E_COMM_STATUS __fastcall Get_Comm_Status(S_COMM_DATA *Data);
		void          __fastcall Set_Create(S_COMM_DATA *Data);

	protected:

	public:		// User declarations
		__fastcall TRS232Object(AnsiString PortName);
		__fastcall ~TRS232Object();

		bool __fastcall Open_Port(); 	// Port open
		void __fastcall Close_Port();   // Port Close

		int IONIZERSTATE_1;
		int IONIZERSTATE_2;

		void __fastcall Communicate();  // 쓰레드에서 돌릴 통신 Loop
		void __fastcall Add_COM_Msg(S_COMM_DATA *Data);   // Message List에 Message 구조체 저장

		__property bool 	 	  Connected			   = { read  = m_Connected 	   	 };
		__property TDateTime	  ReplyTime    		   = { read  = m_Reply_Time 	 };
		__property const int 	  MsgCount 	  	  	   = { read  = Get_COM_Msg_Count };

		__property E_COMM_STATUS  STATUS[S_COMM_DATA*] = { read  = Get_Comm_Status   };
		__property const AnsiString   VALUE[S_COMM_DATA*]  = { read  = Get_Value 		 };
		__property AnsiString         PORTNAME             = { read  = Port_Name  		 };
};
//---------------------------------------------------------------------------
#endif
