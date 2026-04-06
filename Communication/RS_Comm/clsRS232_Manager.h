//---------------------------------------------------------------------------

#ifndef clsRS232_ManagerH
#define clsRS232_ManagerH
//---------------------------------------------------------------------------
#include "clsRS232.h"
#include "uJobDataList.h"

class TCOMPORT : TThread
{
	protected :
		bool m_bExit;
		void __fastcall Execute();

	private :
		TThreadList* LstCOMPORT;

		void      ReadUsePort();		
		
		void      OpenPort (AnsiString PortName);
		void      ClosePort(AnsiString PortName);
		void      ClosePortAll(bool Enable);
		bool      PortOpenCheck(AnsiString PortName);

		void      Add_COM_Msg(AnsiString PortName, S_COMM_DATA* Data);

		TDateTime Get_ReplyTime(AnsiString);
		int       Get_Msg_Count(AnsiString);

		AnsiString     Get_Value (AnsiString PortName, S_COMM_DATA*);
		E_COMM_STATUS Get_Status(AnsiString PortName, S_COMM_DATA*);

		void _fastcall COMMUNICATE(_JobData *Data);
		void _fastcall COMMUNICATE_CTRL();

		String IonState(AnsiString PortName);


	public :

		__fastcall TCOMPORT();
		__fastcall ~TCOMPORT();

		__property AnsiString         OPEN_PORT                   = { write = OpenPort	    };
		__property AnsiString         CLOSE_PORT		          = { write = ClosePort     };
		__property bool               CLOSE_PORT_ALL              = { write = ClosePortAll  };
		__property bool               PORT_OPEN_CHECK[AnsiString] = { read  = PortOpenCheck };

		__property S_COMM_DATA*       ADD_MSG   [AnsiString]   	  = { write = Add_COM_Msg   };
		__property TDateTime	      REPLY_TIME[AnsiString]      = { read  = Get_ReplyTime };
		__property const int 	      MSG_COUNT [AnsiString]      = { read  = Get_Msg_Count };


		__property E_COMM_STATUS  	  STATUS[AnsiString][S_COMM_DATA*] = { read  = Get_Status    };
		__property const AnsiString   VALUE [AnsiString][S_COMM_DATA*] = { read  = Get_Value 	 };

		__property const AnsiString   IONSTATE [AnsiString] = { read  = IonState 	 };


};
//---------------------------------------------------------------------------
extern TCOMPORT* COMPORT; 
#endif
