//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFramePinMotor.h"

#include "uXMLSpeedData.h"
#include "uXMLPosData.h"

#include "uJobDataList.h"
#include "uHWEngineObject.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfmPinMotor *fmPinMotor;
//---------------------------------------------------------------------------
__fastcall TfmPinMotor::TfmPinMotor(TComponent* Owner)
	: TFrame(Owner)
{
	TipMotorName = "";
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::sbtnPinForwardMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	SetPinSpeed();

	if( TipMotorName == "FRONT_LEFT_PUSHPULL" ||
		TipMotorName == "FRONT_CENTER_PUSHPULL" ||
		TipMotorName == "FRONT_RIGHT_PUSHPULL" )
	{
		HWEngine->CMovePositive(TipMotorName);
	}
	else
	{
		HWEngine->CMoveNegative(TipMotorName);
	}
}
//---------------------------------------------------------------------------

void TfmPinMotor::SetPinSpeed()
{
	int nPos, nDiv, nMod;
	double dDiv;

	nPos = (tbarPinSpeed->Max - tbarPinSpeed->Position);// / Mag ;
	nDiv = nPos / 100;
    dDiv = (nPos % 100) * 0.01;
    dDiv = (nDiv + dDiv);
    if(dDiv <= 0)
    {
		dDiv = 0.01;
    }

	HWEngine->Speed[TipMotorName] = dDiv;
}

