//---------------------------------------------------------------------------

#ifndef uFrmTesterControlH
#define uFrmTesterControlH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmTesterControl : public TForm
{
__published:    // IDE-managed Components
    TPageControl *pgTester;
    TSpeedButton *btnStart;
    TTabSheet *tbLotStart;
    TGroupBox *GroupBox1;
    TTabSheet *tbGlassStart;
    TGroupBox *GroupBox2;
    TTabSheet *tbMeasurement;
	TTabSheet *tbGlassEnd;
    TTabSheet *tbLotEnd;
	TSpeedButton *btnStop;
	TCheckBox *chkMea1;
	TCheckBox *chkMea2;
	TCheckBox *chkMea3;
	TCheckBox *chkMea4;
	TPageControl *pgMeasure;
	TTabSheet *TabSheet1;
	TGroupBox *GroupBox3;
	TPanel *Panel2;
	TEdit *edtGroupNo1;
	TPanel *Panel3;
	TEdit *edtSubSiteNo1;
	TPanel *Panel8;
	TEdit *edtXPos1;
	TPanel *Panel10;
	TEdit *edtYPos1;
	TPanel *Panel11;
	TEdit *edtTemp1;
	TPanel *Panel12;
	TEdit *edtBackLight1;
	TTabSheet *TabSheet2;
	TGroupBox *GroupBox4;
	TPanel *Panel14;
	TEdit *edtGroupNo2;
	TPanel *Panel15;
	TEdit *edtSubSiteNo2;
	TPanel *Panel16;
	TEdit *edtXPos2;
	TPanel *Panel17;
	TEdit *edtYPos2;
	TPanel *Panel18;
	TEdit *edtTemp2;
	TPanel *Panel19;
	TEdit *edtBackLight2;
	TTabSheet *TabSheet3;
	TGroupBox *GroupBox5;
	TPanel *Panel21;
	TEdit *edtGroupNo3;
	TPanel *Panel22;
	TEdit *edtSubSiteNo3;
	TPanel *Panel23;
	TEdit *edtXPos3;
	TPanel *Panel24;
	TEdit *edtYPos3;
	TPanel *Panel25;
	TEdit *edtTemp3;
	TPanel *Panel31;
	TEdit *edtBackLight3;
	TTabSheet *TabSheet4;
	TGroupBox *GroupBox6;
	TPanel *Panel27;
	TEdit *edtGroupNo4;
	TPanel *Panel28;
	TEdit *edtSubSiteNo4;
	TPanel *Panel29;
	TEdit *edtXPos4;
	TPanel *Panel30;
	TEdit *edtYPos4;
	TPanel *Panel32;
	TEdit *edtTemp4;
	TPanel *Panel33;
	TEdit *edtBackLight4;
	TSpeedButton *btnLoad;
	TSpeedButton *btnSave;
	TPanel *Panel34;
	TEdit *edtMeasureType;
	TButton *Button1;
	TTabSheet *tabHead5;
	TTabSheet *tabHead6;
	TPanel *Panel41;
	TEdit *edtGroupNo5;
	TPanel *Panel42;
	TEdit *edtSubSiteNo5;
	TPanel *Panel43;
	TEdit *edtXPos5;
	TPanel *Panel44;
	TEdit *edtYPos5;
	TPanel *Panel45;
	TPanel *Panel46;
	TEdit *edtTemp5;
	TEdit *edtBackLight5;
	TPanel *Panel47;
	TEdit *edtMeaPanelSize06;
	TPanel *Panel48;
	TEdit *edtGroupNo6;
	TPanel *Panel49;
	TEdit *edtSubSiteNo6;
	TPanel *Panel50;
	TEdit *edtXPos6;
	TPanel *Panel51;
	TEdit *edtYPos6;
	TPanel *Panel52;
	TPanel *Panel53;
	TEdit *edtTemp6;
	TEdit *edtBackLight6;
	TEdit *edtPanelID06;
	TPanel *Panel54;
	TEdit *edtPanelID05;
	TPanel *Panel40;
	TPanel *Panel55;
	TEdit *edtMeaPanelSize05;
	TEdit *edtPanelID04;
	TPanel *Panel26;
	TPanel *Panel56;
	TEdit *edtMeaPanelSize04;
	TEdit *edtMeaPanelSize03;
	TEdit *edtPanelID03;
	TPanel *Panel20;
	TPanel *Panel57;
	TEdit *edtMeaPanelSize02;
	TEdit *edtPanelID02;
	TPanel *Panel13;
	TPanel *Panel58;
	TEdit *edtPanelID01;
	TPanel *Panel1;
	TPanel *Panel59;
	TEdit *edtMeaPanelSize01;
	TPanel *Panel35;
	TPanel *Panel9;
	TPanel *Panel36;
	TPanel *Panel6;
	TPanel *Panel5;
	TPanel *Panel37;
	TPanel *Panel4;
	TEdit *edtPRODID;
	TEdit *edtOPERID;
	TEdit *edtLOTID;
	TEdit *edtPPID;
	TEdit *edtGLASSID;
	TEdit *edtJUDGE_CODE;
	TEdit *edtGRADE_CODE;
	TEdit *edtGLASS_CODE;
	TEdit *edtPROC_FLAG;
	TEdit *edtSKIP_FLAG;
	TEdit *edtINSPECT_FLAG;
	TEdit *edtGLASS_TYPE;
	TEdit *edtPROC_COUNT;
	TPanel *Panel66;
	TRadioGroup *rgrpAction;
	TPanel *Panel7;
	TPanel *Panel39;
	TEdit *edtINLINE_EQDATA;
	TPanel *Panel60;
	TPanel *Panel61;
	TPanel *Panel63;
	TPanel *Panel65;
	TEdit *edtLOT_CODE;
	TEdit *edtRecontact;
	TPanel *Panel68;
	TSpeedButton *sbtnDummyLoad;
	TPanel *Panel69;
	TEdit *edtCST_SEQNO;
	TPanel *Panel70;
	TEdit *edtSLOT_SEQNO;
	TPanel *Panel71;
	TEdit *edtSLOT_POS;
	TPanel *Panel72;
	TEdit *edtCUT_SEQNO;
	TPanel *Panel73;
	TPanel *Panel74;
	TEdit *edtSIZE_CODE;
	TPanel *Panel75;
	TEdit *edtTHICK_CODE;
    void __fastcall btnCloseClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall btnStartClick(TObject *Sender);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall btnStopClick(TObject *Sender);
	void __fastcall btnLoadClick(TObject *Sender);
	void __fastcall btnSaveClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall sbtnDummyLoadClick(TObject *Sender);


private:    // User declarations

	void  LoadGST();

	void  LoadMEA1();
	void  LoadMEA2();
	void  LoadMEA3();
	void  LoadMEA4();

	void  SaveGST();

	void  SaveMEA1();
	void  SaveMEA2();
	void  SaveMEA3();
	void  SaveMEA4();

	void LoadMAIN();

public:     // User declarations
	__fastcall TfrmTesterControl(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmTesterControl *frmTesterControl;
//---------------------------------------------------------------------------
#endif
