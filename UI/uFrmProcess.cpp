//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmProcess.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmProcess *FrmProcess;
//---------------------------------------------------------------------------
__fastcall TFrmProcess::TFrmProcess(TComponent* Owner)
	: TForm(Owner)
{
	ProcData = NULL;
	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void TFrmProcess::Start(String sProcessName, _JobData* Data)
{
	mProcessName = sProcessName;
	ProcData = Data;
}
//---------------------------------------------------------------------------

void __fastcall TFrmProcess::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrView->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TFrmProcess::tmrViewTimer(TObject *Sender)
{
	if( ProcData == NULL ) return;
	tmrView->Enabled = false;

//	pbarRunningProcess->Name

	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------
