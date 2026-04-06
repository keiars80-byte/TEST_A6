//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uBLMeacomm.h"

#include <memory>

#pragma package(smart_init)

//---------------------------------------------------------------------------

TclsBLMeaComm *BL_MEACOMM[MAX_BL_MEA];

__fastcall TclsBLMeaComm::TclsBLMeaComm(int idx)
{
	Index = idx;

	ReadInfo();
	Make_CommData();

	COMM_USE = true;

}
__fastcall TclsBLMeaComm::~TclsBLMeaComm()
{
	BL_MEACOMM[Index-1] = NULL;
}

void TclsBLMeaComm::ReadInfo()
{
	String sFileName = "BL_PID.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\BL\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	String Section = "Measuring_Instruement_" + IntToStr(Index);

	CTRL->PortName  = IniFile->ReadString (Section , "PortName" , ""); // Controller 통신 Port Name
	CTRL->Name	  	= IniFile->ReadString (Section , "Name"     , "");
	CTRL->Addr      = IniFile->ReadInteger(Section , "Address"  ,  0);
	CTRL->Chan      = IniFile->ReadInteger(Section , "Channel"  ,  0);
}

void TclsBLMeaComm::Make_CommData()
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

void _fastcall TclsBLMeaComm::AlwaysCommand()
{
	if( COMM_USE == true )
	{
		if( ComData_CTRL->DevName == "YLC101" )
		{
			if( Get_Value("MODE") == "SENSOR_MODE" )
			{
				Set_Value("GET_SM_PV", "", pLow);
			}
			else
			{
				Set_Value("GET_PV","", pLow);
				Set_Value("GET_MODE","",pLow);
			}
		}
		else
		{
			Set_Value("PV","", pLow);
    	}
    }
}
