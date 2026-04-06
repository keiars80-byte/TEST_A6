//---------------------------------------------------------------------------

#include <vcl.h>

#pragma hdrstop

#include "clsRS232_MsgControl.h"

#include "clsRS232.h"
#include "uLogCommon.h"
//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TRS232_MsgCtl::TRS232_MsgCtl()
{
	ComDevList = new TList();

	DevD3298F = new TDevD3298F();		// 01
	ComDevList->Add(DevD3298F);

	DevTES1307 = new TDevTES1307();		// 02
	ComDevList->Add(DevTES1307);

	DevTM2 = new TDevTM2();				// 03
	ComDevList->Add(DevTM2);

	DevYLC_101 = new TDevYLC_101();		// 04
	ComDevList->Add(DevYLC_101);

	DevDCMotor = new TDevDCMotor();		// 05
	ComDevList->Add(DevDCMotor);

	DevCI_MCV100 = new TDevCI_MCV100();	// 06
	ComDevList->Add(DevCI_MCV100);

	DevI7107 = new TDevI7107();			// 07
	ComDevList->Add(DevI7107);

	DevKM50C = new TDevKM50C();			// 08
	ComDevList->Add(DevKM50C);
	// JJangse 2018.07.12 : TGW Add
	DevTGW10 = new TDevTGW10();			// 09
	ComDevList->Add(DevTGW10);
	//Shinbh 20200717	:	[add] EFU COMM
	DevLV32 	= new TDevLV32();		// 10
	ComDevList->Add(DevLV32);

	DevVSC108E = new TDevVSC108E();		// 11
	ComDevList->Add(DevVSC108E);

	DevMLD4 = new TDevMLD4();           //12
	ComDevList->Add(DevMLD4);           //jeonjaehoon 20210914 : add

	DevSXC104T = new TDevSXC104T;
	ComDevList->Add(DevSXC104T);

	DevESS6008 = new TDevESS6008;
	ComDevList->Add(DevESS6008);

	DevNEOS = new TDevNEOS;
	ComDevList->Add(DevNEOS);

	DevPA10041 = new TDevPA10041;
	ComDevList->Add(DevPA10041);

	DevT10 = new TDevT10;
	ComDevList->Add(DevT10);
}
//---------------------------------------------------------------------------

__fastcall TRS232_MsgCtl::~TRS232_MsgCtl()
{
	ComDevList->Clear();
	if( ComDevList 		) delete ComDevList;

	if( DevD3298F 	 	) delete DevD3298F;
	if( DevTES1307 	 	) delete DevTES1307;
	if( DevTM2 		 	) delete DevTM2;
	if( DevYLC_101 	 	) delete DevYLC_101;
	if( DevDCMotor 	 	) delete DevDCMotor;

	if( DevCI_MCV100 	) delete DevCI_MCV100;
	if( DevI7107     	) delete DevI7107;
	if( DevKM50C     	) delete DevKM50C;
	if( DevTGW10     	) delete DevTGW10;		// JJangse 2018.07.12 : TGW Add
	if( DevLV32      	) delete DevLV32;      //Shinbh 20200717	:	[add] EFU COMM

	if( DevVSC108E 	 	) delete DevVSC108E;

	if( DevMLD4         ) delete DevMLD4;
	if( DevSXC104T      ) delete DevSXC104T;
	if( DevT10      ) 	  delete DevT10;
}
//---------------------------------------------------------------------------

void __fastcall TRS232_MsgCtl::AddDevice(TRS232_Device* tmp)
{
	ComDevList->Add(tmp);
}
//---------------------------------------------------------------------------

TRS232_Device* __fastcall TRS232_MsgCtl::FindDevice(AnsiString Name)
{
	TRS232_Device* tmp = NULL;

	for (int i = 0; i < ComDevList->Count; i++)
	{
		tmp = (TRS232_Device *) ComDevList->Items[i];
		if (tmp->Name == Name )
		{
			return tmp;
		}
	}
	return NULL;
}
//---------------------------------------------------------------------------

void __fastcall TRS232_MsgCtl::GetMsg(S_COMM_DATA *Data)
{
	TRS232_Device* tmp = FindDevice(Data->DevName);

	if( tmp == NULL ) return;

	tmp->MakeMsg(Data);
}
//---------------------------------------------------------------------------

String __fastcall TRS232_MsgCtl::GetValue(S_COMM_DATA *Data)
{
	AnsiString Value = "";
	TRS232_Device* tmp = FindDevice(Data->DevName);

	if( tmp == NULL ) return "";

	Value = tmp->VALUE[Data];
	return Value;
}
//---------------------------------------------------------------------------

bool __fastcall TRS232_MsgCtl::ReceiveMsg(S_COMM_DATA *Data, AnsiString RecvMsg)
{
	bool ret = false;
	TRS232_Device* tmp = FindDevice(Data->DevName);

	if( tmp == NULL ) return ret;

	if( Data->DevName == "LV32" )
	{
		int i=0;
	}

	try
	{
		if( tmp->AnalysisMsg(Data, RecvMsg) == true )
		{
			ret = true;
		}
	}
	catch(Exception &e)
	{
		String LogMsg = Data->DevName + " " + e.Message;
		LogException->AddLog(LogMsg);
	}

	return ret;
}
//---------------------------------------------------------------------------

E_COMM_STATUS __fastcall TRS232_MsgCtl::GetStatus(S_COMM_DATA *Data)
{
	E_COMM_STATUS Status = stsNone;

	TRS232_Device* tmp = FindDevice(Data->DevName);

	if( tmp == NULL ) return Status;

	Status = tmp->STATUS[Data];
	return Status;
}
//---------------------------------------------------------------------------

void __fastcall TRS232_MsgCtl::SetStatus(S_COMM_DATA *Data, E_COMM_STATUS Status)
{
	TRS232_Device* tmp = FindDevice(Data->DevName);

	if( tmp == NULL ) return;
	tmp->STATUS[Data] = Status;
}
//---------------------------------------------------------------------------
