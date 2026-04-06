//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uHCComm.h"

#include <memory>

//---------------------------------------------------------------------------
#pragma package(smart_init)

TclsHCComm *HCCOMM[MAX_HC];

__fastcall TclsHCComm::TclsHCComm(int idx)
{
	Index = idx;

	switch( Index )
	{
		case 1 :	HeadName = "FL";	break;
		case 2 :	HeadName = "FR";	break;
		case 3 :	HeadName = "RL";	break;
		case 4 :	HeadName = "RR";	break;

		case 5 :         //Shinbh	20200908	:	[add] Box Temp
			HeadName = "TEMP_PID";
		break;
	}
	ReadInfo();

	Make_CommData();
}
__fastcall TclsHCComm::~TclsHCComm()
{
	HCCOMM[Index-1] = NULL;
}

void TclsHCComm::ReadInfo()
{
	String  sFileName;           //Shinbh	20200908	:	[add] Box Temp
	if( Index == 5)   { sFileName = HeadName + ".ini";   }
	else			  { sFileName = "HC_PID_" + HeadName + ".ini";   }


	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\HC\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	CTRL->PortName  = IniFile->ReadString ("Controller" , "PortName" , ""); // Controller 통신 Port Name
	CTRL->Name	  	= IniFile->ReadString ("Controller" , "Name"     , "");
	CTRL->Addr      = IniFile->ReadInteger("Controller" , "Address"  ,  0);
	CTRL->Chan      = IniFile->ReadInteger("Controller" , "Channel"  ,  0);
}

void TclsHCComm::Make_CommData()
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

void _fastcall TclsHCComm::AlwaysCommand()
{
	if( COMM_USE == true )
	{
		Set_Value("PV","", pLow);
		Set_Value("RH_MV","",pLow);
//		Set_Value("ATE","",pHigh);
    }
}

