//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmMaintModeChange.h"

#include "uHWEngineObject.h"

#include "uAutoLinear.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmModeChange *frmModeChange;
//---------------------------------------------------------------------------
__fastcall TfrmModeChange::TfrmModeChange(TComponent* Owner)
	: TForm(Owner)
{
	Mode = 0;
}
//---------------------------------------------------------------------------
void __fastcall TfrmModeChange::tmrMonitorTimer(TObject *Sender)
{

	if( HWEngine->OnOff["AUTO_MODE"] == ioOn )
	{
		pnlMaintModeSwitchStatus->Caption = "Operation Mode";
		pnlMaintModeSwitchStatus->Color = clLime;

	}
	else
	{
		pnlMaintModeSwitchStatus->Caption = "Maitenance Mode";
		pnlMaintModeSwitchStatus->Color = clRed;
	}

	if( HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn )
	{
		pnlDoorInterlock->Caption = "Door Interlock Free";
		pnlDoorInterlock->Color = clLime;
	}
	else
	{
		pnlDoorInterlock->Caption = "Door Interlock On";
		pnlDoorInterlock->Color = clRed;
	}

//	if( Mode == 0 ) // auto mode
//	{
		TColor Cl = clLime;
		String Code;
		if (ColorOff == true ) Cl = clBtnFace;
		if (AutoLinear->CheckDoorOpen(Code) == false)
		{
			pnlAutoModeDoor->Color = Cl;
		}
		else
			pnlAutoModeDoor->Color = clBtnFace;

		if( HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOn )
		{
			pnlAutoDoorInterlock->Color = Cl;
		}
		else
			pnlAutoDoorInterlock->Color = clBtnFace;

		if( HWEngine->OnOff["AUTO_MODE"] == ioOff )
		{
			pnlAutoModeSwitch->Color = Cl;
		}
		else
			pnlAutoModeSwitch->Color = clBtnFace;

//		ColorOff = !ColorOff;
//	}
//	else    // maint mode
//	{

//		if (ColorOff == true ) Cl = clBtnFace;

		if (AutoLinear->CheckDoorOpen(Code) == true)
		{
			pnlMaintDoor->Color = Cl;
		}
		else
			pnlMaintDoor->Color = clBtnFace;


		if( HWEngine->OnOff["DOOR_LOCK_FREE"] == ioOff )
		{
			pnlMaintDoorInterlock->Color = Cl;
		}
		else
			pnlMaintDoorInterlock->Color = clBtnFace;

		if( HWEngine->OnOff["AUTO_MODE"] == ioOn )
		{
			pnlMaintModeSwitch->Color = Cl;
		}
		else
			pnlMaintModeSwitch->Color = clBtnFace;

		ColorOff = !ColorOff;

 //	}

}
//---------------------------------------------------------------------------
void __fastcall TfrmModeChange::FormShow(TObject *Sender)
{
	if( HWEngine->OnOff["AUTO_MODE"] == ioOn )
	{
		Mode = 1;
		PageControl1->ActivePageIndex = 0;
	}
	else
		PageControl1->ActivePageIndex = 1;

	tmrMonitor->Enabled = true;
}
//---------------------------------------------------------------------------
void __fastcall TfrmModeChange::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrMonitor->Enabled = false;
	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmModeChange::FormDestroy(TObject *Sender)
{
	frmModeChange = NULL;
}
//---------------------------------------------------------------------------
void __fastcall TfrmModeChange::btnLockClick(TObject *Sender)
{
	JobDataList->Start("DoorLockFreeOn");

}
//---------------------------------------------------------------------------
void __fastcall TfrmModeChange::btnModeChangeClick(TObject *Sender)
{
	JobDataList->Start("DoorLockFreeOff");
}
//---------------------------------------------------------------------------
