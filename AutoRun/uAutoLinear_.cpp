//---------------------------------------------------------------------------

#pragma hdrstop

#include "uAutoLinear.h"

#include "uHWCommon.h"
#include "uHWEngineObject.h"
#include "uLogCommon.h"
#include "uCommon.h"

#include "uDMCIMComm.h"

#include "uSimulEvent.h"

#include "uAutoStage.h"
#include "uAutoTester.h"
#include "uAutoRun.h"

#include "uXMLPosData.h"
#include "uXMLRunData.h"
#include "uXMLEtcData.h"
#include "uXMLSpeedData.h"
#include "uXMLAlignData.h"
#include "uXMLTipCleaning.h"
#include "uXMLPPID_4Head2.h"
#include "uXMLGoldPlate.h"
#include "uXMLTimeData.h"
#include "uFrmAlarm_CSOT.h"
#include "uHCSeq.h"

#include "math.h"
#include "clsEMSInterlock.h"
#include "dm_FDC.h"
#include "dm_MCC.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

_AutoLinear *AutoLinear;

_AutoLinear::_AutoLinear()
{
	JobDataList->Add("AllProbeCardUpSeparate"		, jbl10			, &AllProbeCardUpSeparate	);
	JobDataList->Add("AllProbeCardUpReady"			, jbl10			, &AllProbeCardUpReady		);

	JobDataList->Add("FLFocusReady"					, jbl10			, &FLFocusReady				);
	JobDataList->Add("FRFocusReady"					, jbl10			, &FRFocusReady				);
	JobDataList->Add("RLFocusReady"					, jbl10			, &RLFocusReady				);
	JobDataList->Add("RRFocusReady"					, jbl10			, &RRFocusReady				);

	JobDataList->Add("ProgramStartPowerOnInit"    		, jbl1      , &ProgramStartPowerOnInit);
	JobDataList->Add("PowerOnInit"					, jbl1			, &PowerOnInit				);
	JobDataList->Add("PowerOffInit"					, jbl1			, &PowerOffInit				);
		
	JobDataList->Add("AmpCheck"						, jbl1			, &AmpCheck					);
		
	JobDataList->Add("FRTipMotorDefault"			, jbl10			, &FRTipMotorDefault		);
	JobDataList->Add("RRTipMotorDefault"			, jbl10			, &RRTipMotorDefault		);

	JobDataList->Add("SemiAutoRun"					, jbl10			, &SemiAutoRun				);

	JobDataList->Add("NaviCalculation"				, jbl1			,&NaviCalculation			);
	// Kevin 2016.01.26 : Modify (프로그램 느려짐 현상 때문에 수정)
	JobDataList->Add("NaviCalculationDev"			, jbl1			,&NaviCalculationDev		);

	JobDataList->AddVariable("SemiAutoRun"			, "PPID"		, 0							);
	JobDataList->AddVariable("SemiAutoRun"			, "REPEAT"		, 0							);
	JobDataList->AddVariable("SemiAutoRun"			, "ALIGN"		, 0							);
	JobDataList->AddVariable("SemiAutoRun"			, "Tester"		, 0							);
	JobDataList->AddVariable("SemiAutoRun"			, "ContactSkip"	, 0							);
	JobDataList->AddVariable("SemiAutoRun"			, "RepeatCnt"	, 0							);
	JobDataList->AddVariable("SemiAutoRun"			, "RepeatCurCnt", 0							);

	JobDataList->Add("MoveLinearAll"				, jbl10			, &MoveLinearAll			);
	JobDataList->AddVariable("MoveLinearAll"		, "FL"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "FR"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "FG"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "RL"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "RR"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "RG"			, mvaNone					);
	
	JobDataList->Add("MoveLinearAllSubSite"			, jbl10			, &MoveLinearAllSubSite		);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "FL"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "FR"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "FG"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "RL"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "RR"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "RG"			, mvaNone					);

	JobDataList->Add("FLContact"					, jbl10			, &FLContact				);
	JobDataList->Add("FRContact"					, jbl10			, &FRContact				);
	JobDataList->Add("RLContact"					, jbl10			, &RLContact				);
	JobDataList->Add("RRContact"					, jbl10			, &RRContact				);
	
	JobDataList->Add("FLContactReady"				, jbl10			, &FLContactReady     		);
	JobDataList->Add("FRContactReady"				, jbl10			, &FRContactReady     		);
	JobDataList->Add("RLContactReady"				, jbl10			, &RLContactReady     		);
	JobDataList->Add("RRContactReady"				, jbl10			, &RRContactReady     		);
	
	JobDataList->Add("FLSeparate"					, jbl10			, &FLSeparate				);
	JobDataList->Add("FRSeparate"					, jbl10			, &FRSeparate				);
	JobDataList->Add("RLSeparate"					, jbl10			, &RLSeparate				);
	JobDataList->Add("RRSeparate"					, jbl10			, &RRSeparate				);
	
	JobDataList->Add("FLReady"						, jbl10			, &FLReady					);
	JobDataList->Add("FRReady"						, jbl10			, &FRReady					);
	JobDataList->Add("RLReady"						, jbl10			, &RLReady					);
	JobDataList->Add("RRReady"						, jbl10			, &RRReady					);


	JobDataList->Add("BuzzerTowerAlarm"				, jbl4			, &BuzzerTowerAlarm 		);
	JobDataList->Add("BuzzerTowerIdle"				, jbl4			, &BuzzerTowerIdle  		);
	JobDataList->Add("BuzzerTowerRun"				, jbl4			, &BuzzerTowerRun   		);
	JobDataList->Add("BuzzerTowerMaint"				, jbl4			, &BuzzerTowerMaint 		);
	JobDataList->Add("BuzzerTowerPause"				, jbl4			, &BuzzerTowerPause 		);

	// JJangse 2019.05.23 : Warning Buzzer Modify
	JobDataList->Add("BuzzerTowerWaring"			, jbl4			, &BuzzerTowerWaring 		);

	// 180506 fixed by JJangse
	JobDataList->Add("BuzzerTowerOnline"     		, jbl4      	, &BuzzerTowerOnline 		);
	JobDataList->Add("BuzzerTowerOffline"    		, jbl4      	, &BuzzerTowerOffline 		);

	
	JobDataList->Add("BuzzerTowerCIMMessage" 		, jbl4			, &BuzzerTowerCIMMessage 	);
	JobDataList->Add("EMGCheck"              		, jbl1			, &EMGCheck					);

	JobDataList->Add("ResetLinearPLC"        , jbl4      , &ResetLinearPLC);
	JobDataList->Add("ResetEMG"              , jbl4      , &ResetEMG);

	JobDataList->Add("PowerAllOff" , jbl4      , &PowerAllOff);

	// Kevin Add : Linear Distance
	JobDataList->Add("LinearDistanceCalculation"	, jbl4			, &LinearDistanceCalculation);

	//jeonjaehoon 20171115 : Linear amp Reset
	JobDataList->Add("LinearReset"					, jbl1			, &LinearReset				);

}
//---------------------------------------------------------------------------

