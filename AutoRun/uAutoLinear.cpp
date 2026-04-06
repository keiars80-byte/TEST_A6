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
#include "uAutoVision.h"

#include "uXMLPosData.h"
#include "uXMLRunData.h"
#include "uXMLEtcData.h"
#include "uXMLSpeedData.h"
#include "uXMLAlignData.h"
#include "uXMLTipCleaning.h"
#include "uXMLPPID_4Head2.h"
#include "uXMLTimeData.h"
#include "uXMLGoldPlate.h"
//#include "uPinPressureComm.h"
//#include "ufrmPinPressure.h"
#include "clsPinBlobMng.h"

#include "uHCSeq.h"

#include "uCommGPIB.h"

#include "math.h"
#include "clsEMSInterlock.h"
#include "dm_FDC.h"
#include "dm_MCC.h"
#include "uFrmPosData.h"
#include <memory>

//---------------------------------------------------------------------------
#pragma package(smart_init)

_AutoLinear *AutoLinear;

_AutoLinear::_AutoLinear()
{
	JobDataList->Add("AllProbeCardUpSeparate"		, jbl10			, &AllProbeCardUpSeparate	);
	JobDataList->Add("AllProbeCardUpReady"			, jbl10			, &AllProbeCardUpReady		);

	JobDataList->Add("FLFocusReady"					, jbl10			, &FLFocusReady				);
	JobDataList->Add("FCFocusReady"					, jbl10			, &FCFocusReady				);
	JobDataList->Add("FRFocusReady"					, jbl10			, &FRFocusReady				);
	JobDataList->Add("RLFocusReady"					, jbl10			, &RLFocusReady				);
	JobDataList->Add("RCFocusReady"					, jbl10			, &RCFocusReady				);
	JobDataList->Add("RRFocusReady"					, jbl10			, &RRFocusReady				);

	JobDataList->Add("PowerOnInit"					, jbl1			, &PowerOnInit				);
	JobDataList->Add("PowerOffInit"					, jbl1			, &PowerOffInit				);
		
	JobDataList->Add("AmpCheck"						, jbl1			, &AmpCheck					);

	JobDataList->Add("FLTipMotorDefault"			, jbl10			, &FLTipMotorDefault		);
	JobDataList->Add("FCTipMotorDefault"			, jbl10			, &FCTipMotorDefault		);
	JobDataList->Add("FRTipMotorDefault"			, jbl10			, &FRTipMotorDefault		);
	JobDataList->Add("RLTipMotorDefault"			, jbl10			, &RLTipMotorDefault		);
	JobDataList->Add("RCTipMotorDefault"			, jbl10			, &RCTipMotorDefault		);
	JobDataList->Add("RRTipMotorDefault"			, jbl10			, &RRTipMotorDefault		);

	JobDataList->Add("FLTipMotorAvoid"			, jbl10			, &FLTipMotorAvoid		);
	JobDataList->Add("FRTipMotorAvoid"			, jbl10			, &FRTipMotorAvoid		);
	JobDataList->Add("RLTipMotorAvoid"			, jbl10			, &RLTipMotorAvoid		);
	JobDataList->Add("RRTipMotorAvoid"			, jbl10			, &RRTipMotorAvoid		);



	// JJangse 2018.10.17 : Pin Avoid For Search
	JobDataList->Add("FLTipMotorPosMove"			, jbl10			, &FLTipMotorPosMove		);
	JobDataList->Add("FCTipMotorPosMove"			, jbl10			, &FCTipMotorPosMove		);
	JobDataList->Add("FRTipMotorPosMove"			, jbl10			, &FRTipMotorPosMove		);
	JobDataList->Add("RLTipMotorPosMove"			, jbl10			, &RLTipMotorPosMove		);
	JobDataList->Add("RCTipMotorPosMove"			, jbl10			, &RCTipMotorPosMove		);
	JobDataList->Add("RRTipMotorPosMove"			, jbl10			, &RRTipMotorPosMove		);
	JobDataList->AddVariable("FLTipMotorPosMove"	, "POSX"		, 0							);
	JobDataList->AddVariable("FLTipMotorPosMove"	, "POSY"		, 0							);
	JobDataList->AddVariable("FCTipMotorPosMove"	, "POSX"		, 0							);
	JobDataList->AddVariable("FCTipMotorPosMove"	, "POSY"		, 0							);
	JobDataList->AddVariable("FRTipMotorPosMove"	, "POSX"		, 0							);
	JobDataList->AddVariable("FRTipMotorPosMove"	, "POSY"		, 0							);
	JobDataList->AddVariable("RLTipMotorPosMove"	, "POSX"		, 0							);
	JobDataList->AddVariable("RLTipMotorPosMove"	, "POSY"		, 0							);
	JobDataList->AddVariable("RCTipMotorPosMove"	, "POSX"		, 0							);
	JobDataList->AddVariable("RCTipMotorPosMove"	, "POSY"		, 0							);
	JobDataList->AddVariable("RRTipMotorPosMove"	, "POSX"		, 0							);
	JobDataList->AddVariable("RRTipMotorPosMove"	, "POSY"		, 0							);
	//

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
	// JJangse 2018.06.18 : PPID Repeat Current Count
	JobDataList->AddVariable("SemiAutoRun"			, "RepeatCurCnt", 0							);


	JobDataList->Add("MoveLinearAll"				, jbl10			, &MoveLinearAll			);
	JobDataList->AddVariable("MoveLinearAll"		, "FL"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "FC"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "FR"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "FG"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "RL"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "RC"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "RR"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAll"		, "RG"			, mvaNone					);
	
	JobDataList->Add("MoveLinearAllSubSite"			, jbl10			, &MoveLinearAllSubSite		);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "FL"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "FC"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "FR"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "FG"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "RL"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "RC"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "RR"			, mvaNone					);
	JobDataList->AddVariable("MoveLinearAllSubSite"	, "RG"			, mvaNone					);

	JobDataList->Add("FLContact"					, jbl10			, &FLContact				);
	JobDataList->Add("FCContact"					, jbl10			, &FCContact				);
	JobDataList->Add("FRContact"					, jbl10			, &FRContact				);
	JobDataList->Add("RLContact"					, jbl10			, &RLContact				);
	JobDataList->Add("RCContact"					, jbl10			, &RCContact				);
	JobDataList->Add("RRContact"					, jbl10			, &RRContact				);

//	JobDataList->Add("PINPRESSUREFLContact"      , jbl10      , &PINPRESSUREFLContact);
//	JobDataList->Add("PINPRESSUREFCContact"      , jbl10      , &PINPRESSUREFCContact);
//	JobDataList->Add("PINPRESSUREFRContact"      , jbl10      , &PINPRESSUREFRContact);
//	JobDataList->Add("PINPRESSURERLContact"      , jbl10      , &PINPRESSURERLContact);
//	JobDataList->Add("PINPRESSURERCContact"      , jbl10      , &PINPRESSURERCContact);
//	JobDataList->Add("PINPRESSURERRContact"      , jbl10      , &PINPRESSURERRContact);

	JobDataList->Add("FLContactReady"				, jbl10			, &FLContactReady     		);
	JobDataList->Add("FCContactReady"				, jbl10			, &FCContactReady     		);
	JobDataList->Add("FRContactReady"				, jbl10			, &FRContactReady     		);
	JobDataList->Add("RLContactReady"				, jbl10			, &RLContactReady     		);
	JobDataList->Add("RCContactReady"				, jbl10			, &RCContactReady     		);
	JobDataList->Add("RRContactReady"				, jbl10			, &RRContactReady     		);
	
	JobDataList->Add("FLSeparate"					, jbl10			, &FLSeparate				);
	JobDataList->Add("FCSeparate"					, jbl10			, &FCSeparate				);
	JobDataList->Add("FRSeparate"					, jbl10			, &FRSeparate				);
	JobDataList->Add("RLSeparate"					, jbl10			, &RLSeparate				);
	JobDataList->Add("RCSeparate"					, jbl10			, &RCSeparate				);
	JobDataList->Add("RRSeparate"					, jbl10			, &RRSeparate				);
	
	JobDataList->Add("FLReady"						, jbl10			, &FLReady					);
	JobDataList->Add("FCReady"						, jbl10			, &FCReady					);
	JobDataList->Add("FRReady"						, jbl10			, &FRReady					);
	JobDataList->Add("RLReady"						, jbl10			, &RLReady					);
	JobDataList->Add("RCReady"						, jbl10			, &RCReady					);
	JobDataList->Add("RRReady"						, jbl10			, &RRReady					);


	JobDataList->Add("BuzzerTowerAlarm"				, jbl4			, &BuzzerTowerAlarm 		);
	JobDataList->Add("BuzzerTowerIdle"				, jbl4			, &BuzzerTowerIdle  		);
	JobDataList->Add("BuzzerTowerRun"				, jbl4			, &BuzzerTowerRun   		);
	JobDataList->Add("BuzzerTowerMaint"				, jbl4			, &BuzzerTowerMaint 		);
	JobDataList->Add("BuzzerTowerPause"				, jbl4			, &BuzzerTowerPause 		);

	// JJangse 2019.05.23 : Warning Buzzer Modify
	JobDataList->Add("BuzzerTowerWarning"			, jbl4			, &BuzzerTowerWarning 		);

	// 180506 fixed by JJangse
	JobDataList->Add("BuzzerTowerOnline"     		, jbl4      	, &BuzzerTowerOnline 		);
	JobDataList->Add("BuzzerTowerOffline"    		, jbl4      	, &BuzzerTowerOffline 		);

	
	JobDataList->Add("BuzzerTowerCIMMessage" 		, jbl4			, &BuzzerTowerCIMMessage 	);
	JobDataList->Add("EMGCheck"              		, jbl1			, &EMGCheck					);

	// Kevin Add : Linear Distance
	JobDataList->Add("LinearDistanceCalculation"	, jbl4			, &LinearDistanceCalculation);

	//jeonjaehoon 20171115 : Linear amp Reset
	JobDataList->Add("LinearReset"					, jbl1			, &LinearReset				);

	JobDataList->Add("FLHeadAngleChange"			, jbl10			, &FLHeadAngleChange		);
	JobDataList->Add("FCHeadAngleChange"			, jbl10			, &FCHeadAngleChange		);
	JobDataList->Add("FRHeadAngleChange"			, jbl10			, &FRHeadAngleChange		);
	JobDataList->Add("RLHeadAngleChange"			, jbl10			, &RLHeadAngleChange		);
	JobDataList->Add("RCHeadAngleChange"			, jbl10			, &RCHeadAngleChange		);
	JobDataList->Add("RRHeadAngleChange"			, jbl10			, &RRHeadAngleChange		);
	JobDataList->Add("ALLHeadAngleChange"			, jbl10			, &ALLHeadAngleChange		);
	JobDataList->AddVariable("FLHeadAngleChange"	, "ANGLE"		, 0							);
	JobDataList->AddVariable("FCHeadAngleChange"	, "ANGLE"		, 0							);
	JobDataList->AddVariable("FRHeadAngleChange"	, "ANGLE"		, 0							);
	JobDataList->AddVariable("RLHeadAngleChange"	, "ANGLE"		, 0							);
	JobDataList->AddVariable("RCHeadAngleChange"	, "ANGLE"		, 0							);
	JobDataList->AddVariable("RRHeadAngleChange"	, "ANGLE"		, 0							);
	JobDataList->AddVariable("ALLHeadAngleChange"	, "ANGLE"		, 0							);


	JobDataList->Add("FLHeadAngleInit"			, jbl10			, &FLHeadAngleInit		);
	JobDataList->Add("FCHeadAngleInit"			, jbl10			, &FCHeadAngleInit		);
	JobDataList->Add("FRHeadAngleInit"			, jbl10			, &FRHeadAngleInit		);
	JobDataList->Add("RLHeadAngleInit"			, jbl10			, &RLHeadAngleInit		);
	JobDataList->Add("RCHeadAngleInit"			, jbl10			, &RCHeadAngleInit		);
	JobDataList->Add("RRHeadAngleInit"			, jbl10			, &RRHeadAngleInit		);

	JobDataList->Add("HeadAngleChangeAllTest"			, jbl10			, &HeadAngleChangeAllTest		);
	JobDataList->AddVariable("HeadAngleChangeAllTest"	, "COUNT"			, 0							);

	// JJangse 2018.07.11 : Auto Positive Limit Setting (Camera,Porbe,Card_XY,Theta)
	JobDataList->Add("AutoPLimitSetting"			, jbl10			, &AutoPLimitSetting		);
	JobDataList->Add("SteppingMotorStepOut"			, jbl10			, &SteppingMotorStepOut		);
	//

//	JobDataList->Add("AutoScalePositionMove"			, jbl10			, &AutoScalePositionMove	);
//	JobDataList->AddVariable("AutoScalePositionMove"	, "HEADTYPE"		, 0						);
//	JobDataList->AddVariable("AutoScalePositionMove"	, "HEADANGLE"		, 0						);
//	JobDataList->AddVariable("AutoScalePositionMove"	, "POSITION"		, 0						);

	m_OpenloopReCount	=	0;
	m_followingReCount	=	0;
	m_AmpfaultReCount	=	0;
	EqpType = Mode_4Head;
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

bool _AutoLinear::CheckFCContact()
{
	if (HWEngine->EdgeGet("FRONT_CENTER_PROBER", 3) == false ) 	return false;
	else                                                     	return true;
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

bool _AutoLinear::CheckRCContact()
{
	if (HWEngine->EdgeGet("REAR_CENTER_PROBER", 3) == false )  	return false;
	else                                                     	return true;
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

bool _AutoLinear::CheckFCHeadSafty()
{
	return HWEngine->OnOff["FC_HEAD_SAFETY_POS"];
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

bool _AutoLinear::CheckRCHeadSafty()
{
	return HWEngine->OnOff["RC_HEAD_SAFETY_POS"];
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

	bool ret3, ret4;

	if( fgpos > fgAvoidPos - 100 && fgpos < fgAvoidPos + 100 )
	{
		ret3 = true;
	}
	else
	{
		ret3 = false;
	}

	if( rgpos > rgAvoidPos - 100 && rgpos < rgAvoidPos + 100 )
	{
		ret4 = true;
	}
	else
	{
		ret4 = false;
	}

	_IOOnOff ret1 = HWEngine->OnOff["LEFT_GANTRY_CHECK"];
	_IOOnOff ret2 = HWEngine->OnOff["RIGHT_GANTRY_CHECK"];

	if( ret1 == ioOn && ret2 == ioOn && ret3 == true && ret4 == true )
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
	if( AutoLinear->CheckFLContact() == true ) Code = "2060";
	if( AutoLinear->CheckFRContact() == true ) Code = "2062";

	if( EqpType == Mode_4Head )
	{
		if( AutoLinear->CheckRLContact() == true ) Code = "2063";
		if( AutoLinear->CheckRRContact() == true ) Code = "2065";
	}
	else if( EqpType == Mode_6Head )
	{
		if( AutoLinear->CheckRLContact() == true ) Code = "2063";
		if( AutoLinear->CheckRRContact() == true ) Code = "2065";
		if( AutoLinear->CheckFCContact() == true ) Code = "2061";
		if( AutoLinear->CheckRCContact() == true ) Code = "2064";
	}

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

	if( EqpType == Mode_4Head )
	{
		if (HWEngine->LimitOnPositive["REAR_LEFT_PROBER"   ] == true) Code = "2063";
		if (HWEngine->LimitOnPositive["REAR_RIGHT_PROBER"  ] == true) Code = "2065";
	}
	else if( EqpType == Mode_6Head )
	{
		if (HWEngine->LimitOnPositive["REAR_LEFT_PROBER"   ] == true) Code = "2063";
		if (HWEngine->LimitOnPositive["REAR_RIGHT_PROBER"  ] == true) Code = "2065";
		if (HWEngine->LimitOnPositive["FRONT_CENTER_PROBER"] == true) Code = "2061";
		if (HWEngine->LimitOnPositive["REAR_CENTER_PROBER" ] == true) Code = "2064";
	}

	if (Code != "")
	{
		return true;
	}
	return false;
}
//---------------------------------------------------------------------------
// JJangse 2018.08.13 : APC Data Report
String _AutoLinear::CheckPrbNLimit(String CheckItem)
{
	String Code = "";

	if( HWEngine->LimitOnNegative[CheckItem] == true )
	{
		if( CheckItem == "FRONT_LEFT_PROBER" )			{	Code = "2084";	}
		else  if( CheckItem == "FRONT_CENTER_PROBER" )	{	Code = "2085";	}
		else  if( CheckItem == "FRONT_RIGHT_PROBER" )	{	Code = "2086";	}
		else  if( CheckItem == "REAR_LEFT_PROBER" )		{	Code = "2087";	}
		else  if( CheckItem == "REAR_CENTER_PROBER" )	{	Code = "2088";	}
		else  if( CheckItem == "REAR_RIGHT_PROBER" )	{	Code = "2089";	}
	}

	return Code;
}
//---------------------------------------------------------------------------
// JJangse 2018.08.13 : APC Data Report
String _AutoLinear::CheckPrbPLimit(String CheckItem)
{
	String Code = "";

	if( HWEngine->LimitOnPositive[CheckItem] == true )
	{
		if( CheckItem == "FRONT_LEFT_PROBER" )			{	Code = "2094";	}
		else  if( CheckItem == "FRONT_CENTER_PROBER" )	{	Code = "2095";	}
		else  if( CheckItem == "FRONT_RIGHT_PROBER" )	{	Code = "2096";	}
		else  if( CheckItem == "REAR_LEFT_PROBER" )		{	Code = "2097";	}
		else  if( CheckItem == "REAR_CENTER_PROBER" )	{	Code = "2098";	}
		else  if( CheckItem == "REAR_RIGHT_PROBER" )	{	Code = "2099";	}
	}

	return Code;
}
//---------------------------------------------------------------------------
// JJangse 2018.08.13 : APC Data Report
String _AutoLinear::CheckHeadTurn(String CheckItem)
{
	String Code = "";

	if( HWEngine->OnOff[CheckItem] == ioOn ) {	Code = "ON";	}

	return Code;
}
//---------------------------------------------------------------------------
// JJangse 2018.08.13 : APC Data Report
bool _AutoLinear::CheckEMO(String &Code)
{
	Code = "";
	if( HWEngine->OnOff["EMO_FRONT_LEFT"] == ioOn 		) Code = "2103";
	if( HWEngine->OnOff["EMO_FRONT_RIGHT"] == ioOn 		) Code = "2104";
	if( HWEngine->OnOff["EMO_LEFT_LEFT"] == ioOn 		) Code = "2101";
	if( HWEngine->OnOff["EMO_LEFT_RIGHT"] == ioOn 		) Code = "2102";
	if( HWEngine->OnOff["EMO_RIGHT_LEFT"] == ioOn 		) Code = "2105";
	if( HWEngine->OnOff["EMO_RIGHT_RIGHT"] == ioOn 		) Code = "2106";
	if( HWEngine->OnOff["EMO_OP_TABLE"] == ioOn 	) Code = "2107";
	if( HWEngine->OnOff["EMO_INSIDE_FRONT"] == ioOn ) Code = "2232";
	if( HWEngine->OnOff["EMO_INSIDE_LEFT"] == ioOn 	) Code = "2233";
	if( HWEngine->OnOff["EMO_INSIDE_RIGHT"] == ioOn ) Code = "2234";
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
    if( EqpType == Mode_4Head )
	{
		s_LinDistance.FL = StrToFloat(EtcData->Value["Front left"  ]["Value"]);
		s_LinDistance.FR = StrToFloat(EtcData->Value["Front right" ]["Value"]);
		s_LinDistance.FG = StrToFloat(EtcData->Value["Front gantry"]["Value"]);
		s_LinDistance.RL = StrToFloat(EtcData->Value["Rear left"   ]["Value"]);
		s_LinDistance.RR = StrToFloat(EtcData->Value["Rear right"  ]["Value"]);
		s_LinDistance.RG = StrToFloat(EtcData->Value["Rear gantry" ]["Value"]);
	}
	else if ( EqpType == Mode_6Head)
	{
		s_LinDistance.FL = StrToFloat(EtcData->Value["Front left"  ]["Value"]);
		s_LinDistance.FC = StrToFloat(EtcData->Value["Front center"]["Value"]);
		s_LinDistance.FR = StrToFloat(EtcData->Value["Front right" ]["Value"]);
		s_LinDistance.FG = StrToFloat(EtcData->Value["Front gantry"]["Value"]);
		s_LinDistance.RL = StrToFloat(EtcData->Value["Rear left"   ]["Value"]);
		s_LinDistance.RC = StrToFloat(EtcData->Value["Rear center" ]["Value"]);
		s_LinDistance.RR = StrToFloat(EtcData->Value["Rear right"  ]["Value"]);
		s_LinDistance.RG = StrToFloat(EtcData->Value["Rear gantry" ]["Value"]);
	}
}
//---------------------------------------------------------------------------

// Kevin Add : Linear Distance
void __fastcall _AutoLinear::LinearDistanceCalculation(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			if( EqpType == Mode_4Head )
			{
				s_LinDistance_Old.FL = HWEngine->ReadLP["FRONT_LEFT_HEAD"	];
				s_LinDistance_Old.FR = HWEngine->ReadLP["FRONT_RIGHT_HEAD"	];
				s_LinDistance_Old.FG = HWEngine->ReadLP["FRONT_GANTRY"		];
				s_LinDistance_Old.RL = HWEngine->ReadLP["REAR_LEFT_HEAD"	];
				s_LinDistance_Old.RR = HWEngine->ReadLP["REAR_RIGHT_HEAD"	];
				s_LinDistance_Old.RG = HWEngine->ReadLP["REAR_GANTRY"		];
			}
			else if( EqpType == Mode_6Head )
			{
				s_LinDistance_Old.FL = HWEngine->ReadLP["FRONT_LEFT_HEAD"	];
				s_LinDistance_Old.FR = HWEngine->ReadLP["FRONT_RIGHT_HEAD"	];
				s_LinDistance_Old.FG = HWEngine->ReadLP["FRONT_GANTRY"		];
				s_LinDistance_Old.RL = HWEngine->ReadLP["REAR_LEFT_HEAD"	];
				s_LinDistance_Old.RR = HWEngine->ReadLP["REAR_RIGHT_HEAD"	];
				s_LinDistance_Old.RG = HWEngine->ReadLP["REAR_GANTRY"		];
				s_LinDistance_Old.FC = HWEngine->ReadLP["FRONT_CENTER_HEAD"	];
				s_LinDistance_Old.RC = HWEngine->ReadLP["REAR_CENTER_HEAD"	];
			}
			else
			{
             	s_LinDistance_Old.FL = HWEngine->ReadLP["FRONT_LEFT_HEAD"	];
				s_LinDistance_Old.FR = HWEngine->ReadLP["FRONT_RIGHT_HEAD"	];
				s_LinDistance_Old.FG = HWEngine->ReadLP["FRONT_GANTRY"		];
            }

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

	if( EqpType == Mode_4Head )
	{
		SUM = fabs(s_LinDistance_Old.RL - HWEngine->ReadLP["REAR_LEFT_HEAD"]);
		SUM = MicroMToKM(SUM);;
		s_LinDistance.RL = s_LinDistance.RL + SUM;

		SUM = fabs(s_LinDistance_Old.RR - HWEngine->ReadLP["REAR_RIGHT_HEAD"]);
		SUM = MicroMToKM(SUM);;
		s_LinDistance.RR = s_LinDistance.RR + SUM;

		SUM = fabs(s_LinDistance_Old.RG - HWEngine->ReadLP["REAR_GANTRY"]);
		SUM = MicroMToKM(SUM);;
		s_LinDistance.RG = s_LinDistance.RG + SUM;
	}
	else if( EqpType == Mode_6Head )
	{
		SUM = fabs(s_LinDistance_Old.RL - HWEngine->ReadLP["REAR_LEFT_HEAD"]);
		SUM = MicroMToKM(SUM);;
		s_LinDistance.RL = s_LinDistance.RL + SUM;

		SUM = fabs(s_LinDistance_Old.RR - HWEngine->ReadLP["REAR_RIGHT_HEAD"]);
		SUM = MicroMToKM(SUM);;
		s_LinDistance.RR = s_LinDistance.RR + SUM;

		SUM = fabs(s_LinDistance_Old.RG - HWEngine->ReadLP["REAR_GANTRY"]);
		SUM = MicroMToKM(SUM);;
		s_LinDistance.RG = s_LinDistance.RG + SUM;

		SUM = fabs(s_LinDistance_Old.FC - HWEngine->ReadLP["FRONT_CENTER_HEAD"]);
		SUM = MicroMToKM(SUM);
		s_LinDistance.FC = s_LinDistance.FC + SUM;

		SUM = fabs(s_LinDistance_Old.RC - HWEngine->ReadLP["REAR_CENTER_HEAD"]);
		SUM = MicroMToKM(SUM);
		s_LinDistance.RC = s_LinDistance.RC + SUM;
	}


	s_LinDistance_Old.FL = HWEngine->ReadLP["FRONT_LEFT_HEAD"	];
	s_LinDistance_Old.FR = HWEngine->ReadLP["FRONT_RIGHT_HEAD"	];
	s_LinDistance_Old.FG = HWEngine->ReadLP["FRONT_GANTRY"		];

	if( EqpType == Mode_4Head )
	{
		s_LinDistance_Old.RL = HWEngine->ReadLP["REAR_LEFT_HEAD"	];
		s_LinDistance_Old.RR = HWEngine->ReadLP["REAR_RIGHT_HEAD"	];
		s_LinDistance_Old.RG = HWEngine->ReadLP["REAR_GANTRY"		];
	}
	else if( EqpType == Mode_6Head )
	{
		s_LinDistance_Old.RL = HWEngine->ReadLP["REAR_LEFT_HEAD"	];
		s_LinDistance_Old.RR = HWEngine->ReadLP["REAR_RIGHT_HEAD"	];
		s_LinDistance_Old.RG = HWEngine->ReadLP["REAR_GANTRY"		];
		s_LinDistance_Old.FC = HWEngine->ReadLP["FRONT_CENTER_HEAD"	];
		s_LinDistance_Old.RC = HWEngine->ReadLP["REAR_CENTER_HEAD"	];
	}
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

			if( EqpType == Mode_4Head )
			{
				JobDataList->Start("RLSeparate");
				JobDataList->Start("RRSeparate");
			}
			else if( EqpType == Mode_6Head )
			{
				JobDataList->Start("RLSeparate");
				JobDataList->Start("RRSeparate");
				JobDataList->Start("FCSeparate");
				JobDataList->Start("RCSeparate");
			}

			Data->Seq = 10;
		break;

		case 10 :
			if( JobDataList->GetState("FLSeparate") != jbsNone ) break;
			if( JobDataList->GetState("FCSeparate") != jbsNone ) break;
			if( JobDataList->GetState("FRSeparate") != jbsNone ) break;
			if( JobDataList->GetState("RLSeparate") != jbsNone ) break;
			if( JobDataList->GetState("RCSeparate") != jbsNone ) break;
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

			if( EqpType == Mode_4Head )
			{
				JobDataList->Start("RLReady");
				JobDataList->Start("RRReady");
			}
			else if( EqpType == Mode_6Head )
			{
				JobDataList->Start("RLReady");
				JobDataList->Start("RRReady");
			}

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

void _fastcall _AutoLinear::FCFocusReady(_JobData *Data)
{
	float Speed = 0;
	float newPos = 0;

	switch( Data->Seq )
	{
		case 0 :
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed["FRONT_CENTER_CAMERA"] = Speed;
			LogEqp->AddLog("[START] FC focus ready ");
    		Data->Seq = 10;
		break;

		case 10 :
			if (HWEngine->IsMoving["FRONT_CENTER_CAMERA"] == true) break;

			newPos = PosData->GetPosData("FRONT_CENTER_POS", "Camera focus ready" , "Value");
			HWEngine->Move["FRONT_CENTER_CAMERA"] = newPos;
			LogEqp->AddLog("[CMD] FC camera move : " + FormatFloat("0.0", newPos));
			Data->Seq++;
		break;

		case 11 :
			if (HWEngine->IsMoving["FRONT_CENTER_CAMERA"] == true) break;
			LogEqp->AddLog("[END] FC focus ready");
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

void _fastcall _AutoLinear::RCFocusReady(_JobData *Data)
{
	float Speed = 0;
	float newPos = 0;

	switch( Data->Seq )
	{
		case 0 :
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed["REAR_CENTER_CAMERA"] = Speed;
			LogEqp->AddLog("[START] RC focus ready ");
    		Data->Seq = 10;
		break;

		case 10 :
			if (HWEngine->IsMoving["REAR_CENTER_CAMERA"] == true) break;

			newPos = PosData->GetPosData("REAR_CENTER_POS", "Camera focus ready" , "Value");
			HWEngine->Move["REAR_CENTER_CAMERA"] = newPos;
			LogEqp->AddLog("[CMD] RC camera move : " + FormatFloat("0.0", newPos));
			Data->Seq++;
		break;

		case 11 :
			if (HWEngine->IsMoving["REAR_CENTER_CAMERA"] == true) break;
			LogEqp->AddLog("[END] RC focus ready");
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

//String _AutoLinear::AmpAlarm()
//{
//	WideString tmp;
//
//	WideString Result;
//	String AlarmCode = "";
//	// open loop error check
//
//	if( EqpType == Mode_4Head )
//	{
//		tmp = "M138 M238 M338 M438 M538 M638 M738 M838";
//	}
//	else if( EqpType == Mode_6Head )
//	{
//		tmp = "M138 M238 M338 M438 M538 M638 M738 M838 M938 M1038";
//	}
//	else
//	{
//     	tmp = "M138 M238 M338 M438";
//    }
//
//	Result = HWEngine->Command(tmp);
//	if (Result.Pos("1") > 0 )
//	{
//		if( EqpType == Mode_4Head )
//		{
//			if (HWEngine->Command("M138") == "1")	{	AlarmCode = "2204";	LogEqp->AddLog("[AmpAlarm][open loop] M138 Error");	}
//			if (HWEngine->Command("M238") == "1")	{	AlarmCode = "2205";	LogEqp->AddLog("[AmpAlarm][open loop] M238 Error");	}
//			if (HWEngine->Command("M338") == "1")	{	AlarmCode = "2200";	LogEqp->AddLog("[AmpAlarm][open loop] M338 Error");	}
//			if (HWEngine->Command("M438") == "1")	{	AlarmCode = "2201";	LogEqp->AddLog("[AmpAlarm][open loop] M438 Error");	}
//			if (HWEngine->Command("M538") == "1")	{	AlarmCode = "2206";	LogEqp->AddLog("[AmpAlarm][open loop] M538 Error");	}
//			if (HWEngine->Command("M638") == "1")	{	AlarmCode = "2207";	LogEqp->AddLog("[AmpAlarm][open loop] M638 Error");	}
//			if (HWEngine->Command("M738") == "1")	{	AlarmCode = "2202";	LogEqp->AddLog("[AmpAlarm][open loop] M738 Error");	}
//			if (HWEngine->Command("M838") == "1")	{	AlarmCode = "2203";	LogEqp->AddLog("[AmpAlarm][open loop] M838 Error");	}
//		}
//		else if( EqpType == Mode_6Head )
//		{
//			if (HWEngine->Command("M138") == "1")	{	AlarmCode = "2204";	LogEqp->AddLog("[AmpAlarm][open loop] M138 Error");	}
//			if (HWEngine->Command("M238") == "1")	{	AlarmCode = "2205";	LogEqp->AddLog("[AmpAlarm][open loop] M238 Error");	}
//			if (HWEngine->Command("M338") == "1")	{	AlarmCode = "2200";	LogEqp->AddLog("[AmpAlarm][open loop] M338 Error");	}
//			if (HWEngine->Command("M438") == "1")	{	AlarmCode = "2208";	LogEqp->AddLog("[AmpAlarm][open loop] M438 Error");	}
//			if (HWEngine->Command("M538") == "1")	{	AlarmCode = "2201";	LogEqp->AddLog("[AmpAlarm][open loop] M538 Error");	}
//			if (HWEngine->Command("M638") == "1")	{	AlarmCode = "2206";	LogEqp->AddLog("[AmpAlarm][open loop] M638 Error");	}
//			if (HWEngine->Command("M738") == "1")	{	AlarmCode = "2207";	LogEqp->AddLog("[AmpAlarm][open loop] M738 Error");	}
//			if (HWEngine->Command("M838") == "1")	{	AlarmCode = "2202";	LogEqp->AddLog("[AmpAlarm][open loop] M838 Error");	}
//			if (HWEngine->Command("M938") == "1")	{	AlarmCode = "2209";	LogEqp->AddLog("[AmpAlarm][open loop] M938 Error");	}
//			if (HWEngine->Command("M1038") == "1")	{	AlarmCode = "2203";	LogEqp->AddLog("[AmpAlarm][open loop] M1038 Error");	}
//		}
//		else
//		{
//			if (HWEngine->Command("M138") == "1")	{	AlarmCode = "2204";	LogEqp->AddLog("[AmpAlarm][open loop] M138 Error");	}
//			if (HWEngine->Command("M238") == "1")	{	AlarmCode = "2205";	LogEqp->AddLog("[AmpAlarm][open loop] M238 Error");	}
//			if (HWEngine->Command("M338") == "1")	{	AlarmCode = "2200";	LogEqp->AddLog("[AmpAlarm][open loop] M338 Error");	}
//			if (HWEngine->Command("M438") == "1")	{	AlarmCode = "2201";	LogEqp->AddLog("[AmpAlarm][open loop] M438 Error");	}
//        }
//	}
//
//	// following error check
//	if( EqpType == Mode_4Head )
//	{
//		tmp = "M142 M242 M342 M442 M542 M642 M742 M842";
//	}
//	else if( EqpType == Mode_6Head )
//	{
//		tmp = "M142 M242 M342 M442 M542 M642 M742 M842 M942 M1042";
//	}
//	else
//	{
//		tmp = "M142 M242 M342 M442";
//    }
//
//	Result = HWEngine->Command(tmp);
//	if (Result.Pos("1") > 0 )
//	{
//		if( EqpType == Mode_4Head )
//		{
//			if (HWEngine->Command("M142") == "1")	{	AlarmCode = "2214";	LogEqp->AddLog("[AmpAlarm][following] M142 Error");	}
//			if (HWEngine->Command("M242") == "1")	{	AlarmCode = "2215";	LogEqp->AddLog("[AmpAlarm][following] M242 Error");	}
//			if (HWEngine->Command("M342") == "1")	{	AlarmCode = "2210";	LogEqp->AddLog("[AmpAlarm][following] M342 Error");	}
//			if (HWEngine->Command("M442") == "1")	{	AlarmCode = "2211";	LogEqp->AddLog("[AmpAlarm][following] M442 Error");	}
//			if (HWEngine->Command("M542") == "1")	{	AlarmCode = "2216";	LogEqp->AddLog("[AmpAlarm][following] M542 Error");	}
//			if (HWEngine->Command("M642") == "1")	{	AlarmCode = "2217";	LogEqp->AddLog("[AmpAlarm][following] M642 Error");	}
//			if (HWEngine->Command("M742") == "1")	{	AlarmCode = "2212";	LogEqp->AddLog("[AmpAlarm][following] M742 Error");	}
//			if (HWEngine->Command("M842") == "1")	{	AlarmCode = "2213";	LogEqp->AddLog("[AmpAlarm][following] M842 Error");	}
//		}
//		else if( EqpType == Mode_6Head )
//		{
//			if (HWEngine->Command("M142") == "1")	{	AlarmCode = "2214";	LogEqp->AddLog("[AmpAlarm][following] M142 Error");	}
//			if (HWEngine->Command("M242") == "1")	{	AlarmCode = "2215";	LogEqp->AddLog("[AmpAlarm][following] M242 Error");	}
//			if (HWEngine->Command("M342") == "1")	{	AlarmCode = "2210";	LogEqp->AddLog("[AmpAlarm][following] M342 Error");	}
//			if (HWEngine->Command("M442") == "1")	{	AlarmCode = "2218";	LogEqp->AddLog("[AmpAlarm][following] M442 Error");	}
//			if (HWEngine->Command("M542") == "1")	{	AlarmCode = "2211";	LogEqp->AddLog("[AmpAlarm][following] M542 Error");	}
//			if (HWEngine->Command("M642") == "1")	{	AlarmCode = "2216";	LogEqp->AddLog("[AmpAlarm][following] M642 Error");	}
//			if (HWEngine->Command("M742") == "1")	{	AlarmCode = "2217";	LogEqp->AddLog("[AmpAlarm][following] M742 Error");	}
//			if (HWEngine->Command("M842") == "1")	{	AlarmCode = "2212";	LogEqp->AddLog("[AmpAlarm][following] M842 Error");	}
//			if (HWEngine->Command("M942") == "1")	{	AlarmCode = "2219";	LogEqp->AddLog("[AmpAlarm][following] M942 Error");	}
//			if (HWEngine->Command("M1042") == "1")	{	AlarmCode = "2213";	LogEqp->AddLog("[AmpAlarm][following] M1042 Error");	}
//		}
//		else
//		{
//			if (HWEngine->Command("M142") == "1")	{	AlarmCode = "2214";	LogEqp->AddLog("[AmpAlarm][following] M142 Error");	}
//			if (HWEngine->Command("M242") == "1")	{	AlarmCode = "2215";	LogEqp->AddLog("[AmpAlarm][following] M242 Error");	}
//			if (HWEngine->Command("M342") == "1")	{	AlarmCode = "2210";	LogEqp->AddLog("[AmpAlarm][following] M342 Error");	}
//			if (HWEngine->Command("M442") == "1")	{	AlarmCode = "2211";	LogEqp->AddLog("[AmpAlarm][following] M442 Error");	}
//		}
//	}
//
//	// amp fault check
//	if( EqpType == Mode_4Head )
//	{
//		tmp = "M143 M243 M343 M443 M543 M643 M743 M843";
//	}
//	else if( EqpType == Mode_6Head )
//	{
//		tmp = "M143 M243 M343 M443 M543 M643 M743 M843 M943 M1043";
//	}
//	else
//	{
//    	tmp = "M143 M243 M343 M443";
//    }
//
//	Result = HWEngine->Command(tmp);
//	if (Result.Pos("1") > 0 )
//	{
//		if( EqpType == Mode_4Head )
//		{
//			if (HWEngine->Command("M143") == "1")	{	AlarmCode = "2224";	LogEqp->AddLog("[AmpAlarm][amp fault] M143 Error");	}
//			if (HWEngine->Command("M243") == "1")	{	AlarmCode = "2225";	LogEqp->AddLog("[AmpAlarm][amp fault] M243 Error");	}
//			if (HWEngine->Command("M343") == "1")	{	AlarmCode = "2220";	LogEqp->AddLog("[AmpAlarm][amp fault] M343 Error");	}
//			if (HWEngine->Command("M443") == "1")	{	AlarmCode = "2221";	LogEqp->AddLog("[AmpAlarm][amp fault] M443 Error");	}
//			if (HWEngine->Command("M543") == "1")	{	AlarmCode = "2226";	LogEqp->AddLog("[AmpAlarm][amp fault] M543 Error");	}
//			if (HWEngine->Command("M643") == "1")	{	AlarmCode = "2227";	LogEqp->AddLog("[AmpAlarm][amp fault] M643 Error");	}
//			if (HWEngine->Command("M743") == "1")	{	AlarmCode = "2222";	LogEqp->AddLog("[AmpAlarm][amp fault] M743 Error");	}
//			if (HWEngine->Command("M843") == "1")	{	AlarmCode = "2223";	LogEqp->AddLog("[AmpAlarm][amp fault] M843 Error");	}
//		}
//		else if( EqpType == Mode_6Head )
//		{
//			if (HWEngine->Command("M143") == "1")	{	AlarmCode = "2224";	LogEqp->AddLog("[AmpAlarm][amp fault] M143 Error");	}
//			if (HWEngine->Command("M243") == "1")	{	AlarmCode = "2225";	LogEqp->AddLog("[AmpAlarm][amp fault] M243 Error");	}
//			if (HWEngine->Command("M343") == "1")	{	AlarmCode = "2220";	LogEqp->AddLog("[AmpAlarm][amp fault] M343 Error");	}
//			if (HWEngine->Command("M443") == "1")	{	AlarmCode = "2228";	LogEqp->AddLog("[AmpAlarm][amp fault] M443 Error");	}
//			if (HWEngine->Command("M543") == "1")	{	AlarmCode = "2221";	LogEqp->AddLog("[AmpAlarm][amp fault] M543 Error");	}
//			if (HWEngine->Command("M643") == "1")	{	AlarmCode = "2226";	LogEqp->AddLog("[AmpAlarm][amp fault] M643 Error");	}
//			if (HWEngine->Command("M743") == "1")	{	AlarmCode = "2227";	LogEqp->AddLog("[AmpAlarm][amp fault] M743 Error");	}
//			if (HWEngine->Command("M843") == "1")	{	AlarmCode = "2222";	LogEqp->AddLog("[AmpAlarm][amp fault] M843 Error");	}
//			if (HWEngine->Command("M943") == "1")	{	AlarmCode = "2229";	LogEqp->AddLog("[AmpAlarm][amp fault] M943 Error");	}
//			if (HWEngine->Command("M1043") == "1")	{	AlarmCode = "2223";	LogEqp->AddLog("[AmpAlarm][amp fault] M1043 Error");	}
//		}
//		else
//		{
//			if (HWEngine->Command("M143") == "1")	{	AlarmCode = "2224";	LogEqp->AddLog("[AmpAlarm][amp fault] M143 Error");	}
//			if (HWEngine->Command("M243") == "1")	{	AlarmCode = "2225";	LogEqp->AddLog("[AmpAlarm][amp fault] M243 Error");	}
//			if (HWEngine->Command("M343") == "1")	{	AlarmCode = "2220";	LogEqp->AddLog("[AmpAlarm][amp fault] M343 Error");	}
//			if (HWEngine->Command("M443") == "1")	{	AlarmCode = "2221";	LogEqp->AddLog("[AmpAlarm][amp fault] M443 Error");	}
//		}
//	}
//
//	// I2T Pewin32Pro errorcheck
//	if( EqpType == Mode_4Head )
//	{
//		tmp = "M147 M247 M347 M447 M547 M647 M747 M847";
//	}
//	else if( EqpType == Mode_6Head )
//	{
//		tmp = "M147 M247 M347 M447 M547 M647 M747 M847 M947 M1047";
//	}
//	else
//	{
//		tmp = "M147 M247 M347 M447";
//    }
//
//	Result = HWEngine->Command(tmp);
//	if (Result.Pos("1") > 0 )
//	{
//		if( EqpType == Mode_4Head )
//		{
//			if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2196";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M147 Error");	}
//			if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2197";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M247 Error");	}
//			if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2190";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M347 Error");	}
//			if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2191";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M447 Error");	}
//			if (HWEngine->Command("M547") == "1")	{	AlarmCode = "2198";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M547 Error");	}
//			if (HWEngine->Command("M647") == "1")	{	AlarmCode = "2199";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M647 Error");	}
//			if (HWEngine->Command("M747") == "1")	{	AlarmCode = "2192";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M747 Error");	}
//			if (HWEngine->Command("M847") == "1")	{	AlarmCode = "2193";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M847 Error");	}
//		}
//		else if( EqpType == Mode_6Head )
//		{
//			if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2196";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M147 Error");	}
//			if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2197";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M247 Error");	}
//			if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2190";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M347 Error");	}
//			if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2194";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M447 Error");	}
//			if (HWEngine->Command("M547") == "1")	{	AlarmCode = "2191";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M547 Error");	}
//			if (HWEngine->Command("M647") == "1")	{	AlarmCode = "2198";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M647 Error");	}
//			if (HWEngine->Command("M747") == "1")	{	AlarmCode = "2199";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M747 Error");	}
//			if (HWEngine->Command("M847") == "1")	{	AlarmCode = "2192";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M847 Error");	}
//			if (HWEngine->Command("M947") == "1")	{	AlarmCode = "2195";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M947 Error");	}
//			if (HWEngine->Command("M1047") == "1")	{	AlarmCode = "2193";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M1047 Error");	}
//		}
//		else
//		{
//			if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2196";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M147 Error");	}
//			if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2197";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M247 Error");	}
//			if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2190";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M347 Error");	}
//			if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2191";	LogEqp->AddLog("[AmpAlarm][I2T Pewin32Pro] M447 Error");	}
//		}
//	}
//
//	if( AlarmCode != "" )
//	{
//		AlarmCode = "";
//		Sleep(250);
//		AlarmCode = AmpAlarmRecheck();
//    }
//
//	return AlarmCode;
//}String   _AutoLinear::AmpAlarm()
{
	//cglim 20221008
	if (RunData->RunData["RUN"]["INIT"] != "INIT")
		return "";

//	TStringList* lst = new TStringList;
	std::auto_ptr <TStringList > lst(new TStringList);

	WideString tmp;

	WideString Result;
	String AlarmCode = "";


	if (HWEngine->CK3MEnable)
	{
		// open loop error check
		int HeadCnt = 0;
		if(EqpType == Mode_4Head) HeadCnt = 8;
		else HeadCnt = 10;

		tmp = "";
		for(int idx = 0; idx < HeadCnt; ++ idx)
		{
			 //"Motor[1].ClosedLoop Motor[2].ClosedLoop Motor[3].ClosedLoop"
			if(idx == 0) tmp = tmp + "Motor[" + IntToStr(idx+1) + "].ClosedLoop";
			else tmp = tmp + " Motor[" + IntToStr(idx+1) + "].ClosedLoop";
		}

		Result = HWEngine->Command(tmp);

		lst->Delimiter = '\n';
		lst->DelimitedText = Result;

		Result = "";
		for(int i = 0; i < lst->Count; i++ )
		{
			String strResult = lst->Strings[i];
			int Pos = strResult.Pos("=");
			if (Pos > 0)
			{
				Result += strResult.SubString(Pos + 1, strResult.Length() - Pos);
			}
		}

		if(EqpType == Mode_4Head)
		{
			if (Result.Pos("0") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "0") {	AlarmCode = "2204";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "0") {	AlarmCode = "2205";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "0") {	AlarmCode = "2200";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "0") {	AlarmCode = "2201";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "0") {	AlarmCode = "2206";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "0") {	AlarmCode = "2207";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "0") {	AlarmCode = "2202";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "0") {	AlarmCode = "2203";		}
			}
		}
		else if( EqpType == Mode_6Head)
		{
        	if (Result.Pos("0") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "0") {	AlarmCode = "2204";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "0") {	AlarmCode = "2205";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "0") {	AlarmCode = "2200";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "0") {	AlarmCode = "2208";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "0") {	AlarmCode = "2201";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "0") {	AlarmCode = "2206";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "0") {	AlarmCode = "2207";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "0") {	AlarmCode = "2202";		}
				if (Result.Length() > 8 && Result.SubString(9,1) == "0") {	AlarmCode = "2209";		}
				if (Result.Length() > 9 && Result.SubString(10,1) == "0") {	AlarmCode = "2203";		}
			}
		}


		// following error check
		tmp = "";
		for(int idx = 0; idx < HeadCnt; ++ idx)
		{
			//tmp = "Motor[1].FeFatal Motor[2].FeFatal Motor[3].FeFatal";
			if(idx == 0) tmp = tmp + "Motor[" + IntToStr(idx+1) + "].FeFatal";
			else tmp = tmp + " Motor[" + IntToStr(idx+1) + "].FeFatal";
		}


		Result = HWEngine->Command(tmp);

		lst->Delimiter = '\n';
		lst->DelimitedText = Result;

		Result = "";
		for(int i = 0; i < lst->Count; i++ )
		{
			String strResult = lst->Strings[i];
			int Pos = strResult.Pos("=");
			if (Pos > 0)
			{
				Result += strResult.SubString(Pos + 1, strResult.Length() - Pos);
			}
		}
		if(EqpType == Mode_4Head)
		{
			if (Result.Pos("1") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2214";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2215";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2210";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2211";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2216";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2217";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2212";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2213";		}
			}
		}
		else if(EqpType == Mode_6Head)
		{
			if (Result.Pos("1") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2214";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2215";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2210";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2218";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2211";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2216";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2217";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2212";		}
				if (Result.Length() > 8 && Result.SubString(9,1) == "1") {	AlarmCode = "2219";		}
				if (Result.Length() > 9 && Result.SubString(10,1) == "1") {	AlarmCode = "2213";		}
			}
		}
		else if(EqpType == Mode_6Head)
		{

		}

		// amp fault check

		tmp = "";
		for(int idx = 0; idx < HeadCnt; ++ idx)
		{
			//tmp = "Motor[1].AmpFault Motor[2].AmpFault Motor[3].AmpFault";
			if(idx == 0) tmp = tmp + "Motor[" + IntToStr(idx+1) + "].AmpFault";
			else tmp = tmp + " Motor[" + IntToStr(idx+1) + "].AmpFault";
		}
		Result = HWEngine->Command(tmp);

		lst->Delimiter = '\n';
		lst->DelimitedText = Result;

		Result = "";
		for(int i = 0; i < lst->Count; i++ )
		{
			String strResult = lst->Strings[i];
			int Pos = strResult.Pos("=");
			if (Pos > 0)
			{
				Result += strResult.SubString(Pos + 1, strResult.Length() - Pos);
			}
		}
		if(EqpType == Mode_4Head)
		{
			if (Result.Pos("1") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2224";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2225";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2220";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2221";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2226";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2227";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2222";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2223";		}
			}
		}
		else if(EqpType == Mode_6Head)
		{
			if (Result.Pos("1") > 0 )
		    {
				if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2224";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2225";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2220";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2228";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2221";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2226";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2227";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2222";		}
				if (Result.Length() > 8 && Result.SubString(9,1) == "1") {	AlarmCode = "2229";		}
				if (Result.Length() > 9 && Result.SubString(10,1) == "1") {	AlarmCode = "2223";		}
			}
		}


		// I2T pewin32pro error check

		tmp = "";
		for(int idx = 0; idx < HeadCnt; ++ idx)
		{
			//tmp = "Motor[1].I2tFault Motor[2].I2tFault Motor[3].I2tFault";
			if(idx == 0) tmp = tmp + "Motor[" + IntToStr(idx+1) + "].I2tFault";
			else tmp = tmp + " Motor[" + IntToStr(idx+1) + "].I2tFault";
		}
		Result = HWEngine->Command(tmp);

		lst->Delimiter = '\n';
		lst->DelimitedText = Result;

		Result = "";
		for(int i = 0; i < lst->Count; i++ )
		{
			String strResult = lst->Strings[i];
			int Pos = strResult.Pos("=");
			if (Pos > 0)
			{
				Result += strResult.SubString(Pos + 1, strResult.Length() - Pos);
			}
		}
		if(EqpType == Mode_4Head)
		{
		    if (Result.Pos("1") > 0 )
		    {
		    	if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2196";		}
		    	if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2197";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2190";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2191";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2198";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2199";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2192";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2193";		}
			}
		}
		else if(EqpType == Mode_6Head)
		{
		    if (Result.Pos("1") > 0 )
		    {
		    	if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2196";		}
		    	if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2197";		}
		    	if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2190";		}
		    	if (Result.Length() > 3 && Result.SubString(3,1) == "1") {	AlarmCode = "2194";		}
		    	if (Result.Length() > 4 && Result.SubString(3,1) == "1") {	AlarmCode = "2191";		}
		    	if (Result.Length() > 5 && Result.SubString(3,1) == "1") {	AlarmCode = "2198";		}
		    	if (Result.Length() > 6 && Result.SubString(3,1) == "1") {	AlarmCode = "2199";		}
		    	if (Result.Length() > 7 && Result.SubString(3,1) == "1") {	AlarmCode = "2192";		}
		    	if (Result.Length() > 8 && Result.SubString(3,1) == "1") {	AlarmCode = "2195";		}
		    	if (Result.Length() > 9 && Result.SubString(3,1) == "1") {	AlarmCode = "2193";		}
			}
		}
	}
	else
	{
		// open loop error check
		tmp = "M138 M238 M338 M438 M538 M638 M738 M838 M938 M1038";

		Result = HWEngine->Command(tmp);
		if (Result.Pos("1") > 0 )
		{
			if (HWEngine->Command("M138" ) == "1")	{	AlarmCode = "2204";		}
			if (HWEngine->Command("M238" ) == "1")	{	AlarmCode = "2205";		}
			if (HWEngine->Command("M338" ) == "1")	{	AlarmCode = "2200";		}
			if (HWEngine->Command("M438" ) == "1")  {	AlarmCode = "2208";     }
			if (HWEngine->Command("M538" ) == "1")	{	AlarmCode = "2201";		}
			if (HWEngine->Command("M638" ) == "1")  {	AlarmCode = "2206";     }
			if (HWEngine->Command("M738" ) == "1")  {	AlarmCode = "2207";		}
			if (HWEngine->Command("M838" ) == "1")	{	AlarmCode = "2202";		}
			if (HWEngine->Command("M938" ) == "1")	{	AlarmCode = "2209";		}
			if (HWEngine->Command("M1038") == "1")	{	AlarmCode = "2203";		}
		}

		// following error check
		tmp = "M142 M242 M342 M442 M542 M642 M742 M842 M942 M1042";

		Result = HWEngine->Command(tmp);
		if (Result.Pos("1") > 0 )
		{
			if (HWEngine->Command("M142" ) == "1")	{	AlarmCode = "2214";		}
			if (HWEngine->Command("M242" ) == "1")  {	AlarmCode = "2215";     }
			if (HWEngine->Command("M342" ) == "1")  {	AlarmCode = "2210";     }
			if (HWEngine->Command("M442" ) == "1")	{	AlarmCode = "2218";     }
			if (HWEngine->Command("M542" ) == "1")	{	AlarmCode = "2211";     }
			if (HWEngine->Command("M642" ) == "1")	{	AlarmCode = "2216";		}
			if (HWEngine->Command("M742" ) == "1")	{	AlarmCode = "2217";     }
			if (HWEngine->Command("M842" ) == "1")  {	AlarmCode = "2212";		}
			if (HWEngine->Command("M942" ) == "1")	{	AlarmCode = "2219";		}
			if (HWEngine->Command("M1042") == "1")	{	AlarmCode = "2213";		}
		}

		// amp fault check
		tmp = "M143 M243 M343 M443 M543 M643 M743 M843 M943 M1043";

		Result = HWEngine->Command(tmp);
		if (Result.Pos("1") > 0 )
		{
			if (HWEngine->Command("M143" ) == "1")	{	AlarmCode = "2224";		}
			if (HWEngine->Command("M243" ) == "1")	{	AlarmCode = "2225";     }
			if (HWEngine->Command("M343" ) == "1")	{   AlarmCode = "2220";     }
			if (HWEngine->Command("M443" ) == "1")  {	AlarmCode = "2228";		}
			if (HWEngine->Command("M543" ) == "1")	{	AlarmCode = "2221";     }
			if (HWEngine->Command("M643" ) == "1")	{	AlarmCode = "2226";     }
			if (HWEngine->Command("M743" ) == "1")	{	AlarmCode = "2227";		}
			if (HWEngine->Command("M843" ) == "1")	{	AlarmCode = "2222";		}
			if (HWEngine->Command("M943" ) == "1")	{	AlarmCode = "2229";		}
			if (HWEngine->Command("M1043") == "1")	{	AlarmCode = "2223";		}
		}


		// I2T pewin32pro error check
		tmp = "M147 M247 M347 M447";

		Result = HWEngine->Command(tmp);
		if (Result.Pos("1") > 0 )
		{
			if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2196";	}
			if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2197";	}
			if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2190";	}
			if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2191";	}
		}
	}

	if( AlarmCode != "" )
	{
//		 HWEngine->OnOff["LINEAR_MOTOR_POWER"] = ioOff;
		HWEngine->OnOff["LIN_POWER1"] = ioOff;
		HWEngine->OnOff["LIN_MOTOR_POWER"] = ioOff;
		HWEngine->OnOff["LIN_AMP1_CTRL_ON"] = ioOff;
		//cglim 20221011
		RunData->RunData["RUN"]["INIT"] = "NONE";
	}

//	lst->Clear();
//	delete lst;

	return AlarmCode;
}
//---------------------------------------------------------------------------
String _AutoLinear::AmpAlarmRecheck()
{
	WideString tmp;

	WideString Result;
	String AlarmCode = "";
	// open loop error check

	if( EqpType == Mode_4Head )
	{
		tmp = "M138 M238 M338 M438 M538 M638 M738 M838";
	}
	else if( EqpType == Mode_6Head )
	{
		tmp = "M138 M238 M338 M438 M538 M638 M738 M838 M938 M1038";
	}
	else
	{
     	tmp = "M138 M238 M338 M438";
    }

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if( EqpType == Mode_4Head )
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
		else if( EqpType == Mode_6Head )
		{
        	if (HWEngine->Command("M138") == "1")	{	AlarmCode = "2204";	}
			if (HWEngine->Command("M238") == "1")	{	AlarmCode = "2205";	}
			if (HWEngine->Command("M338") == "1")	{	AlarmCode = "2200";	}
			if (HWEngine->Command("M438") == "1")	{	AlarmCode = "2208";	}
			if (HWEngine->Command("M538") == "1")	{	AlarmCode = "2201";	}
			if (HWEngine->Command("M638") == "1")	{	AlarmCode = "2206";	}
			if (HWEngine->Command("M738") == "1")	{	AlarmCode = "2207";	}
			if (HWEngine->Command("M838") == "1")	{	AlarmCode = "2202";	}
			if (HWEngine->Command("M938") == "1")	{	AlarmCode = "2209";	}
			if (HWEngine->Command("M1038") == "1")	{	AlarmCode = "2203";	}
		}
		else
		{
         	if (HWEngine->Command("M138") == "1")	{	AlarmCode = "2204";	}
			if (HWEngine->Command("M238") == "1")	{	AlarmCode = "2205";	}
			if (HWEngine->Command("M338") == "1")	{	AlarmCode = "2200";	}
			if (HWEngine->Command("M438") == "1")	{	AlarmCode = "2201";	}
        }
	}

	// following error check
	if( EqpType == Mode_4Head )
	{
		tmp = "M142 M242 M342 M442 M542 M642 M742 M842";
	}
	else if( EqpType == Mode_6Head )
	{
		tmp = "M142 M242 M342 M442 M542 M642 M742 M842 M942 M1042";
	}
	else
	{
		tmp = "M142 M242 M342 M442";
    }

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if( EqpType == Mode_4Head )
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
		else if( EqpType == Mode_6Head )
		{
			if (HWEngine->Command("M142") == "1")	{	AlarmCode = "2214";	}
			if (HWEngine->Command("M242") == "1")	{	AlarmCode = "2215";	}
			if (HWEngine->Command("M342") == "1")	{	AlarmCode = "2210";	}
			if (HWEngine->Command("M442") == "1")	{	AlarmCode = "2218";	}
			if (HWEngine->Command("M542") == "1")	{	AlarmCode = "2211";	}
			if (HWEngine->Command("M642") == "1")	{	AlarmCode = "2216";	}
			if (HWEngine->Command("M742") == "1")	{	AlarmCode = "2217";	}
			if (HWEngine->Command("M842") == "1")	{	AlarmCode = "2212";	}
			if (HWEngine->Command("M942") == "1")	{	AlarmCode = "2219";	}
			if (HWEngine->Command("M1042") == "1")	{	AlarmCode = "2213";	}
		}
		else
		{
        	if (HWEngine->Command("M142") == "1")	{	AlarmCode = "2214";	}
			if (HWEngine->Command("M242") == "1")	{	AlarmCode = "2215";	}
			if (HWEngine->Command("M342") == "1")	{	AlarmCode = "2210";	}
			if (HWEngine->Command("M442") == "1")	{	AlarmCode = "2211";	}
		}
	}

	// amp fault check
	if( EqpType == Mode_4Head )
	{
		tmp = "M143 M243 M343 M443 M543 M643 M743 M843";
	}
	else if( EqpType == Mode_6Head )
	{
		tmp = "M143 M243 M343 M443 M543 M643 M743 M843 M943 M1043";
	}
	else
	{
    	tmp = "M143 M243 M343 M443";
    }

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if( EqpType == Mode_4Head )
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
		else if( EqpType == Mode_6Head )
		{
			if (HWEngine->Command("M143") == "1")	{	AlarmCode = "2224";	}
			if (HWEngine->Command("M243") == "1")	{	AlarmCode = "2225";	}
			if (HWEngine->Command("M343") == "1")	{	AlarmCode = "2220";	}
			if (HWEngine->Command("M443") == "1")	{	AlarmCode = "2228";	}
			if (HWEngine->Command("M543") == "1")	{	AlarmCode = "2221";	}
			if (HWEngine->Command("M643") == "1")	{	AlarmCode = "2226";	}
			if (HWEngine->Command("M743") == "1")	{	AlarmCode = "2227";	}
			if (HWEngine->Command("M843") == "1")	{	AlarmCode = "2222";	}
			if (HWEngine->Command("M943") == "1")	{	AlarmCode = "2229";	}
			if (HWEngine->Command("M1043") == "1")	{	AlarmCode = "2223";	}
		}
		else
		{
        	if (HWEngine->Command("M143") == "1")	{	AlarmCode = "2224";	}
			if (HWEngine->Command("M243") == "1")	{	AlarmCode = "2225";	}
			if (HWEngine->Command("M343") == "1")	{	AlarmCode = "2220";	}
			if (HWEngine->Command("M443") == "1")	{	AlarmCode = "2221";	}
		}
	}

	// I2T Pewin32Pro errorcheck
	if( EqpType == Mode_4Head )
	{
		tmp = "M147 M247 M347 M447 M547 M647 M747 M847";
	}
	else if( EqpType == Mode_6Head )
	{
		tmp = "M147 M247 M347 M447 M547 M647 M747 M847 M947 M1047";
	}
	else
	{
		tmp = "M147 M247 M347 M447";
    }

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if( EqpType == Mode_4Head )
		{
			if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2224";	}
			if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2225";	}
			if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2220";	}
			if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2221";	}
			if (HWEngine->Command("M547") == "1")	{	AlarmCode = "2226";	}
			if (HWEngine->Command("M647") == "1")	{	AlarmCode = "2227";	}
			if (HWEngine->Command("M747") == "1")	{	AlarmCode = "2222";	}
			if (HWEngine->Command("M847") == "1")	{	AlarmCode = "2223";	}
		}
		else if( EqpType == Mode_6Head )
		{
			if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2224";	}
			if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2225";	}
			if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2220";	}
			if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2228";	}
			if (HWEngine->Command("M547") == "1")	{	AlarmCode = "2221";	}
			if (HWEngine->Command("M647") == "1")	{	AlarmCode = "2226";	}
			if (HWEngine->Command("M747") == "1")	{	AlarmCode = "2227";	}
			if (HWEngine->Command("M847") == "1")	{	AlarmCode = "2222";	}
			if (HWEngine->Command("M947") == "1")	{	AlarmCode = "2229";	}
			if (HWEngine->Command("M1047") == "1")	{	AlarmCode = "2223";	}
		}
		else
		{
			if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2224";	}
			if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2225";	}
			if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2220";	}
			if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2221";	}
		}
	}

	return AlarmCode;
}
//---------------------------------------------------------------------------
// JJangse 2018.08.13 : APC Data Report
String _AutoLinear::CheckPositiveLimit(String CheckItem)
{
	WideString tmp;
	WideString Result;
	String AlarmCode = "";

	if( EqpType == Mode_4Head )
	{
		tmp = "M131 M231 M331 M431 M531 M631 M731 M831";
	}
	else if( EqpType == Mode_6Head )
	{
		tmp = "M131 M231 M331 M431 M531 M631 M731 M831 M931 M1031";
	}
	else
	{
    	tmp = "M131 M231 M331 M431";
    }

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
    	if( EqpType == Mode_4Head )
		{
			if( CheckItem == "" )
			{
			    if (HWEngine->Command("M131") == "1")	{	AlarmCode = "2250";	}
			    if (HWEngine->Command("M231") == "1")	{	AlarmCode = "2251";	}
			    if (HWEngine->Command("M331") == "1")	{	AlarmCode = "2254";	}
			    if (HWEngine->Command("M431") == "1")	{	AlarmCode = "2256";	}
			    if (HWEngine->Command("M531") == "1")	{	AlarmCode = "2252";	}
			    if (HWEngine->Command("M631") == "1")	{	AlarmCode = "2253";	}
			    if (HWEngine->Command("M731") == "1")	{	AlarmCode = "2257";	}
				if (HWEngine->Command("M831") == "1")	{	AlarmCode = "2259";	}
			}
			else
			{
            	if(HWEngine->Command(CheckItem) == "1")
				{
					if( CheckItem == "M131" ) 		{	AlarmCode = "2250";	}
					else if( CheckItem == "M231" ) 	{	AlarmCode = "2251";	}
					else if( CheckItem == "M331" ) 	{	AlarmCode = "2254";	}
					else if( CheckItem == "M431" ) 	{	AlarmCode = "2256";	}
					else if( CheckItem == "M531" ) 	{	AlarmCode = "2252";	}
					else if( CheckItem == "M631" ) 	{	AlarmCode = "2253";	}
					else if( CheckItem == "M731" ) 	{	AlarmCode = "2257";	}
					else if( CheckItem == "M831" ) 	{	AlarmCode = "2258";	}
				}
            }
		}
		else if( EqpType == Mode_6Head )
		{
			if( CheckItem == "" )
			{
			    if (HWEngine->Command("M131") == "1")	{	AlarmCode = "2250";	}
			    if (HWEngine->Command("M231") == "1")	{	AlarmCode = "2251";	}
			    if (HWEngine->Command("M331") == "1")	{	AlarmCode = "2254";	}
			    if (HWEngine->Command("M431") == "1")	{	AlarmCode = "2255";	}
			    if (HWEngine->Command("M531") == "1")	{	AlarmCode = "2256";	}
			    if (HWEngine->Command("M631") == "1")	{	AlarmCode = "2252";	}
			    if (HWEngine->Command("M731") == "1")	{	AlarmCode = "2253";	}
			    if (HWEngine->Command("M831") == "1")	{	AlarmCode = "2257";	}
			    if (HWEngine->Command("M931") == "1")	{	AlarmCode = "2258";	}
				if (HWEngine->Command("M1031") == "1")	{	AlarmCode = "2259";	}
			}
			else
			{
             	if(HWEngine->Command(CheckItem) == "1")
				{
					if( CheckItem == "M131" ) 		{	AlarmCode = "2250";	}
					else if( CheckItem == "M231" ) 	{	AlarmCode = "2251";	}
					else if( CheckItem == "M331" ) 	{	AlarmCode = "2254";	}
					else if( CheckItem == "M431" ) 	{	AlarmCode = "2255";	}
					else if( CheckItem == "M531" ) 	{	AlarmCode = "2256";	}
					else if( CheckItem == "M631" ) 	{	AlarmCode = "2252";	}
					else if( CheckItem == "M731" ) 	{	AlarmCode = "2253";	}
					else if( CheckItem == "M831" ) 	{	AlarmCode = "2257";	}
					else if( CheckItem == "M931" ) 	{	AlarmCode = "2258";	}
					else if( CheckItem == "M1031" ) {	AlarmCode = "2259";	}
				}
            }
		}
		else
		{
			if( CheckItem == "" )
			{
			    if (HWEngine->Command("M131") == "1")	{	AlarmCode = "2250";	}
			    if (HWEngine->Command("M231") == "1")	{	AlarmCode = "2251";	}
			    if (HWEngine->Command("M331") == "1")	{	AlarmCode = "2254";	}
				if (HWEngine->Command("M431") == "1")	{	AlarmCode = "2256";	}
			}
			else
			{
            	if(HWEngine->Command(CheckItem) == "1")
				{
					if( CheckItem == "M131" ) 		{	AlarmCode = "2250";	}
					else if( CheckItem == "M231" ) 	{	AlarmCode = "2251";	}
					else if( CheckItem == "M331" ) 	{	AlarmCode = "2254";	}
					else if( CheckItem == "M431" ) 	{	AlarmCode = "2256";	}
				}
            }
		}
	}

	return AlarmCode;
}
//---------------------------------------------------------------------------
// JJangse 2018.08.13 : APC Data Report
String _AutoLinear::CheckNegativeLimit(String CheckItem)
{
	WideString tmp;
	WideString Result;
	String AlarmCode = "";

	if( EqpType == Mode_4Head )
	{
		tmp = "M132 M232 M332 M432 M532 M632 M732 M832";
	}
	else if( EqpType == Mode_6Head )
	{
		tmp = "M132 M232 M332 M432 M532 M632 M732 M832 M932 M1032";
	}
	else
	{
    	tmp = "M132 M232 M332 M432";
    }

	Result = HWEngine->Command(tmp);
	if (Result.Pos("1") > 0 )
	{
		if( EqpType == Mode_4Head )
		{
			if( CheckItem == "" )
			{
				if (HWEngine->Command("M132") == "1")	{	AlarmCode = "2260";	}
			    if (HWEngine->Command("M232") == "1")	{	AlarmCode = "2261";	}
			    if (HWEngine->Command("M332") == "1")	{	AlarmCode = "2264";	}
			    if (HWEngine->Command("M432") == "1")	{	AlarmCode = "2266";	}
			    if (HWEngine->Command("M532") == "1")	{	AlarmCode = "2262";	}
			    if (HWEngine->Command("M632") == "1")	{	AlarmCode = "2263";	}
			    if (HWEngine->Command("M732") == "1")	{	AlarmCode = "2267";	}
				if (HWEngine->Command("M832") == "1")	{	AlarmCode = "2269";	}
			}
			else
			{
				if(HWEngine->Command(CheckItem) == "1")
				{
					if( CheckItem == "M132" ) 		{	AlarmCode = "2260";	}
					else if( CheckItem == "M232" ) 	{	AlarmCode = "2261";	}
					else if( CheckItem == "M332" ) 	{	AlarmCode = "2264";	}
					else if( CheckItem == "M432" ) 	{	AlarmCode = "2266";	}
					else if( CheckItem == "M532" ) 	{	AlarmCode = "2262";	}
					else if( CheckItem == "M632" ) 	{	AlarmCode = "2263";	}
					else if( CheckItem == "M732" ) 	{	AlarmCode = "2267";	}
					else if( CheckItem == "M832" ) 	{	AlarmCode = "2268";	}
				}
			}
		}
		else if( EqpType == Mode_6Head )
		{
			if( CheckItem == "" )
			{
			    if (HWEngine->Command("M132") == "1")	{	AlarmCode = "2260";	}
			    if (HWEngine->Command("M232") == "1")	{	AlarmCode = "2261";	}
			    if (HWEngine->Command("M332") == "1")	{	AlarmCode = "2264";	}
			    if (HWEngine->Command("M432") == "1")	{	AlarmCode = "2265";	}
			    if (HWEngine->Command("M532") == "1")	{	AlarmCode = "2266";	}
			    if (HWEngine->Command("M632") == "1")	{	AlarmCode = "2262";	}
			    if (HWEngine->Command("M732") == "1")	{	AlarmCode = "2263";	}
			    if (HWEngine->Command("M832") == "1")	{	AlarmCode = "2267";	}
			    if (HWEngine->Command("M932") == "1")	{	AlarmCode = "2268";	}
				if (HWEngine->Command("M1032") == "1")	{	AlarmCode = "2269";	}
			}
			else
			{
				if(HWEngine->Command(CheckItem) == "1")
				{
					if( CheckItem == "M132" ) 		{	AlarmCode = "2260";	}
					else if( CheckItem == "M232" ) 	{	AlarmCode = "2261";	}
					else if( CheckItem == "M332" ) 	{	AlarmCode = "2264";	}
					else if( CheckItem == "M432" ) 	{	AlarmCode = "2265";	}
					else if( CheckItem == "M532" ) 	{	AlarmCode = "2266";	}
					else if( CheckItem == "M632" ) 	{	AlarmCode = "2262";	}
					else if( CheckItem == "M732" ) 	{	AlarmCode = "2263";	}
					else if( CheckItem == "M832" ) 	{	AlarmCode = "2267";	}
					else if( CheckItem == "M932" ) 	{	AlarmCode = "2268";	}
					else if( CheckItem == "M1032" ) {	AlarmCode = "2269";	}
				}
            }
		}
		else
		{
			if( CheckItem == "" )
			{
			    if (HWEngine->Command("M132") == "1")	{	AlarmCode = "2260";	}
			    if (HWEngine->Command("M232") == "1")	{	AlarmCode = "2261";	}
			    if (HWEngine->Command("M332") == "1")	{	AlarmCode = "2264";	}
				if (HWEngine->Command("M432") == "1")	{	AlarmCode = "2266";	}
			}
			else
			{
				if(HWEngine->Command(CheckItem) == "1")
				{
					if( CheckItem == "M132" ) 		{	AlarmCode = "2260";	}
					else if( CheckItem == "M232" ) 	{	AlarmCode = "2261";	}
					else if( CheckItem == "M332" ) 	{	AlarmCode = "2264";	}
					else if( CheckItem == "M432" ) 	{	AlarmCode = "2266";	}
				}
            }
		}
	}

	return AlarmCode;
}
//---------------------------------------------------------------------------

String _AutoLinear::AmpAlarmOpenloop()
{
	//cglim 20221008
	if (RunData->RunData["RUN"]["INIT"] != "INIT")
		return "";

//	TStringList* lst = new TStringList;
	std::auto_ptr <TStringList > lst(new TStringList);

	WideString tmp;
	WideString Result;
	String AlarmCode = "";
	int HeadCnt = 0;
	if (HWEngine->CK3MEnable)
	{
		if(EqpType == Mode_4Head) HeadCnt = 8;
		else if(EqpType == Mode_6Head) HeadCnt = 10;
		// open loop error check
		tmp =""; //"Motor[1].ClosedLoop Motor[2].ClosedLoop Motor[3].ClosedLoop Motor[4].ClosedLoop Motor[5].ClosedLoop";

		for( int idx = 0; idx < HeadCnt; ++idx)
		{
			if(idx == 0) tmp = tmp + "Motor["+ IntToStr(idx+1) + "].ClosedLoop";
			else tmp = tmp + " Motor["+ IntToStr(idx+1) + "].ClosedLoop";
		}

		Result = HWEngine->Command(tmp);

		lst->Delimiter = '\n';
		lst->DelimitedText = Result;

		Result = "";
		for(int i = 0; i < lst->Count; i++ )
		{
			String strResult = lst->Strings[i];
			int Pos = strResult.Pos("=");
			if (Pos > 0)
			{
				Result += strResult.SubString(Pos + 1, strResult.Length() - Pos);
			}
		}
		if(EqpType == Mode_4Head)
		{
			if (Result.Pos("0") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "0") {	AlarmCode = "2204";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "0") {	AlarmCode = "2205";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "0") {	AlarmCode = "2200";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "0") {	AlarmCode = "2201";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "0") {	AlarmCode = "2206";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "0") {	AlarmCode = "2207";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "0") {	AlarmCode = "2202";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "0") {	AlarmCode = "2203";		}
			}
		}
		else if(EqpType == Mode_6Head)
		{
			if (Result.Pos("0") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "0") {	AlarmCode = "2204";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "0") {	AlarmCode = "2205";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "0") {	AlarmCode = "2200";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "0") {	AlarmCode = "2208";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "0") {	AlarmCode = "2201";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "0") {	AlarmCode = "2206";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "0") {	AlarmCode = "2207";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "0") {	AlarmCode = "2202";		}
				if (Result.Length() > 8 && Result.SubString(9,1) == "0") {	AlarmCode = "2209";		}
				if (Result.Length() > 9 && Result.SubString(10,1) == "0") {	AlarmCode = "2203";		}
			}
		}

	}
	else
	{
	    // open loop error check
	    tmp = "M138 M238 M338 M438 M538 M638 M738 M838";

	    Result = HWEngine->Command(tmp);
	    if (Result.Pos("1") > 0 )
	    {
	    	if( EqpType == Mode_4Head )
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
	    	else if( EqpType == Mode_6Head )
			{
				if (HWEngine->Command("M138") == "1")	{	AlarmCode = "2204";	}
				if (HWEngine->Command("M238") == "1")	{	AlarmCode = "2205";	}
				if (HWEngine->Command("M338") == "1")	{	AlarmCode = "2200";	}
				if (HWEngine->Command("M438") == "1")	{	AlarmCode = "2208";	}
				if (HWEngine->Command("M538") == "1")	{	AlarmCode = "2201";	}
				if (HWEngine->Command("M638") == "1")	{	AlarmCode = "2206";	}
				if (HWEngine->Command("M738") == "1")	{	AlarmCode = "2207";	}
				if (HWEngine->Command("M838") == "1")	{	AlarmCode = "2202";	}
				if (HWEngine->Command("M938") == "1")	{	AlarmCode = "2209";	}
				if (HWEngine->Command("M1038") == "1")	{	AlarmCode = "2203";	}
			}
	    	else
	    	{
	    		if (HWEngine->Command("M138") == "1")	{	AlarmCode = "2204";	}
	    		if (HWEngine->Command("M238") == "1")	{	AlarmCode = "2205";	}
	    		if (HWEngine->Command("M338") == "1")	{	AlarmCode = "2200";	}
	    		if (HWEngine->Command("M438") == "1")	{	AlarmCode = "2201";	}
	    	}
		}
	}

//	lst->Clear();
//	delete lst;

	return AlarmCode;
}
//---------------------------------------------------------------------------

String _AutoLinear::AmpAlarmfollowing()
{
	//cglim 20221008
	if (RunData->RunData["RUN"]["INIT"] != "INIT")
		return "";

//	TStringList* lst = new TStringList;
	std::auto_ptr <TStringList > lst(new TStringList);

	WideString tmp;
	WideString Result;
	String AlarmCode = "";
	int HeadCnt = 0;
	if (HWEngine->CK3MEnable)
	{
		// following error check
		if(EqpType == Mode_4Head) HeadCnt = 8;
		else if(EqpType == Mode_6Head) HeadCnt = 10;
		tmp = "";
		for( int idx = 0; idx < HeadCnt; ++idx)
		{
			//tmp = "Motor[1].FeFatal Motor[2].FeFatal Motor[3].FeFatal";
			if( idx == 0) tmp = tmp + "Motor[" + IntToStr(1) + "].FeFatal";
			else tmp = tmp + " Motor[" + IntToStr(1) + "].FeFatal";
		}
		Result = HWEngine->Command(tmp);

		lst->Delimiter = '\n';
		lst->DelimitedText = Result;

		Result = "";
		for(int i = 0; i < lst->Count; i++ )
		{
			String strResult = lst->Strings[i];
			int Pos = strResult.Pos("=");
			if (Pos > 0)
			{
				Result += strResult.SubString(Pos + 1, strResult.Length() - Pos);
			}
		}
		if(EqpType == Mode_4Head)
		{
        	if (Result.Pos("1") > 0 )
			{
			    if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2214";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2215";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2210";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2211";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2216";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2217";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2212";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2213";		}
			}
		}
		else if(EqpType == Mode_6Head)
		{
		    if (Result.Pos("1") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2214";		}
		    	if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2215";		}
		    	if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2210";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2218";		}
		    	if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2211";		}
		    	if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2216";		}
		    	if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2217";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2212";		}
		    	if (Result.Length() > 8 && Result.SubString(9,1) == "1") {	AlarmCode = "2219";		}
		    	if (Result.Length() > 9 && Result.SubString(10,1) == "1") {	AlarmCode = "2213";		}
			}
		}
	}
	else
	{
		// following error check
		tmp = "M142 M242 M342 M442 M542 M642 M742 M842 M942 M1042";

		Result = HWEngine->Command(tmp);
		if (Result.Pos("1") > 0 )
		{
			if (HWEngine->Command("M142" ) == "1")	{	AlarmCode = "2214";		}
			if (HWEngine->Command("M242" ) == "1")  {	AlarmCode = "2215";     }
			if (HWEngine->Command("M342" ) == "1")  {	AlarmCode = "2210";     }
			if (HWEngine->Command("M442" ) == "1")	{	AlarmCode = "2218";     }
			if (HWEngine->Command("M542" ) == "1")  {	AlarmCode = "2211";     }
			if (HWEngine->Command("M642" ) == "1")	{	AlarmCode = "2216";		}
			if (HWEngine->Command("M742" ) == "1")	{	AlarmCode = "2217";     }
			if (HWEngine->Command("M842" ) == "1")  {	AlarmCode = "2212";		}
			if (HWEngine->Command("M942" ) == "1")	{	AlarmCode = "2219";		}
			if (HWEngine->Command("M1042") == "1")	{	AlarmCode = "2213";		}
		}
	}

//	lst->Clear();
//	delete lst;

	return AlarmCode;
}
//---------------------------------------------------------------------------
String _AutoLinear::AmpAlarmAmpfault()
{
	//cglim 20221008
	if (RunData->RunData["RUN"]["INIT"] != "INIT")
		return "";

//	TStringList* lst = new TStringList;
	std::auto_ptr <TStringList > lst(new TStringList);

	WideString tmp;
	WideString Result;
	String AlarmCode = "";
	int HeadCnt = 0;
	if(EqpType == Mode_4Head) HeadCnt = 8;
	else if(EqpType == Mode_6Head) HeadCnt = 10;

	if (HWEngine->CK3MEnable)
	{
		// amp fault check
		tmp ="";
		for(int idx = 0; idx < HeadCnt; ++idx)
		{
			// "Motor[1].AmpFault Motor[2].AmpFault Motor[3].AmpFault";
			if(idx == 0) tmp = tmp + "Motor[" + IntToStr(idx+1) + "].AmpFault";
			else tmp = tmp + " Motor[" + IntToStr(idx+1) + "].AmpFault";
		}
		Result = HWEngine->Command(tmp);

		lst->Delimiter = '\n';
		lst->DelimitedText = Result;

		Result = "";
		for(int i = 0; i < lst->Count; i++ )
		{
			String strResult = lst->Strings[i];
			int Pos = strResult.Pos("=");
			if (Pos > 0)
			{
				Result += strResult.SubString(Pos + 1, strResult.Length() - Pos);
			}
		}
		if(EqpType == Mode_4Head)
		{
			if (Result.Pos("1") > 0 )
			{
			    if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2224";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2225";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2220";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2221";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2226";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2227";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2222";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2223";		}
			}
		}
		else if(EqpType == Mode_6Head)
		{
		    if (Result.Pos("1") > 0 )
		    {
		    	if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2224";		}
		    	if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2225";		}
		    	if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2220";		}
		    	if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2228";		}
		    	if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2221";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2226";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2227";		}
		    	if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2222";		}
		    	if (Result.Length() > 8 && Result.SubString(9,1) == "1") {	AlarmCode = "2229";		}
		    	if (Result.Length() > 9 && Result.SubString(10,1) == "1") {	AlarmCode = "2223";		}
			}
		}
	}
	else
	{
		// amp fault check
		tmp = "M143 M243 M343 M443 M543 M643 M743 M843 M943 M1043";

		Result = HWEngine->Command(tmp);
		if (Result.Pos("1") > 0 )
		{
			if (HWEngine->Command("M143" ) == "1")	{	AlarmCode = "2224";		}
			if (HWEngine->Command("M243" ) == "1")	{	AlarmCode = "2225";     }
			if (HWEngine->Command("M343" ) == "1")	{   AlarmCode = "2220";     }
			if (HWEngine->Command("M443" ) == "1")  {	AlarmCode = "2228";		}
			if (HWEngine->Command("M543" ) == "1")	{	AlarmCode = "2221";     }
			if (HWEngine->Command("M643" ) == "1")	{	AlarmCode = "2226";     }
			if (HWEngine->Command("M743" ) == "1")	{	AlarmCode = "2227";		}
			if (HWEngine->Command("M843" ) == "1")	{	AlarmCode = "2222";		}
			if (HWEngine->Command("M943" ) == "1")	{	AlarmCode = "2229";		}
			if (HWEngine->Command("M1043") == "1")	{	AlarmCode = "2223";		}
		}
	}

//	lst->Clear();
//	delete lst;

	return AlarmCode;
}
//---------------------------------------------------------------------------
// JJangse 2018.11.02 : I2T pewin32pro error check
String _AutoLinear::Pewin32ProI2TCheck()
{
	//cglim 20221008
	if (RunData->RunData["RUN"]["INIT"] != "INIT")
		return "";

//	TStringList* lst = new TStringList;
	std::auto_ptr <TStringList > lst(new TStringList);

	WideString tmp;
	WideString Result;
	String AlarmCode = "";
	int HeadCnt = 0;
	if(EqpType == Mode_4Head) HeadCnt = 8;
	else if(EqpType == Mode_6Head) HeadCnt = 10;

	if (HWEngine->CK3MEnable)
	{
		// I2T pewin32pro error check
	//	if( EqpType == Mode_4Head )			{	tmp = "M147 M247 M347 M447 M547 M647 M747 M847";			}
	//	else if( EqpType == Mode_6Head )	{	tmp = "M147 M247 M347 M447 M547 M647 M747 M847 M947 M1047";	}
	//	else                                {	tmp = "M147 M247 M347 M447";								}
		tmp = "";
		for(int idx =0; idx < HeadCnt; ++idx)
		{
			//tmp = "Motor[1].I2tFault Motor[2].I2tFault Motor[3].I2tFault";
			if( idx ==0)tmp = tmp + "Motor[" + IntToStr(idx+1) + "].I2tFault";
			else tmp = tmp + " Motor[" + IntToStr(idx+1) + "].I2tFault";
		}


		Result = HWEngine->Command(tmp);

		lst->Delimiter = '\n';
		lst->DelimitedText = Result;

		Result = "";
		for(int i = 0; i < lst->Count; i++ )
		{
			String strResult = lst->Strings[i];
			int Pos = strResult.Pos("=");
			if (Pos > 0)
			{
				Result += strResult.SubString(Pos + 1, strResult.Length() - Pos);
			}
		}

	//	Result = HWEngine->Command(tmp);
		if(EqpType == Mode_4Head)
		{
			if (Result.Pos("1") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2196";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2197";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2190";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2198";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2199";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2192";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2193";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2190";		}
			}
		}
		else if(EqpType == Mode_6Head)
		{
			if (Result.Pos("1") > 0 )
			{
				if (Result.Length() > 0 && Result.SubString(1,1) == "1") {	AlarmCode = "2196";		}
				if (Result.Length() > 1 && Result.SubString(2,1) == "1") {	AlarmCode = "2197";		}
				if (Result.Length() > 2 && Result.SubString(3,1) == "1") {	AlarmCode = "2190";		}
				if (Result.Length() > 3 && Result.SubString(4,1) == "1") {	AlarmCode = "2191";		}
				if (Result.Length() > 4 && Result.SubString(5,1) == "1") {	AlarmCode = "2198";		}
				if (Result.Length() > 5 && Result.SubString(6,1) == "1") {	AlarmCode = "2199";		}
				if (Result.Length() > 6 && Result.SubString(7,1) == "1") {	AlarmCode = "2192";		}
				if (Result.Length() > 7 && Result.SubString(8,1) == "1") {	AlarmCode = "2193";		}
				if (Result.Length() > 8 && Result.SubString(9,1) == "1") {	AlarmCode = "2196";		}
				if (Result.Length() > 9 && Result.SubString(10,1) == "1") {	AlarmCode = "2190";		}
			}
		}
	}
	else
	{
		// I2T pewin32pro error check
	//	if( EqpType == Mode_4Head )			{	tmp = "M147 M247 M347 M447 M547 M647 M747 M847";			}
	//	else if( EqpType == Mode_6Head )	{	tmp = "M147 M247 M347 M447 M547 M647 M747 M847 M947 M1047";	}
	//	else                                {	tmp = "M147 M247 M347 M447";								}
			{	tmp = "M147 M247 M347 M447";								}

			Result = HWEngine->Command(tmp);
			if (Result.Pos("1") > 0 )
			{
		//		if( EqpType == Mode_4Head )
		//		{
		//			if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2196";	}
		//			if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2197";	}
		//			if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2190";	}
		//			if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2191";	}
		//			if (HWEngine->Command("M547") == "1")	{	AlarmCode = "2198";	}
		//			if (HWEngine->Command("M647") == "1")	{	AlarmCode = "2199";	}
		//			if (HWEngine->Command("M747") == "1")	{	AlarmCode = "2192";	}
		//			if (HWEngine->Command("M847") == "1")	{	AlarmCode = "2193";	}
		//		}
		//		else if( EqpType == Mode_6Head )
		//		{
		//			if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2196";	}
		//			if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2197";	}
		//			if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2190";	}
		//			if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2194";	}
		//			if (HWEngine->Command("M547") == "1")	{	AlarmCode = "2191";	}
		//			if (HWEngine->Command("M647") == "1")	{	AlarmCode = "2198";	}
		//			if (HWEngine->Command("M747") == "1")	{	AlarmCode = "2199";	}
		//			if (HWEngine->Command("M847") == "1")	{	AlarmCode = "2192";	}
		//			if (HWEngine->Command("M947") == "1")	{	AlarmCode = "2195";	}
		//			if (HWEngine->Command("M1047") == "1")	{	AlarmCode = "2193";	}
		//		}
		//		else
				{
					if (HWEngine->Command("M147") == "1")	{	AlarmCode = "2196";	}
					if (HWEngine->Command("M247") == "1")	{	AlarmCode = "2197";	}
					if (HWEngine->Command("M347") == "1")	{	AlarmCode = "2190";	}
					if (HWEngine->Command("M447") == "1")	{	AlarmCode = "2191";	}
		        }
		}
    }

//	lst->Clear();
//	delete lst;

	return AlarmCode;
}
//---------------------------------------------------------------------------
// JJangse 2018.06.28 : AmpFault Error
void _AutoLinear::LinearPowerOff()
{
	LogEqp->AddLog("LinearPowerOff - Start");
	JobDataList->StopLevel(jbl10);
	HWEngine->AllStop();

//	HWEngine->Command("^11");
	HWEngine->Command("^D");
	HWEngine->Command("^K");
	Sleep(200);
	HWEngine->Command("dis plc 1..31");
	HWEngine->Command("$$$");
    HWEngine->AllStop();

	if(HWEngine->IOExist["LIN_POWER1"]) HWEngine->OnOff["LIN_POWER1"] = ioOff;
	if(HWEngine->IOExist["LIN_POWER2"]) HWEngine->OnOff["LIN_POWER2"] = ioOff;
	if(HWEngine->IOExist["LIN_POWER3"]) HWEngine->OnOff["LIN_POWER3"] = ioOff;
	if(HWEngine->IOExist["LIN_MOTOR_POWER"]) HWEngine->OnOff["LIN_MOTOR_POWER"] = ioOff;
	if(HWEngine->IOExist["LIN_AMP1_CTRL_ON"]) HWEngine->OnOff["LIN_AMP1_CTRL_ON"] = ioOff;
	LogEqp->AddLog("LinearPowerOff - End");
}
//---------------------------------------------------------------------------
void _fastcall _AutoLinear::AmpCheck(_JobData *Data)
{
	String Code = "";
	String LinCmd = "";

	switch(Data->Seq)
	{
		case 0:
			Data->SetDelay(250) ;
			m_OpenloopReCount	=	0;
			m_followingReCount	=	0;
			m_AmpfaultReCount	=	0;
			m_I2TReCount		=	0;	// JJangse 2018.11.02 : I2T pewin32pro error check
			Data->Inc();
		break;

		case 1: // JJangse 2018.11.02 : I2T pewin32pro error check
			if (Data->CheckDelay() == false) break;

			Code = Pewin32ProI2TCheck();
			if( Code != "" )
			{
				m_I2TReCount++;
				if( m_I2TReCount > 2 )
				{
				    Data->Alarm(Code);
				    LinearPowerOff();	// JJangse 2018.06.28 : AmpFault Error

					if( EqpType == Mode_4Head )
				    {
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0"; // Mx45 = HOME Variable
				    }
				    else if( EqpType == Mode_6Head )
				    {
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0 M945=0 M1045=0"; // Mx45 = HOME Variable
				    }
				    else
					{
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0";
				    }
				    HWEngine->Command(LinCmd);
					break;
				}
				else
				{
					Data->SetDelay(250);
					break;
                }
			}
			m_I2TReCount = 0;
			Data->SetDelay(250);
			Data->Inc();
		break;

		case 2:
			if (Data->CheckDelay() == false) break;

			Code = AmpAlarmfollowing();
			if( Code != "" )
			{
				m_followingReCount++;
				if( m_followingReCount > 2 )
				{
				    Data->Alarm(Code);
				    LinearPowerOff();	// JJangse 2018.06.28 : AmpFault Error

					if( EqpType == Mode_4Head )
				    {
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0"; // Mx45 = HOME Variable
				    }
				    else if( EqpType == Mode_6Head )
				    {
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0 M945=0 M1045=0"; // Mx45 = HOME Variable
				    }
				    else
					{
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0";
				    }
				    HWEngine->Command(LinCmd);
					break;
				}
				else
				{
					Data->SetDelay(250);
					break;
                }
			}
            m_followingReCount = 0;
			Data->SetDelay(250);
			Data->Inc();
		break;

		case 3:
			if (Data->CheckDelay() == false) break;

			Code = AmpAlarmAmpfault();
			if( Code != "" )
			{
				m_AmpfaultReCount++;
				if( m_AmpfaultReCount > 2 )
				{
				    Data->Alarm(Code);
				    LinearPowerOff();	// JJangse 2018.06.28 : AmpFault Error

					if( EqpType == Mode_4Head )
				    {
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0"; // Mx45 = HOME Variable
				    }
				    else if( EqpType == Mode_6Head )
				    {
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0 M945=0 M1045=0"; // Mx45 = HOME Variable
				    }
				    else
					{
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0";
				    }
				    HWEngine->Command(LinCmd);
					break;
				}
				else
				{
                 	Data->SetDelay(250);
					break;
                }
			}
            m_AmpfaultReCount = 0;
			Data->SetDelay(250);
			Data->Inc();
		break;

		case 4:
			if (Data->CheckDelay() == false) break;

			Code = AmpAlarmOpenloop();
			if( Code != "" )
			{
				m_OpenloopReCount++;
				if( m_OpenloopReCount > 2 )
				{
				    Data->Alarm(Code);
				    LinearPowerOff();	// JJangse 2018.06.28 : AmpFault Error

					if( EqpType == Mode_4Head )
				    {
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0"; // Mx45 = HOME Variable
				    }
				    else if( EqpType == Mode_6Head )
				    {
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0 M545=0 M645=0 M745=0 M845=0 M945=0 M1045=0"; // Mx45 = HOME Variable
				    }
				    else
					{
				    	LinCmd = "M145=0 M245=0 M345=0 M445=0";
				    }
				    HWEngine->Command(LinCmd);
					break;
				}
				else
				{
					Data->SetDelay(250);
					break;
                }
			}
			m_OpenloopReCount = 0;
			Data->SetDelay(250);
			Data->Seq =0;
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

	if ( ChkTypeStr(Data->Variable["FC"]) != true || Data->Variable["FC"] != NONE )
	{
		if( ChkTypeStr(Data->Variable["FC"]) == true )	Pos     = StrToFloat(Data->Variable["FC"]);
		else											Pos		= Data->Variable["FC"];

		N_Pos     = HWEngine->ReadLP["FRONT_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-center"]["Value"]);
		P_Pos	  = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front right-center"]["Value"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Front center position(%f) < front left (%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2031";
			return false;//Data->Variable["FC"] = N_Pos;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Front center position(%f) > front right (%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2031";
			return false;//Data->Variable["FC"] = P_Pos;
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

	if ( ChkTypeStr(Data->Variable["RC"]) != true || Data->Variable["RC"] != NONE )
	{
		if( ChkTypeStr(Data->Variable["RC"]) == true )	Pos     = StrToFloat(Data->Variable["RC"]);
		else											Pos		= Data->Variable["RC"];

		N_Pos     = HWEngine->ReadLP["REAR_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-center"]["Value"]);
		P_Pos	  = HWEngine->ReadLP["REAR_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear right-center"]["Value"]);

		if (Pos < N_Pos )
		{
			String Log;
			Log.sprintf(L"Rear center position(%f) < Rear left position(%f) ", Pos, N_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2035";
			return false;//Data->Variable["RC"] = N_Pos;
		}
		else if( Pos > P_Pos )
		{
			String Log;
			Log.sprintf(L"Rear center position(%f) > Rear right position(%f) ", Pos, P_Pos);
			LogEqp->AddLog(Log) ;
			Code = "2035";
			return false;//Data->Variable["RC"] = P_Pos;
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
			if ( HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FL prober contact ------");

			if( HCSeq[FL_HEAD]->MODE == RUN_NONE || HCSeq[FR_HEAD]->MODE == RUN_NONE )
			{
				if (HeadBlow == "TRUE")
				{
					LogEqp->AddLog("[CMD] FL Head Air Blow On");
					HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOn;
				}
				else
				{
					LogEqp->AddLog("[CMD] FL Head Air Blow Off");
					if(HWEngine->IOExist["FRONT_PIN_BLOW"] ) HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOff;
				}
			}

//			JobDataList->Start("FLTipMotorDefault");

			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true ) break;

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["FRONT_LEFT_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["FRONT_LEFT_PROBER"];

			HWEngine->Speed["FRONT_LEFT_PROBER"] = Speed  ;
			LogMsg.sprintf(L"Front left prober Move speed set : %f", Speed);
			LogEqp->AddLog(LogMsg);

			if (ContactReady > CurrentPos )
			{
				HWEngine->Move["FRONT_LEFT_PROBER"] = ContactReady             ;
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

		case 2 :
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

		case 3 :
			if( true == Data->CheckTimeOut() )
			{
				String Edge = "";
				if( HWEngine->EdgeGet("FRONT_LEFT_PROBER",3) == true )
				{
					Edge = "True";
				}
				else Edge = "False";

				LogEqp->AddLog("[ERR] FL prober contact timeout.(" + sTOut + " sec)");
				LogEqp->AddLog("[ERR] FL prober contact timeout.( Pin Pos : " + FloatToStr(HWEngine->ReadLP["FRONT_LEFT_PROBER"]) +
																" Pin Edge State : " + Edge + " )" );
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

void _fastcall _AutoLinear::FCContact(_JobData *Data)
{
	String LogMsg = "";
	String Code = "";

	float Speed = 0;
	float ContactReady = 0;
	float CurrentPos = 0;
	float CotnactSpeed =  0;

	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
	HeadBlow = UpperCase(HeadBlow);

	if (AutoStage->CheckMoveSafe(Code) == false)
	{
		Data->Alarm(Code);
		LogEqp->AddLog("[CHECK] FL Probe Card Contact Check..NG") ;
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FC prober contact ------");

//			if( HCSeq[FC_HEAD]->MODE == RUN_NONE || HCSeq[FR_HEAD]->MODE == RUN_NONE)
//			{
//				if (HeadBlow == "TRUE")
//				{
//					LogEqp->AddLog("[CMD] FC Head Air Blow On");
//					HWEngine->OnOff["FC_HEATING_SOL"] = ioOn;
//				}
//				else
//				{
//					LogEqp->AddLog("[CMD] FC Head Air Blow Off");
//					if(HWEngine->IOExist["FC_HEATING_SOL"] ) HWEngine->OnOff["FC_HEATING_SOL"] = ioOff;
//				}
//			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["FRONT_CENTER_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["FRONT_CENTER_PROBER"];

			HWEngine->Speed["FRONT_CENTER_PROBER"] = Speed  ;
			LogMsg.sprintf(L"Front center prober Move speed set : %f", Speed);
			LogEqp->AddLog(LogMsg);

			if (ContactReady > CurrentPos )
			{
				HWEngine->Move["FRONT_CENTER_PROBER"] = ContactReady             ;
				HWEngine->EdgeSet("FRONT_CENTER_PROBER", 3, true);
				LogMsg.sprintf(L"Front center prober move to contact ready : %f", ContactReady);
			}
			else
			{
				LogMsg.sprintf(L"Front center prober move to contact ready skip : %f", CurrentPos);
			}
			LogEqp->AddLog(LogMsg);

			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
			HWEngine->Speed["FRONT_CENTER_PROBER"] = CotnactSpeed;
			HWEngine->EdgeSet("FRONT_CENTER_PROBER", 3, true);

			LogMsg.sprintf(L"Front center prober Move speed set : %f", CotnactSpeed);
			LogEqp->AddLog(LogMsg);

			HWEngine->CMovePositive("FRONT_CENTER_PROBER");
			LogEqp->AddLog("Front center prober Move to positive");

			Data->Seq++;
		break;

		case 2 :
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			if( CheckFCContact() == false ) break;

			LogMsg.sprintf(L"Front center prober contact finished : %f", HWEngine->ReadLP["FRONT_CENTER_PROBER"]);
			LogEqp->AddLog(LogMsg);

			EtcData->Contact("Front center");
			TipCleaningData->CountInc("Front center contact");

			LogEqp->AddLog("[END] FC prober contact ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRContact(_JobData *Data)
{
	String LogMsg = "";
	String Code = "";

	float Speed = 0;
	float ContactReady = 0;
	float CurrentPos = 0;
	float CotnactSpeed =  0;

	String sTOut = TimeData->Value["TIMEOUT"]["Semi Pin Contact Time Out"]["Value"];
	double dTOut = StrToIntDef( Trim(sTOut), 5000 );

	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
	HeadBlow = UpperCase(HeadBlow);

//	if (AutoStage->CheckMoveSafe(Code) == false)
//	{
//		Data->Alarm(Code);
//		LogEqp->AddLog("[CHECK] FR Probe Card Contact Check..NG") ;
//		return;
//	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
    		if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

    		LogEqp->AddLog("[START] FR prober contact ------");
//
			if( HCSeq[FR_HEAD]->MODE == RUN_NONE || HCSeq[FL_HEAD]->MODE == RUN_NONE)
			{
				if (HeadBlow == "TRUE")
				{
					LogEqp->AddLog("[CMD] FR Head Air Blow On");
					HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOn;
				}
				else
				{
					LogEqp->AddLog("[CMD] FR Head Air Blow Off");
					if(HWEngine->IOExist["FRONT_PIN_BLOW"] )  HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOff;
				}
			}

//			JobDataList->Start("FRTipMotorDefault");

			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_RIGHT_PUSHPULL"] == true ) break;

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["FRONT_RIGHT_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["FRONT_RIGHT_PROBER"];

    		HWEngine->Speed["FRONT_RIGHT_PROBER"] = Speed  ;

    		LogMsg.sprintf(L"Front right prober Move speed set : %f", Speed);
			LogEqp->AddLog(LogMsg);

    		if (ContactReady > CurrentPos )
			{
				HWEngine->Move["FRONT_RIGHT_PROBER"] = ContactReady             ;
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

		case 2 :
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

		case 3 :
			if( true == Data->CheckTimeOut() )
			{
				String Edge = "";
				if( HWEngine->EdgeGet("FRONT_RIGHT_PROBER",3) == true )
				{
					Edge = "True";
				}
				else Edge = "False";

				LogEqp->AddLog("[ERR] FR prober contact timeout.(" + sTOut + " sec)");
				LogEqp->AddLog("[ERR] FR prober contact timeout.( Pin Pos " + FloatToStr(HWEngine->ReadLP["FRONT_RIGHT_PROBER"]) +
																" Pin Edge State : " + Edge + " )" );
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
	String Code = "";

	float Speed = 0;
	float ContactReady = 0;
	float CurrentPos = 0;
	float CotnactSpeed =  0;

	String sTOut = TimeData->Value["TIMEOUT"]["Semi Pin Contact Time Out"]["Value"];
	double dTOut = StrToIntDef( Trim(sTOut), 5000 );

	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
	HeadBlow = UpperCase(HeadBlow);

//	if (AutoStage->CheckMoveSafe(Code) == false)
//	{
//		Data->Alarm(Code);
//		LogEqp->AddLog("[CHECK] RL Probe Card Contact Check..NG") ;
//		return;
//	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

    		LogEqp->AddLog("[START] RL prober contact ------");

			if( HCSeq[RL_HEAD]->MODE == RUN_NONE || HCSeq[RR_HEAD]->MODE == RUN_NONE)
			{
				if (HeadBlow == "TRUE")
				{
			    	LogEqp->AddLog("[CMD] RL Head Air Blow On");
					HWEngine->OnOff["REAR_PIN_BLOW"] = ioOn;
			    }
			    else
				{
			    	LogEqp->AddLog("[CMD] RL Head Air Blow Off");
					if(HWEngine->IOExist["REAR_PIN_BLOW"] )  HWEngine->OnOff["REAR_PIN_BLOW"] = ioOff;
				}
			}

//			JobDataList->Start("RLTipMotorDefault");

			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_PUSHPULL"] == true ) break;

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["REAR_LEFT_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["REAR_LEFT_PROBER"];

			HWEngine->Speed["REAR_LEFT_PROBER"] = Speed  ;

    		LogMsg.sprintf(L"Rear left prober Move speed set : %f", Speed);
    		LogEqp->AddLog(LogMsg);

    		if (ContactReady > CurrentPos )
    		{
    			HWEngine->Move["REAR_LEFT_PROBER"] = ContactReady             ;
    			LogMsg.sprintf(L"Rear left prober move to contact ready : %f", ContactReady);
    		}
    		else
    		{
    			LogMsg.sprintf(L"Rear left prober move to contact ready skip : %f", CurrentPos);
    		}
    		LogEqp->AddLog(LogMsg);

    		Data->Seq++;
		break;

		case 2 :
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

		case 3 :
			if( true == Data->CheckTimeOut() )
			{
                String Edge = "";
				if( HWEngine->EdgeGet("REAR_LEFT_PROBER",3) == true )
				{
					Edge = "True";
				}
				else Edge = "False";

				LogEqp->AddLog("[ERR] RL prober contact timeout.(" + sTOut + " sec)");
				LogEqp->AddLog("[ERR] RL prober contact timeout.( Pin Pos " + FloatToStr(HWEngine->ReadLP["REAR_LEFT_PROBER"]) +
																" Pin Edge State : " + Edge + " )" );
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

void _fastcall _AutoLinear::RCContact(_JobData *Data)
{
	String LogMsg = "";
	String Code = "";

	float Speed = 0;
	float ContactReady = 0;
	float CurrentPos = 0;
	float CotnactSpeed =  0;

	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
	HeadBlow = UpperCase(HeadBlow);

	if (AutoStage->CheckMoveSafe(Code) == false)
	{
		Data->Alarm(Code);
		LogEqp->AddLog("[CHECK] RC Probe Card Contact Check..NG") ;
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RC prober contact ------");
//
//			if( HCSeq[RC_HEAD]->MODE == RUN_NONE )
//			{
//				if (HeadBlow == "TRUE")
//				{
//					LogEqp->AddLog("[CMD] RC Head Air Blow On");
//					HWEngine->OnOff["RC_HEATING_SOL"] = ioOn;
//				}
//			    else
//				{
//					LogEqp->AddLog("[CMD] RC Head Air Blow Off");
//					if(HWEngine->IOExist["RC_HEATING_SOL"] )  HWEngine->OnOff["RC_HEATING_SOL"] = ioOff;
//				}
//			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["REAR_CENTER_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["REAR_CENTER_PROBER"];

			HWEngine->Speed["REAR_CENTER_PROBER"] = Speed  ;

			LogMsg.sprintf(L"Rear center prober Move speed set : %f", Speed);
    		LogEqp->AddLog(LogMsg);

    		if (ContactReady > CurrentPos )
    		{
				HWEngine->Move["REAR_CENTER_PROBER"] = ContactReady             ;
				LogMsg.sprintf(L"Rear center prober move to contact ready : %f", ContactReady);
    		}
    		else
    		{
				LogMsg.sprintf(L"Rear center prober move to contact ready skip : %f", CurrentPos);
    		}
    		LogEqp->AddLog(LogMsg);

    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
			HWEngine->Speed["REAR_CENTER_PROBER"] = CotnactSpeed;
			HWEngine->EdgeSet("REAR_CENTER_PROBER", 3, true);

			LogMsg.sprintf(L"Rear center prober Move speed set : %f", CotnactSpeed);
    		LogEqp->AddLog(LogMsg);

			HWEngine->CMovePositive("REAR_CENTER_PROBER");
			LogEqp->AddLog("Rear center prober Move to positive");

			Data->Seq++;
		break;

		case 2 :
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			if( CheckRCContact() == false ) break;

			LogMsg.sprintf(L"Rear center prober contact finished : %f", HWEngine->ReadLP["REAR_CENTER_PROBER"]);
    		LogEqp->AddLog(LogMsg);

			EtcData->Contact("Rear center");
			TipCleaningData->CountInc("Rear center contact");

			LogEqp->AddLog("[END] RC prober contact ------");
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRContact(_JobData *Data)
{
	String LogMsg = "";
	String Code = "";

	float Speed = 0;
	float ContactReady = 0;
	float CurrentPos = 0;
	float CotnactSpeed =  0;

	String sTOut = TimeData->Value["TIMEOUT"]["Semi Pin Contact Time Out"]["Value"];
	double dTOut = StrToIntDef( Trim(sTOut), 5000 );

	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
	HeadBlow = UpperCase(HeadBlow);

//	if (AutoStage->CheckMoveSafe(Code) == false)
//	{
//		Data->Alarm(Code);
//		LogEqp->AddLog("[CHECK] RR Probe Card Contact Check..NG") ;
//		return;
//	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

    		LogEqp->AddLog("[START] RR prober contact ------");

			if( HCSeq[RR_HEAD]->MODE == RUN_NONE || HCSeq[RL_HEAD]->MODE == RUN_NONE)
			{
				if (HeadBlow == "TRUE")
			    {
					LogEqp->AddLog("[CMD] RR Head Air Blow On");
					HWEngine->OnOff["REAR_PIN_BLOW"] = ioOn;
				}
			    else
				{
					LogEqp->AddLog("[CMD] RR Head Air Blow Off");
					if(HWEngine->IOExist["REAR_PIN_BLOW"] )  HWEngine->OnOff["REAR_PIN_BLOW"] = ioOff;
				}
			}

//			JobDataList->Start("RRTipMotorDefault");

			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_PUSHPULL"] == true ) break;

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			ContactReady = StrToFloat(PosData->Value["REAR_RIGHT_POS"]["Probe Card contact ready"]["Value"]);
			CurrentPos = HWEngine->ReadLP["REAR_RIGHT_PROBER"];

			HWEngine->Speed["REAR_RIGHT_PROBER"] = Speed  ;

    		LogMsg.sprintf(L"Rear right prober Move speed set : %f", Speed);
    		LogEqp->AddLog(LogMsg);

    		if (ContactReady > CurrentPos )
    		{
    			HWEngine->Move["REAR_RIGHT_PROBER"] = ContactReady             ;
    			LogMsg.sprintf(L"Rear right prober move to contact ready : %f", ContactReady);
    		}
    		else
    		{
    			LogMsg.sprintf(L"Rear right prober move to contact ready skip : %f", CurrentPos);
    		}
    		LogEqp->AddLog(LogMsg);

    		Data->Seq++;
		break;

		case 2 :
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

		case 3 :
			if( true == Data->CheckTimeOut() )
			{
				String Edge = "";
				if( HWEngine->EdgeGet("REAR_RIGHT_PROBER",3) == true )
				{
					Edge = "True";
				}
				else Edge = "False";

				LogEqp->AddLog("[ERR] RR prober contact timeout.(" + sTOut + " sec)");
				LogEqp->AddLog("[ERR] RR prober contact timeout.( Pin Pos " + FloatToStr(HWEngine->ReadLP["REAR_RIGHT_PROBER"]) +
																" Pin Edge State : " + Edge + " )" );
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

void _fastcall _AutoLinear::FCContactReady(_JobData *Data)
{
	String LogMsg = "";
	float Speed = 0.0;
	float Pos	= 0.0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FC prober contact ready ------");
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["FRONT_CENTER_POS"]["Probe Card contact ready"]["Value"]);

			HWEngine->Speed["FRONT_CENTER_PROBER"] = Speed;
			HWEngine->Move["FRONT_CENTER_PROBER"]  = Pos;
			LogEqp->AddLog("FC prober move to contact ready");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			LogMsg.sprintf(L"FC probe move to contact ready success : %f",HWEngine->ReadLP["FRONT_CENTER_PROBER"]);
			LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] FC prober contact ready ------");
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

void _fastcall _AutoLinear::RCContactReady(_JobData *Data)
{
	String LogMsg = "";
    float Speed = 0.0;
	float Pos	= 0.0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RC prober contact ready ------");
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["REAR_CENTER_POS"]["Probe Card contact ready"]["Value"]);

			HWEngine->Speed["REAR_CENTER_PROBER"] = Speed;
			HWEngine->Move["REAR_CENTER_PROBER"]  = Pos;
			LogEqp->AddLog("RC prober move to contact ready");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogMsg.sprintf(L"RC probe move to contact ready success : %f",HWEngine->ReadLP["REAR_CENTER_PROBER"]);
		    LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] RC prober contact ready ------");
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
				if( HWEngine->IOExist["FL_HEATING_SOL"] ) HWEngine->OnOff["FL_HEATING_SOL"] = ioOff;
			}
			//leejk 20220723 pinblow off
			HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOff;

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

void _fastcall _AutoLinear::FCReady(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Ready = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			if( HCSeq[FC_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["FC_HEATING_SOL"] ) HWEngine->OnOff["FC_HEATING_SOL"] = ioOff;
			}

			LogEqp->AddLog("[START] FC prober ready ------");

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Ready = StrToFloat(PosData->Value["FRONT_CENTER_POS"]["Probe card move safe"]["Value"]);

			LogMsg.sprintf(L"Front center prober Move speed set : %f", Speed);

			HWEngine->Speed["FRONT_CENTER_PROBER"] = Speed;
			HWEngine->Move["FRONT_CENTER_PROBER"]  = Ready;

			LogEqp->AddLog("Front center prober move to ready");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			LogMsg.sprintf(L"Front center probe move to ready success : %f",HWEngine->ReadLP["FRONT_CENTER_PROBER"]);
			LogEqp->AddLog(LogMsg);

			LogEqp->AddLog("[END] FC prober Ready ------");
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
				if( HWEngine->IOExist["FR_HEATING_SOL"] ) HWEngine->OnOff["FR_HEATING_SOL"] = ioOff;
			}
			//leejk 20220723 pinblow off
			HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOff;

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
				if( HWEngine->IOExist["RL_HEATING_SOL"] ) HWEngine->OnOff["RL_HEATING_SOL"] = ioOff;
			}
			  //leejk 20220723 pinblow off
			HWEngine->OnOff["REAR_PIN_BLOW"] = ioOff;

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

void _fastcall _AutoLinear::RCReady(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Ready = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RC prober ready ------");

			if( HCSeq[RC_HEAD]->MODE == RUN_NONE )
			{
				if( HWEngine->IOExist["RC_HEATING_SOL"] ) HWEngine->OnOff["RC_HEATING_SOL"] = ioOff;
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Ready = StrToFloat(PosData->Value["REAR_CENTER_POS"]["Probe card move safe"]["Value"]);

			LogMsg.sprintf(L"Rear center prober Move speed set : %f", Speed);

			HWEngine->Speed["REAR_CENTER_PROBER"] = Speed;
			HWEngine->Move["REAR_CENTER_PROBER"]  = Ready;

			LogEqp->AddLog("Rear center prober move to ready");
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogMsg.sprintf(L"Real center probe move to ready success : %f",HWEngine->ReadLP["REAR_CENTER_PROBER"]);
    		LogEqp->AddLog(LogMsg);

			LogEqp->AddLog("[END] RC prober Ready ------");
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
				if( HWEngine->IOExist["RR_HEATING_SOL"] ) HWEngine->OnOff["RR_HEATING_SOL"] = ioOff;
			}
              //leejk 20220723 pinblow off
			HWEngine->OnOff["REAR_PIN_BLOW"] = ioOff;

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
			//leejk 20220723 pinblow off
			HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOff;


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

void _fastcall _AutoLinear::FCSeparate(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Pos   = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FC prober separate ------");
			if( HCSeq[FC_HEAD]->MODE == RUN_NONE )
			{
				HWEngine->OnOff["FC_HEATING_SOL"] = ioOff;
			}
			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["FRONT_CENTER_POS"]["Probe card separate"]["Value"]);

			HWEngine->Speed["FRONT_CENTER_PROBER"] = Speed;
			HWEngine->Move["FRONT_CENTER_PROBER"]  = Pos;

			LogEqp->AddLog("Front center prober move to separate");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			LogMsg.sprintf(L"Front center probe move to separate success : %f",HWEngine->ReadLP["FRONT_CENTER_PROBER"]);
			LogEqp->AddLog(LogMsg);
			LogEqp->AddLog("[END] FC prober Separate ------");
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
			//leejk 20220723 pinblow off
//			if( HCSeq[FR_HEAD]->MODE == RUN_NONE )
//			{
				HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOff;
//			}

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
			//leejk 20220723 pinblow off
//			if( HCSeq[RL_HEAD]->MODE == RUN_NONE )
//			{
				HWEngine->OnOff["REAR_PIN_BLOW"] = ioOff;
//			}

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

void _fastcall _AutoLinear::RCSeparate(_JobData *Data)
{
	String LogMsg = "";

	float Speed = 0;
	float Pos   = 0;

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RC prober separate ------");

			if( HCSeq[RC_HEAD]->MODE == RUN_NONE )
			{
				HWEngine->OnOff["RC_HEATING_SOL"] = ioOff;
			}

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			Pos   = StrToFloat(PosData->Value["REAR_CENTER_POS"]["Probe card separate"]["Value"]);

			HWEngine->Speed["REAR_CENTER_PROBER"] = Speed;
			HWEngine->Move["REAR_CENTER_PROBER"]  = Pos;
			LogEqp->AddLog("Rear center prober move to separate");
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogMsg.sprintf(L"Rear center probe move to separate success : %f",HWEngine->ReadLP["REAR_CENTER_PROBER"]);
    		LogEqp->AddLog(LogMsg);
    		LogEqp->AddLog("[END] RC prober Separate ------");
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
			//leejk 20220723 pinblow off
//			if( HCSeq[RR_HEAD]->MODE == RUN_NONE )
//			{
				HWEngine->OnOff["REAR_PIN_BLOW"] = ioOff;
//			}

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

void _fastcall _AutoLinear::BuzzerTowerAlarm(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerWarning");
			JobDataList->Stop("BuzzerTowerIdle");
			JobDataList->Stop("BuzzerTowerRun");
			JobDataList->Stop("BuzzerTowerMaint");
			JobDataList->Stop("BuzzerTowerPause");

			HWEngine->OnOff["BUZZER_1"]     = ioOn;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]    = ioOn;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOn;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_RED"] = ioOff;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_RED"]    = ioOn;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOn;
			Data->SetDelay(500);
			Data->Seq = 2;
		break;
	}
}

//---------------------------------------------------------------------------
// JJangse 2019.05.23 : Warning Buzzer Modify
void _fastcall _AutoLinear::BuzzerTowerWarning(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerIdle");
			JobDataList->Stop("BuzzerTowerRun");
			JobDataList->Stop("BuzzerTowerMaint");
			JobDataList->Stop("BuzzerTowerPause");
			JobDataList->Stop("BuzzerTowerAlarm");

			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOn;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]    = ioOff;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOn;
			if( HWEngine->IOExist["TOWER2_RED"] 	== true ) HWEngine->OnOff["TOWER2_RED"]    = ioOff;
			if( HWEngine->IOExist["TOWER2_YELLOW"]  == true ) HWEngine->OnOff["TOWER2_YELLOW"] = ioOff;
			if( HWEngine->IOExist["TOWER2_GREEN"] 	== true ) HWEngine->OnOff["TOWER2_GREEN"]  = ioOn;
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
			if( HWEngine->IOExist["TOWER2_RED"] 	== true ) HWEngine->OnOff["TOWER2_RED"]    = ioOn;
			if( HWEngine->IOExist["TOWER2_GREEN"] 	== true ) HWEngine->OnOff["TOWER2_GREEN"]  = ioOff;
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_RED"]    = ioOff;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOn;
			if( HWEngine->IOExist["TOWER2_RED"] 	== true ) HWEngine->OnOff["TOWER2_RED"]   = ioOff;
			if( HWEngine->IOExist["TOWER2_GREEN"] 	== true ) HWEngine->OnOff["TOWER2_GREEN"] = ioOn;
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

			if( HWEngine->OnOff["TOWER_BLUE"] == ioOff ) HWEngine->OnOff["TOWER_BLUE"] = ioOn;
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

void _fastcall _AutoLinear::BuzzerTowerMaint(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Stop("BuzzerTowerAlarm");
			JobDataList->Stop("BuzzerTowerIdle");
			JobDataList->Stop("BuzzerTowerRun");
			JobDataList->Stop("BuzzerTowerPause");

			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]    = ioOn;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->OnOff["TOWER_RED"]    == ioOff) HWEngine->OnOff["TOWER_RED"]    = ioOn;
			if( HWEngine->OnOff["TOWER_YELLOW"] == ioOn ) HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			if( HWEngine->OnOff["TOWER_GREEN"]  == ioOn ) HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
			Data->Seq = 1;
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

			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]    = ioOff;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOn;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_GREEN"] = ioOn;
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_GREEN"] = ioOff;
			Data->SetDelay(500);
			Data->Seq = 2;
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

			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]    = ioOff;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOn;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->OnOff["TOWER_RED"]    == ioOn ) HWEngine->OnOff["TOWER_RED"]    = ioOff;
			if( HWEngine->OnOff["TOWER_YELLOW"] == ioOn ) HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			if( HWEngine->OnOff["TOWER_GREEN"]  == ioOff) HWEngine->OnOff["TOWER_GREEN"]  = ioOn;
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

			HWEngine->OnOff["BUZZER_1"]     = ioOff;
			HWEngine->OnOff["BUZZER_2"]     = ioOff;
			HWEngine->OnOff["BUZZER_3"]     = ioOff;

			HWEngine->OnOff["TOWER_RED"]    = ioOff;
			HWEngine->OnOff["TOWER_YELLOW"] = ioOn;
			HWEngine->OnOff["TOWER_GREEN"]  = ioOff;
			Data->Seq++;
		break;

		case 1 :
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->OnOff["TOWER_RED"] 	== ioOn ) HWEngine->OnOff["TOWER_RED"]    = ioOff;
			if( HWEngine->OnOff["TOWER_YELLOW"] == ioOff ) HWEngine->OnOff["TOWER_YELLOW"]    = ioOn;
			if( HWEngine->OnOff["TOWER_GREEN"] 	 == ioOn ) HWEngine->OnOff["TOWER_GREEN"]    = ioOff;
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
			HWEngine->OnOff["BUZZER_1"]     = ioOn;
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

			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER_BLUE"]   = ioOn;
			Data->SetDelay(500);
			Data->Inc();
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;

			HWEngine->OnOff["TOWER_YELLOW"] = ioOff;
			HWEngine->OnOff["TOWER_BLUE"]   = ioOff;

			Data->SetDelay(500);
			Data->Seq--;
		break;
    }
}

void _fastcall _AutoLinear::MoveLinearAll(_JobData *Data)
{
	String Code = "", Log = "";

	bool ret;

	String tmpVar = "";

	float Speed, AccTime, Speed2;

	Code = AmpAlarm();

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[MoveLinearAll][INTERLOCK] Robot Arm In Check NG");
	}

	if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[MoveLinearAll][INTERLOCK] Clamp Up Check NG");
	}

	if( AutoStage->CheckLiftDown(Code) == false )
	{
		LogEqp->AddLog("[MoveLinearAll][INTERLOCK] Lift Up Check NG");
	}

	if( PosData->Value["ETC"]["Door Event Enabled"]["Value"] == "TRUE" && CheckDoorOpen(Code) == false )
	{
		LogEqp->AddLog("[MoveLinearAll][INTERLOCK] Door Open");
	}

	if (Code != "")
	{
//		LogEqp->AddLog("[MoveLinearAll] AmpAlarm Occur!! (Code : " + Code + ")" );
		Data->Alarm(Code);
//		LinearPowerOff(); 	// JJangse 2018.06.28 : AmpFault Error
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Move linear--------")    ;
			LogEqp->AddLog("All probe card  up Start---------------");
			Data->SetTimeOut(60000);  //Add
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
			if( Data->CheckTimeOut() == true && !HWCommon->Simulation )
			{
				Data->Alarm("2270");
				LogTester->AddLog("Liear TimeOut Occur ");
				break;
			}

			if( IsMovingLinear() == true ) break;

			Speed  = StrToFloat(SpeedData->Value["LINEAR"]["Linear Move"]["Value"]);
			Speed2 = StrToFloat(SpeedData->Value["LINEAR"]["Linear Gantry Move"]["Value"]);
			LogEqp->AddLog("Speed : " + FloatToStr(Speed) + ", Speed2 : " + FloatToStr(Speed2) );

			HWEngine->Speed["FRONT_LEFT_HEAD"] 		= Speed;
			HWEngine->Speed["FRONT_RIGHT_HEAD"] 	= Speed;
			HWEngine->Speed["FRONT_GANTRY"] 		= Speed2;

			if( EqpType == Mode_4Head )
			{
				HWEngine->Speed["REAR_LEFT_HEAD"] 		= Speed;
				HWEngine->Speed["REAR_RIGHT_HEAD"] 		= Speed;
				HWEngine->Speed["REAR_GANTRY"] 			= Speed2;
			}
			else if( EqpType == Mode_6Head )
			{
				HWEngine->Speed["FRONT_CENTER_HEAD"] 	= Speed;
				HWEngine->Speed["REAR_LEFT_HEAD"] 		= Speed;
				HWEngine->Speed["REAR_CENTER_HEAD"] 	= Speed;
				HWEngine->Speed["REAR_RIGHT_HEAD"] 		= Speed;
				HWEngine->Speed["REAR_GANTRY"] 			= Speed2;
			}
			AccTime = StrToFloat(SpeedData->Value["LINEAR"]["Normal AccTime"]["Value"]);
			LogEqp->AddLog("AccTime : " + FloatToStr(AccTime) );

			HWEngine->AccTime["FRONT_LEFT_HEAD"] 	= AccTime;
			HWEngine->AccTime["FRONT_RIGHT_HEAD"] 	= AccTime;
			HWEngine->AccTime["FRONT_GANTRY"] 		= AccTime;

			if( EqpType == Mode_4Head )
			{
				HWEngine->AccTime["REAR_LEFT_HEAD"] 	= AccTime;
				HWEngine->AccTime["REAR_RIGHT_HEAD"] 	= AccTime;
				HWEngine->AccTime["REAR_GANTRY"] 		= AccTime;
			}
			else if( EqpType == Mode_6Head )
			{
				HWEngine->AccTime["FRONT_CENTER_HEAD"] 	= AccTime;
				HWEngine->AccTime["REAR_LEFT_HEAD"] 	= AccTime;
				HWEngine->AccTime["REAR_CENTER_HEAD"] 	= AccTime;
				HWEngine->AccTime["REAR_RIGHT_HEAD"] 	= AccTime;
				HWEngine->AccTime["REAR_GANTRY"] 		= AccTime;
			}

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

			if( EqpType == Mode_4Head )
			{
				HWEngine->Move["REAR_LEFT_HEAD"] 	= LinMovePos.RLX;
				HWEngine->Move["REAR_RIGHT_HEAD"] 	= LinMovePos.RRX;
				HWEngine->Move["REAR_GANTRY"] 		= LinMovePos.RY;
			}
			else if( EqpType == Mode_6Head )
			{
				HWEngine->Move["FRONT_CENTER_HEAD"] = LinMovePos.FCX;
				HWEngine->Move["REAR_LEFT_HEAD"] 	= LinMovePos.RLX;
				HWEngine->Move["REAR_CENTER_HEAD"] 	= LinMovePos.RCX;
				HWEngine->Move["REAR_RIGHT_HEAD"] 	= LinMovePos.RRX;
				HWEngine->Move["REAR_GANTRY"] 		= LinMovePos.RY;
			}
			LogEqp->AddLog("[CHECK]  Linear Move [Seq3]") ;
			Data->SetTimeOut(60000);  //Add
			Data->Seq++;
		break;

		case 4 :
			if( Data->CheckTimeOut() == true && !HWCommon->Simulation )
			{
				Data->Alarm("2270");
				LogTester->AddLog("Liear TimeOut Occur1 ");
				break;
			}

			if( HWEngine->IsMovingAll() == true ) break;
			LogEqp->AddLog("[CHECK]  Linear Move IsMovingAll Check OK [Seq4]") ;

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
				SaveMCCLog("X_FL_SAFE_CHECK","START");
				SaveMCCLog("X_FL_SAFE_CHECK","END");
			}

			if( EqpType == Mode_6Head )
			{
			    tmpVar = Data->Variable["FC"];
			    if( tmpVar == "LAVOID" || tmpVar == "AVOID2" )
			    {
			      ret = CheckFCHeadSafty();
			      if( ret == false )
			      {
			    	  Log += " /FC SAFE CHECK OFF";
			    	  Data->Stop();
			    	  Data->Alarm("2142");
			    	  return;
			      }
			    }
			    else if( tmpVar == "CAVOID" )
			    {
			    	float tmp = HWEngine->ReadLP["FRONT_CENTER_HEAD"];
			    	float tmp2= StrToFloatDef(PosData->Value["LINEAR_AVOID"]["Front" ]["CCenter"],0);

			    	if( fabs(tmp - tmp2) > 10 )
			    	{
			    		Log += " /FC SAFE CHECK OFF";
			    		Data->Stop();
			    		Data->Alarm("2142");
			    		return;
			    	}
			    }
			    else if( tmpVar == "RAVOID" )
				{
			    	float tmp = HWEngine->ReadLP["FRONT_CENTER_HEAD"];
			    	float tmp2= StrToFloatDef(PosData->Value["LINEAR_AVOID"]["Front" ]["RCenter"],0);

			    	if( fabs(tmp - tmp2) > 10 )
					{
			    		Log += " /FC SAFE CHECK OFF";
						Data->Stop();
			    		Data->Alarm("2142");
			    		return;
			    	}
				}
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
				SaveMCCLog("X_FR_SAFE_CHECK","START");
				SaveMCCLog("X_FR_SAFE_CHECK","END");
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
				SaveMCCLog("X_RL_SAFE_CHECK","START");
				SaveMCCLog("X_RL_SAFE_CHECK","END");
			}

			if( EqpType == Mode_6Head )
			{
			    tmpVar = Data->Variable["RC"];
			    if (tmpVar == "RAVOID" || tmpVar == "AVOID2" )
			    {
			      ret = CheckRCHeadSafty();
			      if ( ret == false)
			      {
			    	Log += "/RC SAFE CHCECK  OFF";
			    	Data->Stop();
			    	Data->Alarm("2143");
			    	return;
			      }
			    }
			    else if( tmpVar == "CAVOID" )
			    {
			    	float tmp = HWEngine->ReadLP["REAR_CENTER_HEAD"];
			    	float tmp2= StrToFloatDef(PosData->Value["LINEAR_AVOID"]["Rear" ]["CCenter"],0);

			    	if( fabs(tmp - tmp2) > 10 )
			    	{
			    		Log += " /RC SAFE CHECK OFF";
			    		Data->Stop();
			    		Data->Alarm("2143");
			    		return;
			    	}
			    }
			    else if( tmpVar == "LAVOID" )
				{
			    	float tmp = HWEngine->ReadLP["REAR_CENTER_HEAD"];
			    	float tmp2= StrToFloatDef(PosData->Value["LINEAR_AVOID"]["Rear"]["LCenter"],0);

			    	if( fabs(tmp - tmp2) > 10 )
			    	{
			    		Log += " /RC SAFE CHECK OFF";
			    		Data->Stop();
			    		Data->Alarm("2143");
			    		return;
			    	}
				}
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
				SaveMCCLog("X_RR_SAFE_CHECK","START");
				SaveMCCLog("X_RR_SAFE_CHECK","END");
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

void _fastcall _AutoLinear::FLTipMotorDefault(_JobData *Data)
{
	float FLPinMotorSpeed = 0;
	float FLPinMotorX     = 0;
	float FLPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] FL tip axis ready ");

			if( HWEngine->EdgeGet("FRONT_LEFT_PROBER" , 3) == true )
			{
				Data->Alarm("2060");
				break;
			}

			if (HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true) break;

			FLPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			FLPinMotorY 	= PosData->GetPosData("FRONT_LEFT_POS", "Prober pin position", "Value");

			if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
				{
					LogEqp->AddLog("[PROBE_CORR] Before FLPinMotorY = " + FormatFloat("0.0",FLPinMotorY));
					if( PinBlobMng->OnlyLog == false ) FLPinMotorY += PinBlobMng->FL_OFFSET.Y;
					LogEqp->AddLog("[PROBE_CORR] FL_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->FL_OFFSET.Y));
				}
			}

			HWEngine->Speed["FRONT_LEFT_PUSHPULL"] 	= FLPinMotorSpeed;
			HWEngine->Move["FRONT_LEFT_PUSHPULL"]  	= FLPinMotorY;

			LogEqp->AddLog("[CMD] FL tip axis Y move : " + FormatFloat("0.0", FLPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[END] FL tip axis ready");
		break;
	}
}
//---------------------------------------------------------------------------



void _fastcall _AutoLinear::FRTipMotorDefault(_JobData *Data)
{
	float FRPinMotorSpeed = 0;
	float FRPinMotorX     = 0;
	float FRPinMotorY     = 0;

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

			FRPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			FRPinMotorY 	= PosData->GetPosData("FRONT_RIGHT_POS", "Prober pin position", "Value");

			if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
				{
					LogEqp->AddLog("[PROBE_CORR] Before FRPinMotorY = " + FormatFloat("0.0",FRPinMotorY));
					if( PinBlobMng->OnlyLog == false ) FRPinMotorY += PinBlobMng->FR_OFFSET.Y;
					LogEqp->AddLog("[PROBE_CORR] FR_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->FR_OFFSET.Y));
				}
			}

			HWEngine->Speed["FRONT_RIGHT_PUSHPULL"]  = FRPinMotorSpeed;
			HWEngine->Move["FRONT_RIGHT_PUSHPULL"]   = FRPinMotorY;

			LogEqp->AddLog("[CMD] FR tip axis Y move : " + FormatFloat("0.0", FRPinMotorY));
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

void _fastcall _AutoLinear::RLTipMotorDefault(_JobData *Data)
{
	float RLPinMotorSpeed = 0;
	float RLPinMotorX     = 0;
	float RLPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] RL tip axis ready ");

			if( HWEngine->EdgeGet("REAR_LEFT_PROBER" , 3) == true )
			{
				Data->Alarm("2063");
				break;
			}
			if (HWEngine->IsMoving["REAR_LEFT_PUSHPULL"] == true) break;

			RLPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			RLPinMotorY 	= PosData->GetPosData("REAR_LEFT_POS", "Prober pin position", "Value");

			if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
				{
					LogEqp->AddLog("[PROBE_CORR] Before RLPinMotorY = " + FormatFloat("0.0",RLPinMotorY));
					if( PinBlobMng->OnlyLog == false ) RLPinMotorY += PinBlobMng->RL_OFFSET.Y;
					LogEqp->AddLog("[PROBE_CORR] RL_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->RL_OFFSET.Y));
				}
			}

			HWEngine->Speed["REAR_LEFT_PUSHPULL"] 	= RLPinMotorSpeed;
			HWEngine->Move["REAR_LEFT_PUSHPULL"]  	= RLPinMotorY;

			LogEqp->AddLog("[CMD] RL tip axis Y move : " + FormatFloat("0.0", RLPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_PUSHPULL"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[END] RL tip axis ready");
		break;
	}
}
//---------------------------------------------------------------------------


void _fastcall _AutoLinear::RRTipMotorDefault(_JobData *Data)
{
	float RRPinMotorSpeed = 0;
	float RRPinMotorX     = 0;
	float RRPinMotorY     = 0;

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

			RRPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			RRPinMotorY 	= PosData->GetPosData("REAR_RIGHT_POS", "Prober pin position", "Value");

			HWEngine->Speed["REAR_RIGHT_PUSHPULL"]  = RRPinMotorSpeed;
			HWEngine->Move["REAR_RIGHT_PUSHPULL"]   = RRPinMotorY;

			if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
			{
				if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
				{
					LogEqp->AddLog("[PROBE_CORR] Before RRPinMotorY = " + FormatFloat("0.0",RRPinMotorY));
					if( PinBlobMng->OnlyLog == false ) RRPinMotorY += PinBlobMng->RR_OFFSET.Y;
					LogEqp->AddLog("[PROBE_CORR] RR_OFFSET_Y = " + FormatFloat("0.0",PinBlobMng->RR_OFFSET.Y));
				}
			}

			LogEqp->AddLog("[CMD] RR tip axis Y move : " + FormatFloat("0.0", RRPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_PUSHPULL"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[END] RR tip axis ready");
		break;
	}
}
void _fastcall _AutoLinear::FLTipMotorAvoid(_JobData *Data)
{
	float FLPinMotorSpeed = 0;
	float FLPinMotorX     = 0;
	float FLPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] FL tip axis ready ");

			if( HWEngine->EdgeGet("FRONT_LEFT_PROBER" , 3) == true )
			{
				Data->Alarm("2060");
				break;
			}

			if (HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true) break;

			FLPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			FLPinMotorY 	= PosData->GetPosData("FRONT_LEFT_POS", "Prober pin avoid", "Value");

			HWEngine->Speed["FRONT_LEFT_PUSHPULL"] 	= FLPinMotorSpeed;
			HWEngine->Move["FRONT_LEFT_PUSHPULL"]  	= FLPinMotorY;

			LogEqp->AddLog("[CMD] FL tip axis Y move : " + FormatFloat("0.0", FLPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[END] FL tip axis avoid");
		break;
	}
}
//---------------------------------------------------------------------------



void _fastcall _AutoLinear::FRTipMotorAvoid(_JobData *Data)
{
	float FRPinMotorSpeed = 0;
	float FRPinMotorX     = 0;
	float FRPinMotorY     = 0;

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

			FRPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			FRPinMotorY 	= PosData->GetPosData("FRONT_RIGHT_POS", "Prober pin avoid", "Value");

			HWEngine->Speed["FRONT_RIGHT_PUSHPULL"]  = FRPinMotorSpeed;
			HWEngine->Move["FRONT_RIGHT_PUSHPULL"]   = FRPinMotorY;

			LogEqp->AddLog("[CMD] FR tip axis Y move : " + FormatFloat("0.0", FRPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_RIGHT_PUSHPULL"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[END] FR tip axis avoid");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RLTipMotorAvoid(_JobData *Data)
{
	float RLPinMotorSpeed = 0;
	float RLPinMotorX     = 0;
	float RLPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] RL tip axis ready ");

			if( HWEngine->EdgeGet("REAR_LEFT_PROBER" , 3) == true )
			{
				Data->Alarm("2063");
				break;
			}
			if (HWEngine->IsMoving["REAR_LEFT_PUSHPULL"] == true) break;

			RLPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			RLPinMotorY 	= PosData->GetPosData("REAR_LEFT_POS", "Prober pin avoid", "Value");

			HWEngine->Speed["REAR_LEFT_PUSHPULL"] 	= RLPinMotorSpeed;
			HWEngine->Move["REAR_LEFT_PUSHPULL"]  	= RLPinMotorY;

			LogEqp->AddLog("[CMD] RL tip axis Y move : " + FormatFloat("0.0", RLPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_PUSHPULL"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[END] RL tip axis avoid");
		break;
	}
}
//---------------------------------------------------------------------------


void _fastcall _AutoLinear::RRTipMotorAvoid(_JobData *Data)
{
	float RRPinMotorSpeed = 0;
	float RRPinMotorX     = 0;
	float RRPinMotorY     = 0;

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

			RRPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			RRPinMotorY 	= PosData->GetPosData("REAR_RIGHT_POS", "Prober pin avoid", "Value");

			HWEngine->Speed["REAR_RIGHT_PUSHPULL"]  = RRPinMotorSpeed;
			HWEngine->Move["REAR_RIGHT_PUSHPULL"]   = RRPinMotorY;

			LogEqp->AddLog("[CMD] RR tip axis Y move : " + FormatFloat("0.0", RRPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_PUSHPULL"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[END] RR tip axis avoid");
		break;
	}
}


void _fastcall _AutoLinear::FCTipMotorDefault(_JobData *Data)
{
	float FCPinMotorSpeed = 0;
	float FCPinMotorX     = 0;
	float FCPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] FC tip axis ready ");

			if( HWEngine->EdgeGet("FRONT_CENTER_PROBER" , 3) == true )
			{
				Data->Alarm("2061");
				break;
			}

			if (HWEngine->IsMoving["FRONT_CENTER_X"] == true) break;
			if (HWEngine->IsMoving["FRONT_CENTER_Y"] == true) break;

			FCPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			FCPinMotorX 	= PosData->GetPosData("FRONT_CENTER_POS", "Prober pin positionX", "Value");
			FCPinMotorY 	= PosData->GetPosData("FRONT_CENTER_POS", "Prober pin positionY", "Value");

			HWEngine->Speed["FRONT_CENTER_X"] 	= FCPinMotorSpeed;
			HWEngine->Speed["FRONT_CENTER_Y"] 	= FCPinMotorSpeed;
			HWEngine->Move["FRONT_CENTER_X"] 	= FCPinMotorX;
			HWEngine->Move["FRONT_CENTER_Y"]  	= FCPinMotorY;

			LogEqp->AddLog("[CMD] FC tip axis X move : " + FormatFloat("0.0", FCPinMotorX));
			LogEqp->AddLog("[CMD] FC tip axis Y move : " + FormatFloat("0.0", FCPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_CENTER_X"] == true) break;
			if (HWEngine->IsMoving["FRONT_CENTER_Y"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[END] FC tip axis ready");
		break;
	}
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// JJangse 2018.10.17 : Pin Avoid For Search
void _fastcall _AutoLinear::FLTipMotorPosMove(_JobData *Data)
{
	float FLPinMotorSpeed = 0;
	float FLPinMotorX     = 0;
	float FLPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoLinear][FLTipMotorPosMove] - Start");

			if( HWEngine->EdgeGet("FRONT_LEFT_PROBER" , 3) == true )
			{
				Data->Alarm("2060");
				break;
			}

//			if (HWEngine->IsMoving["FRONT_LEFT_X"] == true) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true) break;

			FLPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			FLPinMotorX 	= StrToFloatDef(Data->Variable["POSX"],0.0);
			FLPinMotorY 	= StrToFloatDef(Data->Variable["POSY"],0.0);

//			HWEngine->Speed["FRONT_LEFT_X"] 	= FLPinMotorSpeed;
			HWEngine->Speed["FRONT_LEFT_PUSHPULL"] 	= FLPinMotorSpeed;
//			HWEngine->Move["FRONT_LEFT_X"] 		= FLPinMotorX;
			HWEngine->Move["FRONT_LEFT_PUSHPULL"]  	= FLPinMotorY;

			LogEqp->AddLog("[_AutoLinear][FLTipMotorPosMove][CMD] FL tip axis X move : " + FormatFloat("0.0", FLPinMotorX));
			LogEqp->AddLog("[_AutoLinear][FLTipMotorPosMove][CMD] FL tip axis Y move : " + FormatFloat("0.0", FLPinMotorY));
			Data->Seq++;
		break;

		case 1 :
//			if (HWEngine->IsMoving["FRONT_LEFT_X"] == true) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PUSHPULL"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[_AutoLinear][FLTipMotorPosMove] - End");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FCTipMotorPosMove(_JobData *Data)
{
	float FCPinMotorSpeed = 0;
	float FCPinMotorX     = 0;
	float FCPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoLinear][FCTipMotorPosMove] - Start");

			if( HWEngine->EdgeGet("FRONT_CENTER_PROBER" , 3) == true )
			{
				Data->Alarm("2061");
				break;
			}

			if (HWEngine->IsMoving["FRONT_CENTER_X"] == true) break;
			if (HWEngine->IsMoving["FRONT_CENTER_Y"] == true) break;

			FCPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			FCPinMotorX 	= StrToFloatDef(Data->Variable["POSX"],0.0);
			FCPinMotorY 	= StrToFloatDef(Data->Variable["POSY"],0.0);

			HWEngine->Speed["FRONT_CENTER_X"] 	= FCPinMotorSpeed;
			HWEngine->Speed["FRONT_CENTER_Y"] 	= FCPinMotorSpeed;
			HWEngine->Move["FRONT_CENTER_X"] 	= FCPinMotorX;
			HWEngine->Move["FRONT_CENTER_Y"]  	= FCPinMotorY;

			LogEqp->AddLog("[_AutoLinear][FCTipMotorPosMove][CMD] FC tip axis X move : " + FormatFloat("0.0", FCPinMotorX));
			LogEqp->AddLog("[_AutoLinear][FCTipMotorPosMove][CMD] FC tip axis Y move : " + FormatFloat("0.0", FCPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_CENTER_X"] == true) break;
			if (HWEngine->IsMoving["FRONT_CENTER_Y"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[_AutoLinear][FCTipMotorPosMove] - End");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RCTipMotorDefault(_JobData *Data)
{
	float RCPinMotorSpeed = 0;
	float RCPinMotorX     = 0;
	float RCPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] RC tip axis ready ");

			if( HWEngine->EdgeGet("REAR_CENTER_PROBER" , 3) == true )
			{
				Data->Alarm("2064");
				break;
			}

			if (HWEngine->IsMoving["REAR_CENTER_X"] == true) break;
			if (HWEngine->IsMoving["REAR_CENTER_Y"] == true) break;

			RCPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			RCPinMotorX 	= PosData->GetPosData("REAR_CENTER_POS", "Prober pin positionX", "Value");
			RCPinMotorY 	= PosData->GetPosData("REAR_CENTER_POS", "Prober pin positionY", "Value");

			HWEngine->Speed["REAR_CENTER_X"] = RCPinMotorSpeed;
			HWEngine->Speed["REAR_CENTER_Y"] 	= RCPinMotorSpeed;
			HWEngine->Move["REAR_CENTER_X"] 	= RCPinMotorX;
			HWEngine->Move["REAR_CENTER_Y"]  	= RCPinMotorY;

			LogEqp->AddLog("[CMD] RC tip axis X move : " + FormatFloat("0.0", RCPinMotorX));
			LogEqp->AddLog("[CMD] RC tip axis Y move : " + FormatFloat("0.0", RCPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_CENTER_X"] == true) break;
			if (HWEngine->IsMoving["REAR_CENTER_Y"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[END] RC tip axis ready");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRTipMotorPosMove(_JobData *Data)
{
	float FRPinMotorSpeed = 0;
	float FRPinMotorX     = 0;
	float FRPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoLinear][FRTipMotorPosMove] - Start");

			if( HWEngine->EdgeGet("FRONT_RIGHT_PROBER" , 3) == true )
			{
				Data->Alarm("2062");
				break;
			}

			if (HWEngine->IsMoving["FRONT_RIGHT_X"] == true) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_Y"] == true) break;

			FRPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			FRPinMotorX 	= StrToFloatDef(Data->Variable["POSX"],0.0);
			FRPinMotorY 	= StrToFloatDef(Data->Variable["POSY"],0.0);

			HWEngine->Speed["FRONT_RIGHT_X"] 	= FRPinMotorSpeed;
			HWEngine->Speed["FRONT_RIGHT_Y"] 	= FRPinMotorSpeed;
			HWEngine->Move["FRONT_RIGHT_X"] 	= FRPinMotorX;
			HWEngine->Move["FRONT_RIGHT_Y"]  	= FRPinMotorY;

			LogEqp->AddLog("[_AutoLinear][FRTipMotorPosMove][CMD] FR tip axis X move : " + FormatFloat("0.0", FRPinMotorX));
			LogEqp->AddLog("[_AutoLinear][FRTipMotorPosMove][CMD] FR tip axis Y move : " + FormatFloat("0.0", FRPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_RIGHT_X"] == true) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_Y"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[_AutoLinear][FRTipMotorPosMove] - End");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RLTipMotorPosMove(_JobData *Data)
{
	float RLPinMotorSpeed = 0;
	float RLPinMotorX     = 0;
	float RLPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoLinear][RLTipMotorPosMove] - Start");

			if( HWEngine->EdgeGet("REAR_LEFT_PROBER" , 3) == true )
			{
				Data->Alarm("2063");
				break;
			}

			if (HWEngine->IsMoving["REAR_LEFT_X"] == true) break;
			if (HWEngine->IsMoving["REAR_LEFT_Y"] == true) break;

			RLPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			RLPinMotorX 	= StrToFloatDef(Data->Variable["POSX"],0.0);
			RLPinMotorY 	= StrToFloatDef(Data->Variable["POSY"],0.0);

			HWEngine->Speed["REAR_LEFT_X"] 	= RLPinMotorSpeed;
			HWEngine->Speed["REAR_LEFT_Y"] 	= RLPinMotorSpeed;
			HWEngine->Move["REAR_LEFT_X"] 	= RLPinMotorX;
			HWEngine->Move["REAR_LEFT_Y"]  	= RLPinMotorY;

			LogEqp->AddLog("[_AutoLinear][RLTipMotorPosMove][CMD] RL tip axis X move : " + FormatFloat("0.0", RLPinMotorX));
			LogEqp->AddLog("[_AutoLinear][RLTipMotorPosMove][CMD] RL tip axis Y move : " + FormatFloat("0.0", RLPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_X"] == true) break;
			if (HWEngine->IsMoving["REAR_LEFT_Y"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[_AutoLinear][RLTipMotorPosMove] - End");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RCTipMotorPosMove(_JobData *Data)
{
	float RCPinMotorSpeed = 0;
	float RCPinMotorX     = 0;
	float RCPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoLinear][RCTipMotorPosMove] - Start");

			if( HWEngine->EdgeGet("REAR_CENTER_PROBER" , 3) == true )
			{
				Data->Alarm("2064");
				break;
			}

			if (HWEngine->IsMoving["REAR_CENTER_X"] == true) break;
			if (HWEngine->IsMoving["REAR_CENTER_Y"] == true) break;

			RCPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			RCPinMotorX 	= StrToFloatDef(Data->Variable["POSX"],0.0);
			RCPinMotorY 	= StrToFloatDef(Data->Variable["POSY"],0.0);

			HWEngine->Speed["REAR_CENTER_X"] 	= RCPinMotorSpeed;
			HWEngine->Speed["REAR_CENTER_Y"] 	= RCPinMotorSpeed;
			HWEngine->Move["REAR_CENTER_X"] 	= RCPinMotorX;
			HWEngine->Move["REAR_CENTER_Y"]  	= RCPinMotorY;

			LogEqp->AddLog("[_AutoLinear][RCTipMotorPosMove][CMD] RC tip axis X move : " + FormatFloat("0.0", RCPinMotorX));
			LogEqp->AddLog("[_AutoLinear][RCTipMotorPosMove][CMD] RC tip axis Y move : " + FormatFloat("0.0", RCPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_CENTER_X"] == true) break;
			if (HWEngine->IsMoving["REAR_CENTER_Y"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[_AutoLinear][RCTipMotorPosMove] - End");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRTipMotorPosMove(_JobData *Data)
{
	float RRPinMotorSpeed = 0;
	float RRPinMotorX     = 0;
	float RRPinMotorY     = 0;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoLinear][RRTipMotorPosMove] - Start");

			if( HWEngine->EdgeGet("REAR_RIGHT_PROBER" , 3) == true )
			{
				Data->Alarm("2065");
				break;
			}

			if (HWEngine->IsMoving["REAR_RIGHT_X"] == true) break;
			if (HWEngine->IsMoving["REAR_RIGHT_Y"] == true) break;

			RRPinMotorSpeed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			RRPinMotorX 	= StrToFloatDef(Data->Variable["POSX"],0.0);
			RRPinMotorY 	= StrToFloatDef(Data->Variable["POSY"],0.0);

			HWEngine->Speed["REAR_RIGHT_X"] 	= RRPinMotorSpeed;
			HWEngine->Speed["REAR_RIGHT_Y"] 	= RRPinMotorSpeed;
			HWEngine->Move["REAR_RIGHT_X"] 		= RRPinMotorX;
			HWEngine->Move["REAR_RIGHT_Y"]  	= RRPinMotorY;

			LogEqp->AddLog("[_AutoLinear][RRTipMotorPosMove][CMD] RR tip axis X move : " + FormatFloat("0.0", RRPinMotorX));
			LogEqp->AddLog("[_AutoLinear][RRTipMotorPosMove][CMD] RR tip axis Y move : " + FormatFloat("0.0", RRPinMotorY));
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_X"] == true) break;
			if (HWEngine->IsMoving["REAR_RIGHT_Y"] == true) break;
			Data->Stop();
			LogEqp->AddLog("[_AutoLinear][RRTipMotorPosMove] - End");
		break;
	}
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

bool _AutoLinear::CheckEMGOn(String &Code)
{
	String AlarmCode = "";

	if( HWEngine->IOExist["TEMP_ALARM"] )
	{
		if( ioOff == HWEngine->OnOff["TEMP_ALARM"		] )	{	AlarmCode = "2110";		}
	}

	// GPS
	if( ioOff == HWEngine->OnOff["ODT_SIGNAL"		] )	{	AlarmCode = "2108";	}

	if( ioOff == HWEngine->OnOff["INDEX_ALARM"		] )	{	AlarmCode = "2130";	}
	if( ioOff == HWEngine->OnOff["DCP_DC24V"		] )	{	AlarmCode = "2125";	}

	//check leejk 20220407 delete gripSw
//	if( HWCommon->GripPass == false && HWEngine->OnOff["GRIP_DOOR"] == ioOn && door)
//	{
//		AlarmCode = "2100" ;
//	}

	// GN_ENG가 떨어질때는 DOOR_INTERLOCK 인터락도 같이 떨어진다.
	if( ioOff == HWEngine->OnOff["GN_EMG"] )
	{
		if ( ioOn  == HWEngine->OnOff["EMO_LEFT_LEFT"] 		)	{	AlarmCode = "2101";		}
		if ( ioOn  == HWEngine->OnOff["EMO_LEFT_RIGHT"] 		)	{	AlarmCode = "2102";		}

		if ( ioOn  == HWEngine->OnOff["EMO_FRONT_LEFT"] 		)	{	AlarmCode = "2100";		}
		if ( ioOn  == HWEngine->OnOff["EMO_FRONT_RIGHT"] 		)	{	AlarmCode = "2104";		}

		if ( ioOn  == HWEngine->OnOff["EMO_RIGHT_LEFT"] 		)	{	AlarmCode = "2106" ;	}
		if ( ioOn  == HWEngine->OnOff["EMO_RIGHT_RIGHT"] 		)	{	AlarmCode = "2105" ;	}

		if ( ioOn  == HWEngine->OnOff["EMO_OP_TABLE"] 		)	{	AlarmCode = "2107" ;	}

		if ( ioOn  == HWEngine->OnOff["EMO_INSIDE_FL"] 	)	{	AlarmCode = "2150" ;	}
		if ( ioOn  == HWEngine->OnOff["EMO_INSIDE_FR"] 	)	{	AlarmCode = "2151" ;	}
		if ( ioOn  == HWEngine->OnOff["EMO_INSIDE_L"] 	)	{	AlarmCode = "2152" ;	}
		if ( ioOn  == HWEngine->OnOff["EMO_INSIDE_R"] 	)	{	AlarmCode = "2153" ;	}
//		// Kevin 2015.10.07 Add : about GN_ENG
//		if( AlarmCode == "" )	{	AlarmCode = "2100";		}
	}
	else if( ioOff == HWEngine->OnOff["DOOR_INTERLOCK"] )     // DOOR_INTERLOCK 만 걸린경우
	{
	//t9
//		if ( ioOn  == HWEngine->OnOff["FR_DOOR"			] )	{	AlarmCode = "2111" ;	}
//		if ( ioOn  == HWEngine->OnOff["FL_DOOR"			] )	{	AlarmCode = "2112" ;	}
		if ( ioOn  == HWEngine->OnOff["DOOR_LOCK_FREE"	] )	{	AlarmCode = "2119" ;	}
//		if ( ioOn  == HWEngine->OnOff["LEFT_DOOR"		] ) {   AlarmCode = "2121" ;	}  //Shinbh 20200609	:	[add]Door Interlock Alarm
//		if ( ioOn  == HWEngine->OnOff["RIGHT_DOOR"		] ) {   AlarmCode = "2122" ;	}
//		if ( ioOn  == HWEngine->OnOff["FRONT_DOOR"		] ) {   AlarmCode = "2123" ;	}
	}

// JJangse tmp
//	if( ioOff  == HWEngine->OnOff["LOADER_EMO1"			] )	{	AlarmCode = "2109";	}
//	if( ioOff  == HWEngine->OnOff["LOADER_EMO2"			] )	{	AlarmCode = "2109";	}

	Code = AlarmCode;

	if (Code != "")
	{
		return true;
	}

	return false;
}
//---------------------------------------------------------------------------

void  _fastcall _AutoLinear::EMGCheck(_JobData *Data)
{
	String AlarmCode = "";

	switch( Data->Seq )
	{
		case 0 :
			ODTFlag = false;     // Kevin add 2014.11.12 : ODT time add( 순간정전시 반복 체크 시간 추가 )
			DCP_POWERFlag = false;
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

				if( AlarmCode == "2125" && DCP_POWERFlag == false ) //DCP_POWER_CHECK
				{
					DCP_POWERFlag = true;
					Data->SetTimeOut(30000);
					Data->Seq = 1;
					break;
				}

				RunData->RunData["RUN"]["INIT"] = "NONE";   // Kevin add : EQP Initialized Flag
				RunData->Save();

				JobDataList->StopBelowLevel(jbl5);
				PowerAllOff();
				HWEngine->AllStop();
//				JobDataList->AllStop();
				Data->Alarm(AlarmCode);
                JobDataList->Start("LinearReset");    //jeonjaehoon 20171115 : Linear amp Reset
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

void _AutoLinear::PowerAllOff()
{
	HWEngine->OnOff["LIN_POWER1"			] = ioOff;
	HWEngine->OnOff["LIN_POWER2"			] = ioOff;
	HWEngine->OnOff["LIN_POWER3"			] = ioOff;

	HWEngine->OnOff["LIN_MOTOR_POWER"		] = ioOff;
	HWEngine->OnOff["LIN_AMP1_CTRL_ON"		] = ioOff;


	HWEngine->OnOff["STEPPING_POWER"		] = ioOff;

	HWEngine->OnOff["INDEX_POWER"			] = ioOff;
	HWEngine->OnOff["INDEX_ENABLE"			] = ioOff;

	HWEngine->OnOff["LIFT_BRAKE_FREE"		] = ioOff;
	HWEngine->OnOff["LIFT_POWER"			] = ioOff;
	HWEngine->OnOff["LIFT_DISABLE"			] = ioOff;

	HWEngine->OnOff["STAGE_PUSH_ON"			] = ioOff;
	HWEngine->OnOff["STAGE_PULL_ON"			] = ioOff;

	HWEngine->OnOff["SHUTTER_OPEN"			] = ioOff;
	HWEngine->OnOff["SHUTTER_CLOSE"			] = ioOff;
	if( HWEngine->IOExist["TS_BOX_POWER"] == true )HWEngine->OnOff["TS_BOX_POWER"] = ioOff;//leejk add:tsbox
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::PowerOnInit(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			CIM_STATE.EQPSTATE = eqsInit; //leejk add:cim tm18
			JobDataList->Start("LinearReset");  //jeonjaehoon 20171115 : Linear amp Reset
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("LinearReset") != jbsNone )          break;        //jeonjaehoon 20171115 : Linear amp Reset
			LogEqp->AddLog("[START] Power On Init --------");
			SplashMsg = "";

			m_ResetCount = 0;

			// Kevin add 2014.11.19 : add IO Reset when PowerOnInit
			if( !HWCommon->Simulation ) HWEngine->IOOpen = true;

			SimulEvent->SetPowerSaftyIOOn();  // Kevin Simulation Mode
			SimulEvent->SetLoaderSaftyIOOn(); // Kevin Simulation Mode

			HWEngine->OnOff["SAFETY_RESET"] = ioOff;
			Data->SetTimeOut(1000);
			LogEqp->AddLog("[CMD] RESET OFF --------");
			SplashMsg = "RESET OFF";
			Data->Seq++;
		break;

		case 2 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["SAFETY_RESET"] = ioOn;
			Data->SetTimeOut(500);
			LogEqp->AddLog("[CMD] RESET ON --------");
			SplashMsg = "RESET ON";
			Data->Seq++;
		break;

		case 3 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["SAFETY_RESET"] = ioOff;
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

			HWEngine->OnOff["LIN_POWER1"] = ioOn;
			Data->SetTimeOut(1000);
			LogEqp->AddLog("[CMD] LIN POWER1 ON --------");
			SplashMsg = "LIN POWER1 ON";
			Data->Seq++;
		break;

		case 5 :
			if (Data->CheckTimeOut() == false) break;

			HWEngine->OnOff["LIN_POWER2"] = ioOn;
			Data->SetTimeOut(1000);
			LogEqp->AddLog("[CMD] LIN POWER2 ON --------");
			SplashMsg = "LIN POWER2 ON";
			Data->Seq++;
		break;

		case 6 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["LIN_POWER3"] = ioOn;
			Data->SetTimeOut(1000);
			LogEqp->AddLog("[CMD] LIN POWER3 ON --------");
			SplashMsg = "LIN POWER3 ON";
			Data->Seq++;
		break;

		case 7 :
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_POWER4"] = ioOn;
			Data->SetTimeOut(1000);
//			LogEqp->AddLog("[CMD] LIN POWER4 ON --------");
//			SplashMsg = "LIN POWER4 ON";
			Data->Seq++;
		break;

		case 8 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["LIN_MOTOR_POWER"] = ioOn;
			LogEqp->AddLog("[CMD] LIN_MOTOR_POWER ON --------");
			Data->SetTimeOut(2000);
			SplashMsg = "LIN_MOTOR_POWER ON";
//			HWEngine->OnOff["LIN_FL_GANTRY_POWER1"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FL GANTRY POWER1 OFF --------");
//			SplashMsg = "LIN FL GANTRY POWER1 OFF";
			Data->Seq++;
		break;

		case 9 :
			if (Data->CheckTimeOut() == false) break;
			Data->SetTimeOut(200);
//    		HWEngine->OnOff["LIN_FL_GANTRY_POWER2"] = ioOn;
//			Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN FL GANTRY POWER2 OFF --------");
//			SplashMsg = "LIN FL GANTRY POWER2 OFF";
			Data->Seq++;
		break;

		case 10 :
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_FR_GANTRY_POWER1"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR GANTRY POWER1 ON --------");
//			SplashMsg = "LIN FR GANTRY POWER1 ON";
			Data->Seq++;
		break;

		case 11 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_FR_GANTRY_POWER2"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR GANTRY POWER2 ON --------");
//			SplashMsg = "LIN FR GANTRY POWER2 ON";
			Data->Seq++;
		break;

		case 12 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_FL_HEAD_POWER"] = ioOn;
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
//			HWEngine->OnOff["LIN_FR_HEAD_POWER"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR HEAD POWER ON --------");
//			SplashMsg = "LIN FR HEAD POWER ON";
			Data->Seq++;
		break;

		case 15 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_RL_GANTRY_POWER1"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RL GANTRY POWER1 ON --------");
//			SplashMsg = "LIN RL GANTRY POWER1 ON";
			Data->Seq++;
		break;

		case 16 :
//			if (Data->CheckTimeOut() == false) break;
//    		HWEngine->OnOff["LIN_RL_GANTRY_POWER2"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RL GANTRY POWER2 ON --------");
//			SplashMsg = "LIN RL GANTRY POWER2 ON";
			Data->Seq++;
		break;

		case 17 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_RR_GANTRY_POWER1"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR GANTRY POWER1 ON --------");
//			SplashMsg = "LIN RR GANTRY POWER1 ON";

			//kog add 2019.4.26 : Head turn sol On
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["FL_PROBE_POSITION_0_SOL"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] FL PROBE POSITION 0 Sol ON --------");
//			SplashMsg = "FL PROBE POSITION 0 Sol ON";
			Data->Seq++;
		break;

		case 18 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_RR_GANTRY_POWER2"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR GANTRY POWER2 ON --------");
//			SplashMsg = "LIN RR GANTRY POWER2 ON";

			//kog add 2019.4.26 : Head turn sol On
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["FR_PROBE_POSITION_0_SOL"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] FR PROBE POSITION 0 Sol ON --------");
//			SplashMsg = "FR PROBE POSITION 0 Sol ON";
			Data->Seq++;
		break;

		case 19 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_RL_HEAD_POWER"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RL HEAD POWER ON --------");
//			SplashMsg = "LIN RL HEAD POWER ON";

			//kog add 2019.4.26 : Head turn sol On
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["RL_PROBE_POSITION_0_SOL"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] RL PROBE POSITION 0 Sol ON --------");
//			SplashMsg = "RL PROBE POSITION 0 Sol ON";
			Data->Seq++;
		break;

		case 20 :
			Data->Seq++;
		break;

		case 21 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_RR_HEAD_POWER"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR HEAD POWER ON --------");
//			SplashMsg = "LIN RR HEAD POWER ON";

			//kog add 2019.4.26 : Head turn sol On
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["RR_PROBE_POSITION_0_SOL"] = ioOn;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] RR PROBE POSITION 0 Sol ON --------");
//			SplashMsg = "RR PROBE POSITION 0 Sol ON";
			Data->Seq++;
		break;

		case 22 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["STEPPING_POWER"] = ioOn;
			//Data->SetTimeOut(100);
			Data->SetTimeOut(2000);  // Kevin : Power VaccineÀº Linear main power(LIN_POWER1~3) onµÚ 2~3ÃÊ ÈÄ ON ÇØ¾ßÇÑ´Ù.
			LogEqp->AddLog("[CMD] STEPPING POWER ON --------");
			SplashMsg = "STEPPING POWER ON";
			Data->Seq++;
		break;

		// Kevin : Power VaccineÀº Linear main power(LIN_POWER1~3) onµÚ 2~3ÃÊ ÈÄ ON ÇØ¾ßÇÑ´Ù.
		case 23 :
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["DCP_POWER"] = ioOn;
			//Data->SetTimeOut(300);
//			LogEqp->AddLog("[CMD] DCP POWER ON --------");
//			SplashMsg = "DCP POWER ON";
			if( HWEngine->IOExist["TS_BOX_POWER"] == true )HWEngine->OnOff["TS_BOX_POWER"] = ioOn;//leejk add:tsbox
			Data->SetTimeOut(300);
			LogEqp->AddLog("[CMD] TS BOX POWER ON --------");
			SplashMsg = "TS BOX POWER ON";
			Data->Seq++;
		break;

		case 24 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["INDEX_POWER"] = ioOn;
			HWEngine->OnOff["LIFT_POWER"] = ioOn;
			Data->SetTimeOut(1000);
			LogEqp->AddLog("[CMD] INDEX POWER ON --------");
			LogEqp->AddLog("[CMD] LIFT POWER ON --------");
			SplashMsg = "INDEX POWER ON";
			Data->Seq++;
		break;

		case 25 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["INDEX_BRAKE_FREE"] = ioOff;
			HWEngine->OnOff["LIFT_BRAKE_FREE"]  = ioOff;
			Data->SetTimeOut(50);
			LogEqp->AddLog("[CMD] INDEX BRAKE FREE OFF --------");
			LogEqp->AddLog("[CMD] LIFT BRAKE FREE OFF --------");
			SplashMsg = "INDEX BRAKE FREE OFF";
			Data->Seq++;
		break;

		case 26 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["INDEX_ENABLE"] = ioOff;
			HWEngine->OnOff["LIFT_DISABLE"] = ioOff;
			Data->SetTimeOut(50);
			LogEqp->AddLog("[CMD] INDEX ENABLE OFF --------");
			LogEqp->AddLog("[CMD] LIFT ENABLE OFF --------");
			SplashMsg = "INDEX ENABLE OFF";
			Data->Seq++;
		break;

		case 27 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["LIN_AMP1_CTRL_ON"] = ioOn;
			Data->SetTimeOut(300);
			LogEqp->AddLog("[CMD] LIN AMP1 CTRL ON --------");
			SplashMsg = "";
			Data->Seq++;
		break;

		case 28 :
//			if (Data->CheckTimeOut() == false) break;
//    		HWEngine->OnOff["LIN_AMP2_CTRL_ON"] = ioOn;
//    		Data->SetTimeOut(300);
//			LogEqp->AddLog("[CMD] LIN AMP2 CTRL ON --------");
//			SplashMsg = "";
			Data->Seq++;
		break;

		case 29 :
			if (Data->CheckTimeOut() == false) break;

			HWEngine->OnOff["EFU_POWER"] = ioOn;
			Data->SetTimeOut(100);
			LogEqp->AddLog("[CMD] EFU POWER ON --------");
			SplashMsg = "EFU POWER ON";
			Data->Seq++;
		break;

		case 30 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["LAMP_ON"] = ioOn;
			HWEngine->OnOff["ILLUMINATOR"] = ioOn;	// JJangse 2018.06.04 : P/G Exit - Illuminator On/Off
			Data->SetTimeOut(2000);
			LogEqp->AddLog("[CMD] LAMP, ILLUMINATOR ON --------");
			SplashMsg = "LAMP ON";
			Data->Seq++;
		break;

		case 31 :
			if (Data->CheckTimeOut() == false) break;

			LogEqp->AddLog("[END] Power On Init Finish--------");
			SplashMsg = "POWER ON INIT FINISH";

			JobDataList->Start("EMGCheck");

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
			JobDataList->Stop("EMGCheck"); // Kevin Add

			SimulEvent->SetPowerSaftyIOOff();   // Kevin Simulation Mode
			SimulEvent->SetLoaderSaftyIOOff();  // Kevin Simulation Mode
			LogEqp->AddLog("[START] Power Off Init --------");
			SplashMsg = "";
			HWEngine->OnOff["SAFETY_RESET"] = ioOff;
			Data->SetTimeOut(500);
			LogEqp->AddLog("[CMD] RESET OFF --------");
			SplashMsg = "RESET OFF";
			Data->Seq++;
		break;

		case 1 :
			if (Data->CheckTimeOut() == false) break;

			HWEngine->Command("^11");
			Data->SetTimeOut(500);
			SplashMsg = "Command ^K";
			Data->Seq++;
		break;

		case 2 :
			if (Data->CheckTimeOut() == false) break;

//			HWEngine->OnOff["DCP_POWER"] = ioOff;
//			Data->SetTimeOut(500);
//			LogEqp->AddLog("[CMD] DCP POWER OFF --------");
//			SplashMsg = "DCP POWER OFF";
			if( HWEngine->IOExist["TS_BOX_POWER"] == true )HWEngine->OnOff["TS_BOX_POWER"] = ioOff; //leejk add:tsbox
			Data->SetTimeOut(500);
			LogEqp->AddLog("[CMD] TS BOX POWER OFF --------");
			SplashMsg = "TS BOX POWER OFF";
			Data->Seq++;
		break;

		case 3 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["LIN_POWER1"] = ioOff;
    		Data->SetTimeOut(100);
    		LogEqp->AddLog("[CMD] LIN POWER1 OFF --------");
    		SplashMsg = "LIN POWER1 OFF";
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == false) break;
    		HWEngine->OnOff["LIN_POWER2"] = ioOff;
    		Data->SetTimeOut(100);
    		LogEqp->AddLog("[CMD] LIN POWER2 OFF --------");
    		SplashMsg = "LIN POWER2 OFF";
    		Data->Seq++;
		break;

		case 5 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["LIN_POWER3"] = ioOff;
			Data->SetTimeOut(100);
			LogEqp->AddLog("[CMD] LIN POWER3 OFF --------");
			SplashMsg = "LIN POWER3 OFF";
			Data->Seq++;
		break;

		case 6 :
			if (Data->CheckTimeOut() == false) break;
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["LIN_MOTOR_POWER"] = ioOff;
			Data->SetTimeOut(100);
			LogEqp->AddLog("[CMD] LIN_MOTOR_POWER OFF --------");
			SplashMsg = "LIN_MOTOR_POWER OFF";
			Data->Seq++;
//			HWEngine->OnOff["LIN_POWER4"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN POWER4 OFF --------");
//			SplashMsg = "LIN POWER4 OFF";
//			Data->Seq++;
		break;

		case 7 :
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_FL_GANTRY_POWER1"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FL GANTRY POWER1 OFF --------");
//			SplashMsg = "LIN FL GANTRY POWER1 OFF";
    		Data->Seq++;
		break;

		case 8 :
//			if (Data->CheckTimeOut() == false) break;
//    		HWEngine->OnOff["LIN_FL_GANTRY_POWER2"] = ioOff;
//    		Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN FL GANTRY POWER2 OFF --------");
//    		SplashMsg = "LIN FL GANTRY POWER2 OFF";
    		Data->Seq++;
		break;

		case 9 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_FR_GANTRY_POWER1"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR GANTRY POWER1 OFF --------");
//			SplashMsg = "LIN FR GANTRY POWER1 OFF";
    		Data->Seq++;
		break;

		case 10 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_FR_GANTRY_POWER2"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR GANTRY POWER2 OFF --------");
//			SplashMsg = "LIN FR GANTRY POWER2 OFF";
    		Data->Seq++;
		break;

		case 11 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_FL_HEAD_POWER"] = ioOff;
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
//			HWEngine->OnOff["LIN_FR_HEAD_POWER"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN FR HEAD POWER OFF --------");
//			SplashMsg = "LIN FR HEAD POWER OFF";
    		Data->Seq++;
		break;

		case 14 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_RL_GANTRY_POWER1"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RL GANTRY POWER1 OFF --------");
//			SplashMsg = "LIN RL GANTRY POWER1 OFF";
			Data->Seq++;
		break;

		case 15 :
//			if (Data->CheckTimeOut() == false) break;
//    		HWEngine->OnOff["LIN_RL_GANTRY_POWER2"] = ioOff;
//    		Data->SetTimeOut(100);
//    		LogEqp->AddLog("[CMD] LIN RL GANTRY POWER2 OFF --------");
//    		SplashMsg = "LIN RL GANTRY POWER2 OFF";
    		Data->Seq++;
		break;

		case 16 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_RR_GANTRY_POWER1"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR GANTRY POWER1 OFF --------");
//			SplashMsg = "LIN RR GANTRY POWER1 OFF";
    		Data->Seq++;
		break;

		case 17 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_RR_GANTRY_POWER2"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR GANTRY POWER2 OFF --------");
//			SplashMsg = "LIN RR GANTRY POWER2 OFF";
    		Data->Seq++;
		break;

		case 18 :
//			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["LIN_RL_HEAD_POWER"] = ioOff;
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
//			HWEngine->OnOff["LIN_RR_HEAD_POWER"] = ioOff;
//			Data->SetTimeOut(100);
//			LogEqp->AddLog("[CMD] LIN RR HEAD POWER OFF --------");
//    		SplashMsg = "LIN RR HEAD POWER OFF";
    		Data->Seq++;
		break;

		case 21 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["STEPPING_POWER"] = ioOff;
    		Data->SetTimeOut(100);
    		LogEqp->AddLog("[CMD] STEPPING POWER OFF --------");
    		SplashMsg = "STEPPING POWER OFF";
    		Data->Seq++;
		break;

		case 22 :
			if (Data->CheckTimeOut() == false) break;
    		HWEngine->OnOff["LIN_AMP1_CTRL_ON"] = ioOff;
    		Data->SetTimeOut(300);
    		LogEqp->AddLog("[CMD] LIN AMP1 CTRL OFF --------");
    		SplashMsg = "LIN AMP1 CTRL OFF";
    		Data->Seq++;
		break;

		case 23 :
//			if (Data->CheckTimeOut() == false) break;
//    		HWEngine->OnOff["LIN_AMP2_CTRL_ON"] = ioOff;
//    		Data->SetTimeOut(300);
//    		LogEqp->AddLog("[CMD] LIN AMP2 CTRL OFF --------");
//    		SplashMsg = "LIN AMP2 CTRL OFF";
    		Data->Seq++;
		break;

		case 24 :
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["INDEX_BRAKE_FREE"] = ioOff;
			HWEngine->OnOff["LIFT_BRAKE_FREE"] = ioOff;
    		Data->SetTimeOut(50);
//			LogEqp->AddLog("[CMD] INDEX BRAKE FREE OFF --------");
			LogEqp->AddLog("[CMD] LIFT BRAKE FREE OFF --------");
    		SplashMsg = "INDEX BRAKE FREE OFF";
    		Data->Seq++;
		break;

		case 25 :
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["INDEX_POWER"] = ioOff;
			HWEngine->OnOff["LIFT_POWER"] = ioOff;
			Data->SetTimeOut(500);
//			LogEqp->AddLog("[CMD] INDEX POWER OFF --------");
			LogEqp->AddLog("[CMD] LIFT POWER OFF --------");
    		SplashMsg = "INDEX POWER OFF";
    		Data->Seq++;
		break;

		case 26 :
			if (Data->CheckTimeOut() == false) break;
//			HWEngine->OnOff["INDEX_ENABLE"] = ioOff;
			HWEngine->OnOff["LIFT_DISABLE"] = ioOff;
			Data->SetTimeOut(50);
//			LogEqp->AddLog("[CMD] INDEX ENABLE OFF --------");
			LogEqp->AddLog("[CMD] LIFT ENABLE OFF --------");
			SplashMsg = "INDEX ENABLE OFF";
			Data->Seq++;
		break;

		case 27 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["LAMP_ON"] = ioOff;
			HWEngine->OnOff["ILLUMINATOR"] = ioOff;	// JJangse 2018.06.04 : P/G Exit - Illuminator On/Off
    		Data->SetTimeOut(50);
			LogEqp->AddLog("[CMD] LAMP, ILLUMINATOR OFF --------");
    		SplashMsg = "LAMP OFF";
    		Data->Seq++;
		break;

		case 28 :
			if (Data->CheckTimeOut() == false) break;
			HWEngine->OnOff["EFU_POWER"] = ioOff;
			Data->SetTimeOut(100);
			LogEqp->AddLog("[CMD] EFU POWER OFF --------");
    		SplashMsg = "EFU POWER OFF";
    		Data->Seq++;
		break;

		case 29 :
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

//	if (HWEngine->IsHome("FRONT_LEFT_X") 	== false) return false;
	if (HWEngine->IsHome("FRONT_LEFT_PUSHPULL") 	== false) return false;
//	if (HWEngine->IsHome("FRONT_RIGHT_X") 	== false) return false;
	if (HWEngine->IsHome("FRONT_RIGHT_PUSHPULL") 	== false) return false;

	if( EqpType == Mode_4Head )
	{
//		if (HWEngine->IsHome("REAR_LEFT_X") 	== false) return false;
		if (HWEngine->IsHome("REAR_LEFT_PUSHPULL") 	== false) return false;
//		if (HWEngine->IsHome("REAR_RIGHT_X") 	== false) return false;
		if (HWEngine->IsHome("REAR_RIGHT_PUSHPULL") 	== false) return false;
	}
	else if( EqpType == Mode_6Head )
	{
//		if (HWEngine->IsHome("REAR_LEFT_X") 	== false) return false;
		if (HWEngine->IsHome("REAR_LEFT_PUSHPULL") 	== false) return false;
//		if (HWEngine->IsHome("REAR_RIGHT_X") 	== false) return false;
		if (HWEngine->IsHome("REAR_RIGHT_X") 	== false) return false;
//		if (HWEngine->IsHome("FRONT_CENTER_X") 	== false) return false;
		if (HWEngine->IsHome("FRONT_CENTER_PUSHPULL") 	== false) return false;
//		if (HWEngine->IsHome("REAR_CENTER_X") 	== false) return false;
		if (HWEngine->IsHome("REAR_CENTER_PUSHPULL") 	== false) return false;
	}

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

	if( EqpType == Mode_4Head )
	{
		if (HWEngine->IsHome("REAR_LEFT_HEAD"	) == false) return false;
		if (HWEngine->IsHome("REAR_RIGHT_HEAD"	) == false) return false;
		if (HWEngine->IsHome("REAR_GANTRY"		) == false) return false;
	}
	else if( EqpType == Mode_6Head )
	{
		if (HWEngine->IsHome("REAR_LEFT_HEAD"	) == false) return false;
		if (HWEngine->IsHome("REAR_RIGHT_HEAD"	) == false) return false;
		if (HWEngine->IsHome("REAR_GANTRY"		) == false) return false;
		if (HWEngine->IsHome("FRONT_CENTER_HEAD") == false) return false;
		if (HWEngine->IsHome("REAR_CENTER_HEAD"	) == false) return false;
	}

	return true;
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::GetLinearMovePos(_JobData *Data, _LinMovePos &Pos)
{
	float FLx, FRx, Fy;
	float RLx, RRx, Ry;
	float FCx, RCx;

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

	tmpVar = Data->Variable["FC"];
	if( tmpVar == "NONE" )
	{
		fc = HWEngine->ReadLP["FRONT_CENTER_HEAD"];
		FCx = fc;
		Log.sprintf(L"[CMD] FC don't move.");
	}
	else if( tmpVar == "LAVOID" )
	{
		fc = StrToFloat(PosData->Value["LINEAR_AVOID"]["Front" ]["LCenter"]);
		FCx = fc;
		Log.sprintf(L"[CMD] FC move to(Avoid or LimitN) : %10.2f", fc);
	}
	else if( tmpVar == "CAVOID" )
	{
		fc = StrToFloat(PosData->Value["LINEAR_AVOID"]["Front" ]["CCenter"]);
		FCx = fc;
		Log.sprintf(L"[CMD] FC move to(Avoid or LimitN) : %10.2f", fc);
	}
	else if( tmpVar == "RAVOID" )
	{
		fc = StrToFloat(PosData->Value["LINEAR_AVOID"]["Front" ]["RCenter"]);
		FCx = fc;
		Log.sprintf(L"[CMD] FC move to(Avoid or LimitN) : %10.2f", fc);
	}
	else if( tmpVar == "AVOID2" )
	{
		fc = StrToFloat(PosData->Value["LINEAR_AVOID2"]["Front" ]["Center"]);
		FCx = fc;
		Log.sprintf(L"[CMD] FC move to(Avoid2 or LimitN) : %10.2f", fc);
	}
	else if (tmpVar == "LIMITN")
	{
		fc = HWEngine->ReadLP["FRONT_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-center" ]["Value"]);
		FCx = fc;
		Log.sprintf(L"[CMD] FC move to LimitN : %10.2f", fc);
	}
	else if (tmpVar == "LIMITP")
	{
		fc = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front right-center" ]["Value"]);
		FCx = fc;
		Log.sprintf(L"[CMD] FC move to limitP : %10.2f", fc);
	}
	else
	{
		fc = StrToFloat(tmpVar );
		FCx = fc;
		Log.sprintf(L"[CMD] FC move to : %10.2f", fc);
	}
	LogEqp->AddLog(Log);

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

	tmpVar = Data->Variable["RC"];
	if( tmpVar == "NONE" )
	{
		rc = HWEngine->ReadLP["REAR_CENTER_HEAD"];
		RCx = rc;
		Log.sprintf(L"[CMD] RC don't move.");
	}
	else if( tmpVar == "LAVOID" )
	{
		rc = StrToFloat(PosData->Value["LINEAR_AVOID"]["Rear" ]["LCenter"]);
		RCx = rc;
		Log.sprintf(L"[CMD] RC move to Avoid : %10.2f", rc);
	}
	else if( tmpVar == "CAVOID" )
	{
		rc = StrToFloat(PosData->Value["LINEAR_AVOID"]["Rear" ]["CCenter"]);
		RCx = rc;
		Log.sprintf(L"[CMD] RC move to Avoid : %10.2f", rc);
	}
	else if( tmpVar == "RAVOID" )
	{
		rc = StrToFloat(PosData->Value["LINEAR_AVOID"]["Rear" ]["RCenter"]);
		RCx = rc;
		Log.sprintf(L"[CMD] RC move to Avoid : %10.2f", rc);
	}
	else if( tmpVar == "AVOID2" )
	{
		rc = StrToFloat(PosData->Value["LINEAR_AVOID2"]["Rear" ]["Center"]);
		RCx = rc;
		Log.sprintf(L"[CMD] RC move to Avoid : %10.2f", rc);
	}
	else if (tmpVar == "LIMITN")
	{
		rc = HWEngine->ReadLP["REAR_LEFT_HEAD"] + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-center" ]["Value"]);
		RCx = rc;
		Log.sprintf(L"[CMD] RC move to LimitN : %10.2f", rc);
	}
	else if (tmpVar == "LIMITP")
	{
		rc = HWEngine->ReadLP["REAR_RIGHT_HEAD"] - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear right-center" ]["Value"]);
		RCx = rc;
		Log.sprintf(L"[CMD] RC move to limitP : %10.2f", rc);
	}
	else
	{
		rc = StrToFloat(tmpVar );
		RCx = rc;
		Log.sprintf(L"[CMD] RC move to : %10.2f", rc);
	}
	LogEqp->AddLog(Log);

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

	if( EqpType == Mode_4Head )
	{
		Pos.RLX = RLx;
		Pos.RRX = RRx;
		Pos.RY  = Ry;
	}
	else if( EqpType == Mode_6Head )
	{
		Pos.RLX = RLx;
		Pos.RRX = RRx;
		Pos.RY  = Ry;
		Pos.FCX = FCx;
		Pos.RCX = RCx;
	}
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

//	if ( ChkTypeStr(Data->Variable["FC"]) != true || Data->Variable["FC"] != NONE )
//	{
//		Pos       = LinPos.FCX;
//		N_Pos     = LinPos.FLX + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front left-center"]["Value"]);
//		P_Pos	  = LinPos.FRX - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Front right-center"]["Value"]);
//
//		if (Pos < N_Pos )
//		{
//			String Log;
//			Log.sprintf(L"Front center position(%f) < front left (%f) ", Pos, N_Pos);
//			LogEqp->AddLog(Log) ;
//			Code = "2031";
//			return false;//Data->Variable["FC"] = N_Pos;
//		}
//		else if( Pos > P_Pos )
//		{
//			String Log;
//			Log.sprintf(L"Front center position(%f) > front right (%f) ", Pos, P_Pos);
//			LogEqp->AddLog(Log) ;
//			Code = "2031";
//			return false;//Data->Variable["FC"] = P_Pos;
//		}
//	}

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

//	if ( ChkTypeStr(Data->Variable["RC"]) != true || Data->Variable["RC"] != NONE )
//	{
//		Pos       = LinPos.RCX;
//		N_Pos     = LinPos.RLX + StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear left-center"]["Value"]);
//		P_Pos	  = LinPos.RRX - StrToFloat(PosData->Value["LINEAR_LIMIT"]["Rear right-center"]["Value"]);
//
//		if (Pos < N_Pos )
//		{
//			String Log;
//			Log.sprintf(L"Rear center position(%f) < Rear left position(%f) ", Pos, N_Pos);
//			LogEqp->AddLog(Log) ;
//			Code = "2035";
//			return false;//Data->Variable["RC"] = N_Pos;
//		}
//		else if( Pos > P_Pos )
//		{
//			String Log;
//			Log.sprintf(L"Rear center position(%f) > Rear right position(%f) ", Pos, P_Pos);
//			LogEqp->AddLog(Log) ;
//			Code = "2035";
//			return false;//Data->Variable["RC"] = P_Pos;
//		}
//	}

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
	String Code;
	String Cnt;
	String ppid = "";
	String sAngle = "";

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Semi Run ----------- ");

			RunData->RunData["RUN"]["MODE"] = "SEMI-AUTO";
			RunData->RunData["RUN"]["EXECUTE"] = "SEMI-AUTO";

			m_RepeatCnt = 0;
			PPID->InitGlassTegPos();

			CIM_STATE.e_Machine_Mode = mmNormal;	// JJangse 2018.12.03 : Transfer Modify (All Move & Not Contact)

			// JJangse 2018.06.18 : PPID Repeat Current Count
			Data->Variable["RepeatCurCnt"] = m_RepeatCnt;

			if( RunData->RunData["RUN"]["MMG_PPID"] == "" )	ppid = Data->Variable["PPID"];
			else											ppid = RunData->RunData["RUN"]["MMG_PPID"];

			ppid = ppid + ".xml";

			if( PPID->Open("PPID\\" + ppid ) == false )
			{
				Data->Alarm("6000");
				break;
			}

			PPID->LoadGlassTegPos();
			// Kevin add 2014.11.06 : Contact Resist test
//			if( ppid == "ContactResistTest.xml" )
//			{
//				Data->Seq = 8;
//				break;
//			}

//			Data->Seq = 10;
			Data->Seq = 8;
		break;

		case 8 :
			if ( JobDataList->GetState("GlassAlignType2") != jbsNone ) break;

			sDate	 = FormatDateTime("YYYYMMDD",Now());
			sTime	 = FormatDateTime("hhnnss"	,Now());
			sFilePath = RunData->RunData["GLASS"]["GLASSID"];//DMCIMComm->GlassData["H_PANELID_A"];
			sFilePath += "-" + sDate + sTime;

			JobDataList->Variable["MeasureRun"]["IMGFILEPATH"] 		= sFilePath;
			JobDataList->Variable["GlassAlignType2"]["IMGFILEPATH"] = sFilePath;

    		if (Data->Variable["ALIGN"] == "TRUE")
			{
            	String GlassType = "";

				JobDataList->Variable["GlassAlignType2"]["AlignRecipe"]
				=    PPID->GetAttribute("DATASECTION|GENERAL|BASIC" , "Align recipe", "Value");

				JobDataList->Variable["GlassAlignType2"]["IMGSAVE"]
				=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Align image save", "Value");

				JobDataList->Variable["GlassAlignType2"]["VISIONRECIPE"]
				=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe", "Value");

				if( PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Glass Type", "Value") == "1" ) 	   GlassType = "A";
				else if( PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Glass Type", "Value") == "2" ) GlassType = "B";
				else 													 									   GlassType = "A";

				JobDataList->Variable["GlassAlignType2"]["AlignType"] = GlassType;

				sAngle = PPID->GetAttribute("DATASECTION|GENERAL|BASIC" , "Head angle"    , "Value");
				if( sAngle == "0" )	{	JobDataList->Variable["GlassAlignType2"]["ANGLE"] = "0";	}
				else				{   JobDataList->Variable["GlassAlignType2"]["ANGLE"] = "90";	}

				AutoStage->PreAlignFinished = false;
				JobDataList->Start("GlassAlignType2");
    		}
			Data->Seq++;
		break;

		case 9 :
			if (JobDataList->GetState("GlassAlignType2") != jbsNone)   break;

			// 180509 Tester Communication Modify
			if ( JobDataList->GetState("TCPIP_TesterLST") != jbsNone ) break;
			if ( JobDataList->GetState("TesterLST") != jbsNone ) break;
//			if ( JobDataList->GetState("TesterINI") != jbsNone ) break;

			if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "FALSE" && RunData->RunData["RUN"]["MMG_PPID"] == "" && Data->Variable["Tester"] == "TRUE" )
			{
				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterLST");
				}
				else
				{
					JobDataList->Start("TesterLST");
				}
//				JobDataList->Start("TesterINI");
			}

			Data->Seq++;
		break;

		case 10 :
			if (JobDataList->GetState("TCPIP_TesterLST") != jbsNone)   break;
			if (JobDataList->GetState("TCPIP_TesterGST") != jbsNone)   break;
			if ( JobDataList->GetState("TesterLST") != jbsNone ) break;
			if ( JobDataList->GetState("TesterGST") != jbsNone ) break;
//			if (JobDataList->GetState("TesterINI") != jbsNone)   break;

			if( Data->Variable["Tester"] == "TRUE" )
			{
				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterGST");
				}
				else
				{
					JobDataList->Start("TesterGST");
				}
			}

			Data->Seq++;
		break;

		case 11 :
//			if (JobDataList->GetState("TesterLST") != jbsNone)   break;
//			if (JobDataList->GetState("TesterGST") != jbsNone)   break;
//
//			if( Data->Variable["Tester"] == "TRUE" )
//			{
//				JobDataList->Start("TesterGST");
//			}

			Data->Seq++;
		break;

		case 12 :
			if (JobDataList->GetState("TCPIP_TesterLST") != jbsNone)   break;
			if (JobDataList->GetState("TCPIP_TesterGST") != jbsNone)   break;
			if ( JobDataList->GetState("TesterLST") != jbsNone ) break;
			if ( JobDataList->GetState("TesterGST") != jbsNone ) break;

			if (JobDataList->GetState("MeasureRun") != jbsNone)   break;

//			sAngle = PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Head angle", "Value");
//			LogEqp->AddLog("HeadTurnType : " + sAngle);
//			JobDataList->Variable["MeasureRun"]["HeadTurn"] = sAngle;
			JobDataList->Variable["MeasureRun"]["Tester"] = Data->Variable["Tester"];
			JobDataList->Variable["MeasureRun"]["ContactSkip"] = Data->Variable["ContactSkip"];
			JobDataList->Start("MeasureRun");

            Data->Seq++;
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

//		case 10 :
//			if ( JobDataList->GetState("GlassAlignType2") != jbsNone ) break;
//
//			sDate	 = FormatDateTime("YYYYMMDD",Now());
//			sTime	 = FormatDateTime("hhnnss"	,Now());
//			sFilePath = DMCIMComm->GlassData["H_PANELID"];
//			sFilePath += "-" + sDate + sTime;
//
//			JobDataList->Variable["MeasureRun"]["IMGFILEPATH"] 		= sFilePath;
//			JobDataList->Variable["GlassAlignType2"]["IMGFILEPATH"] = sFilePath;
//
//    		if (Data->Variable["ALIGN"] == "TRUE")
//			{
//				JobDataList->Variable["GlassAlignType2"]["AlignRecipe"]
//				=    PPID->GetAttribute("DATASECTION|GENERAL|BASIC" , "Align recipe", "Value");
//
//    			JobDataList->Variable["GlassAlignType2"]["IMGSAVE"]
//    			=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Align image save", "Value");
//
//				JobDataList->Variable["GlassAlignType2"]["VISIONRECIPE"]
//				=    PPID->GetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe", "Value");
//
//				sAngle = PPID->GetAttribute("DATASECTION|GENERAL|BASIC" , "Head angle"    , "Value");
//				if( sAngle == "0" )	{	JobDataList->Variable["GlassAlignType2"]["ANGLE"] = "0";	}
//				else				{   JobDataList->Variable["GlassAlignType2"]["ANGLE"] = "90";	}
//
//				AutoStage->PreAlignFinished = false;
//				JobDataList->Start("GlassAlignType2");
//    		}
//			Data->Seq++;
//		break;
//
//		case 11 :
//			if (JobDataList->GetState("GlassAlignType2") != jbsNone)   break;
//
//			// 180509 Tester Communication Modify
////			if ( JobDataList->GetState("TCPIP_TesterINI_GST") != jbsNone ) break;
//			if ( JobDataList->GetState("TesterINI_GST") != jbsNone ) break;
//			if( RunData->RunData["RUN"]["CONTINUE_MEA"] == "FALSE" && RunData->RunData["RUN"]["MMG_PPID"] == "" && Data->Variable["Tester"] == "TRUE" )
//			{
////				JobDataList->Start("TCPIP_TesterINI_GST");
//				JobDataList->Start("TesterINI_GST");
//            }
//
//			Data->Seq++;
//		break;
//
//		case 12 :
////			if (JobDataList->GetState("TCPIP_TesterINI_GST") != jbsNone)   break;
//			if (JobDataList->GetState("TesterINI_GST") != jbsNone)   break;
//    		if (JobDataList->GetState("MeasureRun") != jbsNone)   break;
//
////			sAngle = PPID->GetAttribute("DATASECTION|GENERAL|BASIC", "Head angle", "Value");
////			LogEqp->AddLog("HeadTurnType : " + sAngle);
////			JobDataList->Variable["MeasureRun"]["HeadTurn"] = sAngle;
//			JobDataList->Variable["MeasureRun"]["Tester"] = Data->Variable["Tester"];
//			JobDataList->Variable["MeasureRun"]["ContactSkip"] = Data->Variable["ContactSkip"];
//			JobDataList->Start("MeasureRun");
//
//    		Data->Seq++;
//		break;

		case 13 :
			if (JobDataList->GetState("MeasureRun") != jbsNone)   break;
			if (JobDataList->GetState("TCPIP_TesterGED") != jbsNone)   break;
			if (JobDataList->GetState("TesterGED") != jbsNone)   break;

			if( RunData->RunData["RUN"]["MMG_PPID"] != "" )
			{
				Data->Seq = 0;
				break;
			}
			RunData->RunData["RUN"]["MMG_PPID"] = "";
			if( Data->Variable["Tester"] == "TRUE" )
			{
				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterGED");
				}
				else
				{
					JobDataList->Start("TesterGED");
				}
			}
    		Data->Seq++;
		break;

		case 14 :
			if (JobDataList->GetState("TCPIP_TesterGED") != jbsNone)   break;
			if (JobDataList->GetState("TesterGED") != jbsNone)   break;
			if (JobDataList->GetState("TCPIP_TesterLED") != jbsNone)   break;
			if (JobDataList->GetState("TesterLED") != jbsNone)   break;

			if (UpperCase(Data->Variable["REPEAT"]) == "TRUE")
			{
				Cnt = Data->Variable["RepeatCnt"];

				m_RepeatCnt++;

				// JJangse 2018.06.18 : PPID Repeat Current Count
				Data->Variable["RepeatCurCnt"] = m_RepeatCnt;
				LogEqp->AddLog("[SemiAutoRun] Repeat Count : " + Data->Variable["RepeatCurCnt"] );

				if( m_RepeatCnt < StrToIntDef(Cnt,0) )
				{
					// JJangse 2018.06.18 : PPID Repeat Current Count
					String Log;
					Log.sprintf(L"[CHECK] Repeate mode ON - Set(%d), Cur(%d)\n",StrToIntDef(Cnt,0),m_RepeatCnt);
					LogEqp->AddLog(Log);
					//LogEqp->AddLog("[CHECK] Repeate mode ON");
					//

    				Data->Seq = 10;
					break;
				}
			}

			// 180509 Tester Communication Modify
			if( Data->Variable["Tester"] == "TRUE" )
			{
				if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" )
				{
					JobDataList->Start("TCPIP_TesterLED");
				}
				else
				{
					JobDataList->Start("TesterLED");
				}
			}
			//-------------------------------------

    		Data->Seq = 20;
		break;

		case 20 :
			if (JobDataList->GetState("TCPIP_TesterLED") != jbsNone)   break;
			if (JobDataList->GetState("TesterLED") != jbsNone)   break;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";

			if( EqpType == Mode_4Head )
			{
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			}
			else if( EqpType == Mode_6Head )
			{
				JobDataList->Variable["MoveLinearAll"]["FC"] = "CAVOID";
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RC"] = "CAVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			}
			JobDataList->Start("MoveLinearAll");
			Data->Seq++;
		break;

		case 21 :
			if (JobDataList->GetState("MoveLinearAll") != jbsNone)   break;

	        RunData->RunData["RUN"]["MODE"]    = "NONE";
			RunData->RunData["RUN"]["EXECUTE"] = "NONE";
			RunData->RunData["RUN"]["MMG_PPID"] = "";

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
	float pos, flprober, fcprober, frprober, rlprober, rcprober, rrprober;

	Code = AmpAlarm();

	if (Code != "")
	{
		LogEqp->AddLog("[MoveLinearAllSubSite] AmpAlarm Occur!! (Code : " + Code + ")" );
		Data->Alarm(Code);
		LinearPowerOff(); 	// JJangse 2018.06.28 : AmpFault Error
		return;
	}

	if( PosData->Value["ETC"]["Door Event Enabled"]["Value"] == "TRUE" && CheckDoorOpen(Code) == false )
	{
		LogEqp->AddLog("[MoveLinearAllSubSite][INTERLOCK] Door Open");
		Data->Alarm("2038");
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] 	== true) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] 	== true) break;

			if( EqpType == Mode_4Head )
			{
				if (HWEngine->IsMoving["REAR_LEFT_PROBER"] 		== true) break;
				if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] 	== true) break;
			}
			else if( EqpType == Mode_6Head )
			{
				if (HWEngine->IsMoving["REAR_LEFT_PROBER"] 		== true) break;
				if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] 	== true) break;
				if (HWEngine->IsMoving["REAR_CENTER_PROBER"] 	== true) break;
				if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] 	== true) break;
			}

			LogEqp->AddLog("[START] Subsite Move linear--------")    ;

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

			tmp = PosData->Value["FRONT_LEFT_POS"]["Probe Card contact ready"]["Value"];
			flprober  = StrToFloatDef(tmp,0);

			tmp = PosData->Value["FRONT_RIGHT_POS"]["Probe Card contact ready"]["Value"];
			frprober  = StrToFloatDef(tmp,0);

			if( EqpType == Mode_4Head )
			{
				tmp = PosData->Value["REAR_LEFT_POS"]["Probe Card contact ready"]["Value"];
				rlprober  = StrToFloatDef(tmp,0);

				tmp =  PosData->Value["REAR_RIGHT_POS"]["Probe Card contact ready"]["Value"];
				rrprober  = StrToFloatDef(tmp,0);
			}
			else if( EqpType == Mode_6Head )
			{
				tmp = PosData->Value["REAR_LEFT_POS"]["Probe Card contact ready"]["Value"];
				rlprober  = StrToFloatDef(tmp,0);

				tmp =  PosData->Value["REAR_RIGHT_POS"]["Probe Card contact ready"]["Value"];
				rrprober  = StrToFloatDef(tmp,0);

				tmp = PosData->Value["FRONT_CENTER_POS"]["Probe Card contact ready"]["Value"];
			    fcprober  = StrToFloatDef(tmp,0);

			    tmp =  PosData->Value["REAR_CENTER_POS"]["Probe Card contact ready"]["Value"];
				rcprober  = StrToFloatDef(tmp,0);
			}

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

			if( EqpType == Mode_4Head )
			{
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
			}
			else if( EqpType == Mode_6Head )
			{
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

				pos = HWEngine->ReadLP["FRONT_CENTER_PROBER"];
			    if( fcprober - pos < -1 )
			    {
			    	HWEngine->Speed["FRONT_CENTER_PROBER"] 	= Speed  ;
			    	HWEngine->Move["FRONT_CENTER_PROBER"]   = fcprober;
				}

				pos = HWEngine->ReadLP["REAR_CENTER_PROBER"];
			    if( rcprober - pos < -1 )
			    {
			    	HWEngine->Speed["REAR_CENTER_PROBER"] 	= Speed  ;
			    	HWEngine->Move["REAR_CENTER_PROBER"]    = rcprober;
			    }
			}
			LogEqp->AddLog("All prober card up Start.");

    		Data->Seq++;
		break;

		case 1 :
			if( HWEngine->IsMoving["FRONT_LEFT_PROBER"]   == true ) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_PROBER"]  == true ) break;
			if( EqpType == Mode_4Head )
			{
				if( HWEngine->IsMoving["REAR_LEFT_PROBER"]    == true ) break;
				if( HWEngine->IsMoving["REAR_RIGHT_PROBER"]   == true ) break;
			}
			else if( EqpType == Mode_6Head )
			{
				if( HWEngine->IsMoving["REAR_LEFT_PROBER"]    == true ) break;
				if( HWEngine->IsMoving["REAR_RIGHT_PROBER"]   == true ) break;
				if( HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;
				if( HWEngine->IsMoving["REAR_CENTER_PROBER"]  == true ) break;
			}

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

			if( EqpType == Mode_4Head )
			{
				HWEngine->Speed["REAR_LEFT_HEAD"	] = Speed;
				HWEngine->Speed["REAR_RIGHT_HEAD"	] = Speed;
				HWEngine->Speed["REAR_GANTRY"		] = Speed2;
			}
			else if( EqpType == Mode_6Head )
			{
				HWEngine->Speed["REAR_LEFT_HEAD"	] = Speed;
				HWEngine->Speed["REAR_RIGHT_HEAD"	] = Speed;
				HWEngine->Speed["REAR_GANTRY"		] = Speed2;
				HWEngine->Speed["FRONT_CENTER_HEAD"]  = Speed;
				HWEngine->Speed["REAR_CENTER_HEAD"]   = Speed;
			}

			AccTime = StrToFloat(SpeedData->Value["LINEAR"]["SubSite AccTime"]["Value"]);

			HWEngine->AccTime["FRONT_LEFT_HEAD"	] = AccTime;
			HWEngine->AccTime["FRONT_RIGHT_HEAD"] = AccTime;
			HWEngine->AccTime["FRONT_GANTRY"	] = AccTime;

			if( EqpType == Mode_4Head )
			{
				HWEngine->AccTime["REAR_LEFT_HEAD"	] = AccTime;
				HWEngine->AccTime["REAR_RIGHT_HEAD"	] = AccTime;
				HWEngine->AccTime["REAR_GANTRY"		] = AccTime;
			}
			else if( EqpType == Mode_6Head )
			{
				HWEngine->AccTime["REAR_LEFT_HEAD"	]  = AccTime;
				HWEngine->AccTime["REAR_RIGHT_HEAD"	]  = AccTime;
				HWEngine->AccTime["REAR_GANTRY"		]  = AccTime;
				HWEngine->AccTime["FRONT_CENTER_HEAD"] = AccTime;
				HWEngine->AccTime["REAR_CENTER_HEAD"]  = AccTime;
			}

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
			if (HWEngine->IsMoving["FRONT_GANTRY"		] == true) break;
			if( EqpType == Mode_4Head )
			{
				if (HWEngine->IsMoving["REAR_LEFT_HEAD"		] == true) break;
				if (HWEngine->IsMoving["REAR_RIGHT_HEAD"	] == true) break;
				if (HWEngine->IsMoving["REAR_GANTRY"		] == true) break;
			}
			else if( EqpType == Mode_6Head )
			{
				if (HWEngine->IsMoving["REAR_LEFT_HEAD"		] == true) break;
				if (HWEngine->IsMoving["REAR_RIGHT_HEAD"	] == true) break;
				if (HWEngine->IsMoving["REAR_GANTRY"		] == true) break;
				if (HWEngine->IsMoving["FRONT_CENTER_HEAD"  ] == true) break;
				if (HWEngine->IsMoving["REAR_CENTER_HEAD"   ] == true) break;
			}

			tmpVar = Data->Variable["FL"];
			if( tmpVar == "NONE" ){}
			else HWEngine->Move["FRONT_LEFT_HEAD"] 		= LinMovePos.FLX;

			tmpVar = Data->Variable["FR"];
			if( tmpVar == "NONE" ){}
			else HWEngine->Move["FRONT_RIGHT_HEAD"] 	= LinMovePos.FRX;

			tmpVar = Data->Variable["FG"];
			if( tmpVar == "NONE" ){}
			else HWEngine->Move["FRONT_GANTRY"] 		= LinMovePos.FY;

			if( EqpType == Mode_4Head )
			{
			    tmpVar = Data->Variable["RL"];
			    if( tmpVar == "NONE" ){}
			    else HWEngine->Move["REAR_LEFT_HEAD"] 		= LinMovePos.RLX;

			    tmpVar = Data->Variable["RR"];
			    if( tmpVar == "NONE" ){}
			    else HWEngine->Move["REAR_RIGHT_HEAD"] 		= LinMovePos.RRX;

			    tmpVar = Data->Variable["RG"];
				if( tmpVar == "NONE" ){}
				else HWEngine->Move["REAR_GANTRY"] 			= LinMovePos.RY;
			}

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
//---------------------Normal---------------------------------------------------
				FG = HWEngine->ReadLP["FRONT_GANTRY"];

				s_StageNavi.Linear[0].x = HWEngine->ReadLP["FRONT_LEFT_HEAD"] - s_StageNavi.Stage_BaseX;
				s_StageNavi.Linear[0].y = FG 	  - s_StageNavi.Stage_BaseY;

				s_StageNavi.Linear[1].x = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - s_StageNavi.Stage_BaseX - s_StageNavi.FR_OffsetX;
				s_StageNavi.Linear[1].y = FG 		- s_StageNavi.Stage_BaseY - s_StageNavi.FR_OffsetY;

				RG = HWEngine->ReadLP["REAR_GANTRY"];

				s_StageNavi.Linear[2].x = HWEngine->ReadLP["REAR_LEFT_HEAD"] - s_StageNavi.Stage_BaseX - s_StageNavi.RL_OffsetX;
				s_StageNavi.Linear[2].y = RG 	   - s_StageNavi.Stage_BaseY - s_StageNavi.RL_OffsetY;


				s_StageNavi.Linear[3].x = HWEngine->ReadLP["REAR_RIGHT_HEAD"]   - s_StageNavi.Stage_BaseX - s_StageNavi.RR_OffsetX;
				s_StageNavi.Linear[3].y = RG 	   - s_StageNavi.Stage_BaseY - s_StageNavi.RR_OffsetY;

				s_StageNavi.Stage_Rotation = (HWEngine->ReadLP["STAGE_INDEX"] - StrToFloatDef(PosData->Value["STAGE_POS"]["Angle 0"]["Value"],0)) ;
//				Data->Seq++;
				Data->Seq = 0;
//--------------------HeadTurn------------------------------------------------------------------
/*
				FG = HWEngine->ReadLP["FRONT_GANTRY"];

				if( HWEngine->OnOff["FL_PROBE_POSITION_0"] == ioOn )
				{
					s_StageNavi.Linear[0].x = HWEngine->ReadLP["FRONT_LEFT_HEAD"] - s_StageNavi.Stage_BaseX;
					s_StageNavi.Linear[0].y = FG 	  - s_StageNavi.Stage_BaseY;
				}
				else
				{
					s_StageNavi.Linear[0].x = HWEngine->ReadLP["FRONT_LEFT_HEAD"] - s_StageNavi.Stage_BaseX_90;
					s_StageNavi.Linear[0].y = FG 	  - s_StageNavi.Stage_BaseY_90;
                }

				if( HWEngine->OnOff["FR_PROBE_POSITION_0"] == ioOn )
				{
					s_StageNavi.Linear[1].x = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - s_StageNavi.Stage_BaseX - s_StageNavi.FR_OffsetX;
					s_StageNavi.Linear[1].y = FG 		- s_StageNavi.Stage_BaseY - s_StageNavi.FR_OffsetY;
				}
				else
				{
					s_StageNavi.Linear[1].x = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - s_StageNavi.Stage_BaseX_90 - s_StageNavi.FR_OffsetX_90;
					s_StageNavi.Linear[1].y = FG 		- s_StageNavi.Stage_BaseY_90 - s_StageNavi.FR_OffsetY_90;
                }

				RG = HWEngine->ReadLP["REAR_GANTRY"];

				if( HWEngine->OnOff["RL_PROBE_POSITION_0"] == ioOn )
				{
					s_StageNavi.Linear[2].x = HWEngine->ReadLP["REAR_LEFT_HEAD"] - s_StageNavi.Stage_BaseX - s_StageNavi.RL_OffsetX;
					s_StageNavi.Linear[2].y = RG 	   - s_StageNavi.Stage_BaseY - s_StageNavi.RL_OffsetY;
				}
				else
				{
					s_StageNavi.Linear[2].x = HWEngine->ReadLP["REAR_LEFT_HEAD"] - s_StageNavi.Stage_BaseX_90 - s_StageNavi.RL_OffsetX_90;
					s_StageNavi.Linear[2].y = RG 	   - s_StageNavi.Stage_BaseY_90 - s_StageNavi.RL_OffsetY_90;
                }

				RG = HWEngine->ReadLP["REAR_GANTRY"];

				if( HWEngine->OnOff["RR_PROBE_POSITION_0"] == ioOn )
				{
					s_StageNavi.Linear[3].x = HWEngine->ReadLP["REAR_RIGHT_HEAD"]   - s_StageNavi.Stage_BaseX - s_StageNavi.RR_OffsetX;
					s_StageNavi.Linear[3].y = RG 	   - s_StageNavi.Stage_BaseY - s_StageNavi.RR_OffsetY;
				}
				else
				{
					s_StageNavi.Linear[3].x = HWEngine->ReadLP["REAR_RIGHT_HEAD"]   - s_StageNavi.Stage_BaseX_90 - s_StageNavi.RR_OffsetX_90;
					s_StageNavi.Linear[3].y = RG 	   - s_StageNavi.Stage_BaseY_90 - s_StageNavi.RR_OffsetY_90;
				}

//				s_StageNavi.Stage_Rotation = (HWEngine->ReadLP["STAGE_INDEX"] - StrToFloatDef(PosData->Value["STAGE_POS"]["Angle 0"]["Value"],0)) ;
				s_StageNavi.Stage_Rotation = 0 ;
//				Data->Seq++;
				Data->Seq = 0;
				*/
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
//	TStringList* lst = new TStringList;
	std::auto_ptr <TStringList > lst(new TStringList);

	WideString tmp;

	WideString Result;
	int HeadCnt = 0;
	if(EqpType == Mode_4Head) HeadCnt = 8;
	else if(EqpType == Mode_6Head) HeadCnt = 10;
	// open loop error check
	if (HWEngine->CK3MEnable)
	{
		tmp = "";//"Motor[1].ServoOut Motor[2].ServoOut Motor[3].ServoOut Motor[4].ServoOut Motor[5].ServoOut";
		for(int idx = 0; idx < HeadCnt; ++idx)
		{
			if(idx == 0) tmp = tmp + "Motor[" + IntToStr(idx+1) + "].ServoOut";
			else tmp = tmp + " Motor[" + IntToStr(idx+1) + "].ServoOut";
		}
		Result = HWEngine->Command(tmp);

		lst->Delimiter = '\n';
		lst->DelimitedText = Result;

		Result = "";
		for(int i = 0; i < lst->Count; i++ )
		{
			String strResult = lst->Strings[i];
			int Pos = strResult.Pos("=");
			if (Pos > 0)
			{
				LinFollow.Head[i] = StrToFloatDef(strResult.SubString(Pos + 1, strResult.Length() - Pos), 0);
			}
		}
	}
	else
	{
		tmp = "M168 M268 M368 M468 M568 M668 M768 M868";

		Result = HWEngine->Command(tmp);
		for(int i = 0; i < lst->Count; i++ )
		{
			LinFollow.Head[i] = StrToFloatDef(lst->Strings[i],0);
		}
	}

//	lst->Clear();
//	delete lst;
}
//---------------------------------------------------------------------------

bool _AutoLinear::CheckDoorOpen(String &Code)
{
	Code = "";

	// tmp Door
//	_IOOnOff ret1 = HWEngine->OnOff["LEFT_DOOR"];
//	_IOOnOff ret2 = HWEngine->OnOff["RIGHT_DOOR"];
	_IOOnOff ret3 = HWEngine->OnOff["FR_DOOR"];

//	if( ret1 == ioOn  )
//	{
//		Code = "2121";
//		return false;
//	}
//
//	if( ret2 == ioOn )
//	{
//		Code = "2122";
//		return false;
//	}

	if( ret3 == ioOn )
	{
		Code = "2123";
		return false;
	}

	return true;
}
//---------------------------------------------------------------------------

bool _AutoLinear::IsMovingLinear()
{
	if( EqpType == Mode_4Head )
	{
		if (HWEngine->IsMoving["FRONT_LEFT_HEAD"	] == true) return true;
	    if (HWEngine->IsMoving["FRONT_RIGHT_HEAD"	] == true) return true;
		if (HWEngine->IsMoving["FRONT_GANTRY"		] == true) return true;

		if (HWEngine->IsMoving["REAR_LEFT_HEAD"		] == true) return true;
		if (HWEngine->IsMoving["REAR_RIGHT_HEAD"	] == true) return true;
		if (HWEngine->IsMoving["REAR_GANTRY"		] == true) return true;
	}
	else if( EqpType == Mode_6Head )
	{
		if (HWEngine->IsMoving["FRONT_LEFT_HEAD"	] == true) return true;
		if (HWEngine->IsMoving["FRONT_CENTER_HEAD"	] == true) return true;
		if (HWEngine->IsMoving["FRONT_RIGHT_HEAD"	] == true) return true;
		if (HWEngine->IsMoving["FRONT_GANTRY"		] == true) return true;

		if (HWEngine->IsMoving["REAR_LEFT_HEAD"		] == true) return true;
		if (HWEngine->IsMoving["REAR_CENTER_HEAD"	] == true) return true;
		if (HWEngine->IsMoving["REAR_RIGHT_HEAD"	] == true) return true;
		if (HWEngine->IsMoving["REAR_GANTRY"		] == true) return true;
	}
	else
	{
		if (HWEngine->IsMoving["FRONT_LEFT_HEAD"	] == true) return true;
		if (HWEngine->IsMoving["FRONT_RIGHT_HEAD"	] == true) return true;
		if (HWEngine->IsMoving["FRONT_GANTRY"		] == true) return true;
    }

	return false;
}
//---------------------------------------------------------------------------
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



void _fastcall _AutoLinear::FLHeadAngleChange(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	sAngle = Data->Variable["ANGLE"];
	//check leejk 20220427 add interlock
	if( AutoStage->CheckLinearSafePos1(Code) == true)
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Linear SafetyPos Check NG");
	}
	else if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arm In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FLHeadAngleChange ------");

			JobDataList->Start("FLReady");
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("FLReady") != jbsNone ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FL Head Ready Complete.");

			if (HWEngine->EdgeGet("FRONT_LEFT_PROBER", 3) == true)
			{
				LogEqp->AddLog("FLReady--- Edge SensorON");
				Data->Alarm("2060");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			LogEqp->AddLog("sAngle - " + sAngle);

			if( sAngle == 0 )
			{
				HWEngine->OnOff["FL_PROBE_POSITION_0_SOL"]	= ioOn;
				HWEngine->OnOff["FL_PROBE_POSITION_90_SOL"]	= ioOff;
				LogEqp->AddLog("FL Head Angle Rotate - 0");
			}
			else
			{
				HWEngine->OnOff["FL_PROBE_POSITION_0_SOL"]	= ioOff;
				HWEngine->OnOff["FL_PROBE_POSITION_90_SOL"]	= ioOn;
				LogEqp->AddLog("FL Head Angle Rotate - 90");
			}
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(FL) Fail");
				Data->Alarm("4201");
				break;
			}

			if( sAngle == "0" )
			{
				if( HWEngine->OnOff["FL_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["FL_PROBE_POSITION_90"] != ioOff) break;
				LogEqp->AddLog("FL Head - sAngle=0 Rotate complete");
			}
			else
			{
				if( HWEngine->OnOff["FL_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["FL_PROBE_POSITION_90"] != ioOn) break;
				LogEqp->AddLog("FL Head - sAngle=90 Rotate complete");
			}

//			LogMsg.sprintf(L"FL probe move to contact ready success : %f",HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
//			LogEqp->AddLog(LogMsg);
			Data->Seq++;
		break;

		case 5 :
			if( sAngle == "0" )	{	JobDataList->Variable["FLHeadTurnReport"]["HEADTURN"] = "0";	}
			else                {	JobDataList->Variable["FLHeadTurnReport"]["HEADTURN"] = "1";	}

			JobDataList->Start("FLHeadTurnReport");
			Data->Seq++;
		break;

		case 6 :
			LogEqp->AddLog("[END] FLHeadAngleChange ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FCHeadAngleChange(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	sAngle = Data->Variable["ANGLE"];

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FCHeadAngleChange ------");

			JobDataList->Start("FCReady");
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("FCReady") != jbsNone ) break;
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FC Head Ready Complete.");

			if (HWEngine->EdgeGet("FRONT_CENTER_PROBER", 3) == true)
			{
				LogEqp->AddLog("FCReady--- Edge SensorON");
				Data->Alarm("2061");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			LogEqp->AddLog("sAngle - " + sAngle);

			if( sAngle == 0 )
			{
				HWEngine->OnOff["FC_PROBE_POSITION_0_SOL"]	= ioOn;
				HWEngine->OnOff["FC_PROBE_POSITION_90_SOL"]	= ioOff;
				LogEqp->AddLog("FC Head Angle Rotate - 0");
			}
			else
			{
				HWEngine->OnOff["FC_PROBE_POSITION_0_SOL"]	= ioOff;
				HWEngine->OnOff["FC_PROBE_POSITION_90_SOL"]	= ioOn;
				LogEqp->AddLog("FC Head Angle Rotate - 90");
			}
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(FC) Fail");
				Data->Alarm("4202");
				break;
			}

			if( sAngle == "0" )
			{
				if( HWEngine->OnOff["FC_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["FC_PROBE_POSITION_90"] != ioOff) break;
				LogEqp->AddLog("FC Head - sAngle=0 Rotate complete");
			}
			else
			{
				if( HWEngine->OnOff["FC_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["FC_PROBE_POSITION_90"] != ioOn) break;
				LogEqp->AddLog("FC Head - sAngle=90 Rotate complete");
			}

//			LogMsg.sprintf(L"FL probe move to contact ready success : %f",HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
//			LogEqp->AddLog(LogMsg);
			Data->Seq++;
		break;

		case 5 :
			if( sAngle == "0" )	{	JobDataList->Variable["FCHeadTurnReport"]["HEADTURN"] = "0";	}
			else                {	JobDataList->Variable["FCHeadTurnReport"]["HEADTURN"] = "1";	}

			JobDataList->Start("FCHeadTurnReport");
			Data->Seq++;
		break;

		case 6 :
			LogEqp->AddLog("[END] FCHeadAngleChange ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRHeadAngleChange(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	sAngle = Data->Variable["ANGLE"];

	if( AutoStage->CheckLinearSafePos1(Code) == true)
	{
		LogEqp->AddLog("[_AutoLinear][FRHeadAngleChange] Linear SafetyPos Check NG");
	}
	else if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FRHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FRHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FRHeadAngleChange ------");

			JobDataList->Start("FRReady");
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("FRReady") != jbsNone ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FR Head Ready Complete.");

			if (HWEngine->EdgeGet("FRONT_RIGHT_PROBER", 3) == true)
			{
				LogEqp->AddLog("FRReady--- Edge SensorON");
				Data->Alarm("2062");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			LogEqp->AddLog("sAngle - " + sAngle);

			if( sAngle == 0 )
			{
				HWEngine->OnOff["FR_PROBE_POSITION_0_SOL"]	= ioOn;
				HWEngine->OnOff["FR_PROBE_POSITION_90_SOL"]	= ioOff;
				LogEqp->AddLog("FR Head Angle Rotate - 0");
			}
			else
			{
				HWEngine->OnOff["FR_PROBE_POSITION_0_SOL"]	= ioOff;
				HWEngine->OnOff["FR_PROBE_POSITION_90_SOL"]	= ioOn;
				LogEqp->AddLog("FR Head Angle Rotate - 90");
			}
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );

			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(FR) Fail");
				Data->Alarm("4203");
				break;
			}

			if( sAngle == "0" )
			{
				if( HWEngine->OnOff["FR_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["FR_PROBE_POSITION_90"] != ioOff) break;
				LogEqp->AddLog("FR Head - sAngle=0 Rotate complete");
			}
			else
			{
				if( HWEngine->OnOff["FR_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["FR_PROBE_POSITION_90"] != ioOn) break;
				LogEqp->AddLog("FR Head - sAngle=90 Rotate complete");
			}

//			LogMsg.sprintf(L"FL probe move to contact ready success : %f",HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
//			LogEqp->AddLog(LogMsg);
			Data->Seq++;
		break;

		case 5 :
			if( sAngle == "0" )	{	JobDataList->Variable["FRHeadTurnReport"]["HEADTURN"] = "0";	}
			else                {	JobDataList->Variable["FRHeadTurnReport"]["HEADTURN"] = "1";	}

			JobDataList->Start("FRHeadTurnReport");
			Data->Seq++;
		break;

		case 6 :
			LogEqp->AddLog("[END] FRHeadAngleChange ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RLHeadAngleChange(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	sAngle = Data->Variable["ANGLE"];
	if( AutoStage->CheckLinearSafePos1(Code) == true)
	{
		LogEqp->AddLog("[_AutoLinear][RLHeadAngleChange] Linear SafetyPos Check NG");
	}
	else if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][RLHeadAngleChange] Robot Arm In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][RLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RLHeadAngleChange ------");

			JobDataList->Start("RLReady");
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("RLReady") != jbsNone ) break;
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RL Head Ready Complete.");

			if (HWEngine->EdgeGet("REAR_LEFT_PROBER", 3) == true)
			{
				LogEqp->AddLog("RLReady--- Edge SensorON");
				Data->Alarm("2063");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			LogEqp->AddLog("sAngle - " + sAngle);

			if( sAngle == 0 )
			{
				HWEngine->OnOff["RL_PROBE_POSITION_0_SOL"]	= ioOn;
				HWEngine->OnOff["RL_PROBE_POSITION_90_SOL"]	= ioOff;
				LogEqp->AddLog("RL Head Angle Rotate - 0");
			}
			else
			{
				HWEngine->OnOff["RL_PROBE_POSITION_0_SOL"]	= ioOff;
				HWEngine->OnOff["RL_PROBE_POSITION_90_SOL"]	= ioOn;
				LogEqp->AddLog("RL Head Angle Rotate - 90");
			}
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );

			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(RL) Fail");
				Data->Alarm("4204");
				break;
			}

			if( sAngle == "0" )
			{
				if( HWEngine->OnOff["RL_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RL_PROBE_POSITION_90"] != ioOff) break;
				LogEqp->AddLog("RL Head - sAngle=0 Rotate complete");
			}
			else
			{
				if( HWEngine->OnOff["RL_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["RL_PROBE_POSITION_90"] != ioOn) break;
				LogEqp->AddLog("RL Head - sAngle=90 Rotate complete");
			}

//			LogMsg.sprintf(L"FL probe move to contact ready success : %f",HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
//			LogEqp->AddLog(LogMsg);
			Data->Seq++;
		break;

		case 5 :
			if( sAngle == "0" )	{	JobDataList->Variable["RLHeadTurnReport"]["HEADTURN"] = "0";	}
			else                {	JobDataList->Variable["RLHeadTurnReport"]["HEADTURN"] = "1";	}

			JobDataList->Start("RLHeadTurnReport");
			Data->Seq++;
		break;

		case 6 :
			LogEqp->AddLog("[END] RLHeadAngleChange ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RCHeadAngleChange(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	sAngle = Data->Variable["ANGLE"];

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RCHeadAngleChange ------");

			JobDataList->Start("RCReady");
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("RCReady") != jbsNone ) break;
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RC Head Ready Complete.");

			if (HWEngine->EdgeGet("REAR_CENTER_PROBER", 3) == true)
			{
				LogEqp->AddLog("RCReady--- Edge SensorON");
				Data->Alarm("2064");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			LogEqp->AddLog("sAngle - " + sAngle);

			if( sAngle == 0 )
			{
				HWEngine->OnOff["RC_PROBE_POSITION_0_SOL"]	= ioOn;
				HWEngine->OnOff["RC_PROBE_POSITION_90_SOL"]	= ioOff;
				LogEqp->AddLog("RC Head Angle Rotate - 0");
			}
			else
			{
				HWEngine->OnOff["RC_PROBE_POSITION_0_SOL"]	= ioOff;
				HWEngine->OnOff["RC_PROBE_POSITION_90_SOL"]	= ioOn;
				LogEqp->AddLog("RC Head Angle Rotate - 90");
			}
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );

			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(RC) Fail");
				Data->Alarm("4205");
				break;
			}

			if( sAngle == "0" )
			{
				if( HWEngine->OnOff["RC_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RC_PROBE_POSITION_90"] != ioOff) break;
				LogEqp->AddLog("RC Head - sAngle=0 Rotate complete");
			}
			else
			{
				if( HWEngine->OnOff["RC_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["RC_PROBE_POSITION_90"] != ioOn) break;
				LogEqp->AddLog("RC Head - sAngle=90 Rotate complete");
			}

//			LogMsg.sprintf(L"FL probe move to contact ready success : %f",HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
//			LogEqp->AddLog(LogMsg);
			Data->Seq++;
		break;

		case 5 :
			if( sAngle == "0" )	{	JobDataList->Variable["RCHeadTurnReport"]["HEADTURN"] = "0";	}
			else                {	JobDataList->Variable["RCHeadTurnReport"]["HEADTURN"] = "1";	}

			JobDataList->Start("RCHeadTurnReport");
			Data->Seq++;
		break;

		case 6 :
			LogEqp->AddLog("[END] RCHeadAngleChange ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRHeadAngleChange(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	sAngle = Data->Variable["ANGLE"];
	if( AutoStage->CheckLinearSafePos1(Code) == true)
	{
		LogEqp->AddLog("[_AutoLinear][RRHeadAngleChange] Linear SafetyPos Check NG");
	}
	else if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][RRHeadAngleChange] Robot Arm In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][RRHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RRHeadAngleChange ------");

			JobDataList->Start("RRReady");
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("RRReady") != jbsNone ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RR Head Ready Complete.");

			if (HWEngine->EdgeGet("REAR_RIGHT_PROBER", 3) == true)
			{
				LogEqp->AddLog("RRReady--- Edge SensorON");
				Data->Alarm("2065");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			LogEqp->AddLog("sAngle - " + sAngle);

			if( sAngle == "0" )
			{
				HWEngine->OnOff["RR_PROBE_POSITION_0_SOL"]	= ioOn;
				HWEngine->OnOff["RR_PROBE_POSITION_90_SOL"]	= ioOff;
				LogEqp->AddLog("RR Head Angle Rotate - 0");
			}
			else
			{
				HWEngine->OnOff["RR_PROBE_POSITION_0_SOL"]	= ioOff;
				HWEngine->OnOff["RR_PROBE_POSITION_90_SOL"]	= ioOn;
				LogEqp->AddLog("RR Head Angle Rotate - 90");
			}
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );

			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(RR) Fail");
				Data->Alarm("4206");
				break;
			}

			if( sAngle == 0 )
			{
				if( HWEngine->OnOff["RR_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RR_PROBE_POSITION_90"] != ioOff) break;
				LogEqp->AddLog("RR Head - sAngle=0 Rotate complete");
			}
			else
			{
				if( HWEngine->OnOff["RR_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["RR_PROBE_POSITION_90"] != ioOn) break;
				LogEqp->AddLog("RR Head - sAngle=90 Rotate complete");
			}

//			LogMsg.sprintf(L"FL probe move to contact ready success : %f",HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
//			LogEqp->AddLog(LogMsg);
			Data->Seq++;
		break;

		case 5 :
			if( sAngle == "0" )	{	JobDataList->Variable["RRHeadTurnReport"]["HEADTURN"] = "0";	}
			else                {	JobDataList->Variable["RRHeadTurnReport"]["HEADTURN"] = "1";	}

			JobDataList->Start("RRHeadTurnReport");
			Data->Seq++;
		break;

		case 6 :
			LogEqp->AddLog("[END] RRHeadAngleChange ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::ALLHeadAngleChange(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	sAngle = Data->Variable["ANGLE"];

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] ALLHeadAngleChange ------START");

			JobDataList->Stop("FLHeadAngleChange");
			JobDataList->Stop("FRHeadAngleChange");

			if( EqpType == Mode_4Head )
			{
				JobDataList->Stop("RLHeadAngleChange");
				JobDataList->Stop("RRHeadAngleChange");
			}
			else if( EqpType == Mode_6Head )
			{
				JobDataList->Stop("RLHeadAngleChange");
				JobDataList->Stop("RRHeadAngleChange");
				JobDataList->Stop("FCHeadAngleChange");
				JobDataList->Stop("RCHeadAngleChange");
			}
			LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] All HeadAngleChange Job Stop ");

			Data->Seq++;
		break;

		case 1 :
			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;
			if( EqpType == Mode_4Head )
			{
				if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
				if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;
			}
			else if( EqpType == Mode_6Head )
			{
				if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
				if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;
				if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;
				if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;
			}

			JobDataList->Start("FLReady");
			JobDataList->Start("FRReady");

			if( EqpType == Mode_4Head )
			{
				JobDataList->Start("RLReady");
				JobDataList->Start("RRReady");
			}
			else if( EqpType == Mode_6Head )
			{
				JobDataList->Start("RLReady");
				JobDataList->Start("RRReady");
				JobDataList->Start("FCReady");
				JobDataList->Start("RCReady");
			}
			LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] Head Ready Positon Move Job Start ");

			Data->Seq++;
		break;

		case 2 :
			if( JobDataList->GetState("FLReady") != jbsNone ) break;
			if( JobDataList->GetState("FRReady") != jbsNone ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			if( EqpType == Mode_4Head )
			{
				if( JobDataList->GetState("RLReady") != jbsNone ) break;
				if( JobDataList->GetState("RRReady") != jbsNone ) break;
				if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
				if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;
			}
			else if( EqpType == Mode_6Head )
			{
				if( JobDataList->GetState("RLReady") != jbsNone ) break;
				if( JobDataList->GetState("RRReady") != jbsNone ) break;
				if( JobDataList->GetState("FCReady") != jbsNone ) break;
				if( JobDataList->GetState("RCReady") != jbsNone ) break;
				if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
				if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;
				if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;
				if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;
			}

			LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] Head Ready Positon Move Job Complete.");

			if (HWEngine->EdgeGet("FRONT_LEFT_PROBER", 3) == true)
			{
				LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] FLReady--- Edge SensorON (Alarm 2060)");
				Data->Alarm("2060");
				break;
			}
			if (HWEngine->EdgeGet("FRONT_RIGHT_PROBER", 3) == true)
			{
				LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] FRReady--- Edge SensorON (Alarm 2062)");
				Data->Alarm("2062");
				break;
			}

			if( EqpType == Mode_4Head )
			{
				if (HWEngine->EdgeGet("REAR_LEFT_PROBER", 3) == true)
				{
					LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] RLReady--- Edge SensorON (Alarm 2063)");
					Data->Alarm("2063");
					break;
				}
				if (HWEngine->EdgeGet("REAR_RIGHT_PROBER", 3) == true)
				{
					LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] RRReady--- Edge SensorON (Alarm 2065)");
					Data->Alarm("2065");
					break;
				}
			}
			else if( EqpType == Mode_6Head )
			{
				if (HWEngine->EdgeGet("REAR_LEFT_PROBER", 3) == true)
				{
					LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] RLReady--- Edge SensorON (Alarm 2063)");
					Data->Alarm("2063");
					break;
				}
				if (HWEngine->EdgeGet("REAR_RIGHT_PROBER", 3) == true)
				{
					LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] RRReady--- Edge SensorON (Alarm 2065)");
					Data->Alarm("2065");
					break;
				}
				if (HWEngine->EdgeGet("FRONT_CENTER_PROBER", 3) == true)
				{
					LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] FCReady--- Edge SensorON (Alarm 2061)");
					Data->Alarm("2061");
					break;
				}
				if (HWEngine->EdgeGet("REAR_CENTER_PROBER", 3) == true)
				{
					LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] RCReady--- Edge SensorON (Alarm 2064)");
					Data->Alarm("2064");
					break;
				}
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] sAngle - " + sAngle);

			if( sAngle == "0" )
			{
				HWEngine->OnOff["FL_PROBE_POSITION_0_SOL"]	= ioOn;
				HWEngine->OnOff["FL_PROBE_POSITION_90_SOL"]	= ioOff;
				HWEngine->OnOff["FR_PROBE_POSITION_0_SOL"]	= ioOn;
				HWEngine->OnOff["FR_PROBE_POSITION_90_SOL"]	= ioOff;

				if( EqpType == Mode_4Head )
				{
					HWEngine->OnOff["RL_PROBE_POSITION_0_SOL"]	= ioOn;
					HWEngine->OnOff["RL_PROBE_POSITION_90_SOL"]	= ioOff;
					HWEngine->OnOff["RR_PROBE_POSITION_0_SOL"]	= ioOn;
					HWEngine->OnOff["RR_PROBE_POSITION_90_SOL"]	= ioOff;
				}
				else if( EqpType == Mode_6Head )
				{
					HWEngine->OnOff["RL_PROBE_POSITION_0_SOL"]	= ioOn;
					HWEngine->OnOff["RL_PROBE_POSITION_90_SOL"]	= ioOff;
					HWEngine->OnOff["RR_PROBE_POSITION_0_SOL"]	= ioOn;
					HWEngine->OnOff["RR_PROBE_POSITION_90_SOL"]	= ioOff;
					HWEngine->OnOff["FC_PROBE_POSITION_0_SOL"]	= ioOn;
					HWEngine->OnOff["FC_PROBE_POSITION_90_SOL"]	= ioOff;
					HWEngine->OnOff["RC_PROBE_POSITION_0_SOL"]	= ioOn;
					HWEngine->OnOff["RC_PROBE_POSITION_90_SOL"]	= ioOff;
				}
				LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] All Head Angle Rotate - 0");
			}
			else
			{
				HWEngine->OnOff["FL_PROBE_POSITION_0_SOL"]	= ioOff;
				HWEngine->OnOff["FL_PROBE_POSITION_90_SOL"]	= ioOn;
				HWEngine->OnOff["FR_PROBE_POSITION_0_SOL"]	= ioOff;
				HWEngine->OnOff["FR_PROBE_POSITION_90_SOL"]	= ioOn;

				if( EqpType == Mode_4Head )
				{
					HWEngine->OnOff["RL_PROBE_POSITION_0_SOL"]	= ioOff;
					HWEngine->OnOff["RL_PROBE_POSITION_90_SOL"]	= ioOn;
					HWEngine->OnOff["RR_PROBE_POSITION_0_SOL"]	= ioOff;
					HWEngine->OnOff["RR_PROBE_POSITION_90_SOL"]	= ioOn;
				}
				else if( EqpType == Mode_6Head )
				{
					HWEngine->OnOff["RL_PROBE_POSITION_0_SOL"]	= ioOff;
					HWEngine->OnOff["RL_PROBE_POSITION_90_SOL"]	= ioOn;
					HWEngine->OnOff["RR_PROBE_POSITION_0_SOL"]	= ioOff;
					HWEngine->OnOff["RR_PROBE_POSITION_90_SOL"]	= ioOn;
					HWEngine->OnOff["FC_PROBE_POSITION_0_SOL"]	= ioOff;
					HWEngine->OnOff["FC_PROBE_POSITION_90_SOL"]	= ioOn;
					HWEngine->OnOff["RC_PROBE_POSITION_0_SOL"]	= ioOff;
					HWEngine->OnOff["RC_PROBE_POSITION_90_SOL"]	= ioOn;
				}
				LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] All Head Angle Rotate - 90");
			}
			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 4 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] TimeOut : " + IntToStr(TimeOut) );

			Data->Seq++;
		break;

		case 5 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] [TIMEOUT] Head Turn Fail");
				Data->Alarm("4204");
				break;
			}

			if( sAngle == 0 )
			{
				if( HWEngine->OnOff["FL_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["FL_PROBE_POSITION_90"] != ioOff) break;
				if( HWEngine->OnOff["FR_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["FR_PROBE_POSITION_90"] != ioOff) break;

				if( EqpType == Mode_4Head )
				{
					if( HWEngine->OnOff["RL_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RL_PROBE_POSITION_90"] != ioOff) break;
					if( HWEngine->OnOff["RR_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RR_PROBE_POSITION_90"] != ioOff) break;
				}
				else if( EqpType == Mode_6Head )
				{
					if( HWEngine->OnOff["RL_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RL_PROBE_POSITION_90"] != ioOff) break;
					if( HWEngine->OnOff["RR_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RR_PROBE_POSITION_90"] != ioOff) break;
					if( HWEngine->OnOff["FC_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["FC_PROBE_POSITION_90"] != ioOff) break;
					if( HWEngine->OnOff["RC_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RC_PROBE_POSITION_90"] != ioOff) break;
				}

				LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] All Head - sAngle=0 Rotate complete");
			}
			else
			{
				if( HWEngine->OnOff["FL_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["FL_PROBE_POSITION_90"] != ioOn) break;
				if( HWEngine->OnOff["FR_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["FR_PROBE_POSITION_90"] != ioOn) break;

				if( EqpType == Mode_4Head )
				{
					if( HWEngine->OnOff["RL_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["RL_PROBE_POSITION_90"] != ioOn) break;
					if( HWEngine->OnOff["RR_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["RR_PROBE_POSITION_90"] != ioOn) break;
				}
				else if( EqpType == Mode_6Head )
				{
					if( HWEngine->OnOff["RL_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["RL_PROBE_POSITION_90"] != ioOn) break;
					if( HWEngine->OnOff["RR_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["RR_PROBE_POSITION_90"] != ioOn) break;
					if( HWEngine->OnOff["FC_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["FC_PROBE_POSITION_90"] != ioOn) break;
					if( HWEngine->OnOff["RC_PROBE_POSITION_0"] != ioOff && HWEngine->OnOff["RC_PROBE_POSITION_90"] != ioOn) break;
				}

				LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] All Head - sAngle=90 Rotate complete");
			}
			JobDataList->Stop("HeadTurnAllReport");
			Data->Seq++;
		break;

		case 6 :
			// JJangse 2018.07.07 : Head Turn Vision
			if( sAngle == 0 )
			{
				JobDataList->Variable["HeadTurnAllReport"]["HEADTURN"] = "0";
				JobDataList->Start("HeadTurnAllReport");
				LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] All Head 0 HeadTurnAllReport Job Start");
			}
			else
			{
				JobDataList->Variable["HeadTurnAllReport"]["HEADTURN"] = "1";
				JobDataList->Start("HeadTurnAllReport");
				LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] All Head 90 HeadTurnAllReport Job Start");
			}
			Data->Seq++;
		break;

		case 7 :
			if( JobDataList->GetState("HeadTurnAllReport") != jbsNone ) break;	// JJangse 2018.07.07 : Head Turn Vision
			LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] All Head HeadTurnAllReport Job End");

			LogEqp->AddLog("[_AutoLinear][ALLHeadAngleChange] ALLHeadAngleChange ------END");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FLHeadAngleInit(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
//			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FLHeadAngleInit ------");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->EdgeGet("FRONT_LEFT_PROBER", 3) == true)
			{
				LogEqp->AddLog("FLReady--- Edge SensorON");
				Data->Alarm("2060");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			HWEngine->OnOff["FL_PROBE_POSITION_0_SOL"]	= ioOn;
			HWEngine->OnOff["FL_PROBE_POSITION_90_SOL"]	= ioOff;
			LogEqp->AddLog("FL Head Angle Rotate - 0");

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(FL) Fail");
				Data->Alarm("4201");
				break;
			}

			if( HWEngine->OnOff["FL_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["FL_PROBE_POSITION_90"] != ioOff) break;
			LogEqp->AddLog("FL Head - sAngle=0 Rotate complete");

			LogEqp->AddLog("[END] FLHeadAngleInit ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FCHeadAngleInit(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
//			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FLHeadAngleInit ------");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->EdgeGet("FRONT_CENTER_PROBER", 3) == true)
			{
				LogEqp->AddLog("FCReady--- Edge SensorON");
				Data->Alarm("2061");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			HWEngine->OnOff["FC_PROBE_POSITION_0_SOL"]	= ioOn;
			HWEngine->OnOff["FC_PROBE_POSITION_90_SOL"]	= ioOff;
			LogEqp->AddLog("FC Head Angle Rotate - 0");

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(FC) Fail");
				Data->Alarm("4202");
				break;
			}

			if( HWEngine->OnOff["FC_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["FC_PROBE_POSITION_90"] != ioOff) break;
			LogEqp->AddLog("FC Head - sAngle=0 Rotate complete");

			LogEqp->AddLog("[END] FCHeadAngleInit ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::FRHeadAngleInit(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
//			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] FRHeadAngleInit ------");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->EdgeGet("FRONT_RIGHT_PROBER", 3) == true)
			{
				LogEqp->AddLog("FRReady--- Edge SensorON");
				Data->Alarm("2062");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			HWEngine->OnOff["FR_PROBE_POSITION_0_SOL"]	= ioOn;
			HWEngine->OnOff["FR_PROBE_POSITION_90_SOL"]	= ioOff;
			LogEqp->AddLog("FR Head Angle Rotate - 0");

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(FR) Fail");
				Data->Alarm("4203");
				break;
			}

			if( HWEngine->OnOff["FR_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["FR_PROBE_POSITION_90"] != ioOff) break;
			LogEqp->AddLog("FR Head - sAngle=0 Rotate complete");

			LogEqp->AddLog("[END] FRHeadAngleInit ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------
void _fastcall _AutoLinear::RLHeadAngleInit(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
//			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RLHeadAngleInit ------");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->EdgeGet("REAR_LEFT_PROBER", 3) == true)
			{
				LogEqp->AddLog("RLReady--- Edge SensorON");
				Data->Alarm("2063");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			HWEngine->OnOff["RL_PROBE_POSITION_0_SOL"]	= ioOn;
			HWEngine->OnOff["RL_PROBE_POSITION_90_SOL"]	= ioOff;
			LogEqp->AddLog("RL Head Angle Rotate - 0");

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(RL) Fail");
				Data->Alarm("4204");
				break;
			}

			if( HWEngine->OnOff["RL_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RL_PROBE_POSITION_90"] != ioOff) break;
			LogEqp->AddLog("RL Head - sAngle=0 Rotate complete");

			LogEqp->AddLog("[END] RLHeadAngleInit ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RCHeadAngleInit(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
//			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RCHeadAngleInit ------");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->EdgeGet("REAR_CENTER_PROBER", 3) == true)
			{
				LogEqp->AddLog("RCReady--- Edge SensorON");
				Data->Alarm("2064");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			HWEngine->OnOff["RC_PROBE_POSITION_0_SOL"]	= ioOn;
			HWEngine->OnOff["RC_PROBE_POSITION_90_SOL"]	= ioOff;
			LogEqp->AddLog("RC Head Angle Rotate - 0");

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(RC) Fail");
				Data->Alarm("4205");
				break;
			}

			if( HWEngine->OnOff["RC_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RC_PROBE_POSITION_90"] != ioOff) break;
			LogEqp->AddLog("RC Head - sAngle=0 Rotate complete");

			LogEqp->AddLog("[END] RCHeadAngleInit ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::RRHeadAngleInit(_JobData *Data)
{
	int TimeOut = 0;

//	String LogMsg = "";
	String sAngle = "";
	String Code   = "";

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][FLHeadAngleChange] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	switch( Data->Seq )
	{
		case 0 :
//			if (IsMovingLinear() == true ) break;
			if (AutoStage->IsMovingStage()  == true ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;

			LogEqp->AddLog("[START] RRHeadAngleInit ------");
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->EdgeGet("REAR_RIGHT_PROBER", 3) == true)
			{
				LogEqp->AddLog("RRReady--- Edge SensorON");
				Data->Alarm("2065");
				break;
			}

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;
			HWEngine->OnOff["RR_PROBE_POSITION_0_SOL"]	= ioOn;
			HWEngine->OnOff["RR_PROBE_POSITION_90_SOL"]	= ioOff;
			LogEqp->AddLog("RR Head Angle Rotate - 0");

			Data->SetDelay(500);
			Data->Seq++;
		break;

		case 3 :
			if( Data->CheckDelay() == false ) break;
			TimeOut = StrToInt(TimeData->Value["TIMEOUT"]["Head Turn Time Out"]["Value"] );
			Data->SetTimeOut(TimeOut);
			LogEqp->AddLog("TimeOut : " + IntToStr(TimeOut) );
			Data->Seq++;
		break;

		case 4 :
			if (Data->CheckTimeOut() == true )
			{
				LogEqp->AddLog("[TIMEOUT] Head Turn(RR) Fail");
				Data->Alarm("4206");
				break;
			}

			if( HWEngine->OnOff["RR_PROBE_POSITION_0"] != ioOn && HWEngine->OnOff["RR_PROBE_POSITION_90"] != ioOff) break;
			LogEqp->AddLog("RR Head - sAngle=0 Rotate complete");

			LogEqp->AddLog("[END] RRHeadAngleInit ------");
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoLinear::HeadAngleChangeAllTest(_JobData *Data)
{

	switch(Data->Seq )
	{
		case 0 :
			Data->Inc();
		break;

		case 1 :
		{
			JobDataList->Start("FLHeadAngleChange");
			JobDataList->Start("FRHeadAngleChange");

			if( EqpType == Mode_4Head )
			{
				JobDataList->Start("RLHeadAngleChange");
				JobDataList->Start("RRHeadAngleChange");
			}
			else if( EqpType == Mode_6Head )
			{
				JobDataList->Start("RLHeadAngleChange");
				JobDataList->Start("RRHeadAngleChange");
				JobDataList->Start("FCHeadAngleChange");
				JobDataList->Start("RCHeadAngleChange");
			}

			Data->Inc();
			int Cnt =  JobDataList->Variable["HeadAngleChangeAllTest"]["COUNT"] ;
			Cnt++;
			JobDataList->Variable["HeadAngleChangeAllTest"]["COUNT"] = Cnt;
		}
			break;

		case 2 :
		{
			if (JobDataList->GetState("FLHeadAngleChange") == jbsRun ) return ;
//			if (JobDataList->GetState("FCHeadAngleChange") == jbsRun ) return ;
			if (JobDataList->GetState("FRHeadAngleChange") == jbsRun ) return ;
			if (JobDataList->GetState("RLHeadAngleChange") == jbsRun ) return ;
//			if (JobDataList->GetState("RCHeadAngleChange") == jbsRun ) return ;
			if (JobDataList->GetState("RRHeadAngleChange") == jbsRun ) return ;

			Data->SetDelay(100);
			Data->Inc() ;
		}

		case 3 :
		{
			if (Data->CheckDelay() == false) return;
			int Cnt =  JobDataList->Variable["HeadAngleChangeAllTest"]["COUNT"] ;
			String FLImgName = "FL_TURN-"+IntToStr(Cnt);
			JobDataList->Variable["FLSaveImage"]["IMGNAME"] = FLImgName;
			JobDataList->Start("FLSaveImage");

			Data->SetDelay(100);
			Data->Inc() ;
		}
			break;
		case 4 :
		{
			if (Data->CheckDelay() == false) return;
			int Cnt =  JobDataList->Variable["HeadAngleChangeAllTest"]["COUNT"] ;
			String FRImgName = "FR_TURN-"+IntToStr(Cnt);
			JobDataList->Variable["FRSaveImage"]["IMGNAME"] = FRImgName;
			JobDataList->Start("FRSaveImage");

			Data->SetDelay(100);
			Data->Inc() ;
		}
			break;
		case 5 :
		{
			if (Data->CheckDelay() == false) return;
			if( EqpType == Mode_2Head )
			{
				Data->Seq = Data->Seq + 4;
				break;
			}

			int Cnt =  JobDataList->Variable["HeadAngleChangeAllTest"]["COUNT"] ;
			String RLImgName = "RL_TURN-"+IntToStr(Cnt);
			JobDataList->Variable["RLSaveImage"]["IMGNAME"] = RLImgName;
			JobDataList->Start("RLSaveImage");

			Data->SetDelay(100);
			Data->Inc() ;
		}
			break;
		case 6 :
		{
			if (Data->CheckDelay() == false) return;
			int Cnt =  JobDataList->Variable["HeadAngleChangeAllTest"]["COUNT"] ;
			String RRImgName = "RR_TURN-"+IntToStr(Cnt);
			JobDataList->Variable["RRSaveImage"]["IMGNAME"] = RRImgName;
			JobDataList->Start("RRSaveImage");

			Data->SetDelay(100);
			Data->Inc() ;
		}
			break;
		case 7 :
		{
			if (Data->CheckDelay() == false) return;
			if( EqpType == Mode_4Head )
			{
				Data->Seq = Data->Seq + 2;
				break;
			}
            int Cnt =  JobDataList->Variable["HeadAngleChangeAllTest"]["COUNT"] ;
			String RLImgName = "FC_TURN-"+IntToStr(Cnt);
			JobDataList->Variable["FCSaveImage"]["IMGNAME"] = RLImgName;
			JobDataList->Start("FCSaveImage");

			Data->SetDelay(100);
			Data->Inc() ;
		}
			break;
		case 8 :
		{
			if (Data->CheckDelay() == false) return;
			int Cnt =  JobDataList->Variable["HeadAngleChangeAllTest"]["COUNT"] ;
			String RRImgName = "RC_TURN-"+IntToStr(Cnt);
			JobDataList->Variable["RCSaveImage"]["IMGNAME"] = RRImgName;
			JobDataList->Start("RCSaveImage");
			Data->Inc() ;
		}
			break;

		case 9 :
			Data->Stop() ;
		break;
	}
}
//----------------------------------------------------------------------------
// JJangse 2018.07.11 : Auto Positive Limit Setting (Camera,Porbe,Card_XY,Theta)
void _fastcall _AutoLinear::AutoPLimitSetting(_JobData *Data)
{
	String Code = "";
	String Cnt;
	String ppid = "";
	String sAngle = "";

	String path = "";
	String sFLCmr = "", sFCCmr = "", sFRCmr = "", sRLCmr = "", sRCCmr = "", sRRCmr = "";
	String sFLPrb = "", sFCPrb = "", sFRPrb = "", sRLPrb = "", sRCPrb = "", sRRPrb = "";
	String sFLCardX = "", sFCCardX = "", sFRCardX = "", sRLCardX = "", sRCCardX = "", sRRCardX = "";
	String sFLCardY = "", sFCCardY = "", sFRCardY = "", sRLCardY = "", sRCCardY = "", sRRCardY = "";
	String sTheta = "";

	float speed = 0.0;

	if( AutoStage->CheckRobotArmIn(Code) == true )
	{
		LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Robot Arim In Check NG");
	}
	else if( AutoStage->CheckClampDown(Code) == false )
	{
		LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] CheckClampDown check NG");
	}

	if( Code != "" )
	{
		Data->Alarm(Code);
		return;
	}

	_IOOnOff ret1, ret2, ret3, ret4, ret5, ret6, ret7, ret8;
	_IOOnOff ret11, ret12, ret13, ret14, ret15, ret16, ret17, ret18, ret19;
	_IOOnOff ret61, ret62, ret63, ret64, ret65, ret66, ret67, ret68;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Start ----------- ");
			Data->Seq++;
		break;

		case 1 :
			Data->Seq = 10;
		break;

		case 10 :
			if( JobDataList->GetState("MoveLinearAll")  != jbsNone ) break;

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	        JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";

			if( EqpType == Mode_4Head )
			{
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			}
			else if( EqpType == Mode_6Head )
			{
				JobDataList->Variable["MoveLinearAll"]["FC"] = "CAVOID";
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RC"] = "CAVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			}
			JobDataList->Start("MoveLinearAll");
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] MoveLinearAll Start");
			Data->Seq++;
		break;

		case 11 :
			if( JobDataList->GetState("MoveLinearAll")  != jbsNone ) break;
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] MoveLinearAll End & Safety Position Check");

			ret1 = CheckFLHeadSafty();
			ret2 = CheckFRHeadSafty();
			ret3 = ioOn;
			ret4 = ioOn;
			ret5 = ioOn;
			ret6 = ioOn;

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				ret3 = CheckRLHeadSafty();
				ret4 = CheckRRHeadSafty();
			}
			if( EqpType == Mode_6Head )
			{
				ret5 = CheckFCHeadSafty();
				ret6 = CheckRCHeadSafty();
			}

			if( ret1 == ioOn && ret2 == ioOn && ret3 == ioOn && ret4 == ioOn && ret5 == ioOn && ret6 == ioOn )
			{
				LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Safety Position Check - OK");
				Data->Seq++;
			}
			else
			{
				LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Safety Position Check - NG");
				Data->Alarm("2029");
            }
		break;

		case 12 :
			if( HWEngine->IsMovingAll() == true ) break;

			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Stepping Motor IsMoving Check - OK");

			//Camera
			speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_CAMERA"]   = speed;
			HWEngine->Speed["FRONT_RIGHT_CAMERA"]  = speed;
            HWEngine->CMovePositive("FRONT_LEFT_CAMERA");
			HWEngine->CMovePositive("FRONT_RIGHT_CAMERA");

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				HWEngine->Speed["REAR_LEFT_CAMERA"]    = speed;
				HWEngine->Speed["REAR_RIGHT_CAMERA"]   = speed;
				HWEngine->CMovePositive("REAR_LEFT_CAMERA");
				HWEngine->CMovePositive("REAR_RIGHT_CAMERA");
			}
			if( EqpType == Mode_6Head )
			{
				HWEngine->Speed["FRONT_CENTER_CAMERA"]    = speed;
				HWEngine->Speed["REAR_CENTER_CAMERA"]   = speed;
				HWEngine->CMovePositive("FRONT_CENTER_CAMERA");
				HWEngine->CMovePositive("REAR_CENTER_CAMERA");
			}
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Camera Motor Moving Start");

			//Probe
			speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_PROBER"]   = speed;
			HWEngine->Speed["FRONT_RIGHT_PROBER"]  = speed;
            HWEngine->CMovePositive("FRONT_LEFT_PROBER");
			HWEngine->CMovePositive("FRONT_RIGHT_PROBER");

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				HWEngine->Speed["REAR_LEFT_PROBER"]    = speed;
				HWEngine->Speed["REAR_RIGHT_PROBER"]   = speed;
				HWEngine->CMovePositive("REAR_LEFT_PROBER");
				HWEngine->CMovePositive("REAR_RIGHT_PROBER");
			}
			if( EqpType == Mode_6Head )
			{
				HWEngine->Speed["FRONT_CENTER_PROBER"]  = speed;
				HWEngine->Speed["REAR_CENTER_PROBER"]   = speed;
				HWEngine->CMovePositive("FRONT_CENTER_PROBER");
				HWEngine->CMovePositive("REAR_CENTER_PROBER");
			}
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Probe Motor Moving Start");

			//Card XY
			speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
//			HWEngine->Speed["FRONT_LEFT_X"]		= speed;
			HWEngine->Speed["FRONT_LEFT_PUSHPULL"]   	= speed;
//			HWEngine->Speed["FRONT_RIGHT_X"] 	= speed;
			HWEngine->Speed["FRONT_RIGHT_PUSHPULL"]  	= speed;

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				HWEngine->Speed["REAR_LEFT_X"]   	= speed;
				HWEngine->Speed["REAR_LEFT_Y"]    	= speed;
				HWEngine->Speed["REAR_RIGHT_X"]  	= speed;
				HWEngine->Speed["REAR_RIGHT_Y"]   	= speed;
			}
			if( EqpType == Mode_6Head )
			{
				HWEngine->Speed["FRONT_CENTER_X"]   = speed;
				HWEngine->Speed["FRONT_CENTER_Y"]   = speed;
				HWEngine->Speed["REAR_CENTER_X"]  	= speed;
				HWEngine->Speed["REAR_CENTER_Y"]   	= speed;
			}

//			HWEngine->CMovePositive("FRONT_LEFT_X");
			HWEngine->CMovePositive("FRONT_LEFT_PUSHPULL");
//			HWEngine->CMovePositive("FRONT_RIGHT_X");
			HWEngine->CMovePositive("FRONT_RIGHT_PUSHPULL");

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
//				HWEngine->CMovePositive("REAR_LEFT_X");
				HWEngine->CMovePositive("REAR_LEFT_PUSHPULL");
//				HWEngine->CMovePositive("REAR_RIGHT_X");
				HWEngine->CMovePositive("REAR_RIGHT_PUSHPULL");
			}
			if( EqpType == Mode_6Head )
			{
//				HWEngine->CMovePositive("FRONT_CENTER_X");
				HWEngine->CMovePositive("FRONT_CENTER_PUSHPULL");
//				HWEngine->CMovePositive("REAR_CENTER_X");
				HWEngine->CMovePositive("REAR_CENTER_PUSHPULL");
			}
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] CardXY Motor Moving Start");

			//Theta
			speed = StrToFloat(SpeedData->Value["STAGE"]["Theta Move"]["Value"]);
			HWEngine->Speed ["STAGE_THETA"] = speed;

			HWEngine->CMovePositive("STAGE_THETA");
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Theta Motor Moving Start");

			Data->Seq++;
		break;

		case 13 :
			if( HWEngine->IsMovingAll() == true ) break;

			ret1 = HWEngine->LimitOnPositive["FRONT_LEFT_CAMERA"];
			ret2 = HWEngine->LimitOnPositive["FRONT_RIGHT_CAMERA"];
			ret5 = HWEngine->LimitOnPositive["FRONT_LEFT_PROBER"];
			ret6 = HWEngine->LimitOnPositive["FRONT_RIGHT_PROBER"];
//			ret11 = HWEngine->LimitOnPositive["FRONT_LEFT_X"];
			ret12 = HWEngine->LimitOnPositive["FRONT_LEFT_PUSHPULL"];
//			ret13 = HWEngine->LimitOnPositive["FRONT_RIGHT_X"];
			ret14 = HWEngine->LimitOnPositive["FRONT_RIGHT_PUSHPULL"];

			ret3 = ioOn;	ret4 = ioOn;	ret7 = ioOn;	ret8 = ioOn;
			ret15 = ioOn;	ret16 = ioOn;	ret17 = ioOn;	ret18 = ioOn;
			ret61 = ioOn;	ret62 = ioOn;	ret63 = ioOn;	ret64 = ioOn;
            ret65 = ioOn;	ret66 = ioOn;	ret67 = ioOn;	ret68 = ioOn;

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				ret3 = HWEngine->LimitOnPositive["REAR_LEFT_CAMERA"];
				ret4 = HWEngine->LimitOnPositive["REAR_RIGHT_CAMERA"];
				ret7 = HWEngine->LimitOnPositive["REAR_LEFT_PROBER"];
				ret8 = HWEngine->LimitOnPositive["REAR_RIGHT_PROBER"];
//				ret15 = HWEngine->LimitOnPositive["REAR_LEFT_X"];
				ret16 = HWEngine->LimitOnPositive["REAR_LEFT_PUSHPULL"];
//				ret17 = HWEngine->LimitOnPositive["REAR_RIGHT_X"];
				ret18 = HWEngine->LimitOnPositive["REAR_RIGHT_PUSHPULL"];
			}
			if( EqpType == Mode_6Head )
			{
				ret61 = HWEngine->LimitOnPositive["FRONT_CENTER_CAMERA"];
				ret62 = HWEngine->LimitOnPositive["FRONT_CENTER_CAMERA"];
				ret63 = HWEngine->LimitOnPositive["REAR_CENTER_PROBER"];
				ret64 = HWEngine->LimitOnPositive["REAR_CENTER_PROBER"];
//				ret65 = HWEngine->LimitOnPositive["FRONT_CENTER_X"];
				ret66 = HWEngine->LimitOnPositive["FRONT_CENTER_PUSHPULL"];
//				ret67 = HWEngine->LimitOnPositive["REAR_CENTER_X"];
				ret68 = HWEngine->LimitOnPositive["REAR_CENTER_PUSHPULL"];
			}
			ret19 = HWEngine->LimitOnPositive["STAGE_THETA"];

			if( ret1 == ioOn && ret2 == ioOn && ret3 == ioOn && ret4 == ioOn &&
					ret5 == ioOn && ret6 == ioOn && ret7 == ioOn && ret8 == ioOn &&
					ret11 == ioOn && ret12 == ioOn && ret13 == ioOn && ret14 == ioOn &&
					ret15 == ioOn && ret16 == ioOn && ret17 == ioOn && ret18 == ioOn &&
					ret61 == ioOn && ret62 == ioOn && ret63 == ioOn && ret64 == ioOn &&
					ret65 == ioOn && ret66 == ioOn && ret67 == ioOn && ret68 == ioOn &&
					ret19 == ioOn )
			{
				LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] All Motor Moving finish");
				Data->Seq++;
			}
		break;

		case 14 :
			Data->Seq = 20;
		break;

		case 20 :
			sFLCmr 		= FormatFloat("0.00", HWEngine->ReadLP["FRONT_LEFT_CAMERA"]);
			sFRCmr 		= FormatFloat("0.00", HWEngine->ReadLP["FRONT_RIGHT_CAMERA"]);
			sFLPrb 		= FormatFloat("0.00", HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
			sFRPrb 		= FormatFloat("0.00", HWEngine->ReadLP["FRONT_RIGHT_PROBER"]);
//			sFLCardX 	= FormatFloat("0.00", HWEngine->ReadLP["FRONT_LEFT_X"] 	);
			sFLCardY 	= FormatFloat("0.00", HWEngine->ReadLP["FRONT_LEFT_PUSHPULL"] 	);
//			sRRCardX 	= FormatFloat("0.00", HWEngine->ReadLP["REAR_RIGHT_X"] 	);
			sRRCardY 	= FormatFloat("0.00", HWEngine->ReadLP["REAR_RIGHT_PUSHPULL"] 	);

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				sRLCmr 		= FormatFloat("0.00", HWEngine->ReadLP["REAR_LEFT_CAMERA"]);
				sRRCmr 		= FormatFloat("0.00", HWEngine->ReadLP["REAR_RIGHT_CAMERA"]);
				sRLPrb 		= FormatFloat("0.00", HWEngine->ReadLP["REAR_LEFT_PROBER"]);
				sRRPrb 		= FormatFloat("0.00", HWEngine->ReadLP["REAR_RIGHT_PROBER"]);
//				sFRCardX 	= FormatFloat("0.00", HWEngine->ReadLP["FRONT_RIGHT_X"]);
				sFRCardY 	= FormatFloat("0.00", HWEngine->ReadLP["FRONT_RIGHT_PUSHPULL"]);
//				sRLCardX 	= FormatFloat("0.00", HWEngine->ReadLP["REAR_LEFT_X"]);
				sRLCardY 	= FormatFloat("0.00", HWEngine->ReadLP["REAR_LEFT_PUSHPULL"]);
			}
			if( EqpType == Mode_6Head )
			{
				sFCCmr 		= FormatFloat("0.00", HWEngine->ReadLP["FRONT_CENTER_CAMERA"]);
				sRCCmr 		= FormatFloat("0.00", HWEngine->ReadLP["REAR_CENTER_CAMERA"]);
				sFCPrb 		= FormatFloat("0.00", HWEngine->ReadLP["FRONT_CENTER_PROBER"]);
				sRCPrb 		= FormatFloat("0.00", HWEngine->ReadLP["REAR_CENTER_PROBER"]);
				sFCCardX 	= FormatFloat("0.00", HWEngine->ReadLP["FRONT_CENTER_X"]);
				sFCCardY 	= FormatFloat("0.00", HWEngine->ReadLP["FRONT_CENTER_Y"]);
				sRCCardX 	= FormatFloat("0.00", HWEngine->ReadLP["REAR_CENTER_X"]);
				sRCCardY 	= FormatFloat("0.00", HWEngine->ReadLP["REAR_CENTER_Y"]);
            }

			sTheta = FormatFloat("0.00", HWEngine->ReadLP["STAGE_THETA"] 		);

			if( EqpType == Mode_4Head )
			{
				sPLimit.Cmr[0] = StrToFloatDef(sFLCmr,0.0);
				sPLimit.Cmr[1] = StrToFloatDef(sFRCmr,0.0);
				sPLimit.Cmr[2] = StrToFloatDef(sRLCmr,0.0);
				sPLimit.Cmr[3] = StrToFloatDef(sRRCmr,0.0);
				sPLimit.Prb[0] = StrToFloatDef(sFLPrb,0.0);
				sPLimit.Prb[1] = StrToFloatDef(sFRPrb,0.0);
				sPLimit.Prb[2] = StrToFloatDef(sRLPrb,0.0);
				sPLimit.Prb[3] = StrToFloatDef(sRRPrb,0.0);
			}
			else if( EqpType == Mode_6Head )
			{
				sPLimit.Cmr[0] = StrToFloatDef(sFLCmr,0.0);
				sPLimit.Cmr[1] = StrToFloatDef(sFCCmr,0.0);
				sPLimit.Cmr[2] = StrToFloatDef(sFRCmr,0.0);
				sPLimit.Cmr[3] = StrToFloatDef(sRLCmr,0.0);
				sPLimit.Cmr[4] = StrToFloatDef(sRCCmr,0.0);
				sPLimit.Cmr[5] = StrToFloatDef(sRRCmr,0.0);
				sPLimit.Prb[0] = StrToFloatDef(sFLPrb,0.0);
				sPLimit.Prb[1] = StrToFloatDef(sFCPrb,0.0);
				sPLimit.Prb[2] = StrToFloatDef(sFRPrb,0.0);
				sPLimit.Prb[3] = StrToFloatDef(sRLPrb,0.0);
				sPLimit.Prb[4] = StrToFloatDef(sRCPrb,0.0);
				sPLimit.Prb[5] = StrToFloatDef(sRRPrb,0.0);
			}
			else
			{
            	sPLimit.Cmr[0] = StrToFloatDef(sFLCmr,0.0);
				sPLimit.Cmr[1] = StrToFloatDef(sFRCmr,0.0);
				sPLimit.Prb[0] = StrToFloatDef(sFLPrb,0.0);
				sPLimit.Prb[1] = StrToFloatDef(sFRPrb,0.0);
            }

			path = "DATASECTION|APLIMIT";
			PosData->SetAttribute(path, "CameraZ", "FLCmrPLimit", sFLCmr);
			PosData->SetAttribute(path, "CameraZ", "FRCmrPLimit", sFRCmr);
			PosData->SetAttribute(path, "ProbeZ", "FLPrbPLimit", sFLPrb);
			PosData->SetAttribute(path, "ProbeZ", "FRPrbPLimit", sFRPrb);
            PosData->SetAttribute(path, "FLCard", "PrbCardXLimit", sFLCardX);
			PosData->SetAttribute(path, "FLCard", "PrbCardYLimit", sFLCardY);
			PosData->SetAttribute(path, "FRCard", "PrbCardXLimit", sFRCardX);
			PosData->SetAttribute(path, "FRCard", "PrbCardYLimit", sFRCardY);

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				PosData->SetAttribute(path, "CameraZ", "RLCmrPLimit", sRLCmr);
				PosData->SetAttribute(path, "CameraZ", "RRCmrPLimit", sRRCmr);
				PosData->SetAttribute(path, "ProbeZ", "RLPrbPLimit", sRLPrb);
				PosData->SetAttribute(path, "ProbeZ", "RRPrbPLimit", sRRPrb);
				PosData->SetAttribute(path, "RLCard", "PrbCardXLimit", sRLCardX);
				PosData->SetAttribute(path, "RLCard", "PrbCardYLimit", sRLCardY);
				PosData->SetAttribute(path, "RRCard", "PrbCardXLimit", sRRCardX);
				PosData->SetAttribute(path, "RRCard", "PrbCardYLimit", sRRCardY);
			}
			if( EqpType == Mode_6Head )
			{
				PosData->SetAttribute(path, "CameraZ", "FCCmrPLimit", sFCCmr);
				PosData->SetAttribute(path, "CameraZ", "RCCmrPLimit", sRCCmr);
				PosData->SetAttribute(path, "ProbeZ", "FCPrbPLimit", sFCPrb);
				PosData->SetAttribute(path, "ProbeZ", "RCPrbPLimit", sRCPrb);
				PosData->SetAttribute(path, "FCCard", "PrbCardXLimit", sFCCardX);
				PosData->SetAttribute(path, "FCCard", "PrbCardYLimit", sFCCardY);
				PosData->SetAttribute(path, "RCCard", "PrbCardXLimit", sRCCardX);
				PosData->SetAttribute(path, "RCCard", "PrbCardYLimit", sRCCardY);
			}

			PosData->SetAttribute(path, "Theta", "ThetaPLimit", sTheta);
			PosData->Save();
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] PosData Save - OK");
			Data->Seq++;
		break;

		case 21 :
			// tmp
//			SendMessage(frmPosData->Handle , UM_AUTOPLIMIT , 0 , 0);
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] UM_AUTOPLIMIT - SendMessage");
			Data->Seq = 30;
		break;

		case 30 :
			if( HWEngine->IsMovingAll() == true ) break;

			speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_X"]		= speed;
			HWEngine->Speed["FRONT_LEFT_Y"]   	= speed;
			HWEngine->Speed["FRONT_RIGHT_X"] 	= speed;
			HWEngine->Speed["FRONT_RIGHT_Y"]  	= speed;

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				HWEngine->Speed["REAR_LEFT_X"]   	= speed;
				HWEngine->Speed["REAR_LEFT_Y"]    	= speed;
				HWEngine->Speed["REAR_RIGHT_X"]  	= speed;
				HWEngine->Speed["REAR_RIGHT_Y"]   	= speed;
			}
			if( EqpType == Mode_6Head )
			{
				HWEngine->Speed["FRONT_CENTER_X"]   = speed;
				HWEngine->Speed["FRONT_CENTER_Y"]   = speed;
				HWEngine->Speed["REAR_CENTER_X"]  	= speed;
				HWEngine->Speed["REAR_CENTER_Y"]   	= speed;
			}

//           	HWEngine->Move["FRONT_LEFT_X"]  = PosData->GetPosData("FRONT_LEFT_POS", "Prober pin positionX", "Value");
			HWEngine->Move["FRONT_LEFT_PUSHPULL"]  = PosData->GetPosData("FRONT_LEFT_POS", "Prober pin positionY", "Value");
//			HWEngine->Move["FRONT_RIGHT_X"] = PosData->GetPosData("FRONT_RIGHT_POS", "Prober pin positionX", "Value");
			HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = PosData->GetPosData("FRONT_RIGHT_POS", "Prober pin positionY", "Value");

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
//				HWEngine->Move["REAR_LEFT_X"]  	= PosData->GetPosData("REAR_LEFT_POS", "Prober pin positionX", "Value");
				HWEngine->Move["REAR_LEFT_PUSHPULL"]  	= PosData->GetPosData("REAR_LEFT_POS", "Prober pin positionY", "Value");
//				HWEngine->Move["REAR_RIGHT_X"]  = PosData->GetPosData("REAR_RIGHT_POS", "Prober pin positionX", "Value");
				HWEngine->Move["REAR_RIGHT_PUSHPULL"]  = PosData->GetPosData("REAR_RIGHT_POS", "Prober pin positionY", "Value");
			}
			if( EqpType == Mode_6Head )
			{
//				HWEngine->Move["FRONT_CENTER_X"]  	= PosData->GetPosData("FRONT_CENTER_POS", "Prober pin positionX", "Value");
				HWEngine->Move["FRONT_CENTER_PUSHPULL"]	= PosData->GetPosData("FRONT_CENTER_POS", "Prober pin positionY", "Value");
//				HWEngine->Move["REAR_CENTER_X"]  	= PosData->GetPosData("REAR_CENTER_POS", "Prober pin positionX", "Value");
				HWEngine->Move["REAR_CENTER_PUSHPULL"]  	= PosData->GetPosData("REAR_CENTER_POS", "Prober pin positionY", "Value");
			}
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Card XY Move : Speed-" + FloatToStr(speed) );


			speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_CAMERA"]   = speed;
			HWEngine->Speed["FRONT_RIGHT_CAMERA"]  = speed;

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				HWEngine->Speed["REAR_LEFT_CAMERA"]    = speed;
				HWEngine->Speed["REAR_RIGHT_CAMERA"]   = speed;
			}
			if( EqpType == Mode_6Head )
			{
				HWEngine->Speed["FRONT_CENTER_CAMERA"]  = speed;
				HWEngine->Speed["REAR_CENTER_CAMERA"]   = speed;
			}

			HWEngine->Move["FRONT_LEFT_CAMERA"]    = PosData->GetPosData("FRONT_LEFT_POS", "Camera focus ready", "Value");
			HWEngine->Move["FRONT_RIGHT_CAMERA"]   = PosData->GetPosData("FRONT_RIGHT_POS", "Camera focus ready", "Value");

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				HWEngine->Move["REAR_LEFT_CAMERA"]     = PosData->GetPosData("REAR_LEFT_POS", "Camera focus ready", "Value");
				HWEngine->Move["REAR_RIGHT_CAMERA"]    = PosData->GetPosData("REAR_RIGHT_POS", "Camera focus ready", "Value");
			}
			if( EqpType == Mode_6Head )
			{
				HWEngine->Move["FRONT_CENTER_CAMERA"]   = PosData->GetPosData("FRONT_CENTER_POS", "Camera focus ready", "Value");
				HWEngine->Move["REAR_CENTER_CAMERA"]    = PosData->GetPosData("REAR_CENTER_POS", "Camera focus ready", "Value");
			}
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Camera Move : Speed-" + FloatToStr(speed) );

			speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed["FRONT_LEFT_PROBER"]   = speed;
			HWEngine->Speed["FRONT_RIGHT_PROBER"]  = speed;

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				HWEngine->Speed["REAR_LEFT_PROBER"]    = speed;
				HWEngine->Speed["REAR_RIGHT_PROBER"]   = speed;
			}
			if( EqpType == Mode_6Head )
			{
				HWEngine->Speed["FRONT_CENTER_PROBER"]  = speed;
				HWEngine->Speed["REAR_CENTER_PROBER"]   = speed;
			}

			HWEngine->Move["FRONT_LEFT_PROBER"]    = PosData->GetPosData("FRONT_LEFT_POS", "Probe card move safe", "Value");
			HWEngine->Move["FRONT_RIGHT_PROBER"]   = PosData->GetPosData("FRONT_RIGHT_POS", "Probe card move safe", "Value");

			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
			{
				HWEngine->Move["REAR_LEFT_PROBER"]     = PosData->GetPosData("REAR_LEFT_POS", "Probe card move safe", "Value");
				HWEngine->Move["REAR_RIGHT_PROBER"]    = PosData->GetPosData("REAR_RIGHT_POS", "Probe card move safe", "Value");
			}
			if( EqpType == Mode_6Head )
			{
				HWEngine->Move["FRONT_CENTER_PROBER"]   = PosData->GetPosData("FRONT_CENTER_POS", "Probe card move safe", "Value");
				HWEngine->Move["REAR_CENTER_PROBER"]    = PosData->GetPosData("REAR_CENTER_POS", "Probe card move safe", "Value");
			}
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Probe Move : Speed-" + FloatToStr(speed) );


//			speed = StrToFloat(SpeedData->Value["STAGE"]["Theta Move"]["Value"]);
//			HWEngine->Speed["THETA_POS"]   = speed;
//			HWEngine->Move["THETA_POS"]    = PosData->GetPosData("THETA_POS", "Theta Loading/Unloading", "Value");
//			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Theta Move : Speed-" + FloatToStr(speed) );

			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = PosData->Value["THETA_POS"]["Theta Loading/Unloading"]["Value"];
			JobDataList->Start("MoveThetaMotor") ;
			Data->Seq++;
		break;

		case 31 :
			if (HWEngine->IsMovingAll() == true) break;
			if (JobDataList->GetState("MoveThetaMotor") != jbsNone) break;

			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Probe,Camera,Card,Theta Move Complete.");
			Data->Seq++;
		break;

		case 32 :
			Data->Seq = 100;
		break;

		case 100 :
			LogEqp->AddLog("[_AutoLinear][AutoPLimitSetting] Finish ----------- ");
			Data->Stop();
		break;
	}
}
//----------------------------------------------------------------------------
// JJangse 2018.07.11 : Auto Positive Limit Setting (Camera,Porbe,Card_XY,Theta)
void _fastcall _AutoLinear::SteppingMotorStepOut(_JobData *Data)
{
	String Code = "";

	switch(Data->Seq)
	{
		case 0:
			Data->SetDelay(500) ;
			Data->Inc();
		break;

		case 1:
			// tmp
//			if (Data->CheckDelay() == false) break;
//			Code = SteppingMotorStepOutCheck();
//			if( Code != "" )
//			{
//				LogEqp->AddLog("[_AutoLinear][SteppingMotorStepOut] Alarm Code = " + Code);
//				Data->Alarm(Code);
//				break;
//			}
			Data->Seq++;
		break;

		case 2:
			Data->Seq = 0;
		break;
	}
}
//----------------------------------------------------------------------------
// JJangse 2018.07.11 : Auto Positive Limit Setting (Camera,Porbe,Card_XY,Theta)
String _AutoLinear::SteppingMotorStepOutCheck()
{
	String ret = "";

	float MinValue = -2000;
	float MaxValue = 2000;

	float FLPrbPos = 0, FCPrbPos = 0, FRPrbPos = 0, RLPrbPos = 0, RCPrbPos = 0, RRPrbPos = 0;
	float FLCmrPos = 0, FCCmrPos = 0, FRCmrPos = 0, RLCmrPos = 0, RCCmrPos = 0, RRCmrPos = 0;
	float FLPinXPos	= 0, FCPinXPos = 0, FRPinXPos = 0, RLPinXPos = 0, RCPinXPos = 0, RRPinXPos = 0;
	float FLPinYPos = 0, FCPinYPos = 0, FRPinYPos = 0, RLPinYPos = 0, RCPinYPos = 0, RRPinYPos = 0;

    float ThetaPos		 = HWEngine->ReadLP["STAGE_THETA"];
	float Lift1Pos		 = HWEngine->ReadLP["LIFT_1"];
	float Lift2Pos		 = HWEngine->ReadLP["LIFT_2"];

	FLPrbPos	= HWEngine->ReadLP["FRONT_LEFT_PROBER"];
	FRPrbPos	= HWEngine->ReadLP["FRONT_RIGHT_PROBER"];
	FLCmrPos	= HWEngine->ReadLP["FRONT_LEFT_CAMERA"];
	FRCmrPos	= HWEngine->ReadLP["FRONT_RIGHT_CAMERA"];
//	FLPinXPos	= HWEngine->ReadLP["FRONT_LEFT_X"];
	FLPinYPos	= HWEngine->ReadLP["FRONT_LEFT_PUSHPULL"];
//	FRPinXPos	= HWEngine->ReadLP["FRONT_RIGHT_X"];
	FRPinYPos	= HWEngine->ReadLP["FRONT_RIGHT_PUSHPULL"];

	if( EqpType == Mode_4Head || EqpType == Mode_6Head )
	{
		RLPrbPos	= HWEngine->ReadLP["REAR_LEFT_PROBER"];
		RRPrbPos	= HWEngine->ReadLP["REAR_RIGHT_PROBER"];
		RLCmrPos	= HWEngine->ReadLP["REAR_LEFT_CAMERA"];
		RRCmrPos	= HWEngine->ReadLP["REAR_RIGHT_CAMERA"];
//		RLPinXPos	= HWEngine->ReadLP["REAR_LEFT_X"];
		RLPinYPos	= HWEngine->ReadLP["REAR_LEFT_PUSHPULL"];
//		RRPinXPos	= HWEngine->ReadLP["REAR_RIGHT_X"];
		RRPinYPos	= HWEngine->ReadLP["REAR_RIGHT_PUSHPULL"];
	}
	if( EqpType == Mode_6Head )
	{
		FCPrbPos	= HWEngine->ReadLP["FRONT_CENTER_PROBER"];
		RCPrbPos	= HWEngine->ReadLP["REAR_CENTER_PROBER"];
		FCCmrPos	= HWEngine->ReadLP["FRONT_CENTER_CAMERA"];
		RCCmrPos	= HWEngine->ReadLP["REAR_CENTER_CAMERA"];
//		FCPinXPos	= HWEngine->ReadLP["FRONT_CENTER_X"];
		FCPinYPos	= HWEngine->ReadLP["FRONT_CENTER_PUSHPULL"];
//		RCPinXPos	= HWEngine->ReadLP["REAR_CENTER_X"];
		RCPinYPos	= HWEngine->ReadLP["REAR_CENTER_PUSHPULL"];
	}

	if( RunData->RunData["RUN"]["INIT"] != "INIT" )
	{
        return ret;
    }

	if( EqpType == Mode_4Head )
	{
		if( (FLPrbPos < MinValue) || (FLPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FLPrbPLimit"]) + MaxValue) )		{	ret = "2500";	}
		else if( (FRPrbPos < MinValue) || (FRPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FRPrbPLimit"]) + MaxValue) )	{	ret = "2502";	}
		else if( (RLPrbPos < MinValue) || (RLPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["RLPrbPLimit"]) + MaxValue) )	{	ret = "2503";	}
		else if( (RRPrbPos < MinValue) || (RRPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["RRPrbPLimit"]) + MaxValue) )	{	ret = "2505";	}
	}
	else if( EqpType == Mode_6Head )
	{
		if( (FLPrbPos < MinValue) || (FLPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FLPrbPLimit"]) + MaxValue) )		{	ret = "2500";	}
		else if( (FCPrbPos < MinValue) || (FCPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FCPrbPLimit"]) + MaxValue) )	{	ret = "2501";	}
		else if( (FRPrbPos < MinValue) || (FRPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FRPrbPLimit"]) + MaxValue) )	{	ret = "2502";	}
		else if( (RLPrbPos < MinValue) || (RLPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["RLPrbPLimit"]) + MaxValue) )	{	ret = "2503";	}
		else if( (RCPrbPos < MinValue) || (RCPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["RCPrbPLimit"]) + MaxValue) )	{	ret = "2504";	}
		else if( (RRPrbPos < MinValue) || (RRPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["RRPrbPLimit"]) + MaxValue) )	{	ret = "2505";	}
	}
	else
	{
    	if( (FLPrbPos < MinValue) || (FLPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FLPrbPLimit"]) + MaxValue) )		{	ret = "2500";	}
		else if( (FRPrbPos < MinValue) || (FRPrbPos > StrToFloat(PosData->Value["APLIMIT"]["ProbeZ"]["FRPrbPLimit"]) + MaxValue) )	{	ret = "2502";	}
    }

	if( EqpType == Mode_4Head )
	{
		if( (FLCmrPos < MinValue) || (FLCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FLCmrPLimit"]) + MaxValue) )		{	ret = "2506";	}
		else if( (FRCmrPos < MinValue) || (FRCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FRCmrPLimit"]) + MaxValue) )	{	ret = "2508";	}
		else if( (RLCmrPos < MinValue) || (RLCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["RLCmrPLimit"]) + MaxValue) )	{	ret = "2509";	}
		else if( (RRCmrPos < MinValue) || (RRCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["RRCmrPLimit"]) + MaxValue) )	{	ret = "2511";	}
	}
	else if( EqpType == Mode_6Head )
	{
		if( (FLCmrPos < MinValue) || (FLCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FLCmrPLimit"]) + MaxValue) )		{	ret = "2506";	}
		else if( (FCCmrPos < MinValue) || (FCCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FCCmrPLimit"]) + MaxValue) )	{	ret = "2507";	}
		else if( (FRCmrPos < MinValue) || (FRCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FRCmrPLimit"]) + MaxValue) )	{	ret = "2508";	}
		else if( (RLCmrPos < MinValue) || (RLCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["RLCmrPLimit"]) + MaxValue) )	{	ret = "2509";	}
		else if( (RCCmrPos < MinValue) || (RCCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["RCCmrPLimit"]) + MaxValue) )	{	ret = "2510";	}
		else if( (RRCmrPos < MinValue) || (RRCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["RRCmrPLimit"]) + MaxValue) )	{	ret = "2511";	}
	}
	else
	{
    	if( (FLCmrPos < MinValue) || (FLCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FLCmrPLimit"]) + MaxValue) )		{	ret = "2506";	}
		else if( (FRCmrPos < MinValue) || (FRCmrPos > StrToFloat(PosData->Value["APLIMIT"]["CameraZ"]["FRCmrPLimit"]) + MaxValue) )	{	ret = "2508";	}
    }

	if( EqpType == Mode_4Head )
	{
		if( (FLPinXPos < MinValue) || (FLPinXPos > StrToFloat(PosData->Value["APLIMIT"]["FLCard"]["PrbCardXLimit"]) + MaxValue) )		{	ret = "2520";	}
		else if( (FLPinYPos < MinValue) || (FLPinYPos > StrToFloat(PosData->Value["APLIMIT"]["FLCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2521";	}
		else if( (FRPinXPos < MinValue) || (FRPinXPos > StrToFloat(PosData->Value["APLIMIT"]["FRCard"]["PrbCardXLimit"]) + MaxValue) )	{	ret = "2524";	}
		else if( (FRPinYPos < MinValue) || (FRPinYPos > StrToFloat(PosData->Value["APLIMIT"]["FRCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2525";	}
		else if( (RLPinXPos < MinValue) || (RLPinXPos > StrToFloat(PosData->Value["APLIMIT"]["RLCard"]["PrbCardXLimit"]) + MaxValue) )	{	ret = "2526";	}
		else if( (RLPinYPos < MinValue) || (RLPinYPos > StrToFloat(PosData->Value["APLIMIT"]["RLCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2527";	}
		else if( (RRPinXPos < MinValue) || (RRPinXPos > StrToFloat(PosData->Value["APLIMIT"]["RRCard"]["PrbCardXLimit"]) + MaxValue) )	{	ret = "2530";	}
		else if( (RRPinYPos < MinValue) || (RRPinYPos > StrToFloat(PosData->Value["APLIMIT"]["RRCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2531";	}
	}
	else if( EqpType == Mode_6Head )
	{
		if( (FLPinXPos < MinValue) || (FLPinXPos > StrToFloat(PosData->Value["APLIMIT"]["FLCard"]["PrbCardXLimit"]) + MaxValue) )		{	ret = "2520";	}
		else if( (FLPinYPos < MinValue) || (FLPinYPos > StrToFloat(PosData->Value["APLIMIT"]["FLCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2521";	}
		else if( (FCPinXPos < MinValue) || (FCPinXPos > StrToFloat(PosData->Value["APLIMIT"]["FCCard"]["PrbCardXLimit"]) + MaxValue) )	{	ret = "2522";	}
		else if( (FCPinYPos < MinValue) || (FCPinYPos > StrToFloat(PosData->Value["APLIMIT"]["FCCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2523";	}
		else if( (FRPinXPos < MinValue) || (FRPinXPos > StrToFloat(PosData->Value["APLIMIT"]["FRCard"]["PrbCardXLimit"]) + MaxValue) )	{	ret = "2524";	}
		else if( (FRPinYPos < MinValue) || (FRPinYPos > StrToFloat(PosData->Value["APLIMIT"]["FRCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2525";	}
		else if( (RLPinXPos < MinValue) || (RLPinXPos > StrToFloat(PosData->Value["APLIMIT"]["RLCard"]["PrbCardXLimit"]) + MaxValue) )	{	ret = "2526";	}
		else if( (RLPinYPos < MinValue) || (RLPinYPos > StrToFloat(PosData->Value["APLIMIT"]["RLCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2527";	}
		else if( (RCPinXPos < MinValue) || (RCPinXPos > StrToFloat(PosData->Value["APLIMIT"]["RCCard"]["PrbCardXLimit"]) + MaxValue) )	{	ret = "2528";	}
		else if( (RCPinYPos < MinValue) || (RCPinYPos > StrToFloat(PosData->Value["APLIMIT"]["RCCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2529";	}
		else if( (RRPinXPos < MinValue) || (RRPinXPos > StrToFloat(PosData->Value["APLIMIT"]["RRCard"]["PrbCardXLimit"]) + MaxValue) )	{	ret = "2530";	}
		else if( (RRPinYPos < MinValue) || (RRPinYPos > StrToFloat(PosData->Value["APLIMIT"]["RRCard"]["PrbCardYLimit"]) + MaxValue) )	{	ret = "2531";	}
	}

	if( (ThetaPos < MinValue) || (ThetaPos > StrToFloat(PosData->Value["APLIMIT"]["Theta"]["ThetaPLimit"]) + MaxValue) )		{	ret = "2540";	}

	else if( (Lift1Pos < MinValue) || (Lift1Pos > StrToFloat(PosData->Value["APLIMIT"]["Lift"]["LiftPLimit"]) + MaxValue) )		{	ret = "2541";	}
	else if( (Lift2Pos < MinValue) || (Lift2Pos > StrToFloat(PosData->Value["APLIMIT"]["Lift"]["LiftPLimit"]) + MaxValue) )		{	ret = "2542";	}

	if( ret != "" )	{	LogEqp->AddLog("[_AutoLinear][SteppingMotorStepOutCheck] Return ret = " + ret);	}
	return ret;
}
//----------------------------------------------------------------------------
//---------------------------HeadTurn-----------------------------------------
//void _fastcall _AutoLinear::AutoScalePositionMove(_JobData *Data)
//{
//	int TimeOut = 0;
//
//	float PosX = 0.0;
//	float PosY = 0.0;
//	float CmrZ = 0.0;
//	float Theta = 0.0;
//	float speed = 0.0;
//
//	String Code = "";
//
//	String sHeadType 	= Data->Variable["HEADTYPE"];	//FL,FR,RL,RR
//	String sHeadAngle 	= Data->Variable["HEADANGLE"];	//0, 90
//	String sPosition	= Data->Variable["POSITION"];	//P1(Rear), P2(Center), P3(Front)
//
//	if( AutoStage->CheckRobotArmIn(Code) == true )
//	{
//		LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Robot Arim In Check NG");
//	}
//	else if( AutoStage->CheckClampDown(Code) == false )
//	{
//		LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] CheckClampDown check NG");
//	}
//
//	if( Code != "" )
//	{
//		Data->Alarm(Code);
//		return;
//	}
//
//	switch( Data->Seq )
//	{
//		case 0 :
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] AutoScalePositionMove Start ------");
//            sCmrName = "";
//
//			JobDataList->Variable["RecipeLoad"]["Name"] = "SCALE";
//			JobDataList->Start("RecipeLoad");
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Vision Recipe Load : SCALE");
//
//    		Data->Inc();
//		break;
//
//		case 1 :
//			if( JobDataList->GetState("RecipeLoad") == jbsError )
//			{
//				LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Vision Recipe Load - ERROR");
//    			Data->Alarm("3010");
//				break;
//			}
//			if( JobDataList->GetState("RecipeLoad") == jbsNone )
//			{
//				LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Vision Recipe Load - OK");
//				Data->Inc();
//				break;
//			}
//		break;
//
//		case 2 :
//			if (IsMovingLinear() == true ) break;
//			if (AutoStage->IsMovingStage()  == true ) break;
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Linear Safety Position Move Start");
//
//			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
//			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
//			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
//			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
//			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
//			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
//			JobDataList->Start("MoveLinearAll");
//			Data->Seq++;
//		break;
//
//		case 3 :
//			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Linear Safety Position Move Finish");
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] ALLHeadAngleChange Start");
//
//			JobDataList->Variable["ALLHeadAngleChange"]["ANGLE"] = sHeadAngle;
//			JobDataList->Start("ALLHeadAngleChange");
//			Data->Seq++;
//		break;
//
//		case 4 :
//			if( JobDataList->GetState("ALLHeadAngleChange") != jbsNone ) break;
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] ALLHeadAngleChange Finish");
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] MoveThetaMotor Start");
//
//			speed = StrToFloat(SpeedData->Value["STAGE"]["Theta Move"]["Value"]);
//			HWEngine->Speed ["STAGE_THETA"] = speed;
//
//			Theta = StrToFloatDef(PosData->GetAttribute("DATASECTION|SCALE","Position", "theta"),7000);
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Theta speed : " + FloatToStr(speed) + ", pos : " + FloatToStr(Theta) );
//			JobDataList->Variable["MoveThetaMotor"]["NewPos"] = Theta;
//			JobDataList->Start("MoveThetaMotor");
//
//			Data->Seq++;
//		break;
//
//		case 5 :
//			if( JobDataList->GetState("MoveThetaMotor") != jbsNone ) break;
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] MoveThetaMotor Finish");
//
//			if( sPosition == "P1" )	//Rear Position
//			{
//				if( sHeadAngle == "0" )
//				{
//					PosX = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_Pos1", "Angle_ScalePosX"));
//					PosY = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_Pos1", "Angle_ScalePosY"));
//					if( sHeadType == "RR" )
//					{
//						PosX +=	s_StageNavi.RL_OffsetX + s_StageNavi.RR_OffsetX;
//						PosY +=	s_StageNavi.RL_OffsetY + s_StageNavi.RR_OffsetY;
//					}
//				}
//				else
//				{
//					PosX = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_Pos1", "Angle_ScalePosX"));
//					PosY = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_Pos1", "Angle_ScalePosY"));
//					if( sHeadType == "RR" )
//					{
//						PosX +=	s_StageNavi.RL_OffsetX_90 + s_StageNavi.RR_OffsetX_90;
//						PosY +=	s_StageNavi.RL_OffsetY_90 + s_StageNavi.RR_OffsetY_90;
//					}
//				}
//
//				if( sHeadType == "RL" )
//				{
//					JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RL"] = PosX;
//					JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RG"] = PosY;
//				}
//				else	//RR
//				{
//					JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RR"] = PosX;
//					JobDataList->Variable["MoveLinearAll"]["RG"] = PosY;
//				}
//			}
//			else if( sPosition == "P2" )	//Center Position
//			{
//				if( sHeadAngle == "0" )
//				{
//					PosX = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_Pos2", "Angle_ScalePosX"));
//					PosY = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_Pos2", "Angle_ScalePosY"));
//				}
//				else
//				{
//					PosX = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_Pos2", "Angle_ScalePosX"));
//					PosY = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_Pos2", "Angle_ScalePosY"));
//                }
//
//				if( sHeadType == "FL" )
//				{
//					JobDataList->Variable["MoveLinearAll"]["FL"] = PosX;
//					JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FG"] = PosY;
//					JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
//				}
//				else if( sHeadType == "FR" )
//				{
//					JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FR"] = PosX + s_StageNavi.FR_OffsetX;
//					JobDataList->Variable["MoveLinearAll"]["FG"] = PosY + s_StageNavi.FR_OffsetY;
//					JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
//				}
//				else if( sHeadType == "RL" )
//				{
//					JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RL"] = PosX + s_StageNavi.RL_OffsetX;
//					JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RG"] = PosY + s_StageNavi.RL_OffsetY;
//				}
//				else if( sHeadType == "RR" )
//				{
//					JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RR"] = PosX + s_StageNavi.RR_OffsetX;
//					JobDataList->Variable["MoveLinearAll"]["RG"] = PosY + s_StageNavi.RR_OffsetY;
//				}
//			}
//			else	//Front Position
//			{
//				if( sHeadAngle == "0" )
//				{
//					PosX = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_Pos3", "Angle_ScalePosX"));
//					PosY = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_Pos3", "Angle_ScalePosY"));
//				}
//				else
//				{
//					PosX = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_Pos3", "Angle_ScalePosX"));
//					PosY = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_Pos3", "Angle_ScalePosY"));
//				}
//
//				if( sHeadType == "FL" )
//				{
//					JobDataList->Variable["MoveLinearAll"]["FL"] = PosX;
//					JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FG"] = PosY;
//					JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
//				}
//				else	//FR
//				{
//					JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["FR"] = PosX + s_StageNavi.FR_OffsetX;
//					JobDataList->Variable["MoveLinearAll"]["FG"] = PosY + s_StageNavi.FR_OffsetY;
//					JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
//					JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
//				}
//			}
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] sPosition : " + sPosition + ", sHeadAngle : " + sHeadAngle + ", sHeadType : " + sHeadType );
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] PosX : " + FloatToStr(PosX) + ", PosY : " + FloatToStr(PosY));
//			JobDataList->Start("MoveLinearAll");
//			Data->Seq++;
//		break;
//
//		case 6 :
//			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Linear Point Position Move Finish");
//			Data->Seq++;
//		break;
//
//		case 7 :
//			if( sPosition == "P1" )	//Rear Position
//			{
//				if( sHeadAngle == "0" )
//				{
//					if( sHeadType == "RL" )	{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_RLZ1", "Angle_ScaleZ"));	sCmrName = "REAR_LEFT_CAMERA";		}
//					else					{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_RRZ1", "Angle_ScaleZ"));	sCmrName = "REAR_RIGHT_CAMERA";		}
//				}
//				else
//				{
//					if( sHeadType == "RL" )	{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_RLZ1", "Angle_ScaleZ"));	sCmrName = "REAR_LEFT_CAMERA";		}
//					else					{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_RRZ1", "Angle_ScaleZ"));	sCmrName = "REAR_RIGHT_CAMERA";		}
//				}
//			}
//			else if( sPosition == "P2" )	//Center Position
//			{
//				if( sHeadAngle == "0" )
//				{
//					if( sHeadType == "FL" )			{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_FLZ2", "Angle_ScaleZ"));	sCmrName = "FRONT_LEFT_CAMERA";		}
//					else if( sHeadType == "FR" )	{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_FRZ2", "Angle_ScaleZ"));	sCmrName = "FRONT_RIGHT_CAMERA";	}
//					else if( sHeadType == "RL" )	{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_RLZ2", "Angle_ScaleZ"));	sCmrName = "REAR_LEFT_CAMERA";		}
//					else							{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_RRZ2", "Angle_ScaleZ"));	sCmrName = "REAR_RIGHT_CAMERA";		}
//				}
//				else
//				{
//					if( sHeadType == "FL" )			{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_FLZ2", "Angle_ScaleZ"));	sCmrName = "FRONT_LEFT_CAMERA";		}
//					else if( sHeadType == "FR" )	{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_FRZ2", "Angle_ScaleZ"));	sCmrName = "FRONT_RIGHT_CAMERA";	}
//					else if( sHeadType == "RL" )	{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_RLZ2", "Angle_ScaleZ"));	sCmrName = "REAR_LEFT_CAMERA";		}
//					else							{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_RRZ2", "Angle_ScaleZ"));	sCmrName = "REAR_RIGHT_CAMERA";		}
//				}
//			}
//			else	//Front Position
//			{
//				if( sHeadAngle == "0" )
//				{
//					if( sHeadType == "FL" )	{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_FLZ3", "Angle_ScaleZ"));	sCmrName = "FRONT_LEFT_CAMERA";		}
//					else					{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun0_FRZ3", "Angle_ScaleZ"));	sCmrName = "FRONT_RIGHT_CAMERA";	}
//				}
//				else
//				{
//					if( sHeadType == "FL" )	{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_FLZ3", "Angle_ScaleZ"));	sCmrName = "FRONT_LEFT_CAMERA";		}
//					else					{	CmrZ = StrToFloat(PosData->GetAttribute("DATASECTION|SCALE","Trun90_FRZ3", "Angle_ScaleZ"));	sCmrName = "FRONT_RIGHT_CAMERA";	}
//				}
//			}
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] sCmrName : " + sCmrName + ", CmrZ : " + FloatToStr(CmrZ) );
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Camera Move Start " );
//			HWEngine->Move[sCmrName]  = CmrZ;
//			Data->Seq++;
//		break;
//
//		case 8 :
//			if( HWEngine->IsMovingAll() == true ) break;
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] Camera Move Finish " );
//			JobDataList->Stop("FLGroupSearch");
//			JobDataList->Stop("FRGroupSearch");
//
//			if( EqpType == Mode_4Head || EqpType == Mode_6Head )
//			{
//				JobDataList->Stop("RLGroupSearch");
//				JobDataList->Stop("RRGroupSearch");
//			}
//			if( EqpType == Mode_6Head )
//			{
//				JobDataList->Stop("FCGroupSearch");
//				JobDataList->Stop("RCGroupSearch");
//            }
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] All Head GroupSearch Job Stop");
//
//			if( sCmrName == "FRONT_LEFT_CAMERA" )			{	JobDataList->Start("FLGroupSearch");	}
//			else if( sCmrName == "FRONT_RIGHT_CAMERA" )		{	JobDataList->Start("FRGroupSearch");	}
//			else if( sCmrName == "REAR_LEFT_CAMERA" )		{	JobDataList->Start("RLGroupSearch");	}
//			else if( sCmrName == "REAR_RIGHT_CAMERA" )		{	JobDataList->Start("RRGroupSearch");	}
//			else if( sCmrName == "FRONT_CENTER_CAMERA" )	{	JobDataList->Start("FCGroupSearch");	}
//			else if( sCmrName == "REAR_CENTER_CAMERA" )		{	JobDataList->Start("RCGroupSearch");	}
//
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] GroupSearch Job Start");
//			Data->Seq++;
//		break;
//
//		case 9 :
//			if( sCmrName == "FRONT_LEFT_CAMERA" )
//			{
//				if( JobDataList->GetState("FLGroupSearch") == jbsError )
//				{
//					LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] FL GroupSearch Error");
//					Data->Alarm("3052");
//					break;
//				}
//				if( JobDataList->GetState("FLGroupSearch") == jbsRun ) break;
//				LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] FL GroupSearch Job Finish");
//			}
//			else if( sCmrName == "FRONT_RIGHT_CAMERA" )
//			{
//				if( JobDataList->GetState("FRGroupSearch") == jbsError )
//				{
//					LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] FR GroupSearch Error");
//					Data->Alarm("3054");
//					break;
//				}
//				if( JobDataList->GetState("FRGroupSearch") == jbsRun ) break;
//				LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] FR GroupSearch Job Finish");
//			}
//			else if( sCmrName == "REAR_LEFT_CAMERA" )
//			{
//				if( JobDataList->GetState("RLGroupSearch") == jbsError )
//				{
//					LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] RL GroupSearch Error");
//					Data->Alarm("3055");
//					break;
//				}
//				if( JobDataList->GetState("RLGroupSearch") == jbsRun ) break;
//				LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] RL GroupSearch Job Finish");
//			}
//			else if( sCmrName == "REAR_RIGHT_CAMERA" )
//			{
//				if( JobDataList->GetState("RRGroupSearch") == jbsError )
//				{
//					LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] RR GroupSearch Error");
//					Data->Alarm("3057");
//					break;
//				}
//				if( JobDataList->GetState("RRGroupSearch") == jbsRun ) break;
//				LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] RR GroupSearch Job Finish");
//			}
//			Data->Seq++;
//		break;
//
//		case 10 :
//			LogEqp->AddLog("[_AutoLinear][AutoScalePositionMove] AutoScalePositionMove End ------");
//			Data->Stop();
//		break;
//	}
//}
//----------------------------------------------------------------------------

String _AutoLinear::GetHeadAngle( int iHead )
{
	if( HWEngine->IOExist["FL_PROBE_POSITION_0"] == false ) return "0";

	int iTurn = 0 ;
	switch( iHead )
	{
		case FL_HEAD :
			if( HWEngine->OnOff["FL_PROBE_POSITION_0"] == ioOn )  return "0";
			if( HWEngine->OnOff["FL_PROBE_POSITION_90"] == ioOn ) return "90";
		break;

		case FR_HEAD :
			if( HWEngine->OnOff["FR_PROBE_POSITION_0"] == ioOn )  return "0";
			if( HWEngine->OnOff["FR_PROBE_POSITION_90"] == ioOn ) return "90";
		break;

		case RL_HEAD :
			if( HWEngine->OnOff["RL_PROBE_POSITION_0"] == ioOn )  return "0";
			if( HWEngine->OnOff["RL_PROBE_POSITION_90"] == ioOn ) return "90";
		break;

		case RR_HEAD :
			if( HWEngine->OnOff["RR_PROBE_POSITION_0"] == ioOn )  return "0";
			if( HWEngine->OnOff["RR_PROBE_POSITION_90"] == ioOn ) return "90";
		break;
	}
}
//
//void _fastcall _AutoLinear::PINPRESSUREFLContact(_JobData *Data)
//{
//	String LogMsg = "";
//
//	float Speed = 0;
//	float ContactReady = 0;
//	float CurrentPos = 0;
//	float CotnactSpeed =  0;
//
//	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
//	HeadBlow = UpperCase(HeadBlow);
//
//	switch( Data->Seq )
//	{
//		case 0 :
//			if (IsMovingLinear() == true ) break;
//			if (AutoStage->IsMovingStage()  == true ) break;
//			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;
//
//			LogEqp->AddLog("[START]PINPRESSURE FL prober contact ------");
//
//			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
//			ContactReady = StrToFloat(PosData->Value["FRONT_LEFT_POS"]["Probe Card contact ready"]["Value"]);
//			CurrentPos = HWEngine->ReadLP["FRONT_LEFT_PROBER"];
//
//			HWEngine->Speed["FRONT_LEFT_PROBER"] = Speed  ;
//			LogMsg.sprintf(L"Front left prober Move speed set : %f", Speed);
//			LogEqp->AddLog(LogMsg);
//
//			if (ContactReady > CurrentPos )
//			{
//				HWEngine->Move["FRONT_LEFT_PROBER"] = ContactReady             ;
//				HWEngine->EdgeSet("FRONT_LEFT_PROBER", 3, true);
//				LogMsg.sprintf(L"Front left prober move to contact ready : %f", ContactReady);
//
//			}
//			else
//			{
//				LogMsg.sprintf(L"Front left prober move to contact ready skip : %f", CurrentPos);
//			}
//			LogEqp->AddLog(LogMsg);
//
//			Data->Seq++;
//		break;
//
//		case 1 :
//			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;
//			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
//
//			if( frmPinPressure != NULL )
//			{
//				if( true == frmPinPressure->m_bPinPressureStartFlag )  // 2021.10.20 EDIT BY OHBONG
//				{
//				   if( 1 == frmPinPressure->rgrpContactSpeed->ItemIndex )
//				   {
//					   CotnactSpeed = 0.1;
//				   }
//
//				   PinPressureComm[0]->Set_Value("Weighing_Start");
//				}
//			}
//
//			HWEngine->Speed["FRONT_LEFT_PROBER"] = CotnactSpeed;
//			HWEngine->EdgeSet("FRONT_LEFT_PROBER", 3, true);
//
//			LogMsg.sprintf(L"Front left prober Move speed set : %f", CotnactSpeed);
//			LogEqp->AddLog(LogMsg);
//
//			HWEngine->CMovePositive("FRONT_LEFT_PROBER");
//			LogEqp->AddLog("Front left prober Move to positive");
//
//			Data->Seq++;
//		break;
//
//		case 2 :
//			if (HWEngine->IsMoving["FRONT_LEFT_PROBER"] == true ) break;
//
//			LogMsg.sprintf(L"Front left prober contact finished : %f", HWEngine->ReadLP["FRONT_LEFT_PROBER"]);
//			LogEqp->AddLog(LogMsg);
//
//			EtcData->Contact("Front left");
//			TipCleaningData->CountInc("Front left contact");
//			GoldPlateData->CountInc("Front left contact");
//
//			LogEqp->AddLog("[END]PINPRESSURE FL prober contact ------");
//			Data->Stop();
//		break;
//	}
//}
//void _fastcall _AutoLinear::PINPRESSUREFCContact(_JobData *Data)
//{
//	String LogMsg = "";
//
//	float Speed = 0.0;
//	float ContactReady = 0.0;
//	float CurrentPos = 0.0;
//	float CotnactSpeed = 0.0;
//
//	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
//	HeadBlow = UpperCase(HeadBlow);
//
//	switch( Data->Seq )
//	{
//		case 0 :
//			if (IsMovingLinear() == true ) break;
//			if (AutoStage->IsMovingStage()  == true ) break;
//			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;
//
//			LogEqp->AddLog("[START]PINPRESSURE FC prober contact ------");
//
//			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
//			ContactReady = StrToFloat(PosData->Value["FRONT_CENTER_POS"]["Probe Card contact ready"]["Value"]);
//			CurrentPos = HWEngine->ReadLP["FRONT_CENTER_PROBER"];
//
//			HWEngine->Speed["FRONT_CENTER_PROBER"] = Speed  ;
//			LogMsg.sprintf(L"FC prober Move speed set : %f", Speed);
//    		LogEqp->AddLog(LogMsg);
//
//    		if (ContactReady > CurrentPos )
//    		{
//				HWEngine->Move["FRONT_CENTER_PROBER"] = ContactReady             ;
//				LogMsg.sprintf(L"FC prober move to contact ready : %f", ContactReady);
//    		}
//    		else
//    		{
//				LogMsg.sprintf(L"FC prober move to contact ready skip : %f", CurrentPos);
//    		}
//    		LogEqp->AddLog(LogMsg);
//
//			Data->Seq++;
//		break;
//
//		case 1 :
//			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;
//
//			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
//
//			if( frmPinPressure != NULL )
//			{
//				if( true == frmPinPressure->m_bPinPressureStartFlag )    // 2021.10.20 EDIT BY OHBONG
//				{
//				   if( 1 == frmPinPressure->rgrpContactSpeed->ItemIndex )
//				   {
//			    	   CotnactSpeed = 0.1;
//			       }
//
//				   PinPressureComm[0]->Set_Value("Weighing_Start");
//				}
//			}
//			HWEngine->Speed["FRONT_CENTER_PROBER"] = CotnactSpeed;
//    		HWEngine->EdgeSet("FRONT_CENTER_PROBER", 3, true);
//
//			LogMsg.sprintf(L"FC prober Move speed set : %f", CotnactSpeed);
//			LogEqp->AddLog(LogMsg);
//
//			HWEngine->CMovePositive("FRONT_CENTER_PROBER");
//			LogEqp->AddLog("FC prober Move to positive");
//
//			Data->Seq++;
//		break;
//
//		case 2 :
//			if (HWEngine->IsMoving["FRONT_CENTER_PROBER"] == true ) break;
//
//			LogMsg.sprintf(L"FC prober contact finished : %f", HWEngine->ReadLP["FRONT_CENTER_PROBER"]);
//			LogEqp->AddLog(LogMsg);
//
//			EtcData->Contact("Front center");
//			TipCleaningData->CountInc("Front center contact");
//			GoldPlateData->CountInc("Front center contact");
//			LogEqp->AddLog("[END]PINPRESSURE FC prober contact ------");
//			Data->Stop();
//		break;
//	}
//}
//
//void _fastcall _AutoLinear::PINPRESSUREFRContact(_JobData *Data)
//{
//	String LogMsg = "";
//
//	float Speed = 0;
//	float ContactReady = 0;
//	float CurrentPos = 0;
//	float CotnactSpeed =  0;
//
//	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
//	HeadBlow = UpperCase(HeadBlow);
//
//	switch( Data->Seq )
//	{
//		case 0 :
//			if (IsMovingLinear() == true ) break;
//			if (AutoStage->IsMovingStage()  == true ) break;
//			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;
//
//			LogEqp->AddLog("[START]PINPRESSURE FR prober contact ------");
//
//			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
//			ContactReady = StrToFloat(PosData->Value["FRONT_RIGHT_POS"]["Probe Card contact ready"]["Value"]);
//			CurrentPos = HWEngine->ReadLP["FRONT_RIGHT_PROBER"];
//
//			HWEngine->Speed["FRONT_RIGHT_PROBER"] = Speed  ;
//
//			LogMsg.sprintf(L"Front right prober Move speed set : %f", Speed);
//			LogEqp->AddLog(LogMsg);
//
//			if (ContactReady > CurrentPos )
//			{
//				HWEngine->Move["FRONT_RIGHT_PROBER"] = ContactReady             ;
//				HWEngine->EdgeSet("FRONT_RIGHT_PROBER", 3, true);
//				LogMsg.sprintf(L"Front right prober move to contact ready : %f", ContactReady);
//			}
//			else
//			{
//				LogMsg.sprintf(L"Front right prober move to contact ready skip : %f", CurrentPos);
//			}
//			LogEqp->AddLog(LogMsg);
//
//			Data->Seq++;
//		break;
//
//		case 1 :
//			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;
//
//			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
//
//
//			if( frmPinPressure != NULL )
//			{
//				if( true == frmPinPressure->m_bPinPressureStartFlag )    // 2021.10.20 EDIT BY OHBONG
//				{
//				   if( 1 == frmPinPressure->rgrpContactSpeed->ItemIndex )
//				   {
//			    	   CotnactSpeed = 0.1;
//			       }
//
//				   PinPressureComm[0]->Set_Value("Weighing_Start");
//				}
//			}
//			HWEngine->Speed["FRONT_RIGHT_PROBER"] = CotnactSpeed;
//
//			LogMsg.sprintf(L"Front right prober Move speed set : %f", CotnactSpeed);
//			LogEqp->AddLog(LogMsg);
//
//			HWEngine->CMovePositive("FRONT_RIGHT_PROBER");
//			HWEngine->EdgeSet("FRONT_RIGHT_PROBER", 3, true);
//
//			LogEqp->AddLog("Front right prober Move to positive");
//
//			Data->Seq++;
//		break;
//
//		case 2 :
//			if (HWEngine->IsMoving["FRONT_RIGHT_PROBER"] == true ) break;
//
//			LogMsg.sprintf(L"Front right prober contact finished : %f", HWEngine->ReadLP["FRONT_RIGHT_PROBER"]);
//			LogEqp->AddLog(LogMsg);
//
//			EtcData->Contact("Front right");
//			TipCleaningData->CountInc("Front right contact");
//			GoldPlateData->CountInc("Front right contact");
//			LogEqp->AddLog("[END]PINPRESSURE FR prober contact ------");
//			Data->Stop();
//		break;
//	}
//}
//
//void _fastcall _AutoLinear::PINPRESSURERLContact(_JobData *Data)
//{
//	String LogMsg = "";
//
//	float Speed = 0;
//	float ContactReady = 0;
//	float CurrentPos = 0;
//	float CotnactSpeed =  0;
//
//	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
//	HeadBlow = UpperCase(HeadBlow);
//
//	switch( Data->Seq )
//	{
//		case 0 :
//			if (IsMovingLinear() == true ) break;
//			if (AutoStage->IsMovingStage()  == true ) break;
//			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
//
//			LogEqp->AddLog("[START]PINPRESSURE RL prober contact ------");
//
//			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
//			ContactReady = StrToFloat(PosData->Value["REAR_LEFT_POS"]["Probe Card contact ready"]["Value"]);
//			CurrentPos = HWEngine->ReadLP["REAR_LEFT_PROBER"];
//
//			HWEngine->Speed["REAR_LEFT_PROBER"] = Speed  ;
//
//    		LogMsg.sprintf(L"Rear left prober Move speed set : %f", Speed);
//    		LogEqp->AddLog(LogMsg);
//
//    		if (ContactReady > CurrentPos )
//    		{
//    			HWEngine->Move["REAR_LEFT_PROBER"] = ContactReady             ;
//    			LogMsg.sprintf(L"Rear left prober move to contact ready : %f", ContactReady);
//    		}
//    		else
//    		{
//    			LogMsg.sprintf(L"Rear left prober move to contact ready skip : %f", CurrentPos);
//    		}
//    		LogEqp->AddLog(LogMsg);
//
//    		Data->Seq++;
//		break;
//
//		case 1 :
//			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
//
//			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
//
//			if( frmPinPressure != NULL )
//			{
//
//			    if( true == frmPinPressure->m_bPinPressureStartFlag )    // 2021.10.20 EDIT BY OHBONG
//				{
//			       if( 1 == frmPinPressure->rgrpContactSpeed->ItemIndex )
//			       {
//			    	   CotnactSpeed = 0.1;
//			       }
//
//				   PinPressureComm[1]->Set_Value("Weighing_Start");
//				}
//			}
//			HWEngine->Speed["REAR_LEFT_PROBER"] = CotnactSpeed;
//    		HWEngine->EdgeSet("REAR_LEFT_PROBER", 3, true);
//
//			LogMsg.sprintf(L"Rear left prober Move speed set : %f", CotnactSpeed);
//    		LogEqp->AddLog(LogMsg);
//
//    		HWEngine->CMovePositive("REAR_LEFT_PROBER");
//    		LogEqp->AddLog("Rear left prober Move to positive");
//
//			Data->Seq++;
//		break;
//
//		case 2 :
//			if (HWEngine->IsMoving["REAR_LEFT_PROBER"] == true ) break;
//
//			if( CheckRLContact() == false ) break;
//
//			LogMsg.sprintf(L"Rear left prober contact finished : %f", HWEngine->ReadLP["REAR_LEFT_PROBER"]);
//    		LogEqp->AddLog(LogMsg);
//
//    		EtcData->Contact("Rear left");
//    		TipCleaningData->CountInc("Rear left contact");
//			GoldPlateData->CountInc("Rear left contact");
//
//			LogEqp->AddLog("[END]PINPRESSURE RL prober contact ------");
//    		Data->Stop();
//		break;
//	}
//}
////---------------------------------------------------------------------------
//
//void _fastcall _AutoLinear::PINPRESSURERCContact(_JobData *Data)
//{
//	String LogMsg = "";
//
//	float Speed = 0.0;
//	float ContactReady = 0.0;
//	float CurrentPos = 0.0;
//	float CotnactSpeed = 0.0;
//
//	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
//	HeadBlow = UpperCase(HeadBlow);
//
//	switch( Data->Seq )
//	{
//		case 0 :
//            if (IsMovingLinear() == true ) break;
//			if (AutoStage->IsMovingStage()  == true ) break;
//			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;
//
//			LogEqp->AddLog("[START]PINPRESSURE RC prober contact ------");
//
//			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
//			ContactReady = StrToFloat(PosData->Value["REAR_CENTER_POS"]["Probe Card contact ready"]["Value"]);
//			CurrentPos = HWEngine->ReadLP["REAR_CENTER_PROBER"];
//
//			HWEngine->Speed["REAR_CENTER_PROBER"] = Speed  ;
//
//			LogMsg.sprintf(L"RC prober Move speed set : %f", Speed);
//			LogEqp->AddLog(LogMsg);
//
//			if (ContactReady > CurrentPos )
//			{
//    			HWEngine->Move["REAR_CENTER_PROBER"] = ContactReady             ;
//				LogMsg.sprintf(L"RC prober move to contact ready : %f", ContactReady);
//    		}
//    		else
//			{
//				LogMsg.sprintf(L"RC prober move to contact ready skip : %f", CurrentPos);
//    		}
//    		LogEqp->AddLog(LogMsg);
//
//    		Data->Seq++;
//		break;
//
//		case 1 :
//			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;
//
//			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
//
//			if( frmPinPressure != NULL )
//			{
//			    if( true == frmPinPressure->m_bPinPressureStartFlag )    // 2021.10.20 EDIT BY OHBONG
//				{
//			       if( 1 == frmPinPressure->rgrpContactSpeed->ItemIndex )
//			       {
//			    	   CotnactSpeed = 0.1;
//			       }
//
//				   PinPressureComm[1]->Set_Value("Weighing_Start");
//				}
//			}
//			HWEngine->Speed["REAR_CENTER_PROBER"] = CotnactSpeed;
//    		HWEngine->EdgeSet("REAR_CENTER_PROBER", 3, true);
//
//			LogMsg.sprintf(L"RC prober Move speed set : %f", CotnactSpeed);
//			LogEqp->AddLog(LogMsg);
//
//    		HWEngine->CMovePositive("REAR_CENTER_PROBER");
//			LogEqp->AddLog("RC prober Move to positive");
//
//			Data->Seq++;
//		break;
//
//		case 2 :
//			if (HWEngine->IsMoving["REAR_CENTER_PROBER"] == true ) break;
//
//			LogMsg.sprintf(L"RC prober contact finished : %f", HWEngine->ReadLP["REAR_CENTER_PROBER"]);
//    		LogEqp->AddLog(LogMsg);
//
//			EtcData->Contact("Rear center");
//			TipCleaningData->CountInc("Rear center contact");
//			GoldPlateData->CountInc("Rear center contact");
//
//			LogEqp->AddLog("[END]PINPRESSURE RC prober contact ------");
//			Data->Stop();
//		break;
//	}
//}
////---------------------------------------------------------------------------
//
//void _fastcall _AutoLinear::PINPRESSURERRContact(_JobData *Data)
//{
//	String LogMsg = "";
//
//	float Speed = 0;
//	float ContactReady = 0;
//	float CurrentPos = 0;
//	float CotnactSpeed =  0;
//
//	String HeadBlow = PosData->Value["ETC"]["HeadAirBlow"]["Value"] ;
//	HeadBlow = UpperCase(HeadBlow);
//
//	switch( Data->Seq )
//	{
//		case 0 :
//			if (IsMovingLinear() == true ) break;
//			if (AutoStage->IsMovingStage()  == true ) break;
//			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;
//
//			LogEqp->AddLog("[START]PINPRESSURE RR prober contact ------");
//
//			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
//			ContactReady = StrToFloat(PosData->Value["REAR_RIGHT_POS"]["Probe Card contact ready"]["Value"]);
//			CurrentPos = HWEngine->ReadLP["REAR_RIGHT_PROBER"];
//
//			HWEngine->Speed["REAR_RIGHT_PROBER"] = Speed  ;
//
//    		LogMsg.sprintf(L"Rear right prober Move speed set : %f", Speed);
//    		LogEqp->AddLog(LogMsg);
//
//    		if (ContactReady > CurrentPos )
//    		{
//    			HWEngine->Move["REAR_RIGHT_PROBER"] = ContactReady             ;
//    			LogMsg.sprintf(L"Rear right prober move to contact ready : %f", ContactReady);
//    		}
//    		else
//    		{
//    			LogMsg.sprintf(L"Rear right prober move to contact ready skip : %f", CurrentPos);
//    		}
//    		LogEqp->AddLog(LogMsg);
//
//    		Data->Seq++;
//		break;
//
//		case 1 :
//			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;
//
//			CotnactSpeed =  StrToFloat(SpeedData->Value["HEAD"]["Probe Card Contact"]["Value"]);
//
//			if( frmPinPressure != NULL )
//			{
//			    if( true == frmPinPressure->m_bPinPressureStartFlag )    // 2021.10.20 EDIT BY OHBONG
//				{
//			       if( 1 == frmPinPressure->rgrpContactSpeed->ItemIndex )
//			       {
//			    	   CotnactSpeed = 0.1;
//			       }
//
//				   PinPressureComm[1]->Set_Value("Weighing_Start");
//				}
//			}
//    		HWEngine->Speed["REAR_RIGHT_PROBER"] = CotnactSpeed;
//    		HWEngine->EdgeSet("REAR_RIGHT_PROBER", 3, true);
//
//    		LogMsg.sprintf(L"Rear right prober Move speed set : %f", CotnactSpeed);
//    		LogEqp->AddLog(LogMsg);
//
//    		HWEngine->CMovePositive("REAR_RIGHT_PROBER");
//    		LogEqp->AddLog("Rear right prober Move to positive");
//
//    		Data->Seq++;
//		break;
//
//		case 2 :
//			if (HWEngine->IsMoving["REAR_RIGHT_PROBER"] == true ) break;
//
//			if( CheckRRContact() == false ) break;
//
//    		LogMsg.sprintf(L"Rear right prober contact finished : %f", HWEngine->ReadLP["REAR_RIGHT_PROBER"]);
//    		LogEqp->AddLog(LogMsg);
//
//    		EtcData->Contact("Rear right");
//    		TipCleaningData->CountInc("Rear right contact");
//			GoldPlateData->CountInc("Rear right contact");
//
//			LogEqp->AddLog("[END]PINPRESSURE RR prober contact ------");
//    		Data->Stop();
//		break;
//	}
//}
