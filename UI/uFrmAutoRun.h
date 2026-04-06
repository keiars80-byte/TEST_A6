//---------------------------------------------------------------------------

#ifndef uFrmAutoRunH
#define uFrmAutoRunH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Graphics.hpp>
#include <Vcl.Imaging.pngimage.hpp>
#include <Vcl.StdCtrls.hpp>

#define UM_CONNECTION (WM_USER + 101) // ui update  ¿ë User Message

#define UM_AUTORUN_START (WM_USER + 1004)
#define UM_AUTORUN_STOP (WM_USER + 1005)

#define SM_CIM_CONN            1       //
#define SM_CIM_DISCON          2       //

#define SM_VISION_CONN            10       //
#define SM_VISION_DISCON          11       //

#define SM_TESTER_CONN            20       //
#define SM_TESTER_DISCON          21       //

#define SM_BC_CONN				30		//
#define SM_BC_DISCON			31		//


//---------------------------------------------------------------------------
class TfrmAutoRun : public TForm
{
__published:    // IDE-managed Components
	TTimer *tmrAutoRun;
	TPanel *pnlView;
	TPanel *Panel21;
	TPanel *pnlRunStatus;
	TPanel *Panel7;
	TImage *imgTester;
	TImage *imgCIM;
	TImage *imgVision;
	TLabel *Label8;
	TLabel *lblCIMConnection;
	TLabel *lblTester;
	TLabel *lblVision;
	TPanel *Panel16;
	TImage *imgOffline;
	TImage *imgOnline;
	TLabel *lblOffLine;
	TLabel *lblOnline;
	TPanel *Panel13;
	TImage *imgStart;
	TImage *imgStop;
	TLabel *Label6;
	TLabel *Label7;
	TLabel *Label9;
	TImage *imgMoveToAvoid;
	TLabel *Label3;
	TPanel *pnlClock;
	TPanel *PanelInfo;
	TPanel *Panel1;
	TPanel *pnlStartTime;
	TPanel *Panel2;
	TPanel *Panel3;
	TPanel *pnlUserName;
	TPanel *Panel5;
	TPanel *pnlUserIDBack;
	TPanel *pnlUser;
	TPanel *Panel8;
	TPanel *Panel12;
	TPanel *pnlOnline;
	TPanel *Panel14;
	TPanel *Panel15;
	TPanel *pnlState;
	TPanel *Panel17;
	TPanel *pnlMeaInfor;
	TPanel *Panel23;
	TPanel *pnlSlotNo_A;
	TPanel *Panel25;
	TPanel *Panel29;
	TPanel *pnlPPID_A;
	TPanel *Panel31;
	TPanel *Panel32;
	TPanel *Panel34;
	TPanel *pnlGlassID_A;
	TPanel *PanelLoginInfo;
	TPanel *Panel4;
	TPanel *pnlMachineMode;
	TPanel *Panel24;
	TImage *imgBC;
	TLabel *lblBC;
	TPanel *Panel6;
	TPanel *Panel26;
	TPanel *pnlPortNo_A;
	TPanel *PanelGridInfo1;
	TPanel *PanelGridInfo2;
	TButton *FtpTest;
	TPanel *pnlPLCMAP;
	TButton *Button1;
	TPanel *pnlGlassID_B;
	TPanel *pnlPPID_B;
	TPanel *pnlSlotNo_B;
	TPanel *pnlPortNo_B;
	TPanel *Panel9;
	TPanel *Panel22;
	TPanel *Panel35;
	TPanel *Panel36;
	TPanel *Panel27;
	TPanel *pnlLotID_A;
	TPanel *Panel30;
	TPanel *pnlLotID_B;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall btnStopClick(TObject *Sender);
    void __fastcall FormCreate(TObject *Sender);
	void __fastcall tmrAutoRunTimer(TObject *Sender);
    void __fastcall FormResize(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
	void __fastcall OnClickStart(TObject *Sender);
	void __fastcall OnClickStop(TObject *Sender);
	void __fastcall imgMoveToAvoidClick(TObject *Sender);
	void __fastcall lblOnlineClick(TObject *Sender);
	void __fastcall lblOffLineClick(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall Label1Click(TObject *Sender);
	void __fastcall FtpTestClick(TObject *Sender);
	void __fastcall pnlPLCMAPClick(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);


private:    // User declarations
    bool Blink;
//    THyperGrid *hgRunData;
//  THyperGrid *hgRunFlow;

	//void LoadToGrid();
	//void AddGrid(THyperGrid *grid, String Col1, String Col2);
	//void GridInit(THyperGrid *grid);
	//void LoadToFlow();
	//void __fastcall HGRunDataDrawCell(System::TObject* Sender, int ACol, int ARow,
	//                                  const Types::TRect &Rect, TGridDrawState State) ;

	TStringList *MergeRow;

	bool m_bPinUpSts;
	bool m_bPinDnSts;
	bool m_bShutSts1;
	bool m_bShutSts2;
	bool m_bArmLSts;
	bool m_bArmRSts;

	void __fastcall UI_EVENT(TMessage &msg);
	void __fastcall AUTORUN_START(TMessage &msg);
	void __fastcall AUTORUN_STOP(TMessage &msg);

	bool mbIgnoreStartInquire;

	void Receiveable_Ready();
	void SafetyPLC_ModifyDate(); 		//Shinbh 20200717	:	[add] PLC MAP History

public:
	int m_nPinReady;
	int m_nShutterReady;
	int m_nArmDetect;
	bool m_bBcConnOn;
	bool m_bBcConnOff;
	bool m_bCimConn;

public:     // User declarations
	__fastcall TfrmAutoRun(TComponent* Owner);
	void  ControlRounded(TWinControl *Control, int RoundPer );
	void fnCimInfReady(void);


	BEGIN_MESSAGE_MAP
		VCL_MESSAGE_HANDLER(UM_CONNECTION, TMessage, UI_EVENT);
		VCL_MESSAGE_HANDLER(UM_AUTORUN_START, TMessage, AUTORUN_START);
		VCL_MESSAGE_HANDLER(UM_AUTORUN_STOP, TMessage, AUTORUN_STOP);
	END_MESSAGE_MAP(TForm);

	__property bool IgnoreStartInquire = { write = mbIgnoreStartInquire };

};
//---------------------------------------------------------------------------
extern PACKAGE TfrmAutoRun *frmAutoRun;
//---------------------------------------------------------------------------
#endif
