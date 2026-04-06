//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmInitialize.h"

#include "uJobDataList.h"
#include "uHWEngineObject.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor
#include "uDMCIMComm.h"
//---------------------------------------------------------------------------

#pragma package(smart_init)
#pragma link "cgauges"
#pragma link "cgauges"
#pragma resource "*.dfm"
TfrmInitialize *frmInitialize;
//---------------------------------------------------------------------------
__fastcall TfrmInitialize::TfrmInitialize(TComponent* Owner)
    : TForm(Owner)
{

}
//---------------------------------------------------------------------------

void __fastcall TfrmInitialize::UI_EVENT(TMessage &msg)
{
	char   *str;
	str = (char *) msg.LParam ;

    cGaugeProgram->Progress = msg.WParam;
    labelProgress->Caption  = str;

    if (msg.WParam >= 200)
    {
        Close();
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmInitialize::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmInitialize = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmInitialize::sbtnInitStopClick(TObject *Sender)
{
	JobDataList->StopLevel(jbl10);

	HWEngine->Command("dis plc 0..31");
//	HWEngine->Command("$$$");
	HWEngine->AllStop();
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TfrmInitialize::sbtnInitStartClick(TObject *Sender)
{

	if (JobDataList->GetState("PowerOnInit") == jbsRun)
	{
		MessageDlg("Now, EMG recovery executing", mtCustom, TMsgDlgButtons() << mbOK, 0);
		return;

    }

	if (JobDataList->GetState("Initialize") == jbsRun)
	{
		MessageDlg("Initialize is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
        return;
	}
//	if( AutoStage-> )

	JobDataList->StopBelowLevel(jbl5);
	JobDataList->Start("Initialize");
}
//---------------------------------------------------------------------------

void __fastcall TfrmInitialize::FormShow(TObject *Sender)
{
	this->Top = 150;

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void __fastcall TfrmInitialize::FormCloseQuery(TObject *Sender, bool &CanClose)
{
	if (JobDataList->GetState("Initialize") == jbsRun)
	{
		CanClose = false;
		MessageDlg("Initialize is running.\nCannot close this window.", mtCustom, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	CanClose = true;
}
//---------------------------------------------------------------------------

