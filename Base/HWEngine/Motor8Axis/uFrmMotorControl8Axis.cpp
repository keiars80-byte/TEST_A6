//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmMotorControl8Axis.h"

#include "uFrmMotorAxis.h"
#include "uFrmMotorTwoAxis.h"
#include "uFrmMotorInfo8Axis.h"

#include "uHWCommon.h"
#include "uHWEngineObject.h"
#include "uMotorMC8020.h"
#include "uMotorMC8082Driver.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFrmMotorControl8Axis *FrmMotorControl8Axis;
//---------------------------------------------------------------------------

__fastcall TFrmMotorControl8Axis::TFrmMotorControl8Axis(TComponent* Owner)
	: TForm(Owner)
{
	LstMotor = new TStringList;
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorControl8Axis::FormShow(TObject *Sender)
{
	LoadData();
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorControl8Axis::FormClose(TObject *Sender, TCloseAction &Action)

{
	ClearData();

	delete LstMotor;
	LstMotor = NULL;

	if( FrmMotorTwoAxis 	) FrmMotorTwoAxis->Close();
	if( FrmMotorInfo8Axis   ) FrmMotorInfo8Axis->Close();

	Action = caFree;
	FrmMotorControl8Axis = NULL;
}
//---------------------------------------------------------------------------

void TFrmMotorControl8Axis::LoadData()
{
	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "MotorMC8020.lst";

	if( !FileExists(Path) ) return;

	ClearData();

	std::auto_ptr <TStringList > SubList(new TStringList);
	SubList->Clear();
	SubList->StrictDelimiter = true;
	SubList->Delimiter = '\t';

	std::auto_ptr <TStringList > stList(new TStringList);
	stList->Clear();
	stList->LoadFromFile(Path);

	for (int i = 1; i < stList->Count ; i++)
	{
		if( Trim(stList->Strings[i]) == "" ) continue;
		else LstMotor->Add(stList->Strings[i]);
	}

	for( int i = 0; i < LstMotor->Count; i++ )
	{
		SubList->DelimitedText = LstMotor->Strings[i];

		String MotorName = SubList->Strings[1];
		TFrmMotorAxis* tmpAxis = new TFrmMotorAxis(this);
		tmpAxis->InitMotor(LstMotor->Strings[i]);

		TPanel*  pnl = new TPanel(this);
		pnl->Name    = "pnlMotorAxis_" + MotorName;
		pnl->Caption = "";
		pnl->Width   = tmpAxis->ClientWidth + 20;
		pnl->Height  = tmpAxis->ClientHeight + 10;
		pnl->Parent  = pnlMotorBack;
		pnl->BevelOuter = bvNone;

		tmpAxis->ManualDock(pnl, tmpAxis, alClient);
		tmpAxis->Show();

		MotorCount++;
	}

	FMaxShow = 5;//HWCommon->MaxColumn;
	DisplayMotor();
	MotorMC8020->LoadData();

//	if( !HWCommon->Simulation )
//	{
//		MotorMC8020->Open();
//	}
}
//---------------------------------------------------------------------------

void TFrmMotorControl8Axis::ClearData()
{
	int i = 0;

	MotorCount = 0;  // Init
	LstMotor->Clear();

	while( i < ComponentCount )
	{
		String tmp = Components[i]->Name;

		if( tmp.Pos("FrmMotorAxis_") > 0 )
		{
			TFrmMotorAxis* tmpFrm = (TFrmMotorAxis*) Components[i];
			delete tmpFrm;
			continue;
		}
		else if( tmp.Pos("pnlMotorAxis_") > 0 )
		{
			TPanel* tmpPnl = (TPanel*) Components[i];
			delete tmpPnl;
			continue;
		}
		i++;
	}
}
//---------------------------------------------------------------------------

void TFrmMotorControl8Axis::DisplayMotor()
{
	TPanel* pnl = NULL;

	int j = 0;

	for( int i = 1; i <= MotorCount; i ++ )
	{
		while( j < ComponentCount )
    	{
			String tmp = Components[j]->Name;

			if( tmp.Pos("pnlMotorAxis_") > 0 )
			{
				pnl = (TPanel*) Components[j];
				j++;
    			break;
    		}
			j++;
		}

		int iTmp = i % FMaxShow;

		if( iTmp )
		{
			pnl->Left = pnl->Width * ( iTmp-1 );
			pnl->Top =  (i/FMaxShow) * pnl->Height;
		}
		else
		{
			pnl->Left = pnl->Width * (FMaxShow-1);
			pnl->Top =  ((i/FMaxShow)-1) * pnl->Height;
		}

		if(  MotorCount < FMaxShow ) ClientWidth = pnl->Width * MotorCount;
		else           	              ClientWidth = pnl->Width * FMaxShow;
		pnlMotorBack->Width = ClientWidth;

		iTmp = MotorCount / FMaxShow;
		if( iTmp == 0 )
		{
			pnlMotorBack->Height = pnl->Height;
		}
		else
		{
			if( MotorCount % FMaxShow ) pnlMotorBack->Height = (iTmp+1) * pnl->Height;
			else                        pnlMotorBack->Height = iTmp * pnl->Height;
		}

		if( iTmp )
		{
			if( MotorCount % FMaxShow ) this->ClientHeight = pnlTopMenu->Height + (pnl->Height * 2);
			else
			{
				if( iTmp == 1 )	this->ClientHeight = pnlTopMenu->Height +  pnlMotorBack->Height + 1;
				else            this->ClientHeight = pnlTopMenu->Height + (pnl->Height * 2);
			}
		}
		else this->ClientHeight = pnlTopMenu->Height +  pnlMotorBack->Height + 1;
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorControl8Axis::FormMouseWheelDown(TObject *Sender, TShiftState Shift,
          TPoint &MousePos, bool &Handled)
{
	this->VertScrollBar->Position += 30;
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorControl8Axis::FormMouseWheelUp(TObject *Sender, TShiftState Shift,
          TPoint &MousePos, bool &Handled)
{
	this->VertScrollBar->Position -= 30;
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorControl8Axis::sbtnAllStopClick(TObject *Sender)
{
	HWEngine->AllStop();
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorControl8Axis::sbtnTwoAxisClick(TObject *Sender)
{
	if( FrmMotorTwoAxis )
	{
		FrmMotorTwoAxis->Show();
		FrmMotorTwoAxis->WindowState = wsNormal;
	}
	else
	{
		FrmMotorTwoAxis = new TFrmMotorTwoAxis(this);
		FrmMotorTwoAxis->Show();
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorControl8Axis::sbtnSetClick(TObject *Sender)
{
	if( FrmMotorInfo8Axis )
	{
		FrmMotorInfo8Axis->Show();
		FrmMotorInfo8Axis->WindowState = wsNormal;
	}
	else
	{
		FrmMotorInfo8Axis = new TFrmMotorInfo8Axis(this);
		FrmMotorInfo8Axis->Show();
	}
}
//---------------------------------------------------------------------------

void __fastcall TFrmMotorControl8Axis::sbtnOpenClick(TObject *Sender)
{
	if( HWCommon->Simulation )
	{
		MessageDlg("Do not open the page during Simulation running.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}
	LoadData();
//	MotorMC8020->Open();
}
//---------------------------------------------------------------------------
