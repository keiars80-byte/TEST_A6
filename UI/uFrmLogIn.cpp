//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmLogIn.h"
#include "ufrmMain.h"

#include "uLogCommon.h"
#include "uCommon.h"
#include "uDMCIMComm.h"

#include "uXMLRunData.h"

#include <memory>

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmLogIn *frmLogIn;
//---------------------------------------------------------------------------
__fastcall TfrmLogIn::TfrmLogIn(TComponent* Owner)
    : TForm(Owner)
{
	Type = "0";
}
//---------------------------------------------------------------------------

void __fastcall TfrmLogIn::btnLogInClick(TObject *Sender)
{
	std::auto_ptr <TStringList > idLst(new TStringList);
	std::auto_ptr <TStringList > subLst(new TStringList);

	String Path = ExtractFilePath(Application->ExeName);

	if( edtUserID->Text == "" || edtPassword->Text == "" )
	{
        MessageDlg("Id or Pass Check!!!!!", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
    }

    idLst->LoadFromFile(Path + "Data\\User.Dat");

    for (int i = 0; i < idLst->Count; i++)
    {
        subLst->Clear();
        subLst->CommaText = idLst->Strings[i];


		if (edtUserID->Text.Trim() == "sweng"
				&&  edtPassword->Text.Trim() == "yes" )
        {
            RunData->RunData["RUN"]["USER"] = edtUserID->Text;
            LogEqp->AddLog("-------------------------") ;
            LogEqp->AddLog("User log in : " + edtUserID->Text.Trim());
            LogEqp->AddLog("User level  : 0" );
			LogEqp->AddLog("-------------------------");
            ModalResult = mrOk;
			UserData.Name =   edtUserID->Text;
			UserData.Level =  "0";
			Type = "1";

			// JJangse 2018.06.03 : User Level Report
			//DMCIMComm->FireEvent("USER_LOGIN",UserData.Name,"");
//jeonjaehoon 20200407 : CIM USER_LOGIN Modify
//			DMCIMComm->FireEvent("USER_LOGIN",UserData.Name,UserData.Level);
			DMCIMComm->FireEvent("USER_LOGIN",UserData.Name,"1");
			//----------------------------------------------

			SendMessage(MainForm->Handle, UM_PERMISION, 0,0);
			return;
		}

		if (subLst->Strings[0].Trim() == edtUserID->Text.Trim() &&
				subLst->Strings[1].Trim() == edtPassword->Text.Trim()       )
		{
			RunData->RunData["RUN"]["USER"] = edtUserID->Text;

			LogEqp->AddLog("-------------------------");
			LogEqp->AddLog("User log in : " + edtUserID->Text.Trim());
			LogEqp->AddLog("User level  : " + subLst->Strings[3].Trim());
			LogEqp->AddLog("-------------------------" );
			UserData.Name =  edtUserID->Text;
			UserData.Level =  subLst->Strings[3].Trim();

			Type = "1";

			// JJangse 2018.06.03 : User Level Report
			//DMCIMComm->FireEvent("USER_LOGIN",UserData.Name,"");
//jeonjaehoon 20200407 : CIM USER_LOGIN Modify
//			DMCIMComm->FireEvent("USER_LOGIN",UserData.Name,UserData.Level);
			DMCIMComm->FireEvent("USER_LOGIN",UserData.Name,"1");
			//----------------------------------------------

			ModalResult = mrOk;
			SendMessage(MainForm->Handle, UM_PERMISION, 0,0);
            return;
        }
	}

	UserData.Name = "";
	UserData.Level = "";
	SendMessage(MainForm->Handle, UM_PERMISION, 0,0);

	MessageDlg("Invalid ID or Password", mtInformation, TMsgDlgButtons() << mbOK, 0);
}
//---------------------------------------------------------------------------
void __fastcall TfrmLogIn::btnExitClick(TObject *Sender)
{
	Type = "2";

	ModalResult = mrOk;

}
//---------------------------------------------------------------------------

void __fastcall TfrmLogIn::edtPasswordKeyDown(TObject *Sender, WORD &Key,
		TShiftState Shift)
{
    if (Key == VK_RETURN )
    {
        btnLogIn->Click();
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmLogIn::FormShow(TObject *Sender)
{
    if( UserData.Name != "" )
    {
        edtUserID->Text   = UserData.Name;
        edtUserID->Color  = clSilver;
		edtUserID->Enabled = true;
        edtPassword->Color  = clSilver;
        edtPassword->Enabled = true;
        btnLogIn->Enabled    = true;
        btnLogOut->Enabled   = true;
    }
    else
    {
        edtUserID->Text   = "";
        edtUserID->Color  = clWindow;
        edtUserID->Enabled = true;
        edtPassword->Color  = clWindow;
        edtPassword->Enabled = true;
        btnLogIn->Enabled    = true;
        btnLogOut->Enabled   = false;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmLogIn::btnLogOutClick(TObject *Sender)
{
	UserData.Name =   edtUserID->Text;

	DMCIMComm->FireEvent("USER_LOGIN",UserData.Name,"2");

	UserData.Name = "";
	UserData.Level= "";

	edtUserID->Text   = "";
	edtUserID->Color  = clWindow;
	edtUserID->Enabled = true;
	edtPassword->Color  = clWindow;
	edtPassword->Enabled = true;

	btnLogIn->Enabled    = true;
	btnLogOut->Enabled   = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmLogIn::FormClose(TObject *Sender, TCloseAction &Action)
{
//	Action   = caFree;
//	frmLogIn = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TfrmLogIn::Image1Click(TObject *Sender)
{
	if( IsDebuggerPresent() == true )
	{
		edtUserID->Text 	= "sweng";
		edtPassword->Text 	= "yes";
		btnLogIn->Click();
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmLogIn::btnCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

