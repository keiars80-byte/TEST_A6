//---------------------------------------------------------------------------

#pragma hdrstop

#include "uAutoEvent.h"
#include <memory>

#include "uHWEngineObject.h"
#include "uLogCommon.h"
#include "uHWCommon.h"
#include "uDMCIMComm.h"

#include "uAutoStage.h"
#include "uAutoLinear.h"
#include "uXMLAlarmDataList.h"

#include "uI7107Comm.h"
#include "uKM50_CComm.h"
#include "clsDevice_Manager.h"

#include "uXMLRunData.h"
#include "uXMLETCData.h"

#include "uTGW10Comm.h"		// JJangse 2018.07.12 : TGW Add

#include "uCommAccura.h"
#include "uCommon.h"

#include "clsEMSInterlock.h"
#include "DM_MCC.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

_AutoEvent *AutoEvent;

__fastcall _AutoEvent::_AutoEvent()
{
	// Kevin add report EQP Status to CIM
	JobDataList->Add("ReportEQPStatusToCIM"     , jbl1 , &ReportEQPStatusToCIM		);
	JobDataList->Add("ReportSVData"     		, jbl1 , &ReportSVData				);
	JobDataList->Add("PIO_Watch"				, jbl1 , &PIO_Watch					);

	// Kevin B5 Tower Event 2014.04.04
	JobDataList->Add("TowerLampEvent"     		, jbl4 , &TowerLampEvent			);

	// Kevin 2017.01.16 : Energy Data Management
	JobDataList->Add("ManageEnergyData"   		, jbl4 , &ManageEnergyData			);
    //Shinbh 20201124	:	Auto Mode -> Glass in/out -> X-Ray Ionizer ON
	JobDataList->Add("X_Ray_Ionizer_Interlock"	, jbl4 , &X_Ray_Ionizer_Interlock	);

	mpCR = new TCriticalSection;

	CheckRecordPath();
	CurDate = Now();
	mFormerCheckTime = GetCurrentTime();

	m_iEqpStatus    = 0;
	m_iEqpStatusOld = 0;
}
//---------------------------------------------------------------------------

__fastcall _AutoEvent::~_AutoEvent()
{
	// Kevin 2017.01.16 : Energy Data Management
	if( mpCR        )
	{
		delete mpCR;
		mpCR = NULL;
	}
}
//---------------------------------------------------------------------------

// Kevin B5 Tower Event 2014.04.04
void __fastcall _AutoEvent::TowerLampEvent(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			Data->Inc();
		break;

		case 1:
		{
			if( AlarmList->AlarmExist() || CIM_STATE.EQPSTATE == eqsBM )
			{
				if( JobDataList->GetState("BuzzerTowerAlarm") != jbsRun ){
					JobDataList->Start("BuzzerTowerAlarm");
				}
			}
			else if( CIM_STATE.EQPSTATE == eqsRun 	)	// Run
			{
				if( JobDataList->GetState("BuzzerTowerRun") != jbsRun ){
					JobDataList->Start("BuzzerTowerRun");
				}
			}
			else if( CIM_STATE.EQPSTATE == eqsIdle 	)	// Idle
			{
				if( JobDataList->GetState("BuzzerTowerIdle") != jbsRun ){
					JobDataList->Start("BuzzerTowerIdle");
				}
			}
			else if( CIM_STATE.EQPSTATE == eqsPM 	)	// Maint
        	{
				if( JobDataList->GetState("BuzzerTowerMaint") != jbsRun ){
					JobDataList->Start("BuzzerTowerMaint");
				}
			}
			else if( CIM_STATE.EQPSTATE == eqsPause )	// Pause
			{
				if( JobDataList->GetState("BuzzerTowerPause") != jbsRun ){
					JobDataList->Start("BuzzerTowerPause");
                }
			}

			//ONLINE - OFFLINE
			// if( DMCIMComm->Online )	{	SET_IO["TOWER_BLUE"] = ioOn;	}
			// else					{	SET_IO["TOWER_BLUE"] = ioOff;	}
		}
		break;
	}
}
//---------------------------------------------------------------------------

