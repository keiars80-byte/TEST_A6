//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmPMCodeSelect.h"
#include "uFrmMain.h"
#include "uFrmPM_KR.h"
#include "uDMCIMComm.h"
#include "uCommon.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmPMCodeSelect *FrmPMCodeSelect;
//---------------------------------------------------------------------------
__fastcall TFrmPMCodeSelect::TFrmPMCodeSelect(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TFrmPMCodeSelect::btnOKClick(TObject *Sender)
{
	String sCode;
	switch( rgPMCode->ItemIndex )
	{
		case 0 :	sCode="0300";	break;
		case 1 :	sCode="1200";	break;
		case 2 :	sCode="1300";	break;
		case 3 :	sCode="1510";	break;
		case 4 :	sCode="1520";	break;
		case 5 :	sCode="4110";	break;
		case 6 :	sCode="4120";	break;
		case 7 :	sCode="3500";	break;
		case 8 :	sCode="0900";	break;

	}
	DMCIMComm->FireEvent("STATE_CHANGE_EVENT","3",sCode);

	if( frmPM_KR == NULL )
	{
		UserData.Name = "";
		UserData.Level= "";
		//DMCIMComm->FireEvent("USER_LOGIN","X","");

		frmPM_KR = new TfrmPM_KR(MainForm);
		frmPM_KR->Show();
	}

}
//---------------------------------------------------------------------------
void __fastcall TFrmPMCodeSelect::btnCancelClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------
void __fastcall TFrmPMCodeSelect::FormClose(TObject *Sender, TCloseAction &Action)

{
	FrmPMCodeSelect = NULL;
	Action = caFree;
}
//---------------------------------------------------------------------------

