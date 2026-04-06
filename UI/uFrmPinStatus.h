//---------------------------------------------------------------------------

#ifndef uFrmPinStatusH
#define uFrmPinStatusH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmPinStatus : public TForm
{
__published:	// IDE-managed Components
	TGroupBox *GroupBox1;
	TShape *shpPin_RL_3;
	TShape *shpPin_RL_2;
	TShape *shpPin_RL_1;
	TLabel *Label1;
	TLabel *Label2;
	TLabel *Label3;
	TShape *shpPin_RL_6;
	TShape *shpPin_RL_5;
	TShape *shpPin_RL_4;
	TLabel *Label4;
	TLabel *Label5;
	TLabel *Label6;
	TShape *shpPin_RL_9;
	TShape *shpPin_RL_8;
	TShape *shpPin_RL_7;
	TLabel *Label7;
	TLabel *Label8;
	TLabel *Label9;
	TShape *shpPin_RL_12;
	TShape *shpPin_RL_11;
	TShape *shpPin_RL_10;
	TLabel *Label10;
	TLabel *Label11;
	TLabel *Label12;
	TGroupBox *GroupBox2;
	TShape *shpPin_FL_3;
	TShape *shpPin_FL_2;
	TShape *shpPin_FL_1;
	TLabel *Label13;
	TLabel *Label14;
	TLabel *Label15;
	TShape *shpPin_FL_6;
	TShape *shpPin_FL_5;
	TShape *shpPin_FL_4;
	TLabel *Label16;
	TLabel *Label17;
	TLabel *Label18;
	TShape *shpPin_FL_9;
	TShape *shpPin_FL_8;
	TShape *shpPin_FL_7;
	TLabel *Label19;
	TLabel *Label20;
	TLabel *Label21;
	TShape *shpPin_FL_12;
	TShape *shpPin_FL_11;
	TShape *shpPin_FL_10;
	TLabel *Label22;
	TLabel *Label23;
	TLabel *Label24;
	TGroupBox *GroupBox3;
	TShape *shpPin_RR_3;
	TShape *shpPin_RR_2;
	TShape *shpPin_RR_1;
	TLabel *Label25;
	TLabel *Label26;
	TLabel *Label27;
	TShape *shpPin_RR_6;
	TShape *shpPin_RR_5;
	TShape *shpPin_RR_4;
	TLabel *Label28;
	TLabel *Label29;
	TLabel *Label30;
	TShape *shpPin_RR_9;
	TShape *shpPin_RR_8;
	TShape *shpPin_RR_7;
	TLabel *Label31;
	TLabel *Label32;
	TLabel *Label33;
	TShape *shpPin_RR_12;
	TShape *shpPin_RR_11;
	TShape *shpPin_RR_10;
	TLabel *Label34;
	TLabel *Label35;
	TLabel *Label36;
	TGroupBox *GroupBox4;
	TShape *shpPin_FR_3;
	TShape *shpPin_FR_2;
	TShape *shpPin_FR_1;
	TLabel *Label37;
	TLabel *Label38;
	TLabel *Label39;
	TShape *shpPin_FR_6;
	TShape *shpPin_FR_5;
	TShape *shpPin_FR_4;
	TLabel *Label40;
	TLabel *Label41;
	TLabel *Label42;
	TShape *shpPin_FR_9;
	TShape *shpPin_FR_8;
	TShape *shpPin_FR_7;
	TLabel *Label43;
	TLabel *Label44;
	TLabel *Label45;
	TShape *shpPin_FR_12;
	TShape *shpPin_FR_11;
	TShape *shpPin_FR_10;
	TLabel *Label46;
	TLabel *Label47;
	TLabel *Label48;
	TTimer *tmrStatus;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);


private:	// User declarations
	void StatusView();


public:		// User declarations
	__fastcall TFrmPinStatus(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmPinStatus *FrmPinStatus;
//---------------------------------------------------------------------------
#endif