void __fastcall _AutoEvent::ReportEQPStatusToCIM(_JobData *Data)
{
	bool bRes 	 = false;
//	if( HWEngine->OnOff["GN_EMG"] == ioOff
//	 || HWEngine->OnOff["DOOR_INTERLOCK"] == ioOff )
//	{
//		SET_IO["LOADER_OUT_ALIVE"] = ioOff;
//	}
//	else
//	{
//		SET_IO["LOADER_OUT_ALIVE"] 		= ioOn;
//		SET_IO["LOADER_OUT_INTERLOCK"] 	= ioOn;
//	}
//
//	if(	RunData->RunData["RUN"]["INIT"] == "INIT" )
//	{
//		SET_IO["LOADER_OUT_NET_READY"] = ioOn;
//	}
//	else
//	{
//		SET_IO["LOADER_OUT_NET_READY"] = ioOff;
//	}

	String Code = "";

//	switch( Data->Seq )
//	{
//		case 0 :
//			s_Now_EQP_STATE.ioShutterOn 			= HWEngine->OnOff["SHUTTER_OPEN_CHECK"];
//			s_Now_EQP_STATE.bLiftUp     			= AutoStage->CheckLiftUp(Code);
//			s_Now_EQP_STATE.bLinearLoadingPosSafty 	= AutoStage->CheckLinearSafePos2(Code);
//			s_Now_EQP_STATE.bStageSafty            	= AutoStage->CheckLoadingPos(Code);
//
//			if( s_Old_EQP_STATE.ioShutterOn != s_Now_EQP_STATE.ioShutterOn )
//        	{
//				s_Old_EQP_STATE.ioShutterOn = HWEngine->OnOff["SHUTTER_OPEN_CHECK"];
//				Flag_IFStateChange = true;
//			}
//			if(  s_Old_EQP_STATE.bLiftUp != s_Now_EQP_STATE.bLiftUp )
//			{
//				s_Old_EQP_STATE.bLiftUp     = AutoStage->CheckLiftUp(Code);
//				Flag_IFStateChange = true;
//			}
//			if(  s_Old_EQP_STATE.bLinearLoadingPosSafty != s_Now_EQP_STATE.bLinearLoadingPosSafty )
//			{
//				s_Old_EQP_STATE.bLinearLoadingPosSafty = AutoStage->CheckLinearSafePos2(Code);
//				Flag_IFStateChange = true;
//			}
//			if(  s_Old_EQP_STATE.bStageSafty != s_Now_EQP_STATE.bStageSafty )
//			{
//				s_Old_EQP_STATE.bStageSafty            = AutoStage->CheckLoadingPos(Code);
//				Flag_IFStateChange = true;
//			}
//			Data->SetTimeOut(1000);
//			Data->Inc();
//		break;
//
//		case 1 :
//			if( Data->CheckTimeOut() == false ) break;
//
//			Data->Seq--;
//		break;
//	}

	bool bOK = true;
//	bRes = AutoStage->CheckShutterOpen(Code);
//	if( bRes == false )	{	SET_IO["LOADER_OUT_SHUTTER_OPEN"] = ioOff;		bOK = false;	}
//	else				{	SET_IO["LOADER_OUT_SHUTTER_OPEN"] = ioOn;	}

	bRes = AutoStage->CheckLiftUp(Code);
	if( bRes == false )	{	bOK = false;	}

	bRes = AutoStage->CheckLoadingPos(Code);
	if( bRes == false )	{	bOK = false;	}

//	bRes = AutoLinear->CheckDoorOpen(Code);
//	if( bRes == false )	{	SET_IO["LOADER_OUT_MAIN_DOOR_CLOSE"] = ioOff;	bOK = false;	}
//	else				{	SET_IO["LOADER_OUT_MAIN_DOOR_CLOSE"] = ioOn;	}
//
//	if( bOK )			{	SET_IO["LOADER_OUT_INTERLOCK"] = ioOn;	}
//	else				{	SET_IO["LOADER_OUT_INTERLOCK"] = ioOff;	}

	int iGlasschk = Not_Exist;
	DMCIMComm->InterfacePossible = bOK;
	String sGlassType = "0,0,0,";
	int iEQPStatus=0;
	bool bDCR_OK = false;

	iGlasschk = AutoStage->CheckGlassType();
	if(iGlasschk == Full_Glass)
	{
		sGlassType = "1,0,0,";
	}
	else if( iGlasschk == TwoGlass )
	{
		sGlassType = "0,1,1,";
	}
	else if( iGlasschk == Two_HalfGlass )
	{
		sGlassType = "0,0,1,";
	}
	else if( iGlasschk == One_HalfGlass )
	{
		sGlassType = "0,1,0,";
	}

	bRes = AutoStage->CheckGlassExist();
	if( bRes == false )	{	SetEQPStatus( GLASS_OK , false );	}
	else				{	SetEQPStatus( GLASS_OK , true  );	}

	bRes = AutoStage->CheckLiftUp(Code);
	if( bRes == false )	{	SetEQPStatus( LIFT_OK  , false );	}
	else				{	SetEQPStatus( LIFT_OK  , true  );	}

	bRes = AutoStage->CheckLoadingPos(Code);
	if( bRes == false )	{	SetEQPStatus( STAGE_OK , false );	}
	else				{	SetEQPStatus( STAGE_OK , true  );	}
//
	bRes = AutoStage->CheckShutterOpen(Code);
	if( bRes == false )
	{
		SetEQPStatus( SHUTTER_OK , false );
		SET_IO["LOADER_OUT_SHUTTER_OPEN"] = ioOff;
	}
	else
	{
		SetEQPStatus( SHUTTER_OK , true ) ;
		SET_IO["LOADER_OUT_SHUTTER_OPEN"] = ioOn;
	}

	bRes = AutoLinear->CheckDoorOpen(Code);
	if( bRes == false )	{	SET_IO["LOADER_OUT_MAIN_DOOR_OPEN"] = ioOff;	}
	else				{	SET_IO["LOADER_OUT_MAIN_DOOR_OPEN"] = ioOn;		}

	bRes = AutoStage->CheckLiftUp(Code);
	if( bRes == false )	{
		SET_IO["LOADER_OUT_INTERLOCK"] = ioOff;
		DMCIMComm->InterfacePossible  = false;
	}
	else
	{
		bRes = AutoStage->CheckShutterOpen(Code);
		if( bRes == true )	//if( HWEngine->OnOff["LOADER_OUT_SHUTTER_OPEN"] == ioOn )
		{
			SET_IO["LOADER_OUT_INTERLOCK"] = ioOn;
			DMCIMComm->InterfacePossible  = true;
		}
		else
		{
			SET_IO["LOADER_OUT_INTERLOCK"] = ioOff;
			DMCIMComm->InterfacePossible  = false;
        }
	}

//	if(JobDataList->GetState("ReportSVData") != jbsRun ) JobDataList->Start("ReportSVData");

	String sStatusData;

	if( m_iEqpStatus != m_iEqpStatusOld && DMCIMComm->Connected )// || m_bForceCommand == true )
	{
		m_iEqpStatusOld = m_iEqpStatus;

		sStatusData += ( m_iEqpStatus & LIFT_OK 	) ? "1," : "0,";
		sStatusData += ( m_iEqpStatus & SHUTTER_OK  ) ? "1," : "0,";
		sStatusData += ( m_iEqpStatus & STAGE_OK  	) ? "1,"  :"0,";
		sStatusData += ( AutoStage->CheckGlassExist() == 	true 	) ? "1,"  :"0,";
		if (HWEngine->OnOff["GLASS_EXIST_CHECK_9"] == ioOn || HWEngine->OnOff["GLASS_EXIST_CHECK_10"] == ioOn)
		{
			sStatusData += "1," ;
		}
		else
		{
			sStatusData += "0," ;
		}

		if (HWEngine->OnOff["GLASS_EXIST_CHECK_11"] == ioOn || HWEngine->OnOff["GLASS_EXIST_CHECK_12"] == ioOn)
		{
			sStatusData += "1," ;
		}
		{
			sStatusData += "0," ;
		}

		bRes = HWEngine->OnOff["GN_EMG"];
		sStatusData += ( bRes ) ? "1"  : "0";
//		sStatusData +=  sGlassType;
//
//		bRes = HWEngine->OnOff["GN_EMG"];
//		sStatusData += ( bRes ) ? "1"  : "0" ;

//		if ( HWEngine->OnOff["LOADER_UPPER_ALIVE"] && HWEngine->OnOff["LOADER_UPPER_SUB_EMO"] && !HWEngine->OnOff["LOADER_INDEX_DOOR_OPEN"] )
//		{
//		   sStatusData += "1";
//		}
//		else sStatusData += "0";

//		sStatusData += ( m_iEqpStatus & GLASS_OK    ) ? "1," : "0,";

		// 상우야 여기다 Index_door 수정해  shinsw tmp
//		bRes = HWEngine->OnOff["LOADER_INDEX_DOOR_OPEN"];
//		sStatusData += ( m_iEqpStatus & bRes  		) ? "1"  : "0" ;
//
//		bRes = HWEngine->OnOff["INDEX_LIGHT_CUTAIN_STATUS"];
//		sStatusData += ( m_iEqpStatus & bRes  		) ? "1"  : "0" ;

		m_sEQParameter = sStatusData;
		DMCIMComm->FireEvent("EQP_PARAMETER_REPORT",sStatusData,"");

//		m_bForceCommand = false;
	}
	if (DMCIMComm->Connected == false)
	{
		m_iEqpStatusOld = 99;
    	m_sEQParameter = "";
    }
}
//---------------------------------------------------------------------------

