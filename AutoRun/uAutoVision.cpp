//---------------------------------------------------------------------------

#pragma hdrstop

#include "uAutoVision.h"
#include "uCommon.h"

#include "uLogCommon.h"
// Kevin Simulation Mode
#include "uHWCommon.h"
#include "uHWEngineObject.h"
#include "uDCMotorControl.h"

#include "uXMLPosData.h"
#include "uXMLSpeedData.h"
#include "uXMLTimeData.h"
#include "uXMLOptionData.h"
#include "uXMLRunData.h"

#include "clsPinBlobMng.h"

#include <inifiles.hpp>
#include <memory>

// jhcho
#include "uFrmMain.h"
#include "uFrmAutoRun.h"
#include "dm_MCC.h"


//---------------------------------------------------------------------------
#pragma package(smart_init)

S_ROUGHNESS_PARAM s_RoughnessParam;

_AutoVision *AutoVision;
//---------------------------------------------------------------------------

_AutoVision::_AutoVision()
{
	LoadConfig();

	CrSection  = new TCriticalSection;

	JobDataList->Add("FLGroupSearch"        , jbl10      , &FLGroupSearch         );
	JobDataList->Add("FRGroupSearch"        , jbl10      , &FRGroupSearch         );
	JobDataList->Add("RLGroupSearch"        , jbl10      , &RLGroupSearch         );
	JobDataList->Add("RRGroupSearch"        , jbl10      , &RRGroupSearch         );
	JobDataList->AddVariable("FLGroupSearch", "RETURN", 0);
	JobDataList->AddVariable("FLGroupSearch", "MATCH_RATE_SOURCE", "");
	JobDataList->AddVariable("FLGroupSearch", "MATCH_RATE_TARGET", "");
	JobDataList->AddVariable("FRGroupSearch", "RETURN", 0);
	JobDataList->AddVariable("FRGroupSearch", "MATCH_RATE_SOURCE", "");
	JobDataList->AddVariable("FRGroupSearch", "MATCH_RATE_TARGET", "");
	JobDataList->AddVariable("RLGroupSearch", "RETURN", 0);
	JobDataList->AddVariable("RLGroupSearch", "MATCH_RATE_SOURCE", "");
	JobDataList->AddVariable("RLGroupSearch", "MATCH_RATE_TARGET", "");
	JobDataList->AddVariable("RRGroupSearch", "RETURN", 0);
	JobDataList->AddVariable("RRGroupSearch", "MATCH_RATE_SOURCE", "");
	JobDataList->AddVariable("RRGroupSearch", "MATCH_RATE_TARGET", "");

	JobDataList->Add("FLLinearPoint"        , jbl10      , &FLLinearPoint     );
	JobDataList->Add("FRLinearPoint"        , jbl10      , &FRLinearPoint     );
	JobDataList->Add("RLLinearPoint"        , jbl10      , &RLLinearPoint     );
	JobDataList->Add("RRLinearPoint"        , jbl10      , &RRLinearPoint     );

	JobDataList->Add("FLAlignMarkSearch"    , jbl10      , &FLAlignMarkSearch );
	JobDataList->Add("FRAlignMarkSearch"    , jbl10      , &FRAlignMarkSearch );
	JobDataList->Add("RLAlignMarkSearch"    , jbl10      , &RLAlignMarkSearch );
	JobDataList->Add("RRAlignMarkSearch"    , jbl10      , &RRAlignMarkSearch );

	JobDataList->Add("FLPadSearch"        , jbl10      , &FLPadSearch          );
	JobDataList->Add("FRPadSearch"        , jbl10      , &FRPadSearch          );
	JobDataList->Add("RLPadSearch"        , jbl10      , &RLPadSearch          );
	JobDataList->Add("RRPadSearch"        , jbl10      , &RRPadSearch          );

	JobDataList->Add("RecipeLoad"         , jbl10      , &RecipeLoad          );
	JobDataList->AddVariable("RecipeLoad", "Name", "");

	JobDataList->Add("FLIlluminator"       , jbl10      , &FLIlluminator        );
	JobDataList->Add("FRIlluminator"       , jbl10      , &FRIlluminator        );
	JobDataList->Add("RLIlluminator"       , jbl10      , &RLIlluminator        );
	JobDataList->Add("RRIlluminator"       , jbl10      , &RRIlluminator        );
	JobDataList->Add("C5Illuminator"       , jbl10      , &C5Illuminator        );
	JobDataList->Add("C6Illuminator"       , jbl10      , &C6Illuminator        );
	JobDataList->Add("C7Illuminator"       , jbl10      , &C7Illuminator        );
	JobDataList->Add("C8Illuminator"       , jbl10      , &C8Illuminator        );

	JobDataList->Add("IlluminatorOn"       , jbl10      , &IlluminatorOn        );
	JobDataList->Add("IlluminatorOff"      , jbl10      , &IlluminatorOff       );

	JobDataList->Add("VCRIlluminatorOn"    , jbl10      , &VCRIlluminatorOn     );
	JobDataList->Add("VCRIlluminatorOff"   , jbl10      , &VCRIlluminatorOff    );

	JobDataList->AddVariable("FLIlluminator", "VALUE", 0);
	JobDataList->AddVariable("FRIlluminator", "VALUE", 0);
	JobDataList->AddVariable("RLIlluminator", "VALUE", 0);
	JobDataList->AddVariable("RRIlluminator", "VALUE", 0);
	JobDataList->AddVariable("C5Illuminator", "VALUE", 0);
	JobDataList->AddVariable("C6Illuminator", "VALUE", 0);
	JobDataList->AddVariable("C7Illuminator", "VALUE", 0);
	JobDataList->AddVariable("C8Illuminator", "VALUE", 0);

	JobDataList->AddVariable("FLAlignMarkSearch", "RETURN", 0);
	JobDataList->AddVariable("FLAlignMarkSearch", "XOffset", 0);
	JobDataList->AddVariable("FLAlignMarkSearch", "YOffset", 0);

	JobDataList->AddVariable("FRAlignMarkSearch", "RETURN", 0);
	JobDataList->AddVariable("FRAlignMarkSearch", "XOffset", 0);
	JobDataList->AddVariable("FRAlignMarkSearch", "YOffset", 0);

	JobDataList->AddVariable("RLAlignMarkSearch", "RETURN", 0);
	JobDataList->AddVariable("RLAlignMarkSearch", "XOffset", 0.0);
	JobDataList->AddVariable("RLAlignMarkSearch", "YOffset", 0.0);

	JobDataList->AddVariable("RRAlignMarkSearch", "RETURN", 0);
	JobDataList->AddVariable("RRAlignMarkSearch", "XOffset", 0);
	JobDataList->AddVariable("RRAlignMarkSearch", "YOffset", 0);


	JobDataList->Add("FLSaveImage"       , jbl10      , &FLSaveImage );
	JobDataList->Add("FRSaveImage"       , jbl10      , &FRSaveImage );
	JobDataList->Add("RLSaveImage"       , jbl10      , &RLSaveImage );
	JobDataList->Add("RRSaveImage"       , jbl10      , &RRSaveImage );

	JobDataList->AddVariable("FLSaveImage", "IMGNAME", "");
	JobDataList->AddVariable("FRSaveImage", "IMGNAME", "");
	JobDataList->AddVariable("RLSaveImage", "IMGNAME", "");
	JobDataList->AddVariable("RRSaveImage", "IMGNAME", "");

	JobDataList->Add("FLUMSearch"       , jbl10      , &FLUMSearch );
	JobDataList->Add("FRUMSearch"       , jbl10      , &FRUMSearch );
	JobDataList->Add("RLUMSearch"       , jbl10      , &RLUMSearch );
	JobDataList->Add("RRUMSearch"       , jbl10      , &RRUMSearch );

	JobDataList->AddVariable("FLUMSearch", "UMNAME", false);
	JobDataList->AddVariable("FRUMSearch", "UMNAME", false);
	JobDataList->AddVariable("RLUMSearch", "UMNAME", false);
	JobDataList->AddVariable("RRUMSearch", "UMNAME", false);

	JobDataList->Add("FLAutoFocus"        , jbl10      , &FLAutoFocus   );
	JobDataList->Add("FRAutoFocus"        , jbl10      , &FRAutoFocus   );
	JobDataList->Add("RLAutoFocus"        , jbl10      , &RLAutoFocus   );
	JobDataList->Add("RRAutoFocus"        , jbl10      , &RRAutoFocus   );
	JobDataList->AddVariable("FLAutoFocus", "STEP", "");
	JobDataList->AddVariable("FRAutoFocus", "STEP", "");
	JobDataList->AddVariable("RLAutoFocus", "STEP", "");
	JobDataList->AddVariable("RRAutoFocus", "STEP", "");

	JobDataList->Add("FLAutoFocus2"        , jbl10      , &FLAutoFocus2 );
	JobDataList->Add("FRAutoFocus2"        , jbl10      , &FRAutoFocus2 );
	JobDataList->Add("RLAutoFocus2"        , jbl10      , &RLAutoFocus2 );
	JobDataList->Add("RRAutoFocus2"        , jbl10      , &RRAutoFocus2 );
	JobDataList->AddVariable("FLAutoFocus2", "STEP", "");
	JobDataList->AddVariable("FRAutoFocus2", "STEP", "");
	JobDataList->AddVariable("RLAutoFocus2", "STEP", "");
	JobDataList->AddVariable("RRAutoFocus2", "STEP", "");

	JobDataList->Add("StageRoughnessCheck"        	   , jbl10      , &StageRoughnessCheck   );
	JobDataList->AddVariable("StageRoughnessCheck", "Head", "");
	JobDataList->AddVariable("StageRoughnessCheck", "Step", "");
	JobDataList->AddVariable("StageRoughnessCheck", "Ready", "");
	JobDataList->Add("AutoFocus_RoughnessCheck"        , jbl10      , &AutoFocus_RoughnessCheck   );



	JobDataList->Add("FLAlignMarkSearchAndMove"        , jbl10      , &FLAlignMarkSearchAndMove );
	JobDataList->Add("FRAlignMarkSearchAndMove"        , jbl10      , &FRAlignMarkSearchAndMove );
	JobDataList->Add("RLAlignMarkSearchAndMove"        , jbl10      , &RLAlignMarkSearchAndMove );
	JobDataList->Add("RRAlignMarkSearchAndMove"        , jbl10      , &RRAlignMarkSearchAndMove );

	// Kevin add 2014.11.04 : Blob image Function
	JobDataList->Add("FLSaveImageB"     , jbl10      , &FLSaveImageB );
	JobDataList->Add("FRSaveImageB"     , jbl10      , &FRSaveImageB );
	JobDataList->Add("RLSaveImageB"     , jbl10      , &RLSaveImageB );
	JobDataList->Add("RRSaveImageB"     , jbl10      , &RRSaveImageB );
	JobDataList->Add("FLSetBlobImage"   , jbl10      , &FLSetBlobImage );
	JobDataList->Add("FRSetBlobImage"   , jbl10      , &FRSetBlobImage );
	JobDataList->Add("RLSetBlobImage"   , jbl10      , &RLSetBlobImage );
	JobDataList->Add("RRSetBlobImage"   , jbl10      , &RRSetBlobImage );

	JobDataList->AddVariable("FLSaveImageB", "TYPE", "");
	JobDataList->AddVariable("FRSaveImageB", "TYPE", "");
	JobDataList->AddVariable("RLSaveImageB", "TYPE", "");
	JobDataList->AddVariable("RRSaveImageB", "TYPE", "");
	JobDataList->AddVariable("FLSaveImageB", "RETURN", false);
	JobDataList->AddVariable("FRSaveImageB", "RETURN", false);
	JobDataList->AddVariable("RLSaveImageB", "RETURN", false);
	JobDataList->AddVariable("RRSaveImageB", "RETURN", false);
	JobDataList->AddVariable("FLSetBlobImage", "RETURN", false);
	JobDataList->AddVariable("FRSetBlobImage", "RETURN", false);
	JobDataList->AddVariable("RLSetBlobImage", "RETURN", false);
	JobDataList->AddVariable("RRSetBlobImage", "RETURN", false);


	// Kevin add 2014.11.05 : Pin Adjust Function
	JobDataList->Add("FLTEGPinSearch"     , jbl10      , &FLTEGPinSearch );
	JobDataList->Add("FRTEGPinSearch"     , jbl10      , &FRTEGPinSearch );
	JobDataList->Add("RLTEGPinSearch"     , jbl10      , &RLTEGPinSearch );
	JobDataList->Add("RRTEGPinSearch"     , jbl10      , &RRTEGPinSearch );
	JobDataList->AddVariable("FLTEGPinSearch", "RETURN", 0);
	JobDataList->AddVariable("FLTEGPinSearch", "MATCH_RATE_SOURCE", "");
	JobDataList->AddVariable("FLTEGPinSearch", "MATCH_RATE_TARGET", "");
	JobDataList->AddVariable("FRTEGPinSearch", "RETURN", 0);
	JobDataList->AddVariable("FRTEGPinSearch", "MATCH_RATE_SOURCE", "");
	JobDataList->AddVariable("FRTEGPinSearch", "MATCH_RATE_TARGET", "");
	JobDataList->AddVariable("RLTEGPinSearch", "RETURN", 0);
	JobDataList->AddVariable("RLTEGPinSearch", "MATCH_RATE_SOURCE", "");
	JobDataList->AddVariable("RLTEGPinSearch", "MATCH_RATE_TARGET", "");
	JobDataList->AddVariable("RRTEGPinSearch", "RETURN", 0);
	JobDataList->AddVariable("RRTEGPinSearch", "MATCH_RATE_SOURCE", "");
	JobDataList->AddVariable("RRTEGPinSearch", "MATCH_RATE_TARGET", "");

	// Kevin add 2014.11.18 : Model Range & Search Range
	JobDataList->Add("FLModelRange"        , jbl10      , &FLModelRange  );
	JobDataList->Add("FRModelRange"        , jbl10      , &FRModelRange  );
	JobDataList->Add("RLModelRange"        , jbl10      , &RLModelRange  );
	JobDataList->Add("RRModelRange"        , jbl10      , &RRModelRange  );
	JobDataList->AddVariable("FLModelRange", "START_X", "");
	JobDataList->AddVariable("FLModelRange", "START_Y", "");
	JobDataList->AddVariable("FLModelRange", "END_X", "");
	JobDataList->AddVariable("FLModelRange", "END_Y", "");
	JobDataList->AddVariable("FRModelRange", "START_X", "");
	JobDataList->AddVariable("FRModelRange", "START_Y", "");
	JobDataList->AddVariable("FRModelRange", "END_X", "");
	JobDataList->AddVariable("FRModelRange", "END_Y", "");
	JobDataList->AddVariable("RLModelRange", "START_X", "");
	JobDataList->AddVariable("RLModelRange", "START_Y", "");
	JobDataList->AddVariable("RLModelRange", "END_X", "");
	JobDataList->AddVariable("RLModelRange", "END_Y", "");
	JobDataList->AddVariable("RRModelRange", "START_X", "");
	JobDataList->AddVariable("RRModelRange", "START_Y", "");
	JobDataList->AddVariable("RRModelRange", "END_X", "");
	JobDataList->AddVariable("RRModelRange", "END_Y", "");

	JobDataList->Add("FLSearchRange"       , jbl10      , &FLSearchRange );
	JobDataList->Add("FRSearchRange"       , jbl10      , &FRSearchRange );
	JobDataList->Add("RLSearchRange"       , jbl10      , &RLSearchRange );
	JobDataList->Add("RRSearchRange"       , jbl10      , &RRSearchRange );
	JobDataList->AddVariable("FLSearchRange", "START_X", "");
	JobDataList->AddVariable("FLSearchRange", "START_Y", "");
	JobDataList->AddVariable("FLSearchRange", "END_X", "");
	JobDataList->AddVariable("FLSearchRange", "END_Y", "");
	JobDataList->AddVariable("FRSearchRange", "START_X", "");
	JobDataList->AddVariable("FRSearchRange", "START_Y", "");
	JobDataList->AddVariable("FRSearchRange", "END_X", "");
	JobDataList->AddVariable("FRSearchRange", "END_Y", "");
	JobDataList->AddVariable("RLSearchRange", "START_X", "");
	JobDataList->AddVariable("RLSearchRange", "START_Y", "");
	JobDataList->AddVariable("RLSearchRange", "END_X", "");
	JobDataList->AddVariable("RLSearchRange", "END_Y", "");
	JobDataList->AddVariable("RRSearchRange", "START_X", "");
	JobDataList->AddVariable("RRSearchRange", "START_Y", "");
	JobDataList->AddVariable("RRSearchRange", "END_X", "");
	JobDataList->AddVariable("RRSearchRange", "END_Y", "");

	JobDataList->Add("FLScreenClear"         , jbl10      , &FLScreenClear );
	JobDataList->Add("FRScreenClear"         , jbl10      , &FRScreenClear );
	JobDataList->Add("RLScreenClear"         , jbl10      , &RLScreenClear );
	JobDataList->Add("RRScreenClear"         , jbl10      , &RRScreenClear );

	// 32글자 넘지 않도록 주의
	JobDataList->Add("FLModelSave"           , jbl10      , &FLModelSave );
	JobDataList->Add("FRModelSave"           , jbl10      , &FRModelSave );
	JobDataList->Add("RLModelSave"           , jbl10      , &RLModelSave );
	JobDataList->Add("RRModelSave"           , jbl10      , &RRModelSave );
	JobDataList->AddVariable("FLModelSave", "RECIPE_NAME", "");
	JobDataList->AddVariable("FLModelSave", "TYPE", "");
	JobDataList->AddVariable("FLModelSave", "FILE", "");
	JobDataList->AddVariable("FRModelSave", "RECIPE_NAME", "");
	JobDataList->AddVariable("FRModelSave", "TYPE", "");
	JobDataList->AddVariable("FRModelSave", "FILE", "");
	JobDataList->AddVariable("RLModelSave", "RECIPE_NAME", "");
	JobDataList->AddVariable("RLModelSave", "TYPE", "");
	JobDataList->AddVariable("RLModelSave", "FILE", "");
	JobDataList->AddVariable("RRModelSave", "RECIPE_NAME", "");
	JobDataList->AddVariable("RRModelSave", "TYPE", "");
	JobDataList->AddVariable("RRModelSave", "FILE", "");


	JobDataList->Add("FLSetPinAdjust"      , jbl10      , &FLSetPinAdjust );
	JobDataList->Add("FRSetPinAdjust"      , jbl10      , &FRSetPinAdjust );
	JobDataList->Add("RLSetPinAdjust"      , jbl10      , &RLSetPinAdjust );
	JobDataList->Add("RRSetPinAdjust"      , jbl10      , &RRSetPinAdjust );

	JobDataList->Add("FLPinAdjust"        , jbl10      , &FLPinAdjust );
	JobDataList->Add("FRPinAdjust"        , jbl10      , &FRPinAdjust );
	JobDataList->Add("RLPinAdjust"        , jbl10      , &RLPinAdjust );
	JobDataList->Add("RRPinAdjust"        , jbl10      , &RRPinAdjust );

	JobDataList->Add("FLRegisterTEGPin"   , jbl10      , &FLRegisterTEGPin );
	JobDataList->Add("FRRegisterTEGPin"   , jbl10      , &FRRegisterTEGPin );
	JobDataList->Add("RLRegisterTEGPin"   , jbl10      , &RLRegisterTEGPin );
	JobDataList->Add("RRRegisterTEGPin"   , jbl10      , &RRRegisterTEGPin );
	JobDataList->AddVariable("FLRegisterTEGPin", "RETURN", false);
	JobDataList->AddVariable("FRRegisterTEGPin", "RETURN", false);
	JobDataList->AddVariable("RLRegisterTEGPin", "RETURN", false);
	JobDataList->AddVariable("RRRegisterTEGPin", "RETURN", false);
	

	Connected = false;
	m_nAutoDelay = 10;

	try
	{
		PMServer = new TpsmTminTCPServer(NULL);
		PMServer->OnAccept = PMServerAccept;
		PMServer->OnClose  = PMServerClose;
		PMServer->OnData   = PMServerData;
		PMServer->OnError  = PMServerError;
	}
	catch(Exception &e)
    {
		LogVision->AddLog("Server start error occurred : " + e.Message);
    }

	for (int i = 0; i < MAX_CAMERA; i++)
    {
		Mode[i] = vmsNone;

		// Kevin Add : Initialize Vision Data
		VisionStatus[i].XPos = 0;
		VisionStatus[i].YPos = 0;
	}

	tmpList = new TStringList;
	s_RoughnessParam.pLstCheckPosition = new TStringList;

//	Open();
}
//---------------------------------------------------------------------------

