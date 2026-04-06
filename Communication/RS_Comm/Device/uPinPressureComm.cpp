//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uPinPressureComm.h"
#include "uHWCommon.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TclsPinPressureComm* PinPressureComm[MAX_PINPRESSURE];

__fastcall TclsPinPressureComm::TclsPinPressureComm(int idx)
{
 	m_Index = idx;

	ReadInfo();
	Make_CommData();

	COMM_USE = true;
}

__fastcall TclsPinPressureComm::~TclsPinPressureComm()
{
	for(int idx =0; idx < MAX_PINPRESSURE; ++idx)
	{
		PinPressureComm[idx] = NULL;
	}
}
//---------------------------------------------------------------------------

void TclsPinPressureComm::ReadInfo()
{
	String sFileName = "PinPressure_";
	sFileName = sFileName + IntToStr(m_Index) + ".ini";
	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\Device\\RFCARD485\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	TIniFile* IniFile = new TIniFile(Path);

	String Section = "Controller";

	CTRL->PortName  = IniFile->ReadString (Section , "PortName"  		  , ""); // Controller Åë½Å Port Name
	CTRL->Name	    = IniFile->ReadString (Section , "Name"      		  , "");
	CTRL->Addr      = IniFile->ReadInteger(Section , "Address"   		  ,  0);
	CTRL->Chan      = IniFile->ReadInteger(Section , "Channel"   		  ,  0);
	delete IniFile;
}
//---------------------------------------------------------------------------

void __fastcall TclsPinPressureComm::AlwaysCommand()
{

}
//---------------------------------------------------------------------------


void __fastcall TclsPinPressureComm::Set_Value(String CmdName, String Value, E_COMM_PRIORITY prio)
{
//	CSection->Enter();

	ComData_CTRL->CmdName  = CmdName;
	ComData_CTRL->Value	   = Value;
	ComData_CTRL->Priority = prio;
	ComData_CTRL->TimeOut = 0;


	COMPORT->ADD_MSG[CTRL->PortName] = ComData_CTRL;

//	CSection->Leave();
}

void __fastcall TclsPinPressureComm::Set_Value( String strCommand )
{
	if( COMM_USE == true )
	{
		Set_Value(strCommand,"",pHigh);
	}

}


TStringList* __fastcall TclsPinPressureComm::Get_ValueList(String strCommand)
{
	String tmpValue = Get_Value(strCommand);
			//------------ 콤마(,)로 연결되어 있는 문장을 분리 -----------------
	TStringList *tmpData = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;
	tmpSeparators << ',';
		//------------------------------------------------------------------
	ExtractStrings(tmpSeparators, tmpWhiteSpace, tmpValue.c_str(), tmpData);
	return tmpData;

}