void _AutoEvent::SetEQPStatus(int iState, bool bOnOff)
{
	m_iEqpStatus |= iState;
	if( true != bOnOff )
	{
		m_iEqpStatus -= iState;
	}
}
//---------------------------------------------------------------------------

// Kevin add report EQP Status to CIM
void _AutoEvent::InitEQP_STATE()
{
	String Code = "";

	Flag_IFStateChange = false;

	s_Old_EQP_STATE.ioShutterOn = HWEngine->OnOff["SHUTTER_OPEN_CHECK"];
	s_Old_EQP_STATE.bLiftUp     = AutoStage->CheckLiftUp(Code);
	s_Old_EQP_STATE.bLinearLoadingPosSafty = AutoStage->CheckLinearSafePos2(Code);
	s_Old_EQP_STATE.bStageSafty            = AutoStage->CheckLoadingPos(Code);

	s_Now_EQP_STATE.ioShutterOn = HWEngine->OnOff["SHUTTER_OPEN_CHECK"];
	s_Now_EQP_STATE.bLiftUp     = AutoStage->CheckLiftUp(Code);
	s_Now_EQP_STATE.bLinearLoadingPosSafty = AutoStage->CheckLinearSafePos2(Code);
	s_Now_EQP_STATE.bStageSafty            = AutoStage->CheckLoadingPos(Code);
}
//---------------------------------------------------------------------------

