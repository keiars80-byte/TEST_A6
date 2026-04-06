//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uComDevice.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TclsComDev::TclsComDev()
{
//	CSection = new TCriticalSection;
	CTRL     = new S_CONTROLLER;

	ComData_CTRL = NULL;
	COMM_USE = false;
}
//---------------------------------------------------------------------------

__fastcall TclsComDev::~TclsComDev()
{
    delete ComData_CTRL;
	delete CTRL;
//	delete CSection;
}
//---------------------------------------------------------------------------

String __fastcall TclsComDev::Get_Value(String CmdName)
{
	AnsiString tmpValue = "";

	ComData_CTRL->CmdName = CmdName;
	tmpValue = COMPORT->VALUE[CTRL->PortName][ComData_CTRL];

	return tmpValue;
}
//---------------------------------------------------------------------------

void __fastcall TclsComDev::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio)
{
	if ( ComData_CTRL == NULL) return ;

	ComData_CTRL->CmdName = CmdName;
	ComData_CTRL->Value	  = Value;
	ComData_CTRL->Priority= prio;

	COMPORT->ADD_MSG[CTRL->PortName] = ComData_CTRL;
}
//---------------------------------------------------------------------------

E_COMM_STATUS __fastcall TclsComDev::Get_Status()
{
	E_COMM_STATUS Status;

	Status = COMPORT->STATUS[CTRL->PortName][ComData_CTRL];

	return Status;
}
//---------------------------------------------------------------------------

void TclsComDev::Make_CommData()
{
	ComData_CTRL = new S_COMM_DATA;

	ComData_CTRL->DevName  = CTRL->Name;
	ComData_CTRL->CmdName  = "PV";
	ComData_CTRL->Address  = CTRL->Addr;
	ComData_CTRL->Channel  = CTRL->Chan;
	ComData_CTRL->Priority = pHigh;
	ComData_CTRL->TimeOut  = 0;     // Default Timeout( Ini파일에 설정된 시간으로 동작)
	ComData_CTRL->Delay    = 0;     // Default Delay( Ini파일에 설정된 시간으로 동작)
}
//---------------------------------------------------------------------------
