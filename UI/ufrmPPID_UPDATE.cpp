//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ufrmPPID_UPDATE.h"
#include <memory>
#include "uXMLPPID_4Head2.h"


//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmPPIDUpdate *frmPPIDUpdate;


const String C_PPID_PATH = ExtractFilePath(Application->ExeName)+"\\PPID\\";
const String C_BODY_PATH = ExtractFilePath(Application->ExeName)+"\\PPID\\RecipeBody\\";

//---------------------------------------------------------------------------
__fastcall TfrmPPIDUpdate::TfrmPPIDUpdate(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------


void TfrmPPIDUpdate::ppid_update()
{
	std::auto_ptr <TStringList> plst(new TStringList);
	std::auto_ptr <TStringList> blst(new TStringList);
	std::auto_ptr <TStringList> data(new TStringList);

	plst->Clear();
	blst->Clear();
	data->Clear();

	String ppath = C_PPID_PATH + "*.xml";
	String bpath = C_BODY_PATH + "*.txt";

	TSearchRec sr;
	int iAttributes = 0;

	iAttributes |= faReadOnly  * false;
	iAttributes |= faHidden    * false;
	iAttributes |= faSysFile   * false;
	iAttributes |= faSymLink  * false;

	iAttributes |= faDirectory * false;
	iAttributes |= faArchive   * true;
	iAttributes |= faAnyFile   * true;


	if (FindFirst(ppath , iAttributes, sr) == 0)
	{
		do
		{
		  if ((sr.Attr & iAttributes) == sr.Attr){
			if(sr.Name == "." ) continue;
			if(sr.Name == ".." ) continue;
			plst ->Add(sr.Name.SubString(1,sr.Name.Pos(".")-1));
		  }
		}
		while (FindNext(sr) == 0);
		FindClose(sr);
	}

	if (FindFirst(bpath , iAttributes, sr) == 0)
	{
		do
		{
		  if ((sr.Attr & iAttributes) == sr.Attr){
			if(sr.Name == "." ) continue;
			if(sr.Name == ".." ) continue;
			blst ->Add(sr.Name.SubString(1,sr.Name.Pos(".")-1));
		  }
		}
		while (FindNext(sr) == 0);
		FindClose(sr);
	}

	String tpath = "";
	String spath = "";

	for(int i = 0; i < blst->Count; i++)
	{
		tpath = C_PPID_PATH + blst->Strings[i] + ".xml";
		spath = C_BODY_PATH + blst->Strings[i] + ".txt";
		if( FileExists( tpath ) == false )
		{
			DeleteFile(spath);
		}
	}

	if( PPIDUpdate == NULL ) PPIDUpdate  = new _XMLPPID4Head2;

	for(int i = 0; i < plst->Count; i++)
	{
		tpath = "PPID\\"+plst->Strings[i] + ".xml";
		spath = C_BODY_PATH + plst->Strings[i] + ".txt";

		if( FileExists( spath ) == false )
		{
			PPIDUpdate->Open(tpath);
			data->Clear();

			data->Add("[GENERAL]");
			data->Add("AlignFileName="+PPIDUpdate->GetAttribute("DATASECTION|GENERAL|BASIC", "Align recipe", "Value"));
			data->Add("Angle="+PPIDUpdate->GetAttribute("DATASECTION|GENERAL|BASIC" , "Stage angle", "Value"));
			data->Add("Vision_RCPName="+PPIDUpdate->GetAttribute("DATASECTION|GENERAL|VISION" , "Vision recipe", "Value"));
			data->Add("Accuracy=3");
			data->Add("OverrideEnable=1");
			data->Add("FLPinOverride="+PPIDUpdate->GetAttribute("DATASECTION|GENERAL|OVERRIDE", "FL override", "Value"));
			data->Add("FRPinOverride="+PPIDUpdate->GetAttribute("DATASECTION|GENERAL|OVERRIDE", "FR override", "Value"));
			data->Add("RLPinOverride="+PPIDUpdate->GetAttribute("DATASECTION|GENERAL|OVERRIDE", "RL override", "Value"));
			data->Add("RRPinOverride="+PPIDUpdate->GetAttribute("DATASECTION|GENERAL|OVERRIDE", "RR override", "Value"));
			data->Add("FLGroupSearch=1");
			data->Add("FRGroupSearch=1");
			data->Add("RLGroupSearch=1");
			data->Add("RRGroupSearch=1");
			data->Add("IlluminatorEnabled=1");
			data->Add("IonizerControl="+PPIDUpdate->GetAttribute("DATASECTION|GENERAL|BASIC" , "Ionizer control", "Value"));
			data->Add("BrightFrontLeft=4");
			data->Add("BrightFrontRight=4");
			data->Add("BrightRearLeft=4");
			data->Add("BrightRearRight=4");

			data->SaveToFile(spath);
		}
	}
	delete PPIDUpdate;
	PPIDUpdate = NULL;
}
void __fastcall TfrmPPIDUpdate::btnUpdateClick(TObject *Sender)
{
	int ret = MessageDlg("PPID UPDATE RUN?", mtWarning, TMsgDlgButtons() << mbYes<<mbNo, 0);

	if (ret != mrYes) return;

	pnlMsg->Caption = "UPDATE RUN...";
	ppid_update();
	pnlMsg->Caption = "UPDATE DONE.";
}
//---------------------------------------------------------------------------
void __fastcall TfrmPPIDUpdate::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
	frmPPIDUpdate = NULL;

}
//---------------------------------------------------------------------------
