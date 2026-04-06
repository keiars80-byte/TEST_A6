//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmPosData.h"

#include "uLogCommon.h"
#include "uCommon.h"
#include "uHWEngineObject.h"
#include "uJobDataList.h"
#include "uJobEndMessage.h"

#include "uAutoStage.h"
#include "uAutoLinear.h"

#include "uXMLPosData.h"
#include "uXMLRunData.h"
#include "uXMLEtcData.h"

#include "uDMCIMComm.h"

#include "uLanguageConvertor.h"  #include "uDMFTP2.h"
#include "clsPinBlobMng.h"
// Kevin add : Language convertor

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TfrmPosData *frmPosData;
//---------------------------------------------------------------------------
__fastcall TfrmPosData::TfrmPosData(TComponent* Owner)
    : TForm(Owner)
{

}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::FormDestroy(TObject *Sender)
{
    frmPosData = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnLoadDataClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to load?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( Ret != mrYes ) return;

	LoadFLPos();
	LoadFRPos();
	LoadRLPos();
	LoadRRPos();
	LoadThetaPos();
	LoadStagePos();
	LoadLinearLimit();
	LoadAvoid();
	LoadLift();
	LoadVCR();
	LoadBLPos();
	LoadETC();
	LoadPMPos();	// JJangse 2018.05.25 : PM Position Move Function
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadFLPos()
{
	edtFLPinReady->Text		= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Probe card move safe", "Value");
	edtFLPinCReady->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Probe Card contact ready", "Value");
	edtFLCmrReady->Text		= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Camera focus ready", "Value");
	edtFLCmrFocusMove->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Focus 1 step", "Value");
	edtFLFocusStep->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Focus step count", "Value");
	edtFLPinSubSite->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","SubSite Separate Offset", "Value");
	edtFLPinSeparate->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Probe card separate", "Value");
	edtFLIlluminatorValue->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Vision Illuminator", "Value");
	edtFLPinPReady->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Prober pin position", "Value");
	edtFLPinPAvoid->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Prober pin avoid", "Value");

	edtFLPinOffset->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Pin motor move value", "Value");

	// JJangse 2018.02.28 : Probe Positive Limit
	edt_FLPRB_PLimit->Text	= PosData->GetAttribute("DATASECTION|FRONT_LEFT_POS","Probe card PositiveLimit", "Value");
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadFRPos()
{
	edtFRPinReady->Text		= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Probe card move safe", "Value");
	edtFRPinCReady->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Probe Card contact ready", "Value");
	edtFRCmrReady->Text		= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Camera focus ready", "Value");
	edtFRCmrFocusMove->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Focus 1 step", "Value");
	edtFRFocusStep->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Focus step count", "Value");
	edtFRPinSubSite->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","SubSite Separate Offset", "Value");
	edtFRPinSeparate->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Probe card separate", "Value");
	edtFRPinPReady->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Prober pin position", "Value");
	edtFRPinPAvoid->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Prober pin avoid", "Value");

	edtFRPinOffset->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Pin motor move value", "Value");
	edtFRIlluminatorValue->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Vision Illuminator", "Value");
	// JJangse 2018.02.28 : Probe Positive Limit
	edt_FRPRB_PLimit->Text	= PosData->GetAttribute("DATASECTION|FRONT_RIGHT_POS","Probe card PositiveLimit", "Value");
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadRLPos()
{
	edtRLPinReady->Text		= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Probe card move safe", "Value");
	edtRLPinCReady->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Probe Card contact ready", "Value");
	edtRLCmrReady->Text		= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Camera focus ready", "Value");
	edtRLCmrFocusMove->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Focus 1 step", "Value");
	edtRLFocusStep->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Focus step count", "Value");
	edtRLPinSubSite->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","SubSite Separate Offset", "Value");
	edtRLPinSeparate->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Probe card separate", "Value");
	edtRLIlluminatorValue->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Vision Illuminator", "Value");
	edtRLPinPReady->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Prober pin position", "Value");
	edtRLPinPAvoid->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Prober pin avoid", "Value");

	edtRLPinOffset->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Pin motor move value", "Value");
	// JJangse 2018.02.28 : Probe Positive Limit
	edt_RLPRB_PLimit->Text	= PosData->GetAttribute("DATASECTION|REAR_LEFT_POS","Probe card PositiveLimit", "Value");
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadRRPos()
{
	edtRRPinReady->Text		= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Probe card move safe", "Value");
	edtRRPinCReady->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Probe Card contact ready", "Value");
	edtRRCmrReady->Text		= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Camera focus ready", "Value");
	edtRRCmrFocusMove->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Focus 1 step", "Value");
	edtRRFocusStep->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Focus step count", "Value");
	edtRRPinSubSite->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","SubSite Separate Offset", "Value");
	edtRRPinSeparate->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Probe card separate", "Value");
	edtRRPinPReady->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Prober pin position", "Value");
	edtRRPinPAvoid->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Prober pin avoid", "Value");

	edtRRPinOffset->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Pin motor move value", "Value");
	edtRRIlluminatorValue->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Vision Illuminator", "Value");
	// JJangse 2018.02.28 : Probe Positive Limit
	edt_RRPRB_PLimit->Text	= PosData->GetAttribute("DATASECTION|REAR_RIGHT_POS","Probe card PositiveLimit", "Value");
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadStagePos()
{
	edtStageAngle0->Text =  PosData->GetAttribute("DATASECTION|STAGE_POS", "Angle 0", "Value");
	edtStageAngle90->Text =  PosData->GetAttribute("DATASECTION|STAGE_POS", "Angle 90", "Value");
	edtStageAngle180->Text =  PosData->GetAttribute("DATASECTION|STAGE_POS", "Angle 180", "Value");
	edtStageAngle270->Text =  PosData->GetAttribute("DATASECTION|STAGE_POS", "Angle 270", "Value");

	edtStageAngleLoad->Text =  PosData->GetAttribute("DATASECTION|STAGE_POS", "Angle Loading/Unloading", "Value");
	edtAlignOffset->Text = PosData->GetAttribute("DATASECTION|STAGE_POS", "AlignOffset"    , "Value")    ;
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadThetaPos()
{
	edtTheta0->Text =  PosData->GetAttribute("DATASECTION|THETA_POS", "Theta 0", "Value");
	edtTheta90->Text =  PosData->GetAttribute("DATASECTION|THETA_POS", "Theta 90", "Value");
	edtTheta180->Text =  PosData->GetAttribute("DATASECTION|THETA_POS", "Theta 180", "Value");
	edtTheta270->Text =  PosData->GetAttribute("DATASECTION|THETA_POS", "Theta 270", "Value");

	edtThetaLoad->Text =  PosData->GetAttribute("DATASECTION|THETA_POS", "Theta Loading/Unloading", "Value");

	edtThetaValue0->Text   =  PosData->GetAttribute("DATASECTION|THETA_POS", "Align 0", "Value");
	edtThetaValue90->Text  =  PosData->GetAttribute("DATASECTION|THETA_POS", "Align 90", "Value");
	edtThetaValue180->Text =  PosData->GetAttribute("DATASECTION|THETA_POS", "Align 180", "Value");
	edtThetaValue270->Text =  PosData->GetAttribute("DATASECTION|THETA_POS", "Align 270", "Value");
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadLinearLimit()
{
	edtFLNegative->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Front left", "Negative")   ;
	edtFLPositive->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Front left", "Positive")   ;
	edtFRNegative->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Front right", "Negative")  ;
	edtFRPositive->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Front right", "Positive")  ;
	edtRLNegative->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Rear left", "Negative")    ;
	edtRLPositive->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Rear left", "Positive")    ;
	edtRRNegative->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Rear right", "Negative")   ;
	edtRRPositive->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Rear right", "Positive")   ;

	edtFLFROffset->Text  =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Front left-right", "Value")             ;
	edtRLRROffset->Text   =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Rear left-right", "Value")             ;

	edtGantryOffset->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Front gantry-Rear gantry", "Value")             ;

	edtFGNegative->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Front gantry", "Negative")    ;
	edtFGPositive->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Front gantry", "Positive")    ;
	edtRGNegative->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Rear gantry", "Negative")   ;
	edtRGPositive->Text =   PosData->GetAttribute("DATASECTION|LINEAR_LIMIT", "Rear gantry", "Positive")   ;
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadAvoid()
{
	edtFLAvoid->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Front", "Left");
	edtFRAvoid->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Front", "Right");
	edtFGAvoid->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Front", "Gantry");

	edtRLAvoid->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Rear" , "Left");
	edtRRAvoid->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Rear" , "Right");
	edtRGAvoid->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID","Rear" , "Gantry");

	edtFLAvoid2->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID2","Front", "Left");
	edtFRAvoid2->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID2","Front", "Right");
	edtFGAvoid2->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID2","Front", "Gantry");

	edtRLAvoid2->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID2","Rear" , "Left");
	edtRRAvoid2->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID2","Rear" , "Right");
	edtRGAvoid2->Text	= PosData->GetAttribute("DATASECTION|LINEAR_AVOID2","Rear" , "Gantry");
}
//---------------------------------------------------------------------------

void TfrmPosData::SaveLinearLimit()
{
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Front left", "Negative", edtFLNegative->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Front left", "Positive", edtFLPositive->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Front right", "Negative", edtFRNegative->Text)  ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Front right", "Positive", edtFRPositive->Text)  ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Rear left", "Negative", edtRLNegative->Text)    ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Rear left", "Positive", edtRLPositive->Text)    ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Rear right", "Negative", edtRRNegative->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Rear right", "Positive", edtRRPositive->Text)   ;

	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Front gantry", "Negative", edtFGNegative->Text)    ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Front gantry", "Positive", edtFGPositive->Text)    ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Rear gantry" , "Negative", edtRGNegative->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Rear gantry" , "Positive", edtRGPositive->Text)   ;

	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Front left-right"            , "Value"   , edtFLFROffset->Text)    ;
	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Rear left-right"             , "Value"   , edtRLRROffset->Text)    ;

	PosData->SetAttribute("DATASECTION|LINEAR_LIMIT", "Front gantry-Rear gantry"    , "Value"   , edtGantryOffset->Text)   ;
}
//---------------------------------------------------------------------------

void TfrmPosData::SaveAvoid()
{
	PosData->SetAttribute("DATASECTION|LINEAR_AVOID", "Front", "Left", edtFLAvoid->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_AVOID", "Front", "Right", edtFRAvoid->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_AVOID", "Front", "Gantry", edtFGAvoid->Text)   ;

	PosData->SetAttribute("DATASECTION|LINEAR_AVOID", "Rear", "Left", edtRLAvoid->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_AVOID", "Rear", "Right", edtRRAvoid->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_AVOID", "Rear", "Gantry", edtRGAvoid->Text)   ;

	PosData->SetAttribute("DATASECTION|LINEAR_AVOID2", "Front", "Left", edtFLAvoid2->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_AVOID2", "Front", "Right", edtFRAvoid2->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_AVOID2", "Front", "Gantry", edtFGAvoid2->Text)   ;

	PosData->SetAttribute("DATASECTION|LINEAR_AVOID2", "Rear", "Left", edtRLAvoid2->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_AVOID2", "Rear", "Right", edtRRAvoid2->Text)   ;
	PosData->SetAttribute("DATASECTION|LINEAR_AVOID2", "Rear", "Gantry", edtRGAvoid2->Text)   ;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnSaveDataClick(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to save?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( Ret != mrYes ) return;

	SaveFLPos();
	SaveFRPos();
	SaveRLPos();
	SaveRRPos();
	SaveLinearLimit();
	SaveThetaPos();
	SaveStagePos();
	SaveAvoid();
	SaveLift();

	SaveVCR();

	SaveBLPos();
	SaveETC();
	SavePMPos();	// JJangse 2018.05.25 : PM Position Move Function
	PosData->Save();
}
//---------------------------------------------------------------------------

void TfrmPosData::SaveFLPos()
{
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Probe card move safe"      , "Value"    , edtFLPinReady->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Probe Card contact ready"  , "Value"    , edtFLPinCReady->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Camera focus ready"        , "Value"    , edtFLCmrReady->Text)  ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Focus 1 step"              , "Value"    , edtFLCmrFocusMove->Text)  ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Focus step count"          , "Value"    , edtFLFocusStep->Text)  ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "SubSite Separate Offset"   , "Value"    , edtFLPinSubSite->Text)    ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Probe card separate"       , "Value"    , edtFLPinSeparate->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Vision Illuminator"        , "Value"    , edtFLIlluminatorValue->Text)   ;
	// JJangse 2018.02.28 : Probe Positive Limit
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Probe card PositiveLimit"  , "Value"    , edt_FLPRB_PLimit->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Pin motor move value"     , "Value"    , edtFLPinOffset->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Prober pin position"      , "Value"    , edtFLPinPReady->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_LEFT_POS", "Prober pin avoid"     	   , "Value"    , edtFLPinPAvoid->Text)   ;

	}
//---------------------------------------------------------------------------

void TfrmPosData::SaveFRPos()
{
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Probe card move safe"     , "Value"    , edtFRPinReady->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Probe Card contact ready" , "Value"    , edtFRPinCReady->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Camera focus ready"       , "Value"    , edtFRCmrReady->Text)  ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Focus 1 step"             , "Value"    , edtFRCmrFocusMove->Text)  ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Focus step count"         , "Value"    , edtFRFocusStep->Text)  ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "SubSite Separate Offset"  , "Value"    , edtFRPinSubSite->Text)    ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Probe card separate"      , "Value"    , edtFRPinSeparate->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Prober pin position"      , "Value"    , edtFRPinPReady->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Pin motor move value"     , "Value"    , edtFRPinOffset->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Vision Illuminator"       , "Value"    , edtFRIlluminatorValue->Text)   ;
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Prober pin avoid"     	   , "Value"    , edtFRPinPAvoid->Text)   ;

	// JJangse 2018.02.28 : Probe Positive Limit
	PosData->SetAttribute("DATASECTION|FRONT_RIGHT_POS", "Probe card PositiveLimit" , "Value"    , edt_FRPRB_PLimit->Text)   ;
}
//---------------------------------------------------------------------------

void TfrmPosData::SaveRLPos()
{
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Probe card move safe"       , "Value"    , edtRLPinReady->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Probe Card contact ready"   , "Value"    , edtRLPinCReady->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Camera focus ready"         , "Value"    , edtRLCmrReady->Text)  ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Focus 1 step"               , "Value"    , edtRLCmrFocusMove->Text)  ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Focus step count"           , "Value"    , edtRLFocusStep->Text)  ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "SubSite Separate Offset"    , "Value"    , edtRLPinSubSite->Text)    ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Probe card separate"        , "Value"    , edtRLPinSeparate->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Vision Illuminator"         , "Value"    , edtRLIlluminatorValue->Text)   ;
	// JJangse 2018.02.28 : Probe Positive Limit
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Probe card PositiveLimit"   , "Value"    , edt_RLPRB_PLimit->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Pin motor move value"     , "Value"    , edtRLPinOffset->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Prober pin position"      , "Value"    , edtRLPinPReady->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_LEFT_POS", "Prober pin avoid"     	   , "Value"    , edtRLPinPAvoid->Text)   ;

}
//---------------------------------------------------------------------------

