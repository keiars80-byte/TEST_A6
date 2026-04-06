//---------------------------------------------------------------------------


#include <vcl.h>
#pragma hdrstop

#include "clsDevice_Manager.h"

#include "clsRS232_Manager.h"
#include "uLogCommon.h"

#include <IniFiles.hpp>

#include "uXMLRunData.h"

#include "uBLComm.h"
#include "uTLComm.h"
#include "uBLMeacomm.h"
#include "uTLMeacomm.h"

//#include "uTCComm.h"
#include "uHCComm.h"

#include "uBLSeq.h"
#include "uTLSeq.h"
#include "uHCSeq.h"
//#include "uTCSeq.h"

#include "uVCRComm.h"

#include "uI7107Comm.h"
#include "uKM50_CComm.h"
#include "uTGW10Comm.h"
#include "uG9SPComm.h"
#include "uEFUComm.h"
#include "uIONComm.h"
#include "uESDComm.h"
#include "uTempHumiComm.h"
// JJangse 2018.07.12 : TGW Add

//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsDevManager* DEVICE_MNG;

__fastcall TclsDevManager::TclsDevManager()
{
	CreateDevice();

	JobDataList->Add("ALWAYS_COMM_LIGHT", jbl4, &ALWAYS_COMM_LIGHT);
	JobDataList->Add("ALWAYS_COMM_THERMAL", jbl4, &ALWAYS_COMM_THERMAL);
	JobDataList->Add("ALWAYS_COMM_UTILITY", jbl4, &ALWAYS_COMM_UTILITY);
	JobDataList->Add("ALWAYS_COMM_TGW", jbl4, &ALWAYS_COMM_TGW);
	JobDataList->Add("ALWAYS_COMM_G9SP", jbl4, &ALWAYS_COMM_G9SP);       //Shinbh 20200717	:	[add] PLC MAP History
	JobDataList->Add("ALWAYS_COMM_EFU", jbl4, &ALWAYS_COMM_EFU);         //Shinbh 20200717	:	[add] EFU COMM
	JobDataList->Add("ALWAYS_COMM_ION", jbl4, &ALWAYS_COMM_ION);
	JobDataList->Add("ALWAYS_COMM_TEMPHUMI", jbl4, &ALWAYS_COMM_TEMPHUMI);
	JobDataList->Add("ALWAYS_COMM_ESD", jbl4, &ALWAYS_COMM_ESD);

	JobDataList->Start("ALWAYS_COMM_LIGHT");
	JobDataList->Start("ALWAYS_COMM_THERMAL");
	JobDataList->Start("ALWAYS_COMM_UTILITY");
	JobDataList->Start("ALWAYS_COMM_TGW");
	JobDataList->Start("ALWAYS_COMM_G9SP");                            //Shinbh 20200717	:	[add] PLC MAP History
	JobDataList->Start("ALWAYS_COMM_EFU");                             //Shinbh 20200717	:	[add] EFU COMM
	JobDataList->Start("ALWAYS_COMM_ION");
	JobDataList->Start("ALWAYS_COMM_TEMPHUMI");
	JobDataList->Start("ALWAYS_COMM_ESD");

}

__fastcall TclsDevManager::~TclsDevManager()
{
	DeleteDevice();

	DEVICE_MNG = NULL;
}
//---------------------------------------------------------------------------

void TclsDevManager::CreateDevice()
{
	for( int i = 0; i < MAX_BL_MEA; i++ )
	{
		BL_MEACOMM[i] = new TclsBLMeaComm(i+1);
		if( BL_MEACOMM[i]->CTRL->Name == "T10" )
	    {
			BL_MEACOMM[i]->Set_Value("CONNECT","",pHigh);
	    }
	}

	for( int i = 0; i < MAX_BL; i++ )
	{
		BLCOMM[i] = new TclsBLComm(i+1);
	}

	BLSeq = new TclsBLSeq();

	//jeonjaehoon 20180528 : TopLight add

	for( int i = 0; i < MAX_TL; i++ )
	{
		TL_MEACOMM[i] = new TclsTLMeaComm(i+1);
		TLCOMM[i] = new TclsTLComm(i+1);
		TLSeq[i]  = new TclsTLSeq(i+1);
		if( TL_MEACOMM[i]->CTRL->Name == "T10" )
		{
			TL_MEACOMM[i]->Set_Value("CONNECT","",pHigh);
		}
	}

	//-----------------------------------

	for( int i = 0; i < MAX_HC; i++ )
	{
		HCCOMM[i] = new TclsHCComm(i+1);
		HCSeq[i]  = new TclsHCSeq(i+1);
	}

//	for( int i = 0; i < MAX_VCR; i++ )
//	{
//		VCRCOMM[i] = new TclsVCRComm(i+1);
//	}

	for( int i = 0; i < MAX_I7107; i++ )
	{
		I7107Comm[i] = new TclsI7107Comm(i+1);
	}

//	for( int i = 0; i < MAX_KM50_C; i++ )
//	{
//		KM50_CComm[i] = new TclsKM50_CComm(i+1);
//	}

	// JJangse 2018.07.12 : TGW Add
	for(int i = 0; i < MAX_TGW10; i++ )
	{
		TGW10Comm[i] = new TclsTGW10Comm(i+1);
	}
	//--------------------------------------

	if(MAX_G9SP >= 1 )
	{
		G9SPComm = new TclsG9SPComm;
	}

	if(MAX_EFU >= 1 )
	{

		EFUCOMM = new TclsEFUComm;
	}

	for( int i = 0; i < MAX_IONIZER; i++ )
	{
		IONComm[i] = new TclsIONComm(i+1);
	}
	for( int i = 0; i < MAX_TEMPHUMI; i++ )
	{
		TempHumiComm[i] = new TclsTempHumiComm(i+1);
	}
	for( int i = 0; i < MAX_ESD; i++ )
	{
		ESDComm = new TclsESDComm();
	}

}
//---------------------------------------------------------------------------

