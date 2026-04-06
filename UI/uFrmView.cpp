//---------------------------------------------------------------------------

#include <vcl.h>

#pragma hdrstop

#include "uFrmView.h"

#include "uCommon.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include <inifiles.hpp>   // INI Files
#include <memory>         // INI Files

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmView *frmView1;
TfrmView *frmView2;

//---------------------------------------------------------------------------
__fastcall TfrmView::TfrmView(TComponent* Owner)
    : TForm(Owner)
{
	ViewStage     	 = new TfrmStageOperation(this);
	ViewEtcStatus 	 = new TfrmEtcStatus(this);
	ViewNavigator 	 = new TfrmStageNavigator(this);
	ViewSensorStatus = new TfrmSensorStatus(this);
	ViewClampIOMap   = new TfrmClampIOMap(this);
	DefaultPageIndex = 0;
}
//---------------------------------------------------------------------------

void __fastcall TfrmView::FormShow(TObject *Sender)
{
	ViewNavigator->ManualDock(tbNavigator, this, alClient);
	ViewNavigator->Visible = true;
	ViewNavigator->Align = alClient;

	ViewNavigator->ViewObj = ViewNavigator->pnlView;
	ViewNavigator->DataInit();

	ViewStage->ManualDock(tbStage, this, alClient);
	ViewStage->Visible = true;
    ViewStage->Align = alClient;

	ViewEtcStatus->ManualDock(tbEtc, this, alClient);
	ViewEtcStatus->Visible = true;
	ViewEtcStatus->Align = alClient;

	ViewSensorStatus->ManualDock(tbSensorStatus, this, alClient);
	ViewSensorStatus->Visible = true;
	ViewSensorStatus->Align = alClient;

	ViewClampIOMap->ManualDock(tbClampSensor, this, alClient);
	ViewClampIOMap->Visible = true;
	ViewClampIOMap->Align = alClient;

	InitView();

    PageControl1->ActivePageIndex = DefaultPageIndex;

    switch(PageControl1->ActivePageIndex)
    {
		case 0:
			ViewStage->tmrMonitor->Enabled = true;
			ViewNavigator->ViewEnabled = false;
			break;
		case 1:
			ViewNavigator->ViewEnabled = true;
			break;
		case 3:
//			ViewEtcStatus->Timer1->Enabled = true;;
			ViewNavigator->ViewEnabled = false;
			break;
		case 2:
			ViewNavigator->ViewEnabled = false;
			break;

		case 4:
			ViewNavigator->ViewEnabled = false;
			break;
	}

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;
}
//---------------------------------------------------------------------------

void TfrmView::InitView()
{
	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	this->Left       =  iniF->ReadInteger (this->Name , "LEFT"      , this->Left    );
	this->Top        =  iniF->ReadInteger (this->Name , "TOP"       , this->Top     );
	this->Width      =  iniF->ReadInteger (this->Name , "WIDTH"     , this->Width   );
	this->Height     =  iniF->ReadInteger (this->Name , "HEIGHT"    , this->Height  );
	DefaultPageIndex =  iniF->ReadInteger (this->Name , "DefaultPage"   , 0 );
}
//---------------------------------------------------------------------------

void TfrmView::SaveView()
{
	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

    std::auto_ptr <TIniFile > iniF(new TIniFile(path));

//  this->Left       =  iniF->ReadInteger (this->Name , "LEFT"      , this->Left    );
//  this->Top        =  iniF->ReadInteger (this->Name , "TOP"       , this->Top     );
//  this->Width      =  iniF->ReadInteger (this->Name , "WIDTH"     , this->Width   );
//  this->Height     =  iniF->ReadInteger (this->Name , "HEIGHT"    , this->Height  );

    iniF->WriteInteger(this->Name , "DefaultPage"  , DefaultPageIndex );
}
//---------------------------------------------------------------------------

void __fastcall TfrmView::SetDefault1Click(TObject *Sender)
{
    DefaultPageIndex = PageControl1->ActivePageIndex;
    SaveView();
}
//---------------------------------------------------------------------------

void __fastcall TfrmView::FormClose(TObject *Sender, TCloseAction &Action)
{
	ViewStage->tmrMonitor->Enabled = false;;
//	ViewEtcStatus->Timer1 ->Enabled = false;;;

	if( ViewStage     ) ViewStage->Close();
	if( ViewEtcStatus ) ViewEtcStatus->Close();
	if( ViewNavigator ) ViewNavigator->Close();
	if( ViewSensorStatus ) ViewSensorStatus->Close();
	if( ViewClampIOMap ) ViewClampIOMap->Close();

	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmView::FormDestroy(TObject *Sender)
{
	if (this->Name == "frmView1")
    {
        frmView1 = NULL;
    }

    if (this->Name == "frmView2")
    {
        frmView2 = NULL;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmView::PageControl1Change(TObject *Sender)
{
	ViewStage->tmrMonitor->Enabled = false;;
//    ViewEtcStatus->Timer1->Enabled = false;;;

    switch(PageControl1->ActivePageIndex)
    {
		case 0:
			ViewStage->tmrMonitor->Enabled = true;
			ViewNavigator->ViewEnabled = false;
			break;
		case 1:
			ViewNavigator->ViewEnabled = true;
			break;
		case 3:
//			ViewEtcStatus->Timer1->Enabled = true;;
			ViewNavigator->ViewEnabled = false;
			break;
		case 2:
			ViewNavigator->ViewEnabled = false;
			break;

		case 4:
            ViewNavigator->ViewEnabled = false;
			break;
	}
}
//---------------------------------------------------------------------------