void TfrmPosData::SaveRRPos()
{
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Probe card move safe"      , "Value"    , edtRRPinReady->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Probe Card contact ready"  , "Value"    , edtRRPinCReady->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Camera focus ready"        , "Value"    , edtRRCmrReady->Text)  ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Focus 1 step"              , "Value"    , edtRRCmrFocusMove->Text)  ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Focus step count"          , "Value"    , edtRRFocusStep->Text)  ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "SubSite Separate Offset"   , "Value"    , edtRRPinSubSite->Text)    ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Probe card separate"       , "Value"    , edtRRPinSeparate->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Prober pin position"       , "Value"    , edtRRPinPReady->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Pin motor move value"      , "Value"    , edtRRPinOffset->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Vision Illuminator"        , "Value"    , edtRRIlluminatorValue->Text)   ;
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Prober pin avoid"     	   , "Value"    , edtRRPinPAvoid->Text)   ;
	// JJangse 2018.02.28 : Probe Positive Limit
	PosData->SetAttribute("DATASECTION|REAR_RIGHT_POS", "Probe card PositiveLimit"  , "Value"    , edt_RRPRB_PLimit->Text)   ;
}
//---------------------------------------------------------------------------

void TfrmPosData::SaveStagePos()
{
	PosData->SetAttribute("DATASECTION|STAGE_POS", "Angle 0"        , "Value"    , edtStageAngle0->Text)   ;
	PosData->SetAttribute("DATASECTION|STAGE_POS", "Angle 90"       , "Value"    , edtStageAngle90->Text)   ;
	PosData->SetAttribute("DATASECTION|STAGE_POS", "Angle 180"      , "Value"    , edtStageAngle180->Text)  ;
	PosData->SetAttribute("DATASECTION|STAGE_POS", "Angle 270"      , "Value"    , edtStageAngle270->Text)  ;
	PosData->SetAttribute("DATASECTION|STAGE_POS", "Angle Loading/Unloading"    , "Value"    , edtStageAngleLoad->Text)    ;
	PosData->SetAttribute("DATASECTION|STAGE_POS", "AlignOffset"    , "Value"    , edtAlignOffset->Text)    ;
}
//---------------------------------------------------------------------------