_AutoLinear::~_AutoLinear()
{

}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckFLContact()
{
	if (HWEngine->EdgeGet("FRONT_LEFT_PROBER", 3) == false ) return false;
	else                                                     return true;
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckFRContact()
{
	if (HWEngine->EdgeGet("FRONT_RIGHT_PROBER", 3) == false ) return false;
	else                                                      return true;
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckRLContact()
{
	if (HWEngine->EdgeGet("REAR_LEFT_PROBER", 3) == false )  return false;
	else                                                     return true;
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckRRContact()
{
	if (HWEngine->EdgeGet("REAR_RIGHT_PROBER", 3) == false ) return false;
	else                                                     return true;
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckFLHeadSafty()
{
	return HWEngine->OnOff["FL_HEAD_SAFETY_POS"];
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckFRHeadSafty()
{
	return HWEngine->OnOff["FR_HEAD_SAFETY_POS"];
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckRLHeadSafty()
{
	return HWEngine->OnOff["RL_HEAD_SAFETY_POS"];
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckRRHeadSafty()
{
	return HWEngine->OnOff["RR_HEAD_SAFETY_POS"];
}
//---------------------------------------------------------------------------

// Kevin modify 2014.04.03 : Loading / Unloading Position change
bool _AutoLinear::CheckGantryLoadingSafty()
{
	float fgpos		 = HWEngine->ReadLP["FRONT_GANTRY"];
	float rgpos		 = HWEngine->ReadLP["REAR_GANTRY"];

	float fgAvoidPos = PosData->GetPosData("LINEAR_AVOID2", "Front", "Gantry");
	float rgAvoidPos = PosData->GetPosData("LINEAR_AVOID2", "Rear",  "Gantry");

	bool ret5, ret6;

	if( fgpos > fgAvoidPos - 100 && fgpos < fgAvoidPos + 100 )
	{
		ret5 = true;
	}
	else
	{
		ret5 = false;
	}

	if( rgpos > rgAvoidPos - 100 && rgpos < rgAvoidPos + 100 )
	{
		ret6 = true;
	}
	else
	{
		ret6 = false;
	}

	_IOOnOff ret1 = HWEngine->OnOff["FL_HEAD_SAFETY_POS"];
	_IOOnOff ret2 = HWEngine->OnOff["FR_HEAD_SAFETY_POS"];
	_IOOnOff ret3 = HWEngine->OnOff["RL_HEAD_SAFETY_POS"];
	_IOOnOff ret4 = HWEngine->OnOff["RR_HEAD_SAFETY_POS"];//

	if( ret1 == ioOn && ret2 == ioOn && ret3 == true && ret4 == true && ret5 == true && ret6 == true )
	{
		return true;
	}
	else
	{
		return false;
	}
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckProbeCardContact(String &Code)
{
	Code = "";
	if( CheckFLContact() == true ) Code = "2060";
	if( CheckFRContact() == true ) Code = "2062";
	if( CheckRLContact() == true ) Code = "2063";
	if( CheckRRContact() == true ) Code = "2065";

	if (Code != "")
	{
		return true;
	}
	return false;
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckProbeCardPLimit(String &Code)
{
	Code = "";
	if (HWEngine->LimitOnPositive["FRONT_LEFT_PROBER"  ] == true) Code = "2060";
	if (HWEngine->LimitOnPositive["FRONT_RIGHT_PROBER" ] == true) Code = "2062";
	if (HWEngine->LimitOnPositive["REAR_LEFT_PROBER"   ] == true) Code = "2063";
	if (HWEngine->LimitOnPositive["REAR_RIGHT_PROBER"  ] == true) Code = "2065";

	if (Code != "")
	{
		return true;
	}
	return false;
}
//---------------------------------------------------------------------------

// Kevin Add : Linear Distance
float __fastcall _AutoLinear::MicroMToKM(float Value)
{
	return Value / 1000000000;
}
//---------------------------------------------------------------------------

// Kevin Add : Linear Distance
void __fastcall _AutoLinear::LinearDistanceLoad()
{
	EtcData->SetDefaultPath = "DATASECTION|LINEAR_DISTANCE";

	s_LinDistance.FL = StrToFloat(EtcData->Value["Front left"  ]["Value"]);
	s_LinDistance.FR = StrToFloat(EtcData->Value["Front right" ]["Value"]);
	s_LinDistance.FG = StrToFloat(EtcData->Value["Front gantry"]["Value"]);
	s_LinDistance.RL = StrToFloat(EtcData->Value["Rear left"   ]["Value"]);
	s_LinDistance.RR = StrToFloat(EtcData->Value["Rear right"  ]["Value"]);
	s_LinDistance.RG = StrToFloat(EtcData->Value["Rear gantry" ]["Value"]);
}
//---------------------------------------------------------------------------

// Kevin Add : Linear Distance
void __fastcall _AutoLinear::LinearDistanceCalculation(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			s_LinDistance_Old.FL = HWEngine->ReadLP["FRONT_LEFT_HEAD"	];
			s_LinDistance_Old.FR = HWEngine->ReadLP["FRONT_RIGHT_HEAD"	];
			s_LinDistance_Old.FG = HWEngine->ReadLP["FRONT_GANTRY"		];
			s_LinDistance_Old.RL = HWEngine->ReadLP["REAR_LEFT_HEAD"	];
			s_LinDistance_Old.RR = HWEngine->ReadLP["REAR_RIGHT_HEAD"	];
			s_LinDistance_Old.RG = HWEngine->ReadLP["REAR_GANTRY"		];

			LinearDistanceLoad();
			Data->Inc();
		break;

		case 1 :
			Data->SetTimeOut(10000);
			Data->Inc();
		break;

		case 2 :
			if( Data->CheckTimeOut() == true )
			{
				EtcData->SetDefaultPath = "DATASECTION|LINEAR_DISTANCE";

				EtcData->Value["Front left"  ]["Value"] = FloatToStr(s_LinDistance.FL);
				EtcData->Value["Front right" ]["Value"] = FloatToStr(s_LinDistance.FR);
				EtcData->Value["Front gantry"]["Value"] = FloatToStr(s_LinDistance.FG);
				EtcData->Value["Rear left"   ]["Value"] = FloatToStr(s_LinDistance.RL);
				EtcData->Value["Rear right"  ]["Value"] = FloatToStr(s_LinDistance.RR);
				EtcData->Value["Rear gantry" ]["Value"] = FloatToStr(s_LinDistance.RG);

				EtcData->Save();

				Data->Seq = 1;
			}
		break;
	}

	float SUM;

	SUM = fabs(s_LinDistance_Old.FL - HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	SUM = MicroMToKM(SUM);;
	s_LinDistance.FL = s_LinDistance.FL + SUM;

	SUM = fabs(s_LinDistance_Old.FR - HWEngine->ReadLP["FRONT_RIGHT_HEAD"]);
	SUM = MicroMToKM(SUM);;
	s_LinDistance.FR = s_LinDistance.FR + SUM;

	SUM = fabs(s_LinDistance_Old.FG - HWEngine->ReadLP["FRONT_GANTRY"]);
	SUM = MicroMToKM(SUM);;
	s_LinDistance.FG = s_LinDistance.FG + SUM;

	SUM = fabs(s_LinDistance_Old.RL - HWEngine->ReadLP["REAR_LEFT_HEAD"]);
	SUM = MicroMToKM(SUM);;
	s_LinDistance.RL = s_LinDistance.RL + SUM;

	SUM = fabs(s_LinDistance_Old.RR - HWEngine->ReadLP["REAR_RIGHT_HEAD"]);
	SUM = MicroMToKM(SUM);;
	s_LinDistance.RR = s_LinDistance.RR + SUM;

	SUM = fabs(s_LinDistance_Old.RG - HWEngine->ReadLP["REAR_GANTRY"]);
	SUM = MicroMToKM(SUM);;
	s_LinDistance.RG = s_LinDistance.RG + SUM;


	s_LinDistance_Old.FL = HWEngine->ReadLP["FRONT_LEFT_HEAD"	];
	s_LinDistance_Old.FR = HWEngine->ReadLP["FRONT_RIGHT_HEAD"	];
	s_LinDistance_Old.FG = HWEngine->ReadLP["FRONT_GANTRY"		];
	s_LinDistance_Old.RL = HWEngine->ReadLP["REAR_LEFT_HEAD"	];
	s_LinDistance_Old.RR = HWEngine->ReadLP["REAR_RIGHT_HEAD"	];
	s_LinDistance_Old.RG = HWEngine->ReadLP["REAR_GANTRY"		];
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::AllProbeCardUpSeparate(_JobData *Data)
{
	String Code   = "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] All probe card up separate");

			JobDataList->Start("FLSeparate");
			JobDataList->Start("FRSeparate");
			JobDataList->Start("RLSeparate");
			JobDataList->Start("RRSeparate");

			Data->Seq = 10;
		break;

		case 10 :
			if( JobDataList->GetState("FLSeparate") != jbsNone ) break;
			if( JobDataList->GetState("FRSeparate") != jbsNone ) break;
			if( JobDataList->GetState("RLSeparate") != jbsNone ) break;
			if( JobDataList->GetState("RRSeparate") != jbsNone ) break;

			if( CheckProbeCardContact(Code) == true )
			{
				Data->Alarm(Code);
				break;
			}
			LogEqp->AddLog("Prober card edge sensor check .. Ok");

			LogEqp->AddLog("[END] All probe card up separate");

			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::AllProbeCardUpReady(_JobData *Data)
{
	String Code   = "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] All probe card up ready");

			JobDataList->Start("FLReady");
			JobDataList->Start("FRReady");
			JobDataList->Start("RLReady");
			JobDataList->Start("RRReady");

			Data->Seq = 10;
		break;

		case 10 :
			if( JobDataList->GetState("FLReady") != jbsNone ) break;
			if( JobDataList->GetState("FRReady") != jbsNone ) break;
			if( JobDataList->GetState("RLReady") != jbsNone ) break;
			if( JobDataList->GetState("RRReady") != jbsNone ) break;

			if( CheckProbeCardContact(Code) == true )
			{
				Data->Alarm(Code);
				break;
			}
			LogEqp->AddLog("Prober card edge sensor check .. Ok");

			LogEqp->AddLog("[END] All probe card up ready");

			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FLFocusReady(_JobData *Data)
{
	float Speed = 0;
	float newPos = 0;

	String sTmp;

	switch( Data->Seq )
	{
		case 0 :
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
    		HWEngine->Speed["FRONT_LEFT_CAMERA"] = Speed;
    		LogEqp->AddLog("[START] FL focus ready ");
    		Data->Seq = 10;
		break;

		case 10 :
			if (HWEngine->IsMoving["FRONT_LEFT_CAMERA"] == true) break;

			Data->SetTimeCheck();
			LogTime->AddLog("[FL_FOCUS_READY][TIME_CHECK] Time check start ");

			newPos = PosData->GetPosData("FRONT_LEFT_POS", "Camera focus ready" , "Value");
    		HWEngine->Move["FRONT_LEFT_CAMERA"] = newPos;
    		LogEqp->AddLog("[CMD] FL camera move : " + FormatFloat("0.0", newPos));
    		Data->Seq++;
		break;

		case 11 :
			if (HWEngine->IsMoving["FRONT_LEFT_CAMERA"] == true) break;

			sTmp = IntToStr( Data->GetTimeCheck() );
			LogTime->AddLog("[FL_FOCUS_READY][TIME_CHECK] FL focus ready time : " + sTmp );

    		LogEqp->AddLog("[END] FL focus ready");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRFocusReady(_JobData *Data)
{
	float Speed = 0;
	float newPos = 0;

	String sTmp;

	switch( Data->Seq )
	{
		case 0 :
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
    		HWEngine->Speed["FRONT_RIGHT_CAMERA"] = Speed;
    		LogEqp->AddLog("[START] FR focus ready ");
			Data->Seq = 10;
		break;

		case 10 :
			if (HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] == true) break;

			Data->SetTimeCheck();
//			LogTime->AddLog("[FR_FOCUS_READY][TIME_CHECK] Time check start ");

			newPos = PosData->GetPosData("FRONT_RIGHT_POS", "Camera focus ready" , "Value");
    		HWEngine->Move["FRONT_RIGHT_CAMERA"] = newPos;
    		LogEqp->AddLog("[CMD] FR camera move : " + FormatFloat("0.0", newPos));
    		Data->Seq++;
		break;

		case 11 :
			if (HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] == true) break;

			sTmp = IntToStr( Data->GetTimeCheck() );
			LogTime->AddLog("[FR_FOCUS_READY][TIME_CHECK] FR focus ready time : " + sTmp );

    		LogEqp->AddLog("[END] FR focus ready");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RLFocusReady(_JobData *Data)
{
	float Speed = 0;
	float newPos = 0;

	String sTmp;
	switch( Data->Seq )
	{
		case 0 :
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
    		HWEngine->Speed["REAR_LEFT_CAMERA"] = Speed;
    		LogEqp->AddLog("[START] RL focus ready ");
    		Data->Seq = 10;
		break;

		case 10 :
			if (HWEngine->IsMoving["REAR_LEFT_CAMERA"] == true) break;

			Data->SetTimeCheck();

			newPos = PosData->GetPosData("REAR_LEFT_POS", "Camera focus ready" , "Value");
    		HWEngine->Move["REAR_LEFT_CAMERA"] = newPos;
    		LogEqp->AddLog("[CMD] RL camera move : " + FormatFloat("0.0", newPos));
			Data->Seq++;
		break;

		case 11 :
			if (HWEngine->IsMoving["REAR_LEFT_CAMERA"] == true) break;

			sTmp = IntToStr( Data->GetTimeCheck() );
			LogTime->AddLog("[RL_FOCUS_READY][TIME_CHECK] RL focus ready time : " + sTmp );

    		LogEqp->AddLog("[END] RL focus ready");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRFocusReady(_JobData *Data)
{
	float Speed = 0;
	float newPos = 0;
    String sTmp;
	switch( Data->Seq )
	{
		case 0 :
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
    		HWEngine->Speed["REAR_RIGHT_CAMERA"] = Speed;
    		LogEqp->AddLog("[START] RR focus ready ");
    		Data->Seq = 10;
		break;

		case 10 :
			if (HWEngine->IsMoving["REAR_RIGHT_CAMERA"] == true) break;

			Data->SetTimeCheck();
			newPos = PosData->GetPosData("REAR_RIGHT_POS", "Camera focus ready" , "Value");
    		HWEngine->Move["REAR_RIGHT_CAMERA"] = newPos;
    		LogEqp->AddLog("[CMD] RR camera move : " + FormatFloat("0.0", newPos));
    		Data->Seq++;
		break;

		case 11 :
			if (HWEngine->IsMoving["REAR_RIGHT_CAMERA"] == true) break;

			sTmp = IntToStr( Data->GetTimeCheck() );
			LogTime->AddLog("[RR_FOCUS_READY][TIME_CHECK] RR focus ready time : " + sTmp );

			LogEqp->AddLog("[END] RR focus ready");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

String   _AutoLinear::AmpAlarm()
{
	WideString tmp;

	WideString Result;
	String AlarmCode = "";
	// open loop error check
	tmp = "M138 M238 M338 M438 M538 M638 M738 M838";

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if (HWEngine->Command("M138") == "1")	{	AlarmCode = "2204";	}
		if (HWEngine->Command("M238") == "1")	{	AlarmCode = "2205";	}
		if (HWEngine->Command("M338") == "1")	{	AlarmCode = "2200";	}
		if (HWEngine->Command("M438") == "1")	{	AlarmCode = "2208";	}
		if (HWEngine->Command("M538") == "1")	{	AlarmCode = "2201";	}
		if (HWEngine->Command("M638") == "1")	{	AlarmCode = "2206";	}
		if (HWEngine->Command("M738") == "1")	{	AlarmCode = "2207";	}
		if (HWEngine->Command("M838") == "1")	{	AlarmCode = "2202";	}
	}

	// following error check
	tmp = "M142 M242 M342 M442 M542 M642 M742 M842";

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if (HWEngine->Command("M142") == "1")	{	AlarmCode = "2214";	}
		if (HWEngine->Command("M242") == "1")	{	AlarmCode = "2215";	}
		if (HWEngine->Command("M342") == "1")	{	AlarmCode = "2210";	}
		if (HWEngine->Command("M442") == "1")	{	AlarmCode = "2218";	}
		if (HWEngine->Command("M542") == "1")	{	AlarmCode = "2211";	}
		if (HWEngine->Command("M642") == "1")	{	AlarmCode = "2216";	}
		if (HWEngine->Command("M742") == "1")	{	AlarmCode = "2217";	}
		if (HWEngine->Command("M842") == "1")	{	AlarmCode = "2212";	}
	}

	// amp fault check
	tmp = "M143 M243 M343 M443 M543 M643 M743 M843";

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if (HWEngine->Command("M143") == "1")	{	AlarmCode = "2224";	}
		if (HWEngine->Command("M243") == "1")	{	AlarmCode = "2225";	}
		if (HWEngine->Command("M343") == "1")	{	AlarmCode = "2220";	}
		if (HWEngine->Command("M443") == "1")	{	AlarmCode = "2228";	}
		if (HWEngine->Command("M543") == "1")	{	AlarmCode = "2221";	}
		if (HWEngine->Command("M643") == "1")	{	AlarmCode = "2226";	}
		if (HWEngine->Command("M743") == "1")	{	AlarmCode = "2227";	}
		if (HWEngine->Command("M843") == "1")	{	AlarmCode = "2222";	}
	}

	return AlarmCode;
}
//---------------------------------------------------------------------------

String _AutoLinear::AmpAlarmOpenloop()
{
	WideString tmp;
	WideString Result;
	String AlarmCode = "";

	// open loop error check
	tmp = "M138 M238 M338 M438 M538 M638 M738 M838";

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if (HWEngine->Command("M138") == "1")	{	AlarmCode = "2204";	}
		if (HWEngine->Command("M238") == "1")	{	AlarmCode = "2205";	}
		if (HWEngine->Command("M338") == "1")	{	AlarmCode = "2200";	}
		if (HWEngine->Command("M438") == "1")	{	AlarmCode = "2201";	}
		if (HWEngine->Command("M538") == "1")	{	AlarmCode = "2206";	}
		if (HWEngine->Command("M638") == "1")	{	AlarmCode = "2207";	}
		if (HWEngine->Command("M738") == "1")	{	AlarmCode = "2202";	}
		if (HWEngine->Command("M838") == "1")	{	AlarmCode = "2203";	}
	}

	return AlarmCode;
}
//---------------------------------------------------------------------------

String _AutoLinear::AmpAlarmfollowing()
{
	WideString tmp;
	WideString Result;
	String AlarmCode = "";

	// following error check
	tmp = "M142 M242 M342 M442 M542 M642 M742 M842";

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if (HWEngine->Command("M142") == "1")	{	AlarmCode = "2214";	}
		if (HWEngine->Command("M242") == "1")	{	AlarmCode = "2215";	}
		if (HWEngine->Command("M342") == "1")	{	AlarmCode = "2210";	}
		if (HWEngine->Command("M442") == "1")	{	AlarmCode = "2211";	}
		if (HWEngine->Command("M542") == "1")	{	AlarmCode = "2216";	}
		if (HWEngine->Command("M642") == "1")	{	AlarmCode = "2217";	}
		if (HWEngine->Command("M742") == "1")	{	AlarmCode = "2212";	}
		if (HWEngine->Command("M842") == "1")	{	AlarmCode = "2213";	}
	}

	return AlarmCode;
}
//---------------------------------------------------------------------------

String _AutoLinear::AmpAlarmAmpfault()
{
	WideString tmp;
	WideString Result;
	String AlarmCode = "";

	// amp fault check
	tmp = "M143 M243 M343 M443 M543 M643 M743 M843";

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if (HWEngine->Command("M143") == "1")	{	AlarmCode = "2224";	}
		if (HWEngine->Command("M243") == "1")	{	AlarmCode = "2225";	}
		if (HWEngine->Command("M343") == "1")	{	AlarmCode = "2220";	}
		if (HWEngine->Command("M443") == "1")	{	AlarmCode = "2221";	}
		if (HWEngine->Command("M543") == "1")	{	AlarmCode = "2226";	}
		if (HWEngine->Command("M643") == "1")	{	AlarmCode = "2227";	}
		if (HWEngine->Command("M743") == "1")	{	AlarmCode = "2222";	}
		if (HWEngine->Command("M843") == "1")	{	AlarmCode = "2223";	}
	}

	return AlarmCode;
}
//---------------------------------------------------------------------------
// JJangse 2018.06.30 : Linear AmpError
void _AutoLinear ::LinearPowerOff()
{
	JobDataList->StopLevel(jbl10);
	HWEngine->AllStop();

//	HWEngine->Command("^11");
	HWEngine->Command("^D");
	HWEngine->Command("^K");
	Sleep(200);
	HWEngine->Command("dis plc 0..31");
	HWEngine->Command("$$$");
    HWEngine->AllStop();

	if(HWEngine->IOExist["LIN_POWER1"]) HWEngine->OnOff["LIN_POWER1"] = ioOff;
	if(HWEngine->IOExist["LIN_POWER2"]) HWEngine->OnOff["LIN_POWER2"] = ioOff;
	if(HWEngine->IOExist["LIN_POWER3"]) HWEngine->OnOff["LIN_POWER3"] = ioOff;
	if(HWEngine->IOExist["LIN_MOTOR_OUTPUT_POWER"]) HWEngine->OnOff["LIN_MOTOR_OUTPUT_POWER"] = ioOff;
	if(HWEngine->IOExist["LIN_AMP1_CTRL_ON"]) HWEngine->OnOff["LIN_AMP1_CTRL_ON"] = ioOff;
	LogEqp->AddLog("LinearPowerOff - End");
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::AmpCheck(_JobData *Data)
{
	String Code;

	switch(Data->Seq)
    {
		case 0:
			Data->SetDelay(250) ;
            Data->Inc();
		break;

        case 1:
			if (Data->CheckDelay() == false) break;

			Code = AmpAlarmOpenloop();
			if( Code != "" )
			{
				Data->Alarm(Code);
				LinearPowerOff();	// JJangse 2018.06.30 : Linear AmpError
				String LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0"; // Mx45 = HOME Variable
				HWEngine->Command(LinCmd);
				break;
			}

			Data->SetDelay(250);
			Data->Inc();
		break;

		case 2:
			if (Data->CheckDelay() == false) break;

			Code = AmpAlarmfollowing();
			if( Code != "" )
			{
				Data->Alarm(Code);
				LinearPowerOff();	// JJangse 2018.06.30 : Linear AmpError
				String LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0"; // Mx45 = HOME Variable
				HWEngine->Command(LinCmd);
				break;
			}

			Data->SetDelay(250);
			Data->Inc();
		break;

		case 3:
			if (Data->CheckDelay() == false) break;

			Code = AmpAlarmAmpfault();
			if( Code != "" )
			{
				Data->Alarm(Code);
				LinearPowerOff();	// JJangse 2018.06.30 : Linear AmpError
				String LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0"; // Mx45 = HOME Variable
				HWEngine->Command(LinCmd);
				break;
			}

			Data->SetDelay(1000);
			Data->Seq = 0;
		break;
	}
}
//---------------------------------------------------------------------------

//HEEHO : ¿ÀÁ÷ JOG ¸ðµå ÀÏ¶§¸¸ »ç¿ë
bool _AutoLinear::LinearMoveCheck(_JobData *Data, String &Code)
{
	float Pos, N_Pos, P_Pos;
	Variant NONE = "NONE";
	Code = "";

	// limit position set
	if ( ChkTypeStr(Data->Variable["FL"]) != true || Data->Variable["FL"] != NONE )
	{
		if( ChkTypeStr(Data->Variable["FL"]) == true )	Pos     = StrToFloat(Data->Variable["FL"]);
		else											Pos		= Data->Variable["FL"];

		N_Pos   = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left" ]["Negative"]);
		P_Pos	= HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-right"]["Value"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Front left position(%f) < front left N-Limit (%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2030";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Front left position(%f) > front right position (%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2030";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["FR"]) != true || Data->Variable["FR"] != NONE )
	{
		if( ChkTypeStr(Data->Variable["FR"]) == true )	Pos     = StrToFloat(Data->Variable["FR"]);
		else											Pos		= Data->Variable["FR"];

		N_Pos   = HWEngine->ReadLP["FRONT_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-right"]["Value"]);
		P_Pos	= StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front right" ]["Positive"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Front right position(%f) < front left position(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2032";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Front right position(%f) > front right positive limit(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2032";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["RL"]) != true || Data->Variable["RL"] != NONE )
	{
		if( ChkTypeStr(Data->Variable["RL"]) == true )	Pos     = StrToFloat(Data->Variable["RL"]);
		else											Pos		= Data->Variable["RL"];

		N_Pos   = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left" ]["Negative"]);
		P_Pos	  = HWEngine->ReadLP["REAR_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-right"]["Value"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Rear left position(%f) < Rear left N-Limit(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2034";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Rear left position(%f) > Rear right position(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2034";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["RR"]) != true || Data->Variable["RR"] != NONE )
	{
		if( ChkTypeStr(Data->Variable["RR"]) == true )	Pos     = StrToFloat(Data->Variable["RR"]);
		else											Pos		= Data->Variable["RR"];

		N_Pos   = HWEngine->ReadLP["REAR_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-right"]["Value"]);
		P_Pos	= StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear right" ]["Positive"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Rear right position(%f) < Rear left position(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2036";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Rear right position(%f) > Rear right P-Limit(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2036";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["FG"]) != true || Data->Variable["FG"] != NONE )
	{
		if( ChkTypeStr(Data->Variable["FG"]) == true )	Pos     = StrToFloat(Data->Variable["FG"]);
		else											Pos		= Data->Variable["FG"];

		N_Pos 	  = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry" ]["Negative"]);
		P_Pos     = HWEngine->ReadLP["REAR_GANTRY"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry-Rear gantry"]["Value"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Front gantry position(%f) < Front gantry N-Limit(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2033";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Front gantry position(%f) > Rear gantry position(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2033";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["RG"]) != true || Data->Variable["RG"] != NONE )
	{
		if( ChkTypeStr(Data->Variable["RG"]) == true )	Pos     = StrToFloat(Data->Variable["RG"]);
		else											Pos		= Data->Variable["RG"];

		N_Pos 	  = HWEngine->ReadLP["FRONT_GANTRY"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry-Rear gantry"]["Value"]);
		P_Pos     = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear gantry" ]["Positive"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Rear gantry position(%f) < Front gantry position(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2037";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Rear gantry position(%f) > Rear gantry P-Limit(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2037";
			return false;
		}
	}
	return true;
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FLContact(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float ContactReady = 0;
	float CurrentPos = 0;
	float CotnactSpeed =  0;

	String sTOut = TimeData->Value["TIMEOUT"]["Semi Pin Contact Time Out"]["Value"];
	double dTOut = StrToIntDef( Trim(sTOut), 5000 );

	String sTmp;

	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
	HeadBlow = UpperCase(HeadBlow);

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FL prober contact ------");

			if( HCSeq[FL_HEAD]->MODE == RUN_NONE )
			{
				if (HeadBlow == "TRUE")
				{
					LogEqp->AddLog("[CMD] FL Head Air Blow On");
					SET_IO["FL_HEATING_SOL"] = ioOn;
					SET_IO["HEAD_AIR_BLOW"] = ioOn;
				}
				else
				{
					LogEqp->AddLog("[CMD] FL Head Air Blow Off");

					SET_IO["FL_HEATING_SOL"] = ioOff;
					SET_IO["HEAD_AIR_BLOW"] = ioOff;
				}
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["FRONT_LEFT_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["FRONT_LEFT_PROBER"];

			HWEngine->Speed["FRONT_LEFT_PROBER"] = Speed;
			LogMsg.sprintf(L"Front left prober Move speed set : %f", Speed);
			LogEqp->AddLog(LogMsg);

			if (ContactReady > CurrentPos )
			{
				HWEngine->Move["FRONT_LEFT_PROBER"] = ContactReady;
				HWEngine->EdgeSet("FRONT_LEFT_PROBER", 3, true);
				LogMsg.sprintf(L"Front left prober move to contact ready : %f", ContactReady);
			}
			else
			{
				LogMsg.sprintf(L"Front left prober move to contact ready skip : %f", CurrentPos);
			}
			LogEqp->AddLog(LogMsg);

			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_PROBER"] = CotnactSpeed;
			HWEngine->EdgeSet("FRONT_LEFT_PROBER", 3, true);

			LogMsg.sprintf(L"Front left prober Move speed set : %f", CotnactSpeed);
			LogEqp->AddLog(LogMsg);

			HWEngine->CMovePositive("FRONT_LEFT_PROBER");
			LogEqp->AddLog("Front left prober Move to positive");

			Data->SetTimeOut(dTOut);
			Data->Seq++;
		break;

		case 2 :
			if( true == Data->CheckTimeOut() )
			{
				LogEqp->AddLog("[ERR] FL prober contact timeout.(" + sTOut + " sec)");
				Data->Alarm(4101);
				break;
			}
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			if( CheckFLContact() == false ) break;

			LogMsg.sprintf(L"Front left prober contact finished : %f", HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
			LogEqp->AddLog(LogMsg);

			EtcData->Contact("Front left");
			TipCleaningData->CountInc("Front left contact");
			GoldPlateData->CountInc("Front left contact");//jeonjaehoon 20200304 : gold plate add

			LogEqp->AddLog("[END] FL prober contact ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRContact(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float ContactReady = 0;
	float CurrentPos = 0;
	float CotnactSpeed =  0;

	String sTOut = TimeData->Value["TIMEOUT"]["Semi Pin Contact Time Out"]["Value"];
	double dTOut = StrToIntDef( Trim(sTOut), 5000 );

	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
	HeadBlow = UpperCase(HeadBlow);

	switch( Data->Seq )
	{
		case 0 :

			if (IsMovingLinear() == true ) break;
    		if (AutoStage->IsMovingStage()  == true ) break;
    		if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FR prober contact ------");

			if( HCSeq[FR_HEAD]->MODE == RUN_NONE )
			{
				if (HeadBlow == "TRUE")
			    {
			    	LogEqp->AddLog("[CMD] FR Head Air Blow On");

					SET_IO["FR_HEATING_SOL"] = ioOn;
					SET_IO["HEAD_AIR_BLOW"] = ioOn;
				}
				else
				{
					LogEqp->AddLog("[CMD] FR Head Air Blow Off");

					SET_IO["FR_HEATING_SOL"] = ioOff;
					SET_IO["HEAD_AIR_BLOW"] = ioOff;
				}
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["FRONT_RIGHT_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["FRONT_RIGHT_PROBER"];

    		HWEngine->Speed["FRONT_RIGHT_PROBER"] = Speed;

    		LogMsg.sprintf(L"Front right prober Move speed set : %f", Speed);
			LogEqp->AddLog(LogMsg);

    		if (ContactReady > CurrentPos )
			{
				HWEngine->Move["FRONT_RIGHT_PROBER"] = ContactReady;
				HWEngine->EdgeSet("FRONT_RIGHT_PROBER", 3, true);
				LogMsg.sprintf(L"Front right prober move to contact ready : %f", ContactReady);
			}
			else
			{
				LogMsg.sprintf(L"Front right prober move to contact ready skip : %f", CurrentPos);
			}
			LogEqp->AddLog(LogMsg);

			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
			HWEngine->Speed["FRONT_RIGHT_PROBER"] = CotnactSpeed;

			LogMsg.sprintf(L"Front right prober Move speed set : %f", CotnactSpeed);
			LogEqp->AddLog(LogMsg);

			HWEngine->CMovePositive("FRONT_RIGHT_PROBER");
			HWEngine->EdgeSet("FRONT_RIGHT_PROBER", 3, true);

			LogEqp->AddLog("Front right prober Move to positive");

			Data->SetTimeOut(dTOut);
			Data->Seq++;
		break;

		case 2 :
			if( true == Data->CheckTimeOut() )
			{
				LogEqp->AddLog("[ERR] FR prober contact timeout.(" + sTOut + " sec)");
				Data->Alarm(4201);
				break;
			}
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			if( CheckFRContact() == false ) break;

			LogMsg.sprintf(L"Front right prober contact finished : %f", HWEngine->ReadLP["FRONT_RIGHT_PROBER"]);
			LogEqp->AddLog(LogMsg);

			EtcData->Contact("Front right");
			TipCleaningData->CountInc("Front right contact");
			GoldPlateData->CountInc("Front right contact");//jeonjaehoon 20200304 : gold plate add

			LogEqp->AddLog("[END] FR prober contact ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RLContact(_JobData *Data)
{
	String LogMsg = "";

	float Speed 		= 0;
	float ContactReady 	= 0;
	float CurrentPos 	= 0;
	float CotnactSpeed 	= 0;

	String sTOut = TimeData->Value["TIMEOUT"]["Semi Pin Contact Time Out"]["Value"];
	double dTOut = StrToIntDef( Trim(sTOut), 5000 );

	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
	HeadBlow = UpperCase(HeadBlow);

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RL prober contact ------");

			if( HCSeq[RL_HEAD]->MODE == RUN_NONE )
			{
				if (HeadBlow == "TRUE")
				{
					LogEqp->AddLog("[CMD] RL Head Air Blow On");

					SET_IO["RL_HEATING_SOL"] = ioOn;
					SET_IO["HEAD_AIR_BLOW"] = ioOn;
				}
				else
				{
					LogEqp->AddLog("[CMD] RL Head Air Blow Off");

					SET_IO["RL_HEATING_SOL"] = ioOff;
					SET_IO["HEAD_AIR_BLOW"] = ioOff;
				}
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["REAR_LEFT_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["REAR_LEFT_PROBER"];

			HWEngine->Speed["REAR_LEFT_PROBER"] = Speed;

    		LogMsg.sprintf(L"Rear left prober Move speed set : %f", Speed);
    		LogEqp->AddLog(LogMsg);

    		if (ContactReady > CurrentPos )
    		{
				HWEngine->Move["REAR_LEFT_PROBER"] = ContactReady;
    			LogMsg.sprintf(L"Rear left prober move to contact ready : %f", ContactReady);
    		}
    		else
    		{
    			LogMsg.sprintf(L"Rear left prober move to contact ready skip : %f", CurrentPos);
    		}
    		LogEqp->AddLog(LogMsg);

    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
    		HWEngine->Speed["REAR_LEFT_PROBER"] = CotnactSpeed;
    		HWEngine->EdgeSet("REAR_LEFT_PROBER", 3, true);

			LogMsg.sprintf(L"Rear left prober Move speed set : %f", CotnactSpeed);
    		LogEqp->AddLog(LogMsg);

    		HWEngine->CMovePositive("REAR_LEFT_PROBER");
    		LogEqp->AddLog("Rear left prober Move to positive");

			Data->SetTimeOut(dTOut);
			Data->Seq++;
		break;

		case 2 :
			if( true == Data->CheckTimeOut() )
			{
				LogEqp->AddLog("[ERR] RL prober contact timeout.(" + sTOut + " sec)");
				Data->Alarm(4301);
				break;
			}
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

			if( CheckRLContact() == false ) break;

			LogMsg.sprintf(L"Rear left prober contact finished : %f", HWEngine->ReadLP["REAR_LEFT_PROBER"]);
    		LogEqp->AddLog(LogMsg);

    		EtcData->Contact("Rear left");
			TipCleaningData->CountInc("Rear left contact");
			GoldPlateData->CountInc("Rear left contact");//jeonjaehoon 20200304 : gold plate add

			LogEqp->AddLog("[END] RL prober contact ------");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRContact(_JobData *Data)
{
	String LogMsg = "";

	float Speed 		= 0;
	float ContactReady 	= 0;
	float CurrentPos 	= 0;
	float CotnactSpeed 	= 0;

	String sTOut = TimeData->Value["TIMEOUT"]["Semi Pin Contact Time Out"]["Value"];
	double dTOut = StrToIntDef( Trim(sTOut), 5000 );

	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
	HeadBlow = UpperCase(HeadBlow);

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

    		LogEqp->AddLog("[START] RR prober contact ------");

			if( HCSeq[RR_HEAD]->MODE == RUN_NONE )
			{
				if (HeadBlow == "TRUE")
				{
					LogEqp->AddLog("[CMD] RR Head Air Blow On");

					SET_IO["RR_HEATING_SOL"] = ioOn;
					SET_IO["HEAD_AIR_BLOW_2"] = ioOn;
				}
				else
				{
					LogEqp->AddLog("[CMD] RR Head Air Blow Off");

					SET_IO["RR_HEATING_SOL"] = ioOff;
					SET_IO["HEAD_AIR_BLOW_2"] = ioOff;
				}
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["REAR_RIGHT_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["REAR_RIGHT_PROBER"];

			HWEngine->Speed["REAR_RIGHT_PROBER"] = Speed;

    		LogMsg.sprintf(L"Rear right prober Move speed set : %f", Speed);
    		LogEqp->AddLog(LogMsg);

    		if (ContactReady > CurrentPos )
    		{
				HWEngine->Move["REAR_RIGHT_PROBER"] = ContactReady;
    			LogMsg.sprintf(L"Rear right prober move to contact ready : %f", ContactReady);
    		}
    		else
    		{
    			LogMsg.sprintf(L"Rear right prober move to contact ready skip : %f", CurrentPos);
    		}
    		LogEqp->AddLog(LogMsg);

    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
    		HWEngine->Speed["REAR_RIGHT_PROBER"] = CotnactSpeed;
    		HWEngine->EdgeSet("REAR_RIGHT_PROBER", 3, true);

    		LogMsg.sprintf(L"Rear right prober Move speed set : %f", CotnactSpeed);
    		LogEqp->AddLog(LogMsg);

    		HWEngine->CMovePositive("REAR_RIGHT_PROBER");
    		LogEqp->AddLog("Rear right prober Move to positive");

			Data->SetTimeOut(dTOut);
    		Data->Seq++;
		break;

		case 2 :
			if( true == Data->CheckTimeOut() )
			{
				LogEqp->AddLog("[ERR] RR prober contact timeout.(" + sTOut + " sec)");
				Data->Alarm(4401);
				break;
			}
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			if( CheckRRContact() == false ) break;

    		LogMsg.sprintf(L"Rear right prober contact finished : %f", HWEngine->ReadLP["REAR_RIGHT_PROBER"]);
    		LogEqp->AddLog(LogMsg);

    		EtcData->Contact("Rear right");
			TipCleaningData->CountInc("Rear right contact");
			GoldPlateData->CountInc("Rear right contact");//jeonjaehoon 20200304 : gold plate add

			LogEqp->AddLog("[END] RR prober contact ------");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FLContactReady(_JobData *Data)
{
	String LogMsg = "";
	float Speed = 0.0;
	float Pos	= 0.0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FL prober contact ready ------");
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["FRONT_LEFT_POS"]["Probe Card contact ready"]["Value"]);

			HWEngine->Speed["FRONT_LEFT_PROBER"] = Speed;
			HWEngine->Move["FRONT_LEFT_PROBER"]  = Pos;
			LogEqp->AddLog("FL prober move to contact ready");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogMsg.sprintf(L"FL probe move to contact ready success : %f",HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
			LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] FL prober contact ready ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRContactReady(_JobData *Data)
{
	String LogMsg = "";
	float Speed = 0.0;
	float Pos	= 0.0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FR prober contact ready ------");
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["FRONT_RIGHT_POS"]["Probe Card contact ready"]["Value"]);

			HWEngine->Speed["FRONT_RIGHT_PROBER"] = Speed;
			HWEngine->Move["FRONT_RIGHT_PROBER"]  = Pos;
			LogEqp->AddLog("FR prober move to contact ready");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			LogMsg.sprintf(L"FR probe move to contact ready success : %f",HWEngine->ReadLP["FRONT_RIGHT_PROBER"]);
			LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] FR prober contact ready ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RLContactReady(_JobData *Data)
{
	String LogMsg = "";
    float Speed = 0.0;
	float Pos	= 0.0;

	switch( Data->Seq )
	{
		case 0 :
		    if (IsMovingLinear() == true ) break;
		    if (AutoStage->IsMovingStage()  == true ) break;
		    if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

		    LogEqp->AddLog("[START] RL prober contact ready ------");
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["REAR_LEFT_POS"]["Probe Card contact ready"]["Value"]);

		    HWEngine->Speed["REAR_LEFT_PROBER"] = Speed;
		    HWEngine->Move["REAR_LEFT_PROBER"]  = Pos;
		    LogEqp->AddLog("RL prober move to contact ready");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

			LogMsg.sprintf(L"RL probe move to contact ready success : %f",HWEngine->ReadLP["REAR_LEFT_PROBER"]);
		    LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] RL prober contact ready ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRContactReady(_JobData *Data)
{
	String LogMsg = "";
    float Speed = 0.0;
	float Pos	= 0.0;

	switch( Data->Seq )
	{
		case 0 :
            if (IsMovingLinear() == true ) break;
		    if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RR prober contact ready ------");
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
		    Pos   = StrToFloat(PosData->Value["REAR_RIGHT_POS"]["Probe Card contact ready"]["Value"]);

		    HWEngine->Speed["REAR_RIGHT_PROBER"] = Speed;
		    HWEngine->Move["REAR_RIGHT_PROBER"]  = Pos;
			LogEqp->AddLog("RR prober move to contact ready");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			LogMsg.sprintf(L"RR probe move to contact ready success : %f",HWEngine->ReadLP["REAR_RIGHT_PROBER"]);
		    LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] RR prober contact ready ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FLReady(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Ready = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			if( HCSeq[FL_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["FL_HEATING_SOL"] == true )	HWEngine->OnOff["FL_HEATING_SOL"] = ioOff;
				if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"] = ioOff;
			}

			LogEqp->AddLog("[START] FL prober ready ------");

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Ready = StrToFloat(PosData->Value["FRONT_LEFT_POS"]["Probe card move safe"]["Value"]);

			LogMsg.sprintf(L"Front left prober Move speed set : %f", Speed);

			HWEngine->Speed["FRONT_LEFT_PROBER"] = Speed;
			HWEngine->Move["FRONT_LEFT_PROBER"]  = Ready;

			LogEqp->AddLog("Front left prober move to ready");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogMsg.sprintf(L"Front left probe move to ready success : %f",HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
			LogEqp->AddLog(LogMsg);

			LogEqp->AddLog("[END] FL prober Ready ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRReady(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Ready = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FR prober ready ------");

			if( HCSeq[FR_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["FR_HEATING_SOL"] == true )	HWEngine->OnOff["FR_HEATING_SOL"] = ioOff;
				if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"] = ioOff;
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Ready = StrToFloat(PosData->Value["FRONT_RIGHT_POS"]["Probe card move safe"]["Value"]);

    		LogMsg.sprintf(L"Front right prober Move speed set : %f", Speed);

    		HWEngine->Speed["FRONT_RIGHT_PROBER"] = Speed;
    		HWEngine->Move["FRONT_RIGHT_PROBER"]  = Ready;

    		LogEqp->AddLog("Front right prober move to ready");
    		Data->Seq++;
		break;

		case 1 :
    		if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

    		LogMsg.sprintf(L"Front right probe move to ready success : %f",HWEngine->ReadLP["FRONT_RIGHT_PROBER"]);
    		LogEqp->AddLog(LogMsg);

			LogEqp->AddLog("[END] FR prober Ready ------");
		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RLReady(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Ready = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RL prober ready ------");

			if( HCSeq[RL_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["RL_HEATING_SOL"] == true )	HWEngine->OnOff["RL_HEATING_SOL"] = ioOff;
				if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOff;
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Ready = StrToFloat(PosData->Value["REAR_LEFT_POS"]["Probe card move safe"]["Value"]);

    		LogMsg.sprintf(L"Rear left prober Move speed set : %f", Speed);

    		HWEngine->Speed["REAR_LEFT_PROBER"] = Speed;
			HWEngine->Move["REAR_LEFT_PROBER"]  = Ready;

    		LogEqp->AddLog("Rear left prober move to ready");
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

    		LogMsg.sprintf(L"Real Left probe move to ready success : %f",HWEngine->ReadLP["REAR_LEFT_PROBER"]);
    		LogEqp->AddLog(LogMsg);

			LogEqp->AddLog("[END] RL prober Ready ------");
		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRReady(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Ready = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RR prober ready ------");

			if( HCSeq[RR_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["RR_HEATING_SOL"] == true )	HWEngine->OnOff["RR_HEATING_SOL"] = ioOff;
				if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOff;
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Ready = StrToFloat(PosData->Value["REAR_RIGHT_POS"]["Probe card move safe"]["Value"]);

    		LogMsg.sprintf(L"Rear right prober Move speed set : %f", Speed);

    		HWEngine->Speed["REAR_RIGHT_PROBER"] = Speed;
    		HWEngine->Move["REAR_RIGHT_PROBER"]  = Ready;

    		LogEqp->AddLog("Rear right prober move to ready");
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

    		LogMsg.sprintf(L"Rear right probe move to ready success : %f",HWEngine->ReadLP["REAR_RIGHT_PROBER"]);
    		LogEqp->AddLog(LogMsg);

    		LogEqp->AddLog("[END] RR prober Ready ------");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FLSeparate(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Pos   = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FL prober separate ------");
			SaveMCCLog("HEAD1_PIN_Z_MOV_UP","START");

			if( HCSeq[FL_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["FL_HEATING_SOL"] == true )	HWEngine->OnOff["FL_HEATING_SOL"] = ioOff;
				if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"] = ioOff;
			}
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["FRONT_LEFT_POS"]["Probe card separate"]["Value"]);

			HWEngine->Speed["FRONT_LEFT_PROBER"] = Speed;
			HWEngine->Move["FRONT_LEFT_PROBER"]  = Pos;

			LogEqp->AddLog("Front left prober move to separate");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogMsg.sprintf(L"Front left probe move to separate success : %f",HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
			LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] FL prober Separate ------");
			SaveMCCLog("HEAD1_PIN_Z_MOV_UP","END");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRSeparate(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Pos   = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FR prober separate ------");
			SaveMCCLog("HEAD2_PIN_Z_MOV_UP","START");


			if( HCSeq[FR_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["FR_HEATING_SOL"] == true )	HWEngine->OnOff["FR_HEATING_SOL"] = ioOff;
				if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"] = ioOff;
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["FRONT_RIGHT_POS"]["Probe card separate"]["Value"]);

			HWEngine->Speed["FRONT_RIGHT_PROBER"] = Speed;
			HWEngine->Move["FRONT_RIGHT_PROBER"]  = Pos;
			LogEqp->AddLog("Front right prober move to separate");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

    		LogMsg.sprintf(L"Front right probe move to separate success : %f",HWEngine->ReadLP["FRONT_RIGHT_PROBER"]);
    		LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] FR prober Separate ------");
			SaveMCCLog("HEAD2_PIN_Z_MOV_UP","END");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RLSeparate(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Pos   = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RL prober separate ------");
			SaveMCCLog("HEAD3_PIN_Z_MOV_UP","START");

			if( HCSeq[RL_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["RL_HEATING_SOL"] == true )	HWEngine->OnOff["RL_HEATING_SOL"] = ioOff;
				if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOff;
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["REAR_LEFT_POS"]["Probe card separate"]["Value"]);

    		HWEngine->Speed["REAR_LEFT_PROBER"] = Speed;
    		HWEngine->Move["REAR_LEFT_PROBER"]  = Pos;
    		LogEqp->AddLog("Rear left prober move to separate");
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

    		LogMsg.sprintf(L"Rear left probe move to separate success : %f",HWEngine->ReadLP["REAR_LEFT_PROBER"]);
    		LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] RL prober Separate ------");
			SaveMCCLog("HEAD3_PIN_Z_MOV_UP","END");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRSeparate(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Pos   = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RR prober separate ------");
			SaveMCCLog("HEAD4_PIN_Z_MOV_UP","START");

			if( HCSeq[RR_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["RR_HEATING_SOL"] == true )	HWEngine->OnOff["RR_HEATING_SOL"] = ioOff;
				if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOff;
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["REAR_RIGHT_POS"]["Probe card separate"]["Value"]);

    		HWEngine->Speed["REAR_RIGHT_PROBER"] = Speed;
    		HWEngine->Move["REAR_RIGHT_PROBER"]  = Pos;
			LogEqp->AddLog("Rear right prober move to separate");
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

    		LogMsg.sprintf(L"Rear right probe move to separate success : %f",HWEngine->ReadLP["REAR_RIGHT_PROBER"]);
    		LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] RR prober Separate ------");
			SaveMCCLog("HEAD4_PIN_Z_MOV_UP","END");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::BuzzerTowerRun(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerAlarm");
			JobDataList->Stop("BuzzerTowerIdle");
			JobDataList->Stop("BuzzerTowerMaint");
			JobDataList->Stop("BuzzerTowerPause");
			JobDataList->Stop("BuzzerTowerWaring");

			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]     = ioOff;
			HWEngine->OnOff["TOWER2_RED"]    = ioOff;

			HWEngine->OnOff["TOWER_YELLOW"]  = ioOff;
			HWEngine->OnOff["TOWER2_YELLOW"] = ioOff;

			HWEngine->OnOff["TOWER_GREEN"]   = ioOn;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOn;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_RED"]     = ioOff;
			HWEngine->OnOff["TOWER2_RED"]    = ioOff;

			HWEngine->OnOff["TOWER_YELLOW"]  = ioOff;
			HWEngine->OnOff["TOWER2_YELLOW"] = ioOff;

			HWEngine->OnOff["TOWER_GREEN"]   = ioOn;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOn;

			Data->Seq = 1;
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::BuzzerTowerPause(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerAlarm");
			JobDataList->Stop("BuzzerTowerIdle");
			JobDataList->Stop("BuzzerTowerRun");
			JobDataList->Stop("BuzzerTowerMaint");
			JobDataList->Stop("BuzzerTowerWaring");

			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]     = ioOff;
			HWEngine->OnOff["TOWER2_RED"]    = ioOff;

			HWEngine->OnOff["TOWER_YELLOW"]  = ioOn;
			HWEngine->OnOff["TOWER2_YELLOW"] = ioOn;

			//jeonjaehoon 20220126 : towerlamp modify
//			HWEngine->OnOff["TOWER_GREEN"]   = ioOn;
//			HWEngine->OnOff["TOWER2_GREEN"]  = ioOn;
//			Data->Seq++;

			Data->Stop();
		break;

		case 1 :
//			Data->SetDelay(500);
//			Data->Seq++;
		break;

		case 2 :
//			if( Data->CheckDelay() == false ) break;
//
//			if( HWEngine->OnOff["TOWER_RED"] == ioOff ) HWEngine->OnOff["TOWER_RED"]    = ioOff;
//			if( HWEngine->OnOff["TOWER2_RED"] == ioOff ) HWEngine->OnOff["TOWER2_RED"]    = ioOn;
//			HWEngine->OnOff["TOWER_YELLOW"] = ioOn;
//			HWEngine->OnOff["TOWER2_YELLOW"] = ioOn;
//			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
//			if( Data->CheckDelay() == false ) break;
//
//			HWEngine->OnOff["TOWER_YELLOW"] = ioOn;
//			HWEngine->OnOff["TOWER2_YELLOW"] = ioOn;
//			Data->SetDelay(500);
//			Data->Seq = 2;
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::BuzzerTowerIdle(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerAlarm");
			JobDataList->Stop("BuzzerTowerRun");
			JobDataList->Stop("BuzzerTowerMaint");
			JobDataList->Stop("BuzzerTowerPause");
			JobDataList->Stop("BuzzerTowerWaring");

			Data->Seq++;
		break;

		case 1 :
			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]     = ioOff;
			HWEngine->OnOff["TOWER2_RED"]    = ioOff;

			// 210727 JamesHa : Signal Tower 수정 (ESH_일반사양서(V21-0818) 기준)
			HWEngine->OnOff["TOWER_YELLOW"]  = ioOn;	// = ioOff;
			HWEngine->OnOff["TOWER2_YELLOW"] = ioOn;	// = ioOff;

			HWEngine->OnOff["TOWER_GREEN"]   = ioOff;	// = ioOn;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOff;	// = ioOn;

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

//			HWEngine->OnOff["TOWER_GREEN" ] = ioOff;
//			HWEngine->OnOff["TOWER2_GREEN"] = ioOff;
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;

//			HWEngine->OnOff["TOWER_GREEN" ] = ioOn;
//			HWEngine->OnOff["TOWER2_GREEN"] = ioOn;
			Data->SetDelay(500);
			Data->Seq = 2;
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::BuzzerTowerAlarm(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerIdle");
			JobDataList->Stop("BuzzerTowerRun");
			JobDataList->Stop("BuzzerTowerMaint");
			JobDataList->Stop("BuzzerTowerPause");
			JobDataList->Stop("BuzzerTowerWaring");


			HWEngine->OnOff["BUZZER_1"]     = ioOn;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]    = ioOn;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
			HWEngine->OnOff["TOWER2_RED"]    = ioOn;
			HWEngine->OnOff["TOWER2_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOff;
			Data->Seq++;
		break;

		case 1 :
//			Data->SetDelay(500);
//			Data->Seq++;
		break;

		case 2 :
//			if( Data->CheckDelay() == false ) break;
//
//			HWEngine->OnOff["TOWER_RED"] = ioOff;
//			HWEngine->OnOff["TOWER2_RED"] = ioOff;
//			Data->SetDelay(500);
//			Data->Seq++;
		break;

		case 3 :
//			if( Data->CheckDelay() == false ) break;
//
//			HWEngine->OnOff["TOWER_RED"]    = ioOn;
//			HWEngine->OnOff["TOWER2_RED"]   = ioOn;
//			Data->SetDelay(500);
//			Data->Seq = 2;
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::BuzzerTowerMaint(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerAlarm");
			JobDataList->Stop("BuzzerTowerIdle");
			JobDataList->Stop("BuzzerTowerRun");
			JobDataList->Stop("BuzzerTowerPause");
			JobDataList->Stop("BuzzerTowerWaring");


			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			//jeonjaehoon 20220126 : towerlamp modify
//			HWEngine->OnOff["TOWER_RED"]    = ioOn;
			HWEngine->OnOff["TOWER_RED"]    = ioOff;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOn;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
//			HWEngine->OnOff["TOWER2_RED"]    = ioOn;
			HWEngine->OnOff["TOWER2_RED"]    = ioOff;
			HWEngine->OnOff["TOWER2_YELLOW"] = ioOn;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOff;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

//			if( HWEngine->OnOff["TOWER_RED"]    == ioOff) HWEngine->OnOff["TOWER_RED"]    = ioOn;
			if( HWEngine->OnOff["TOWER_RED"]    == ioOff) HWEngine->OnOff["TOWER_RED"]    = ioOff;
			if( HWEngine->OnOff["TOWER_YELLOW"] == ioOff ) HWEngine->OnOff["TOWER_YELLOW"] = ioOn;
			if( HWEngine->OnOff["TOWER_GREEN"]  == ioOn ) HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
//			if( HWEngine->OnOff["TOWER2_RED"]    == ioOff) HWEngine->OnOff["TOWER2_RED"]    = ioOn;
			if( HWEngine->OnOff["TOWER2_RED"]    == ioOff) HWEngine->OnOff["TOWER2_RED"]    = ioOff;
			if( HWEngine->OnOff["TOWER2_YELLOW"] == ioOff ) HWEngine->OnOff["TOWER2_YELLOW"] = ioOn;
			if( HWEngine->OnOff["TOWER2_GREEN"]  == ioOn ) HWEngine->OnOff["TOWER2_GREEN"]  = ioOff;
			Data->Seq = 1;
		break;
	}
}
//---------------------------------------------------------------------------
// 180506 fixed by JJangse
void _fastcall _AutoLinear::BuzzerTowerOnline(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerOffline");

			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

//			HWEngine->OnOff["TOWER_BLUE"]  = ioOn;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_BLUE"] = ioOn;
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			Data->SetDelay(500);
			Data->Seq = 2;
		break;
	}
}
//---------------------------------------------------------------------------
// 180506 fixed by JJangse
void _fastcall _AutoLinear::BuzzerTowerOffline(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerOnline");

			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_BLUE"]  = ioOff;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->OnOff["TOWER_BLUE"] == ioOn ) HWEngine->OnOff["TOWER_BLUE"] = ioOff;
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			Data->SetDelay(500);
			Data->Seq = 2;
		break;
	}
}
//---------------------------------------------------------------------------
// JJangse 2019.05.23 : Warning Buzzer Modify
void _fastcall _AutoLinear::BuzzerTowerWaring(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerIdle");
			JobDataList->Stop("BuzzerTowerRun");
			JobDataList->Stop("BuzzerTowerMaint");
			JobDataList->Stop("BuzzerTowerPause");
			JobDataList->Stop("BuzzerTowerAlarm");

			HWEngine->OnOff["BUZZER_1"]     = ioOn;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]    = ioOn;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
			HWEngine->OnOff["TOWER2_RED"]    = ioOn;
			HWEngine->OnOff["TOWER2_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOff;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->SetTimeOut(60000);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_RED"]    = ioOn;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
			HWEngine->OnOff["TOWER2_RED"]    = ioOn;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOff;
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_RED"]    = ioOn;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
			HWEngine->OnOff["TOWER2_RED"]    = ioOn;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOff;
			Data->SetDelay(500);
			Data->Seq = 2;
		break;
	}

    if( Data->CheckTimeOut() == true )
	{
		HWEngine->OnOff["BUZZER_1"]     = ioOff;
		HWEngine->OnOff["BUZZER_2"]     = ioOff;
		HWEngine->OnOff["BUZZER_3"]     = ioOff;
    }
}
//---------------------------------------------------------------------------

// CSOT T3 CIM Message Buzzer & Tower Lamp

// Red    : 현재 상태 유지
// Yellow : 짧은 Interval로 깜빡임.
// Green  : 현재 상태 유지
// Blue   : 짧은 Interval로 깜빡임.
// Buzzer : Long Beep
void _fastcall _AutoLinear::BuzzerTowerCIMMessage(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			HWEngine->OnOff["BUZZER_1"]     = ioOff;
        	HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;
			Data->Inc();
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Inc();
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_RED"]    = ioOff;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
			HWEngine->OnOff["TOWER2_RED"]    = ioOff;
			HWEngine->OnOff["TOWER2_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOff;
			Data->SetDelay(500);
			Data->Inc();
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_RED"]    = ioOn;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOn;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOn;
			HWEngine->OnOff["TOWER2_RED"]    = ioOn;
			HWEngine->OnOff["TOWER2_YELLOW"] = ioOn;
			HWEngine->OnOff["TOWER2_GREEN"]  = ioOn;

			Data->SetDelay(500);
			Data->Seq--;
		break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::MoveLinearAll(_JobData *Data)
{
	String Code = "", Log = "";

	bool ret;

	String tmpVar = "";

	float Speed, AccTime, Speed2;

	Code = AmpAlarm();

	if (Code != "")
	{
		LogEqp->AddLog("[MoveLinearAll] AmpAlarm Occur!! (Code : " + Code + ")" );
		Data->Alarm(Code);
		LinearPowerOff(); 	// JJangse 2018.06.28 : AmpFault Error
		return;
	}

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[MoveLinearAll][INTERLOCK] Robot Arm In Check NG");
		Data->Alarm("2043");
		return;
	}


	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Move linear--------")    ;
			LogEqp->AddLog("All probe card  up Start---------------");

			JobDataList->Start("AllProbeCardUpReady");

			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("AllProbeCardUpReady") != jbsNone ) break;

			if( CheckProbeCardContact(Code) == true )
			{
				Data->Alarm(Code);
				break;
			}
			LogEqp->AddLog("Prober card edge sensor check .. Ok");

			LogEqp->AddLog("All prober card up finished.");

			Data->Seq++;
		break;

		case 2 :
			if( IsMovingLinear() == true ) break;

			Speed  = StrToFloat(SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
			Speed2 = StrToFloat(SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
			LogEqp->AddLog("Speed : " + FloatToStr(Speed) + ", Speed2 : " + FloatToStr(Speed2) );

			HWEngine->Speed["FRONT_LEFT_HEAD"] 		= Speed;
			HWEngine->Speed["FRONT_RIGHT_HEAD"] 	= Speed;
			HWEngine->Speed["FRONT_GANTRY"] 		= Speed2;
			HWEngine->Speed["REAR_LEFT_HEAD"] 		= Speed;
			HWEngine->Speed["REAR_RIGHT_HEAD"] 		= Speed;
			HWEngine->Speed["REAR_GANTRY"] 			= Speed2;

			AccTime = StrToFloat(SpeedData->Value["LINEAR"]["Normal AccTime"]["Value"]);

			HWEngine->AccTime["FRONT_LEFT_HEAD"] 	= AccTime;
			HWEngine->AccTime["FRONT_RIGHT_HEAD"] 	= AccTime;
			HWEngine->AccTime["FRONT_GANTRY"] 		= AccTime;
			HWEngine->AccTime["REAR_LEFT_HEAD"] 	= AccTime;
			HWEngine->AccTime["REAR_RIGHT_HEAD"] 	= AccTime;
    		HWEngine->AccTime["REAR_GANTRY"] 		= AccTime;

			GetLinearMovePos(Data,LinMovePos);

			if( LinearMoveCheck(Data, Code, LinMovePos ) == false )
			{
				Data->Alarm(Code);
    			break;
			}

			if (AutoStage->CheckMoveSafe(Code) == false)
			{
				Data->Alarm(Code);
    			LogEqp->AddLog("[CHECK] Linear Move Safty Check..NG") ;
    			break;
    		}

    		LogEqp->AddLog("[CHECK]  Linear Move Safty Check..OK") ;
    		Data->Seq++;
		break;

		case 3 :
			HWEngine->Move["FRONT_LEFT_HEAD"] 	= LinMovePos.FLX;
			HWEngine->Move["FRONT_RIGHT_HEAD"] 	= LinMovePos.FRX;
			HWEngine->Move["FRONT_GANTRY"] 		= LinMovePos.FY;
			HWEngine->Move["REAR_LEFT_HEAD"] 	= LinMovePos.RLX;
			HWEngine->Move["REAR_RIGHT_HEAD"] 	= LinMovePos.RRX;
			HWEngine->Move["REAR_GANTRY"] 		= LinMovePos.RY;

			Data->Seq++;
		break;

		case 4 :
			if( HWEngine->IsMovingAll() == true ) break;

			tmpVar = Data->Variable["FL"];
			ret = CheckFLHeadSafty();
			if (tmpVar == "AVOID" || tmpVar == "AVOID2" )
			{
				if ( ret == false)
				{
					Log += "/FL SAFE CHCECK  OFF";
					Data->Alarm("2138");
					break;
				}
				SaveMCCLog("X_HEAD1_SAFE_CHECK","START");
				SaveMCCLog("X_HEAD1_SAFE_CHECK","END");
			}

			tmpVar = Data->Variable["FR"];
			ret = CheckFRHeadSafty();
			if (tmpVar == "AVOID" || tmpVar == "AVOID2" )
			{
				if ( ret == false)
				{
					Log += "/FR SAFE CHCECK  OFF";
				    Data->Alarm("2139");
					break;
				}
				SaveMCCLog("X_HEAD2_SAFE_CHECK","START");
				SaveMCCLog("X_HEAD2_SAFE_CHECK","END");
			}

			tmpVar = Data->Variable["RL"];
			ret = CheckRLHeadSafty();
			if (tmpVar == "AVOID" || tmpVar == "AVOID2" )
			{
				if ( ret == false)
				{
					Log += "/RL SAFE CHCECK  OFF";
					Data->Alarm("2140");
					break;
				}
				SaveMCCLog("X_HEAD3_SAFE_CHECK","START");
				SaveMCCLog("X_HEAD3_SAFE_CHECK","END");
			}

			tmpVar = Data->Variable["RR"];
			ret = CheckRRHeadSafty();
			if (tmpVar == "AVOID" || tmpVar == "AVOID2" )
			{
				if ( ret == false)
				{
					Log += "/RR SAFE CHCECK  ON";
					Data->Alarm("2141");
					break;
				}
				SaveMCCLog("X_HEAD4_SAFE_CHECK","START");
				SaveMCCLog("X_HEAD4_SAFE_CHECK","END");
			}
			if( Log != "" )
			{
				LogEqp->AddLog(Log) ;
			}

			tmpVar = Data->Variable["RL"];
			String code;
			ret = AutoStage->CheckRearGantry(code);
			if (tmpVar == "AVOID2" )
			{
				if ( ret == false)
				{
					Log += "/REAR GANTRY SAFE CHCECK ON";
					Data->Alarm("2037");
					break;
				}
			}
			if( Log != "" )
			{
				LogEqp->AddLog(Log) ;
			}

			Data->Stop();
			LogEqp->AddLog("[END] Move linear--------");
		break;
	}
}
//---------------------------------------------------------------------------

bool _AutoLinear::ChkTypeStr(Variant var)
{
	if (VarType(var) == varString   ) return true;
	if (VarType(var) == varStrArg   ) return true;
	if (VarType(var) == varOleStr   ) return true;
	if (VarType(var) == varUString  ) return true;
	return false;
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRTipMotorDefault(_JobData *Data)
{
	float FRPinMotorSpeed = 0;
	float FRPinMotor      = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] FR tip axis ready ");

    		if( HWEngine->EdgeGet("FRONT_RIGHT_PROBER" , 3) == true )
    		{
				Data->Alarm("2062");
				break;
    		}

			if (HWEngine->IsMoving["FRONT_RIGHT_PUSHPULL"] == true) break;

			FRPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Pin Move"]["Value"]);
			FRPinMotor =  PosData->GetPosData("FRONT_RIGHT_POS", "Prober pin position", "Value");

			HWEngine->Speed["FRONT_RIGHT_PUSHPULL"] = FRPinMotorSpeed;
    		HWEngine->Move["FRONT_RIGHT_PUSHPULL"]  = FRPinMotor;

    		LogEqp->AddLog("[CMD] FR tip axis move : " + FormatFloat("0.0", FRPinMotor));
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_RIGHT_PUSHPULL"] == true) break;
    		Data->Stop();
    		LogEqp->AddLog("[END] FR tip axis ready");
		break;
    }
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRTipMotorDefault(_JobData *Data)
{
	float RRPinMotorSpeed = 0;
	float RRPinMotor      = 0;
			
	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] RR tip axis ready ");

    		if( HWEngine->EdgeGet("REAR_RIGHT_PROBER" , 3) == true )
    		{
				Data->Alarm("2065");
				break;
    		}

			if (HWEngine->IsMoving["REAR_RIGHT_PUSHPULL"] == true) break;

			RRPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Pin Move"]["Value"]);
			RRPinMotor =  PosData->GetPosData("REAR_RIGHT_POS", "Prober pin position", "Value");

    		HWEngine->Speed["REAR_RIGHT_PUSHPULL"] = RRPinMotorSpeed;
    		HWEngine->Move["REAR_RIGHT_PUSHPULL"]  = RRPinMotor;
    		
			LogEqp->AddLog("[CMD] RR tip axis move : " + FormatFloat("0.0", RRPinMotor));
    		Data->Seq++;		
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_PUSHPULL"] == true) break;
    		Data->Stop();
    		LogEqp->AddLog("[END] RR tip axis ready");
		break;
	}
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckEMGOn(String &Code)
{
	String AlarmCode = "";

	// JJangse tmp
	// 180316 fixed by james
//	if( false == g_bYESFAB )
	{
		if( ioOff == HWEngine->OnOff["INDEX_ALARM"		] )	{	AlarmCode = "2130";	}
		if( ioOff == HWEngine->OnOff["DCP_DC24V"		] )	{	AlarmCode = "2125";	}
	}
	//

//	if( false == g_bYESFAB )
	{
		if( HWEngine->IOExist["TEMP_ALARM"] )
		{
			if( ioOff == HWEngine->OnOff["TEMP_ALARM"		] )	{	AlarmCode = "2110";		}
		}
	}

	// GN_ENG가 떨어질때는 DOOR_INTERLOCK 인터락도 같이 떨어진다.
	if( ioOff == HWEngine->OnOff["GN_EMG"] )
	{
		if ( ioOn  == HWEngine->OnOff["EMO_LEFT"		] )	{	AlarmCode = "2101";		}
		if ( ioOn  == HWEngine->OnOff["EMO_LEFT_R"		] )	{	AlarmCode = "2102";		}

		if ( ioOn  == HWEngine->OnOff["EMO_FRONT"		] )	{	AlarmCode = "2103";		}
	//	if ( ioOn  == HWEngine->OnOff["EMO_FRONT_R"		] )	{	AlarmCode = "2104";		}

		if ( ioOn  == HWEngine->OnOff["EMO_RIGHT"		] )	{	AlarmCode = "2105" ;	}
		if ( ioOn  == HWEngine->OnOff["EMO_RIGHT_L"		] )	{	AlarmCode = "2106" ;	}

		if ( ioOn  == HWEngine->OnOff["EMO_OP_TABLE"	] )	{	AlarmCode = "2107" ;	}

		// Kevin 2015.10.07 Add : about GN_ENG
		if( AlarmCode == "" )	{	AlarmCode = "2100";		}
	}
//	else if( ioOff == HWEngine->OnOff["DOOR_INTERLOCK"] )     // DOOR_INTERLOCK 만 걸린경우
//	{
//		if ( ioOn  == HWEngine->OnOff["FR_DOOR"			] )	{	AlarmCode = "2111" ;	}
//		if ( ioOn  == HWEngine->OnOff["FL_DOOR"			] )	{	AlarmCode = "2112" ;	}
//		if ( ioOn  == HWEngine->OnOff["DOOR_LOCK_FREE"	] )	{	AlarmCode = "2119" ;	}
//	}

	// GPS
	if( ioOff == HWEngine->OnOff["ODT_SIGNAL"		] )	{	AlarmCode = "2108";	}

	// JJangse tmp
	// 180316 fixed by james
	if( false == g_bYESFAB )
	{
		if( ioOff  == HWEngine->OnOff["LOADER_EMO1"			] )	{	AlarmCode = "2109";	}
		if( ioOff  == HWEngine->OnOff["LOADER_EMO2"			] )	{	AlarmCode = "2109";	}
	}
	//

	Code = AlarmCode;

	if (Code != "")
	{
		return true;
	}

	return false;
}
//---------------------------------------------------------------------------

////HCY Add 11/16/2017 : Linear Reset Add
void  _fastcall _AutoLinear::ResetLinearPLC(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			HWEngine->Command("$$$");

			Data->SetDelay(4000);

			Data->Inc();
		break;

		case 1 :
			if( Data->CheckDelay() == true ) break;

			LogEqp->AddLog("Linear reset complete");
			Data->Stop();
		break;

	}
}
//---------------------------------------------------------------------------

void  _fastcall _AutoLinear::EMGCheck(_JobData *Data)
{
	String AlarmCode = "";

	switch( Data->Seq )
	{
		case 0 :
			ODTFlag = false;     // Kevin add 2014.11.12 : ODT time add( 순간정전시 반복 체크 시간 추가 )
			Data->SetTimeOut(300);
			Data->Seq++;
		break;

		case 1 :
			if( Data->CheckTimeOut() == false ) break;
			Data->Seq++;
		break;

		case 2 :
			if (CheckEMGOn(AlarmCode) == true)
			{
				// Kevin add 2014.11.12 : ODT time add( 순간정전시 반복 체크 시간 추가 )
				if( AlarmCode == "2108" && ODTFlag == false )
				{
					ODTFlag = true;
					Data->SetTimeOut(1000);
					Data->Seq = 1;
					break;
				}

				RunData->RunData["RUN"]["INIT"] = "NONE";   // Kevin add : EQP Initialized Flag
				RunData->Save();

				JobDataList->StopBelowLevel(jbl5);

				if( jbsRun != JobDataList->GetState("PowerAllOff") )
				{
					JobDataList->Start("PowerAllOff");
				}
				HWEngine->AllStop();

//				JobDataList->AllStop();
				Data->Alarm(AlarmCode);
				if( jbsRun != JobDataList->GetState("LinearReset") )
				{
					JobDataList->Start("LinearReset");    //jeonjaehoon 20171115 : Linear amp Reset
				}
				break;
			}
			Data->Seq = 0;
		break;
	}
}
//---------------------------------------------------------------------------

//jeonjaehoon 20171115 : Linear amp Reset
void  _fastcall _AutoLinear::LinearReset(_JobData *Data)
{
	switch( Data->Seq )
	{
		 case 0 :
			Data->SetTimeOut(2000);
			Data->Seq++;
		 break;

		 case 1 :
			if( Data->CheckTimeOut() == false ) break;

			HWEngine->Command("$$$");
			LogEqp->AddLog("$$$...Linear Reset");
			Data->Stop();
		 break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::PowerAllOff(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			SET_IO["LIN_POWER1"] 			= ioOff;
			SET_IO["LIN_POWER2"] 			= ioOff;
			SET_IO["LIN_POWER3"] 			= ioOff;
			SET_IO["LIN_POWER4"] 			= ioOff;

			SET_IO["LIN_AMP1_CTRL_ON"] 		= ioOff;
			SET_IO["LIN_MOTOR_OUTPUT_POWER"] = ioOff;
			SET_IO["STEPPING_POWER"] 		= ioOff;

			SET_IO["INDEX_POWER"] 			= ioOff;
			SET_IO["INDEX_ENABLE"]     		= ioOff;

			SET_IO["LIFT_BRAKE_FREE"]  		= ioOff;
			SET_IO["LIFT_DISABLE"]     		= ioOff;

			SET_IO["STAGE_PUSH_ON"] 		= ioOff;
			SET_IO["STAGE_PULL_ON"] 		= ioOff;

			SET_IO["SHUTTER_OPEN"]  		= ioOff;
			SET_IO["SHUTTER_CLOSE"] 		= ioOff;


			Data->SetDelay(500);
			Data->Inc();
		break;

		case 1 :
			if( Data->CheckDelay() == false ) break;

			SET_IO["LIFT_POWER"] 	= ioOff;
			SET_IO["EFU_POWER"] 	= ioOff;

			SET_IO["TS_BOX_POWER"] 	= ioOff;

			HWEngine->Command("^D");
			HWEngine->Command("^K");

			Data->SetDelay(1000);
			Data->Inc();
		break;

		case 2 :
           	if( Data->CheckDelay() == false ) break;
			SET_IO["MAIN_POWER"] 	= ioOff;
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::ResetEMG(_JobData *Data)
{
	switch(Data->Seq)
	{
		case 0 :
			Data->SetDelay(100);
			Data->Inc();
		break;

		case 1 :
			if (Data->CheckDelay() == false) break;

			if( HWEngine->OnOff["ODT_SIGNAL"] == ioOff )
			{
				HWEngine->OnOff["SAFETY_RESET"] = ioOn;
				Data->SetDelay(500);
				SplashMsg = "RESET ON";

				LogEqp->AddLog("[CMD] RESET ON --------");
			}
			Data->Inc();
		break;

		case 2 :
			if (Data->CheckDelay() == false) break;

			if( HWEngine->OnOff["SAFETY_RESET"] == ioOn )
			{
				HWEngine->OnOff["SAFETY_RESET"] = ioOff;
				Data->SetDelay(1000);
				SplashMsg = "RESET OFF";

				LogEqp->AddLog("[CMD] RESET OFF --------");
			}
			Data->Inc();
		break;

		case 3 :
			if (Data->CheckDelay() == false) break;

			if( HWEngine->OnOff["ODT_SIGNAL"] == ioOn )
			{
				Data->Inc();
				LogEqp->AddLog("[CHECK] DOOR INTERLOCK ON OK --------");
				break;
			}

			Data->Seq = 1;
		break;

		case 4 :
			if( HWEngine->OnOff["DCP_DC24V"] == ioOff )
			{
				HWEngine->OnOff["SAFETY_RESET"] = ioOn;
				Data->SetDelay(500);
				SplashMsg = "RESET ON";

				LogEqp->AddLog("[CMD] RESET ON --------");
			}
			Data->Inc();
		break;

		case 5 :
			if (Data->CheckDelay() == false) break;

			if( HWEngine->OnOff["SAFETY_RESET"] == ioOn )
			{
				HWEngine->OnOff["SAFETY_RESET"] = ioOff;
				Data->SetDelay(1000);
				SplashMsg = "RESET OFF";

				LogEqp->AddLog("[CMD] RESET OFF --------");
			}
            Data->Seq++;
		break;

		case 6 :
			if (Data->CheckDelay() == false) break;

			if( HWEngine->OnOff["DCP_DC24V"] == ioOn
			 && HWEngine->OnOff["GN_EMG"]    == ioOn )
			{
				LogEqp->AddLog("[CMD] DCP ON OK --------");

				Data->SetDelay(1500);
				Data->Inc();
				break;
			}

			Data->Seq = 4;
		break;

		case 7 :
			if( Data->CheckDelay() == false) break;

			LogEqp->AddLog("[CMD] ResetEMG finish --------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::ProgramStartPowerOnInit(_JobData *Data)
{
	String sAlarmCode="";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Program Start Power On Init --------");
			SplashMsg = "";

			m_ResetCount = 0;

//			JobDataList->Stop("EMGCheck");

			if( !HWCommon->Simulation ) HWEngine->IOOpen = true;

			SimulEvent->SetPowerSaftyIOOn();  // Kevin Simulation Mode
			SimulEvent->SetLoaderSaftyIOOn(); // Kevin Simulation Mode

			SET_IO["MAIN_POWER"] = ioOn;

			JobDataList->Start("ResetLinearPLC");        //HCY Add 11/16/2017 : Linear Reset Add
			JobDataList->Start("ResetEMG");           //HCY Add 11/16/2017 : EMG Reset Add

			Data->SetTimeOut(30000);
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("ResetEMG") != jbsNone ) break;

			if ( Data->CheckTimeOut() == true )
			{
				CheckEMGOn(sAlarmCode);
				LogEqp->AddLog("[CHECK] reset EMG time out --------");
				if( sAlarmCode != "" )  Data->Alarm(sAlarmCode);
				else             		Data->Alarm("2232");
				break;
			}

			Data->SetTimeOut(10000);
			Data->Seq++;
		break;

		case 2 :
			if ( Data->CheckTimeOut() == true )
			{
				CheckEMGOn(sAlarmCode);
				LogEqp->AddLog("[CHECK] reset EMG time out --------");
				if( sAlarmCode != "" )  Data->Alarm(sAlarmCode);
				else             		Data->Alarm("2232");
				break;
			}

			SET_IO["STEPPING_POWER"] = ioOn;
			SET_IO["INDEX_POWER"] 	 = ioOn;
			SET_IO["LIFT_POWER"] 	 = ioOn;
			Data->SetTimeOut(500);

			LogEqp->AddLog("[CMD] STEPPING POWER ON --------");
//			LogEqp->AddLog("[CMD] LINEAR MOTOR ON --------");
			LogEqp->AddLog("[CMD] INDEX POWER ON --------");
			LogEqp->AddLog("[CMD] LIFT POWER ON --------");
			SplashMsg = "STEPPING POWER ON";
			Data->SetTimeOut(10000);
			Data->Seq++;
		break;

		case 3 :
			if ( Data->CheckTimeOut() == true )
			{
				CheckEMGOn(sAlarmCode);
				LogEqp->AddLog("[CHECK] reset EMG time out --------");
				if( sAlarmCode != "" )  Data->Alarm(sAlarmCode);
				else             		Data->Alarm("2232");
				break;
			}

			SET_IO["INDEX_BRAKE_FREE"] = ioOff;
			SET_IO["LIFT_BRAKE_FREE"]  = ioOff;
			Data->SetTimeOut(100);

			LogEqp->AddLog("[CMD] INDEX BRAKE FREE OFF --------");
			LogEqp->AddLog("[CMD] LIFT BRAKE FREE OFF --------");
			SplashMsg = "INDEX BRAKE FREE OFF";
			Data->SetTimeOut(10000);
			Data->Seq++;
		break;

		case 4 :
			if ( Data->CheckTimeOut() == true )
			{
				CheckEMGOn(sAlarmCode);
				LogEqp->AddLog("[CHECK] reset EMG time out --------");
				if( sAlarmCode != "" )  Data->Alarm(sAlarmCode);
				else             		Data->Alarm("2232");
				break;
			}

			SET_IO["INDEX_ENABLE"] = ioOff;
			SET_IO["LIFT_DISABLE"] = ioOff;

			LogEqp->AddLog("[CMD] INDEX ENABLE OFF --------");
			LogEqp->AddLog("[CMD] LIFT ENABLE OFF --------");
			SplashMsg = "INDEX ENABLE OFF";
    		Data->Seq++;
		break;

		case 5 :
			SET_IO["EFU_POWER"] = ioOn;
			SET_IO["LAMP_ON"] = ioOn;

            SET_IO["TS_BOX_POWER"] = ioOn;

			Data->SetTimeOut(50);
			LogEqp->AddLog("[CMD] EFU POWER ON --------");
			LogEqp->AddLog("[CMD] LAMP ON --------");
			SplashMsg = "EFU POWER ON";
			SplashMsg = "LAMP ON";
			Data->Seq++;
		break;

		case 6 :
			LogEqp->AddLog("[END] Program Start Power On Init Finish--------");
			SplashMsg = "POWER ON INIT FINISH";

//			JobDataList->Start("EMGCheck");

//			if( FrmAlarmCSOT )	SendMessage(FrmAlarmCSOT->Handle , UM_EMO_RECOVERY_FINISH , 0 , 2);

			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::PowerOnInit(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			RuningPowerOn_Flag = true;          //Shinbh 20200716	:	RuningPowerOn Flag  (for EMSInterlock Check)
			JobDataList->Start("LinearReset");  //jeonjaehoon 20171115 : Linear amp Reset
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("LinearReset") != jbsNone )	break;        //jeonjaehoon 20171115 : Linear amp Reset
			LogEqp->AddLog("[START] Power On Init --------");
			SplashMsg = "";

			m_ResetCount = 0;

			// Kevin add 2014.11.19 : add IO Reset when PowerOnInit
			if( !HWCommon->Simulation ) HWEngine->IOOpen = true;

			SimulEvent->SetPowerSaftyIOOn();  // Kevin Simulation Mode
			SimulEvent->SetLoaderSaftyIOOn(); // Kevin Simulation Mode

			SET_IO["MAIN_POWER"] = ioOn;
			SET_IO["SAFETY_RESET"] = ioOff;
			Data->SetTimeOut(1000);

			LogEqp->AddLog("[CMD] RESET OFF --------");
			SplashMsg = "RESET OFF";
			Data->Seq++;
		break;

		case 2 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["SAFETY_RESET"] = ioOn;
			Data->SetTimeOut(1000);

			LogEqp->AddLog("[CMD] RESET ON --------");
			SplashMsg = "RESET ON";
			Data->Seq++;
		break;

		case 3 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["SAFETY_RESET"] = ioOff;
			Data->SetTimeOut(500);

			LogEqp->AddLog("[CMD] RESET OFF --------");
			SplashMsg = "RESET OFF";

			m_ResetCount++;
			if( m_ResetCount < 2 )
			{
				Data->Seq = 2;
			}
			else Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_POWER1"] = ioOn;
//			Data->SetTimeOut(1000);
//			LogEqp->AddLog("[CMD] LIN POWER1 ON --------");
//			SplashMsg = "LIN POWER1 ON";

			SET_IO["TS_BOX_POWER"] = ioOn;
			Data->SetTimeOut(100);
			LogEqp->AddLog("[CMD] ThermoStream BOX POWER ON --------");
			SplashMsg = "ThermoStream BOX POWER ON";

			Data->Seq++;
		break;

		case 5 :
			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_POWER2"] = ioOn;
//			Data->SetTimeOut(1000);

//			LogEqp->AddLog("[CMD] LIN POWER2 ON --------");
//			SplashMsg = "LIN POWER2 ON";
			Data->Seq++;
		break;

		case 6 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_POWER3"] = ioOn;
//			Data->SetTimeOut(1000);

//			LogEqp->AddLog("[CMD] LIN POWER3 ON --------");
//			SplashMsg = "LIN POWER3 ON";
			Data->Seq++;
		break;

		case 7 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["DCP_POWER"] = ioOn;
			Data->SetTimeOut(5000);

//			LogEqp->AddLog("[CMD] LIN POWER4 ON --------");
//			SplashMsg = "LIN POWER4 ON";
			Data->Seq++;
		break;

		case 8 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["LIN_MOTOR_OUTPUT_POWER"] = ioOn;
			Data->SetTimeOut(500);

			LogEqp->AddLog("[CMD] LIN_MOTOR_OUTPUT_POWER ON --------");
			SplashMsg = "LIN_MOTOR_OUTPUT_POWER ON";
//			HWEngine->OnOff["LIN_FL_GANTRY_POWER1"] = ioOn;
//			Data->SetTimeOut(100);

//			LogEqp->AddLog("[CMD] LIN FL GANTRY POWER1 OFF --------");
//			SplashMsg = "LIN FL GANTRY POWER1 OFF";
//			Data->Seq++;
			Data->Seq = 22;
		break;

		case 9 :
//			if (Data->CheckTimeOut() == false) break;

//			Data->SetTimeOut(200);
//    		SET_IO["LIN_FL_GANTRY_POWER2"] = ioOn;
//			Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN FL GANTRY POWER2 OFF --------");
//			SplashMsg = "LIN FL GANTRY POWER2 OFF";
			Data->Seq++;
		break;

		case 10 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_FR_GANTRY_POWER1"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR GANTRY POWER1 ON --------");
//			SplashMsg = "LIN FR GANTRY POWER1 ON";
			Data->Seq++;
		break;

		case 11 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_FR_GANTRY_POWER2"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR GANTRY POWER2 ON --------");
//			SplashMsg = "LIN FR GANTRY POWER2 ON";
			Data->Seq++;
		break;

		case 12 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_FL_HEAD_POWER"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FL HEAD POWER ON --------");
//			SplashMsg = "LIN FL HEAD POWER ON";
			Data->Seq++;
		break;

		case 13 :
			Data->Seq++;
		break;

		case 14 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_FR_HEAD_POWER"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR HEAD POWER ON --------");
//			SplashMsg = "LIN FR HEAD POWER ON";
			Data->Seq++;
		break;

		case 15 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_RL_GANTRY_POWER1"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RL GANTRY POWER1 ON --------");
//			SplashMsg = "LIN RL GANTRY POWER1 ON";
			Data->Seq++;
		break;

		case 16 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_RL_GANTRY_POWER2"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RL GANTRY POWER2 ON --------");
//			SplashMsg = "LIN RL GANTRY POWER2 ON";
			Data->Seq++;
		break;

		case 17 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_RR_GANTRY_POWER1"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR GANTRY POWER1 ON --------");
//			SplashMsg = "LIN RR GANTRY POWER1 ON";
			Data->Seq++;
		break;

		case 18 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_RR_GANTRY_POWER2"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR GANTRY POWER2 ON --------");
//			SplashMsg = "LIN RR GANTRY POWER2 ON";
			Data->Seq++;
		break;

		case 19 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_RL_HEAD_POWER"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RL HEAD POWER ON --------");
//			SplashMsg = "LIN RL HEAD POWER ON";
			Data->Seq++;
		break;

		case 20 :
			Data->Seq++;
		break;

		case 21 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_RR_HEAD_POWER"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR HEAD POWER ON --------");
//			SplashMsg = "LIN RR HEAD POWER ON";
			Data->Seq++;
		break;

		case 22 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["STEPPING_POWER"] = ioOn;
			//Data->SetTimeOut(100);
			Data->SetTimeOut(2000);  // Kevin : Power VaccineÀº Linear main power(LIN_POWER1~3) onµÚ 2~3ÃÊ ÈÄ ON ÇØ¾ßÇÑ´Ù.

			LogEqp->AddLog("[CMD] STEPPING POWER ON --------");
			SplashMsg = "STEPPING POWER ON";
			Data->Seq++;
		break;

		// Kevin : Power VaccineÀº Linear main power(LIN_POWER1~3) onµÚ 2~3ÃÊ ÈÄ ON ÇØ¾ßÇÑ´Ù.
		case 23 :
			if (Data->CheckTimeOut() == false) break;

//			SET_IO["DCP_POWER"] = ioOn;
//			Data->SetTimeOut(300);
//			LogEqp->AddLog("[CMD] DCP POWER ON --------");
//			SplashMsg = "DCP POWER ON";
			Data->Seq++;
		break;

		case 24 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["INDEX_POWER"] = ioOn;
			SET_IO["LIFT_POWER"] = ioOn;
			Data->SetTimeOut(1000);

			LogEqp->AddLog("[CMD] INDEX POWER ON --------");
			LogEqp->AddLog("[CMD] LIFT POWER ON --------");
			SplashMsg = "INDEX POWER ON";
			Data->Seq++;
		break;

		case 25 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["INDEX_BRAKE_FREE"] = ioOff;
			SET_IO["LIFT_BRAKE_FREE"]  = ioOff;
			Data->SetTimeOut(200);

			LogEqp->AddLog("[CMD] INDEX BRAKE FREE OFF --------");
			LogEqp->AddLog("[CMD] LIFT BRAKE FREE OFF --------");
			SplashMsg = "INDEX BRAKE FREE OFF";
			Data->Seq++;
		break;

		case 26 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["INDEX_ENABLE"] = ioOff;
			SET_IO["LIFT_DISABLE"] = ioOff;
			Data->SetTimeOut(200);

			LogEqp->AddLog("[CMD] INDEX ENABLE OFF --------");
			LogEqp->AddLog("[CMD] LIFT ENABLE OFF --------");
			SplashMsg = "INDEX ENABLE OFF";
			Data->Seq++;
		break;

		case 27 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["LIN_AMP1_CTRL_ON"] = ioOn;
			Data->SetTimeOut(300);

			LogEqp->AddLog("[CMD] LIN AMP1 CTRL ON --------");
			SplashMsg = "";
			Data->Seq++;
		break;

		case 28 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_AMP2_CTRL_ON"] = ioOn;
//    		Data->SetTimeOut(300);
//			LogEqp->AddLog("[CMD] LIN AMP2 CTRL ON --------");
//			SplashMsg = "";
			Data->Seq++;
		break;

		case 29 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["EFU_POWER"] = ioOn;
			Data->SetTimeOut(200);

			LogEqp->AddLog("[CMD] EFU POWER ON --------");
			SplashMsg = "EFU POWER ON";
			Data->Seq++;
		break;

		case 30 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["LAMP_ON"] = ioOn;
			SET_IO["ILLUMINATOR"] = ioOn;
			Data->SetTimeOut(500);

			LogEqp->AddLog("[CMD] LAMP, ILLUMINATOR ON --------");
			SplashMsg = "LAMP ON";
			Data->Seq++;
		break;

		case 31 :
			if (Data->CheckTimeOut() == false) break;

            RuningPowerOn_Flag = false;    //Shinbh 20200716	:	RuningPowerOn Flag  (for EMSInterlock Check)
//			if (HWEngine->OnOff["DCP_DC24V"] == ioOn || HWCommon->Simulation == true)
//			{
//				JobDataList->Start("EMGCheck");
				Data->Seq++;
//			}
		break;

		case 32 :
			if( EMSInterlock != NULL )
			{
				EMSInterlock->EMO_RESET = true;
			}

			LogEqp->AddLog("[END] Power On Init Finish--------");
			SplashMsg = "POWER ON INIT FINISH";
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::PowerOffInit(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
//			JobDataList->Stop("EMGCheck"); // Kevin Add

			SimulEvent->SetPowerSaftyIOOff();   // Kevin Simulation Mode
			SimulEvent->SetLoaderSaftyIOOff();  // Kevin Simulation Mode
			LogEqp->AddLog("[START] Power Off Init --------");
			SplashMsg = "";

			SET_IO["SAFETY_RESET"] = ioOff;
			Data->SetTimeOut(500);

			LogEqp->AddLog("[CMD] RESET OFF --------");
			SplashMsg = "RESET OFF";
			Data->Seq++;
		break;

		case 1 :
			if (Data->CheckTimeOut() == false) break;

			HWEngine->Command("^K");
			Data->SetTimeOut(1000);
			SplashMsg = "Command ^K";
			Data->Seq++;
		break;

		case 2 :
			if (Data->CheckTimeOut() == false) break;

//			SET_IO["DCP_POWER"] = ioOff;
//			Data->SetTimeOut(500);
//			LogEqp->AddLog("[CMD] DCP POWER OFF --------");
//			SplashMsg = "DCP POWER OFF";

			SET_IO["TS_BOX_POWER"] = ioOff;
			Data->SetTimeOut(100);
			LogEqp->AddLog("[CMD] ThermoStream BOX POWER OFF --------");
			SplashMsg = "ThermoStream BOX POWER OFF";

			Data->Seq++;
		break;

		case 3 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["LIN_MOTOR_OUTPUT_POWER"] = ioOff;
			Data->SetTimeOut(100);
			LogEqp->AddLog("[CMD] LIN MOTOR OUTPUT POWER OFF --------");
    		SplashMsg = "LIN POWER OFF";
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_POWER2"] = ioOff;
//    		Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN POWER2 OFF --------");
//    		SplashMsg = "LIN POWER2 OFF";
			Data->Seq++;
		break;

		case 5 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_POWER3"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN POWER3 OFF --------");
//			SplashMsg = "LIN POWER3 OFF";
//			Data->Seq++;
			Data->Seq = 21;
		break;

		case 6 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_POWER4"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN POWER4 OFF --------");
//			SplashMsg = "LIN POWER4 OFF";
			Data->Seq++;
		break;

		case 7 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_FL_GANTRY_POWER1"] = ioOff;
//    		Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN FL GANTRY POWER1 OFF --------");
//    		SplashMsg = "LIN FL GANTRY POWER1 OFF";
    		Data->Seq++;
		break;

		case 8 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_FL_GANTRY_POWER2"] = ioOff;
//    		Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN FL GANTRY POWER2 OFF --------");
//    		SplashMsg = "LIN FL GANTRY POWER2 OFF";
    		Data->Seq++;
		break;

		case 9 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_FR_GANTRY_POWER1"] = ioOff;
//    		Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN FR GANTRY POWER1 OFF --------");
//    		SplashMsg = "LIN FR GANTRY POWER1 OFF";
    		Data->Seq++;
		break;

		case 10 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_FR_GANTRY_POWER2"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR GANTRY POWER2 OFF --------");
//			SplashMsg = "LIN FR GANTRY POWER2 OFF";
    		Data->Seq++;
		break;

		case 11 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_FL_HEAD_POWER"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FL HEAD POWER OFF --------");
//			SplashMsg = "LIN FL HEAD POWER OFF";
			Data->Seq++;
		break;

		case 12 :
			Data->Seq++;
		break;

		case 13 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_FR_HEAD_POWER"] = ioOff;
//			Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN FR HEAD POWER OFF --------");
//    		SplashMsg = "LIN FR HEAD POWER OFF";
    		Data->Seq++;
		break;

		case 14 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_RL_GANTRY_POWER1"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RL GANTRY POWER1 OFF --------");
//			SplashMsg = "LIN RL GANTRY POWER1 OFF";
			Data->Seq++;
		break;

		case 15 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_RL_GANTRY_POWER2"] = ioOff;
//    		Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN RL GANTRY POWER2 OFF --------");
//    		SplashMsg = "LIN RL GANTRY POWER2 OFF";
    		Data->Seq++;
		break;

		case 16 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_RR_GANTRY_POWER1"] = ioOff;
//    		Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN RR GANTRY POWER1 OFF --------");
//    		SplashMsg = "LIN RR GANTRY POWER1 OFF";
    		Data->Seq++;
		break;

		case 17 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_RR_GANTRY_POWER2"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR GANTRY POWER2 OFF --------");
//			SplashMsg = "LIN RR GANTRY POWER2 OFF";
    		Data->Seq++;
		break;

		case 18 :
//			if (Data->CheckTimeOut() == false) break;

//			SET_IO["LIN_RL_HEAD_POWER"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RL HEAD POWER OFF --------");
//			SplashMsg = "LIN RL HEAD POWER OFF";
			Data->Seq++;
		break;

		case 19 :
			Data->Seq++;
		break;

		case 20 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_RR_HEAD_POWER"] = ioOff;
//    		Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN RR HEAD POWER OFF --------");
//    		SplashMsg = "LIN RR HEAD POWER OFF";
    		Data->Seq++;
		break;

		case 21 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["STEPPING_POWER"] = ioOff;
			Data->SetTimeOut(200);

    		LogEqp->AddLog("[CMD] STEPPING POWER OFF --------");
    		SplashMsg = "STEPPING POWER OFF";
    		Data->Seq++;
		break;

		case 22 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["LIN_AMP1_CTRL_ON"] = ioOff;
			Data->SetTimeOut(300);

    		LogEqp->AddLog("[CMD] LIN AMP1 CTRL OFF --------");
    		SplashMsg = "LIN AMP1 CTRL OFF";
    		Data->Seq++;
		break;

		case 23 :
//			if (Data->CheckTimeOut() == false) break;

//    		SET_IO["LIN_AMP2_CTRL_ON"] = ioOff;
//    		Data->SetTimeOut(1000);
//    		LogEqp->AddLog("[CMD] LIN AMP2 CTRL OFF --------");
//    		SplashMsg = "LIN AMP2 CTRL OFF";
    		Data->Seq++;
		break;

		case 24 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["INDEX_BRAKE_FREE"] = ioOff;
			SET_IO["LIFT_BRAKE_FREE"] = ioOff;
			Data->SetTimeOut(200);

			LogEqp->AddLog("[CMD] INDEX BRAKE FREE OFF --------");
			LogEqp->AddLog("[CMD] LIFT BRAKE FREE OFF --------");
    		SplashMsg = "INDEX BRAKE FREE OFF";
    		Data->Seq++;
		break;

		case 25 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["INDEX_POWER"] = ioOff;
			SET_IO["LIFT_POWER"] = ioOff;
			Data->SetTimeOut(500);

			LogEqp->AddLog("[CMD] INDEX POWER OFF --------");
			LogEqp->AddLog("[CMD] LIFT POWER OFF --------");
    		SplashMsg = "INDEX POWER OFF";
    		Data->Seq++;
		break;

		case 26 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["INDEX_ENABLE"] = ioOff;
			SET_IO["LIFT_DISABLE"] = ioOff;
			Data->SetTimeOut(100);

			LogEqp->AddLog("[CMD] INDEX ENABLE OFF --------");
			LogEqp->AddLog("[CMD] LIFT ENABLE OFF --------");
			SplashMsg = "INDEX ENABLE OFF";
    		Data->Seq++;
		break;

		case 27 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["LAMP_ON"] = ioOff;
			SET_IO["ILLUMINATOR"] = ioOff;
			Data->SetTimeOut(100);

    		LogEqp->AddLog("[CMD] LAMP, ILLUMINATOR OFF --------");
    		SplashMsg = "LAMP OFF";
			Data->Seq++;
		break;

		case 28 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["EFU_POWER"] = ioOff;
			Data->SetTimeOut(100);

			LogEqp->AddLog("[CMD] EFU POWER OFF --------");
			SplashMsg = "EFU POWER OFF";
			Data->Seq++;
		break;

		case 29 :
			if (Data->CheckTimeOut() == false) break;

			SET_IO["MAIN_POWER"] = ioOff;
			Data->SetTimeOut(1000);

			LogEqp->AddLog("[CMD] MAIN_POWER OFF --------");
			SplashMsg = "MAIN_POWER OFF";
			Data->Seq++;
		break;

		case 30 :
			if (Data->CheckTimeOut() == false) break;

			LogEqp->AddLog("[END] Power Off Init --------");
			SplashMsg = "POWER OFF INIT FINISH";
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

bool _AutoLinear::HomeCheck()
{
	if( !HWCommon->IOReset ) return true; // Kevin without ioreset Mode( IO Reset 없이 장비 구동하기위해 )

	if (HWEngine->IsHome("FRONT_LEFT_CAMERA"	) == false) return false;
	if (HWEngine->IsHome("FRONT_LEFT_PROBER"	) == false) return false;

	if (HWEngine->IsHome("FRONT_RIGHT_CAMERA"	) == false) return false;
	if (HWEngine->IsHome("FRONT_RIGHT_PROBER"	) == false) return false;

	if (HWEngine->IsHome("REAR_LEFT_CAMERA"		) == false) return false;
	if (HWEngine->IsHome("REAR_LEFT_PROBER"		) == false) return false;

	if (HWEngine->IsHome("REAR_RIGHT_CAMERA"	) == false) return false;
	if (HWEngine->IsHome("REAR_RIGHT_PROBER"	) == false) return false;

	if (HWEngine->IsHome("FRONT_RIGHT_PUSHPULL"	) == false) return false;
	if (HWEngine->IsHome("REAR_RIGHT_PUSHPULL"	) == false) return false;

	if (HWEngine->IsHome("STAGE_THETA"			) == false) return false;
	if (HWEngine->IsHome("STAGE_INDEX"			) == false) return false;

	// Kevin Simulation Mode : Simulation시 Stepping Motor는 Home시나리오가 있으나 리니어가 없어서 리니어는 확인안하고 return
	if( HWCommon->Simulation )
	{
		// Kevin add : EQP Initialized Flag
		if( RunData->RunData["RUN"]["INIT"] == "INIT" )
		{
			return true;
		}
	}
	if (HWEngine->IsHome("FRONT_LEFT_HEAD"	) == false) return false;
	if (HWEngine->IsHome("FRONT_RIGHT_HEAD"	) == false) return false;
	if (HWEngine->IsHome("FRONT_GANTRY"		) == false) return false;
	if (HWEngine->IsHome("REAR_LEFT_HEAD"	) == false) return false;
	if (HWEngine->IsHome("REAR_RIGHT_HEAD"	) == false) return false;
	if (HWEngine->IsHome("REAR_GANTRY"		) == false) return false;

	return true;
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::GetLinearMovePos(_JobData *Data, _LinMovePos &Pos)
{
	float FLx, FRx, Fy;
	float RLx, RRx, Ry;

	float fl, fc, fr, fg;
	float rl, rc, rr, rg;
	String Log;
	String tmpVar;

	// front left  AVOID or limit check
	tmpVar = Data->Variable["FL"];
	if( tmpVar == "NONE" )
	{
		fl = HWEngine->ReadLP["FRONT_LEFT_HEAD"];
		FLx = fl;
		Log.sprintf(L"[CMD] FL don't Move.");
		LogEqp->AddLog(Log);
	}
	else if( tmpVar == "AVOID" )
	{
		fl = StrToFloat(PosData->Value["LINEAR_AVOID"]["Front" ]["Left"]);
		FLx = fl;
		Log.sprintf(L"[CMD] FL move to Avoid : %10.2f", fl);
		LogEqp->AddLog(Log);
	}
	else if( tmpVar == "AVOID2" )
	{
		fl = StrToFloat(PosData->Value["LINEAR_AVOID2"]["Front" ]["Left"]);
		FLx = fl;
		Log.sprintf(L"[CMD] FL move to Avoid2 : %10.2f", fl);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "LIMITN")
	{
		fl = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left" ]["Negative"]);
		FLx = fl;
		Log.sprintf(L"[CMD] FL move to LimitN : %10.2f", fl);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "LIMITP")
	{
		fl = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-right" ]["Value"]);
		FLx = fl;
		Log.sprintf(L"[CMD] FL move to limitP : %10.2f", fl);
		LogEqp->AddLog(Log);
	}
	else
	{
		fl = StrToFloat(tmpVar);
		FLx = fl;
		Log.sprintf(L"[CMD] FL move to : %10.2f", fl);
		LogEqp->AddLog(Log);
	}

	tmpVar = Data->Variable["FR"];
	if( tmpVar == "NONE" )
	{
		fr = HWEngine->ReadLP["FRONT_RIGHT_HEAD"];
		FRx = fr;
		Log.sprintf(L"[CMD] FR don't move.");
		LogEqp->AddLog(Log);
	}
	else if( tmpVar == "AVOID" )
	{
		fr = StrToFloat(PosData->Value["LINEAR_AVOID"]["Front" ]["Right"]);
		FRx = fr;
		Log.sprintf(L"[CMD] FR move to Avoid : %10.2f", fr);
		LogEqp->AddLog(Log);
	}
	else if( tmpVar == "AVOID2" )
	{
		fr = StrToFloat(PosData->Value["LINEAR_AVOID2"]["Front" ]["Right"]);
		FRx = fr;
		Log.sprintf(L"[CMD] FR move to Avoid2 : %10.2f", fr);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "LIMITN")
	{
		fr = HWEngine->ReadLP["FRONT_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-right" ]["Value"]);
		FRx = fr;
		Log.sprintf(L"[CMD] FR move to LimitN : %10.2f", fr);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "LIMITP")
	{
		fr = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front right" ]["Positive"]);
		FRx = fr;
		Log.sprintf(L"[CMD] FR move to limitP : %10.2f", fr);
		LogEqp->AddLog(Log);
	}
	else
	{
		fr = StrToFloat(tmpVar );
		FRx = fr;
		Log.sprintf(L"[CMD] FR move to : %10.2f", fr);
		LogEqp->AddLog(Log);
	}

	tmpVar = Data->Variable["FG"];
	if (tmpVar == "NONE")
	{
		fg = HWEngine->ReadLP["FRONT_GANTRY"];
		Fy = fg;
		Log.sprintf(L"[CMD] FG don't move.");
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "AVOID")
	{
		fg = StrToFloat(PosData->Value["LINEAR_AVOID"]["Front" ]["Gantry"]);
		Fy = fg;
		Log.sprintf(L"[CMD] FG move to Avoid : %10.2f", fg);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "AVOID2")
	{
		fg = StrToFloat(PosData->Value["LINEAR_AVOID2"]["Front" ]["Gantry"]);
		Fy = fg;
		Log.sprintf(L"[CMD] FG move to Avoid2 : %10.2f", fg);
		LogEqp->AddLog(Log);
	}
	else if(tmpVar == "LIMITN")
	{
		fg = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry" ]["Negative"]);
		Fy = fg;
		Log.sprintf(L"[CMD] FG move to Avoid : %10.2f", fg);
		LogEqp->AddLog(Log);
    }
	else if (tmpVar == "LIMITP")
	{
		fg = HWEngine->ReadLP["REAR_GANTRY"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry-Rear gantry" ]["Value"]);
		Fy = fg;
		Log.sprintf(L"[CMD] FG move to(limitP) : %10.2f", fg);
		LogEqp->AddLog(Log);
	}
	else
	{
		fg = StrToFloat(tmpVar );
		Fy = fg;
		Log.sprintf(L"[CMD] FG move to : %10.2f", fg);
		LogEqp->AddLog(Log);
	}

	tmpVar = Data->Variable["RL"];
	if( tmpVar == "NONE" )
	{
		rl = HWEngine->ReadLP["REAR_LEFT_HEAD"];
		RLx = rl;
		Log.sprintf(L"[CMD] RL don't move.");
		LogEqp->AddLog(Log);
	}
	else if( tmpVar == "AVOID" )
	{
		rl = StrToFloat(PosData->Value["LINEAR_AVOID"]["Rear" ]["Left"]);
		RLx = rl;
		Log.sprintf(L"[CMD] RL move to Avoid : %10.2f", rl);
		LogEqp->AddLog(Log);
	}
	else if( tmpVar == "AVOID2" )
	{
		rl = StrToFloat(PosData->Value["LINEAR_AVOID2"]["Rear" ]["Left"]);
		RLx = rl;
		Log.sprintf(L"[CMD] RL move to Avoid : %10.2f", rl);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "LIMITN")
	{
		rl = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left" ]["Negative"]);
		RLx = rl;
		Log.sprintf(L"[CMD] RL move to LimitN : %10.2f", rl);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "LIMITP")
	{
		rl = HWEngine->ReadLP["REAR_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-right" ]["Value"]);
		RLx = rl;
		Log.sprintf(L"[CMD] RL move to limitP : %10.2f", rl);
		LogEqp->AddLog(Log);
	}
	else
	{
		rl = StrToFloat(tmpVar );
		RLx = rl;
		Log.sprintf(L"[CMD] RL move to : %10.2f", rl);
		LogEqp->AddLog(Log);
	}

	tmpVar = Data->Variable["RR"];
	if( tmpVar == "NONE" )
	{
 		rr = HWEngine->ReadLP["REAR_RIGHT_HEAD"];
		RRx = rr;
		Log.sprintf(L"[CMD] RR don't move.");
		LogEqp->AddLog(Log);
	}
	else if( tmpVar == "AVOID" )
	{
		rr = StrToFloat(PosData->Value["LINEAR_AVOID"]["Rear" ]["Right"]);
		RRx = rr;
		Log.sprintf(L"[CMD] RR move to Avoid : %10.2f", rr);
		LogEqp->AddLog(Log);
	}
		else if( tmpVar == "AVOID2" )
	{
		rr = StrToFloat(PosData->Value["LINEAR_AVOID2"]["Rear" ]["Right"]);
		RRx = rr;
		Log.sprintf(L"[CMD] RR move to Avoid : %10.2f", rr);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "LIMITN")
	{
		rr = HWEngine->ReadLP["REAR_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-right" ]["Value"]);
		RRx = rr;
		Log.sprintf(L"[CMD] RR move to LimitN : %10.2f", rr);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "LIMITP")
	{
		rr = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear right" ]["Positive"]);
		RRx = rr;
		Log.sprintf(L"[CMD] RR move to limitP : %10.2f", rr);
		LogEqp->AddLog(Log);
	}
	else
	{
		rr = StrToFloat(tmpVar );
		RRx = rr;
		Log.sprintf(L"[CMD] RR move to : %10.2f", rr);
		LogEqp->AddLog(Log);
	}

	tmpVar = Data->Variable["RG"];
	if (tmpVar == "NONE")
	{
		rg = HWEngine->ReadLP["REAR_GANTRY"];
		Ry = rg;
		Log.sprintf(L"[CMD] RG don't move.");
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "AVOID")
	{
		rg = StrToFloat(PosData->Value["LINEAR_AVOID"]["Rear" ]["Gantry"]);
		Ry = rg;
		Log.sprintf(L"[CMD] RG move to Avoid : %10.2f", rg);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "AVOID2")
	{
		rg = StrToFloat(PosData->Value["LINEAR_AVOID2"]["Rear" ]["Gantry"]);
		Ry = rg;
		Log.sprintf(L"[CMD] RG move to Avoid : %10.2f", rg);
		LogEqp->AddLog(Log);
	}
	else if(tmpVar == "LIMITN")
	{
		rg = HWEngine->ReadLP["FRONT_GANTRY"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry-Rear gantry" ]["Value"]);
		Ry = rg;
		Log.sprintf(L"[CMD] RG move to Avoid : %10.2f", rg);
		LogEqp->AddLog(Log);
	}
	else if (tmpVar == "LIMITP")
	{
		rg = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear gantry" ]["Posirive"]);
		Ry = rg;
		Log.sprintf(L"[CMD] RG move to limitP : %10.2f", rg);
		LogEqp->AddLog(Log);
	}
	else
	{
		rg = StrToFloat(tmpVar );
		Ry = rg;
		Log.sprintf(L"[CMD] RG move to : %10.2f", rg);
		LogEqp->AddLog(Log);
	}

	Pos.FLX = FLx;
	Pos.FRX = FRx;
	Pos.FY  = Fy;

	Pos.RLX = RLx;
	Pos.RRX = RRx;
	Pos.RY  = Ry;
}
//---------------------------------------------------------------------------

bool _AutoLinear::LinearMoveCheck(_JobData *Data, String &Code, _LinMovePos &LinPos)
{
	float Pos, N_Pos, P_Pos;
	Code = "";

	// limit position set
	//Variant Type and String "!=" ºñ±³½Ã TDateType À¸·Î ÀÎ½ÄµÊ. ÄÄÆÄÀÏ·¯ ¹ö±×ÀÎµí.  '==" ºñ±³´Â Àß µÊ.

	Variant NONE = "NONE";

	if ( ChkTypeStr(Data->Variable["FL"]) != true || Data->Variable["FL"] != NONE)
	{
		Pos     = LinPos.FLX;
		N_Pos   = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left" ]["Negative"]);
		P_Pos	= LinPos.FRX - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-right"]["Value"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Front left position(%f) < front left N-Limit (%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2030";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Front left position(%f) > front right position (%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2030";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["FR"]) != true || Data->Variable["FR"] != NONE )
	{
		Pos     = LinPos.FRX;
		N_Pos   = LinPos.FLX + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-right"]["Value"]);
		P_Pos	= StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front right" ]["Positive"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Front right position(%f) < front left position(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2032";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Front right position(%f) > front right positive limit(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2032";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["RL"]) != true || Data->Variable["RL"] != NONE )
	{
		Pos       = LinPos.RLX;
		N_Pos     = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left" ]["Negative"]);
		P_Pos	  = LinPos.RRX - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-right"]["Value"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Rear left position(%f) < Rear left N-Limit(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2034";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Rear left position(%f) > Rear right position(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2034";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["RR"]) != true || Data->Variable["RR"] != NONE )
	{
		Pos       = LinPos.RRX;
		N_Pos   = LinPos.RLX + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-right"]["Value"]);
		P_Pos	= StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear right" ]["Positive"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Rear right position(%f) < Rear right position(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2036";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Rear right position(%f) > Rear right P-Limit(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2036";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["FG"]) != true || Data->Variable["FG"] != NONE )
	{
		Pos       = LinPos.FY;
		N_Pos 	  = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry" ]["Negative"]);
		P_Pos     = LinPos.RY - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry-Rear gantry"]["Value"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Front gantry position(%f) < Front gantry N-Limit(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2033";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Front gantry position(%f) > Rear gantry position(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2033";
			return false;
		}
	}

	if ( ChkTypeStr(Data->Variable["RG"]) != true || Data->Variable["RG"] != NONE )
	{
		Pos       = LinPos.RY;
		N_Pos 	  = LinPos.FY + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front gantry-Rear gantry"]["Value"]);
		P_Pos     = StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear gantry" ]["Positive"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Rear gantry position(%f) < Front gantry position(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2037";
			return false;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Rear gantry position(%f) > Rear gantry P-Limit(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2037";
			return false;
		}
	}
	return true;
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::SemiAutoRun(_JobData *Data)
{
    String Code		= "";
	String Cnt		= "";
	String ppid 	= "";

	String sDate 	= "";
	String sTime 	= "";
	String sFilePath= "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Semi Run ----------- ");

			RunData->RunData["RUN"]["MODE"] = "SEMI-AUTO";
			RunData->RunData["RUN"]["EXECUTE"] = "SEMI-AUTO";

			m_RepeatCnt = 0;
			Data->Variable["RepeatCurCnt"] = m_RepeatCnt;

    		m_gid = DMCIMComm->GlassData["H_PANELID"];
    		m_lid = DMCIMComm->GlassData["LOTID"];

//			ppid = DMCIMComm->GlassData["PPID"];

			if( RunData->RunData["RUN"]["MMG_PPID"] == "" )	ppid = Data->Variable["PPID"];
			else											ppid = RunData->RunData["RUN"]["MMG_PPID"];

			ppid = ppid + ".xml";

			if( PPID->Open("PPID\\" + ppid ) == false )
			{
				Data->Alarm("6000");
				break;
			}

//			DMCIMComm->FireEvent("CURRENT_RECIPE_CHANGE",RunData->RunData["RUN"]["CURRENT_RECIPE_ID"],RunData->RunData["RUN"]["CURRENT_RECIPE_ID"]);

//			// Kevin add 2014.11.06 : Contact Resist test
//			if( ppid == "ContactResistTest.xml" )
//			{
//				Data->Seq = 8;
//				break;
//			}

			Data->Seq = 10;
		break;

//		// Kevin add 2014.11.06 : Contact Resist test
//		case 8 :
//			JobDataList->Variable["MoveIndexMotor"]["NewPos"] = PosData->Value["STAGE_POS"]["Angle 0"]["Value"];
//			JobDataList->Start("MoveIndexMotor");
//
//			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = PosData->Value["THETA_POS"]["Theta 0"]["Value"];
//			JobDataList->Start("MoveThetaMotor");
//			Data->Seq = 9;
//		break;
//
//		// Kevin add 2014.11.06 : Contact Resist test
//		case 9 :
//			if( JobDataList->GetState("MoveIndexMotor") != jbsNone ) break;
//			if( JobDataList->GetState("MoveThetaMotor") != jbsNone ) break;
//
//			Data->Seq = 11;
//		break;

		case 10 :
			if ( JobDataList->GetState("GlassAlignType2") != jbsNone ) break;

            sDate	 = FormatDateTime("YYYYMMDD",Now());
			sTime	 = FormatDateTime("hhnnss"	,Now());
			sFilePath = DMCIMComm->GlassData["H_PANELID"];
			sFilePath += "-" + sDate + sTime;

			JobDataList->Variable["MeasureRun"]["IMGFILEPATH"] 		= sFilePath;
			JobDataList->Variable["GlassAlignType2"]["IMGFILEPATH"] = sFilePath;

    		if (Data->Variable["ALIGN"] == "TRUE")
    		{
    			JobDataList->Variable["GlassAlignType2"]["AlignRecipe"]
    			=    PPID->GetAttribute("DATASECTION|GENERAL|BASIC" , "Align recipe", "Value");

    			JobDataList->Variable["GlassAlignType2"]["IMGSAVE"]
    			=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Align image save", "Value");

    			JobDataList->Variable["GlassAlignType2"]["VISIONRECIPE"]
    			=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe", "Value");

				JobDataList->Variable["GlassAlignType2"]["REMOTE"] 		= "TRUE";

				AutoStage->PreAlignFinished = false;
				JobDataList->Start("GlassAlignType2");
    		}
			Data->Seq++;
		break;

		case 11 :
			if (JobDataList->GetState("GlassAlignType2") != jbsNone)   break;

			// 180509 Tester Communication Modify
			if ( JobDataList->GetState("TesterINI_GST") != jbsNone ) break;

			if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "FALSE" && RunData->RunData["RUN"]["MMG_PPID"] == "" && Data->Variable["Tester"] == "TRUE" )
			{
//				AutoTester->gbLot = false;
				JobDataList->Start("TesterINI_GST");
			}
			//------------------------------------

//			if( Data->Variable["Tester"] == "TRUE" && Data->Variable["REPEAT"] == "TRUE" && RunData->RunData["RUN"]["MMG_PPID"] == "")
//			{
//				//DMCIMComm->GlassData["TPPID"]   = PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Tester Recipe", "Value");
//				//DMCIMComm->GlassData["GLASSID"] = m_gid + "_" + IntToStr(m_RepeatCnt + 1);
//				//DMCIMComm->GlassData["LOTID"]   = m_lid + "_" + IntToStr(m_RepeatCnt + 1);
//
//				//DMCIMComm->GlassData["GLASSID"] = m_gid ;
//				JobDataList->Start("TCPIP_TesterINI_GST");
//			}
//			else if( Data->Variable["Tester"] == "TRUE" && RunData->RunData["RUN"]["MMG_PPID"] == "" )
//			{
//				//DMCIMComm->GlassData["TPPID"]   = PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Tester Recipe", "Value");
//				//DMCIMComm->GlassData["GLASSID"] = m_gid;
//				//DMCIMComm->GlassData["LOTID"]   = m_lid;
//				JobDataList->Start("TCPIP_TesterINI_GST");
//			}
			Data->Seq++;
		break;

		case 12 :
			if (JobDataList->GetState("TesterINI_GST") != jbsNone)   break;

    		if (JobDataList->GetState("MeasureRun") != jbsNone)   break;

			JobDataList->Variable["MeasureRun"]["Tester"] 		= Data->Variable["Tester"];
    		JobDataList->Variable["MeasureRun"]["ContactSkip"] 	= Data->Variable["ContactSkip"];
			JobDataList->Variable["MeasureRun"]["GLASSID"] 		= DMCIMComm->GlassData["H_PANELID"];
			JobDataList->Variable["MeasureRun"]["STEPID"] 		= DMCIMComm->GlassData["STEPID"];

			JobDataList->Start("MeasureRun");

			Data->Seq++;
		break;

		case 13 :
			if (JobDataList->GetState("MeasureRun") != jbsNone)   break;
			if( RunData->RunData["RUN"]["MMG_PPID"] != "" )
			{
				Data->Seq = 0;
				break;
            }
			RunData->RunData["RUN"]["MMG_PPID"] = "";
			AutoRun->MMGCount = 1;
			if( Data->Variable["Tester"] == "TRUE" )
			{
//				JobDataList->Start("TCPIP_TesterGED");
				JobDataList->Start("TesterGED");
			}
    		Data->Seq++;
		break;

		case 14 :
			if (JobDataList->GetState("TCPIP_TesterGED") != jbsNone)   break;
			if (UpperCase(Data->Variable["REPEAT"]) == "TRUE")
    		{
    			Cnt = Data->Variable["RepeatCnt"];

				m_RepeatCnt++;
				Data->Variable["RepeatCurCnt"] = m_RepeatCnt;

				if( m_RepeatCnt < StrToIntDef(Cnt,0) )
				{
					String Log;
					Log.sprintf(L"[CHECK] Repeate mode ON - Set(%d), Cur(%d)\n",StrToIntDef(Cnt,0),m_RepeatCnt);
					//LogEqp->AddLog("[CHECK] Repeate mode ON");
					LogEqp->AddLog(Log);
    				Data->Seq = 10;
					break;
    			}
			}

			// 180509 Tester Communication Modify
			if( Data->Variable["Tester"] == "TRUE" )
			{
//				JobDataList->Start("TCPIP_TesterLED");
				JobDataList->Start("TesterLED");
			}
			//-------------------------------------

    		Data->Seq = 20;
		break;

		case 20 :
			// 180509 Tester Communication Modify
			if (JobDataList->GetState("TCPIP_TesterLED") != jbsNone)   break;
			//-------------------------------------

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");
    		Data->Seq++;
		break;

		case 21 :
			if (JobDataList->GetState("MoveLinearAll") != jbsNone)   break;

	        RunData->RunData["RUN"]["MODE"]    = "NONE";
			RunData->RunData["RUN"]["EXECUTE"] = "NONE";
			RunData->RunData["RUN"]["MMG_PPID"] = "";
			AutoRun->MMGCount = 1;

    		LogEqp->AddLog("[END] Semi Run ----------- ");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::MoveLinearAllSubSite(_JobData *Data)
{
	String Code, Log;
	float Speed, Speed2, AccTime;

	String tmpVar = "";

	String tmp;
	float pos, flprober, frprober, rlprober, rrprober;

	Code = AmpAlarm();

	if (Code != "")
	{
		Data->Alarm(Code);
		LinearPowerOff();	// JJangse 2018.06.30 : Linear AmpError
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] 	== true) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] 	== true) break;
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] 		== true) break;
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] 	== true) break;

			LogEqp->AddLog("[START] Subsite Move linear--------")    ;

			tmp = PosData->Value["FRONT_LEFT_POS"]["Probe Card contact ready"]["Value"];
			flprober  = StrToFloatDef(tmp,0);

			tmp = PosData->Value["FRONT_RIGHT_POS"]["Probe Card contact ready"]["Value"];
			frprober  = StrToFloatDef(tmp,0);

			tmp = PosData->Value["REAR_LEFT_POS"]["Probe Card contact ready"]["Value"];
			rlprober  = StrToFloatDef(tmp,0);

    		tmp =  PosData->Value["REAR_RIGHT_POS"]["Probe Card contact ready"]["Value"];
    		rrprober  = StrToFloatDef(tmp,0);

    		Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);

    		pos = HWEngine->ReadLP["FRONT_LEFT_PROBER"];
			if( flprober - pos < -1 )
			{
    			HWEngine->Speed["FRONT_LEFT_PROBER"] 	= Speed  ;
				HWEngine->Move["FRONT_LEFT_PROBER"]     = flprober;
			}

    		pos = HWEngine->ReadLP["FRONT_RIGHT_PROBER"];
    		if( frprober - pos < -1 )
    		{
    			HWEngine->Speed["FRONT_RIGHT_PROBER"] 	= Speed  ;
    			HWEngine->Move["FRONT_RIGHT_PROBER"]    = frprober;
    		}

    		pos = HWEngine->ReadLP["REAR_LEFT_PROBER"];
    		if( rlprober - pos < -1 )
    		{
    			HWEngine->Speed["REAR_LEFT_PROBER"] 	= Speed  ;
				HWEngine->Move["REAR_LEFT_PROBER"]      = rlprober;
			}

    		pos = HWEngine->ReadLP["REAR_RIGHT_PROBER"];
    		if( rrprober - pos < -1 )
    		{
    			HWEngine->Speed["REAR_RIGHT_PROBER"]   = Speed  ;
    			HWEngine->Move["REAR_RIGHT_PROBER"]    = rrprober;
    		}
    		LogEqp->AddLog("All prober card up Start.");

    		Data->Seq++;
		break;

		case 1 :
			if( HWEngine->IsMoving["FRONT_LEFT_PROBER"]   == true ) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_PROBER"]  == true ) break;
			if( HWEngine->IsMoving["REAR_LEFT_PROBER"]    == true ) break;
			if( HWEngine->IsMoving["REAR_RIGHT_PROBER"]   == true ) break;

    		LogEqp->AddLog("All prober card up finished.");

			if( CheckProbeCardContact(Code) == true )
			{
				Data->Alarm(Code);
				break;
    		}
    		LogEqp->AddLog("Prober card edge sensor check .. Ok");

			Data->Seq++;
		break;

		case 2 :
			Speed  = StrToFloat(SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
			Speed2 = StrToFloat(SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);

			HWEngine->Speed["FRONT_LEFT_HEAD"	] = Speed;
			HWEngine->Speed["FRONT_RIGHT_HEAD"	] = Speed;
			HWEngine->Speed["FRONT_GANTRY"		] = Speed2;
			HWEngine->Speed["REAR_LEFT_HEAD"	] = Speed;
			HWEngine->Speed["REAR_RIGHT_HEAD"	] = Speed;
			HWEngine->Speed["REAR_GANTRY"		] = Speed2;

			AccTime = StrToFloat(SpeedData->Value["LINEAR"]["SubSite AccTime"]["Value"]);

			HWEngine->AccTime["FRONT_LEFT_HEAD"	] = AccTime;
			HWEngine->AccTime["FRONT_RIGHT_HEAD"] = AccTime;
			HWEngine->AccTime["FRONT_GANTRY"	] = AccTime;
			HWEngine->AccTime["REAR_LEFT_HEAD"	] = AccTime;
			HWEngine->AccTime["REAR_RIGHT_HEAD"	] = AccTime;
			HWEngine->AccTime["REAR_GANTRY"		] = AccTime;

			GetLinearMovePos(Data,LinMovePos) ;

			if (LinearMoveCheck(Data, Code,LinMovePos) == false )
    		{
    			Data->Alarm(Code);
				break;
    		}

			if (CheckProbeCardContact(Code) == true)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] probe card separate..NG")    ;
				break;
    		}

    		LogEqp->AddLog("[CHECK] probe card separate..ok")    ;
    		if (AutoStage->CheckRobotArmIn(Code) == true)
			{
				Data->Alarm(Code);
				LogEqp->AddLog("[CHECK] Robot arm check..NG")   ;
				break;
    		}

    		LogEqp->AddLog("[CHECK] Robot arm check..ok")   ;
			if (AutoStage->CheckMoveSafe(Code) == false)
			{
    			Data->Alarm(Code);
    			LogEqp->AddLog("[CHECK] Lift/Align/Guide pin..NG") ;
				break;
    		}

    		LogEqp->AddLog("[CHECK] Lift/Align/Guide pin..ok") ;

    		Data->Seq++;
		break;

		case 3 :
			if (HWEngine->IsMoving["FRONT_LEFT_HEAD"	] == true) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_HEAD"	] == true) break;
			if (HWEngine->IsMoving["REAR_LEFT_HEAD"		] == true) break;
			if (HWEngine->IsMoving["REAR_RIGHT_HEAD"	] == true) break;
    		if (HWEngine->IsMoving["FRONT_GANTRY"		] == true) break;
			if (HWEngine->IsMoving["REAR_GANTRY"		] == true) break;

			tmpVar = Data->Variable["FL"];
			if( tmpVar == "NONE" ){}
			else HWEngine->Move["FRONT_LEFT_HEAD"] 		= LinMovePos.FLX;

			tmpVar = Data->Variable["FR"];
			if( tmpVar == "NONE" ){}
			else HWEngine->Move["FRONT_RIGHT_HEAD"] 	= LinMovePos.FRX;

			tmpVar = Data->Variable["FG"];
			if( tmpVar == "NONE" ){}
			else HWEngine->Move["FRONT_GANTRY"] 		= LinMovePos.FY;

			tmpVar = Data->Variable["RL"];
			if( tmpVar == "NONE" ){}
			else HWEngine->Move["REAR_LEFT_HEAD"] 		= LinMovePos.RLX;

			tmpVar = Data->Variable["RR"];
			if( tmpVar == "NONE" ){}
			else HWEngine->Move["REAR_RIGHT_HEAD"] 		= LinMovePos.RRX;

			tmpVar = Data->Variable["RG"];
			if( tmpVar == "NONE" ){}
    		else HWEngine->Move["REAR_GANTRY"] 			= LinMovePos.RY;

    		Data->Seq++;
		break;

		case 4 :
			if (HWEngine->IsMoving["FRONT_LEFT_HEAD"	] == true) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_HEAD"	] == true) break;
			if (HWEngine->IsMoving["REAR_LEFT_HEAD"		] == true) break;
			if (HWEngine->IsMoving["REAR_RIGHT_HEAD"	] == true) break;
			if (HWEngine->IsMoving["FRONT_GANTRY"		] == true) break;
    		if (HWEngine->IsMoving["REAR_GANTRY"		] == true) break;

    		LogEqp->AddLog("[END] Subsite move linear--------");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2016.01.26 : Modify (프로그램 느려짐 현상 때문에 수정)
void _fastcall _AutoLinear::NaviCalculation(_JobData *Data)
{
	float FG,RG;

	switch( Data->Seq )
	{
		case 0 :
			Data->SetDelay(10);
    		Data->Seq++;
		break;

		case 1 :
			if( Data->CheckDelay() == true )
			{
				FG = HWEngine->ReadLP["FRONT_GANTRY"];

				s_StageNavi.Linear[0].x = HWEngine->ReadLP["FRONT_LEFT_HEAD"] - s_StageNavi.Stage_BaseX;
				s_StageNavi.Linear[0].y = FG 	  - s_StageNavi.Stage_BaseY;

				s_StageNavi.Linear[1].x = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - s_StageNavi.Stage_BaseX - s_StageNavi.FR_OffsetX;
				s_StageNavi.Linear[1].y = FG 		- s_StageNavi.Stage_BaseY - s_StageNavi.FR_OffsetY;

				RG = HWEngine->ReadLP["REAR_GANTRY"];

				s_StageNavi.Linear[2].x = HWEngine->ReadLP["REAR_LEFT_HEAD"] - s_StageNavi.Stage_BaseX - s_StageNavi.RL_OffsetX;
				s_StageNavi.Linear[2].y = RG 	   - s_StageNavi.Stage_BaseY - s_StageNavi.RL_OffsetY;

				RG = HWEngine->ReadLP["REAR_GANTRY"];
				s_StageNavi.Linear[3].x = HWEngine->ReadLP["REAR_RIGHT_HEAD"]   - s_StageNavi.Stage_BaseX - s_StageNavi.RR_OffsetX;
				s_StageNavi.Linear[3].y = RG 	   - s_StageNavi.Stage_BaseY - s_StageNavi.RR_OffsetY;

				s_StageNavi.Stage_Rotation = (HWEngine->ReadLP["STAGE_INDEX"] - StrToFloatDef(PosData->Value["STAGE_POS"]["Angle 0"]["Value"],0)) ;
//				Data->Seq++;
				Data->Seq = 0;
			}
		break;

//		case 2 :
//			// Kevin Center Coordinate
//			FG = HWEngine->ReadLP["FRONT_GANTRY"];
//
//			s_StageNavi.Linear[0].x = HWEngine->ReadLP["FRONT_LEFT_HEAD"] - s_StageNavi.Stage_BaseX;
//			s_StageNavi.Linear[0].y = FG 	  - s_StageNavi.Stage_BaseY;
//
//			s_StageNavi.Linear[1].x = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - s_StageNavi.Stage_BaseX - s_StageNavi.FR_OffsetX;
//			s_StageNavi.Linear[1].y = FG 		- s_StageNavi.Stage_BaseY - s_StageNavi.FR_OffsetY;
//
//			RG = HWEngine->ReadLP["REAR_GANTRY"];
//
//			s_StageNavi.Linear[2].x = HWEngine->ReadLP["REAR_LEFT_HEAD"] - s_StageNavi.Stage_BaseX - s_StageNavi.RL_OffsetX;
//			s_StageNavi.Linear[2].y = RG 	   - s_StageNavi.Stage_BaseY - s_StageNavi.RL_OffsetY;
//
//			RG = HWEngine->ReadLP["REAR_GANTRY"];
//			s_StageNavi.Linear[3].x = HWEngine->ReadLP["REAR_RIGHT_HEAD"]   - s_StageNavi.Stage_BaseX - s_StageNavi.RR_OffsetX;
//			s_StageNavi.Linear[3].y = RG 	   - s_StageNavi.Stage_BaseY - s_StageNavi.RR_OffsetY;
//
//			s_StageNavi.Stage_Rotation = (HWEngine->ReadLP["STAGE_INDEX"] - StrToFloatDef(PosData->Value["STAGE_POS"]["Angle 0"]["Value"],0)) ;
//
//			Data->Seq = 0;
//		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2016.01.26 : Modify (프로그램 느려짐 현상 때문에 수정)
void _fastcall _AutoLinear::NaviCalculationDev(_JobData *Data)
{
	static int iSD = 0;
	int iHeadNum;
	_IOOnOff ret;
	String ioname;

	float nxs, nxe, nys,nye;

	float sizex, sizey;

	switch( Data->Seq )
	{
		case 0 :
			Data->SetDelay(100);
			Data->Inc();
		break;

		case 1 :
			// Back Light 존 표기
			if( Data->CheckDelay() == false ) break;

			// JJangse tmp
			// 180316 fixed by james
			if( false == g_bYESFAB )
			{
				if( s_StageNavi.SD_Pos[iSD].Type == "BL" )
				{
					iHeadNum = 0;
					while( iHeadNum < MAX_HEAD )
					{
						ioname = "";
						ioname = ioname + "H" + IntToStr(iHeadNum+1) + "_B" + IntToStr(iSD+1);

						ret = HWEngine->OnOff[ioname];

						if( ret == ioOn )
						{
							s_StageNavi.BL_RGB[iSD].R = 1.0;
							s_StageNavi.BL_RGB[iSD].G = 1.0;
							s_StageNavi.BL_RGB[iSD].B = 1.0;
							break;
						}

						rot(&nxs,&nys, s_StageNavi.SD_Pos[iSD].posx - s_StageNavi.SD_Pos[iSD].sizex/2, s_StageNavi.SD_Pos[iSD].posy - s_StageNavi.SD_Pos[iSD].sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);
						rot(&nxe,&nye, s_StageNavi.SD_Pos[iSD].posx + s_StageNavi.SD_Pos[iSD].sizex/2, s_StageNavi.SD_Pos[iSD].posy + s_StageNavi.SD_Pos[iSD].sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);

						if( nxs > nxe ) swap(nxs, nxe);
						if( nys > nye ) swap(nys, nye);

						if( s_StageNavi.Linear[iHeadNum].x > nxs && s_StageNavi.Linear[iHeadNum].x < nxe &&
							s_StageNavi.Linear[iHeadNum].y > nys && s_StageNavi.Linear[iHeadNum].y < nye )
						{
							s_StageNavi.BL_RGB[iSD].R = 0.803922;
							s_StageNavi.BL_RGB[iSD].G = 0.803922;
							s_StageNavi.BL_RGB[iSD].B = 0.756863;
							break;
						}
						else
						{
							s_StageNavi.BL_RGB[iSD].R = 0;
							s_StageNavi.BL_RGB[iSD].G = 0;
							s_StageNavi.BL_RGB[iSD].B = 0;
						}
						++iHeadNum;
					}
				}
			}
			//

			// Kevin 2016.01.26 : Modify (프로그램 느려짐 현상 때문에 수정)
			if( iSD < MAX_SDPOS - 1 )
			{
				iSD++;
				Data->SetDelay(50);
				break;
			}

			Data->Seq = 0;
			Data->SetDelay(50);
			iSD = 0;
//			Data->Seq++;   // There is no Thermal Stream Zone
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			iSD = 0;
			// Thermal Stream 존 표기
			while( iSD < MAX_SDPOS )
			{
				sizex = s_StageNavi.SD_Pos[iSD].sizex;
				sizey = s_StageNavi.SD_Pos[iSD].sizey;

//				if( s_StageNavi.SD_Pos[iSD].Type == "BL" && s_StageNavi.SD_Pos[iSD].GlassShape == "RECT" )
//				{
//					if( sizex == 50000 )
//					{
//						sizex = 84000;
//					}
//					if( sizey == 100000 )
//					{
//						sizey == 118000;
//                    }
//				}

				rot(&nxs,&nys, s_StageNavi.SD_Pos[iSD].posx - sizex/2, s_StageNavi.SD_Pos[iSD].posy - sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);
				rot(&nxe,&nye, s_StageNavi.SD_Pos[iSD].posx + sizex/2, s_StageNavi.SD_Pos[iSD].posy + sizey/2,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);

				if( nxs > nxe ) swap(nxs, nxe);
				if( nys > nye ) swap(nys, nye);

				iHeadNum = 0;
				while( iHeadNum < MAX_HEAD )
				{
					if( s_StageNavi.SD_Pos[iSD].Type == "BL" )
					{
						if( s_StageNavi.SD_Pos[iSD].GlassShape == "RECT" )
						{

							if( s_StageNavi.Linear[iHeadNum].x > nxs && s_StageNavi.Linear[iHeadNum].x < nxe &&
								s_StageNavi.Linear[iHeadNum].y > nys && s_StageNavi.Linear[iHeadNum].y < nye )
							{
								s_StageNavi.BL_RGB[iSD].R_TS = 0.703922;
								s_StageNavi.BL_RGB[iSD].G_TS = 0.703922;
								s_StageNavi.BL_RGB[iSD].B_TS = 0.656863;
								break;
							}
							else
							{
								s_StageNavi.BL_RGB[iSD].R_TS = 0;
								s_StageNavi.BL_RGB[iSD].G_TS = 0;
								s_StageNavi.BL_RGB[iSD].B_TS = 0;
							}
						}
					}
					else
					{
						if( s_StageNavi.Linear[iHeadNum].x > nxs && s_StageNavi.Linear[iHeadNum].x < nxe &&
							s_StageNavi.Linear[iHeadNum].y > nys && s_StageNavi.Linear[iHeadNum].y < nye )
						{
							s_StageNavi.BL_RGB[iSD].R_TS = 0.603922;
							s_StageNavi.BL_RGB[iSD].G_TS = 0.603922;
							s_StageNavi.BL_RGB[iSD].B_TS = 0.556863;
							break;
						}
						else
						{
							s_StageNavi.BL_RGB[iSD].R_TS = 0;
							s_StageNavi.BL_RGB[iSD].G_TS = 0;
							s_StageNavi.BL_RGB[iSD].B_TS = 0;
						}
					}
					++iHeadNum;
				}
				++iSD;
			}
			Data->Seq = 0;
		break;
	}
}
//---------------------------------------------------------------------------

void _AutoLinear::FollowCheck()
{
	WideString tmp;

	TStringList* lst = new TStringList;

	WideString Result;

	// open loop error check
	tmp = "M168 M268 M368 M468 M568 M668 M768 M868";

	Result = HWEngine->Command(tmp);

	lst->Delimiter = '\n';
	lst->DelimitedText = Result;

	for(int i = 0; i < lst->Count; i++ )
	{
		LinFollow.Head[i] = StrToFloatDef(lst->Strings[i],0);
	}
	lst->Clear();
	delete lst;
}
//---------------------------------------------------------------------------
//Shinbh	20200819	:	Linear Speed Check
void _AutoLinear::SpeedCheck()
{
	WideString tmp;

	TStringList* lst = new TStringList;
	String LinSpd;

	WideString Result;

	// open loop error check
	tmp = "M166 M266 M366 M466 M566 M666 M766 M866";

	Result = HWEngine->Command(tmp);

	lst->Delimiter = '\n';
	lst->DelimitedText = Result;

	for(int i = 0; i < lst->Count; i++ )
	{
//		LinSpd = StrToFloatDef (lst->Strings[i],0);//(1/(StrToFloatDef(lst->Strings[i],0)*32))*10000;
//		LinSpd = (StrToFloatDef(lst->Strings[i],0)*0.001);
		LinSpd = FormatFloat("0",(StrToFloatDef(lst->Strings[i],0)*0.001));
//		LinSpd =  (1/(StrToFloatDef(lst->Strings[i],0)*32))*10000;
		LinSpeed.s_Head[i] = LinSpd;
	}
	lst->Clear();
	delete lst;
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckDoorOpen(String &Code)
{
	Code = "";

//	_IOOnOff ret1 = HWEngine->OnOff["FL_DOOR"];
	_IOOnOff ret2 = HWEngine->OnOff["FR_DOOR"];

//	if( ret1 == ioOn  )
//	{
//		Code = "2112";
//		return false;
//	}

	if( ret2 == ioOn )
	{
		Code = "2111";
		return false;
	}

	return true;
}
//---------------------------------------------------------------------------

bool _AutoLinear::IsMovingLinear()
{
	if (HWEngine->IsMoving["FRONT_LEFT_HEAD"	] == true) return true;
	if (HWEngine->IsMoving["FRONT_RIGHT_HEAD"	] == true) return true;
	if (HWEngine->IsMoving["FRONT_GANTRY"		] == true) return true;

	if (HWEngine->IsMoving["REAR_LEFT_HEAD"		] == true) return true;
	if (HWEngine->IsMoving["REAR_RIGHT_HEAD"	] == true) return true;
	if (HWEngine->IsMoving["REAR_GANTRY"		] == true) return true;

	return false;
}
//---------------------------------------------------------------------------
//Shinbh 20200819	:	Linear Position Check (FDC)
void _AutoLinear::CheckLinearPosition()
{
	FDC_DATA.LIN_FL_POS_X = FloatToStr(HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	FDC_DATA.LIN_FR_POS_X = FloatToStr(HWEngine->ReadLP["FRONT_RIGHT_HEAD"]);
	FDC_DATA.LIN_F_POS_Y = FloatToStr(HWEngine->ReadLP["FRONT_GANTRY"]);

	FDC_DATA.LIN_RL_POS_X = FloatToStr(HWEngine->ReadLP["REAR_LEFT_HEAD"]);
	FDC_DATA.LIN_RR_POS_X = FloatToStr(HWEngine->ReadLP["REAR_RIGHT_HEAD"]);
	FDC_DATA.LIN_R_POS_Y = FloatToStr(HWEngine->ReadLP["REAR_GANTRY"]);

}
//---------------------------------------------------------------------------

void __fastcall _AutoLinear::SetIO(String sIOName, int nSet)
{
	bool bSet = (nSet) ? true : false;
	if( true == HWEngine->IOExist[sIOName] )
	{
		HWEngine->OnOff[sIOName] = (_IOOnOff) bSet;
	}
}
//---------------------------------------------------------------------------