void TclsDevManager::DeleteDevice()
{
	delete BLSeq;

	for( int i = 0; i < MAX_BL_MEA; i++ )
	{
		BL_MEACOMM[i]->COMM_USE = false;
		delete BL_MEACOMM[i];
	}

	for( int i = 0; i < MAX_BL; i++ )
	{
		BLCOMM[i]->COMM_USE = false;
		delete BLCOMM[i];
	}

	for( int i = 0; i < MAX_TL; i++ )
	{
		TL_MEACOMM[i]->COMM_USE = false;
		delete TL_MEACOMM[i];

		TLCOMM[i]->COMM_USE = false;
		delete TLCOMM[i];
	}

	for( int i = 0; i < MAX_HC; i++ )
	{
		HCCOMM[i]->COMM_USE = false;
		delete HCCOMM[i];
		delete HCSeq[i];
	}

//	for( int i = 0; i < MAX_VCR; i++ )
//	{
//		VCRCOMM[i]->COMM_USE = false;
//		delete VCRCOMM[i];
//	}

	for( int i = 0; i < MAX_I7107; i++ )
	{
		I7107Comm[i]->COMM_USE = false;
		delete I7107Comm[i];
	}

//	for( int i = 0; i < MAX_KM50_C; i++ )
//	{
//		KM50_CComm[i]->COMM_USE = false;
//		delete KM50_CComm[i];
//	}

	// JJangse 2018.07.12 : TGW Add
	for( int i = 0; i < MAX_TGW10; i++ )
	{
		TGW10Comm[i]->COMM_USE = false;
		delete TGW10Comm[i];
	}
    if(MAX_G9SP >= 1 )
	{
		delete  G9SPComm;
	}
	if(MAX_EFU >= 1 )
	{
		EFUCOMM->COMM_USE = false;
		delete  EFUCOMM;
	}

	for( int i = 0; i < MAX_IONIZER; i++ )
	{
		IONComm[i]->COMM_USE = false;
		delete IONComm[i];
	}
	//------------------------------------
}
//---------------------------------------------------------------------------

void __fastcall TclsDevManager::ALWAYS_COMM_LIGHT(_JobData* JData)
{
	if( COMPORT->PORT_OPEN_CHECK[TLCOMM[0]->CTRL->PortName] == false ) return;
	if( COMPORT->MSG_COUNT[TLCOMM[0]->CTRL->PortName] == 0 )
	{
		for( int i = 0; i < MAX_TL; i++ )
		{
			TLCOMM[i]->AlwaysCommand();
		}
	}
	if( COMPORT->PORT_OPEN_CHECK[TL_MEACOMM[0]->CTRL->PortName] == true )
	{
		if( TL_MEACOMM[0]->CTRL->Name != "YLC101" )
		{
			if( COMPORT->MSG_COUNT[TL_MEACOMM[0]->CTRL->PortName] == 0 )
			{
				for( int i = 0; i < MAX_TL; i++ )
				{
					TL_MEACOMM[i]->AlwaysCommand();
				}
			}
		}
	}
//	if( COMPORT->PORT_OPEN_CHECK[BLCOMM[0]->CTRL->PortName] == false ) return;
//
//	if( COMPORT->MSG_COUNT[BLCOMM[0]->CTRL->PortName] == 0 )
//	{
//		for( int i = 0; i < MAX_BL; i++ )
//		{
//			BLCOMM[i]->AlwaysCommand();
//		}
//
////		String sRunMode = RunData->RunData["RUN"]["MODE"];
////		if( sRunMode != "AUTO" && sRunMode != "SEMI-AUTO" )
//		{
//		    for( int i = 0; i < MAX_BL_MEA; i++ )
//			{
//		    	if( BL_MEACOMM[i]->CTRL->Name == "YLC101" )
//		    	{
//		    		BL_MEACOMM[i]->AlwaysCommand();
//				}
//			}
//		}
//	}
//
//	for( int i = 0; i < MAX_BL_MEA; i++ )
//	{
//		if( COMPORT->PORT_OPEN_CHECK[BL_MEACOMM[i]->CTRL->PortName] == true )
//		{
//			if( BL_MEACOMM[i]->CTRL->Name != "YLC101" )
//	    	{
//				if( COMPORT->MSG_COUNT[BL_MEACOMM[i]->CTRL->PortName] == 0 )
//	    		{
//	    			BL_MEACOMM[i]->AlwaysCommand();
//	    		}
//	    	}
//		}
//	}
}
//---------------------------------------------------------------------------

