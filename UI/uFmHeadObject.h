//---------------------------------------------------------------------------

#ifndef uFmHeadObjectH
#define uFmHeadObjectH
//---------------------------------------------------------------------------
#include "cspin.h"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------

enum _HeadSelect { hdmFrontLeft, hdmFrontRight, hdmRearLeft, hdmRearRight };

//---------------------------------------------------------------------------
class TfmHeadObject : public TFrame
{
__published:    // IDE-managed Components
    TPanel *pnlXY;
    TPanel *Panel1;
    TPanel *Panel2;
    TSpeedButton *btnLeftTop;
    TSpeedButton *btnUp;
    TSpeedButton *btnLeftUp;
    TPanel *Panel3;
    TSpeedButton *btnRightDown;
    TSpeedButton *btnDown;
    TSpeedButton *btnRightUp;
    TPanel *Panel4;
    TSpeedButton *btnLeft;
    TSpeedButton *spdbtnLinearSpd;
    TSpeedButton *btnRight;
    TTrackBar *sldLinSpeed;
	TPanel *Panel6;
    TSpeedButton *btnCameraNeg;
    TSpeedButton *btnCameraSpd;
    TSpeedButton *btnCameraPos;
    TTrackBar *sldCamera;
    TPanel *Panel7;
    TSpeedButton *btnProberNeg;
    TSpeedButton *btnProbeSpd;
    TSpeedButton *btnProberPos;
    TTrackBar *sldProber;
    TPanel *pnlPosition;
    TTimer *tmrMonitor;
    TPanel *pnlTipMotor;
    TSpeedButton *btnProberPinNeg;
    TSpeedButton *btnPinSpd;
    TSpeedButton *btnProberPinPos;
    TTrackBar *sldPin;
    TPanel *pnlName;
    TPageControl *PageControl1;
    TTabSheet *TabSheet2;
	TSpeedButton *sbtnCmrReady;
	TSpeedButton *sbtnCmrAutoFocus;
    TSpeedButton *btnContact;
    TSpeedButton *btnContactReady;
    TSpeedButton *btnSeparate;
    TSpeedButton *btnTipMotorReady;
    TPanel *Panel15;
    TPanel *Panel16;
    TEdit *edtYCalcPosition;
    TEdit *edtXCalcPosition;
    TPanel *Panel5;
    TEdit *edtYDistance;
    TEdit *edtXDistance;
    TPanel *Panel11;
    TCheckBox *chkCalc;
    TTabSheet *TabSheet5;
    TPanel *Panel17;
    TPanel *Panel18;
    TEdit *edtYNewPos;
    TEdit *edtXNewPos;
    TPanel *Panel12;
    TPanel *Panel13;
    TPanel *Panel14;
    TEdit *edtPinNewPos;
    TEdit *edtProber;
    TEdit *edtCamera;
    TSpeedButton *btnMove;
    TSpeedButton *btnCameraMove;
    TSpeedButton *btnProberMove;
    TSpeedButton *btnPinMove;
    TPanel *pnlALFLDistance;
    TPanel *Panel8;
    TEdit *edtYPosition;
    TEdit *edtXPosition;
    TEdit *edtZCamera;
    TEdit *edtZProber;
    TEdit *edPinPos;
    TPanel *Panel19;
    TPanel *Panel20;
    TPanel *Panel21;
    TPanel *Panel22;
    TCSpinEdit *speOverride;
    TSpeedButton *btnOverrideDown;
    TSpeedButton *btnOverrideUp;
    TSpeedButton *btnAllStop;
    TShape *shpEdgeSensor;
    TSpeedButton *btnCameraSet;
    TSpeedButton *btnProberSet;
    TSpeedButton *btnPinSet;
    TSpeedButton *btnLinearSet;
    TCheckBox *chkLinSpeedFix;
    TEdit *edtLinSpeedFix;
    TSpeedButton *btnLinSpeedSetH;
    TSpeedButton *btnLinSpeedSetM;
    TSpeedButton *btnLinSpeedSetL;
    TSpeedButton *btnLinSpeedSetV;
	TPanel *pnlCameraNegLimit;
	TPanel *pnlCameraPosLimit;
	TPanel *pnlProbeNegLimit;
	TPanel *pnlProbePosLimit;
	TPanel *pnlPinNegative;
	TPanel *pnlPinPositive;
	TSpeedButton *sbtnCmrInit;
	TSpeedButton *sbtnTipInit;
	TSpeedButton *sbtnProberHome;
	TSpeedButton *sbtnCmrDown;
	TCSpinEdit *CSpinEdit1;
	TSpeedButton *sbtnCmrUp;
	TTabSheet *tabRelative;
	TPanel *Panel9;
	TEdit *edtRvMoveX;
	TEdit *edtRvMoveY;
	TPanel *Panel10;
	TCheckBox *chkRelativJogMove;
	TSpeedButton *sbtnCopyRelative;
	TCheckBox *chkInterlockSkip;
	TPanel *pnlMaxSpeed;
	TSpeedButton *SpeedButton1;
    void __fastcall tmrMonitorTimer(TObject *Sender);
    void __fastcall btnLeft1MouseDown(TObject *Sender, TMouseButton Button,
                                      TShiftState Shift, int X, int Y);
    void __fastcall btnRightMouseDown(TObject *Sender, TMouseButton Button,
                                      TShiftState Shift, int X, int Y);
    void __fastcall btnLeftMouseDown(TObject *Sender, TMouseButton Button,
                                     TShiftState Shift, int X, int Y);
    void __fastcall btnDownMouseDown(TObject *Sender, TMouseButton Button,
                                     TShiftState Shift, int X, int Y);
    void __fastcall btnDownMouseUp(TObject *Sender, TMouseButton Button,
                                   TShiftState Shift, int X, int Y);
    void __fastcall btnLeftMouseUp(TObject *Sender, TMouseButton Button,
                                   TShiftState Shift, int X, int Y);
    void __fastcall btnUpMouseDown(TObject *Sender, TMouseButton Button,
                                   TShiftState Shift, int X, int Y);
    void __fastcall btnLeftTopMouseDown(TObject *Sender, TMouseButton Button,
                                        TShiftState Shift, int X, int Y);
    void __fastcall btnLeftUpMouseDown(TObject *Sender, TMouseButton Button,
                                       TShiftState Shift, int X, int Y);
    void __fastcall btnRightDownMouseDown(TObject *Sender, TMouseButton Button,
                                          TShiftState Shift, int X, int Y);
    void __fastcall btnRightUpMouseDown(TObject *Sender, TMouseButton Button,
                                        TShiftState Shift, int X, int Y);
    void __fastcall btnXYMouseUp(TObject *Sender, TMouseButton Button,
                                 TShiftState Shift, int X, int Y);
    void __fastcall spdbtnLinearSpdClick(TObject *Sender);
    void __fastcall btnCameraSpdClick(TObject *Sender);
    void __fastcall btnProbeSpdClick(TObject *Sender);
    void __fastcall btnCameraNegMouseDown(TObject *Sender, TMouseButton Button,
                                          TShiftState Shift, int X, int Y);
    void __fastcall btnCameraPosMouseDown(TObject *Sender, TMouseButton Button,
                                          TShiftState Shift, int X, int Y);
    void __fastcall btnProberPosMouseDown(TObject *Sender, TMouseButton Button,
                                          TShiftState Shift, int X, int Y);
    void __fastcall btnProberNegMouseDown(TObject *Sender, TMouseButton Button,
                                          TShiftState Shift, int X, int Y);
    void __fastcall btnCameraMouseUp(TObject *Sender, TMouseButton Button,
                                     TShiftState Shift, int X, int Y);
    void __fastcall btnProberMouseUp(TObject *Sender, TMouseButton Button,
                                     TShiftState Shift, int X, int Y);
    void __fastcall btnMoveClick(TObject *Sender);
    void __fastcall btnCameraMoveClick(TObject *Sender);
    void __fastcall btnProberMoveClick(TObject *Sender);
    void __fastcall chkCalcClick(TObject *Sender);
    void __fastcall btnProberPinPosMouseDown(TObject *Sender, TMouseButton Button,
            TShiftState Shift, int X, int Y);
    void __fastcall btnProberPinNegMouseDown(TObject *Sender, TMouseButton Button,
            TShiftState Shift, int X, int Y);
    void __fastcall btnPinSpdClick(TObject *Sender);
    void __fastcall btnProberPinPosMouseUp(TObject *Sender, TMouseButton Button,
                                           TShiftState Shift, int X, int Y);
    void __fastcall btnAllStopClick(TObject *Sender);
    void __fastcall btnPinMoveClick(TObject *Sender);
    void __fastcall sbtnCmrAutoFocusClick(TObject *Sender);
    void __fastcall btnSeparateClick(TObject *Sender);
    void __fastcall btnContactClick(TObject *Sender);
    void __fastcall sbtnCmrReadyClick(TObject *Sender);
    void __fastcall btnTipMotorReadyClick(TObject *Sender);
    void __fastcall btnOverrideDownClick(TObject *Sender);
    void __fastcall btnOverrideUpClick(TObject *Sender);
    void __fastcall chkRelativJogMoveClick(TObject *Sender);
    void __fastcall btnLinearSetClick(TObject *Sender);
    void __fastcall btnCameraSetClick(TObject *Sender);
    void __fastcall btnProberSetClick(TObject *Sender);
    void __fastcall btnPinSetClick(TObject *Sender);
    void __fastcall btnLinSpeedSetHClick(TObject *Sender);
    void __fastcall btnLinSpeedSetMClick(TObject *Sender);
    void __fastcall btnLinSpeedSetVClick(TObject *Sender);
    void __fastcall btnLinSpeedSetLClick(TObject *Sender);
	void __fastcall sbtnCmrInitClick(TObject *Sender);
	void __fastcall sbtnProberHomeClick(TObject *Sender);
	void __fastcall btnContactReadyClick(TObject *Sender);
	void __fastcall sbtnTipInitClick(TObject *Sender);
	void __fastcall sbtnCmrDownClick(TObject *Sender);
	void __fastcall sbtnCmrUpClick(TObject *Sender);
	void __fastcall sbtnCopyRelativeClick(TObject *Sender);
	void __fastcall SpeedButton1Click(TObject *Sender);


private:    // User declarations