void __fastcall _AutoEvent::ReportSVData(_JobData *Data)
{
	int iSVDataCount = 0;
	AnsiString sValue = "";
//	int iSVReportInterval = 60*30;
	int iSVReportInterval = 1;

	switch( Data->Seq )
	{
		case 0 :

//			ReadEnergyDataConfigFile();
			Data->Inc();
		break;

		case 1 :
			if( DMCIMComm->Connected ){
				Data->Inc();
            }
		break;

		case 2 :
			Data->SetDelay(100);
			Data->Inc();
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;

			for( int i = 0; i < FDCValue.Length; i++ )
			{
				sValue += FormatFloat("0.000", StrToFloatDef(FDCValue[i],0) ) + ",";
				iSVDataCount = i;
			}

			sValue = sValue.SubString(1, sValue.Length()-1 );  // to remove last comma
			DMCIMComm->FireEvent("SVID_SEND",IntToStr(iSVDataCount),sValue);
			Data->SetDelay(iSVReportInterval*1000);

//			for(int i = 0; i < UtilData.Length; i++)
//			{
//				sValue += FormatFloat("0.0", *UtilData[i].Value) + ",";
//				iSVDataCount = i;
//			}
//
//			sValue = sValue.SubString(1, sValue.Length()-1 );  // to remove last comma
//
//			DMCIMComm->FireEvent("SVID_SEND",IntToStr(iSVDataCount),sValue);
//
//			Data->SetDelay(iSVReportInterval*1000);
//			Data->Seq--;
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2017.01.16 : Energy Data Management
void __fastcall _AutoEvent::ManageEnergyData(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
//			if( COMPORT->PORT_OPEN_CHECK["UTILITY"] == false )
//			{
//				LogEqp->AddLog("UTILITY Comport is not open ... Record Energy Data Stop.");
//				Data->Stop();
//			}
			CheckRecordPath();
			Data->Inc();
		break;

		case 1 :
			if( GetCurrentTime() - mFormerCheckTime > (miCheckInterval*1000) )
			{
				Data->Inc();
				mFormerCheckTime = GetCurrentTime();
			}
		break;

		case 2 :
			MakeRecordFile();
			Data->Inc();
		break;

		case 3 :
			SaveRecordData();
			CurDate = Now();
			Data->Seq = 1;
		break;
    }
}
//---------------------------------------------------------------------------

// Kevin 2017.01.16 : Energy Data Management
void _AutoEvent::CheckRecordPath()
{
	mpCR->Enter();
	try
	{
		String sPath = ExtractFilePath(Application->ExeName) + "RecordUtilityData";
	    if( DirectoryExists(sPath) == false )
		{
	    	ForceDirectories(sPath);
		}
	}
	__finally
	{
        mpCR->Leave();
	}
}
//---------------------------------------------------------------------------

// Kevin 2017.01.16 : Energy Data Management
void _AutoEvent::MakeRecordFile()
{
	mpCR->Enter();
	try
	{
		String dir = "RecordUtilityData\\" + CurDate.FormatString("yyyy") + "\\";
		if(true != DirectoryExists(dir)){
			CreateDir(dir);
		}

		String filename = "UtilityRecordData_" + CurDate.FormatString("yyyy-mm-dd") + ".ini";
		if( FileExists(dir + filename) == false )
		{
	    	CurDate = Now();
			std::auto_ptr <TStringList > sList(new TStringList);

			for( int i = 0; i < UtilData.Length; i++ )
			{
				sList->Add("[" + UtilData[i].Name + "]");
				sList->Add("StartTime=" + FormatDateTime("hh:mm:ss",Now()));
				float b = *UtilData[i].Value;
				sList->Add("StartValue=" + FormatFloat("0.0",*UtilData[i].Value));
//	    		sList->Add("ProcessTime(Hour)=");
	    		sList->Add("EndTime=");
				sList->Add("EndValue=");
				sList->Add("UsedValue=");
				sList->Add("----------------------------------------------------");
	    	}
			sList->SaveToFile(dir + filename);
		}
	}
	__finally
	{
		mpCR->Leave();
	}
}
//---------------------------------------------------------------------------

// Kevin 2017.01.16 : Energy Data Management
void _AutoEvent::SaveRecordData()
{
	mpCR->Enter();
	try
	{
		String dir = "RecordUtilityData\\" + CurDate.FormatString("yyyy") + "\\";
		String filename = "UtilityRecordData_" + CurDate.FormatString("yyyy-mm-dd") + ".ini";
		std::auto_ptr <TIniFile > iniF(new TIniFile(dir + filename));

		for( int i = 0; i < UtilData.Length; i++ )
		{
			String sStartValue 	= iniF->ReadString(UtilData[i].Name,"StartValue","");
			String sNowValue 	= FormatFloat("0.0",*UtilData[i].Value);
			iniF->WriteString(UtilData[i].Name,"EndTime",FormatDateTime("hh:mm:ss",Now()));
			iniF->WriteString(UtilData[i].Name,"EndValue",sNowValue);
			iniF->WriteString(UtilData[i].Name,"UsedValue", FloatToStr(StrToFloatDef(sNowValue,0) - StrToFloatDef(sStartValue,0)));
		}
	}
	__finally
	{
		mpCR->Leave();
	}
}
//---------------------------------------------------------------------------

// Kevin 2017.01.16 : Energy Data Management
void _AutoEvent::GetUtilityItemValue(String sItemName, float** value)
{
	for( int i=0; i<13; i++)
	{
		if( CommAccura->GetUtilNameGPS(i) == sItemName )
		{
			*value = &CommAccura->s_Accura[i].fData;
			return;
		}
	}

	for( int i=0; i<4; i++)
	{
		if( CommAccura->GetUtilNameUPS(i) == sItemName )
		{
			*value = &CommAccura->s_Accura[i+15].fData;
			return;
		}
	}

	for( int i = 0; i < MAX_I7107; i++ )
	{
		for( int j = 0; j < I7107Comm[i]->iQty; j++ )
		{
			if( I7107Comm[i]->s_7107[j].sName == sItemName )
			{
				*value = &I7107Comm[i]->s_7107[j].fData;
				return;
			}
		}
	}
}
//---------------------------------------------------------------------------

void _AutoEvent::ReadEnergyDataConfigFile()
{
	mpCR->Enter();

	TStringList * pSData = NULL;

	try
	{
		String sPath = ExtractFilePath(Application->ExeName) + "Ini\\Device\\UTILITY\\";
		String sFileName = "UtilityDataManagement.ini";

		std::auto_ptr <TIniFile > iniF(new TIniFile(sPath + sFileName));
		miCheckInterval = iniF->ReadInteger("Common","CheckInterval",1);

		std::auto_ptr<TStringList> UtilityList(new TStringList);
		UtilityList->StrictDelimiter = true;
		UtilityList->CommaText = iniF->ReadString("Record_Device","Name","");

		UtilData.Length = 0;

		for(int i = 0; i < UtilityList->Count; i++)
		{
			UtilData.Length++;
			UtilData[i].Name  = UtilityList->Strings[i];
			GetUtilityItemValue(UtilityList->Strings[i], &UtilData[i].Value);
		}
	}
	__finally
	{
        mpCR->Leave();
	}
}
//---------------------------------------------------------------------------

void __fastcall _AutoEvent::PIO_Watch(_JobData *Data)
{
	String code = "";
	bool chk1 = AutoStage->CheckLinearSafePos1(code);
	bool chk2 = AutoStage->CheckLoadingPos(code);
	bool chk3 = AutoStage->CheckLoadingReadyPos(code);
	bool chk4 = AutoStage->CheckLiftUp(code);
	bool chk5 = AutoStage->CheckAlignPull(code);
	bool chk6 = AutoStage->CheckGuidePull(code);
	bool chk7 = AutoStage->CheckShutterOpen(code);
//	bool chk8 = AutoStage->CheckRearGantry(code);

	if( chk1 && chk2 && chk3 && chk4 && chk5 && chk6 && chk7 )// && chk8)
	{
		// 180601 fixed by james ( IO Not Exist but Need to fix it )
		//HWEngine->OnOff["LOADER_OUT_LIFTPIN_UP"] = ioOn;
		SET_IO["LOADER_LOWER_ALIVE"] 		= ioOn;
		SET_IO["LOADER_LOWER_NET_READY"] 	= ioOn;
		SET_IO["LOADER_LOWER_VIOLATION1"] 	= ioOn;
		SET_IO["LOADER_LOWER_VIOLATION2"] 	= ioOn;
		SET_IO["EQ_REQUEST"] 				= ioOn;
		SET_IO["EQ_LIGHT_CUTAIN_STATUS"] 	= ioOn;
	}
	else
	{
		//HWEngine->OnOff["LOADER_OUT_LIFTPIN_UP"] = ioOff;
		SET_IO["LOADER_LOWER_ALIVE"] 		= ioOff;
		SET_IO["LOADER_LOWER_NET_READY"] 	= ioOff;
		SET_IO["LOADER_LOWER_VIOLATION1"] 	= ioOff;
		SET_IO["LOADER_LOWER_VIOLATION2"] 	= ioOff;
		SET_IO["EQ_REQUEST"] 				= ioOff;
		SET_IO["EQ_LIGHT_CUTAIN_STATUS"] 	= ioOff;
	}

	SET_IO["LOADER_LOWER_EMO"] = ioOn;
//	SET_IO["LOADER_LOWER_EMO2"] = ioOn;

	/*
	if( chk7 )	{	SET_IO["LOADER_OUT_SHUTTER_OPEN"] = ioOn;	}
	else		{	SET_IO["LOADER_OUT_SHUTTER_OPEN"] = ioOff;	}
	*/
}
//---------------------------------------------------------------------------

void __fastcall _AutoEvent::X_Ray_Ionizer_Interlock(_JobData *Data)
{
	if( JobDataList->GetState("AutoRunSeq") != jbsRun ) 	// 0: Maint Mode, 1: Auto Mode	 	//
	{
		SET_IO["X-RAY_REMOTE_ON"] = ioOff;
	}
}
//---------------------------------------------------------------------------

void _AutoEvent::SetIO(String sIOName, bool bSET)
{
	if( true == HWEngine->IOExist[sIOName] ){
		HWEngine->OnOff[sIOName] = (_IOOnOff) bSET;
	}
}
//---------------------------------------------------------------------------
