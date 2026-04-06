//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmLogView.h"

#include <inifiles.hpp>   // INI Files
#include <memory>         // INI Files

#include "uLogAlarmHistory.h"
#include "uCommon.h"
#include "uMCCLog.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmLogView *FrmLogView;
//---------------------------------------------------------------------------
__fastcall TFrmLogView::TFrmLogView(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TFrmLogView::FormShow(TObject *Sender)
{
	InitPageIndex(this);

	SetLogParam( LogEqp     , memEqp         );
    SetLogParam( LogVision  , memVision      );
    SetLogParam( LogTester  , memTester      );

	SetLogParam( LogCIM     , memCIM         );
	SetLogParam( LogException,memException   );
	SetLogParam( LogAll      ,memAllLog      );
	SetLogParam( LogTime     ,memTime      	 );
	SetLogParam( LogMCC      ,memMCC      	 );

	AlarmHistory->ViewMemo     = memAlarmHistory  ;
	AlarmHistory->ViewEnable   = true;

	//Shinbh 20200727	:	[add]MCC Log
//	MCCLog->ViewMemo     = memMCC  ;
//	MCCLog->ViewEnable   = true;




	InitPosition();
}
//---------------------------------------------------------------------------

void TFrmLogView::SetLogParam(TLogObject *Log, TMemo *LogMemo)
{
	Log->ViewMemo           = LogMemo;
	Log->ViewMaxLines       = 50;
	Log->ViewEnable         = true;
}
//---------------------------------------------------------------------------

void __fastcall TFrmLogView::FormDestroy(TObject *Sender)
{
	SetLogViewDisable( LogEqp       );
	SetLogViewDisable( LogVision    );
	SetLogViewDisable( LogTester    );
	SetLogViewDisable( LogCIM       );
	SetLogViewDisable( LogException );
	SetLogViewDisable( LogAll       );
	SetLogViewDisable( LogTime      );
	SetLogViewDisable( LogMCC      );

	AlarmHistory->ViewEnable = false;
	AlarmHistory->ViewMemo = NULL;

//	MCCLog->ViewEnable = false;
//	MCCLog->ViewMemo = NULL;
}
//---------------------------------------------------------------------------

void TFrmLogView::SetLogViewDisable(TLogObject *Log)
{
	Log->ViewMemo           = NULL;
    Log->ViewEnable         = false;
}
//---------------------------------------------------------------------------

void TFrmLogView::InitPosition()
{
	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	this->Left   =  iniF->ReadInteger (this->Name , "LEFT"  , 800);
	this->Top    =  iniF->ReadInteger (this->Name , "TOP"   , 600);
	this->Width  =  iniF->ReadInteger (this->Name , "WIDTH" , 720  );
	this->Height =  iniF->ReadInteger (this->Name , "HEIGHT"    , 195  );
}
//---------------------------------------------------------------------------

void __fastcall TFrmLogView::FormResize(TObject *Sender)
{
	String LogMsg;
	LogMsg.sprintf(L"Left:%d, Top : %d, Width : %d, Height : %d", this->Left
				   , this->Top , this->Width , this->Height) ;
}
//---------------------------------------------------------------------------

void __fastcall TFrmLogView::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caHide;
//	Action = caFree;
//	FrmLogView = NULL;
}
//---------------------------------------------------------------------------