	String XMotorName;
	String YMotorName;
	String ZProberName;
	String ZCameraName;
	String TipMotorName ;

	String CameraPushName;
    String CameraPullName;
    String EdgeSensorName;
	String FocusReadyName ;
	String TipReadyName;
	String TipAvoidName;
    String Contact;

    _HeadSelect  HeadSelect;

    float XLimitNegative, XLimitPositive;
    float YLimitNegative, YLimitPositive;

	float XCalcOrigin, YCalcOrigin;
	String ContactName, SeparateName, ReadyName;
    String FocusName;
 

private :

	bool FGetFrontLeft();
	bool FGetFrontRight();
	bool FGetRearLeft();
	bool FGetRearRight();

	void FSetFrontLeft(bool ModeOn);
	void FSetFrontRight(bool ModeOn);
	void FSetRearLeft(bool ModeOn);
	void FSetRearRight(bool ModeOn);

	void LinearDefaultSet();
    void CameraDefaultSet();
    void ProberDefaultSet();
    bool CheckXYInterlockSafe();
    String LogInterlock;
	void SetDefaultSpeed();

	void SetLinearSpeed();
	void SetPinSpeed();
	void SetProberSpeed();
	void SetCameraSpeed();

    void MaintMode_Button();
public:
	__fastcall TfmHeadObject(TComponent* Owner);
	void TfmHeadObject::InitGrid();

	__property bool FrontLeft   = {write = FSetFrontLeft    , read = FGetFrontLeft};
	__property bool FrontRight  = {write = FSetFrontRight   , read = FGetFrontRight};
	__property bool RearLeft    = {write = FSetRearLeft     , read = FGetRearLeft};
	__property bool RearRight   = {write = FSetRearRight    , read = FGetRearRight};

};
//---------------------------------------------------------------------------
extern PACKAGE TfmHeadObject *fmHeadObject;
//---------------------------------------------------------------------------
#endif
