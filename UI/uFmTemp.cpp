//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFmTemp.h"
#include "uTempHumiComm.h"
#include "uHWEngineObject.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFmTempHumi *FmTempHumi;
//---------------------------------------------------------------------------
__fastcall TFmTempHumi::TFmTempHumi(TComponent* Owner)
	: TFrame(Owner)
{
	Index = 0;
}
//---------------------------------------------------------------------------

void TFmTempHumi::Init(int Num)
{
	Index = Num;
	String NeosPos = "";

	switch( Num )
	{
		case 1 : NeosPos = " Elec "; break;
		case 2 : NeosPos = " IO ";       break;
		case 3 : NeosPos = " Driver ";   break;
		case 4 : NeosPos = " Rack ";     break;
	}

	pnlNum->Caption = NeosPos;

	tmrStatus->Enabled = true;
}

void __fastcall TFmTempHumi::tmrStatusTimer(TObject *Sender)
{
	tmrStatus->Enabled = false;

	pnlTemp->Caption 		= TempHumiComm[Index-1]->Get_Value("PV") + "   ";
	pnlHumidity->Caption 	= TempHumiComm[Index-1]->Get_Value("HUMIDITY")+ "   ";
	pnlT_WARN->Caption 		= TempHumiComm[Index-1]->Get_Value("WARNING");
	pnlT_ALARM->Caption 	= TempHumiComm[Index-1]->Get_Value("ALARM");
	pnlWARN_DVA->Caption 	= TempHumiComm[Index-1]->Get_Value("WARN_DVA");

	String IOName_1 = "SMOKE_TEMP_RUNNING_" + IntToStr(Index);
	String IOName_2 = "SMOKE_TEMP_SMOKE_ALARM_" + IntToStr(Index);
	String IOName_3 = "SMOKE_TEMP_TEMP_LIGHT_ALARM_" + IntToStr(Index);
	String IOName_4 = "SMOKE_TEMP_TEMP_HEAVY_ALARM_" + IntToStr(Index);

	if( HWEngine->OnOff[IOName_1] == ioOn )
	{
		pnlStatus->Caption = "Running";
		pnlStatus->Color = TColor(0xfe4f30);
	}
	if( HWEngine->OnOff[IOName_2] == ioOff )
	{
		pnlStatus->Caption = "Smoke Detect";
		pnlStatus->Color = clRed;
	}
	else if( HWEngine->OnOff[IOName_3] == ioOff )
	{
		pnlStatus->Caption = "Temp Warning";
		pnlStatus->Color = clYellow;
	}
	else if( HWEngine->OnOff[IOName_4] == ioOff )
	{
		pnlStatus->Caption = "Temp Alarm";
		pnlStatus->Color = clRed;
	}

    tmrStatus->Enabled = true;
}
//---------------------------------------------------------------------------
