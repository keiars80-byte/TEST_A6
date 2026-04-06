//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmPM.h"
#include "uFrmMain.h"
#include "uFrmLogIn.h"

#include <IniFiles.hpp>

#include <memory>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmPM *FrmPM;
//---------------------------------------------------------------------------
__fastcall TFrmPM::TFrmPM(TComponent* Owner)
	: TForm(Owner)
{

}
//---------------------------------------------------------------------------
void __fastcall TFrmPM::btnCloseClick(TObject *Sender)
{
	try
	{
		frmLogIn = new TfrmLogIn(NULL);
		frmLogIn->ShowModal();

		String Type = frmLogIn->Type;

		if (Type == "0")
		{
			//return ;
		}
		else if (Type == "1")
		{
			//delete frmLogIn;
			Close();
		}
		else
		{
			//return;
		}

		if( NULL != frmLogIn )
		{
			delete frmLogIn;
		}
	}
	catch( ... )
	{

	}


	return;
}
//---------------------------------------------------------------------------
void __fastcall TFrmPM::FormShow(TObject *Sender)
{
	Left=0;
	Top =0;

	String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

	std::auto_ptr <TIniFile > iniF(new TIniFile(path));

	this->Left   =  iniF->ReadInteger ("MainForm" , "LEFT"   , 0	);
	this->Top    =  iniF->ReadInteger ("MainForm" , "TOP"    , 0	);
	this->Width  =  iniF->ReadInteger ("MainForm" , "WIDTH"  , 1920 );
	this->Height =  iniF->ReadInteger ("MainForm" , "HEIGHT" , 1050 );
}
//---------------------------------------------------------------------------

void __fastcall TFrmPM::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	FrmPM=NULL;
}
//---------------------------------------------------------------------------