_AutoVision::~_AutoVision()
{
	delete tmpList;
	delete  CrSection;
	delete  PMServer;
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLIlluminator(_JobData *Data)
{
	AnsiString CLCommad;

	int Value   = Data->Variable["VALUE"];

	switch(Data->Seq)
	{
		case 0:
			Data->Seq = 10;
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}
			break;

		case 10:
			Data->Seq = 100;
			break;

		case 100:
			CLCommad = "    "  + IntToStr(Value);
			Mode[cmrFL] = vmsIlluminator;
			SetCommand32("CL", cmrFL, -1, CLCommad);
			Data->Inc();
			break;

		case 101:
			if (Mode[cmrFL] != vmsNone)  return;
			Data->Inc();
			break;

		case 102:
			Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRIlluminator(_JobData *Data)
{
	AnsiString CLCommad;

	int Value   = Data->Variable["VALUE"];

	switch(Data->Seq)
	{
		case 0:
			Data->Seq = 10;
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}
			break;

		case 10:
			Data->Seq = 100;
			break;

		case 100:
			CLCommad = "    "  + IntToStr(Value);
			Mode[cmrFR] = vmsIlluminator;
			SetCommand32("CL", cmrFR, -1, CLCommad);
			Data->Inc();
			break;

		case 101:
			if (Mode[cmrFR] != vmsNone)  return;
			Data->Inc();
			break;

		case 102:
			Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLIlluminator(_JobData *Data)
{
	AnsiString CLCommad;

	int Value   = Data->Variable["VALUE"];

	switch(Data->Seq)
	{
		case 0:
			Data->Seq = 10;
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}
			break;

		case 10:
			Data->Seq = 100;
			break;

		case 100:
			CLCommad = "    "  + IntToStr(Value);
			Mode[cmrRL] = vmsIlluminator;
			SetCommand32("CL", cmrRL, -1, CLCommad);
			Data->Inc();
			break;

		case 101:
			if (Mode[cmrRL] != vmsNone)  return;
			Data->Inc();
			break;

		case 102:
			Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRIlluminator(_JobData *Data)
{
	AnsiString CLCommad;

	int Value   = Data->Variable["VALUE"];

	switch(Data->Seq)
	{
		case 0:
			Data->Seq = 10;
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}
			break;

		case 10:
			Data->Seq = 100;
			break;

		case 100:
			CLCommad = "    "  + IntToStr(Value);
			Mode[cmrRR] = vmsIlluminator;
			SetCommand32("CL", cmrRR, -1, CLCommad);
			Data->Inc();
			break;

		case 101:
			if (Mode[cmrRR] != vmsNone)  return;
			Data->Inc();
			break;

		case 102:
			Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::C5Illuminator(_JobData *Data)
{

	AnsiString CLCommad;

	int Value   = Data->Variable["VALUE"];

	switch(Data->Seq)
	{
		case 0:
			Data->Seq = 10;
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}
			break;

		case 10:
			Data->Seq = 100;
			break;

		case 100:
			CLCommad = "    "  + IntToStr(Value);
			Mode[cmrC5] = vmsIlluminator ;
			SetCommand32("CL", cmrC5, -1, CLCommad);
			Data->Inc();
			break;

        case 101:
            if (Mode[cmrC5] != vmsNone)  return;
			Data->Inc();
            break;

		case 102:
			Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::C6Illuminator(_JobData *Data)
{
	AnsiString CLCommad;

	int Value   = Data->Variable["VALUE"];

	switch(Data->Seq)
	{
		case 0:
			Data->Seq = 10;
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}
			break;

		case 10:
			Data->Seq = 100;
			break;

		case 100:
			CLCommad = "    "  + IntToStr(Value);
			Mode[cmrC6] = vmsIlluminator ;
			SetCommand32("CL", cmrC6, -1, CLCommad);
			Data->Inc();
			break;

		case 101:
			if (Mode[cmrC6] != vmsNone)  return;
			Data->Inc();
			break;

		case 102:
			Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::C7Illuminator(_JobData *Data)
{
	AnsiString CLCommad;

	int Value   = Data->Variable["VALUE"];

    switch(Data->Seq)
    {
        case 0:
			Data->Seq = 10;
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}
			break;

        case 10:
			Data->Seq = 100;
			break;

		case 100:
			CLCommad = "    "  + IntToStr(Value);
			Mode[cmrC7] = vmsIlluminator ;
			SetCommand32("CL", cmrC7, -1, CLCommad);
			Data->Inc();
            break;

        case 101:
            if (Mode[cmrC7] != vmsNone)  return;
            Data->Inc();
            break;

        case 102:
            Data->Stop();
			break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::C8Illuminator(_JobData *Data)
{
	AnsiString CLCommad;

	int Value   = Data->Variable["VALUE"];

    switch(Data->Seq)
    {
        case 0:
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}
            break;

        case 10:
			Data->Seq = 100;
            break;

        case 100:
			CLCommad = "    "  + IntToStr(Value);
			Mode[cmrC8] = vmsIlluminator ;
			SetCommand32("CL", cmrC8, -1, CLCommad);
			Data->Inc();
			break;

        case 101:
            if (Mode[cmrC8] != vmsNone)  return;
            Data->Inc();
            break;

        case 102:
            Data->Stop();
            break;

    }

}
//---------------------------------------------------------------------------

void _AutoVision::FSetMode(int CameraNo, _VisionMode value)
{
    CrSection->Acquire();
    try
    {
        VisionStatus[CameraNo].Mode = value;
    }
    __finally
    {
        CrSection->Release();
    }
}
//---------------------------------------------------------------------------

_VisionMode _AutoVision::FGetMode(int CameraNo)
{
    CrSection->Acquire();
    try
    {
		return  VisionStatus[CameraNo].Mode;
	}
    __finally
	{
        CrSection->Release();
	}
    return  VisionStatus[CameraNo].Mode;
}
//---------------------------------------------------------------------------

void _AutoVision::FSetXPos(int CameraNo, float value)
{
    CrSection->Acquire();
    try
    {
        VisionStatus[CameraNo].XPos  = value;
    }
    __finally
    {
        CrSection->Release();
	}
}
//---------------------------------------------------------------------------

float _AutoVision::FGetXPos(int CameraNo)
{
    CrSection->Acquire();
    try
    {
        return  VisionStatus[CameraNo].XPos ;
    }
    __finally
    {
		CrSection->Release();
	}
	return  VisionStatus[CameraNo].XPos ;
}
//---------------------------------------------------------------------------

void _AutoVision::FSetYPos(int CameraNo, float value)
{
    CrSection->Acquire();
    try
	{
        VisionStatus[CameraNo].YPos  = value;
    }
    __finally
    {
		CrSection->Release();
    }
}
//---------------------------------------------------------------------------

float _AutoVision::FGetYPos(int CameraNo)
{
	CrSection->Acquire();
    try
    {
        return  VisionStatus[CameraNo].YPos ;
    }
    __finally
    {
		CrSection->Release();
	}
	return  VisionStatus[CameraNo].YPos ;
}
//---------------------------------------------------------------------------

AnsiString _AutoVision::SetCommand32(AnsiString vcmd, char CameraNo, int inch, AnsiString Value)
{
	AnsiString tmp;
	AnsiString sInch;
	if(inch < 0) sInch = "";
	else sInch = IntToStr(inch);
	tmp = AnsiString::StringOfChar(' ', 32);
	/* Command */
	tmp[1] = vcmd[1];
	tmp[2] = vcmd[2];
	/* Camera No */
	tmp[3] = CameraNo + '0';
	/* Inch */
	for (int i = 0; i < sInch.Length(); i++)
	{
		tmp[4 + i] = sInch[i + 1];
	}
	/* Value */
	for (int i = 0; i < Value.Length(); i++)
	{
		tmp[8 + i] = Value[i + 1];

		if( i == 22 )  break;
	}
	tmp[32] = PACKET_TERMINAL;
	Send(tmp);
	return tmp;

/*
	AnsiString tmp;
	AnsiString sInch;
	if(inch < 0) sInch = "";
	else sInch = IntToStr(inch);
	tmp = AnsiString::StringOfChar(' ', 108);

	tmp[1] = vcmd[1];
	tmp[2] = vcmd[2];

	tmp[3] = CameraNo + '0';

	for (int i = 0; i < sInch.Length(); i++)
	{
		tmp[4 + i] = sInch[i + 1];
	}

	for (int i = 0; i < Value.Length(); i++)
	{
        tmp[8 + i] = Value[i + 1];
	}
	tmp[108] = PACKET_TERMINAL;
//  dmVision->Send(tmp) ;
	Send(tmp);
	return tmp;
*/
}
//---------------------------------------------------------------------------

AnsiString _AutoVision::SetCommand108(AnsiString vcmd, char CameraNo, int inch, AnsiString Value)
{
	AnsiString tmp;
	AnsiString sInch;
    if(inch < 0) sInch = "";
	else sInch = IntToStr(inch);
    tmp = AnsiString::StringOfChar(' ', 108);
	/* Command */
    tmp[1] = vcmd[1];
	tmp[2] = vcmd[2];
    /* Camera No */
	tmp[3] = CameraNo + '0';
    /* Inch */
    for (int i = 0; i < sInch.Length(); i++)
	{
		tmp[4 + i] = sInch[i + 1];
	}
	/* Value */
	for (int i = 0; i < Value.Length(); i++)
	{
        tmp[8 + i] = Value[i + 1];
	}
	tmp[108] = PACKET_TERMINAL;
//  dmVision->Send(tmp) ;
	Send(tmp);
	return tmp;
}
//---------------------------------------------------------------------------

#define VSEQ_RECIPE         2
#define VSEQ_GLASSALIGN     3
#define VSEQ_CELLALIGN      4

#define VSEQ_DATAPAD        5
#define VSEQ_GATEPAD        6
#define VSEQ_PIXELPAD       7

#define VSEQ_RECIPELOAD     9
#define VSEQ_RECIPENAME     10
#define VSEQ_ERROR          13
#define VSEQ_LIGHT          14
#define VSEQ_CCHANGE        20

#define VSEQ_DATALINE       21
#define VSEQ_GATELINE       22
#define VSEQ_DBLCLICK       30
#define VSEQ_LOOPBACK       40

#define VSEQ_FOCUS_END      51
#define VSEQ_FOCUS_ING      50

#define VSEQ_DATAGROUP      60
#define VSEQ_GATEGROUP      70
#define VSEQ_SAVE           80

#define VSEQ_LIVE           90
#define VSEQ_GRAB           91
#define VSEQ_ILLUM          92
#define VSEQ_LINE_PAD       93
#define VSEQ_TEG            94

#define VSEQ_PAD            21
#define VSEQ_GROUP          21
#define VSEQ_LP				23

#define VSEQ_MC             98

#define VSEQ_NC				99

// Kevin add 2014.11.04 : Blob image Function
#define VSEQ_BO				100
#define VSEQ_BA				101

// Kevin add 2014.11.05 : Pin Adjust Function
#define VSEQ_TEG_PIN        102

#define VSEQ_MR             103
#define VSEQ_SR             104
#define VSEQ_SC             105
#define VSEQ_SM             106
#define VSEQ_MQ             107
//---------------------------------------------------------------------------

void __fastcall _AutoVision::PacketAnalsys(AnsiString VsnCmd)
{
	AnsiString tmpPos, tmpLog;
	AnsiString vcmd;
	float tmpFocus;
	AnsiString MotorNo;
	AnsiString tmpSub;


//lbl_RECHECK:
//	VsnCmd = RcvBuffer;

	if( VsnCmd == "" ) return;

	int tmpSeq , tmpSt;
	byte tmpNo;
	if (VsnCmd.Pos("ME") == false) LogVision->AddLog("[Recive]" + VsnCmd) ;;//SaveLog(LT_EQUIPMENT, "[Recive]" + VsnCmd);

	AnsiString subCmd;
	subCmd = VsnCmd.SubString(1, 2);
	tmpSeq = 0;
	if (subCmd.Pos("RN"     )) tmpSeq = VSEQ_RECIPELOAD;
	if (subCmd.Pos("ME"     )) tmpSeq = VSEQ_FOCUS_ING;
	if (subCmd.Pos("AF"     )) tmpSeq = VSEQ_FOCUS_END;
	if (subCmd.Pos("RR"     )) tmpSeq = VSEQ_RECIPENAME;
	if (subCmd.Pos("OM"     )) tmpSeq = VSEQ_GLASSALIGN;
	if (subCmd.Pos("CM"     )) tmpSeq = VSEQ_CELLALIGN;
	if (subCmd.Pos("LF"     )) tmpSeq = VSEQ_LIGHT;
	if (subCmd.Pos("LN"     )) tmpSeq = VSEQ_LIGHT;
	if (subCmd.Pos("DP"     )) tmpSeq = VSEQ_DATAPAD;
	if (subCmd.Pos("GP"     )) tmpSeq = VSEQ_GATEPAD;
	if (subCmd.Pos("PP"     )) tmpSeq = VSEQ_PIXELPAD;
	if (subCmd.Pos("DL"     )) tmpSeq = VSEQ_DATALINE;
	if (subCmd.Pos("GL"     )) tmpSeq = VSEQ_GATELINE;
	if (subCmd.Pos("MC"     )) tmpSeq = VSEQ_CCHANGE;
	if (subCmd.Pos("ERR"  	)) tmpSeq = VSEQ_ERROR;
    if (subCmd.Pos("DB"     )) tmpSeq = VSEQ_DBLCLICK;
    if (subCmd.Pos("RQ"     )) tmpSeq = VSEQ_LOOPBACK;
	if (subCmd.Pos("DG"     )) tmpSeq = VSEQ_DATAGROUP;
    if (subCmd.Pos("GG"     )) tmpSeq = VSEQ_GATEGROUP;
    if (subCmd.Pos("SA"     )) tmpSeq = VSEQ_SAVE;
    if (subCmd.Pos("LV"     )) tmpSeq = VSEQ_LIVE;
    if (subCmd.Pos("GB"     )) tmpSeq = VSEQ_GRAB;
    if (subCmd.Pos("CL"     )) tmpSeq = VSEQ_ILLUM;
	if (subCmd.Pos("MC"     )) tmpSeq = VSEQ_MC;
	if (subCmd.Pos("NC"		)) tmpSeq = VSEQ_NC;
	if (subCmd.Pos("GN"     )) tmpSeq = VSEQ_GLASSALIGN;
	if (subCmd.Pos("1G"     )) tmpSeq = VSEQ_GROUP;
	if (subCmd.Pos("2G"     )) tmpSeq = VSEQ_GROUP;
	if (subCmd.Pos("3G"     )) tmpSeq = VSEQ_GROUP;
	if (subCmd.Pos("4G"     )) tmpSeq = VSEQ_GROUP;
	if (subCmd.Pos("5G"     )) tmpSeq = VSEQ_GROUP;
	if (subCmd.Pos("6G"     )) tmpSeq = VSEQ_GROUP;

	// Kevin add 2014.11.04 : Blob image Function
	if (subCmd.Pos("BO"     )) tmpSeq = VSEQ_BO;
	if (subCmd.Pos("BA"     )) tmpSeq = VSEQ_BA;

	// Kevin add 2014.11.05 : Pin Adjust Function
	if (subCmd.Pos("1Q"     )) tmpSeq = VSEQ_TEG_PIN;
	if (subCmd.Pos("2Q"     )) tmpSeq = VSEQ_TEG_PIN;
	if (subCmd.Pos("3Q"     )) tmpSeq = VSEQ_TEG_PIN;
	if (subCmd.Pos("4Q"     )) tmpSeq = VSEQ_TEG_PIN;
	if (subCmd.Pos("5Q"     )) tmpSeq = VSEQ_TEG_PIN;
	if (subCmd.Pos("6Q"     )) tmpSeq = VSEQ_TEG_PIN;

	if (subCmd.Pos("1P"     )) tmpSeq = VSEQ_PAD;
	if (subCmd.Pos("2P"     )) tmpSeq = VSEQ_PAD;
	if (subCmd.Pos("3P"     )) tmpSeq = VSEQ_PAD;
	if (subCmd.Pos("4P"     )) tmpSeq = VSEQ_PAD;
	if (subCmd.Pos("5P"     )) tmpSeq = VSEQ_PAD;
	if (subCmd.Pos("6P"     )) tmpSeq = VSEQ_PAD;

	if (subCmd.Pos("1L"     )) tmpSeq = VSEQ_LP;
	if (subCmd.Pos("2L"     )) tmpSeq = VSEQ_LP;
	if (subCmd.Pos("3L"     )) tmpSeq = VSEQ_LP;
	if (subCmd.Pos("4L"     )) tmpSeq = VSEQ_LP;
	if (subCmd.Pos("5L"     )) tmpSeq = VSEQ_LP;
	if (subCmd.Pos("6L"     )) tmpSeq = VSEQ_LP;

	// Kevin add 2014.11.18 : Model Range & Search Range
	if (subCmd.Pos("MR"     )) tmpSeq = VSEQ_MR;
	if (subCmd.Pos("SR"     )) tmpSeq = VSEQ_SR;
	if (subCmd.Pos("SC"     )) tmpSeq = VSEQ_SC;
	if (subCmd.Pos("SM"     )) tmpSeq = VSEQ_SM;
	if (subCmd.Pos("MQ"     )) tmpSeq = VSEQ_MQ;

	if (subCmd.Pos("UM"     ))
    {
        if (VsnCmd.Pos("MTEG"))     tmpSeq = VSEQ_TEG;
		else if (VsnCmd.Pos("TEG")) tmpSeq = VSEQ_TEG;
        else                        tmpSeq = VSEQ_LINE_PAD;
    }

    if (tmpSeq == 0 ) return;
    int SelAFCameraNo = VsnCmd[3] - 0x30;

	AnsiString tmpx, tmpy;

    switch(tmpSeq)
	{
		// Kevin add 2014.11.18 : Model Range & Search Range
		case VSEQ_MR:
            Mode[SelAFCameraNo] = vmsNone;
            XPos[SelAFCameraNo] = 0;
			YPos[SelAFCameraNo] = 0;
			break;

		case VSEQ_SR:
            Mode[SelAFCameraNo] = vmsNone;
			XPos[SelAFCameraNo] = 0;
            YPos[SelAFCameraNo] = 0;
			break;

		case VSEQ_SC:
            Mode[SelAFCameraNo] = vmsNone;
            XPos[SelAFCameraNo] = 0;
            YPos[SelAFCameraNo] = 0;
			break;

		case VSEQ_SM:
			Mode[SelAFCameraNo] = vmsNone;
			XPos[SelAFCameraNo] = 0;
			YPos[SelAFCameraNo] = 0;
			break;

		case VSEQ_MQ:
			if( VsnCmd.Pos("OK") > 0 )
			{
				Mode[SelAFCameraNo] = vmsNone;
				XPos[SelAFCameraNo] = 0;
				YPos[SelAFCameraNo] = 0;
			}
			else
			{
				Mode[SelAFCameraNo] = vmsError;
				XPos[SelAFCameraNo] = 0;
				YPos[SelAFCameraNo] = 0;
            }
			break;

        case VSEQ_NC:
            Mode[SelAFCameraNo] = vmsNone;
            XPos[SelAFCameraNo] = 0;
            YPos[SelAFCameraNo] = 0;
//            RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
			break;
		case VSEQ_ILLUM:
			Mode[SelAFCameraNo] = vmsNone;
			XPos[SelAFCameraNo] = 0;
			YPos[SelAFCameraNo] = 0;
//			RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
			break;
		case VSEQ_LIVE:
            Mode[SelAFCameraNo] = vmsNone;
            XPos[SelAFCameraNo] = 0;
            YPos[SelAFCameraNo] = 0;
//          RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
            break;
        case VSEQ_GRAB:
            Mode[SelAFCameraNo] = vmsNone;
			XPos[SelAFCameraNo] = 0;
            YPos[SelAFCameraNo] = 0;
//          RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
			break;
        case VSEQ_SAVE:
            Mode[SelAFCameraNo] = vmsNone;
			//XPos[SelAFCameraNo] = 0;
			//YPos[SelAFCameraNo] = 0;
//          RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
            break;
        case VSEQ_RECIPELOAD :
			XPos[SelAFCameraNo] = 0;
			YPos[SelAFCameraNo] = 0;
			RecipeName = VsnCmd.SubString(8, 32 - 8);
			if (Trim(RecipeName) == "LOAD")
			{
				tmpLog.sprintf("[CHECK] Vision Recipe Load..OK");
				Mode[SelAFCameraNo] = vmsNone;

			}
			else
			{
				tmpLog.sprintf("[CHECK] Vision Recipe Load..NG");
				Mode[SelAFCameraNo] = vmsError;

			}
//          RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
			LogVision->AddLog(tmpLog);
            break;
        case VSEQ_RECIPENAME :
            Mode[SelAFCameraNo] = vmsNone;
			XPos[SelAFCameraNo] = 0;
            YPos[SelAFCameraNo] = 0;
			RecipeName = VsnCmd.SubString(8, 24);
            VsnCmd = "";
            tmpLog.sprintf("[Vision]Recipe[%s] Load Completed", RecipeName);
            LogVision->AddLog(tmpLog);
            break;
		case VSEQ_LIGHT :
//          RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
			Mode[SelAFCameraNo] = vmsNone;
            XPos[SelAFCameraNo] = 0;
			YPos[SelAFCameraNo] = 0;
            RecipeName = VsnCmd.SubString(8, 24);
            VsnCmd = "";
            tmpLog.sprintf("[Vision]Recipe[%s] Load Completed", RecipeName);
			LogVision->AddLog(tmpLog);
            break;

        case VSEQ_GLASSALIGN :
        case VSEQ_CELLALIGN :
        case VSEQ_DATAPAD   :
        case VSEQ_GATEPAD   :
        case VSEQ_PIXELPAD  :
        case VSEQ_DATALINE  :
        case VSEQ_GATELINE  :
        case VSEQ_DBLCLICK  :  //Vision Move
        case VSEQ_DATAGROUP  :
        case VSEQ_GATEGROUP  :
        case VSEQ_LINE_PAD:
        case VSEQ_TEG:
//          RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
			XPos[SelAFCameraNo] = 0;
            YPos[SelAFCameraNo] = 0;
            if (VsnCmd.Pos("NO") > 0 )
            {

                Mode[SelAFCameraNo] = vmsError;
                tmpLog.sprintf(" [VISION] NOT FOUND");
                LogVision->AddLog(tmpLog);
                LogVision->AddLog(" [VISION] " + VsnCmd);
                break ;
            }
            if (VsnCmd.Pos("LOADFAIL") > 0 )
			{

                Mode[SelAFCameraNo] = vmsError;
                tmpLog.sprintf(" [VISION] Load fail error");
                LogVision->AddLog(tmpLog);
                LogVision->AddLog(" [VISION] " + VsnCmd);
                break ;
            }

			try
			{
				tmpx = VsnCmd.SubString(8, 8);
				tmpy = VsnCmd.SubString(17, 8);
				tmpx = Trim(tmpx);
				tmpy = Trim(tmpy);
				if (tmpx == "" || tmpy == "")
				{
					Mode[SelAFCameraNo] = vmsError;
					break;
				}
				XPos[SelAFCameraNo] = StrToFloat(tmpx) * 1000;
				YPos[SelAFCameraNo] = StrToFloat(tmpy) * 1000;
				Mode[SelAFCameraNo] = vmsNone;
			}
			catch(...)
            {
				Mode[SelAFCameraNo] = vmsError;
                tmpLog.sprintf("[DEBUG] Vision Error : %s", VsnCmd.c_str());
                LogVision->AddLog(tmpLog);
                break ;
            }
            tmpLog.sprintf(" Vision X,Y: %8.0f,%8.0f ", XPos[SelAFCameraNo], YPos[SelAFCameraNo]);
            LogVision->AddLog(tmpLog);
			break;

		case VSEQ_LP	:

			RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
            XPos[SelAFCameraNo] = 0;
			YPos[SelAFCameraNo] = 0;

			try
			{
                tmpx = VsnCmd.SubString(8, 8);
                tmpy = VsnCmd.SubString(17, 8);
                tmpx = Trim(tmpx);
                tmpy = Trim(tmpy);
                if (tmpx == "" || tmpy == "")
                {
                    Mode[SelAFCameraNo] = vmsError;
                    break;
				}
				XPos[SelAFCameraNo] = StrToFloat(tmpx) * 1000;
                YPos[SelAFCameraNo] = StrToFloat(tmpy) * 1000;
				Mode[SelAFCameraNo] = vmsNone;

				if( SelAFCameraNo == cmrFL )
				{
					JobDataList->Start("FLLinearPoint");
				}
				else if( SelAFCameraNo == cmrFR )
				{
					JobDataList->Start("FRLinearPoint");
				}
				else if( SelAFCameraNo == cmrRL )
				{
					JobDataList->Start("RLLinearPoint");
				}
				else if( SelAFCameraNo == cmrRR )
				{
					JobDataList->Start("RRLinearPoint");
				}
			}
			catch(...)
            {
                Mode[SelAFCameraNo] = vmsError;
				tmpLog.sprintf("[DEBUG] Vision Error : %s", VsnCmd.c_str());
				LogVision->AddLog(tmpLog);
				break ;
			}
			tmpLog.sprintf(" Vision X,Y: %8.0f,%8.0f ", XPos[SelAFCameraNo], YPos[SelAFCameraNo]);
            LogVision->AddLog(tmpLog);
            break;

        case VSEQ_FOCUS_END :   // Focus Completed
            {
                tmpPos = VsnCmd.SubString(8, 24);
                tmpFocus = StrToFloat(tmpPos);
                tmpFocus = tmpFocus;
                float FocusReady;

                switch(SelAFCameraNo)
				{
					case cmrFL    :
                        {
                            float tempStep = PosData->GetPosData("FRONT_LEFT_POS", "Focus 1 step", "Value")  ;
                            tmpFocus *= tempStep;
							FocusReady = FocusStart[cmrFL];
                            MotorNo = "FRONT_LEFT_CAMERA";
                        }
						break;

					case cmrFR    :
                        {
                            float tempStep = PosData->GetPosData("FRONT_RIGHT_POS", "Focus 1 step", "Value")  ;
                            tmpFocus *= tempStep;
							FocusReady = FocusStart[cmrFR];

							MotorNo = "FRONT_RIGHT_CAMERA";
						}
						break;

					case cmrRL   :
						{
							float tempStep = PosData->GetPosData("REAR_LEFT_POS", "Focus 1 step", "Value")  ;
							tmpFocus *= tempStep;
							FocusReady = FocusStart[cmrRL];
							MotorNo = "REAR_LEFT_CAMERA";
						}
						break;

					case cmrRR:
						{
                            float tempStep = PosData->GetPosData("REAR_RIGHT_POS", "Focus 1 step", "Value")  ;
                            tmpFocus *= tempStep;
                            FocusReady = PosData->GetPosData("REAR_RIGHT_POS", "Camera focus ready", "Value")  ;
                            FocusReady = FocusStart[cmrRR];
							MotorNo = "REAR_RIGHT_CAMERA";
                            break;
                        }
				}

				FocusStep[SelAFCameraNo] = FocusReady +  tmpFocus  ;
                Mode[SelAFCameraNo] = vmsNone;

            }
			break;

        case VSEQ_FOCUS_ING :   // Focusing
            tmpPos = VsnCmd.SubString(8, 24);
			tmpFocus = StrToFloatDef(tmpPos,0);
			tmpFocus = tmpFocus;
            tmpSub = Trim(VsnCmd.SubString(8, 20));
            float FocusReady;
			switch(SelAFCameraNo)
			{
				case cmrFL    :
                    {
                        float tempStep = PosData->GetPosData("FRONT_LEFT_POS", "Focus 1 step", "Value")  ;
						tmpFocus *= tempStep;
						FocusReady = FocusStart[cmrFL];

						MotorNo = "FRONT_LEFT_CAMERA";
                    }
					break;

				case cmrFR    :
                    {

                        float tempStep = PosData->GetPosData("FRONT_RIGHT_POS", "Focus 1 step", "Value")  ;
                        tmpFocus *= tempStep;
						FocusReady = FocusStart[cmrFR];

                        MotorNo = "FRONT_RIGHT_CAMERA";
                    }
                    break;

				case cmrRL   :
					{
						float tempStep = PosData->GetPosData("REAR_LEFT_POS", "Focus 1 step", "Value")  ;
						tmpFocus *= tempStep;
						FocusReady = FocusStart[cmrRL];

						MotorNo = "REAR_LEFT_CAMERA";
					}
					break;

				case cmrRR:
					{
                        float tempStep = PosData->GetPosData("REAR_RIGHT_POS", "Focus 1 step", "Value")  ;
                        tmpFocus *= tempStep;
						FocusReady = FocusStart[cmrRR];
                        MotorNo = "REAR_RIGHT_CAMERA";
					}
                    break;
            }

				FocusStep[SelAFCameraNo] = FocusReady +  tmpFocus  ;
		   break;
		case VSEQ_LOOPBACK :   // Connection Test
			break;

		// Kevin add 2014.11.04 : Blob image Function
		case VSEQ_BO :
			Mode[SelAFCameraNo] = vmsNone;
			//XPos[SelAFCameraNo] = 0;
			//YPos[SelAFCameraNo] = 0;

//			for(int i = 0; i < PIN_COUNT; i++)
//			{
//				if( VsnCmd.c_str()[i+7] == '1' ) s_PinSearch.FL[i] = true;
//				else                             s_PinSearch.FL[i] = false;
//			}
			break;

		case VSEQ_BA :
			Mode[SelAFCameraNo] = vmsNone;
			//XPos[SelAFCameraNo] = 0;
			//YPos[SelAFCameraNo] = 0;
			break;

		// Kevin add 2014.11.05 : Pin Adjust Function
		case VSEQ_TEG_PIN :

			tmpx = VsnCmd.SubString(8, 8);
			tmpy = VsnCmd.SubString(17, 8);
			tmpx = Trim(tmpx);
			tmpy = Trim(tmpy);
			if (tmpx == "" || tmpy == "")
			{
				Mode[SelAFCameraNo] = vmsError;
				break;
			}
			XPos[SelAFCameraNo] = StrToFloat(tmpx)*1000;
			YPos[SelAFCameraNo] = StrToFloat(tmpy)*1000;
			Mode[SelAFCameraNo] = vmsNone;

			tmpLog.sprintf(" Vision X,Y: %8.0f,%8.0f ", XPos[SelAFCameraNo], YPos[SelAFCameraNo]);
			LogVision->AddLog(tmpLog);
			break;

//		default :
//			RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
	}

//    if (RcvBuffer != "" ) goto lbl_RECHECK;
}
//---------------------------------------------------------------------------

void __fastcall _AutoVision::PMServerAccept(TObject *Sender, int Socket)
{
	AnsiString msg = "";

	msg = PMServer->SocketToAddress(Socket);
	LogVision->AddLog("Vision  connected : " + msg);
	PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_VISION_CONN, 0);

	Connected = true;
}
//---------------------------------------------------------------------------

void _AutoVision::LoadConfig()
{
	AnsiString path = ExtractFilePath(Application->ExeName) + "ini\\" + "Vision.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(path));
	Port            =  iniF->ReadInteger ("VISION" ,  "Port"            , 2000);
}
//---------------------------------------------------------------------------

void __fastcall _AutoVision::PMServerClose(TObject *Sender, int Socket)
{
	AnsiString msg = "";
	Connected = false;
	msg = PMServer->SocketToAddress(Socket);
	LogVision->AddLog("Vision  disconnected : " + msg);
	PostMessage (frmAutoRun->Handle, UM_CONNECTION, SM_VISION_DISCON, 0);
}
//---------------------------------------------------------------------------

void __fastcall _AutoVision::PMServerData(TObject *Sender, int Socket)
{
	AnsiString msg = "";
	AnsiString cmd = "";

//	char buffer[32] = {NULL,};

	msg = PMServer->Read(Socket);
//	PMServer->ReadBuffer(Socket, buffer, 32);

//	msg = buffer;

	LogVision->AddLog(msg) ;

	RcvBuffer = RcvBuffer + msg;

	while( RcvBuffer.Length() >= 32 )
	{
		AnsiString VSNCmd = RcvBuffer.SubString(1, 32);
		RcvBuffer = RcvBuffer.SubString(33, RcvBuffer.Length());
		PacketAnalsys(VSNCmd);
	}
}
//---------------------------------------------------------------------------

void __fastcall _AutoVision::PMServerError(TObject *Sender, int Error, AnsiString Msg)
{
	LogVision->AddLog("Server Exception : " + IntToStr(Error) + "," + Msg);
}
//---------------------------------------------------------------------------

void _AutoVision::Send(AnsiString Command)
{
	for(int i = 0; i <= PMServer->Clients->Count - 1; i++)
	{
		int nSocket = PMServer->Clients->Sockets[i];
		//PMServer->Write(nSocket, Command);
		PMServer->WriteBuffer(nSocket, Command.c_str(), Command.Length());
	}

    LogVision->AddLog("[SEND] " + Command);
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLAutoFocus(_JobData *Data)
{
	float tempStep = 0;

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}
			Mode[cmrFL] = vmsNone;
			HWEngine->Speed["FRONT_LEFT_CAMERA"]    =  StrToFloat( SpeedData->Value["HEAD"]["Camera Auto Focus"]["Value"]);
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_CAMERA"] == true) break;
			tempStep = PosData->GetPosData("FRONT_LEFT_POS", "Focus 1 step", "Value");
			FocusStart[cmrFL] = PosData->GetPosData("FRONT_LEFT_POS", "Camera focus ready", "Value")-tempStep*5;
			Data->Seq++;
		break;

		case 2 :
			Mode[cmrFL] = vmsFocus;
			if( Data->Variable["STEP"] != "" )
			{
				String sStep = Data->Variable["STEP"];
				SetCommand32("AF", cmrFL, 0, sStep);
			}
			else
			{
				String sStep = PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Focus step count", "Value");			
				SetCommand32("AF", cmrFL, 0, sStep);
			}
			FocusStep[cmrFL] = -100;
    		Data->Seq++;
		break;

		case 3 :
			if( Mode[cmrFL] == vmsError )
			{
				Data->Variable["STEP"] = "";
				Data->Error();
				break;
    		}

			if (Mode[cmrFL] == vmsNone)
    		{
				Data->Seq = 6;
				break;
    		}

			if (FocusStep[cmrFL] > 0)
			{
				HWEngine->Move["FRONT_LEFT_CAMERA"] =  FocusStep[cmrFL];
				Data->SetTimeOut(m_nAutoDelay);
				FocusStep[cmrFL] = -100;
				Data->Seq++;
			}
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_CAMERA"] == true) break;
			Data->SetTimeOut(10);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			SetCommand32("ME", cmrFL, -1, "");
			Data->Seq = 3;
		break;

		case 6 :
			if (HWEngine->IsMoving["FRONT_LEFT_CAMERA"] == true) break;
			Data->Variable["STEP"] = "";
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRAutoFocus(_JobData *Data)
{
	float tempStep = 0;

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
    		HWEngine->Speed["FRONT_RIGHT_CAMERA"]    =  StrToFloat( SpeedData->Value["HEAD"]["Camera Auto Focus"]["Value"]);
			Data->Seq++;
		break;

		case 1:
			if (HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] == true) break;
			tempStep = PosData->GetPosData("FRONT_RIGHT_POS", "Focus 1 step", "Value");
    		FocusStart[cmrFR] = PosData->GetPosData("FRONT_RIGHT_POS", "Camera focus ready", "Value")-tempStep*5;
    		Data->Seq++;
		break;

		case 2:
			Mode[cmrFR] = vmsFocus;
			if( Data->Variable["STEP"] != "" )
			{
				String sStep = Data->Variable["STEP"];
				SetCommand32("AF", cmrFR, 0, sStep);
			}
			else
			{
				String sStep = PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Focus step count", "Value");			
				SetCommand32("AF", cmrFR, 0, sStep);
			}
			FocusStep[cmrFR] = -100;
			Data->Seq++;
		break;

		case 3:
			if( Mode[cmrFR] == vmsError )
			{
				Data->Variable["STEP"] = "";
    			Data->Error();
    			break;
    		}

    		if (Mode[cmrFR] == vmsNone)
    		{
    			Data->Seq = 6;
    			break;
    		}

    		if (FocusStep[cmrFR] > 0)
    		{
				HWEngine->Move["FRONT_RIGHT_CAMERA"] =  FocusStep[cmrFR];
				Data->SetTimeOut(m_nAutoDelay);
				FocusStep[cmrFR] = -100;
				Data->Seq++;
			}
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] == true) break;
			Data->SetTimeOut(10);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			SetCommand32("ME", cmrFR, -1, "");
			Data->Seq = 3;
		break;

		case 6:
			if (HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] == true) break;
			Data->Variable["STEP"] = "";
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLAutoFocus(_JobData *Data)
{
	float tempStep = 0;

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
    		HWEngine->Speed["REAR_LEFT_CAMERA"]    =  StrToFloat( SpeedData->Value["HEAD"]["Camera Auto Focus"]["Value"]);
    		Data->Seq++;
		break;

		case 1:
			if (HWEngine->IsMoving["REAR_LEFT_CAMERA"] == true) break;
			tempStep = PosData->GetPosData("REAR_LEFT_POS", "Focus 1 step", "Value");
    		FocusStart[cmrRL] = PosData->GetPosData("REAR_LEFT_POS", "Camera focus ready", "Value")-tempStep*5;
    		Data->Seq++;
		break;

		case 2:
			Mode[cmrRL] = vmsFocus;
			if( Data->Variable["STEP"] != "" )
			{
				String sStep = Data->Variable["STEP"];
				SetCommand32("AF", cmrRL, 0, sStep);
			}
			else
			{
				String sStep = PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Focus step count", "Value");			
				SetCommand32("AF", cmrRL, 0, sStep);
			}
    		FocusStep[cmrRL] = -100;
    		Data->Seq++;
		break;

		case 3:
			if( Mode[cmrRL] == vmsError )
			{
				Data->Variable["STEP"] = "";
    			Data->Error();
    			break;
    		}

    		if (Mode[cmrRL] == vmsNone)
    		{
				Data->Seq = 6;
    			break;
    		}

    		if (FocusStep[cmrRL] > 0)
    		{
				HWEngine->Move["REAR_LEFT_CAMERA"] =  FocusStep[cmrRL];
				Data->SetTimeOut(m_nAutoDelay);
				FocusStep[cmrRL] = -100;
				Data->Seq++;
    		}
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["REAR_LEFT_CAMERA"] == true) break;
			Data->SetTimeOut(10);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			SetCommand32("ME", cmrRL, -1, "");
			Data->Seq = 3;
		break;

		case 6:
			if (HWEngine->IsMoving["REAR_LEFT_CAMERA"] == true) break;
			Data->Variable["STEP"] = "";
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRAutoFocus(_JobData *Data)
{
	float tempStep = 0;

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
    		HWEngine->Speed["REAR_RIGHT_CAMERA"]    =  StrToFloat( SpeedData->Value["HEAD"]["Camera Auto Focus"]["Value"]);
			Data->Seq++;
		break;

		case 1:
			if (HWEngine->IsMoving["REAR_RIGHT_CAMERA"] == true) break;
			tempStep = PosData->GetPosData("REAR_RIGHT_POS", "Focus 1 step", "Value");
    		FocusStart[cmrRR] = PosData->GetPosData("REAR_RIGHT_POS", "Camera focus ready", "Value")-tempStep*5;
    		Data->Seq++;
		break;

		case 2:
			Mode[cmrRR] = vmsFocus;
			if( Data->Variable["STEP"] != "" )
			{
				String sStep = Data->Variable["STEP"];
				SetCommand32("AF", cmrRR, 0, sStep);
			}
			else
			{
				String sStep = PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Focus step count", "Value");			
				SetCommand32("AF", cmrRR, 0, sStep);
			}
			FocusStep[cmrRR] = -100;
    		Data->Seq++;
		break;

		case 3:
			if( Mode[cmrRR] == vmsError )
			{
				Data->Variable["STEP"] = "";
    			Data->Error();
    			break;
    		}

    		if (Mode[cmrRR] == vmsNone)
    		{
    			Data->Seq = 6;
    			break;
    		}

    		if (FocusStep[cmrRR] > 0)
    		{
				HWEngine->Move["REAR_RIGHT_CAMERA"] =  FocusStep[cmrRR];
				Data->SetTimeOut(m_nAutoDelay);
				FocusStep[cmrRR] = -100;
				Data->Seq++;
			}
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_CAMERA"] == true) break;
			Data->SetTimeOut(10);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			SetCommand32("ME", cmrRR, -1, "");
			Data->Seq = 3;
		break;

		case 6:
			if (HWEngine->IsMoving["REAR_RIGHT_CAMERA"] == true) break;
			Data->Variable["STEP"] = "";
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLAutoFocus2(_JobData *Data)
{
	float tempStep = 0;

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
			HWEngine->Speed["FRONT_LEFT_CAMERA"]    =  StrToFloat( SpeedData->Value["HEAD"]["Camera Auto Focus"]["Value"]);
			Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_LEFT_CAMERA"] == true) break;
    		tempStep = PosData->GetPosData("FRONT_LEFT_POS", "Focus 1 step", "Value");
			FocusStart[cmrFL] = HWEngine->ReadLP["FRONT_LEFT_CAMERA"]-tempStep*5;
    		Data->Seq++;
		break;

		case 2 :
			Mode[cmrFL] = vmsFocus;
			if( Data->Variable["STEP"] != "" )
			{
				String sStep = Data->Variable["STEP"];
				SetCommand32("AF", cmrFL, 0, sStep);
			}
			else
			{
				String sStep = PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Focus step count", "Value");			
				SetCommand32("AF", cmrFL, 0, sStep);
			}
			FocusStep[cmrFL] = -100;
    		Data->Seq++;
		break;

		case 3 :
			if( Mode[cmrFL] == vmsError )
			{
				Data->Variable["STEP"] = "";
    			Data->Error();
				break;
			}

			if (Mode[cmrFL] == vmsNone)
			{
				Data->Seq = 6;
				break;
			}

			if (FocusStep[cmrFL] > 0)
			{
				HWEngine->Move["FRONT_LEFT_CAMERA"] =  FocusStep[cmrFL];
				Data->SetTimeOut(m_nAutoDelay);
    			FocusStep[cmrFL] = -100;
				Data->Seq++;
    		}
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["FRONT_LEFT_CAMERA"] == true) break;
			Data->SetTimeOut(10);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			SetCommand32("ME", cmrFL, -1, "");
			Data->Seq = 3;
		break;

		case 6 :
			if (HWEngine->IsMoving["FRONT_LEFT_CAMERA"] == true) break;
			Data->Variable["STEP"] = "";
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRAutoFocus2(_JobData *Data)
{
	float tempStep = 0;

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
    		HWEngine->Speed["FRONT_RIGHT_CAMERA"]    =  StrToFloat( SpeedData->Value["HEAD"]["Camera Auto Focus"]["Value"]);
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] == true) break;
			tempStep = PosData->GetPosData("FRONT_RIGHT_POS", "Focus 1 step", "Value");
    		FocusStart[cmrFR] = HWEngine->ReadLP["FRONT_RIGHT_CAMERA"]-tempStep*5;
    		Data->Seq++;
		break;

		case 2 :
			Mode[cmrFR] = vmsFocus;
			if( Data->Variable["STEP"] != "" )
			{
				String sStep = Data->Variable["STEP"];
				SetCommand32("AF", cmrFR, 0, sStep);
			}
			else
			{
				String sStep = PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Focus step count", "Value");			
				SetCommand32("AF", cmrFR, 0, sStep);
			}
			FocusStep[cmrFR] = -100;
    		Data->Seq++;
		break;

		case 3 :
			if( Mode[cmrFR] == vmsError )
			{
				Data->Variable["STEP"] = "";
    			Data->Error();
    			break;
    		}

    		if (Mode[cmrFR] == vmsNone)
    		{
				Data->Seq = 6;
    			break;
    		}

    		if (FocusStep[cmrFR] > 0)
    		{
				HWEngine->Move["FRONT_RIGHT_CAMERA"] =  FocusStep[cmrFR];
				Data->SetTimeOut(m_nAutoDelay);
    			FocusStep[cmrFR] = -100;
    			Data->Seq++;
    		}
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] == true) break;
			Data->SetTimeOut(10);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			SetCommand32("ME", cmrFR, -1, "");
			Data->Seq = 3;
		break;

		case 6 :
			if (HWEngine->IsMoving["FRONT_RIGHT_CAMERA"] == true) break;
			Data->Variable["STEP"] = "";
    		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLAutoFocus2(_JobData *Data)
{
	float tempStep = 0;

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
			HWEngine->Speed["REAR_LEFT_CAMERA"]    =  StrToFloat( SpeedData->Value["HEAD"]["Camera Auto Focus"]["Value"]);
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_LEFT_CAMERA"] == true) break;
			tempStep = PosData->GetPosData("REAR_LEFT_POS", "Focus 1 step", "Value");
    		FocusStart[cmrRL] = HWEngine->ReadLP["REAR_LEFT_CAMERA"]-tempStep*5;
    		Data->Seq++;
		break;

		case 2 :
			Mode[cmrRL] = vmsFocus;
			if( Data->Variable["STEP"] != "" )
			{
				String sStep = Data->Variable["STEP"];
				SetCommand32("AF", cmrRL, 0, sStep);
			}
			else
			{
				String sStep = PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Focus step count", "Value");			
				SetCommand32("AF", cmrRL, 0, sStep);
			}
			FocusStep[cmrRL] = -100;
    		Data->Seq++;
		break;

		case 3 :
			if( Mode[cmrRL] == vmsError )
			{
				Data->Variable["STEP"] = "";
    			Data->Error();
    			break;
    		}

    		if (Mode[cmrRL] == vmsNone)
    		{
				Data->Seq = 6;
    			break;
    		}

    		if (FocusStep[cmrRL] > 0)
    		{
				HWEngine->Move["REAR_LEFT_CAMERA"] =  FocusStep[cmrRL];
				Data->SetTimeOut(m_nAutoDelay);
    			FocusStep[cmrRL] = -100;
    			Data->Seq++;
    		}
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["REAR_LEFT_CAMERA"] == true) break;
			Data->SetTimeOut(10);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			SetCommand32("ME", cmrRL, -1, "");
			Data->Seq = 3;
		break;

		case 6 :
			if (HWEngine->IsMoving["REAR_LEFT_CAMERA"] == true) break;
			Data->Variable["STEP"] = "";
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRAutoFocus2(_JobData *Data)
{
	float tempStep = 0;

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
    		HWEngine->Speed["REAR_RIGHT_CAMERA"]    =  StrToFloat( SpeedData->Value["HEAD"]["Camera Auto Focus"]["Value"]);
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving["REAR_RIGHT_CAMERA"] == true) break;
			tempStep = PosData->GetPosData("REAR_RIGHT_POS", "Focus 1 step", "Value");
    		FocusStart[cmrRR] = HWEngine->ReadLP["REAR_RIGHT_CAMERA"]-tempStep*5;
    		Data->Seq++;
		break;

		case 2 :
			Mode[cmrRR] = vmsFocus;
			if( Data->Variable["STEP"] != "" )
			{
				String sStep = Data->Variable["STEP"];
				SetCommand32("AF", cmrRR, 0, sStep);
			}
			else
			{
				String sStep = PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Focus step count", "Value");			
				SetCommand32("AF", cmrRR, 0, sStep);
			}
			FocusStep[cmrRR] = -100;
    		Data->Seq++;
		break;

		case 3 :
			if( Mode[cmrRR] == vmsError )
			{
				Data->Variable["STEP"] = "";
    			Data->Error();
    			break;
    		}

    		if (Mode[cmrRR] == vmsNone)
    		{
				Data->Seq = 6;
    			break;
    		}

    		if (FocusStep[cmrRR] > 0)
    		{
				HWEngine->Move["REAR_RIGHT_CAMERA"] =  FocusStep[cmrRR];
				Data->SetTimeOut(m_nAutoDelay);
    			FocusStep[cmrRR] = -100;
				Data->Seq++;
    		}
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving["REAR_RIGHT_CAMERA"] == true) break;
			Data->SetTimeOut(10);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			SetCommand32("ME", cmrRR, -1, "");
			Data->Seq = 3;
		break;

		case 6 :
			if (HWEngine->IsMoving["REAR_RIGHT_CAMERA"] == true) break;
			Data->Variable["STEP"] = "";
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLAlignMarkSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
    		Data->Variable["XOffset"] = 0;
    		Data->Variable["YOffset"] = 0;
			Data->Variable["RETURN" ] = false;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFL] = vmsAlign;
    		SetCommand32("GN", cmrFL, 0, "");
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
    		{
    			Data->Variable["RETURN"] = false;
    			Data->Variable["XOffset"] = 0.0;
				Data->Variable["YOffset"] = 0.0;

				LogVision->AddLog("[Error] FLAlignMarkSearch");
    			Data->Error();
    		}
    		if (Data->CheckTimeOut() == true)
    		{
    			Data->Variable["RETURN"] = false;
    			Data->Variable["XOffset"] = 0.0;
    			Data->Variable["YOffset"] = 0.0;
				Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLAlignMarkSearch");
				Data->Alarm("3012");
			}

			if( Mode[cmrFL] == vmsNone )
			{
				XPos[cmrFL] *= -1;
				YPos[cmrFL] *= 1;

				Data->Variable["RETURN"] = true;
				Data->Variable["XOffset"] = (float)XPos[cmrFL];
				Data->Variable["YOffset"] = (float)YPos[cmrFL];
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRAlignMarkSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
    		Data->Variable["XOffset"] = 0;
    		Data->Variable["YOffset"] = 0;
			Data->Variable["RETURN"] = false;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFR] = vmsAlign;
    		SetCommand32("GN", cmrFR, 0, "");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
			{
    			Data->Variable["RETURN"] = false;
    			Data->Variable["XOffset"] = 0.0;
    			Data->Variable["YOffset"] = 0.0;
    			Data->Error();
    		}
    		if (Data->CheckTimeOut() == true)
    		{
    			Data->Variable["RETURN"] = false;
    			Data->Variable["XOffset"] = 0.0;
    			Data->Variable["YOffset"] = 0.0;
    			Mode[cmrFR] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRAlignMarkSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFR] == vmsNone )
    		{
    			XPos[cmrFR] *= -1;
    			YPos[cmrFR] *= 1;

    			Data->Variable["RETURN"] = true;
    			Data->Variable["XOffset"] = (float)XPos[cmrFR];
    			Data->Variable["YOffset"] = (float)YPos[cmrFR];
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLAlignMarkSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
    		Data->Variable["XOffset"] = 0;
			Data->Variable["YOffset"] = 0;
    		Data->Variable["RETURN" ] = false;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRL] = vmsAlign;
    		SetCommand32("GN", cmrRL, 0, "");
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
    		{
    			Data->Variable["RETURN"] = false;
    			Data->Variable["XOffset"] = 0.0;
    			Data->Variable["YOffset"] = 0.0;
    			Data->Error();
    		}
    		if (Data->CheckTimeOut() == true)
    		{
    			Data->Variable["RETURN"] = false;
    			Data->Variable["XOffset"] = 0.0;
    			Data->Variable["YOffset"] = 0.0;
    			Mode[cmrRL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLAlignMarkSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrRL] == vmsNone )
    		{
    			XPos[cmrRL] *= -1;
    			YPos[cmrRL] *= 1;

    			Data->Variable["RETURN"] = true;
    			Data->Variable["XOffset"] = (float)XPos[cmrRL];
				Data->Variable["YOffset"] = (float)YPos[cmrRL];
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRAlignMarkSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
    		Data->Variable["XOffset"] = 0;
    		Data->Variable["YOffset"] = 0;
    		Data->Variable["RETURN" ] = false;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRR] = vmsAlign;
    		SetCommand32("GN", cmrRR, 0, "");
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
    		{
    			Data->Variable["RETURN"] = false;
    			Data->Variable["XOffset"] = 0.0;
    			Data->Variable["YOffset"] = 0.0;
    			Data->Error();
    		}
    		if (Data->CheckTimeOut() == true)
    		{
    			Data->Variable["RETURN"] = false;
    			Data->Variable["XOffset"] = 0.0;
    			Data->Variable["YOffset"] = 0.0;
    			Mode[cmrRR] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRAlignMarkSearch");
				Data->Alarm("3012");
			}

    		if( Mode[cmrRR] == vmsNone )
    		{
    			XPos[cmrRR] *= -1;
    			YPos[cmrRR] *= 1;

    			Data->Variable["RETURN"] = true;
    			Data->Variable["XOffset"] = (float)XPos[cmrRR];
    			Data->Variable["YOffset"] = (float)YPos[cmrRR];
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLGroupSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsGroup;
			XPos[cmrFL] = 0;
			YPos[cmrFL] = 0;
			Data->Seq++;
		break;

		case 1 :
			Mode[cmrFL] = vmsGroup;
			if( Data->Variable["MATCH_RATE_SOURCE"] != "" && Data->Variable["MATCH_RATE_TARGET"] != "" )
			{
				String sSource = Data->Variable["MATCH_RATE_SOURCE"];
				String sTarget = Data->Variable["MATCH_RATE_TARGET"];
				String sMatchRate = sSource + "," + sTarget;
				SetCommand32("1G", cmrFL, 0, sMatchRate);
			}
			else
			{
				SetCommand32("1G", cmrFL, 0, "");
			}
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
    		{
    			XPos[cmrFL] = 0;
    			YPos[cmrFL] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrFL] = 0;
    			YPos[cmrFL] = 0;
    			Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLGroupSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFL] == vmsNone )
    		{
    			XPos[cmrFL] *= -1;
				YPos[cmrFL] *= 1;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRGroupSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsGroup;
			XPos[cmrFR] = 0;
			YPos[cmrFR] = 0;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFR] = vmsGroup;
			if( Data->Variable["MATCH_RATE_SOURCE"] != "" && Data->Variable["MATCH_RATE_TARGET"] != "" )
			{
				String sSource = Data->Variable["MATCH_RATE_SOURCE"];
				String sTarget = Data->Variable["MATCH_RATE_TARGET"];
				String sMatchRate = sSource + "," + sTarget;
				SetCommand32("3G", cmrFR, 0, sMatchRate);
			}
			else
			{
				SetCommand32("3G", cmrFR, 0, "");
			}
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
    		{
    			XPos[cmrFR] = 0;
    			YPos[cmrFR] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrFR] = 0;
    			YPos[cmrFR] = 0;
    			Mode[cmrFR] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRGroupSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFR] == vmsNone )
    		{
    			XPos[cmrFR] *= -1;
    			YPos[cmrFR] *= 1;
    			Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLGroupSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsGroup;
			XPos[cmrRL] = 0;
			YPos[cmrRL] = 0;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRL] = vmsGroup;
			if( Data->Variable["MATCH_RATE_SOURCE"] != "" && Data->Variable["MATCH_RATE_TARGET"] != "" )
			{
				String sSource = Data->Variable["MATCH_RATE_SOURCE"];
				String sTarget = Data->Variable["MATCH_RATE_TARGET"];
				String sMatchRate = sSource + "," + sTarget;
				SetCommand32("4G", cmrRL, 0, sMatchRate);
			}
			else
			{
				SetCommand32("4G", cmrRL, 0, "");
			}
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
    		{
    			XPos[cmrRL] = 0;
    			YPos[cmrRL] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrRL] = 0;
    			YPos[cmrRL] = 0;
    			Mode[cmrRL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLGroupSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrRL] == vmsNone )
    		{
    			XPos[cmrRL] *= -1;
    			YPos[cmrRL] *= 1;
    			Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRGroupSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
			XPos[cmrRR] = 0;
			YPos[cmrRR] = 0;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRR] = vmsGroup;
			if( Data->Variable["MATCH_RATE_SOURCE"] != "" && Data->Variable["MATCH_RATE_TARGET"] != "" )
			{
				String sSource = Data->Variable["MATCH_RATE_SOURCE"];
				String sTarget = Data->Variable["MATCH_RATE_TARGET"];
				String sMatchRate = sSource + "," + sTarget;
				SetCommand32("6G", cmrRR, 0, sMatchRate);
			}
			else
			{
				SetCommand32("6G", cmrRR, 0, "");
			}
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
    		{
    			XPos[cmrRR] = 0;
    			YPos[cmrRR] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrRR] = 0;
    			YPos[cmrRR] = 0;
    			Mode[cmrRR] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRGroupSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrRR] == vmsNone )
    		{
    			XPos[cmrRR] *= -1;
    			YPos[cmrRR] *= 1;
    			Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLPadSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFL] = vmsPad;
    		SetCommand32("1P", cmrFL, 0, "");
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
    		{
    			XPos[cmrFL] = 0;
    			YPos[cmrFL] = 0;
				Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
			{
    			XPos[cmrFL] = 0;
				YPos[cmrFL] = 0;
    			Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLPadSearch");
				Data->Alarm("3012");
			}

    		if( Mode[cmrFL] == vmsNone )
			{
    			XPos[cmrFL] *= -1;
				YPos[cmrFL] *= 1;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRPadSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFR] = vmsPad;
			SetCommand32("3P", cmrFR, 0, "");
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
    		{
    			XPos[cmrFR] = 0;
    			YPos[cmrFR] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrFR] = 0;
    			YPos[cmrFR] = 0;
    			Mode[cmrFR] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRPadSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFR] == vmsNone )
    		{
    			XPos[cmrFR] *= -1;
    			YPos[cmrFR] *= 1;
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLPadSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRL] = vmsPad;
			SetCommand32("4P", cmrRL, 0, "");
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
    		{
    			XPos[cmrRL] = 0;
    			YPos[cmrRL] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrRL] = 0;
    			YPos[cmrRL] = 0;
    			Mode[cmrRL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLPadSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrRL] == vmsNone )
    		{
    			XPos[cmrRL] *= -1;
    			YPos[cmrRL] *= 1;
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRPadSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRR] = vmsPad;
    		SetCommand32("6P", cmrRR, 0, "");
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
    		{
    			XPos[cmrRR] = 0;
    			YPos[cmrRR] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrRR] = 0;
    			YPos[cmrRR] = 0;
    			Mode[cmrRR] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRPadSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrRR] == vmsNone )
    		{
    			XPos[cmrRR] *= -1;
    			YPos[cmrRR] *= 1;
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RecipeLoad(_JobData *Data)
{
	AnsiString RecipeName = "";

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFL] = vmsRecipe;
			RecipeName = Data->Variable["Name"];
    		SetCommand32("RN", cmrFL, 0, RecipeName);
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
    		{
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RecipeLoad");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFL] == vmsNone )
    		{
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::IlluminatorOn(_JobData *Data)
{
	if (OptionData->GetOptionBool("Vision Illuminator IO") == true)
	{
		HWEngine->OnOff["ILLUMINATOR"] = ioOn;
	}
	Data->Stop();
	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_ILLUMINATOR_ON , 0);
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::IlluminatorOff(_JobData *Data)
{
	if (OptionData->GetOptionBool("Vision Illuminator IO") == true)
	{
		HWEngine->OnOff["ILLUMINATOR"] = ioOff;
	}
	Data->Stop();
	SendMessage(MainForm->Handle , UM_UIUPDATE , SM_ILLUMINATOR_OFF , 0);
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::VCRIlluminatorOn(_JobData *Data)
{
	if( HWEngine->IOExist["VCR_ILLUMINATOR_POWER"] ){
		HWEngine->OnOff["VCR_ILLUMINATOR_POWER"] = ioOn;
	}
	Data->Stop();
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::VCRIlluminatorOff(_JobData *Data)
{
	if( HWEngine->IOExist["VCR_ILLUMINATOR_POWER"] ){
		HWEngine->OnOff["VCR_ILLUMINATOR_POWER"] = ioOff;
    }
	Data->Stop();
}
//---------------------------------------------------------------------------

void _AutoVision::Open()
{
	PMServer->Port = Port;
	PMServer->Open();
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLSaveImage(_JobData *Data)
{
	AnsiString Name = "";

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFL] = vmsSaveImage;
    		Name = Data->Variable["IMGNAME"];
			SetCommand108("SA", cmrFL, 0, Name);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
    		{
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
				Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLSaveImage");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFL] == vmsNone )
    		{
				Data->SetTimeOut(200);
				Data->Seq++;
			}
		break;

		case 3 :
			if( Data->CheckTimeOut() == true )
			{
                Data->Stop();
            }
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRSaveImage(_JobData *Data)
{
	AnsiString Name = "";

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFR] = vmsSaveImage;
			Name = Data->Variable["IMGNAME"];
			SetCommand108("SA", cmrFR, 0, Name);
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
    		{
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			Mode[cmrFR] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRSaveImage");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFR] == vmsNone )
    		{
				Data->SetTimeOut(200);
				Data->Seq++;
			}
		break;

		case 3 :
			if( Data->CheckTimeOut() == true )
			{
                Data->Stop();
            }
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLSaveImage(_JobData *Data)
{
	AnsiString Name = "";

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRL] = vmsSaveImage;
			Name = Data->Variable["IMGNAME"];
			SetCommand108("SA", cmrRL, 0, Name);
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
    		{
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
    		{
    			Mode[cmrRL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLSaveImage");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrRL] == vmsNone )
    		{
				Data->SetTimeOut(200);
				Data->Seq++;
			}
		break;

		case 3 :
			if( Data->CheckTimeOut() == true )
			{
                Data->Stop();
            }
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRSaveImage(_JobData *Data)
{
	AnsiString Name = "";

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRR] = vmsSaveImage;
			Name = Data->Variable["IMGNAME"];
			SetCommand108("SA", cmrRR, 0, Name);
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
    		{
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			Mode[cmrRR] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRSaveImage");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrRR] == vmsNone )
    		{
				Data->SetTimeOut(200);
				Data->Seq++;
			}
		break;

		case 3 :
			if( Data->CheckTimeOut() == true )
			{
                Data->Stop();
            }
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLUMSearch(_JobData *Data)
{
	AnsiString Name = "";

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFL] = vmsUMSearch;
			Name = Data->Variable["UMNAME"];
    		SetCommand32("UM", cmrFL, 0, Name);
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
    		{
    			XPos[cmrFL] = 0;
    			YPos[cmrFL] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrFL] = 0;
    			YPos[cmrFL] = 0;
    			Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLUMSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFL] == vmsNone )
    		{
    			XPos[cmrFL] *= -1;
    			YPos[cmrFL] *= 1;
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRUMSearch(_JobData *Data)
{
	AnsiString Name = "";

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrFR] = vmsUMSearch;
			Name = Data->Variable["UMNAME"];
    		SetCommand32("UM", cmrFR, 0, Name);
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
    		{
    			XPos[cmrFR] = 0;
    			YPos[cmrFR] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrFR] = 0;
    			YPos[cmrFR] = 0;
    			Mode[cmrFR] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRUMSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFR] == vmsNone )
    		{
    			XPos[cmrFR] *= -1;
    			YPos[cmrFR] *= 1;
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLUMSearch(_JobData *Data)
{
	AnsiString Name = "";

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRL] = vmsUMSearch;
			Name = Data->Variable["UMNAME"];
    		SetCommand32("UM", cmrRL, 0, Name);
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
    		{
    			XPos[cmrRL] = 0;
    			YPos[cmrRL] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrRL] = 0;
    			YPos[cmrRL] = 0;
    			Mode[cmrRL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLUMSearch");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrRL] == vmsNone )
    		{
    			XPos[cmrRL] *= -1;
    			YPos[cmrRL] *= 1;
    			Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRUMSearch(_JobData *Data)
{
	AnsiString Name = "";

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
    		Data->Seq++;
		break;

		case 1 :
			Mode[cmrRR] = vmsUMSearch;
			Name = Data->Variable["UMNAME"];
    		SetCommand32("UM", cmrRR, 0, Name);
    		Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
    		Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
    		{
    			XPos[cmrRR] = 0;
    			YPos[cmrRR] = 0;
    			Data->Error();
    		}

    		if (Data->CheckTimeOut() == true)
    		{
    			XPos[cmrRR] = 0;
    			YPos[cmrRR] = 0;
    			Mode[cmrRR] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRUMSearch");
    			Data->Alarm("3012");
    		}

    		if( Mode[cmrRR] == vmsNone )
    		{
    			XPos[cmrRR] *= -1;
    			YPos[cmrRR] *= 1;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLAlignMarkSearchAndMove(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Start("FLAlignMarkSearch");
    		Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("FLAlignMarkSearch") == jbsError )
    		{
				Data->Error();
    		}
    		else if( JobDataList->GetState("FLAlignMarkSearch") == jbsNone )
    		{
    			Data->Seq++;
			}
		break;

		case 2 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = HWEngine->ReadLP["FRONT_LEFT_HEAD"] + XPos[cmrFL];
			JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["FG"] = HWEngine->ReadLP["FRONT_GANTRY"]    + YPos[cmrFL];
			JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";
			JobDataList->Start("MoveLinearAll");

			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRAlignMarkSearchAndMove(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Start("FRAlignMarkSearch");
			Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("FRAlignMarkSearch") == jbsError )
    		{
    			Data->Error();
    		}
    		else if( JobDataList->GetState("FRAlignMarkSearch") == jbsNone )
    		{
    			Data->Seq++;
    		}
		break;

		case 2 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["FR"] = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] + XPos[cmrFR];
			JobDataList->Variable["MoveLinearAll"]["FG"] = HWEngine->ReadLP["FRONT_GANTRY"]     + YPos[cmrFR];
			JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";
			JobDataList->Start("MoveLinearAll");

			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLAlignMarkSearchAndMove(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Start("RLAlignMarkSearch");
    		Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("RLAlignMarkSearch") == jbsError )
    		{
    			Data->Error();
    		}
			else if( JobDataList->GetState("RLAlignMarkSearch") == jbsNone )
			{
    			Data->Seq++;
			}
		break;

		case 2 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["RL"] = HWEngine->ReadLP["REAR_LEFT_HEAD"] + XPos[cmrRL];
			JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["RG"] = HWEngine->ReadLP["REAR_GANTRY"]    + YPos[cmrRL];
			JobDataList->Start("MoveLinearAll");

			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRAlignMarkSearchAndMove(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			JobDataList->Start("RRAlignMarkSearch");
    		Data->Seq++;
		break;

		case 1 :
			if( JobDataList->GetState("RRAlignMarkSearch") == jbsError )
    		{
    			Data->Error();
    		}
    		else if( JobDataList->GetState("RRAlignMarkSearch") == jbsNone )
    		{
    			Data->Seq++;
    		}
		break;

		case 2 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
			JobDataList->Variable["MoveLinearAll"]["RR"] = HWEngine->ReadLP["REAR_RIGHT_HEAD"] + XPos[cmrRR];
			JobDataList->Variable["MoveLinearAll"]["RG"] = HWEngine->ReadLP["REAR_GANTRY"]     + YPos[cmrRR];
			JobDataList->Start("MoveLinearAll");

			Data->Seq++;
		break;

		case 3 :
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}

			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.04 : Blob image Function
void _fastcall _AutoVision::FLSaveImageB(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrFL] = vmsSaveImageB;
			String type = Data->Variable["TYPE"];
			SetCommand32("BA", cmrFL, 0, type);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
        }
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
    		{
				Data->Variable["RETURN"] = false;
				Data->Error();
    		}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLSaveImageB");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFL] == vmsNone )
    		{
				Data->Variable["RETURN"] = true;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.04 : Blob image Function
void _fastcall _AutoVision::FRSaveImageB(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrFR] = vmsSaveImageB;
			String type = Data->Variable["TYPE"];
			SetCommand32("BA", cmrFR, 0, type);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
        }
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
    		{
				Data->Variable["RETURN"] = false;
				Data->Error();
    		}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrFR] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRSaveImageB");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFR] == vmsNone )
    		{
				Data->Variable["RETURN"] = true;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.04 : Blob image Function
void _fastcall _AutoVision::RLSaveImageB(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrRL] = vmsSaveImageB;
			String type = Data->Variable["TYPE"];
			SetCommand32("BA", cmrRL, 0, type);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
        }
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
    		{
				Data->Variable["RETURN"] = false;
				Data->Error();
    		}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrRL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLSaveImageB");
				Data->Alarm("3012");
    		}

			if( Mode[cmrRL] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.04 : Blob image Function
void _fastcall _AutoVision::RRSaveImageB(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrRR] = vmsSaveImageB;
			String type = Data->Variable["TYPE"];
			SetCommand32("BA", cmrRR, 0, type);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
        }
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
    		{
				Data->Variable["RETURN"] = false;
				Data->Error();
    		}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrRR] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRSaveImageB");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrRR] == vmsNone )
    		{
				Data->Variable["RETURN"] = true;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.04 : Blob image Function
void _fastcall _AutoVision::FLSetBlobImage(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrFL] = vmsSetBlob;
			String offset = "";

			if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
			{
				offset = FormatFloat("0",PinBlobMng->FL_OFFSET.X*-1)+",0";
			}
			SetCommand32("BO", cmrFL, 0, offset);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
    		{
				Data->Variable["RETURN"] = false;
				Data->Error();
    		}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLSetBlobImage");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFL] == vmsNone )
    		{
				Data->Variable["RETURN"] = true;
				PinBlobMng->BlobResultLoad("FL");
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.04 : Blob image Function
void _fastcall _AutoVision::FRSetBlobImage(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrFR] = vmsSetBlob;
			String offset = "";

			if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
			{
				offset = FormatFloat("0",PinBlobMng->FR_OFFSET.X*-1)+","+FormatFloat("0",PinBlobMng->FLFR_Y_OFFSET*-1);
			}
			SetCommand32("BO", cmrFR, 0, offset);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
    		{
				Data->Variable["RETURN"] = false;
				Data->Error();
    		}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrFR] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRSetBlobImage");
				Data->Alarm("3012");
    		}

    		if( Mode[cmrFR] == vmsNone )
    		{
				Data->Variable["RETURN"] = true;
				PinBlobMng->BlobResultLoad("FR");
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.04 : Blob image Function
void _fastcall _AutoVision::RLSetBlobImage(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrRL] = vmsSetBlob;
			String offset = "";

			if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
			{
				offset = FormatFloat("0",PinBlobMng->RL_OFFSET.X*-1)+",0";
			}
			SetCommand32("BO", cmrRL, 0, offset);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
			{
				Data->Variable["RETURN"] = false;
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrRL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLSetBlobImage");
				Data->Alarm("3012");
			}

			if( Mode[cmrRL] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
				PinBlobMng->BlobResultLoad("RL");
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.04 : Blob image Function
void _fastcall _AutoVision::RRSetBlobImage(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrRR] = vmsSetBlob;
			String offset = "";

			if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )
			{
				offset = FormatFloat("0",PinBlobMng->RR_OFFSET.X*-1)+","+FormatFloat("0",PinBlobMng->RLRR_Y_OFFSET*-1);
			}
			SetCommand32("BO", cmrRR, 0, offset);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
    		{
				Data->Variable["RETURN"] = false;
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrRR] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRSetBlobImage");
				Data->Alarm("3012");
			}

			if( Mode[cmrRR] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
              	PinBlobMng->BlobResultLoad("RR");

			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FLTEGPinSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
			Mode[cmrFL] = vmsTegPin;
			if( Data->Variable["MATCH_RATE_SOURCE"] != "" && Data->Variable["MATCH_RATE_TARGET"] != "" )
			{
				String sSource = Data->Variable["MATCH_RATE_SOURCE"];
				String sTarget = Data->Variable["MATCH_RATE_TARGET"];
				String sMatchRate = sSource + "," + sTarget;
				SetCommand32("1Q", cmrFL, 0, sMatchRate);
			}
			else
			{
				SetCommand32("1Q", cmrFL, 0, "");
			}
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
			{
				Data->Variable["RETURN"] = false;
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Data->Variable["RETURN"] = false;
				Mode[cmrFL] = vmsError;
				XPos[cmrFL] = 0;
				YPos[cmrFL] = 0;
				LogVision->AddLog("[ALARM:3012] FLTEGPinSearch");
				Data->Alarm("3012");				
			}

			if( Mode[cmrFL] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
    			XPos[cmrFL] *= -1;
				YPos[cmrFL] *= 1;				
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FRTEGPinSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
			Mode[cmrFR] = vmsTegPin;
			if( Data->Variable["MATCH_RATE_SOURCE"] != "" && Data->Variable["MATCH_RATE_TARGET"] != "" )
			{
				String sSource = Data->Variable["MATCH_RATE_SOURCE"];
				String sTarget = Data->Variable["MATCH_RATE_TARGET"];
				String sMatchRate = sSource + "," + sTarget;
				SetCommand32("3Q", cmrFR, 0, sMatchRate);
			}
			else
			{
				SetCommand32("3Q", cmrFR, 0, "");
			}
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
			{
				Data->Variable["RETURN"] = false;
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrFR] = vmsError;
				XPos[cmrFR] = 0;
				YPos[cmrFR] = 0;
				LogVision->AddLog("[ALARM:3012] FRTEGPinSearch");
				Data->Alarm("3012");				
			}

			if( Mode[cmrFR] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
				XPos[cmrFR] *= -1;
				YPos[cmrFR] *= 1;				
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RLTEGPinSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
			Mode[cmrRL] = vmsTegPin;
			if( Data->Variable["MATCH_RATE_SOURCE"] != "" && Data->Variable["MATCH_RATE_TARGET"] != "" )
			{
				String sSource = Data->Variable["MATCH_RATE_SOURCE"];
				String sTarget = Data->Variable["MATCH_RATE_TARGET"];
				String sMatchRate = sSource + "," + sTarget;
				SetCommand32("4Q", cmrRL, 0, sMatchRate);
			}
			else
			{
				SetCommand32("4Q", cmrRL, 0, "");
			}
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
			{
				Data->Variable["RETURN"] = false;
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Data->Variable["RETURN"] = false;
				Mode[cmrRL] = vmsError;
				XPos[cmrRL] = 0;
				YPos[cmrRL] = 0;
				LogVision->AddLog("[ALARM:3012] RLTEGPinSearch");
				Data->Alarm("3012");				
			}

			if( Mode[cmrRL] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
				XPos[cmrRL] *= -1;
				YPos[cmrRL] *= 1;				
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RRTEGPinSearch(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
			Data->Variable["RETURN" ] = false;
			Data->Seq++;
		break;

		case 1 :
			Mode[cmrRR] = vmsTegPin;
			if( Data->Variable["MATCH_RATE_SOURCE"] != "" && Data->Variable["MATCH_RATE_TARGET"] != "" )
			{
				String sSource = Data->Variable["MATCH_RATE_SOURCE"];
				String sTarget = Data->Variable["MATCH_RATE_TARGET"];
				String sMatchRate = sSource + "," + sTarget;
				SetCommand32("6Q", cmrRR, 0, sMatchRate);
			}
			else
			{
				SetCommand32("6Q", cmrRR, 0, "");
			}
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
			{
				Data->Variable["RETURN"] = false;
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
    			Data->Variable["RETURN"] = false;
				Mode[cmrRR] = vmsError;
				XPos[cmrRR] = 0;
				YPos[cmrRR] = 0;
				LogVision->AddLog("[ALARM:3012] RRTEGPinSearch");
				Data->Alarm("3012");				
			}

			if( Mode[cmrRR] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
				XPos[cmrRR] *= -1;
				YPos[cmrRR] *= 1;				
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FLScreenClear(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
			Mode[cmrFL] = vmsScreenClear;
			SetCommand32("SC", cmrFL, 0, "");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
			{
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLScreenClear");
				Data->Alarm("3012");
			}

			if( Mode[cmrFL] == vmsNone )
			{
				Data->Stop();
			}
		break;
    }
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FRScreenClear(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
			Mode[cmrFR] = vmsScreenClear;
			SetCommand32("SC", cmrFR, 0, "");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
			{
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Mode[cmrFR] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRScreenClear");
				Data->Alarm("3012");
			}

			if( Mode[cmrFR] == vmsNone )
			{
				Data->Stop();
			}
		break;
    }
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RLScreenClear(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
			Mode[cmrRL] = vmsScreenClear;
			SetCommand32("SC", cmrRL, 0, "");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
			{
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Mode[cmrRL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLScreenClear");
				Data->Alarm("3012");
			}

			if( Mode[cmrRL] == vmsNone )
			{
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RRScreenClear(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
			Mode[cmrRR] = vmsScreenClear;
			SetCommand32("SC", cmrRR, 0, "");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
			{
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Mode[cmrRR] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRScreenClear");
				Data->Alarm("3012");
			}

			if( Mode[cmrRR] == vmsNone )
			{
				Data->Stop();
			}
		break;
    }
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FLModelSave(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFL] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrFL] = vmsModelSave;
			String sRcp = Data->Variable["RECIPE_NAME"];
			String sType = Data->Variable["TYPE"];
			String sFile = Data->Variable["FILE"];
			String sData = sRcp + "," + sType + "," + sFile;
			SetCommand32("SC", cmrFL, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[cmrFL] == vmsError)
			{
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Mode[cmrFL] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLModelSave");
				Data->Alarm("3012");
			}

			if( Mode[cmrFL] == vmsNone )
			{
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FRModelSave(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrFR] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrFR] = vmsModelSave;
			String sRcp = Data->Variable["RECIPE_NAME"];
			String sType = Data->Variable["TYPE"];
			String sFile = Data->Variable["FILE"];
			String sData = sRcp + "," + sType + "," + sFile;
			SetCommand32("SC", cmrFR, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[cmrFR] == vmsError)
			{
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Mode[cmrFR] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRModelSave");
				Data->Alarm("3012");
			}

			if( Mode[cmrFR] == vmsNone )
			{
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RLModelSave(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRL] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrRL] = vmsModelSave;
			String sRcp = Data->Variable["RECIPE_NAME"];
			String sType = Data->Variable["TYPE"];
			String sFile = Data->Variable["FILE"];
			String sData = sRcp + "," + sType + "," + sFile;
			SetCommand32("SC", cmrRL, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[cmrRL] == vmsError)
			{
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Mode[cmrRL] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLModelSave");
				Data->Alarm("3012");
			}

			if( Mode[cmrRL] == vmsNone )
			{
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RRModelSave(_JobData* Data)
{
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[cmrRR] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{
			Mode[cmrRR] = vmsModelSave;
			String sRcp = Data->Variable["RECIPE_NAME"];
			String sType = Data->Variable["TYPE"];
			String sFile = Data->Variable["FILE"];
			String sData = sRcp + "," + sType + "," + sFile;
			SetCommand32("SC", cmrRR, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
        }
		break;

		case 2 :
			if (Mode[cmrRR] == vmsError)
			{
				Data->Error();
			}
			if (Data->CheckTimeOut() == true)
			{
				Mode[cmrRR] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRModelSave");
				Data->Alarm("3012");
			}

			if( Mode[cmrRR] == vmsNone )
			{
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FLModelRange(_JobData* Data)
{
	int Camera = cmrFL;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			String sStartX = Data->Variable["START_X"];
			String sEndX   = Data->Variable["END_X"];
			String sStartY = Data->Variable["START_Y"];			
			String sEndY   = Data->Variable["END_Y"];		
			String sData   = sStartX + "," + sStartY + "," + sEndX  + "," + sEndY;
			SetCommand32("MR", Camera, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
    		{
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
    		{
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLModelRange");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
				XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FRModelRange(_JobData* Data)
{
	int Camera = cmrFR;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			String sStartX = Data->Variable["START_X"];
			String sEndX   = Data->Variable["END_X"];
			String sStartY = Data->Variable["START_Y"];			
			String sEndY   = Data->Variable["END_Y"];		
			String sData   = sStartX + "," + sStartY + "," + sEndX  + "," + sEndY;
			SetCommand32("MR", Camera, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
    		{
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
    		{
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRModelRange");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RLModelRange(_JobData* Data)
{
	int Camera = cmrRL;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			String sStartX = Data->Variable["START_X"];
			String sEndX   = Data->Variable["END_X"];
			String sStartY = Data->Variable["START_Y"];			
			String sEndY   = Data->Variable["END_Y"];		
			String sData   = sStartX + "," + sStartY + "," + sEndX  + "," + sEndY;
			SetCommand32("MR", Camera, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
    		{
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
    		{
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLModelRange");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RRModelRange(_JobData* Data)
{
	int Camera = cmrRR;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			String sStartX = Data->Variable["START_X"];
			String sEndX   = Data->Variable["END_X"];
			String sStartY = Data->Variable["START_Y"];			
			String sEndY   = Data->Variable["END_Y"];		
			String sData   = sStartX + "," + sStartY + "," + sEndX  + "," + sEndY;
			SetCommand32("MR", Camera, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
    		{
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
    		{
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRModelRange");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FLSearchRange(_JobData* Data)
{
	int Camera = cmrFL;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			String sStartX = Data->Variable["START_X"];
			String sEndX   = Data->Variable["END_X"];
			String sStartY = Data->Variable["START_Y"];			
			String sEndY   = Data->Variable["END_Y"];		
			String sData   = sStartX + "," + sStartY + "," + sEndX  + "," + sEndY;
			SetCommand32("SR", Camera, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
    		{
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
    		{
				XPos[Camera] = 0;
				YPos[Camera] = 0;
				Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLSearchRange");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FRSearchRange(_JobData* Data)
{
	int Camera = cmrFR;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			String sStartX = Data->Variable["START_X"];
			String sEndX   = Data->Variable["END_X"];
			String sStartY = Data->Variable["START_Y"];			
			String sEndY   = Data->Variable["END_Y"];		
			String sData   = sStartX + "," + sStartY + "," + sEndX  + "," + sEndY;
			SetCommand32("SR", Camera, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
    		{
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
    		{
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRSearchRange");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RLSearchRange(_JobData* Data)
{
	int Camera = cmrRL;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			String sStartX = Data->Variable["START_X"];
			String sEndX   = Data->Variable["END_X"];
			String sStartY = Data->Variable["START_Y"];			
			String sEndY   = Data->Variable["END_Y"];		
			String sData   = sStartX + "," + sStartY + "," + sEndX  + "," + sEndY;
			SetCommand32("SR", Camera, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
    		{
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
    		{
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLSearchRange");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RRSearchRange(_JobData* Data)
{
	int Camera = cmrRR;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}

			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			String sStartX = Data->Variable["START_X"];
			String sEndX   = Data->Variable["END_X"];
			String sStartY = Data->Variable["START_Y"];			
			String sEndY   = Data->Variable["END_Y"];		
			String sData   = sStartX + "," + sStartY + "," + sEndX  + "," + sEndY;
			SetCommand32("SR", Camera, 0, sData);
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
    		{
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
			{
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRSearchRange");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------    

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FLRegisterTEGPin(_JobData* Data)
{
	int Camera = cmrFL;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Data->Variable["RETURN"] = false;
			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			SetCommand32("MQ", Camera, 0, "");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
			{
				Data->Variable["RETURN"] = false;
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
			{
				Data->Variable["RETURN"] = false;
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] FLRegisterTEGPin");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::FRRegisterTEGPin(_JobData* Data)
{
	int Camera = cmrFR;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Data->Variable["RETURN"] = false;
			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			SetCommand32("MQ", Camera, 0, "");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
			{
				Data->Variable["RETURN"] = false;
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
			{
				Data->Variable["RETURN"] = false;
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] FRRegisterTEGPin");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RLRegisterTEGPin(_JobData* Data)
{
	int Camera = cmrRL;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Data->Variable["RETURN"] = false;
			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			SetCommand32("MQ", Camera, 0, "");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
			{
				Data->Variable["RETURN"] = false;
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
			{
				Data->Variable["RETURN"] = false;
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] RLRegisterTEGPin");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
			}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void _fastcall _AutoVision::RRRegisterTEGPin(_JobData* Data)
{
	int Camera = cmrRR;
	
	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Variable["RETURN"] = true;
				Data->Stop();
				break;
			}

			Data->Variable["RETURN"] = false;
			Mode[Camera] = vmsNone;
			Data->Seq++;
		break;

		case 1 :
		{        
			Mode[Camera] = vmsGroup;
			SetCommand32("MQ", Camera, 0, "");
			Data->SetTimeOut(StrToIntDef(TimeData->Value["TIMEOUT"]["Vision Communication"]["Value"],0 ));
			Data->Seq++;
		}
		break;

		case 2 :
			if (Mode[Camera] == vmsError)
			{
				Data->Variable["RETURN"] = false;
				XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Data->Error();
    		}

			if (Data->CheckTimeOut() == true)
			{
				Data->Variable["RETURN"] = false;
    			XPos[Camera] = 0;
    			YPos[Camera] = 0;
    			Mode[Camera] = vmsError;
				LogVision->AddLog("[ALARM:3012] RRRegisterTEGPin");
				Data->Alarm("3012");
    		}

			if( Mode[Camera] == vmsNone )
			{
				Data->Variable["RETURN"] = true;
    			XPos[Camera] *= -1;
				YPos[Camera] *= 1;
				Data->Stop();
    		}
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall _AutoVision::FLPinAdjust(_JobData* Data)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		Data->Stop();
		LogEqp->AddLog("[ERROR] Vision Pin Adjust : Auto Mode not allowed ------------");
	}

	String sSection    = "FrontLeft";
	String sCameraName = "FRONT_LEFT_CAMERA";
	String sProberName = "FRONT_LEFT_PROBER";
	String sHeader     = "FL";

	E_PIN_AXIS Axis = PIN_FRONT_LEFT;
	int Camera = cmrFL;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Front Left Pin auto adjust.");

			PinSearchFailCount = 0;

			DCMCTRL->SelectPin = Axis;
			DCMCTRL->PinLight  = Axis;
			DCMCTRL->Speed     = DCMCTRL->s_PIN_DETECT.Speed_Low;

    		HWEngine->OnOff["ILLUMINATOR"] = ioOn;

			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"];
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Variable["RecipeLoad"]["Name"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
    		JobDataList->Start("RecipeLoad");

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			XPinStopFlag = false;
			YPinStopFlag = false;
			Direction = "";
    		Data->Seq++;
		break;

		case 1 :
		{
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break; 
						
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			if( JobDataList->GetState(sHeader + "Illuminator") == jbsRun ) break;

			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed[sCameraName] = Speed;
			HWEngine->Move[sCameraName]  = DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"];

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed[sProberName] = Speed;
			HWEngine->Move[sProberName]  = DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"];

			Data->SetDelay(500);
			Data->Seq++;
        }
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->IsMoving[sCameraName] ) break;
			if( HWEngine->IsMoving[sProberName] ) break;

			Data->Seq++;
		break;

		case 3 :
			if( DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] == true )
			{
				JobDataList->Variable[sHeader + "AutoFocus2"]["STEP"] = DCMCTRL->DataPinAdjust->SValue[sSection]["FocusStep"];
				JobDataList->Start(sHeader + "AutoFocus2");
			}
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState(sHeader + "AutoFocus2") == jbsRun ) break;

			Data->SetDelay(30);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckDelay() == false) break;

			JobDataList->Start(sHeader + "TEGPinSearch");

			Data->Seq++;
		break;

		case 6 :
		{
			if( JobDataList->GetState(sHeader + "TEGPinSearch") == jbsRun ) break;

			bool Return = JobDataList->Variable[sHeader + "TEGPinSearch"]["RETURN"];

			if( Return == false )
			{
				PinSearchFailCount = PinSearchFailCount+1;
				
				if( DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] > 0 )
    			{
    				if( PinSearchFailCount >= DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] )
    				{
						Data->Alarm("3062");
						break;
    				}
				}	
							
				Data->SetDelay(300);
				Data->Seq = 5;
				break;
			}

			Data->Seq++;
		}
		break;

		case 7 :
			PinSearchFailCount = 0;
			
			if( XPos[Camera] < 5 && XPos[Camera] > -5 )
    		{
    			XPinStopFlag = true;
			}
    		else
			{
    			XPinStopFlag = false;
    		}

    		if( YPos[Camera] < 5 && YPos[Camera] > -5 )
    		{
    			YPinStopFlag = true;
    		}
    		else
    		{
    			YPinStopFlag = false;
    		}
    		Old_Direction = Direction;

    		Direction = "";
			if( XPos[Camera] > 1 )
			{
				Direction = Direction + "XN";
			}
			else if( XPos[Camera] < -1 )
			{
				Direction = Direction + "XP";
			}

    		if( YPos[Camera] > 1 )
    		{
    			Direction = Direction + "YN";
    		}
    		else if( YPos[Camera] < -1 )
    		{
    			Direction = Direction + "YP";
    		}

    		if( Old_Direction != Direction )
			{
    			float Xpos = fabs(XPos[Camera]) ;
				float Ypos = fabs(YPos[Camera]) ;

    			if     ( Xpos > 80  || Ypos > 80 ) DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_High;
    			else if( Xpos > 10  || Ypos > 10 ) DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_Low;
    			else							   DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_VeryLow;

    			DCMCTRL->Stop = true;
				Data->SetDelay(100);
    			Data->Seq++;
    		}
			else
    		{
				if( XPinStopFlag == true && YPinStopFlag == true )
    			{
					DCMCTRL->Stop = true;
					Data->Seq = 9;

					DCMCTRL->PinLight = PIN_NONE;

					int IllumiValue = StrToIntDef(PosData->Value["FRONT_LEFT_POS"]["Vision Illuminator"]["Value"],0);
					JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = IllumiValue;
					JobDataList->Start(sHeader + "Illuminator");

					JobDataList->Start(sHeader + "ScreenClear");
				}
				else
    			{
    				Data->Seq = 5;
				}
    		}
		break;

		case 8 :
			if( Data->CheckDelay() == false ) break;

			DCMCTRL->Move[Axis] = Direction;
    		Data->Seq = 5;
		break;

		case 9 :
			Data->Stop();
			LogEqp->AddLog("[END] Front Left Pin auto adjust.");
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall _AutoVision::FRPinAdjust(_JobData* Data)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		Data->Stop();
		LogEqp->AddLog("[ERROR] Vision Pin Adjust : Auto Mode not allowed ------------");
	}

	String sSection    = "FrontRight";
	String sCameraName = "FRONT_RIGHT_CAMERA";
	String sProberName = "FRONT_RIGHT_PROBER";
	String sHeader     = "FR";

	E_PIN_AXIS Axis = PIN_FRONT_RIGHT;
	int Camera = cmrFR;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Front Right Pin auto adjust.");

			PinSearchFailCount = 0;

			DCMCTRL->SelectPin = Axis;
			DCMCTRL->PinLight  = Axis;
			DCMCTRL->Speed     = DCMCTRL->s_PIN_DETECT.Speed_Low;

    		HWEngine->OnOff["ILLUMINATOR"] = ioOn;

			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"];
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Variable["RecipeLoad"]["Name"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
    		JobDataList->Start("RecipeLoad");

    		JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			XPinStopFlag = false;
			YPinStopFlag = false;
			Direction = "";
    		Data->Seq++;
		break;

		case 1 :
		{
			if( JobDataList->GetState("MoveLinearAll") == jbsError )         
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break; 
						
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			if( JobDataList->GetState(sHeader + "Illuminator") == jbsRun ) break;

			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed[sCameraName] = Speed;
			HWEngine->Move[sCameraName]  = DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"];

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed[sProberName] = Speed;
			HWEngine->Move[sProberName]  = DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"];

			Data->SetDelay(500);
			Data->Seq++;
        }
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->IsMoving[sCameraName] ) break;
			if( HWEngine->IsMoving[sProberName] ) break;

			Data->Seq++;
		break;

		case 3 :
			if( DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] == true )
			{
				JobDataList->Variable[sHeader + "AutoFocus2"]["STEP"] = DCMCTRL->DataPinAdjust->SValue[sSection]["FocusStep"];
				JobDataList->Start(sHeader + "AutoFocus2");
			}
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState(sHeader + "AutoFocus2") == jbsRun ) break;

			Data->SetDelay(30);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckDelay() == false) break;
			if( HWEngine->IsMoving["FRONT_RIGHT_PUSHPULL"] == true ) break;

			JobDataList->Start(sHeader + "TEGPinSearch");

			Data->Seq++;
		break;

		case 6 :
		{
			if( JobDataList->GetState(sHeader + "TEGPinSearch") == jbsRun ) break;

			bool Return = JobDataList->Variable[sHeader + "TEGPinSearch"]["RETURN"];

			if( Return == false )
			{
				PinSearchFailCount = PinSearchFailCount+1;
				
				if( DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] > 0 )
    			{
    				if( PinSearchFailCount >= DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] )
    				{
						Data->Alarm("3064");
    				}
				}	
							
				Data->SetDelay(300);
				Data->Seq = 5;
				break;
			}

			Data->Seq++;
		}
		break;

		case 7 :
			PinSearchFailCount = 0;
			
			if( XPos[Camera] < 5 && XPos[Camera] > -5 )
    		{
    			XPinStopFlag = true;
			}
    		else
			{
				XPinStopFlag = false;
    		}

    		if( YPos[Camera] < 5 && YPos[Camera] > -5 )
			{
    			YPinStopFlag = true;
    		}
    		else
    		{
    			YPinStopFlag = false;
			}
    		Old_Direction = Direction;

    		Direction = "";
			if( XPos[Camera] > 1 )
			{
				Direction = Direction + "XN";
			}
			else if( XPos[Camera] < -1 )
			{
				Direction = Direction + "XP";
			}

    		if( Old_Direction != Direction )
    		{
    			float Xpos = fabs(XPos[Camera]) ;
				float Ypos = fabs(YPos[Camera]) ;

    			if     ( Xpos > 80  || Ypos > 80 ) DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_High;
    			else if( Xpos > 10  || Ypos > 10 ) DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_Low;
    			else							   DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_VeryLow;

				DCMCTRL->Stop = true;
				HWEngine->Stop("FRONT_RIGHT_PUSHPULL");
				Data->SetDelay(100);
				Data->Seq++;
			}
			else
			{
				if( XPinStopFlag == true && YPinStopFlag == true )
				{
					DCMCTRL->Stop = true;
					HWEngine->Stop("FRONT_RIGHT_PUSHPULL");
					Data->Seq = 9;

					DCMCTRL->PinLight = PIN_NONE;

					int IllumiValue = StrToIntDef(PosData->Value["FRONT_RIGHT_POS"]["Vision Illuminator"]["Value"],0);
					JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = IllumiValue;
					JobDataList->Start(sHeader + "Illuminator");

					JobDataList->Start("FRScreenClear");
				}
				else
    			{
    				Data->Seq = 5;
				}
    		}
		break;

		case 8 :
		{
			if( Data->CheckDelay() == false ) break;

			DCMCTRL->Move[Axis] = Direction;

			float PosY = (float)YPos[Camera];
							
			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			HWEngine->Speed["FRONT_RIGHT_PUSHPULL"] = Speed;
			HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = HWEngine->ReadLP["FRONT_RIGHT_PUSHPULL"] - PosY;
			Data->Seq = 5;
		}
		break;

		case 9 :
			Data->Stop();
			LogEqp->AddLog("[END] Front Right Pin auto adjust.");
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall _AutoVision::RLPinAdjust(_JobData* Data)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		Data->Stop();
		LogEqp->AddLog("[ERROR] Vision Pin Adjust : Auto Mode not allowed ------------");
	}

	String sSection    = "RearLeft";
	String sCameraName = "REAR_LEFT_CAMERA";
	String sProberName = "REAR_LEFT_PROBER";
	String sHeader     = "RL";

	E_PIN_AXIS Axis = PIN_FRONT_LEFT;
	int Camera = cmrRL;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Rear Left Pin auto adjust.");

			PinSearchFailCount = 0;

			DCMCTRL->SelectPin = Axis;
			DCMCTRL->PinLight  = Axis;
			DCMCTRL->Speed     = DCMCTRL->s_PIN_DETECT.Speed_Low;

    		HWEngine->OnOff["ILLUMINATOR"] = ioOn;

			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"];
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Variable["RecipeLoad"]["Name"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
    		JobDataList->Start("RecipeLoad");

    		JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			XPinStopFlag = false;
			YPinStopFlag = false;
			Direction = "";
    		Data->Seq++;
		break;

		case 1 :
		{
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break; 
						
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			if( JobDataList->GetState(sHeader + "Illuminator") == jbsRun ) break;

			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed[sCameraName] = Speed;
			HWEngine->Move[sCameraName]  = DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"];

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed[sProberName] = Speed;
			HWEngine->Move[sProberName]  = DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"];

			Data->SetDelay(500);
			Data->Seq++;
		}
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->IsMoving[sCameraName] ) break;
			if( HWEngine->IsMoving[sProberName] ) break;

			Data->Seq++;
		break;

		case 3 :
			if( DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] == true )
			{
				JobDataList->Variable[sHeader + "AutoFocus2"]["STEP"] = DCMCTRL->DataPinAdjust->SValue[sSection]["FocusStep"];
				JobDataList->Start(sHeader + "AutoFocus2");
			}
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState(sHeader + "AutoFocus2") == jbsRun ) break;

			Data->SetDelay(30);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckDelay() == false) break;

			JobDataList->Start(sHeader + "TEGPinSearch");

			Data->Seq++;
		break;

		case 6 :
		{
			if( JobDataList->GetState(sHeader + "TEGPinSearch") == jbsRun ) break;

			bool Return = JobDataList->Variable[sHeader + "TEGPinSearch"]["RETURN"];

			if( Return == false )
			{
				PinSearchFailCount = PinSearchFailCount+1;
				
				if( DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] > 0 )
    			{
    				if( PinSearchFailCount >= DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] )
    				{
						Data->Alarm("3065");
    				}
				}	
							
				Data->SetDelay(300);
				Data->Seq = 5;
				break;
			}
			
			Data->Seq++;
		}
		break;

		case 7 :
			PinSearchFailCount = 0;

			if( XPos[Camera] < 5 && XPos[Camera] > -5 )
    		{
    			XPinStopFlag = true;
			}
    		else
			{
    			XPinStopFlag = false;
    		}

    		if( YPos[Camera] < 5 && YPos[Camera] > -5 )
    		{
    			YPinStopFlag = true;
    		}
    		else
    		{
    			YPinStopFlag = false;
    		}
    		Old_Direction = Direction;

			Direction = "";
			if( XPos[Camera] > 1 )
			{
				Direction = Direction + "XN";
			}
			else if( XPos[Camera] < -1 )
			{
				Direction = Direction + "XP";
			}

    		if( YPos[Camera] > 1 )
    		{
    			Direction = Direction + "YN";
    		}
    		else if( YPos[Camera] < -1 )
    		{
    			Direction = Direction + "YP";
    		}

    		if( Old_Direction != Direction )
    		{
    			float Xpos = fabs(XPos[Camera]) ;
				float Ypos = fabs(YPos[Camera]) ;

    			if     ( Xpos > 80  || Ypos > 80 ) DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_High;
    			else if( Xpos > 10  || Ypos > 10 ) DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_Low;
    			else							   DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_VeryLow;

    			DCMCTRL->Stop = true;
				Data->SetDelay(100);
    			Data->Seq++;
    		}
			else
    		{
				if( XPinStopFlag == true && YPinStopFlag == true )
    			{
					DCMCTRL->Stop = true;
					Data->Seq = 9;

					DCMCTRL->PinLight = PIN_NONE;

					int IllumiValue = StrToIntDef(PosData->Value["REAR_LEFT_POS"]["Vision Illuminator"]["Value"],0);
					JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = IllumiValue;
					JobDataList->Start(sHeader + "Illuminator");

					JobDataList->Start(sHeader + "ScreenClear");
				}
				else
    			{
    				Data->Seq = 5;
				}
    		}
		break;

		case 8 :
			if( Data->CheckDelay() == false ) break;

			DCMCTRL->Move[Axis] = Direction;
    		Data->Seq = 5;
		break;

		case 9 :
			Data->Stop();
			LogEqp->AddLog("[END] Rear Left Pin auto adjust.");
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin 2015.09.07 : Pin Auto Adjust
void __fastcall _AutoVision::RRPinAdjust(_JobData* Data)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		Data->Stop();
		LogEqp->AddLog("[ERROR] Vision Pin Adjust : Auto Mode not allowed ------------");
	}

	String sSection    = "RearRight";
	String sCameraName = "REAR_RIGHT_CAMERA";
	String sProberName = "REAR_RIGHT_PROBER";
	String sHeader     = "RR";

	E_PIN_AXIS Axis = PIN_REAR_RIGHT;
	int Camera = cmrRR;

	switch( Data->Seq )
	{
		case 0 :
			LogEqp->AddLog("[START] Rear Center Pin auto adjust.");

			PinSearchFailCount = 0;

			DCMCTRL->SelectPin = Axis;
			DCMCTRL->PinLight  = Axis;
			DCMCTRL->Speed     = DCMCTRL->s_PIN_DETECT.Speed_Low;

			HWEngine->OnOff["ILLUMINATOR"] = ioOn;

			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"];
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Variable["RecipeLoad"]["Name"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
			JobDataList->Start("RecipeLoad");

    		JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");

			XPinStopFlag = false;
			YPinStopFlag = false;
			Direction = "";
    		Data->Seq++;
		break;

		case 1 :
		{
			if( JobDataList->GetState("MoveLinearAll") == jbsError )         
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break; 
						
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			if( JobDataList->GetState(sHeader + "Illuminator") == jbsRun ) break;

			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed[sCameraName] = Speed;
			HWEngine->Move[sCameraName]  = DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"];

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed[sProberName] = Speed;
			HWEngine->Move[sProberName]  = DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"];

			Data->SetDelay(500);
			Data->Seq++;
        }
		break;

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->IsMoving[sCameraName] ) break;
			if( HWEngine->IsMoving[sProberName] ) break;

			Data->Seq++;
		break;

		case 3 :
			if( DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] == true )
			{
				JobDataList->Variable[sHeader + "AutoFocus2"]["STEP"] = DCMCTRL->DataPinAdjust->SValue[sSection]["FocusStep"];
				JobDataList->Start(sHeader + "AutoFocus2");
			}
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState(sHeader + "AutoFocus2") == jbsRun ) break;

			Data->SetDelay(30);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckDelay() == false) break;
			if( HWEngine->IsMoving["REAR_RIGHT_PUSHPULL"] == true ) break;

			JobDataList->Start(sHeader + "TEGPinSearch");

			Data->Seq++;
		break;

		case 6 :
		{
			if( JobDataList->GetState(sHeader + "TEGPinSearch") == jbsRun ) break;

			bool Return = JobDataList->Variable[sHeader + "TEGPinSearch"]["RETURN"];

			if( Return == false )
			{
				PinSearchFailCount = PinSearchFailCount+1;
				
				if( DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] > 0 )
    			{
    				if( PinSearchFailCount >= DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] )
    				{
						Data->Alarm("3067");
    				}
				}	
							
				Data->SetDelay(300);
				Data->Seq = 5;
				break;
			}

			Data->Seq++;
		}
		break;

		case 7 :
			PinSearchFailCount = 0;
			
			if( XPos[Camera] < 5 && XPos[Camera] > -5 )
    		{
    			XPinStopFlag = true;
			}
    		else
			{
    			XPinStopFlag = false;
    		}

    		if( YPos[Camera] < 5 && YPos[Camera] > -5 )
			{
    			YPinStopFlag = true;
    		}
    		else
    		{
    			YPinStopFlag = false;
			}
    		Old_Direction = Direction;

    		Direction = "";
			if( XPos[Camera] > 1 )
			{
				Direction = Direction + "XN";
			}
			else if( XPos[Camera] < -1 )
			{
				Direction = Direction + "XP";
			}

    		if( Old_Direction != Direction )
    		{
    			float Xpos = fabs(XPos[Camera]) ;
				float Ypos = fabs(YPos[Camera]) ;

    			if     ( Xpos > 80  || Ypos > 80 ) DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_High;
    			else if( Xpos > 10  || Ypos > 10 ) DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_Low;
    			else							   DCMCTRL->Speed = DCMCTRL->s_PIN_DETECT.Speed_VeryLow;

				DCMCTRL->Stop = true;
				HWEngine->Stop("REAR_RIGHT_PUSHPULL");
				Data->SetDelay(100);
    			Data->Seq++;
    		}
			else
    		{
				if( XPinStopFlag == true && YPinStopFlag == true )
    			{
					DCMCTRL->Stop = true;
					HWEngine->Stop("REAR_RIGHT_PUSHPULL");
					Data->Seq = 9;

					DCMCTRL->PinLight = PIN_NONE;

					int IllumiValue = StrToIntDef(PosData->Value["REAR_RIGHT_POS"]["Vision Illuminator"]["Value"],0);
					JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = IllumiValue;
					JobDataList->Start(sHeader + "Illuminator");

					JobDataList->Start(sHeader + "ScreenClear");
				}
				else
    			{
    				Data->Seq = 5;
				}
    		}
		break;

		case 8 :
		{
			if( Data->CheckDelay() == false ) break;

			DCMCTRL->Move[Axis] = Direction;

			float PosY = (float)YPos[Camera];
							
			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Move"]["Value"]);
			HWEngine->Speed["REAR_RIGHT_PUSHPULL"] = Speed;
			HWEngine->Move["REAR_RIGHT_PUSHPULL"] = HWEngine->ReadLP["REAR_RIGHT_PUSHPULL"] + PosY;
			Data->Seq = 5;
		}
		break;

		case 9 :
			Data->Stop();
			LogEqp->AddLog("[END] Rear Right Pin auto adjust.");
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin Adjust Function
void _fastcall _AutoVision::FLSetPinAdjust(_JobData* Data)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		Data->Stop();
		LogEqp->AddLog("[ERROR] Vision Pin Adjust : Auto Mode not allowed ------------");
	}

	String sSection    = "FrontLeft";
	String sCameraName = "FRONT_LEFT_CAMERA";
	String sProberName = "FRONT_LEFT_PROBER";
	String sHeader     = "FL";

	E_PIN_AXIS Axis = PIN_FRONT_LEFT;

	switch( Data->Seq )
	{	
		case 0 :
			LogEqp->AddLog("[START] Front Left Set Pin auto adjust position.");

			PinSearchFailCount = 0;

			DCMCTRL->SelectPin = Axis;
			DCMCTRL->PinLight  = Axis;
			DCMCTRL->Speed     = DCMCTRL->s_PIN_DETECT.Speed_Low;

    		HWEngine->OnOff["ILLUMINATOR"] = ioOn;

			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"];
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Variable["RecipeLoad"]["Name"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
    		JobDataList->Start("RecipeLoad");

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");	

			Data->Seq++;	
		break;

		case 1 :
		{
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break; 
						
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			if( JobDataList->GetState(sHeader + "Illuminator") == jbsRun ) break;

			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed[sCameraName] = Speed;
			HWEngine->Move[sCameraName]  = DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"];

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed[sProberName] = Speed;
			HWEngine->Move[sProberName]  = DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"];

			Data->SetDelay(1000);
			Data->Seq++;
        }
		break;		

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->IsMoving[sCameraName] ) break;
			if( HWEngine->IsMoving[sProberName] ) break;

			Data->Seq++;
		break;

		case 3 :
			if( DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] == true )
			{
				JobDataList->Variable[sHeader + "AutoFocus2"]["STEP"] = DCMCTRL->DataPinAdjust->SValue[sSection]["FocusStep"];
				JobDataList->Start(sHeader + "AutoFocus2");
			}
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState(sHeader + "AutoFocus2") == jbsRun ) break;

			Data->Seq++;
		break;

		case 5 :
//			JobDataList->Variable[sHeader + "SearchRange"]["START_X"] = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchStartX"];
//			JobDataList->Variable[sHeader + "SearchRange"]["END_X"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchEndX"];
//			JobDataList->Variable[sHeader + "SearchRange"]["START_Y"] = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchStartY"];
//			JobDataList->Variable[sHeader + "SearchRange"]["END_Y"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchEndY"];
//			JobDataList->Start(sHeader + "SearchRange");
			Data->Seq++;
		break;

		case 6 :
//			if( JobDataList->GetState(sHeader + "SearchRange") != jbsNone ) break;
			
			Data->SetDelay(30);
			Data->Seq++;
		break;		

		case 7 :
//			JobDataList->Variable[sHeader + "ModelRange"]["START_X"] = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelStartX"];
//			JobDataList->Variable[sHeader + "ModelRange"]["End_X"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelEndX"];		
//			JobDataList->Variable[sHeader + "ModelRange"]["START_Y"] = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelStartY"];
//			JobDataList->Variable[sHeader + "ModelRange"]["End_Y"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelEndY"];				
//			JobDataList->Start(sHeader + "ModelRange");
			Data->Seq++;
		break;

		case 8 :
//			if( JobDataList->GetState(sHeader + "ModelRange") != jbsNone ) break;
			if( Data->CheckDelay() == false) break;

//			JobDataList->Start(sHeader + "TEGPinSearch");
			JobDataList->Start(sHeader + "RegisterTEGPin");
			Data->Seq++;
		break;

		case 9 :
		{   			
//			if( JobDataList->GetState(sHeader + "TEGPinSearch") == jbsRun ) break;
			if( JobDataList->GetState(sHeader + "RegisterTEGPin") == jbsRun ) break;
//
//			bool Return = JobDataList->Variable[sHeader + "TEGPinSearch"]["RETURN"];
			bool Return = JobDataList->Variable[sHeader + "RegisterTEGPin"]["RETURN"];

			if( Return == false )
			{
				PinSearchFailCount = PinSearchFailCount+1;
				
				if( DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] > 0 )
				{
					if( PinSearchFailCount >= DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] )
					{
						Data->Alarm("3062");
					}
				}	
							
				Data->SetDelay(300);
				Data->Seq = 8;
				break;
			}			

			DCMCTRL->PinLight = PIN_NONE;

			int IllumiValue = StrToIntDef(PosData->Value["FRONT_LEFT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = IllumiValue;
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Start(sHeader + "ScreenClear");

//			JobDataList->Variable[sHeader + "ModelSave"]["RECIPE_NAME"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
//			JobDataList->Variable[sHeader + "ModelSave"]["TYPE"] = "ETC";
//			JobDataList->Variable[sHeader + "ModelSave"]["FILE"] = "PIN";
//			JobDataList->Start(sHeader + "ModelSave");

			Data->Seq++;
		}
		break;

		case 10 :
			Data->Stop();
			LogEqp->AddLog("[END] Front Left Set Pin auto adjust position.");
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin Adjust Function
void _fastcall _AutoVision::FRSetPinAdjust(_JobData* Data)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		Data->Stop();
		LogEqp->AddLog("[ERROR] Vision Pin Adjust : Auto Mode not allowed ------------");
	}

	String sSection    = "FrontRight";
	String sCameraName = "FRONT_RIGHT_CAMERA";
	String sProberName = "FRONT_RIGHT_PROBER";
	String sHeader     = "FR";

	E_PIN_AXIS Axis = PIN_FRONT_RIGHT;

	switch( Data->Seq )
	{	
		case 0 :
			LogEqp->AddLog("[START] Front Right Set Pin auto adjust position.");

			PinSearchFailCount = 0;

			DCMCTRL->SelectPin = Axis;
			DCMCTRL->PinLight  = Axis;
			DCMCTRL->Speed     = DCMCTRL->s_PIN_DETECT.Speed_Low;

    		HWEngine->OnOff["ILLUMINATOR"] = ioOn;

			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"];
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Variable["RecipeLoad"]["Name"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
    		JobDataList->Start("RecipeLoad");

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");	

			Data->Seq++;	
		break;

		case 1 :
		{
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break; 
						
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			if( JobDataList->GetState(sHeader + "Illuminator") == jbsRun ) break;

			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed[sCameraName] = Speed;
			HWEngine->Move[sCameraName]  = DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"];

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed[sProberName] = Speed;
			HWEngine->Move[sProberName]  = DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"];

			Data->SetDelay(1000);
			Data->Seq++;
		}
		break;		

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->IsMoving[sCameraName] ) break;
			if( HWEngine->IsMoving[sProberName] ) break;

			Data->Seq++;
		break;

		case 3 :
			if( DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] == true )
			{
				JobDataList->Variable[sHeader + "AutoFocus2"]["STEP"] = DCMCTRL->DataPinAdjust->SValue[sSection]["FocusStep"];
				JobDataList->Start(sHeader + "AutoFocus2");
			}
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState(sHeader + "AutoFocus2") == jbsRun ) break;

			Data->Seq++;
		break;

		case 5 :
//			JobDataList->Variable[sHeader + "SearchRange"]["START_X"] = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchStartX"];
//			JobDataList->Variable[sHeader + "SearchRange"]["END_X"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchEndX"];
//			JobDataList->Variable[sHeader + "SearchRange"]["START_Y"] = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchStartY"];
//			JobDataList->Variable[sHeader + "SearchRange"]["END_Y"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchEndY"];
//			JobDataList->Start(sHeader + "SearchRange");
			Data->Seq++;
		break;

		case 6 :
//			if( JobDataList->GetState(sHeader + "SearchRange") != jbsNone ) break;
			
			Data->SetDelay(30);
			Data->Seq++;
		break;		

		case 7 :
//			JobDataList->Variable[sHeader + "ModelRange"]["START_X"] = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelStartX"];
//			JobDataList->Variable[sHeader + "ModelRange"]["End_X"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelEndX"];		
//			JobDataList->Variable[sHeader + "ModelRange"]["START_Y"] = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelStartY"];
//			JobDataList->Variable[sHeader + "ModelRange"]["End_Y"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelEndY"];				
//			JobDataList->Start(sHeader + "ModelRange");
			Data->Seq++;
		break;

		case 8 :
//			if( JobDataList->GetState(sHeader + "ModelRange") != jbsNone ) break;
			if( Data->CheckDelay() == false) break;

//			JobDataList->Start(sHeader + "TEGPinSearch");
			JobDataList->Start(sHeader + "RegisterTEGPin");
			Data->Seq++;
		break;

		case 9 :
		{   			
//			if( JobDataList->GetState(sHeader + "TEGPinSearch") == jbsRun ) break;
			if( JobDataList->GetState(sHeader + "RegisterTEGPin") == jbsRun ) break;
//
//			bool Return = JobDataList->Variable[sHeader + "TEGPinSearch"]["RETURN"];
			bool Return = JobDataList->Variable[sHeader + "RegisterTEGPin"]["RETURN"];

			if( Return == false )
			{
				PinSearchFailCount = PinSearchFailCount+1;
				
				if( DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] > 0 )
    			{
					if( PinSearchFailCount >= DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] )
    				{
						Data->Alarm("3064");
    				}
				}	
							
				Data->SetDelay(300);
				Data->Seq = 5;
				break;
			}

			DCMCTRL->PinLight = PIN_NONE;

			int IllumiValue = StrToIntDef(PosData->Value["FRONT_RIGHT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = IllumiValue;
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Start(sHeader + "ScreenClear");

//			JobDataList->Variable[sHeader + "ModelSave"]["RECIPE_NAME"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
//			JobDataList->Variable[sHeader + "ModelSave"]["TYPE"] = "ETC";
//			JobDataList->Variable[sHeader + "ModelSave"]["FILE"] = "PIN";
//			JobDataList->Start(sHeader + "ModelSave");

			Data->Seq++;
		}
		break;

		case 10 :
			Data->Stop();
			LogEqp->AddLog("[END] Front Right Set Pin auto adjust position.");
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin Adjust Function
void _fastcall _AutoVision::RLSetPinAdjust(_JobData* Data)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		Data->Stop();
		LogEqp->AddLog("[ERROR] Vision Pin Adjust : Auto Mode not allowed ------------");
	}

	String sSection    = "RearLeft";
	String sCameraName = "REAR_LEFT_CAMERA";
	String sProberName = "REAR_LEFT_PROBER";
	String sHeader     = "RL";

	E_PIN_AXIS Axis = PIN_REAR_LEFT;

	switch( Data->Seq )
	{	
		case 0 :
			LogEqp->AddLog("[START] Rear Left Set Pin auto adjust position.");

			PinSearchFailCount = 0;

			DCMCTRL->SelectPin = Axis;
			DCMCTRL->PinLight  = Axis;
			DCMCTRL->Speed     = DCMCTRL->s_PIN_DETECT.Speed_Low;

    		HWEngine->OnOff["ILLUMINATOR"] = ioOn;

			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"];
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Variable["RecipeLoad"]["Name"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
    		JobDataList->Start("RecipeLoad");

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");	

			Data->Seq++;	
		break;

		case 1 :
		{
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break; 
						
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			if( JobDataList->GetState(sHeader + "Illuminator") == jbsRun ) break;

			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed[sCameraName] = Speed;
			HWEngine->Move[sCameraName]  = DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"];

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed[sProberName] = Speed;
			HWEngine->Move[sProberName]  = DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"];

			Data->SetDelay(1000);
			Data->Seq++;
        }
		break;		

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->IsMoving[sCameraName] ) break;
			if( HWEngine->IsMoving[sProberName] ) break;

			Data->Seq++;
		break;

		case 3 :
			if( DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] == true )
			{
				JobDataList->Variable[sHeader + "AutoFocus2"]["STEP"] = DCMCTRL->DataPinAdjust->SValue[sSection]["FocusStep"];
				JobDataList->Start(sHeader + "AutoFocus2");
			}
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState(sHeader + "AutoFocus2") == jbsRun ) break;

			Data->Seq++;
		break;

		case 5 :
//			JobDataList->Variable[sHeader + "SearchRange"]["START_X"] = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchStartX"];
//			JobDataList->Variable[sHeader + "SearchRange"]["END_X"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchEndX"];
//			JobDataList->Variable[sHeader + "SearchRange"]["START_Y"] = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchStartY"];
//			JobDataList->Variable[sHeader + "SearchRange"]["END_Y"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchEndY"];
//			JobDataList->Start(sHeader + "SearchRange");
			Data->Seq++;
		break;

		case 6 :
//			if( JobDataList->GetState(sHeader + "SearchRange") != jbsNone ) break;
			
			Data->SetDelay(30);
			Data->Seq++;
		break;		

		case 7 :
//			JobDataList->Variable[sHeader + "ModelRange"]["START_X"] = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelStartX"];
//			JobDataList->Variable[sHeader + "ModelRange"]["End_X"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelEndX"];		
//			JobDataList->Variable[sHeader + "ModelRange"]["START_Y"] = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelStartY"];
//			JobDataList->Variable[sHeader + "ModelRange"]["End_Y"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelEndY"];				
//			JobDataList->Start(sHeader + "ModelRange");
			Data->Seq++;
		break;

		case 8 :
//			if( JobDataList->GetState(sHeader + "ModelRange") != jbsNone ) break;
			if( Data->CheckDelay() == false) break;

//			JobDataList->Start(sHeader + "TEGPinSearch");
			JobDataList->Start(sHeader + "RegisterTEGPin");
			Data->Seq++;
		break;

		case 9 :
		{   			
//			if( JobDataList->GetState(sHeader + "TEGPinSearch") == jbsRun ) break;
			if( JobDataList->GetState(sHeader + "RegisterTEGPin") == jbsRun ) break;
//
//			bool Return = JobDataList->Variable[sHeader + "TEGPinSearch"]["RETURN"];
			bool Return = JobDataList->Variable[sHeader + "RegisterTEGPin"]["RETURN"];

			if( Return == false )
			{
				PinSearchFailCount = PinSearchFailCount+1;
				
				if( DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] > 0 )
    			{
					if( PinSearchFailCount >= DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] )
    				{
						Data->Alarm("3065");
    				}
				}	
							
				Data->SetDelay(300);
				Data->Seq = 5;
				break;
			}			

			DCMCTRL->PinLight = PIN_NONE;

			int IllumiValue = StrToIntDef(PosData->Value["REAR_LEFT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = IllumiValue;
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Start(sHeader + "ScreenClear");


//			JobDataList->Variable[sHeader + "ModelSave"]["RECIPE_NAME"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
//			JobDataList->Variable[sHeader + "ModelSave"]["TYPE"] = "ETC";
//			JobDataList->Variable[sHeader + "ModelSave"]["FILE"] = "PIN";
//			JobDataList->Start(sHeader + "ModelSave");

			Data->Seq++;
		}
		break;

		case 10 :
			Data->Stop();
			LogEqp->AddLog("[END] Rear Left Set Pin auto adjust position.");
		break;
	}
}
//---------------------------------------------------------------------------

// Kevin add 2014.11.05 : Pin Adjust Function
void _fastcall _AutoVision::RRSetPinAdjust(_JobData* Data)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
	{
		Data->Stop();
		LogEqp->AddLog("[ERROR] Vision Pin Adjust : Auto Mode not allowed ------------");
	}

	String sSection    = "RearRight";
	String sCameraName = "REAR_RIGHT_CAMERA";
	String sProberName = "REAR_RIGHT_PROBER";
	String sHeader     = "RR";

	E_PIN_AXIS Axis = PIN_REAR_RIGHT;

	switch( Data->Seq )
	{	
		case 0 :
			LogEqp->AddLog("[START] Rear Right Set Pin auto adjust position.");

			PinSearchFailCount = 0;

			DCMCTRL->SelectPin = Axis;
			DCMCTRL->PinLight  = Axis;
			DCMCTRL->Speed     = DCMCTRL->s_PIN_DETECT.Speed_Low;

    		HWEngine->OnOff["ILLUMINATOR"] = ioOn;

			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = DCMCTRL->DataPinAdjust->Value[sSection]["IlluminatorValue"];
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Variable["RecipeLoad"]["Name"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
    		JobDataList->Start("RecipeLoad");

			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
    		JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");	

			Data->Seq++;	
		break;

		case 1 :
		{
			if( JobDataList->GetState("MoveLinearAll") == jbsError )
			{
				Data->Error();
				break;
			}
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break; 
						
			if( JobDataList->GetState("RecipeLoad") == jbsError )
			{
				Data->Alarm("3010");
				break;
			}
			if( JobDataList->GetState("RecipeLoad") != jbsNone ) break;

			if( JobDataList->GetState(sHeader + "Illuminator") == jbsRun ) break;

			int Speed = StrToFloat(SpeedData->Value["HEAD"]["Camera Move"]["Value"]);
			HWEngine->Speed[sCameraName] = Speed;
			HWEngine->Move[sCameraName]  = DCMCTRL->DataPinAdjust->Value[sSection]["CameraReady"];

			Speed = StrToFloat(SpeedData->Value["HEAD"]["Probe Card Move"]["Value"]);
			HWEngine->Speed[sProberName] = Speed;
			HWEngine->Move[sProberName]  = DCMCTRL->DataPinAdjust->Value[sSection]["ProbeReady"];

			Data->SetDelay(1000);
			Data->Seq++;
        }
		break;		

		case 2 :
			if( Data->CheckDelay() == false ) break;

			if( HWEngine->IsMoving[sCameraName] ) break;
			if( HWEngine->IsMoving[sProberName] ) break;

			Data->Seq++;
		break;

		case 3 :
			if( DCMCTRL->DataPinAdjust->Value[sSection]["FocusEnabled"] == true )
			{
				JobDataList->Variable[sHeader + "AutoFocus2"]["STEP"] = DCMCTRL->DataPinAdjust->SValue[sSection]["FocusStep"];
				JobDataList->Start(sHeader + "AutoFocus2");
			}
			Data->Seq++;
		break;

		case 4 :
			if( JobDataList->GetState(sHeader + "AutoFocus2") == jbsRun ) break;

			Data->Seq++;
		break;

		case 5 :
//			JobDataList->Variable[sHeader + "SearchRange"]["START_X"] = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchStartX"];
//			JobDataList->Variable[sHeader + "SearchRange"]["END_X"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchEndX"];
//			JobDataList->Variable[sHeader + "SearchRange"]["START_Y"] = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchStartY"];
//			JobDataList->Variable[sHeader + "SearchRange"]["END_Y"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["SearchEndY"];
//			JobDataList->Start(sHeader + "SearchRange");
			Data->Seq++;
		break;

		case 6 :
//			if( JobDataList->GetState(sHeader + "SearchRange") != jbsNone ) break;
			
			Data->SetDelay(30);
			Data->Seq++;
		break;		

		case 7 :
//			JobDataList->Variable[sHeader + "ModelRange"]["START_X"] = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelStartX"];
//			JobDataList->Variable[sHeader + "ModelRange"]["End_X"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelEndX"];		
//			JobDataList->Variable[sHeader + "ModelRange"]["START_Y"] = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelStartY"];
//			JobDataList->Variable[sHeader + "ModelRange"]["End_Y"]   = DCMCTRL->DataPinAdjust->SValue[sSection]["ModelEndY"];				
//			JobDataList->Start(sHeader + "ModelRange");
			Data->Seq++;
		break;

		case 8 :
//			if( JobDataList->GetState(sHeader + "ModelRange") != jbsNone ) break;
			if( Data->CheckDelay() == false) break;

//			JobDataList->Start(sHeader + "TEGPinSearch");
			JobDataList->Start(sHeader + "RegisterTEGPin");
			Data->Seq++;
		break;

		case 9 :
		{   			
//			if( JobDataList->GetState(sHeader + "TEGPinSearch") == jbsRun ) break;
			if( JobDataList->GetState(sHeader + "RegisterTEGPin") == jbsRun ) break;
//
//			bool Return = JobDataList->Variable[sHeader + "TEGPinSearch"]["RETURN"];
			bool Return = JobDataList->Variable[sHeader + "RegisterTEGPin"]["RETURN"];

			if( Return == false )
			{
				PinSearchFailCount = PinSearchFailCount+1;
				
				if( DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] > 0 )
    			{
					if( PinSearchFailCount >= DCMCTRL->DataPinAdjust->Value[sSection]["SearchFailRetry"] )
    				{
    					Data->Alarm("3067");
    				}
				}	
							
				Data->SetDelay(300);
				Data->Seq = 5;
				break;
			}			

			DCMCTRL->PinLight = PIN_NONE;

			int IllumiValue = StrToIntDef(PosData->Value["REAR_RIGHT_POS"]["Vision Illuminator"]["Value"],0);
			JobDataList->Variable[sHeader + "Illuminator"]["VALUE"] = IllumiValue;
			JobDataList->Start(sHeader + "Illuminator");

			JobDataList->Start(sHeader + "ScreenClear");

//			JobDataList->Variable[sHeader + "ModelSave"]["RECIPE_NAME"] = DCMCTRL->DataPinAdjust->SValue[sSection]["VisionRecipe"];
//			JobDataList->Variable[sHeader + "ModelSave"]["TYPE"] = "ETC";
//			JobDataList->Variable[sHeader + "ModelSave"]["FILE"] = "PIN";
//			JobDataList->Start(sHeader + "ModelSave");							

			Data->Seq++;
		}
		break;

		case 10 :
			Data->Stop();
			LogEqp->AddLog("[END] Rear Right Set Pin auto adjust position.");
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FLLinearPoint(_JobData *Data)
{
	if( Data->Seq == 0 )
	{
		if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
		{
			LogVision->AddLog("Can't move. Auto or Semi-Auto mode is on.");
			Data->Stop();
			return;
		}

		float flpoint = HWEngine->ReadLP["FRONT_LEFT_HEAD"] - XPos[cmrFL];
		float fgpoint = HWEngine->ReadLP["FRONT_GANTRY"] + YPos[cmrFL];

		JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = flpoint;
		JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = fgpoint;
		JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = "NONE";
		JobDataList->Start("MoveLinearAllSubSite");
		Data->Seq++;
	}
	else if( Data->Seq == 1 )
	{
		if( JobDataList->GetState("MoveLinearAllSubSite") == jbsError )
		{
			Data->Error();
			return;
		}
		if( JobDataList->GetState("MoveLinearAllSubSite") == jbsNone )
		{
			Data->Stop();
		}
	}
	Data->Error();
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::FRLinearPoint(_JobData *Data)
{
	if( Data->Seq == 0 )
	{
		if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
		{
			LogVision->AddLog("Can't move. Auto or Semi-Auto mode is on.");
			Data->Stop();
			return;
		}

		float frpoint = HWEngine->ReadLP["FRONT_RIGHT_HEAD"]- XPos[cmrFR];
		float fgpoint = HWEngine->ReadLP["FRONT_GANTRY"] + YPos[cmrFR];

		JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = frpoint;
		JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = fgpoint;
		JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = "NONE";
		JobDataList->Start("MoveLinearAllSubSite");
		Data->Seq++;
	}
	else if( Data->Seq == 1 )
	{
		if( JobDataList->GetState("MoveLinearAllSubSite") == jbsError )
		{
			Data->Error();
			return;
		}
		if( JobDataList->GetState("MoveLinearAllSubSite") == jbsNone )
		{
			Data->Stop();
		}
	}
	Data->Error();
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RLLinearPoint(_JobData *Data)
{
	if( Data->Seq == 0 )
	{
		if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
		{
			LogVision->AddLog("Can't move. Auto or Semi-Auto mode is on.");
			Data->Stop();
			return;
		}

		float rlpoint = HWEngine->ReadLP["REAR_LEFT_HEAD"]- XPos[cmrRL];
		float rgpoint = HWEngine->ReadLP["REAR_GANTRY"] + YPos[cmrRL];

		JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = rlpoint;
		JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = rgpoint;
		JobDataList->Start("MoveLinearAllSubSite");
		Data->Seq++;
	}
	else if( Data->Seq == 1 )
	{
		if( JobDataList->GetState("MoveLinearAllSubSite") == jbsError )
		{
			Data->Error();
			return;
		}
		if( JobDataList->GetState("MoveLinearAllSubSite") == jbsNone )
		{
			Data->Stop();
		}
	}
	Data->Error();
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::RRLinearPoint(_JobData *Data)
{
	if( Data->Seq == 0 )
	{
		if( RunData->RunData["RUN"]["MODE"] == "AUTO" || RunData->RunData["RUN"]["MODE"] == "SEMI-AUTO" )
		{
			LogVision->AddLog("Can't move. Auto or Semi-Auto mode is on.");
			Data->Stop();
			return;
		}

		float rrpoint = HWEngine->ReadLP["REAR_RIGHT_HEAD"] - XPos[cmrRR];
		float rgpoint = HWEngine->ReadLP["REAR_GANTRY"]     + YPos[cmrRR];

		JobDataList->Variable["MoveLinearAllSubSite"]["FL"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["FR"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["FG"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["RL"] = "NONE";
		JobDataList->Variable["MoveLinearAllSubSite"]["RR"] = rrpoint;
		JobDataList->Variable["MoveLinearAllSubSite"]["RG"] = rgpoint;
		JobDataList->Start("MoveLinearAllSubSite");
		Data->Seq++;
	}
	else if( Data->Seq == 1 )
	{
		if( JobDataList->GetState("MoveLinearAllSubSite") == jbsError )
		{
			Data->Error();
			return;
		}
		if( JobDataList->GetState("MoveLinearAllSubSite") == jbsNone )
		{
			Data->Stop();
        }
	}
	Data->Error();
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::StageRoughnessCheck(_JobData *Data)
{
	switch( Data->Seq )
	{
		case 0 :
			s_RoughnessParam.iHead 			 = Data->Variable["Head"];
			s_RoughnessParam.sCameraReadyPos = Data->Variable["Ready"];
			s_RoughnessParam.sCameraStep 	 = Data->Variable["Step"];
			s_RoughnessParam.iCheckCount     = 0;
			Data->Inc();
		break;

		case 1 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
			JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
			JobDataList->Start("MoveLinearAll");
			Data->Inc();
		break;

		case 2 :
		{
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			if( s_RoughnessParam.iCheckCount < s_RoughnessParam.pLstCheckPosition->Count )
			{

				tmpList->Clear();
				tmpList->CommaText = s_RoughnessParam.pLstCheckPosition->Strings[s_RoughnessParam.iCheckCount];

				if( tmpList->Strings[0].Trim() == "" || tmpList->Strings[1].Trim() == "" )
				{
					s_RoughnessParam.iCheckCount++;
					return;
				}

				JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
				JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";

				switch( s_RoughnessParam.iHead )
				{
					case 0 :
						JobDataList->Variable["MoveLinearAll"]["FL"] = StrToFloatDef(tmpList->Strings[0].Trim(), 0.0);
						JobDataList->Variable["MoveLinearAll"]["FG"] = StrToFloatDef(tmpList->Strings[1].Trim(), 0.0);
						break;
					case 1 :
						JobDataList->Variable["MoveLinearAll"]["FR"] = StrToFloatDef(tmpList->Strings[0].Trim(), 0.0);
						JobDataList->Variable["MoveLinearAll"]["FG"] = StrToFloatDef(tmpList->Strings[1].Trim(), 0.0);
						break;
					case 2 :
						JobDataList->Variable["MoveLinearAll"]["RL"] = StrToFloatDef(tmpList->Strings[0].Trim(), 0.0);
						JobDataList->Variable["MoveLinearAll"]["RG"] = StrToFloatDef(tmpList->Strings[1].Trim(), 0.0);
						break;
					case 3 :
						JobDataList->Variable["MoveLinearAll"]["RR"] = StrToFloatDef(tmpList->Strings[0].Trim(), 0.0);
						JobDataList->Variable["MoveLinearAll"]["RG"] = StrToFloatDef(tmpList->Strings[1].Trim(), 0.0);
						break;
				}

				JobDataList->Start("MoveLinearAll");
				Data->Inc();
			}
			else
			{
                Data->Seq = 5;
            }
		}
		break;

		case 3 :
			if( JobDataList->GetState("MoveLinearAll") != jbsNone ) break;

			JobDataList->Start("AutoFocus_RoughnessCheck");
			Data->Inc();
		break;

		case 4 :
			if( JobDataList->GetState("AutoFocus_RoughnessCheck") != jbsNone ) break;

			s_RoughnessParam.iCheckCount++;
			s_RoughnessParam.bCameraPosChk = true;
			Data->Seq = 2;
		break;

		case 5 :
			LogEqp->AddLog("Stage roughness check finished" );

       		Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------

void _fastcall _AutoVision::AutoFocus_RoughnessCheck(_JobData *Data)
{
	float tempStep = 0;
	String sUseHead;
	int iNum=0;

	switch( Data->Seq )
	{
		case 0 :
			// Kevin Simulation Mode
			if( HWCommon->Simulation == true || HWCommon->VisionPass == true )
			{
				Data->Stop();
				break;
			}


			if( s_RoughnessParam.iHead == 0 ) { s_RoughnessParam.sMotorName = "FRONT_LEFT_CAMERA";   m_iTemp = 2; }
			if( s_RoughnessParam.iHead == 1 ) { s_RoughnessParam.sMotorName = "FRONT_RIGHT_CAMERA";  m_iTemp = 3; }
			if( s_RoughnessParam.iHead == 2 ) { s_RoughnessParam.sMotorName = "REAR_LEFT_CAMERA";    m_iTemp = 0; }
			if( s_RoughnessParam.iHead == 3 ) { s_RoughnessParam.sMotorName = "REAR_RIGHT_CAMERA";   m_iTemp = 1; }

			Mode[m_iTemp] = vmsNone;

			HWEngine->Speed[s_RoughnessParam.sMotorName]    =  StrToFloat( SpeedData->Value["HEAD"]["Camera Auto Focus"]["Value"]);
    		Data->Seq++;
		break;

		case 1 :
			if (HWEngine->IsMoving[s_RoughnessParam.sMotorName] == true) break;
//
			tempStep = PosData->GetPosData("FRONT_LEFT_POS", "Focus 1 step", "Value");
			FocusStart[m_iTemp] = StrToFloatDef(s_RoughnessParam.sCameraReadyPos,0) -tempStep*5;
			Data->Seq++;
		break;

		case 2 :
			Mode[m_iTemp] = vmsFocus;

			SetCommand32("AF", m_iTemp, 0, s_RoughnessParam.sCameraStep);

			FocusStep[m_iTemp] = -100;
    		Data->Seq++;
		break;

		case 3 :
			if( Mode[m_iTemp] == vmsError )
			{
				Data->Error();
				break;
    		}

			if (Mode[m_iTemp] == vmsNone)
    		{
				Data->Seq = 6;
				break;
    		}

			if (FocusStep[m_iTemp] > 0)
			{
				HWEngine->Move[s_RoughnessParam.sMotorName] =  FocusStep[m_iTemp];
				Data->SetTimeOut(m_nAutoDelay);
				FocusStep[m_iTemp] = -100;
				Data->Seq++;
			}
		break;

		case 4 :
			if( Data->CheckTimeOut() == false ) break;
			if (HWEngine->IsMoving[s_RoughnessParam.sMotorName] == true) break;
			Data->SetTimeOut(10);
			Data->Seq++;
		break;

		case 5 :
			if( Data->CheckTimeOut() == false ) break;
			SetCommand32("ME", m_iTemp, -1, "");
			Data->Seq = 3;
		break;

		case 6 :
			if (HWEngine->IsMoving[s_RoughnessParam.sMotorName] == true) break;
			s_RoughnessParam.sCameraPos = HWEngine->ReadLP["FRONT_LEFT_CAMERA"];
			Data->Stop();
		break;
	}
}
//---------------------------------------------------------------------------
