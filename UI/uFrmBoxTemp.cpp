//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmBoxTemp.h"
#include "uHCComm.h"
#include "uXMLEtcData.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmBoxTemp *frmBoxTemp;
//---------------------------------------------------------------------------
__fastcall TfrmBoxTemp::TfrmBoxTemp(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TfrmBoxTemp::FormShow(TObject *Sender)
{
	EtcData->SetDefaultPath = "DATASECTION|INTERLOCK";
	float Limit_temp = StrToFloatDef(EtcData->Value["BOX TEMP LIMIT"]["Value"],0);
	float stemp = StrToFloatDef(HCCOMM[4]->Get_Value("PV"),0) / 10;

	String msg = "위험! 전방박스 온도 이상 ! 현재온도 : " + FormatFloat("0.00",stemp) + " 'C" + "  설정온도 : " + FormatFloat("0.0",Limit_temp) + " 'C";

	pnlMsg->Caption = msg;
}
//---------------------------------------------------------------------------
void __fastcall TfrmBoxTemp::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmBoxTemp = NULL;
}
//---------------------------------------------------------------------------
