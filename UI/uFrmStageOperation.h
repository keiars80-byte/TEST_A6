//---------------------------------------------------------------------------

#ifndef uFrmStageOperationH
#define uFrmStageOperationH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Graphics.hpp>
#include <Vcl.Imaging.pngimage.hpp>
#include <Vcl.StdCtrls.hpp>

#include "uCommon.h"
//---------------------------------------------------------------------------

struct _ExeCheck
{
    String Name;
    String Message;
};

//---------------------------------------------------------------------------
class TfrmStageOperation : public TForm
{
__published:    // IDE-managed Components
    TTimer *tmrMonitor;
	TImage *imgLeftArm;
	TLabel *lblDegree0;
	TLabel *lblDegree90;
	TLabel *lblDegree180;
	TLabel *lblDegree;
    TImage *imgStageView;
    TImage *imgGlassAngle;
	TImage *imgAlignPush;
	TImage *imgAlignPull;
	TLabel *lblAlignPull;
	TImage *imgGuidePush;
	TLabel *lblGuidePush;
	TImage *imgGuidePull;
	TLabel *lblGuidePull;
	TImage *imgClampDown;
	TImage *imgClampUp;
	TLabel *lblClampDown;
	TLabel *lblClampUp;
	TImage *imgShutterOpen;
	TLabel *lblShutterOpen;
	TImage *imgShutterClose;
	TLabel *lblShutterClose;
	TImage *imgLiftDown;
	TImage *imgLiftUp;
	TLabel *lblLiftUp;
	TLabel *lblLiftDown;
	TImage *imgVacuumOn;
	TImage *imgVacuumOff;
	TImage *imgVacuumBlow;
	TLabel *lblVacuumOn;
	TLabel *lblVacuumOff;
	TLabel *lblVacuumBlow;
	TImage *imgRL;
	TImage *imgRR;
	TImage *imgFL;
	TImage *imgFR;
	TLabel *lblFL;
	TLabel *lblFR;
	TLabel *lblRL;
	TLabel *lblRR;
	TImage *imgStagePush;
	TLabel *lblStagePush;
	TImage *imgStagePull;
	TLabel *lblStagePull;
	TImage *imgPreAlign;
	TImage *imgLoadPos;
	TImage *imgTestPos;
	TLabel *lblTestPos;
	TLabel *lblLoadPos;
	TLabel *lblPreAlign;
	TImage *imgRbtArmL;
	TImage *imgRbtArmR;
	TLabel *L;
	TLabel *Label1;
	TPanel *pnl_InitCheck;
	TImage *imgDebugInit;
	TPanel *pnlGrip;
	TImage *Image1;
	TGroupBox *grbox_TSTemp;
	TLabel *Label2;
	TLabel *Label3;
	TLabel *Label4;
	TLabel *Label5;
	TPanel *pnl_FLTSTemp;
	TPanel *pnl_FRTSTemp;
	TPanel *pnl_RLTSTemp;
	TPanel *pnl_RRTSTemp;
	TLabel *lblAlignPush;
	TPanel *Panel4;
	TPanel *Panel5;
	TPanel *Panel6;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall FormResize(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall tmrMonitorTimer(TObject *Sender);
	void __fastcall imgAlignPushClick(TObject *Sender);
	void __fastcall imgAlignPullClick(TObject *Sender);
	void __fastcall imgGuidePushClick(TObject *Sender);
	void __fastcall imgClampDownClick(TObject *Sender);
	void __fastcall imgGuidePullClick(TObject *Sender);
	void __fastcall imgClampUpClick(TObject *Sender);
	void __fastcall imgShutterOpenClick(TObject *Sender);
	void __fastcall imgShutterCloseClick(TObject *Sender);
	void __fastcall imgVacuumOnClick(TObject *Sender);
	void __fastcall imgVacuumOffClick(TObject *Sender);
	void __fastcall imgVacuumBlowClick(TObject *Sender);
	void __fastcall imgStagePushClick(TObject *Sender);
	void __fastcall imgStagePullClick(TObject *Sender);
	void __fastcall imgLiftUpClick(TObject *Sender);
	void __fastcall imgLiftDownClick(TObject *Sender);
	void __fastcall imgTestPosClick(TObject *Sender);
	void __fastcall imgLoadPosClick(TObject *Sender);
	void __fastcall imgPreAlignClick(TObject *Sender);
	void __fastcall imgDebugInitClick(TObject *Sender);

private:

	TCriticalSection 	*ImageCR;
	String OldAngleImage;

	bool   Flag_Head[MAX_HEAD];

	bool   Flag_GuidePush;
	bool   Flag_GuidePull;
	bool   Flag_AlignPush;
	bool   Flag_AlignPull;
	bool   Flag_ClampUp;
	bool   Flag_ClampDown;

	bool   Flag_LiftUp;
	bool   Flag_LiftDown;

	bool   Flag_ShutterOpen;
	bool   Flag_ShutterClose;

	bool   Flag_StagePush;
	bool   Flag_StagePull;

	bool   Flag_LoadReady;
	bool   Flag_TestReady;

	bool   FlagVacuumOn;
	bool   FlagVacuumOff;
	bool   FlagVacuumBlow;

	bool   gbFlag_RbtArmL;
	bool   gbFlag_RbtARmR;
	bool   gbFlag_RbtArmL_Init;
	bool   gbFlag_RbtArmR_Init;


private:    // User declarations

	void __fastcall LoadImage(TImage* img, String Name);

	void __fastcall Display_Status_Clamp();
	void __fastcall Display_Status_Shutter();
	void __fastcall Display_Status_Stage();
	void __fastcall Display_Status_Head();
	void __fastcall Display_Status_Vacuum();
	void __fastcall Display_Status_Lift();
	void __fastcall Display_Status_Glass();
	void __fastcall Display_Status_RobotArm();
	void __fastcall Display_Status_ReadyButton();
	void __fastcall Display_Status_TLTS();


public:     // User declarations
	__fastcall TfrmStageOperation(TComponent* Owner);
	void ControlRounded(TWinControl *Control, int RoundPer ) ;


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmStageOperation *frmStageOperation;
//---------------------------------------------------------------------------
#endif
