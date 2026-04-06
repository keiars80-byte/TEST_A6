//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ufrmEcsSimul.h"

#include "uXMLAlarmDataList.h"

#include "uDMCIMComm.h"
#include "uJobDataList.h"
#include "uHWEngineObject.h"

#include "uLanguageConvertor.h"  // Kevin add : Language convertor

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "TreeList"
#pragma link "TreeList"
#pragma link "TreeList"
#pragma resource "*.dfm"
TfrmECSSimul *frmECSSimul;
//---------------------------------------------------------------------------
__fastcall TfrmECSSimul::TfrmECSSimul(TComponent* Owner)
	: TForm(Owner)
{

}
//---------------------------------------------------------------------------

void __fastcall TfrmECSSimul::FormShow(TObject *Sender)
{
	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;

	ViewInit();

	rgrpEQPStatus->ItemIndex = CIM_STATE.EQPSTATE - 1;
}
//---------------------------------------------------------------------------

void TfrmECSSimul::ViewInit()
{
	treeEcsMsg->Items->Clear();

	TStringList* Lst = new TStringList;

	DMCIMComm->GetEventList(Lst);

	for( int i = 0; i < Lst->Count; i++ )
	{
		treeEcsMsg->Items->AddChild(NULL, Lst->Strings[i]);
	}
    Lst->Clear();
	delete Lst;
}
//---------------------------------------------------------------------------

void __fastcall TfrmECSSimul::treeEcsMsgChange(TObject *Sender, TTreeNode *Node)
{
	S_COMEvent* tmpEvent = DMCIMComm->FindEvent(Node->Text);

	if( tmpEvent == NULL ) return;

	edtName->Text = tmpEvent->EventName;
	edtTime->Text = FormatDateTime("hh:nn:ss:zzz", tmpEvent->Time);
	edtData1->Text = tmpEvent->Data1;
	edtData2->Text = tmpEvent->Data2;
}
//---------------------------------------------------------------------------

void __fastcall TfrmECSSimul::btnSendClick(TObject *Sender)
{
	DMCIMComm->FireEvent(edtName->Text,edtData1->Text,edtData2->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmECSSimul::Button1Click(TObject *Sender)
{
	CIM_STATE.EQPSTATE = rgrpEQPStatus->ItemIndex + 1;
}
//---------------------------------------------------------------------------

void __fastcall TfrmECSSimul::btnSetAlarmClick(TObject *Sender)
{
//	AlarmList->Alarm("2331");
	AlarmList->Alarm(edtAlarmTxt->Text);
}
//---------------------------------------------------------------------------

void __fastcall TfrmECSSimul::Button2Click(TObject *Sender)
{
//	AlarmList->Alarm("2335");
	String sDvdata = "";
	sDvdata = edtSetDvPath->Text;
	DMCIMComm->FireEvent("GLASS_DATA_VALUE_FILE_REPORT","OK",sDvdata);
}
//---------------------------------------------------------------------------

