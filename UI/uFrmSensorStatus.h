//---------------------------------------------------------------------------

#ifndef uFrmSensorStatusH
#define uFrmSensorStatusH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <Vcl.Graphics.hpp>
#include <Vcl.Imaging.jpeg.hpp>
#include "uFmTemp.h"
//---------------------------------------------------------------------------
class TfrmSensorStatus : public TForm
{
__published:    // IDE-managed Components
    TTimer *Timer1;
	TGroupBox *GroupBox1;
	TPanel *pnl_VAC1;
	TPanel *pnl_VAC3;
	TPanel *pnl_VAC4;
	TPanel *pnl_VAC2;
	TPanel *pnl_CDA2;
	TPanel *pnl_AirFlowLimitFL;
	TPanel *pnl_AirFlowLimitFR;
	TImage *Img_ETCStatus;
	TPanel *pnl_LREMS;
	TPanel *pnl_RBLDoor;
	TPanel *pnl_RLEMS;
	TPanel *pnl_RBCDoor;
	TPanel *pnl_FBRDoor;
	TPanel *pnl_FBCDoor;
	TPanel *pnl_FBLDoor;
	TPanel *pnl_FrontRightDoor;
	TPanel *pnl_FrontLeftDoor;
	TPanel *pnl_FrontRightWindow;
	TPanel *pnl_OEMS;
	TPanel *pnl_FLEMS;
	TPanel *pnl_LLEMS;
	TPanel *pnl_RREMS;
	TPanel *pnl_Shutter;
	TPanel *pnl_RobotArmL;
	TPanel *pnl_RobotArmR;
	TPanel *pnl_VISFLDown;
	TPanel *pnl_VISFRDown;
	TPanel *pnl_StageLoad;
	TPanel *pnl_StageWork;
	TShape *shp_GlassExist1;
	TShape *shp_GlassExist3;
	TShape *shp_GlassExist4;
	TShape *shp_GlassExist2;
	TShape *shp_GlassExisLift2;
	TShape *shp_GlassExisLift1;
	TPanel *pnl_InitCheck;
	TPanel *pnl_VISFLUp;
	TPanel *pnl_VISFRUp;
	TPanel *pnl_VISRLUp;
	TPanel *pnl_VISRLDown;
	TPanel *pnl_VISRRUp;
	TPanel *pnl_VISRRDown;
	TLabel *lbl_GlassExisLift2;
	TLabel *lbl_GlassExisLift1;
	TLabel *Label3;
	TLabel *Label4;
	TTimer *tmr_ETCState;
	TPanel *pnl_VIS;
	TPanel *pnlESC_Value;
	TLabel *Label5;
	TGroupBox *grbox_TSTemp;
	TLabel *Label6;
	TPanel *pnl_FLTSTemp;
	TLabel *Label7;
	TPanel *pnl_FRTSTemp;
	TLabel *Label8;
	TPanel *pnl_RLTSTemp;
	TLabel *Label9;
	TPanel *pnl_RRTSTemp;
	TPanel *pnl_FREMS;
	TPanel *pnl_AirFlowLimitRL;
	TPanel *pnl_AirFlowLimitRR;
	TPanel *pnl_AutoMode;
	TPanel *Panel1;
	TPanel *Panel2;
	TPanel *Panel3;
	TPanel *pnlESC_MinValue;
	TLabel *Label10;
	TPanel *pnlESC_MaxValue;
	TLabel *Label11;
	TLabel *lbl_GlassExist2;
	TLabel *lbl_GlassExist1;
	TLabel *lbl_GlassExist4;
	TLabel *lbl_GlassExist3;
	TPanel *pnlFRIlluminance;
	TLabel *Label16;
	TLabel *Label17;
	TPanel *pnlRLIlluminance;
	TPanel *pnl_CDA1;
	TPanel *pnl_FrontLeftWindow;
	TPanel *pnlBot_Door_RR;
	TPanel *pnlBot_Door_RCR;
	TPanel *pnlBot_Door_RCL;
	TPanel *pnlBot_Door_R;
	TPanel *pnlBot_Door_L;
	TPanel *pnlBot_Door_F;
	TGroupBox *GroupBox2;
	TPanel *pnlRL_Edge;
	TImage *imgRL_Edge;
	TPanel *pnlRR_Edge;
	TImage *Image1;
	TPanel *pnlFR_Edge;
	TImage *Image2;
	TPanel *pnlFL_Edge;
	TImage *Image3;
	TPanel *pnl_EFU;
	TShape *shp_GlassExisLift3;
	TLabel *Label1;
	TLabel *Label2;
	TShape *shp_GlassExisLift4;
	TShape *shp_GlassExist5;
	TShape *shp_GlassExist7;
	TShape *shp_GlassExist6;
	TShape *shp_GlassExist8;
	TFmTempHumi *FmTempHumi1;
	TFmTempHumi *FmTempHumi2;
	TFmTempHumi *FmTempHumi3;
	TFmTempHumi *FmTempHumi4;
	TPanel *pnl_INFLEMS;
	TPanel *pnl_INFREMS;
	TPanel *pnl_INLEMS;
	TPanel *pnl_INREMS;
	TPanel *pnl_EBOX_OUT_EMS;
	TPanel *pnl_EBOX_IN_R_EMS;
	TPanel *pnl_EBOX_IN_L_EMS;
    void __fastcall FormResize(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
	void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall tmr_ETCStateTimer(TObject *Sender);
private:    // User declarations
	double ESD_Value;

	bool IOView(String IOName, TObject* obj, int ObjType, int TrueColor, int FalseColor);

public:     // User declarations
    __fastcall TfrmSensorStatus(TComponent* Owner);
    String ESCValueRead();
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmSensorStatus *frmSensorStatus;
//---------------------------------------------------------------------------
#endif