void __fastcall TfmPinMotor::sbtnPinSpeedClick(TObject *Sender)
{
    TButton *btn = (TButton *) Sender;
	if (btn->Caption == "L" )
    {
		btn->Caption = "M";
		float Speed = StrToFloat(SpeedData->Value ["HEAD"]["Prober Card Pin Middle"]["Value"])  ;
		tbarPinSpeed->Position = (tbarPinSpeed->Max - Speed * 100) ;
	}
	else if (btn->Caption == "M" )
	{
		btn->Caption = "H";
		float Speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin High"]["Value"]);
		tbarPinSpeed->Position = (tbarPinSpeed->Max - Speed * 100) ;
	}
	else if (btn->Caption == "H" )
	{
		btn->Caption = "L";
		float Speed = StrToFloat(SpeedData->Value["HEAD"]["Prober Card Pin Low"]["Value"]);
		tbarPinSpeed->Position = (tbarPinSpeed->Max - Speed * 100) ;
	}
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::sbtnPinForwardMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	HWEngine->Stop(TipMotorName);
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::sbtnPinBackwardMouseDown(TObject *Sender,
	  TMouseButton Button, TShiftState Shift, int X, int Y)
{
	SetPinSpeed();

	if( TipMotorName == "FRONT_LEFT_PUSHPULL" ||
	    TipMotorName == "FRONT_CENTER_PUSHPULL" ||
		TipMotorName == "FRONT_RIGHT_PUSHPULL" )
	{
		HWEngine->CMoveNegative(TipMotorName);
	}
	else
	{
		HWEngine->CMovePositive(TipMotorName);
	}
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::sbtnPinBackwardMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
	HWEngine->Stop(TipMotorName);
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::tbarPinSpeedChange(TObject *Sender)
{
    int nPos, nDiv, nMod;
    double dDiv;

	nPos = tbarPinSpeed->Max - tbarPinSpeed->Position;
    nDiv = nPos / 100;
    dDiv = (nPos % 100) * 0.01;
    dDiv = (nDiv + dDiv);
    if (dDiv <= 0)
    {
        dDiv = 0.01;
    }
	pnlPinSpeedValue->Caption     = FormatFloat("0.00", dDiv);
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::sbtnPinReadyClick(TObject *Sender)
{
    int Ret = MessageDlg("Do you want to execute?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
    if (Ret != mrYes) return;
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::sbtnPinUpStepClick(TObject *Sender)
{
	double Pos  = HWEngine->ReadLP[TipMotorName] +  StrToFloatDef(edtPinStep->Text, 0);

	SetPinSpeed();
	HWEngine->Move[TipMotorName] = Pos;
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::sbtnPinDownStepClick(TObject *Sender)
{
	double Pos  = HWEngine->ReadLP[TipMotorName] -  StrToFloatDef(edtPinStep->Text, 0);

	SetPinSpeed();
	HWEngine->Move[TipMotorName] = Pos;
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::bbtnPinStopClick(TObject *Sender)
{
	HWEngine->Stop(TipMotorName);
}
//---------------------------------------------------------------------------
void __fastcall TfmPinMotor::sbtnPinSaveClick(TObject *Sender)
{
	String path = "";
	path = "DATASECTION|";

	if( TipMotorName  == "FRONT_LEFT_PUSHPULL" )
	{
		path = path + "FRONT_LEFT_POS";
	}
	else if( TipMotorName  == "FRONT_CENTER_PUSHPULL" )
	{
		path = path + "FRONT_CENTER_POS";
	}
	else if( TipMotorName == "FRONT_RIGHT_PUSHPULL" )
	{
		path = path + "FRONT_RIGHT_POS";
	}
	else if( TipMotorName == "REAR_LEFT_PUSHPULL" )
	{
		path = path + "REAR_LEFT_POS";
	}
	else if( TipMotorName == "REAR_CENTER_PUSHPULL" )
	{
		path = path + "REAR_CENTER_POS";
	}
	else if( TipMotorName == "REAR_RIGHT_PUSHPULL" )
	{
    	path = path + "REAR_RIGHT_POS";
	}
	PosData->SetAttribute(path, "Prober pin position"      , "Value"   , FormatFloat("0.00", HWEngine->ReadLP[TipMotorName]));
	PosData->Save();
}
//---------------------------------------------------------------------------

void TfmPinMotor::LimitCheck()
{
	if (HWEngine->LimitOnPositive[TipMotorName] == true)
	{
		shpPinPLimit->Brush->Color = clLime;
	}
	else
	{
		shpPinPLimit->Brush->Color = clRed;
	}

	if (HWEngine->LimitOnNegative[TipMotorName] == true)
	{
		shpPinNLimit->Brush->Color = clLime;
	}
	else
	{
		shpPinNLimit->Brush->Color = clRed;
	}
}

void __fastcall TfmPinMotor::sbtnPinPosSetClick(TObject *Sender)
{
	edtPinPosSet->Text = FormatFloat("0.0", HWEngine->ReadLP[TipMotorName]);
}
//---------------------------------------------------------------------------

void __fastcall TfmPinMotor::sbtnPinMoveClick(TObject *Sender)
{
	HWEngine->Move[TipMotorName] = StrToFloatDef(edtPinPosSet->Text, 0);
}
//---------------------------------------------------------------------------

void TfmPinMotor::ViewPos()
{
	pnlPinPos->Caption = FormatFloat("0.0",HWEngine->ReadLP[TipMotorName]);
}

void TfmPinMotor::SetMotorName(String name)
{
	TipMotorName  = name;

	String msg = "";

	if     ( name == "FRONT_LEFT_PUSHPULL" ) msg = "Front Left";
	else if( name == "FRONT_CENTER_PUSHPULL" ) msg = "Front Center";
	else if( name == "FRONT_RIGHT_PUSHPULL"  ) msg = "Front Right";
	else if( name == "REAR_LEFT_PUSHPULL"  ) msg = "Rear Left";
	else if( name == "REAR_CENTER_PUSHPULL"  ) msg = "Rear Center";
	else if( name == "REAR_RIGHT_PUSHPULL"   ) msg = "Rear Right";

	pnlPinTitle->Caption = msg;
}
void __fastcall TfmPinMotor::SpeedButton1Click(TObject *Sender)
{
	JobDataList->Variable["MotorInit"]["MotorName"] = TipMotorName;
	JobDataList->Start("MotorInit");
}
//---------------------------------------------------------------------------

