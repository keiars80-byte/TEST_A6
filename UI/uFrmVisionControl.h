//---------------------------------------------------------------------------

#ifndef uFrmVisionControlH
#define uFrmVisionControlH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfrmVisionControl : public TForm
{
__published:    // IDE-managed Components
    TPageControl *PageControl1;
    TTabSheet *TabSheet1;
    TTabSheet *TabSheet2;
    TRadioGroup *rgrpAction;
    TRadioGroup *rgrpCamera;
    TRadioGroup *rgrpMotion;
    TSpeedButton *btnStart;
    TSpeedButton *btnClose;
    TPanel *pnlRecipe;
    TPanel *pnlRunCount;
    TTimer *tmrMove;
    TPanel *Panel1;
    TPanel *pnlFLTegBright;
    TPanel *pnl2;
    TTrackBar *tbarDataIlluminator;
    TEdit *edtFL;
    TSpeedButton *sbtnFLTegBright;
    TPanel *Panel2;
    TSpeedButton *SpeedButton1;
    TPanel *Panel3;
    TPanel *Panel4;
    TTrackBar *tbarGateIlluminator;
	TEdit *edtFC;
    TPanel *Panel5;
    TSpeedButton *SpeedButton2;
    TPanel *Panel6;
    TPanel *Panel7;
    TTrackBar *tbarPixelIlluminator;
	TEdit *edtFR;
    TPanel *Panel8;
    TSpeedButton *SpeedButton3;
    TPanel *Panel9;
    TPanel *Panel10;
    TTrackBar *tbarTEGIlluminator;
	TEdit *edtRL;
    TPanel *Panel11;
    TSpeedButton *SpeedButton4;
    TPanel *Panel12;
    TPanel *Panel13;
    TTrackBar *tbarC8Illuminator;
    TEdit *edtC8;
    TPanel *Panel14;
    TSpeedButton *SpeedButton5;
    TPanel *Panel15;
    TPanel *Panel16;
    TTrackBar *tbarC7Illuminator;
    TEdit *edtC7;
    TPanel *Panel17;
    TSpeedButton *SpeedButton6;
    TPanel *Panel18;
    TPanel *Panel19;
    TTrackBar *tbarC6Illuminator;
	TEdit *edtRR;
    TPanel *Panel20;
    TSpeedButton *SpeedButton7;
    TPanel *Panel21;
    TPanel *Panel22;
    TTrackBar *tbarC5Illuminator;
	TEdit *edtRC;
	TRadioGroup *rgrpSaveType;
	TPanel *pnlFileName;
	TPanel *Panel24;
	TEdit *edtFileName;
	TComboBox *cboxVisionRecipe;
	TEdit *edtEditName;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall btnCloseClick(TObject *Sender);
    void __fastcall rgrpActionClick(TObject *Sender);
    void __fastcall btnStartClick(TObject *Sender);
    void __fastcall tmrMoveTimer(TObject *Sender);
    void __fastcall tbarDataIlluminatorChange(TObject *Sender);
    void __fastcall tbarGateIlluminatorChange(TObject *Sender);
    void __fastcall tbarPixelIlluminatorChange(TObject *Sender);
    void __fastcall tbarTEGIlluminatorChange(TObject *Sender);
    void __fastcall sbtnFLTegBrightClick(TObject *Sender);
    void __fastcall SpeedButton1Click(TObject *Sender);
    void __fastcall SpeedButton2Click(TObject *Sender);
    void __fastcall SpeedButton3Click(TObject *Sender);
    void __fastcall SpeedButton7Click(TObject *Sender);
    void __fastcall tbarC5IlluminatorChange(TObject *Sender);
    void __fastcall tbarC6IlluminatorChange(TObject *Sender);
    void __fastcall tbarC7IlluminatorChange(TObject *Sender);
    void __fastcall tbarC8IlluminatorChange(TObject *Sender);
    void __fastcall SpeedButton6Click(TObject *Sender);
    void __fastcall SpeedButton5Click(TObject *Sender);
    void __fastcall SpeedButton4Click(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);



private :
    String XAxis, YAxis;
    String JobName;
    int    SelCamera;

private:    // User declarations
    void AutoFocus();
    void GlassAlignMark();
	void TEGroupSearch();
	void TEGSubSiteSearch();


    void PadSearch();
    void RecipeLoad();
    void SaveImage();
	void UMSearch();

	void ModelRange();
	void SearchRange();
	void ScreenClear();
	void ModelSave();

	void InitVisionRecipe();

	void BlobImgSave_T();
	void BlobImgSave_S();
	void Blob();

public:     // User declarations
    __fastcall TfrmVisionControl(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmVisionControl *frmVisionControl;
//---------------------------------------------------------------------------
#endif
