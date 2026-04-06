//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmPLCMap_History.h"
#include "uG9SPComm.h"
#include <memory>
#include <IniFiles.hpp>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmPLCMap_History *frmPLCMap_History;
//---------------------------------------------------------------------------
__fastcall TfrmPLCMap_History::TfrmPLCMap_History(TComponent* Owner)
	: TForm(Owner)
{
	PLC_HIS = new TStringList;
	String spath = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";
	std::auto_ptr <TIniFile > iniF(new TIniFile(spath));
//	PLC_HIS_PATH = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A3DCT01Y") + "_" + iniF->ReadString("EQP","EQP_NO","DCTEST01") + "-MAIN\\PLC_History.log";
	PLC_HIS_PATH = "D:\\OLED_" + iniF->ReadString("EQP","EQP_NAME","A6DCT01Y") + "-MAIN\\PLC_History.log";
}
//---------------------------------------------------------------------------
void __fastcall TfrmPLCMap_History::btnAddClick(TObject *Sender)
{
	String msg = "";

	String date = FormatDateTime("[YYYY-MM-DD-hh:nn:ss]",Now());
	String plc = G9SPComm->LastModify_Date;
	String info = edtInfo->Text;

	msg = date + " PLC 수정일 : " + plc + "   수정내용 : " + info;

	lbPLC->Items->Add(msg);

	Save_PLC();
}
//---------------------------------------------------------------------------
void __fastcall TfrmPLCMap_History::btndeleteClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want save?",mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if(ret != mrYes)
	{
		return;
	}

	lbPLC->DeleteSelected();
	Save_PLC();
}
//---------------------------------------------------------------------------
void __fastcall TfrmPLCMap_History::FormShow(TObject *Sender)
{
	Load_PLC();
}
//---------------------------------------------------------------------------
void TfrmPLCMap_History::Save_PLC()
{
	if( FileExists(PLC_HIS_PATH) == false )
	{
		PLC_HIS->Clear();
		PLC_HIS->SaveToFile(PLC_HIS_PATH);
	}
	else
	{
		PLC_HIS->Clear();
		for(int i = 0; i < lbPLC->Items->Count; i++)
		{
			PLC_HIS->Add(lbPLC->Items->Strings[i]);
		}
		PLC_HIS->SaveToFile(PLC_HIS_PATH);
	}
}
//---------------------------------------------------------------------------
void TfrmPLCMap_History::Load_PLC()
{
	if( FileExists(PLC_HIS_PATH) == false )
	{
		PLC_HIS->Clear();
		PLC_HIS->SaveToFile(PLC_HIS_PATH);
	}
	else
	{
        PLC_HIS->LoadFromFile(PLC_HIS_PATH);
	}

	lbPLC->Clear();
	for(int i = 0; i < PLC_HIS->Count; i++)
	{
		lbPLC->Items->Add(PLC_HIS->Strings[i]);
    }
}
void __fastcall TfrmPLCMap_History::FormClose(TObject *Sender, TCloseAction &Action)

{
	delete PLC_HIS;
	Action = caFree;
	frmPLCMap_History = NULL;
}
//---------------------------------------------------------------------------
