//---------------------------------------------------------------------------

#ifndef uG9SPCommH
#define uG9SPCommH
//---------------------------------------------------------------------------
#include <vcl.h>
#include "uComm.hpp"

#define D_CMD_LASTMODIFY_SIZE 19

class TclsG9SPComm
{
private :
	void Init();
	void __fastcall ClientError(TObject *Sender, int Error, String Msg){};
	void __fastcall ReceiveData(TObject *Sender, int Socket);

public :
	__fastcall TclsG9SPComm();
	__fastcall ~TclsG9SPComm();

	void TclsG9SPComm::ReadInfo();


private :
	TpsmTminUDPClient *UDPClient;

	String m_Host;
	String m_Port;

	char cmd_LastModify[D_CMD_LASTMODIFY_SIZE];

	TDateTime BaseDate;
	
public :

	String LastModify_Date;

	void Connect();
	void Request_LastModify();
};
//---------------------------------------------------------------------------
extern TclsG9SPComm* G9SPComm;

#endif
