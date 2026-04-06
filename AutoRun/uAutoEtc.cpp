//---------------------------------------------------------------------------

#pragma hdrstop

#include "uAutoEtc.h"

#include "uLogCommon.h"
#include "uXMLPosData.h"
#include "uAutoTester.h"
#include "uDCMotorControl.h"
#include "uHWEngineObject.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

_AutoEtc *AutoEtc;

__fastcall _AutoEtc::_AutoEtc()
{
	JobDataList->Add("TestAlarm", jbl10, &TestAlarm);
	JobDataList->AddVariable("TestAlarm", "Code", "");

	JobDataList->Add("FLPinLRA", jbl10, &FLPinLRA);
	JobDataList->Add("FRPinLRA", jbl10, &FRPinLRA);
	JobDataList->Add("RLPinLRA", jbl10, &RLPinLRA);
	JobDataList->Add("RRPinLRA", jbl10, &RRPinLRA);

	JobDataList->AddVariable("FLPinLRA", "Time", 1);
	JobDataList->AddVariable("FLPinLRA", "Intensity", 1);
	JobDataList->AddVariable("FRPinLRA", "Time", 1);
	JobDataList->AddVariable("FRPinLRA", "Intensity", 1);
	JobDataList->AddVariable("RLPinLRA", "Time", 1);
	JobDataList->AddVariable("RLPinLRA", "Intensity", 1);
	JobDataList->AddVariable("RRPinLRA", "Time", 1);
	JobDataList->AddVariable("RRPinLRA", "Intensity", 1);
}
//---------------------------------------------------------------------------

__fastcall _AutoEtc::~_AutoEtc()
{

}
//---------------------------------------------------------------------------

void __fastcall _AutoEtc::TestAlarm(_JobData *Data)
{
	String Code = Data->Variable["Code"];
	Data->Stop();
	Data->Alarm(Code);
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin LRA (진동 )
void __fastcall _AutoEtc::FLPinLRA(_JobData* Data)
{
	int time = 1;
	int intensity = 1;

	switch( Data->Seq )
	{
		case 0 :
			time = Data->Variable["Time"];
			intensity = Data->Variable["Intensity"];

//			HWEngine->OnOff["FL_AIR_BLOW"] = ioOn;
//			HWEngine->OnOff["FL_HEATING_SOL"] = ioOn;

			DCMCTRL->SetPinLRA(PIN_FRONT_LEFT, time, intensity);
			Data->Seq++;
		break;

		case 1 :
			time = Data->Variable["Time"];
			intensity = Data->Variable["Intensity"];

			Data->SetTimeOut(time * 600);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckTimeOut() == false ) break;

			Data->Seq++;
		break;

		case 3 :
//			HWEngine->OnOff["FL_AIR_BLOW"] = ioOff;
//			HWEngine->OnOff["FL_HEATING_SOL"] = ioOff;
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin LRA (진동 )
// time : 1 ~ 9( 1 per 0.5 sec ) , intensity : 1 ~ 99 %
void __fastcall _AutoEtc::FRPinLRA(_JobData* Data)
{
	int time = 1;
	int intensity = 1;

	switch( Data->Seq )
	{
		case 0 :
			time = Data->Variable["Time"];
			intensity = Data->Variable["Intensity"];

//			HWEngine->OnOff["FR_AIR_BLOW"] = ioOn;
//			HWEngine->OnOff["FR_HEATING_SOL"] = ioOn;
			DCMCTRL->SetPinLRA(PIN_FRONT_RIGHT, time, intensity);
			Data->Seq++;
		break;

		case 1 :
			time = Data->Variable["Time"];
			intensity = Data->Variable["Intensity"];

			Data->SetTimeOut(time * 600);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckTimeOut() == false ) break;

			Data->Seq++;
		break;

		case 3 :
//			HWEngine->OnOff["FR_AIR_BLOW"] = ioOff;
//			HWEngine->OnOff["FR_HEATING_SOL"] = ioOff;
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin LRA (진동 )
void __fastcall _AutoEtc::RLPinLRA(_JobData* Data)
{
	int time = 1;
	int intensity = 1;

	switch( Data->Seq )
	{
		case 0 :
			time = Data->Variable["Time"];
			intensity = Data->Variable["Intensity"];

//			HWEngine->OnOff["RL_AIR_BLOW"] = ioOn;
//			HWEngine->OnOff["RL_HEATING_SOL"] = ioOn;
			DCMCTRL->SetPinLRA(PIN_REAR_LEFT, time, intensity);
			Data->Seq++;
		break;

		case 1 :
			time = Data->Variable["Time"];
			intensity = Data->Variable["Intensity"];

			Data->SetTimeOut(time * 600);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckTimeOut() == false ) break;

			Data->Seq++;
		break;

		case 3 :
//			HWEngine->OnOff["RL_AIR_BLOW"] = ioOff;
//			HWEngine->OnOff["RL_HEATING_SOL"] = ioOff;
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin LRA (진동 )
void __fastcall _AutoEtc::RRPinLRA(_JobData* Data)
{
	int time = 1;
	int intensity = 1;

	switch( Data->Seq )
	{
		case 0 :
			time = Data->Variable["Time"];
			intensity = Data->Variable["Intensity"];

//			HWEngine->OnOff["RR_AIR_BLOW"] = ioOn;
//			HWEngine->OnOff["RR_HEATING_SOL"] = ioOn;
			DCMCTRL->SetPinLRA(PIN_REAR_RIGHT, time, intensity);
			Data->Seq++;
		break;

		case 1 :
			time = Data->Variable["Time"];
			intensity = Data->Variable["Intensity"];

			Data->SetTimeOut(time * 600);
			Data->Seq++;
		break;

		case 2 :
			if( Data->CheckTimeOut() == false ) break;

			Data->Seq++;
		break;

		case 3 :
//			HWEngine->OnOff["RR_AIR_BLOW"] = ioOff;
//			HWEngine->OnOff["RR_HEATING_SOL"] = ioOff;
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

