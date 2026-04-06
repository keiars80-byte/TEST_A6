//---------------------------------------------------------------------------

#ifndef uFmJogStageObjectH
#define uFmJogStageObjectH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfmJogStageObject : public TFrame
{
__published:    // IDE-managed Components
	TPanel *pnlName;
	TPanel *pnlThetaControl;
	TPanel *Panel6;
	TPanel *Panel7;
	TPanel *Panel8;
	TPanel *Panel9;
	TSpeedButton *btnThetaNeg;
	TSpeedButton *sbtnThetaSpeedSet;
	TSpeedButton *btnThetaPos;
	TTrackBar *sldTheta;
	TPanel *pnlTheta0;
	TPanel *pnlThetaLoad;
	TPanel *pnlTheta90;
	TPanel *pnlTheta180;
	TPanel *pnlTheta270;
	TEdit *edtThetaPosition;
	TPanel *Panel28;
	TPanel *pnlThetaNegative;
	TPanel *pnlThetaPositive;
	TPanel *pnlIndexContorl;
	TPanel *pnlIndexJogBack;
	TPanel *Panel3;
	TPanel *Panel4;
	TPanel *Panel10;
	TSpeedButton *btnIndexNeg;
	TSpeedButton *sbtnStageSpeedSet;
	TSpeedButton *btnIndexPos;
	TTrackBar *sldStage;
	TPanel *pnlAngle0;
	TPanel *pnlAngle90;
	TPanel *pnlAngle180;
	TPanel *pnlAngle270;
	TPanel *pnlAngleTransfer;
	TEdit *edtStagePosition;
	TEdit *edtStageEncoder;
	TPanel *Panel26;
	TPanel *Panel27;
	TPanel *pnlStageNegative;
	TPanel *pnlStagePositive;
	TPageControl *pgLiftControl;
	TTabSheet *TabSheet1;
	TSpeedButton *btnIndexMove;
	TSpeedButton *btnThetaMove;
	TSpeedButton *btnIndexPosSet;
	TSpeedButton *btnThetaSet;
	TSpeedButton *btnLiftMove;
	TSpeedButton *btnLiftSet;
	TPanel *pnlNameIndex;
	TPanel *pnlNameTheta;
	TEdit *edtThetaNewPos;
	TEdit *edtIndexNewPos;
	TPanel *pnlNameLift;
	TEdit *edtLiftNewPos;
	TTabSheet *TabSheet2;
	TSpeedButton *btnIndexRelativeMove;
        TSpeedButton *sbtnThetaRMove;
	TPanel *pnlName2Index;
	TPanel *pnlName2Theta;
	TEdit *edtThetaRelativeMove;
	TEdit *edtIndexRelativeMove;
	TTimer *tmrView;
	TPanel *pnlName2Lift;
	TEdit *edtLiftRelativeMove;
        TSpeedButton *sbtnLiftRMove;
	TSpeedButton *btnServoOff;
	TSpeedButton *btnServoOn;
	TSpeedButton *sbtnIndexHome;
	TSpeedButton *sbtnThetaHome;
	TPanel *Panel11;
	TSpeedButton *btnLiftBrake;
	TShape *shpLiftEnable;
	TSpeedButton *sbtn_LiftHomeMove;
	TSpeedButton *sbtn_LiftUpMove;
	TSpeedButton *sbtn_LiftDownMove;
	TSpeedButton *sbtn_LiftStop;
	TEdit *edtLiftPosition1;
	TPanel *pnllLiftLPos;
	TPanel *pnlLiftPositive1;
	TPanel *pnlLiftNegative1;
	TPanel *pnlName2;
	TEdit *edtLiftPosition2;
	TPanel *pnlLiftPositive2;
	TPanel *pnlLiftNegative2;
	TEdit *edtLiftPositionEP1;
	TEdit *edtLiftPositionEP2;
	TPanel *pnllLiftEPos;
	TSpeedButton *btnLiftPos;
	TSpeedButton *sbtnLiftSpeedSet;
	TSpeedButton *btnLiftNeg;
	TTrackBar *sldLift;
	TSpeedButton *SpeedButton1;
    void __fastcall tmrViewTimer(TObject *Sender);
    void __fastcall pnlAngle0Click(TObject *Sender);
    void __fastcall btnIndexNegMouseDown(TObject *Sender, TMouseButton Button,
                                         TShiftState Shift, int X, int Y);
    void __fastcall btnIndexPosMouseDown(TObject *Sender, TMouseButton Button,
                                         TShiftState Shift, int X, int Y);
    void __fastcall btnStageMouseUP(TObject *Sender, TMouseButton Button,
                                    TShiftState Shift, int X, int Y);
    void __fastcall sbtnStageSpeedSetClick(TObject *Sender);
    void __fastcall pnlAngle90Click(TObject *Sender);
    void __fastcall btnThetaNegMouseDown(TObject *Sender, TMouseButton Button,
                                         TShiftState Shift, int X, int Y);
    void __fastcall btnThetaPosMouseDown(TObject *Sender, TMouseButton Button,
                                         TShiftState Shift, int X, int Y);
    void __fastcall btnThetaMouseUp(TObject *Sender, TMouseButton Button,
                                    TShiftState Shift, int X, int Y);
    void __fastcall sbtnThetaSpeedSetClick(TObject *Sender);
    void __fastcall pnlAngle180Click(TObject *Sender);
    void __fastcall pnlAngle270Click(TObject *Sender);
    void __fastcall pnlAngleTransferClick(TObject *Sender);
    void __fastcall btnIndexMoveClick(TObject *Sender);
    void __fastcall btnThetaMoveClick(TObject *Sender);
    void __fastcall btnServoOnClick(TObject *Sender);
    void __fastcall btnServoOffClick(TObject *Sender);
    void __fastcall sbtnIndexHomeClick(TObject *Sender);
    void __fastcall pnlTheta0Click(TObject *Sender);
    void __fastcall pnlTheta90Click(TObject *Sender);
    void __fastcall pnlTheta180Click(TObject *Sender);
    void __fastcall pnlTheta270Click(TObject *Sender);
    void __fastcall pnlThetaLoadClick(TObject *Sender);
	void __fastcall btnLiftMoveClick(TObject *Sender);
	void __fastcall sbtnThetaHomeClick(TObject *Sender);
	void __fastcall sbtnLiftRMoveClick(TObject *Sender);
	void __fastcall btnIndexRelativeMoveClick(TObject *Sender);
	void __fastcall sbtnThetaRMoveClick(TObject *Sender);
	void __fastcall sbtn_LiftHomeMoveClick(TObject *Sender);
	void __fastcall sbtn_LiftUpMoveClick(TObject *Sender);
	void __fastcall sbtn_LiftDownMoveClick(TObject *Sender);
	void __fastcall sbtn_LiftStopClick(TObject *Sender);
	void __fastcall btnLiftBrakeClick(TObject *Sender);
	void __fastcall sbtnLiftSpeedSetClick(TObject *Sender);
	void __fastcall btnLiftPosMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall btnLiftPosMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall btnLiftNegMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall btnLiftNegMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall btnIndexPosSetClick(TObject *Sender);
	void __fastcall btnThetaSetClick(TObject *Sender);
	void __fastcall btnLiftSetClick(TObject *Sender);
	void __fastcall SpeedButton1Click(TObject *Sender);
private:    // User declarations
    String StageName;
	String ThetaName;
	String LiftName1;
	String LiftName2;
	String LogInterlock;

	void SetSpeedIndex();
	void SetSpeedTheta();
	void SetSpeedLift();

	void StageDefaultSet();
	void ThetaDefaultSet();
	void LiftDefaultSet();

	bool CheckInterlockSafe();
	bool CheckLiftInterlockSafe();

	void LiftUI_Init();

public:     // User declarations
	__fastcall TfmJogStageObject(TComponent* Owner);

};
//---------------------------------------------------------------------------
extern PACKAGE TfmJogStageObject *fmJogStageObject;
//---------------------------------------------------------------------------
#endif
