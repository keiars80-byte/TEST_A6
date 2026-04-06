//---------------------------------------------------------------------------

#ifndef uFrmAlignControlH
#define uFrmAlignControlH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>

#include "uXMLAlignData.h"
#include <Vcl.Graphics.hpp>

/**
	@brief Align 위치값 입력 및 Aling 동작을 위한 UI 
*/

//---------------------------------------------------------------------------
class TfrmAlignControl : public TForm
{
__published:    // IDE-managed Components
    TPageControl *pgDataGrid;
    TTabSheet *TabSheet1;
    TTabSheet *TabSheet2;
	TGroupBox *GroupBox2;
    TPanel *Panel2;
	TEdit *edtAlignMarkFLX1;
	TEdit *edtAlignMarkFLY1;
    TPanel *Panel9;
	TSpeedButton *btnFLSet1;
	TSpeedButton *btnFLMove1;
    TGroupBox *GroupBox6;
    TPanel *Panel6;
    TEdit *edtAlignJudge;
    TGroupBox *GroupBox8;
	TSpeedButton *sbtnAlignSave;
    TGroupBox *GroupBox7;
	TSpeedButton *sbtnAlignNew;
	TSpeedButton *sbtnAlignOpen;
	TSpeedButton *sbtnAlignDelete;
    TPanel *Panel5;
	TEdit *edtAlignMarkLDistanceY;
	TSpeedButton *btnDistanceSetY;
	TSpeedButton *btnDistanceMoveY;
    TRadioGroup *rdoStageAngle;
	TGroupBox *GroupBox3;
	TSpeedButton *btnIndexSet;
	TSpeedButton *btnIndexMove;
	TSpeedButton *btnThethSet;
	TSpeedButton *btnThetaMove;
	TPanel *Panel1;
	TEdit *edtIndexPos;
	TPanel *Panel4;
	TEdit *edtThetaPos;
	TSpeedButton *btnIndexOn;
	TSpeedButton *btnIndexOff;
	TGroupBox *GroupBox4;
	TSpeedButton *btnRecipeLoad;
	TSpeedButton *btnFLSearch;
	TPanel *Panel3;
	TGroupBox *GroupBox1;
	TButton *btnOneHDAlign;
	TButton *btnTwoHDAlign;
	TButton *btnAlignStop;
	TPanel *Panel7;
	TPanel *Panel8;
	TEdit *edtAlignMarkFLY2;
	TEdit *edtAlignMarkFLX2;
	TSpeedButton *btnFLSet2;
	TSpeedButton *btnFLMove2;
	TSpeedButton *btnMakeIndexAlign;
	TSpeedButton *sbtnMakeIndex;
	TEdit *edtMakeIndex;
	TPanel *Panel10;
	TPanel *Panel11;
	TEdit *edtAlignMarkLDistanceX;
	TSpeedButton *btnDistanceSetX;
	TSpeedButton *btnDistanceMoveX;
	TPanel *Panel12;
	TPanel *Panel13;
	TEdit *edtAlignMarkFLX3;
	TEdit *edtAlignMarkFLY3;
	TSpeedButton *btnFLSet3;
	TSpeedButton *btnFLMove3;
	TComboBox *cboxVisionRecipe;
	TPanel *pnlAlignName;
	TRadioGroup *rdoGlassType;
	TSpeedButton *btnFLAutofocus;
	TTimer *Timer1;
	TPanel *Panel14;
	TPanel *pnlFull_0;
	TPanel *pnlFull_90;
	TPanel *pnlHalf_0;
	TPanel *pnlHalf_90;
	TPanel *pnlHalf_180;
	TPanel *pnlHalf_270;
	TMemo *Memo1;
	TPanel *Panel15;
	TEdit *edtFLRLX;
	TCheckBox *chkFLRLX;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall sbtnAlignOpenClick(TObject *Sender);
    void __fastcall sbtnAlignDeleteClick(TObject *Sender);
    void __fastcall sbtnAlignSaveClick(TObject *Sender);
    void __fastcall btnFLSet1Click(TObject *Sender);
    void __fastcall btnFLMove1Click(TObject *Sender);
    void __fastcall btnTwoHDAlignClick(TObject *Sender);
    void __fastcall btnOneHDAlignClick(TObject *Sender);
    void __fastcall btnAlignStopClick(TObject *Sender);
    void __fastcall sbtnMakeIndexClick(TObject *Sender);
    void __fastcall btnDistanceSetYClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall btnDistanceMoveYClick(TObject *Sender);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall btnIndexOnClick(TObject *Sender);
	void __fastcall btnIndexOffClick(TObject *Sender);
	void __fastcall btnIndexSetClick(TObject *Sender);
	void __fastcall btnThethSetClick(TObject *Sender);
	void __fastcall btnIndexMoveClick(TObject *Sender);
	void __fastcall btnThetaMoveClick(TObject *Sender);
	void __fastcall btnFLSet2Click(TObject *Sender);
	void __fastcall btnFLMove2Click(TObject *Sender);
	void __fastcall btnMakeIndexAlignClick(TObject *Sender);
	void __fastcall btnDistanceSetXClick(TObject *Sender);
	void __fastcall btnDistanceMoveXClick(TObject *Sender);
	void __fastcall btnFLSet3Click(TObject *Sender);
	void __fastcall btnFLMove3Click(TObject *Sender);
	void __fastcall btnFLSearchClick(TObject *Sender);
	void __fastcall btnRecipeLoadClick(TObject *Sender);
	void __fastcall sbtnAlignNewClick(TObject *Sender);
//	void __fastcall tmrViewButtonTimer(TObject *Sender);
	void __fastcall rdoGlassTypeClick(TObject *Sender);
	void __fastcall btnFLAutofocusClick(TObject *Sender);
	void __fastcall rdoStageAngleClick(TObject *Sender);


private:    // User declarations
	void InitVisionRecipe(); // Kevin add : Vision Recipe Selection

	/**
		@brief Align data Object, auto 동작에 영향을 주지 않도록 별도 생성
	*/
	_XMLAlignData *AlignSetup;

	/**
		@brief Align data 를 각 Component 에 대입
		@see AlignSetup
	*/
	void LoadData();

	/**
		@brief 각 Component 에 데이터를 AlignSetup 객체에 대입
		@see AlignSetup
	*/
	void SaveData();

	String InterlockMsg;

	void GlassPanel();


public:     // User declarations
	__fastcall TfrmAlignControl(TComponent* Owner);

	/**
		@brief 기존에 입력한 데이터 불러오기
	*/
	void Open(String RecipePath);

	/**
		@brief Manual 조작시 interlock check 함수
	*/
	bool CheckXYInterlockSafe();


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmAlignControl *frmAlignControl;
//---------------------------------------------------------------------------
#endif
