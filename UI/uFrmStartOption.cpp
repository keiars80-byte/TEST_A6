//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmStartOption.h"
#include "uXMLRunData.h"

#include "uHWCommon.h"
#include "uHWEngineObject.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmStartOption *FrmStartOption;
//---------------------------------------------------------------------------
__fastcall TFrmStartOption::TFrmStartOption(TComponent* Owner)
	: TForm(Owner)
{

}
//---------------------------------------------------------------------------

void __fastcall TFrmStartOption::btnStartClick(TObject *Sender)
{
	// Kevin add : IO Loading without IO RESET 2014.1.5
	HWCommon->IOReset        = !chkWithoutIOReset->Checked;
	HWCommon->Simulation     = chkSimulationMode->Checked;
	HWCommon->VisionPass     = chkVisionPass->Checked;
	HWCommon->GlassCheckPass = chkGlassCheckPass->Checked;
	HWCommon->FastSimulation = chkFastSimulation->Checked;
	HWCommon->CIMGlassSimulation = chkGlassSimulation->Checked;
	HWCommon->TesterPass     = chkTesterPass->Checked;

	if(chkGlassCheckPass->Checked)
	{
		HWCommon->GlassPassType      = rdgGlassPassType->ItemIndex;
	}

	Close();
}
//---------------------------------------------------------------------------

void __fastcall TFrmStartOption::FormShow(TObject *Sender)
{
	chkWithoutIOReset->Checked       = !HWCommon->IOReset;
	chkSimulationMode->Checked       = HWCommon->Simulation;
	chkVisionPass->Checked           = HWCommon->VisionPass;
	chkGlassCheckPass->Checked       = HWCommon->GlassCheckPass;
	chkFastSimulation->Checked       = HWCommon->FastSimulation;
	chkGlassSimulation->Checked      = HWCommon->CIMGlassSimulation;
	chkTesterPass->Checked			 = HWCommon->TesterPass;
	rdgGlassPassType->ItemIndex      = HWCommon->GlassPassType;
}
//---------------------------------------------------------------------------

void __fastcall TFrmStartOption::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	FrmStartOption = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TFrmStartOption::chkFastSimulationClick(TObject *Sender)
{
	TCheckBox* tmp = (TCheckBox*) Sender;
	if( tmp->Checked ) chkSimulationMode->Checked = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmStartOption::chkSimulationModeClick(TObject *Sender)
{
	TCheckBox* tmp = (TCheckBox*) Sender;
	if( tmp->Checked ) chkWithoutIOReset->Checked = false;
	else               chkFastSimulation->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TFrmStartOption::chkGlassCheckPassClick(TObject *Sender)
{
	TCheckBox* tmp = (TCheckBox*) Sender;
	if( !tmp->Checked )
	{
		chkGlassSimulation->Checked = false;
		rdgGlassPassType->Enabled = false;
		rdgGlassPassType->ItemIndex = 0;
	}
	else
	{
        rdgGlassPassType->Enabled = true;
    }
}
//---------------------------------------------------------------------------

void __fastcall TFrmStartOption::chkGlassSimulationClick(TObject *Sender)
{
	TCheckBox* tmp = (TCheckBox*) Sender;
	if( !tmp->Checked ) chkGlassCheckPass->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TFrmStartOption::chkWithoutIOResetClick(TObject *Sender)
{
	TCheckBox* tmp = (TCheckBox*) Sender;
	if( tmp->Checked ) chkSimulationMode->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TFrmStartOption::chkTesterPassClick(TObject *Sender)
{
	TCheckBox* tmp = (TCheckBox*) Sender;
	if( tmp->Checked )    chkTesterPass->Checked = true;
}
//---------------------------------------------------------------------------


