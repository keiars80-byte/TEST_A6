//---------------------------------------------------------------------------

#ifndef uFrmGoldPlateH
#define uFrmGoldPlateH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmGoldenPlate : public TForm
{
__published:	// IDE-managed Components
	TPageControl *pgDataGrid;
	TTabSheet *TabSheet1;
	TGroupBox *grboxFL;
	TSpeedButton *sbtnLinearSetFL;
	TSpeedButton *sbtnLinearMoveFL;
	TSpeedButton *sbtnCameraSetFL;
	TPanel *Panel7;
	TEdit *edtFLX;
	TEdit *edtFLY;
	TPanel *Panel8;
	TPanel *pnlCameraFL;
	TEdit *edtCameraFL;
	TGroupBox *grboxFR;
	TSpeedButton *sbtnLinearSetFR;
	TSpeedButton *sbtnLinearMoveFR;
	TSpeedButton *sbtnCameraSetFR;
	TPanel *Panel9;
	TEdit *edtFRX;
	TEdit *edtFRY;
	TPanel *Panel10;
	TEdit *edtCameraFR;
	TPanel *pnlCameraFR;
	TGroupBox *grboxRR;
	TSpeedButton *sbtnLinearSetRR;
	TSpeedButton *sbtnLinearMoveRR;
	TSpeedButton *sbtnCameraSetRR;
	TPanel *Panel11;
	TEdit *edtRRX;
	TEdit *edtRRY;
	TPanel *Panel16;
	TEdit *edtCameraRR;
	TPanel *pnlCameraRR;
	TGroupBox *grboxRL;
	TSpeedButton *sbtnLinearSetRL;
	TSpeedButton *sbtnLinearMoveRL;
	TSpeedButton *sbtnCameraSetRL;
	TPanel *Panel17;
	TEdit *edtRLX;
	TEdit *edtRLY;
	TPanel *Panel18;
	TEdit *edtCameraRL;
	TPanel *pnlCameraRL;
	TGroupBox *GroupBox9;
	TButton *btnStart;
	TButton *btnStop;
	TButton *btnSave;
	TGroupBox *GroupBox1;
	TSpeedButton *sbtnIndexPosSet;
	TSpeedButton *sbtnThetaPosMove;
	TSpeedButton *sbtnIndexPosMove;
	TSpeedButton *sbtnThetaPosSet;
	TEdit *edtIndex;
	TEdit *edtTheta;
	TPanel *Panel3;
	TRadioGroup *rgrpEnabled;
	TPanel *Panel2;
	TGroupBox *grboxFC;
	TSpeedButton *sbtnLinearSetFC;
	TSpeedButton *sbtnLinearMoveFC;
	TSpeedButton *sbtnCameraSetFC;
	TPanel *Panel1;
	TEdit *edtFCX;
	TEdit *edtFCY;
	TPanel *Panel4;
	TEdit *edtCameraFC;
	TPanel *Panel5;
	TGroupBox *grboxRC;
	TSpeedButton *sbtnLinearSetRC;
	TSpeedButton *sbtnLinearMoveRC;
	TSpeedButton *sbtnCameraSetRC;
	TPanel *Panel6;
	TEdit *edtRCX;
	TEdit *edtRCY;
	TPanel *Panel12;
	TEdit *edtCameraRC;
	TPanel *Panel13;
	TRadioGroup *rgrpTesterEnabled;
	TGroupBox *GroupBox11;
	TSpeedButton *sbtnCountReset;
	TPanel *Panel21;
	TEdit *edtFLCount;
	TEdit *edtRLCount;
	TPanel *Panel22;
	TPanel *Panel23;
	TEdit *edtFRCount;
	TEdit *edtRRCount;
	TPanel *Panel24;
	TPanel *Panel14;
	TEdit *edtMaxCounter;
	void __fastcall FormCreate(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall sbtnLinearSetFLClick(TObject *Sender);
	void __fastcall sbtnLinearSetRLClick(TObject *Sender);
	void __fastcall sbtnLinearSetFRClick(TObject *Sender);
	void __fastcall sbtnLinearSetRRClick(TObject *Sender);
	void __fastcall sbtnThetaPosSetClick(TObject *Sender);
	void __fastcall sbtnThetaPosMoveClick(TObject *Sender);
	void __fastcall sbtnIndexPosSetClick(TObject *Sender);
	void __fastcall sbtnIndexPosMoveClick(TObject *Sender);
	void __fastcall btnSaveClick(TObject *Sender);
	void __fastcall btnStopClick(TObject *Sender);
	void __fastcall btnStartClick(TObject *Sender);
	void __fastcall sbtnLinearSetFCClick(TObject *Sender);
	void __fastcall sbtnLinearSetRCClick(TObject *Sender);
	void __fastcall sbtnCountResetClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmGoldenPlate(TComponent* Owner);
	void LoadData() ;
	void SaveData() ;
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmGoldenPlate *frmGoldenPlate;
//---------------------------------------------------------------------------
#endif