void __fastcall TclsDevManager::ALWAYS_COMM_THERMAL(_JobData* JData)
{
	if( COMPORT->PORT_OPEN_CHECK["TM2"] == true )
	{
		if( COMPORT->MSG_COUNT["TM2"] == 0 )
	    {
			for( int i = 0; i < MAX_HC; i++ )
			{
				HCCOMM[i]->AlwaysCommand();
			}
		}
//		HCCOMM[4]->AlwaysCommand();
	}
//	if( COMPORT->PORT_OPEN_CHECK["MLD4"] == true )
//	{
//		if( COMPORT->MSG_COUNT["MLD4"] == 0 )
//	    {
//	    	for( int i = 0; i < MAX_HC-1; i++ )
//	    	{
//	    		HCCOMM[i]->AlwaysCommand();
//	    	}
//	    }
//	}
}
//---------------------------------------------------------------------------

void __fastcall TclsDevManager::ALWAYS_COMM_UTILITY(_JobData* JData)
{
	if( COMPORT->PORT_OPEN_CHECK["UTILITY"] == false ) return;

	if( COMPORT->MSG_COUNT["UTILITY"] == 0 )
	{
		for( int i = 0; i < MAX_I7107; i++ )
		{
			I7107Comm[i]->AlwaysCommand();
		}
//		HCCOMM[4]->AlwaysCommand();                       //Box Temp

		EFUCOMM->AlwaysCommand();                         //EFU


//		for( int i = 0; i < MAX_KM50_C; i++ )
//		{
//			KM50_CComm[i]->AlwaysCommand();
//		}

	}

}
//---------------------------------------------------------------------------
// JJangse 2018.07.12 : TGW Add
void __fastcall TclsDevManager::ALWAYS_COMM_TGW(_JobData* JData)
{
	if( COMPORT->PORT_OPEN_CHECK["TGW"] == false ) return;

	if( COMPORT->MSG_COUNT["TGW"] == 0 )
	{
		for( int i = 0; i < MAX_TGW10; i++ )
		{
			TGW10Comm[i]->AlwaysCommand();
		}
	}
}
//---------------------------------------------------------------------------

//Shinbh 20200717	:	[add] PLC MAP History
void __fastcall TclsDevManager::ALWAYS_COMM_G9SP(_JobData* JData)
{
	TDateTime SPLCDelay;
	if( MilliSecondOfTheDay(Now() - SPLCDelay) > 60000 )
	{
		if( G9SPComm != NULL )
		{
            G9SPComm->Request_LastModify();
        }
		SPLCDelay = Now();
	}
}

//---------------------------------------------------------------------------
//Shinbh 20200717	:	[add] EFU COMM
void __fastcall TclsDevManager::ALWAYS_COMM_EFU(_JobData* JData)
{
//	if( COMPORT->PORT_OPEN_CHECK["UTILITY"] == false ) return;
//
//	if( COMPORT->MSG_COUNT["LV32"] == 0 )
//	{
//		EFUCOMM->AlwaysCommand();
//	}
}
//---------------------------------------------------------------------------
void __fastcall TclsDevManager::ALWAYS_COMM_ION(_JobData* JData)
{
	if( COMPORT->PORT_OPEN_CHECK["SXC104T"] == false ) return;

	if( COMPORT->MSG_COUNT["SXC104T"] == 0 )
	{
		for( int i = 0; i < MAX_IONIZER; i++ )
		{
			IONComm[i]->AlwaysCommand();
		}
	}
}
//---------------------------------------------------------------------------
void __fastcall TclsDevManager::ALWAYS_COMM_TEMPHUMI(_JobData* JData)
{
	if( COMPORT->PORT_OPEN_CHECK["NEOS"] == false ) return;

	if( COMPORT->MSG_COUNT["NEOS"] == 0 )
	{
		for( int i = 0; i < MAX_TEMPHUMI; i++ )
		{
			TempHumiComm[i]->AlwaysCommand();
		}
	}
}
void __fastcall TclsDevManager::ALWAYS_COMM_ESD(_JobData* JData)
{
	if( COMPORT->PORT_OPEN_CHECK["PA10041"] == false ) return;

	if( COMPORT->MSG_COUNT["PA10041"] == 0 )
	{
		ESDComm->AlwaysCommand();
	}
}