void TfrmPosData::SaveThetaPos()
{
	PosData->SetAttribute("DATASECTION|THETA_POS", "Theta 0"        , "Value"    , edtTheta0->Text)   ;
	PosData->SetAttribute("DATASECTION|THETA_POS", "Theta 90"       , "Value"    , edtTheta90->Text)   ;
	PosData->SetAttribute("DATASECTION|THETA_POS", "Theta 180"      , "Value"    , edtTheta180->Text)  ;
	PosData->SetAttribute("DATASECTION|THETA_POS", "Theta 270"      , "Value"    , edtTheta270->Text)  ;
	PosData->SetAttribute("DATASECTION|THETA_POS", "Theta Loading/Unloading"    , "Value"    , edtThetaLoad->Text)    ;


	PosData->SetAttribute("DATASECTION|THETA_POS", "Align 0"        , "Value"    , edtThetaValue0->Text)   ;
	PosData->SetAttribute("DATASECTION|THETA_POS", "Align 90"       , "Value"    , edtThetaValue90->Text)   ;
	PosData->SetAttribute("DATASECTION|THETA_POS", "Align 180"      , "Value"    , edtThetaValue180->Text)  ;
	PosData->SetAttribute("DATASECTION|THETA_POS", "Align 270"      , "Value"    , edtThetaValue270->Text)  ;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

void TfrmPosData::SetPosition(TEdit* edt, String headname)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int ret = MessageDlg("Do you want to set?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	edt->Text = FormatFloat("0.0000", HWEngine->ReadLP[headname]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngle0SetClick(TObject *Sender)
{
	SetPosition(edtStageAngle0, "STAGE_INDEX");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngle90SetClick(TObject *Sender)
{
	SetPosition(edtStageAngle90, "STAGE_INDEX");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngle180SetClick(TObject *Sender)
{
	SetPosition(edtStageAngle180, "STAGE_INDEX");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngle270SetClick(TObject *Sender)
{
	SetPosition(edtStageAngle270, "STAGE_INDEX");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngleLoadingSetClick(TObject *Sender)
{
	// 180507 fixed by james
	String strMsg = "Do you want to change loading position?\n(When Equipment setup only use.)";
	int nRet = MessageDlg(strMsg, mtWarning, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( mrYes == nRet )
	{
		SetPosition(edtStageAngleLoad, "STAGE_INDEX");
	}
	//
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngle0MoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int iRet = MessageDlg("Do you want to move Index motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( iRet != mrYes ) return;

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloat(edtStageAngle0->Text);
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngle90MoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int iRet = MessageDlg("Do you want to move Index motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( iRet != mrYes ) return;

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloat(edtStageAngle90->Text);
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngle180MoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int iRet = MessageDlg("Do you want to move Index motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( iRet != mrYes ) return;

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloat(edtStageAngle180->Text);
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngle270MoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int iRet = MessageDlg("Do you want to move Index motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( iRet != mrYes ) return;

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloat(edtStageAngle270->Text);
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnStageAngleLoadingMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int iRet = MessageDlg("Do you want to move Index motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( iRet != mrYes ) return;

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = StrToFloat(edtStageAngleLoad->Text);
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnSetTheta0Click(TObject *Sender)
{
	SetPosition(edtTheta0, "STAGE_THETA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnSetTheta90Click(TObject *Sender)
{
	SetPosition(edtTheta90, "STAGE_THETA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnSetTheta180Click(TObject *Sender)
{
	SetPosition(edtTheta180, "STAGE_THETA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnSetTheta270Click(TObject *Sender)
{
	SetPosition(edtTheta270, "STAGE_THETA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnSetThetaLUClick(TObject *Sender)
{
	SetPosition(edtThetaLoad, "STAGE_THETA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnMoveTheta0Click(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(edtTheta0->Text);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnMoveTheta90Click(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(edtTheta90->Text);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnMoveTheta180Click(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(edtTheta180->Text);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnMoveTheta270Click(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(edtTheta270->Text);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnMoveThetaLUClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}
	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = StrToFloat(edtThetaLoad->Text);
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnGlassIDSetClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

    int ret = MessageDlg("Do you want to set?",
                         mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

    if (ret != mrYes) return;

	edtVCRX->Text = FormatFloat("#################.#", HWEngine->ReadLP["REAR_LEFT_HEAD"]);
	edtVCRY->Text = FormatFloat("#################.#", HWEngine->ReadLP["REAR_GANTRY"]);
}
//---------------------------------------------------------------------------


void __fastcall TfrmPosData::btnFLNegativeSetClick(TObject *Sender)
{
	SetPosition(edtFLNegative, "FRONT_LEFT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPositiveSetClick(TObject *Sender)
{
	SetPosition(edtFLPositive, "FRONT_LEFT_HEAD");
}
//---------------------------------------------------------------------------



void __fastcall TfrmPosData::btnFRNegativeSetClick(TObject *Sender)
{
	SetPosition(edtFRNegative, "FRONT_RIGHT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPositiveSetClick(TObject *Sender)
{
	SetPosition(edtFRPositive, "FRONT_RIGHT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLNegativeSetClick(TObject *Sender)
{
	SetPosition(edtRLNegative, "REAR_LEFT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPositiveSetClick(TObject *Sender)
{
	SetPosition(edtRLPositive, "REAR_LEFT_HEAD");
}
//---------------------------------------------------------------------------



void __fastcall TfrmPosData::btnRRNegativeSetClick(TObject *Sender)
{
	SetPosition(edtRRNegative, "REAR_RIGHT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPositiveSetClick(TObject *Sender)
{
	SetPosition(edtRRPositive, "REAR_RIGHT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnGantryOffsetClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

    int ret = MessageDlg("Do you want to set?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

    if (ret != mrYes) return;
    edtGantryOffset->Text = FormatFloat("#################.#", HWEngine->ReadLP["REAR_GANTRY"]
										- HWEngine->ReadLP["FRONT_GANTRY"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnFLMoveNClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = StrToFloat(edtFLNegative->Text);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnFLMovePClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = StrToFloat(edtFLPositive->Text);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnFRMoveNClick(TObject *Sender)
{

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = StrToFloat(edtFRNegative->Text);
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnFRMovePClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = StrToFloat(edtFRPositive->Text);
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnRLMoveNClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = StrToFloat(edtRLNegative->Text);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnRLMovePClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = StrToFloat(edtRLPositive->Text);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnRRMoveNClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = StrToFloat(edtRRNegative->Text);
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnRRMovePClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;


	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = StrToFloat(edtRRPositive->Text);
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::SpeedButton94Click(TObject *Sender)
{
	HWEngine->Move["FRONT_LEFT_PROBER"] = StrToFloat(edtFLNegative->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::SpeedButton96Click(TObject *Sender)
{
	HWEngine->Move["FRONT_LEFT_PROBER"] = StrToFloat(edtFLNegative->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::SpeedButton98Click(TObject *Sender)
{
	HWEngine->Move["FRONT_LEFT_PROBER"] = StrToFloat(edtFLNegative->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::FormShow(TObject *Sender)
{
	InitPageIndex(this);

	if( HWEngine->IOExist["FL_TS_POWER"] ) tabBL->TabVisible = true;
	else                             tabBL->TabVisible = false;

	LoadFLPos();
	LoadFRPos();
	LoadRLPos();
	LoadRRPos();
	LoadThetaPos();
	LoadStagePos();
	LoadLinearLimit();
	LoadAvoid();
	LoadLift();
	LoadVCR();
	LoadBLPos();
	LoadETC();
	LoadPMPos();	// JJangse 2018.05.25 : PM Position Move Function

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------
void __fastcall TfrmPosData::btnServoOffClick(TObject *Sender)
{
	int ret =  MessageDlg("Do you want to off Index servo?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (ret != mrYes) return;

    HWEngine->OnOff["INDEX_ENABLE"] = ioOff;
    HWEngine->OnOff["INDEX_BRAKE_FREE"] = ioOff;
    LogEqp->AddLog("Index servo OFF");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnServoOnClick(TObject *Sender)
{
	int ret =  MessageDlg("Do you want to on Index servo?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (ret != mrYes) return;

    HWEngine->OnOff["INDEX_ENABLE"] = ioOn;
    HWEngine->OnOff["INDEX_BRAKE_FREE"] = ioOn;
    LogEqp->AddLog("Index servo ON") ;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnVCRIOOnClick(TObject *Sender)
{
    HWEngine->OnOff["VCR_ILLUMINATOR_POWER"] = ioOn;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnVCRIOOffClick(TObject *Sender)
{
    HWEngine->OnOff["VCR_ILLUMINATOR_POWER"] = ioOff;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFGNegativeSetClick(TObject *Sender)
{
	SetPosition(edtFGNegative, "FRONT_GANTRY");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFGPositiveSetClick(TObject *Sender)
{
	SetPosition(edtFGPositive, "FRONT_GANTRY");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRGNegativeSetClick(TObject *Sender)
{
	SetPosition(edtRGNegative, "REAR_GANTRY");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRGPositiveSetClick(TObject *Sender)
{
	SetPosition(edtRGPositive, "REAR_GANTRY");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLAvoidSetClick(TObject *Sender)
{
	SetPosition(edtFLAvoid, "FRONT_LEFT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRAvoidSetClick(TObject *Sender)
{
	SetPosition(edtFRAvoid, "FRONT_RIGHT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFGAvoidSetClick(TObject *Sender)
{
	SetPosition(edtFGAvoid, "FRONT_GANTRY");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLAvoidSetClick(TObject *Sender)
{
	SetPosition(edtRLAvoid, "REAR_LEFT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRAvoidSetClick(TObject *Sender)
{
	SetPosition(edtRRAvoid, "REAR_RIGHT_HEAD");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRGAvoidSetClick(TObject *Sender)
{
	SetPosition(edtRGAvoid, "REAR_GANTRY");	
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoidFLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = StrToFloat(edtFLAvoid->Text);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoidFRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = StrToFloat(edtFRAvoid->Text);
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoidFGClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = StrToFloat(edtFGAvoid->Text);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoidRLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = StrToFloat(edtRLAvoid->Text);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoidRRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = StrToFloat(edtRRAvoid->Text);
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoidRGClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = StrToFloat(edtRGAvoid->Text);

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnLiftDownSetClick(TObject *Sender)
{
	SetPosition(edtLiftDownPos, "LIFT_1");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnLiftUpSetClick(TObject *Sender)
{
	SetPosition(edtLiftUpPos, "LIFT_1");	
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnLiftMid1SetClick(TObject *Sender)
{
	SetPosition(edtLiftMidPos1, "LIFT_1");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnLiftDownMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int iRet = MessageDlg("Do you want to move Lift motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( iRet != mrYes ) return;

	JobDataList->Variable["LiftMove"]["NewPos"] = StrToFloatDef(edtLiftDownPos->Text,0);
	JobDataList->Start("LiftMove");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnLiftMid2SetClick(TObject *Sender)
{
	SetPosition(edtLiftMidPos2, "LIFT_1");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnLiftMid2MoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int iRet = MessageDlg("Do you want to move Lift motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( iRet != mrYes ) return;

	JobDataList->Variable["LiftMove"]["NewPos"] = StrToFloatDef(edtLiftMidPos2->Text,0);
	JobDataList->Start("LiftMove");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnLiftUpMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int iRet = MessageDlg("Do you want to move Lift motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( iRet != mrYes ) return;

	JobDataList->Variable["LiftMove"]["NewPos"] = StrToFloatDef(edtLiftUpPos->Text,0);
	JobDataList->Start("LiftMove");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnLiftMid1MoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int iRet = MessageDlg("Do you want to move Lift motor?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( iRet != mrYes ) return;

	JobDataList->Variable["LiftMove"]["NewPos"] = StrToFloatDef(edtLiftMidPos1->Text,0);
	JobDataList->Start("LiftMove");
}
//---------------------------------------------------------------------------

void TfrmPosData::SaveLift()
{
	String path = "DATASECTION|LIFT_POS";

	PosData->SetAttribute(path, "Down"		,"Value", edtLiftDownPos->Text	);
	PosData->SetAttribute(path, "Up"		,"Value", edtLiftUpPos->Text	);
	PosData->SetAttribute(path, "Middle1"	,"Value", edtLiftMidPos1->Text	);
	PosData->SetAttribute(path, "Middle2"	,"Value", edtLiftMidPos2->Text	);
}

void TfrmPosData::LoadLift()
{
	String path = "DATASECTION|LIFT_POS";

	edtLiftDownPos->Text = PosData->GetAttribute(path,"Down"	,"Value");
	edtLiftUpPos->Text 	 = PosData->GetAttribute(path,"Up"		,"Value");
	edtLiftMidPos1->Text = PosData->GetAttribute(path,"Middle1"	,"Value");
	edtLiftMidPos2->Text = PosData->GetAttribute(path,"Middle2"	,"Value");
}

void __fastcall TfrmPosData::btnFLAvoidSet2Click(TObject *Sender)
{
	SetPosition(edtFLAvoid2, "FRONT_LEFT_HEAD");
}
//---------------------------------------------------------------------------


void __fastcall TfrmPosData::btnFRAvoidSet2Click(TObject *Sender)
{
	SetPosition(edtFRAvoid2, "FRONT_RIGHT_HEAD");	
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFGAvoidSet2Click(TObject *Sender)
{
	SetPosition(edtFGAvoid2, "FRONT_GANTRY");	
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLAvoidSet2Click(TObject *Sender)
{
	SetPosition(edtRLAvoid2, "REAR_LEFT_HEAD");
}
//---------------------------------------------------------------------------


void __fastcall TfrmPosData::btnRRAvoidSet2Click(TObject *Sender)
{
	SetPosition(edtRRAvoid2, "REAR_RIGHT_HEAD");	
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRGAvoidSet2Click(TObject *Sender)
{
	SetPosition(edtRGAvoid2, "REAR_GANTRY");		
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoid_LU_FLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = StrToFloat(edtFLAvoid2->Text);
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------


void __fastcall TfrmPosData::sbtnAvoid_LU_FRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = StrToFloat(edtFRAvoid2->Text);
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoid_LU_FGClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = StrToFloat(edtFGAvoid2->Text);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoid_LU_RLClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = StrToFloat(edtRLAvoid2->Text);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------


void __fastcall TfrmPosData::sbtnAvoid_LU_RRClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = StrToFloat(edtRRAvoid2->Text);
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnAvoid_LU_RGClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = StrToFloat(edtRGAvoid2->Text);

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnGlassIDMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	float VCRX = StrToFloatDef(edtVCRX->Text,0);
	float VCRY = StrToFloatDef(edtVCRY->Text,0);

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(VCRX);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(VCRY);
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","Move to Glass ID position finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnVCRIndexMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	String code = "";

	if( AutoStage->CheckLiftDown(code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(code) == true )
	{
		MessageDlg(" Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(code) == false ||
		AutoStage->CheckGuidePull(code) == false || AutoStage->CheckAlignPull(code) == false )
	{
		MessageDlg(" Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckTestingPos(code) == false )
	{
		MessageDlg(" Check Test Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg(" Check Probe Card Conatct On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg(" Check Probe Card N-Limit On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLinearSafePos1(code) == false )
	{
		MessageDlg(" Check Linear Safety Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to move Index Motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = edtVCRIndex->Text;
	JobDataList->Start("MoveIndexMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnVCRThetaMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	String code = "";

	if( AutoStage->CheckLiftDown(code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckRobotArmIn(code) == true )
	{
		MessageDlg("Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(code) == false ||
		AutoStage->CheckGuidePull(code) == false || AutoStage->CheckAlignPull(code) == false )
	{
		MessageDlg("Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckTestingPos(code) == false )
	{
		MessageDlg("Check Test Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardContact(code) == true )
	{
		MessageDlg("Check Probe Card Conatct On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(code) == true )
	{
		MessageDlg("Check Probe Card N-Limit On Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLinearSafePos1(code) == false )
	{
		MessageDlg("Check Linear Safety Position Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to move Theta Motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	float newThetaPos  = StrToFloatDef(edtVCRTheta->Text,0);
	JobDataList->Variable["MoveThetaMotor"]["NewPos"] = newThetaPos;
	JobDataList->Start("MoveThetaMotor");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnVCRIndexSetClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to set?",
                         mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

    if (ret != mrYes) return;

	edtVCRIndex->Text = FormatFloat("#################.####", HWEngine->ReadEP["STAGE_INDEX"]);

}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnVCRThetaSetClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to set?",
                         mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

    if (ret != mrYes) return;

    edtVCRTheta->Text = FormatFloat("#################.##", HWEngine->ReadLP["STAGE_THETA"]);
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadVCR()
{
	edtVCRX->Text =  PosData->GetAttribute("DATASECTION|VCR", "Position", "X_Position");
	edtVCRY->Text =  PosData->GetAttribute("DATASECTION|VCR", "Position", "Y_Position");
	edtVCRZ->Text =  PosData->GetAttribute("DATASECTION|VCR", "Position", "Z_Position");
    edtVCRIndex->Text = PosData->GetAttribute("DATASECTION|VCR", "Position", "Index");
    edtVCRTheta->Text = PosData->GetAttribute("DATASECTION|VCR", "Position", "Theta");

	String MODE =  PosData->GetAttribute("DATASECTION|VCR", "MODE", "Value");

	rgVCROption->ItemIndex = StrToInt(MODE);

	edtVCRRetry->Text = PosData->GetAttribute("DATASECTION|VCR", "Retry", "Value");

	rgVCROption->ItemIndex = StrToInt(PosData->Value["VCR"]["MODE" ]["Value"]) - 1;
	rgrpVCRReadFailOption->ItemIndex = StrToInt(PosData->Value["VCR"]["READ_FAIL_OPTION" ]["Value"]) - 1;
}

void TfrmPosData::SaveBLPos()
{
	PosData->SetAttribute("DATASECTION|BL", "Position", "ProbePosX"     , edtBLPPosX->Text    );
	PosData->SetAttribute("DATASECTION|BL", "Position", "ProbePosY"     , edtBLPPosY->Text    );
	//jeonjaehoon 20200128 : BL Measure Head Change modify
	PosData->SetAttribute("DATASECTION|BL", "Position", "ProbePosX_R"   , edtBLPPosX_R->Text  );
	PosData->SetAttribute("DATASECTION|BL", "Position", "ProbePosY_R"   , edtBLPPosY_R->Text  );

	PosData->SetAttribute("DATASECTION|BL", "Position", "SensorPosX_L"  , edtBLSPosX_L->Text  );
	PosData->SetAttribute("DATASECTION|BL", "Position", "SensorPosY_L"  , edtBLSPosY_L->Text  );
	PosData->SetAttribute("DATASECTION|BL", "Position", "SensorPosX_R"  , edtBLSPosX_R->Text  );
	PosData->SetAttribute("DATASECTION|BL", "Position", "SensorPosY_R"  , edtBLSPosY_R->Text  );
	PosData->SetAttribute("DATASECTION|BL", "Position", "OffsetX_L"     , edtBLOffsetX_L->Text);
	PosData->SetAttribute("DATASECTION|BL", "Position", "OffsetY_L"     , edtBLOffsetY_L->Text);
	PosData->SetAttribute("DATASECTION|BL", "Position", "OffsetX_R"     , edtBLOffsetX_R->Text);
	PosData->SetAttribute("DATASECTION|BL", "Position", "OffsetY_R"     , edtBLOffsetY_R->Text);
	PosData->SetAttribute("DATASECTION|BL", "Position", "ProbePosZ"     , edtBLZPos->Text     );
	PosData->SetAttribute("DATASECTION|BL", "Position", "D3298FPosZ"    , edtD3298FZPos->Text );
	PosData->SetAttribute("DATASECTION|BL", "Position", "Index"         , edtBLIndex->Text    );
	PosData->SetAttribute("DATASECTION|BL", "Position", "Theta"         , edtBLTheta->Text    );
}

void TfrmPosData::LoadBLPos()
{
	edtBLPPosX->Text     = PosData->GetAttribute("DATASECTION|BL", "Position", "ProbePosX"    );
	edtBLPPosY->Text     = PosData->GetAttribute("DATASECTION|BL", "Position", "ProbePosY"    );
	//jeonjaehoon 20200128 : BL Measure Head Change modify
	edtBLPPosX_R->Text   = PosData->GetAttribute("DATASECTION|BL", "Position", "ProbePosX_R"  );
	edtBLPPosY_R->Text   = PosData->GetAttribute("DATASECTION|BL", "Position", "ProbePosY_R"  );

	edtBLSPosX_L->Text   = PosData->GetAttribute("DATASECTION|BL", "Position", "SensorPosX_L" );
	edtBLSPosY_L->Text   = PosData->GetAttribute("DATASECTION|BL", "Position", "SensorPosY_L" );
	edtBLSPosX_R->Text   = PosData->GetAttribute("DATASECTION|BL", "Position", "SensorPosX_R" );
	edtBLSPosY_R->Text   = PosData->GetAttribute("DATASECTION|BL", "Position", "SensorPosY_R" );
	edtBLOffsetX_L->Text = PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_L"    );
	edtBLOffsetY_L->Text = PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_L"    );
	edtBLOffsetX_R->Text = PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"    );
	edtBLOffsetY_R->Text = PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"    );
	edtBLZPos->Text      = PosData->GetAttribute("DATASECTION|BL", "Position", "ProbePosZ"    );
	edtD3298FZPos->Text  = PosData->GetAttribute("DATASECTION|BL", "Position", "D3298FPosZ"   );
	edtBLIndex->Text     = PosData->GetAttribute("DATASECTION|BL", "Position", "Index"        );
	edtBLTheta->Text     = PosData->GetAttribute("DATASECTION|BL", "Position", "Theta"        );
}

void TfrmPosData::SaveVCR()
{
	PosData->SetAttribute("DATASECTION|VCR", "Position"     , "X_Position"   , edtVCRX->Text)   ;
	PosData->SetAttribute("DATASECTION|VCR", "Position"     , "Y_Position"   , edtVCRY->Text)   ;
	PosData->SetAttribute("DATASECTION|VCR", "Position"     , "Z_Position"   , edtVCRZ->Text)   ;
	PosData->SetAttribute("DATASECTION|VCR", "Position"     , "Index"        , edtVCRIndex->Text)   ;
	PosData->SetAttribute("DATASECTION|VCR", "Position"     , "Theta"        , edtVCRTheta->Text)   ;

	PosData->SetAttribute("DATASECTION|VCR", "Retry"        , "Value"    , edtVCRRetry->Text);

	String sOldVCRMode = PosData->GetAttribute("DATASECTION|VCR", "MODE", "Value");
	String sOldVCRReadFailOption = PosData->GetAttribute("DATASECTION|VCR", "READ_FAIL_OPTION", "Value");


	if( sOldVCRMode != IntToStr(rgVCROption->ItemIndex + 1) ||
		sOldVCRReadFailOption != IntToStr(rgrpVCRReadFailOption->ItemIndex + 1) )
	{
		PosData->SetAttribute("DATASECTION|VCR", "MODE"             , "Value" , IntToStr(rgVCROption->ItemIndex + 1));
		PosData->SetAttribute("DATASECTION|VCR", "READ_FAIL_OPTION" , "Value" , IntToStr(rgrpVCRReadFailOption->ItemIndex + 1));

		DMCIMComm->FireEvent("VCR_ENABLE_MODE_REPORT",PosData->GetAttribute("DATASECTION|VCR", "MODE", "Value"),PosData->GetAttribute("DATASECTION|VCR", "READ_FAIL_OPTION", "Value"));
	}

}

void __fastcall TfrmPosData::sbtnVCRReadClick(TObject *Sender)
{
    JobDataList->Start("VCRRead");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLCmrReadySetClick(TObject *Sender)
{

	SetPosition(edtFLCmrReady, "FRONT_LEFT_CAMERA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLCmrReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_LEFT_CAMERA"] = StrToFloat(edtFLCmrReady->Text);

}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLCmrFocusMoveSetClick(TObject *Sender)
{
	SetPosition(edtFLCmrFocusMove, "FRONT_LEFT_CAMERA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLCmFocusrMoveMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_LEFT_CAMERA"] = StrToFloat(edtFLCmrFocusMove->Text);

}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinReadySetClick(TObject *Sender)
{
	SetPosition(edtFLPinReady, "FRONT_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_LEFT_PROBER"] = StrToFloat(edtFLPinReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinSeparateSetClick(TObject *Sender)
{
	SetPosition(edtFLPinSeparate, "FRONT_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinSeparateMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	HWEngine->Move["FRONT_LEFT_PROBER"] = StrToFloat(edtFLPinSeparate->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinCReadySetClick(TObject *Sender)
{
	SetPosition(edtFLPinCReady, "FRONT_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinCReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_LEFT_PROBER"] = StrToFloat(edtFLPinCReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRCmrReadySetClick(TObject *Sender)
{
	SetPosition(edtFRCmrReady, "FRONT_RIGHT_CAMERA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRCmrFocusMoveSetClick(TObject *Sender)
{
	SetPosition(edtFRCmrFocusMove, "FRONT_RIGHT_CAMERA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRCmrReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	HWEngine->Move["FRONT_RIGHT_CAMERA"] = StrToFloat(edtFRCmrReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRCmFocusrMoveMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_RIGHT_CAMERA"] = StrToFloat(edtFRCmrFocusMove->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinReadySetClick(TObject *Sender)
{
	SetPosition(edtFRPinReady, "FRONT_RIGHT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinSeparateSetClick(TObject *Sender)
{
	SetPosition(edtFRPinSeparate, "FRONT_RIGHT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinCReadySetClick(TObject *Sender)
{
	SetPosition(edtFRPinCReady, "FRONT_RIGHT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinPReadyClick(TObject *Sender)
{
	SetPosition(edtFRPinPReady, "FRONT_RIGHT_PUSHPULL");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinPReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = StrToFloat(edtFRPinPReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_RIGHT_PROBER"] = StrToFloat(edtFRPinReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinSeparateMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_RIGHT_PROBER"] = StrToFloat(edtFRPinSeparate->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinCReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_RIGHT_PROBER"] = StrToFloat(edtFRPinCReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLCmrReadySetClick(TObject *Sender)
{
	SetPosition(edtRLCmrReady, "REAR_LEFT_CAMERA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLCmrFocusMoveSetClick(TObject *Sender)
{
	SetPosition(edtRLCmrFocusMove, "REAR_LEFT_CAMERA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLCmrReadyMoveClick(TObject *Sender)
{

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

    HWEngine->Move["REAR_LEFT_CAMERA"] = StrToFloat(edtRLCmrReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLCmFocusrMoveMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["REAR_LEFT_CAMERA"] = StrToFloat(edtRLCmrFocusMove->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinReadySetClick(TObject *Sender)
{
	SetPosition(edtRLPinReady, "REAR_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinSeparateSetClick(TObject *Sender)
{
	SetPosition(edtRLPinSeparate, "REAR_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinCReadySetClick(TObject *Sender)
{
	SetPosition(edtRLPinCReady, "REAR_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

    HWEngine->Move["REAR_LEFT_PROBER"] = StrToFloat(edtRLPinReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinSeparateMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

    HWEngine->Move["REAR_LEFT_PROBER"] = StrToFloat(edtRLPinSeparate->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinCReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["REAR_LEFT_PROBER"] = StrToFloat(edtRLPinCReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRCmrReadySetClick(TObject *Sender)
{
	SetPosition(edtRRCmrReady, "REAR_RIGHT_CAMERA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRCmrFocusMoveSetClick(TObject *Sender)
{
	SetPosition(edtRRCmrFocusMove, "REAR_RIGHT_CAMERA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRCmrReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["REAR_RIGHT_CAMERA"] = StrToFloat(edtRRCmrReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRCmFocusrMoveMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["REAR_RIGHT_CAMERA"] = StrToFloat(edtRRCmrFocusMove->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinReadySetClick(TObject *Sender)
{
	SetPosition(edtRRPinReady, "REAR_RIGHT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinSeparateSetClick(TObject *Sender)
{
	SetPosition(edtRRPinSeparate, "REAR_RIGHT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinCReadySetClick(TObject *Sender)
{
	SetPosition(edtRRPinCReady, "REAR_RIGHT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["REAR_RIGHT_PROBER"] = StrToFloat(edtRRPinReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinSeparateMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["REAR_RIGHT_PROBER"] = StrToFloat(edtRRPinSeparate->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinCReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

    HWEngine->Move["REAR_RIGHT_PROBER"] = StrToFloat(edtRRPinCReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinPReadyClick(TObject *Sender)
{
	SetPosition(edtRRPinPReady, "REAR_RIGHT_PUSHPULL");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinPReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	HWEngine->Move["REAR_RIGHT_PUSHPULL"] = StrToFloat(edtRRPinPReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnVCRRunClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = mrNo;
	ret = MessageDlg("Are you sure to execute VCR Run?", mtWarning, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	JobDataList->Start("VCRRun");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnVCRZSetClick(TObject *Sender)
{
	SetPosition(edtVCRZ, "REAR_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btcVCRZMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	HWEngine->Move["REAR_RIGHT_PROBER"] = StrToFloat(edtVCRZ->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLPPosSetClick(TObject *Sender)
{
	SetPosition(edtBLPPosX, "REAR_LEFT_HEAD");
	SetPosition(edtBLPPosY, "REAR_GANTRY");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLSPosSet_LClick(TObject *Sender)
{
	SetPosition(edtBLSPosX_L, "REAR_LEFT_HEAD");
	SetPosition(edtBLSPosY_L, "REAR_GANTRY");

	edtBLOffsetX_L->Text = FormatFloat("0.0",StrToFloatDef(edtBLPPosX->Text,0) - StrToFloatDef(edtBLSPosX_L->Text,0));
	edtBLOffsetY_L->Text = FormatFloat("0.0",StrToFloatDef(edtBLPPosY->Text,0) - StrToFloatDef(edtBLSPosY_L->Text,0));
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLZPosSetClick(TObject *Sender)
{
	SetPosition(edtBLZPos, "REAR_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLZPosMoveClick(TObject *Sender)
{
	HWEngine->Move["REAR_LEFT_PROBER"] = StrToFloat(edtBLZPos->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLIndexSetClick(TObject *Sender)
{
	SetPosition(edtBLIndex, "STAGE_INDEX");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLThetaSetClick(TObject *Sender)
{
    SetPosition(edtBLTheta, "STAGE_THETA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLIndexMoveClick(TObject *Sender)
{
	String code = "";

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to move Index Motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	JobDataList->Variable["MoveIndexMotor"]["NewPos"] = edtBLIndex->Text;
	JobDataList->Start("MoveIndexMotor");

}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLThetaMoveClick(TObject *Sender)
{
	String code = "";

	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	// Kevin add : to check Probe Pin position Safty
	if( AutoStage->CheckSaftyToMoveHead() == false )
	{
		MessageDlg("Probe pin position is lower than Separate position", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to move Stage Theta Motor?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	float newThetaPos  = StrToFloatDef(edtBLTheta->Text,0);
    HWEngine->Move["STAGE_THETA"] = newThetaPos;

}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLPPosMoveClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

    float BLX = StrToFloatDef(edtBLPPosX->Text,0);
    float BLY = StrToFloatDef(edtBLPPosY->Text,0);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(BLX);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(BLY);
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","Move to Back Light Position");
}
//---------------------------------------------------------------------------


void __fastcall TfrmPosData::btnBLSPosMove_LClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	float BLX = StrToFloatDef(edtBLSPosX_L->Text,0);
	float BLY = StrToFloatDef(edtBLSPosY_L->Text,0);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(BLX);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(BLY);
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","Move to Back Light Sensor Position");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnD3298FZPosSetClick(TObject *Sender)
{
	SetPosition(edtD3298FZPos, "REAR_LEFT_CAMERA");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnD3298FZPosMoveClick(TObject *Sender)
{
	HWEngine->Move["REAR_LEFT_CAMERA"] = StrToFloat(edtD3298FZPos->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLOffsetMoveClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	float BLX = HWEngine->ReadLP["REAR_LEFT_HEAD"] - StrToFloatDef(edtBLOffsetX_L->Text,0);
	float BLY = HWEngine->ReadLP["REAR_GANTRY"]   - StrToFloatDef(edtBLOffsetY_L->Text,0);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = FloatToStr(BLX);
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = FloatToStr(BLY);
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","BL Offset moving finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnFGMoveNClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = StrToFloat(edtFGNegative->Text);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnFGMovePClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = StrToFloat(edtFGPositive->Text);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "NONE";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnRGMoveNClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;


	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = StrToFloat(edtRGNegative->Text);

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnRGMovePClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "NONE";
	JobDataList->Variable["MoveLinearAll"]["RG"] = StrToFloat(edtRGPositive->Text);

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnMoveToAvoidLUClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int ret = MessageDlg("Do you want to move linear motors to loading/unloading position?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID2";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID2";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID2";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID2";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID2";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID2";

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------
// JJangse 2018.05.25 : PM Position Move Function
void TfrmPosData::SavePMPos()
{
	PosData->SetAttribute("DATASECTION|PM_POS", "Front", "Left", edt_PMPosFLX->Text)   ;
	PosData->SetAttribute("DATASECTION|PM_POS", "Front", "Right", edt_PMPosFRX->Text)   ;
	PosData->SetAttribute("DATASECTION|PM_POS", "Front", "Gantry", edt_PMPosFrontY->Text)   ;

	PosData->SetAttribute("DATASECTION|PM_POS", "Rear", "Left", edt_PMPosRLX->Text)   ;
	PosData->SetAttribute("DATASECTION|PM_POS", "Rear", "Right", edt_PMPosRRX->Text)   ;
	PosData->SetAttribute("DATASECTION|PM_POS", "Rear", "Gantry", edt_PMPosRearY->Text)   ;
}
//---------------------------------------------------------------------------
// JJangse 2018.05.25 : PM Position Move Function
void TfrmPosData::LoadPMPos()
{
	edt_PMPosFLX->Text		= PosData->GetAttribute("DATASECTION|PM_POS","Front", "Left");
	edt_PMPosFRX->Text		= PosData->GetAttribute("DATASECTION|PM_POS","Front", "Right");
	edt_PMPosFrontY->Text	= PosData->GetAttribute("DATASECTION|PM_POS","Front", "Gantry");

	edt_PMPosRLX->Text		= PosData->GetAttribute("DATASECTION|PM_POS","Rear" , "Left");
	edt_PMPosRRX->Text		= PosData->GetAttribute("DATASECTION|PM_POS","Rear" , "Right");
	edt_PMPosRearY->Text	= PosData->GetAttribute("DATASECTION|PM_POS","Rear" , "Gantry");
}
//---------------------------------------------------------------------------
void TfrmPosData::SaveETC()
{
	PosData->Value["ETC"]["HeadAirBlow"]["Value"] = chkContactAirBlow->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Align Head Compensation"]["Value"] = chkAlignCompensation->Checked ? "TRUE" : "FALSE";

	if( rgrpGlassAlignType->ItemIndex == 0 )
		PosData->Value["ETC"]["Glass Align Type"]["Value"] = "TWO_HEAD";
	else
		PosData->Value["ETC"]["Glass Align Type"]["Value"] = "ONE_HEAD";

	// 180511 added by james
	// Kevin add 2016.02.17 : Glass Crack Check Enabled option after pre-align
//	PosData->Value["ETC"]["Glass Crack Check"]["Value"] 	= cboxGlassCheck->Checked ? "TRUE" : "FALSE";

	PosData->Value["ETC"]["Glass Crack Check 1"]["Value"] 	= cboxGlassCheck1->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 2"]["Value"] 	= cboxGlassCheck2->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 3"]["Value"] 	= cboxGlassCheck3->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 4"]["Value"] 	= cboxGlassCheck4->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 5"]["Value"] 	= cboxGlassCheck5->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 6"]["Value"] 	= cboxGlassCheck6->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 7"]["Value"] 	= cboxGlassCheck7->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 8"]["Value"] 	= cboxGlassCheck8->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 9"]["Value"] 	= cboxGlassCheck9->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 10"]["Value"] 	= cboxGlassCheck10->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 11"]["Value"] 	= cboxGlassCheck11->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["Glass Crack Check 12"]["Value"] 	= cboxGlassCheck12->Checked ? "TRUE" : "FALSE";

	PosData->Value["ETC"]["Glass Crack Check Lift Down"]["Value"] 	= chkAfterLiftDownCheck->Checked ? "TRUE" : "FALSE";
	//

	// 180506 fixed by JJangse
	PosData->Value["ETC"]["FTP Used"]["Value"] 			= cboxFTPUsed->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["FTP Alarm Skip"]["Value"]	= cboxFtpAlmSkip->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["PIN ADJUST Used"]["Value"] 	= cboxPinAdjustUsed->Checked ? "TRUE" : "FALSE";

	// JJangse 2018.05.22 : VIS,CAD,VAC Alarm Skip
	PosData->Value["ETC"]["VISAlarmSkip"]["Value"] = cboxVISAlarmSkip->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["VACAlarmSkip"]["Value"] = cboxVACAlarmSkip->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["CDAAlarmSkip"]["Value"] = cboxCDAAlarmSkip->Checked ? "TRUE" : "FALSE";
	//---------------------------------------------

	// JJangse 2018.06.21 : Ionizer Alarm Skip
	PosData->Value["ETC"]["IONAlarmSkip"]["Value"] = cboxIONAlarmSkip->Checked ? "TRUE" : "FALSE";

	// 181227
	PosData->Value["ETC"]["HeadPinAirBlow"]["Value"] = cboxHeadPinAirBlow->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["HeadPinAirBlowRepCnt"]["Value"]  = edHeadPinAirBlowRepCnt->Text.c_str();
	PosData->Value["ETC"]["HeadPinAirBlowGlsCnt"]["Value"]  = edHeadPinAirBlowGlsCnt->Text.c_str();
	PosData->Value["ETC"]["HeadPinAirBlowRunTime"]["Value"] = edtHeadPinBlowRunTime->Text.c_str();

	//jeonjaehoon 20200229 : BL/TS Used option
	PosData->Value["ETC"]["BLTS Used"]["Value"] 			= cboxBLTSUsed->Checked ? "TRUE" : "FALSE";

	PosData->Value["ETC"]["IONRunTime"]["Value"]  = edtIonRunTime->Text;
	PosData->Value["ETC"]["IONOverTime"]["Value"] = edtIonOverTime->Text;

	//HEEHO : 20201229 : CONVERT OFFSET
	PosData->Value["ETC"]["CONVERT_OFFSET"]["X"]  = edtConvertOffsetX->Text;
	PosData->Value["ETC"]["CONVERT_OFFSET"]["Y"]  = edtConvertOffsetY->Text;

	PosData->Value["ETC"]["MEA_RETRY_COUNT"]["Value"]  = edtMeaRetryCount->Text;

	PosData->Value["ETC"]["IMG_SAVE_G"]["Value"]  = chkImgSaveG_Use->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["IMG_SAVE_B"]["Value"]  = chkImgSaveB_Use->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["IMG_SAVE_C"]["Value"]  = chkImgSaveC_Use->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["IMG_SAVE_S"]["Value"]  = chkImgSaveS_Use->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["IMG_SAVE_P"]["Value"]  = chkImgSaveP_Use->Checked ? "TRUE" : "FALSE";

	//HEEHO : 20210507 : TESTER FDC
	PosData->Value["ETC"]["TesterFDC"]["Value"] = cboxTesterFDC->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["TesterFDCGlsCnt"]["Value"] = edTesterFDCGlsCnt->Text.c_str();

	// Shinsw 20240807 : Tester Communication Type add
	PosData->Value["ETC"]["TesterType"]["Value"] = IntToStr(rgrpTesterCommType->ItemIndex);

	// Shinsw 20250903 : EFU On/Off Option add.
	if( rgrpEFUOption->ItemIndex == 0 ) PosData->Value["ETC"]["EFUOption"]["Value"] = "ALWAYS";
	else                                PosData->Value["ETC"]["EFUOption"]["Value"] = "ONOFF";

	//HEEHO : 20211102 : PIN BLOB
	PosData->Value["ETC"]["BLOB_USE"]["Value"] = cboxPinBlobUse->Checked ? "TRUE" : "FALSE";
	PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] = cboxPinCorrectionUse->Checked ? "TRUE" : "FALSE";

	PosData->Value["ETC"]["BLOB_CONTACT_COUNT"]["Value"] = edtPinBlobCount->Text.c_str();
	PosData->Value["ETC"]["BLOB_RESULT_PATH"]["Value"] = edtPinBlobPath->Text.c_str();

	PosData->Value["ETC"]["BLOB_CX_OFFSET_FRONT"]["Value"] = edtPinBlobCXOffset_Front->Text.c_str();
	PosData->Value["ETC"]["BLOB_CY_OFFSET_FRONT"]["Value"] = edtPinBlobCYOffset_Front->Text.c_str();
	PosData->Value["ETC"]["BLOB_CX_OFFSET_REAR"]["Value"] = edtPinBlobCXOffset_Rear->Text.c_str();
	PosData->Value["ETC"]["BLOB_CY_OFFSET_REAR"]["Value"] = edtPinBlobCYOffset_Rear->Text.c_str();


	//jeonjaehoon 20220309 : D-Coll fail add
	PosData->Value["ETC"]["DcollFailHeavyAlarm"]["Value"] = chkDCollFailHeavyAlarm->Checked ? "TRUE" : "FALSE";
}
//---------------------------------------------------------------------------

void TfrmPosData::LoadETC()
{
	if( PosData->Value["ETC"]["HeadAirBlow"]["Value"] == "TRUE" )
		chkContactAirBlow->Checked = true;
	else
		chkContactAirBlow->Checked = false;

	if( PosData->Value["ETC"]["Glass Align Head Compensation"]["Value"] == "TRUE" )
		chkAlignCompensation->Checked = true;
	else
		chkAlignCompensation->Checked = false;

	if( PosData->Value["ETC"]["Glass Align Type"]["Value"] == "TWO_HEAD" )
		rgrpGlassAlignType->ItemIndex = 0;
	else
		rgrpGlassAlignType->ItemIndex = 1;


	// 180511 added by james
	// Kevin add 2016.02.17 : Glass Crack Check Enabled option after pre-align
//	if( PosData->Value["ETC"]["Glass Crack Check"]["Value"] == "TRUE" )
//		cboxGlassCheck->Checked = true;
//	else
//		cboxGlassCheck->Checked = false;

	cboxGlassCheck1->Checked = PosData->Value["ETC"]["Glass Crack Check 1"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck2->Checked = PosData->Value["ETC"]["Glass Crack Check 2"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck3->Checked = PosData->Value["ETC"]["Glass Crack Check 3"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck4->Checked = PosData->Value["ETC"]["Glass Crack Check 4"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck5->Checked = PosData->Value["ETC"]["Glass Crack Check 5"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck6->Checked = PosData->Value["ETC"]["Glass Crack Check 6"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck7->Checked = PosData->Value["ETC"]["Glass Crack Check 7"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck8->Checked = PosData->Value["ETC"]["Glass Crack Check 8"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck9->Checked = PosData->Value["ETC"]["Glass Crack Check 9"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck10->Checked = PosData->Value["ETC"]["Glass Crack Check 10"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck11->Checked = PosData->Value["ETC"]["Glass Crack Check 11"]["Value"] == "TRUE" ? true : false;
	cboxGlassCheck12->Checked = PosData->Value["ETC"]["Glass Crack Check 12"]["Value"] == "TRUE" ? true : false;

	chkAfterLiftDownCheck->Checked = PosData->Value["ETC"]["Glass Crack Check Lift Down"]["Value"] 	== "TRUE" ? true : false;
	//

	// 180506 fixed by JJangse
	if( PosData->Value["ETC"]["FTP Used"]["Value"] == "TRUE" )			cboxFTPUsed->Checked 		= true;
	else                                                                cboxFTPUsed->Checked 		= false;

	if( PosData->Value["ETC"]["FTP Alarm Skip"]["Value"] == "TRUE" )	cboxFtpAlmSkip->Checked		= true;
	else																cboxFtpAlmSkip->Checked		= false;

	if( PosData->Value["ETC"]["PIN ADJUST Used"]["Value"] == "TRUE" )	cboxPinAdjustUsed->Checked 	= true;
	else                                                             	cboxPinAdjustUsed->Checked 	= false;

	// JJangse 2018.05.22 : VIS,CAD,VAC Alarm Skip
	if( PosData->Value["ETC"]["VISAlarmSkip"]["Value"] == "TRUE" )      cboxVISAlarmSkip->Checked 	= true;
	else                                                                cboxVISAlarmSkip->Checked 	= false;

	if( PosData->Value["ETC"]["VACAlarmSkip"]["Value"] == "TRUE" )      cboxVACAlarmSkip->Checked 	= true;
	else                                                                cboxVACAlarmSkip->Checked 	= false;

	if( PosData->Value["ETC"]["CDAAlarmSkip"]["Value"] == "TRUE" )      cboxCDAAlarmSkip->Checked 	= true;
	else                                                                cboxCDAAlarmSkip->Checked 	= false;
	//---------------------------------------------

	// JJangse 2018.06.21 : Ionizer Alarm Skip
	if( PosData->Value["ETC"]["IONAlarmSkip"]["Value"] == "TRUE" )      cboxIONAlarmSkip->Checked 	= true;
	else                                                                cboxIONAlarmSkip->Checked 	= false;

	// 181227
	if( PosData->Value["ETC"]["HeadPinAirBlow"]["Value"] == "TRUE" )	cboxHeadPinAirBlow->Checked = true;
	else																cboxHeadPinAirBlow->Checked = false;
	edHeadPinAirBlowRepCnt->Text	= PosData->Value["ETC"]["HeadPinAirBlowRepCnt"]["Value"];
	edHeadPinAirBlowGlsCnt->Text	= PosData->Value["ETC"]["HeadPinAirBlowGlsCnt"]["Value"];
	edtHeadPinBlowRunTime->Text		= PosData->Value["ETC"]["HeadPinAirBlowRunTime"]["Value"];

	//jeonjaehoon 20200229 : BL/TS Used option
	if( PosData->Value["ETC"]["BLTS Used"]["Value"] == "TRUE" )			cboxBLTSUsed->Checked 		= true;
	else                                                                cboxBLTSUsed->Checked 		= false;

	edtIonRunTime->Text = PosData->Value["ETC"]["IONRunTime"]["Value"] ;
	edtIonOverTime->Text = PosData->Value["ETC"]["IONOverTime"]["Value"];


	//HEEHO : 20201229 : CONVERT OFFSET
	edtConvertOffsetX->Text = PosData->Value["ETC"]["CONVERT_OFFSET"]["X"];
	edtConvertOffsetY->Text	= PosData->Value["ETC"]["CONVERT_OFFSET"]["Y"];

	edtMeaRetryCount->Text = PosData->Value["ETC"]["MEA_RETRY_COUNT"]["Value"];

	if( PosData->Value["ETC"]["IMG_SAVE_G"]["Value"] == "TRUE" )		chkImgSaveG_Use->Checked 		= true;
	else                                                                chkImgSaveG_Use->Checked 		= false;
	if( PosData->Value["ETC"]["IMG_SAVE_B"]["Value"] == "TRUE" )		chkImgSaveB_Use->Checked 		= true;
	else                                                                chkImgSaveB_Use->Checked 		= false;
	if( PosData->Value["ETC"]["IMG_SAVE_C"]["Value"] == "TRUE" )		chkImgSaveC_Use->Checked 		= true;
	else                                                                chkImgSaveC_Use->Checked 		= false;
	if( PosData->Value["ETC"]["IMG_SAVE_S"]["Value"] == "TRUE" )		chkImgSaveS_Use->Checked 		= true;
	else                                                                chkImgSaveS_Use->Checked 		= false;
	if( PosData->Value["ETC"]["IMG_SAVE_P"]["Value"] == "TRUE" )		chkImgSaveP_Use->Checked 		= true;
	else                                                                chkImgSaveP_Use->Checked 		= false;

	//HEEHO : 20210507 : TESTER FDC
	if( PosData->Value["ETC"]["TesterFDC"]["Value"] == "TRUE" )	cboxTesterFDC->Checked = true;
	else														cboxTesterFDC->Checked = false;
	edTesterFDCGlsCnt->Text	= PosData->Value["ETC"]["TesterFDCGlsCnt"]["Value"];

	// Shinsw 20240807 : Tester Communication Type add
	if( PosData->Value["ETC"]["TesterType"]["Value"] == "0" ) rgrpTesterCommType->ItemIndex = 0;
	else                                                      rgrpTesterCommType->ItemIndex = 1;

	// Shinsw 20250903 : EFU On/Off Option add.
	if( PosData->Value["ETC"]["EFUOption"]["Value"] == "ALWAYS" ) rgrpEFUOption->ItemIndex = 0;
	else                                                          rgrpEFUOption->ItemIndex = 1;

	//HEEHO : 20211102 : PIN BLOB
	if( PosData->Value["ETC"]["BLOB_USE"]["Value"] == "TRUE" )	cboxPinBlobUse->Checked = true;
	else														cboxPinBlobUse->Checked = false;

	if( PosData->Value["ETC"]["PROBE_CORRECTION"]["Value"] == "TRUE" )	cboxPinCorrectionUse->Checked = true;
	else																cboxPinCorrectionUse->Checked = false;


	edtPinBlobCount->Text	= PosData->Value["ETC"]["BLOB_CONTACT_COUNT"]["Value"];
	edtPinBlobPath->Text	= PosData->Value["ETC"]["BLOB_RESULT_PATH"]["Value"];

	edtPinBlobCXOffset_Front->Text	= PosData->Value["ETC"]["BLOB_CX_OFFSET_FRONT"]["Value"];
	edtPinBlobCYOffset_Front->Text	= PosData->Value["ETC"]["BLOB_CY_OFFSET_FRONT"]["Value"];
	edtPinBlobCXOffset_Rear->Text	= PosData->Value["ETC"]["BLOB_CX_OFFSET_REAR"]["Value"];
	edtPinBlobCYOffset_Rear->Text	= PosData->Value["ETC"]["BLOB_CY_OFFSET_REAR"]["Value"];

	//jeonjaehoon 20220309 : D-Coll fail add
	if( PosData->Value["ETC"]["DcollFailHeavyAlarm"]["Value"] == "TRUE" ) chkDCollFailHeavyAlarm->Checked = true;
	else                                                                  chkDCollFailHeavyAlarm->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLSPosSet_RClick(TObject *Sender)
{
	//jeonjaehoon 20200128 : BL Measure Head Change modify
//	SetPosition(edtBLSPosX_R, "REAR_RIGHT_HEAD");
//	SetPosition(edtBLSPosY_R, "REAR_GANTRY");
//
//	EtcData->SetDefaultPath = "DATASECTION|NAVI";
//	float fOffsetX = StrToFloat(EtcData->Value["RROFFSET"]["X"]);
//	float fOffsetY = StrToFloat(edtBLSPosY_L->Text) - StrToFloat(edtBLSPosY_R->Text);
//
//	edtBLOffsetX_R->Text = FormatFloat("0.0", StrToFloatDef(edtBLPPosX->Text,0) - StrToFloatDef(edtBLSPosX_R->Text,0) + fOffsetX);
//	edtBLOffsetY_R->Text = FormatFloat("0.0", StrToFloatDef(edtBLPPosY->Text,0) - StrToFloatDef(edtBLSPosY_R->Text,0) + fOffsetY);

	SetPosition(edtBLSPosX_R, "FRONT_RIGHT_HEAD");
	SetPosition(edtBLSPosY_R, "FRONT_GANTRY");

	edtBLOffsetX_R->Text = FormatFloat("0.0", StrToFloatDef(edtBLPPosX_R->Text,0) - StrToFloatDef(edtBLSPosX_R->Text,0));
	edtBLOffsetY_R->Text = FormatFloat("0.0", StrToFloatDef(edtBLPPosY_R->Text,0) - StrToFloatDef(edtBLSPosY_R->Text,0));
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnBLSPosMove_RClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	float BLX = StrToFloatDef(edtBLSPosX_R->Text,0);
	float BLY = StrToFloatDef(edtBLSPosY_R->Text,0);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(BLX);
	JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(BLY);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","Move to Back Light Sensor Position");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::Button1Click(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

//	float BLX = HWEngine->ReadLP["REAR_RIGHT_HEAD"] - StrToFloatDef(edtBLOffsetX_R->Text,0);
//	float BLY = HWEngine->ReadLP["REAR_GANTRY"]   - StrToFloatDef(edtBLOffsetY_R->Text,0);

	float BLX = HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - StrToFloatDef(edtBLOffsetX_R->Text,0);
	float BLY = HWEngine->ReadLP["FRONT_GANTRY"]   - StrToFloatDef(edtBLOffsetY_R->Text,0);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(BLX);
	JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(BLY);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","BL Offset moving finished");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLFRCOffsetClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int ret = MessageDlg("Do you want to set?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;

	edtFLFROffset->Text = FormatFloat("#################.#", HWEngine->ReadLP["FRONT_RIGHT_HEAD"] - HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLRROffsetClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	int ret = MessageDlg("Do you want to set?",
						 mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);

	if (ret != mrYes) return;
	edtRLRROffset->Text = FormatFloat("#################.#", HWEngine->ReadLP["REAR_RIGHT_HEAD"]
									  - HWEngine->ReadLP["REAR_LEFT_HEAD"]);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// JJangse 2018.02.28 : Probe Positive Limit
void __fastcall TfrmPosData::sbtn_FLPRB_PLimitSetClick(TObject *Sender)
{
	SetPosition(edt_FLPRB_PLimit, "FRONT_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtn_FRPRB_PLimitSetClick(TObject *Sender)
{
	SetPosition(edt_FRPRB_PLimit, "FRONT_RIGHT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtn_RLPRB_PLimitSetClick(TObject *Sender)
{
	SetPosition(edt_RLPRB_PLimit, "REAR_LEFT_PROBER");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtn_RRPRB_PLimitSetClick(TObject *Sender)
{
	SetPosition(edt_RRPRB_PLimit, "REAR_RIGHT_PROBER");
}
//---------------------------------------------------------------------------
// JJangse 2018.05.25 : PM Position Move Function
void __fastcall TfrmPosData::sbtnPMPosSetClick(TObject *Sender)
{
//	SetPosition(edt_PMPosFLX, 		"FRONT_LEFT_HEAD");
//	SetPosition(edt_PMPosFRX, 		"FRONT_RIGHT_HEAD");
//	SetPosition(edt_PMPosFrontY, 	"FRONT_GANTRY");
//
//	SetPosition(edt_PMPosRLX, 		"REAR_LEFT_HEAD");
//	SetPosition(edt_PMPosRRX, 		"REAR_RIGHT_HEAD");
//	SetPosition(edt_PMPosRearY, 	"REAR_GANTRY");

	edt_PMPosFLX->Text 		= FormatFloat("0.0000", HWEngine->ReadLP["FRONT_LEFT_HEAD"]);
	edt_PMPosFRX->Text 		= FormatFloat("0.0000", HWEngine->ReadLP["FRONT_RIGHT_HEAD"]);
	edt_PMPosFrontY->Text 	= FormatFloat("0.0000", HWEngine->ReadLP["FRONT_GANTRY"]);

	edt_PMPosRLX->Text 		= FormatFloat("0.0000", HWEngine->ReadLP["REAR_LEFT_HEAD"]);
	edt_PMPosRRX->Text 		= FormatFloat("0.0000", HWEngine->ReadLP["REAR_RIGHT_HEAD"]);
	edt_PMPosRearY->Text 	= FormatFloat("0.0000", HWEngine->ReadLP["REAR_GANTRY"]);

}
//---------------------------------------------------------------------------
// JJangse 2018.05.25 : PM Position Move Function
void __fastcall TfrmPosData::sbtnPMPosMoveClick(TObject *Sender)
{
	String code = "";

	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;

	}

	if( AutoStage->CheckRobotArmIn(code) == true )
	{
		MessageDlg(" Check Robot Arm Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckLiftDown(code) == false )
	{
		MessageDlg("Check Lift Pin Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoStage->CheckClampDown(code) == false ||
		AutoStage->CheckGuidePull(code) == false || AutoStage->CheckAlignPull(code) == false )
	{
		MessageDlg(" Clamp Up Error!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	if( JobDataList->GetState("MoveLinearAll") == jbsRun )
	{
		MessageDlg("Linear motor is moving.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	JobDataList->Variable["MoveLinearAll"]["FL"] = StrToFloat(edt_PMPosFLX->Text);
	JobDataList->Variable["MoveLinearAll"]["FR"] = StrToFloat(edt_PMPosFRX->Text);
	JobDataList->Variable["MoveLinearAll"]["FG"] = StrToFloat(edt_PMPosFrontY->Text);
	JobDataList->Variable["MoveLinearAll"]["RL"] = StrToFloat(edt_PMPosRLX->Text);
	JobDataList->Variable["MoveLinearAll"]["RR"] = StrToFloat(edt_PMPosRRX->Text);
	JobDataList->Variable["MoveLinearAll"]["RG"] = StrToFloat(edt_PMPosRearY->Text);

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnHeadPinAirBlowOnClick(TObject *Sender)
{
//	if( HWEngine->IOExist["FL_HEATING_SOL"] == true )	HWEngine->OnOff["FL_HEATING_SOL"] = ioOn;
//	if( HWEngine->IOExist["FR_HEATING_SOL"] == true )	HWEngine->OnOff["FR_HEATING_SOL"] = ioOn;
//	if( HWEngine->IOExist["RL_HEATING_SOL"] == true )	HWEngine->OnOff["RL_HEATING_SOL"] = ioOn;
//	if( HWEngine->IOExist["RR_HEATING_SOL"] == true )	HWEngine->OnOff["RR_HEATING_SOL"] = ioOn;

	if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"] = ioOn;
	if( HWEngine->IOExist["HEAD_AIR_BLOW_1"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_1"] = ioOn;
	if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOn;

	if( HWEngine->IOExist["FRONT_PIN_BLOW"] == true )	HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOn;
	if( HWEngine->IOExist["REAR_PIN_BLOW"] == true )	HWEngine->OnOff["REAR_PIN_BLOW"] = ioOn;
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnHeadPinAirBlowOffClick(TObject *Sender)
{
//	if( HWEngine->IOExist["FL_HEATING_SOL"] == true )	HWEngine->OnOff["FL_HEATING_SOL"]  = ioOff;
//	if( HWEngine->IOExist["FR_HEATING_SOL"] == true )	HWEngine->OnOff["FR_HEATING_SOL"]  = ioOff;
//	if( HWEngine->IOExist["RL_HEATING_SOL"] == true )	HWEngine->OnOff["RL_HEATING_SOL"]  = ioOff;
//	if( HWEngine->IOExist["RR_HEATING_SOL"] == true )	HWEngine->OnOff["RR_HEATING_SOL"]  = ioOff;

	if( HWEngine->IOExist["HEAD_AIR_BLOW"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW"]   = ioOff;
	if( HWEngine->IOExist["HEAD_AIR_BLOW_1"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_1"] = ioOff;
	if( HWEngine->IOExist["HEAD_AIR_BLOW_2"] == true )	HWEngine->OnOff["HEAD_AIR_BLOW_2"] = ioOff;

	if( HWEngine->IOExist["FRONT_PIN_BLOW"] == true )	HWEngine->OnOff["FRONT_PIN_BLOW"] = ioOff;
	if( HWEngine->IOExist["REAR_PIN_BLOW"] == true )	HWEngine->OnOff["REAR_PIN_BLOW"] = ioOff;
}
//---------------------------------------------------------------------------
//jeonjaehoon 20200128 : BL Measure Head Change modify
void __fastcall TfrmPosData::btnBLPPosSet_RClick(TObject *Sender)
{
	SetPosition(edtBLPPosX_R, "FRONT_RIGHT_HEAD");
	SetPosition(edtBLPPosY_R, "FRONT_GANTRY");
}
//---------------------------------------------------------------------------
//jeonjaehoon 20200128 : BL Measure Head Change modify
void __fastcall TfrmPosData::btnBLPPosMove_RClick(TObject *Sender)
{
	if( RunData->RunData["RUN"]["MODE"] == "AUTO" )
	{
		MessageDlg("Auto Mode Run.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	int Ret = MessageDlg("Do you want to move?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	float BLX = StrToFloatDef(edtBLPPosX_R->Text,0);
	float BLY = StrToFloatDef(edtBLPPosY_R->Text,0);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = FloatToStr(BLX);
	JobDataList->Variable["MoveLinearAll"]["FG"] = FloatToStr(BLY);
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";
	JobDataList->Start("MoveLinearAll");

	JobEndCheck->AddMsg("MoveLinearAll","Move to Back Light Position");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinPReadyClick(TObject *Sender)
{
	SetPosition(edtFLPinPReady, "FRONT_LEFT_PUSHPULL");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinPReadyMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	String Code = "";
	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Probe Card Contact.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Probe Card Limit Check.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_LEFT_PUSHPULL"] = StrToFloat(edtFLPinPReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinPReadyMoveClick(TObject *Sender)
{
		// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String Code = "";
	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Probe Card Contact.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Probe Card Limit Check.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	HWEngine->Move["REAR_LEFT_PUSHPULL"] = StrToFloat(edtRLPinPReady->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinPReadyClick(TObject *Sender)
{
	SetPosition(edtRLPinPReady, "REAR_LEFT_PUSHPULL");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinPAvoidClick(TObject *Sender)
{
	SetPosition(edtFLPinPAvoid, "FRONT_LEFT_PUSHPULL");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFLPinPAvoidMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String Code = "";
	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Probe Card Contact.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Probe Card Limit Check.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	HWEngine->Move["FRONT_LEFT_PUSHPULL"] = StrToFloat(edtFLPinPAvoid->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinPAvoidClick(TObject *Sender)
{
	SetPosition(edtFRPinPAvoid, "FRONT_RIGHT_PUSHPULL");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinPAvoidClick(TObject *Sender)
{
	SetPosition(edtRLPinPAvoid, "REAR_LEFT_PUSHPULL");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinPAvoidClick(TObject *Sender)
{
	SetPosition(edtRRPinPAvoid, "REAR_RIGHT_PUSHPULL");
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnFRPinPAvoidMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String Code = "";
	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Probe Card Contact.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Probe Card Limit Check.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	HWEngine->Move["FRONT_RIGHT_PUSHPULL"] = StrToFloat(edtFRPinPAvoid->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRLPinPAvoidMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String Code = "";
	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Probe Card Contact.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Probe Card Limit Check.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	HWEngine->Move["REAR_LEFT_PUSHPULL"] = StrToFloat(edtRLPinPAvoid->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnRRPinPAvoidMoveClick(TObject *Sender)
{
	// 5/28/2014 실제 리니어 초기화 상태를 한번 더 체크
	if( AutoLinear->HomeCheck() == false )
	{
		MessageDlg("Not yet initialized(2).", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	String Code = "";
	if( AutoLinear->CheckProbeCardContact(Code) == true )
	{
		MessageDlg("Probe Card Contact.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if( AutoLinear->CheckProbeCardPLimit(Code) == true )
	{
		MessageDlg("Probe Card Limit Check.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	HWEngine->Move["REAR_RIGHT_PUSHPULL"] = StrToFloat(edtRRPinPAvoid->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnFLPinPosSetClick(TObject *Sender)
{
	float Pos = HWEngine->ReadLP["FRONT_LEFT_PROBER"];

	edtFLPinSeparate->Text = FormatFloat("0.0000", Pos - 2000 );
	edtFLPinCReady->Text = FormatFloat("0.0000", Pos - 1000 );
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnRLPinPosSetClick(TObject *Sender)
{
	float Pos = HWEngine->ReadLP["REAR_LEFT_PROBER"];

	edtRLPinSeparate->Text = FormatFloat("0.0000", Pos - 2000 );
	edtRLPinCReady->Text = FormatFloat("0.0000", Pos - 1000 );
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnFRPinPosSetClick(TObject *Sender)
{
	float Pos = HWEngine->ReadLP["FRONT_RIGHT_PROBER"];

	edtFRPinSeparate->Text = FormatFloat("0.0000", Pos - 2000 );
	edtFRPinCReady->Text = FormatFloat("0.0000", Pos - 1000 );
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::sbtnRRPinPosSetClick(TObject *Sender)
{
	float Pos = HWEngine->ReadLP["REAR_RIGHT_PROBER"];

	edtRRPinSeparate->Text = FormatFloat("0.0000", Pos - 2000 );
	edtRRPinCReady->Text = FormatFloat("0.0000", Pos - 1000 );
}
//---------------------------------------------------------------------------

void __fastcall TfrmPosData::btnPinOffsetInitClick(TObject *Sender)
{
	PinBlobMng->OffsetInit();
}
//---------------------------------------------------------------------------

