//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uCommon.h"

#include <math.h>
#include <stdio.h>

#include "uLanguageConvertor.h"  // Kevin add : New Message Dialog window

#include "uLogCommon.h"

#pragma package(smart_init)




float TL_NowNit[MAX_TL];

// Kevin Add 2016.03.15 : Door Open Speed Control.
float DoorOpenSpeed;
AnsiString ClampLog;

AR_SEQ 			 RunMode;
EQP_TYPE 		 EqpType;

_UserData        UserData;
_ElapseTimeList  ElapseTimeList;
S_STAGENAVI      s_StageNavi;
S_RUNNING_TIME   s_Running_time;
S_IONVALUE 		 s_IonValue;
S_Version 		 Version;

S_PINSEARCH		s_PinSearch;
S_BLOBRESULT		s_BlobResult;
S_PositiveLimit sPLimit;


S_TL s_TL;	//jeonjaehoon 20180528 : TopLight add

int EQP_TYPE;

// 180411 fixed by james
int g_nMcChangeMode = true;	// Machine Mode Change Request [flase: not Use, true: Use]
bool g_bYESFAB = true;		// if here is YES Fab [YES Fab: true, Out of YES: false]
//

//---------------------------------------------------------------------------

// Kevin add : New Message Dialog window
int MessageDlgNew(String Msg, TMsgDlgType Type, TMsgDlgButtons Btns, int HelpCtx)
{
	TForm *frm;
	try
	{
		String tmpStr = "";
		if( LanguageConvertor != NULL )
		{
			tmpStr = LanguageConvertor->Msg[langEng][Msg];
			if( tmpStr != "" )
			{
				Msg = tmpStr;
			}
		}

		frm=(TForm *)CreateMessageDialog(Msg,Type,Btns);
		frm->Position = poScreenCenter;
//		TLabel*lbl=(TLabel *)frm->FindComponent("Message");
	//    if(lbl) lbl->Font->Color=clMsgColor;
		frm->FormStyle = fsStayOnTop;
		int mrResult = frm->ShowModal();

		return mrResult;
	}
	__finally
	{
		if( frm ) delete frm;
	}
	return NULL;
}
//---------------------------------------------------------------------------

extern AnsiString OpenDialog(AnsiString Path, AnsiString Filter)
{
	TOpenDialog *OpenDlg;

	AnsiString sDir = "", sFileName = "";

	OpenDlg = new TOpenDialog(NULL);

	OpenDlg->Filter = Filter ;

	sDir = ExtractFilePath(Application->ExeName) +  Path;
	OpenDlg->FileName = "";
	OpenDlg->InitialDir = sDir;

	AnsiString DialogData;

	if( OpenDlg->Execute() == true )
	{
		DialogData = OpenDlg->FileName;
	}

	delete OpenDlg;
	OpenDlg = NULL;
	return DialogData;
}
//---------------------------------------------------------------------------

AnsiString SaveDialog(AnsiString Path, AnsiString Filter)
{
	TSaveDialog *SaveDlg;
	AnsiString sDir = "", sFileName = "";

    SaveDlg = new TSaveDialog(NULL);

    SaveDlg->Filter = Filter ;

	SaveDlg->FileName = "";
	SaveDlg->InitialDir = ExtractFilePath(Application->ExeName) +  Path + "\\";
	SaveDlg->DefaultExt = Filter.SubString(Filter.Pos("."),Filter.Length());

	AnsiString DialogData;

	if(SaveDlg->Execute() == true)
	{
		DialogData = SaveDlg->FileName ;
	}

	delete SaveDlg;
	SaveDlg = NULL;
	return DialogData;
}
//---------------------------------------------------------------------------

void InitPageIndex(TForm  *frm)
{
    for (int i = 0; i < frm->ComponentCount ; i++)
    {
        TComponent *tmp = frm->Components[i];
        String cName = tmp->ClassName();
        if(  cName == "TPageControl" )
        {
            TPageControl *pgComp = (TPageControl *) tmp;
            pgComp->ActivePageIndex = 0;
        }
    }
}
//---------------------------------------------------------------------------

void rot(float* nx, float* ny, float tx, float ty, float cx, float cy, float q)
{
	float cosq = cos(q), sinq = sin(q);

	tx -= cx, ty -= cy;

	*nx = tx * cosq - ty * sinq;
	*ny = ty * cosq + tx * sinq;

	*nx += cx, *ny += cy;
}
//---------------------------------------------------------------------------

AUX_RGBImageRec *LoadBMP(wchar_t* Filename)
{
	FILE *File;

	if( !Filename ) return NULL;

	File = _wfopen(Filename,L"r");

	if( File )
	{
		fclose(File);
		return auxDIBImageLoadW(Filename);
	}
	return NULL;
}
//---------------------------------------------------------------------------

// Kevin add : Program Version Check
String CheckVersion()
{
	String tmpStr = "";
	int Version = FileAge(Application->ExeName);
	TDateTime tmpDateTime = FileDateToDateTime(Version);
	tmpStr = "TCTEG - Version : " + FormatDateTime("YYYYMMDDHHNNSS", tmpDateTime);

	return tmpStr;
}
//---------------------------------------------------------------------------






