//---------------------------------------------------------------------------

#ifndef ufrmMainH
#define ufrmMainH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ToolWin.hpp>
//---------------------------------------------------------------------------

#define UM_UIUPDATE (WM_USER + 100) // up update  용 User Message

#define SM_IONIZER_ON           1       // Ionizer On Sub Message
#define SM_IONIZER_OFF          2       // Ionizer Off Sub Message

#define SM_ILLUMINATOR_ON       3       // Illuminator On Sub Message
#define SM_ILLUMINATOR_OFF      4       // Illuminator Off Sub Message

#define SM_LAMP_ON              5       // FFU On Sub Message
#define SM_LAMP_OFF             6       // FFU Off Sub Message

#define SM_INIT_START           7       // FFU On Sub Message
#define SM_INIT_STOP            8       // FFU Off Sub Message

#define SM_FFU_ON               11       // FFU On Sub Message
#define SM_FFU_OFF              12       // FFU Off Sub Message

#define SM_DOOR_ON              13
#define SM_DOOR_OFF             14

#define UM_ALARM     			(WM_USER + 101) // Alarm 발생시 UI
#define UM_WARNING   			(WM_USER + 102) // Alarm 발생시 UI

#define UM_VCR_KEYIN            (WM_USER + 103) // up update  용 User Message
#define UM_VCR_READING_FAIL     (WM_USER + 104) // up update  용 User Message
#define UM_VCR_MISMATCH        	(WM_USER + 105) // up update  용 User Message
#define UM_PERMISION		   	(WM_USER + 106)

#define UM_FTP_UPLOAD          	(WM_USER + 120) // Kevin 2016.06.07 : Modify Contact Image FTP Upload



#include "uJobDataList.h"

class TMainForm : public TForm
{
__published:	// IDE-managed Components
	TStatusBar *StatusBar;
	TCoolBar *CoolBar1;
	TPanel *Panel1;
	TSpeedButton *btnIlluminator;
	TSpeedButton *sbtnSystemLock;
	TSpeedButton *btnIonizer;
	TSpeedButton *btnLamp;
	TSpeedButton *btnUnLock;
	TSpeedButton *btnPPID;
	TSpeedButton *btnFFU;
	TMainMenu *MainMenu;
	TMenuItem *Window1;
	TMenuItem *WindowCascadeItem;
	TMenuItem *WindowTileItem;
	TMenuItem *WindowTileItem2;
	TMenuItem *WindowMinimizeItem;
	TMenuItem *WindowArrangeItem;
	TMenuItem *mnuFunction;
	TMenuItem *mnuVision;
	TMenuItem *mnuTester;
	TMenuItem *mnuScrap;
	TMenuItem *N1;
	TMenuItem *mnuAlignData;
	TMenuItem *mnuPinControl;
	TMenuItem *mnuTipCleanning;
	TMenuItem *mnuCycleTest;
	TMenuItem *mnuManual;
	TMenuItem *mnuIOList;
	TMenuItem *mnuView1;
	TMenuItem *mnuView2;
	TMenuItem *N2;
	TMenuItem *mnuLogView;
	TMenuItem *mnuEqpStatus;
	TMenuItem *mnuCalibration;
	TMenuItem *Job1;
	TMenuItem *mnuMonitor1;
	TMenuItem *Config1;
	TMenuItem *mnuPosition;
	TMenuItem *mnuTimeData;
	TMenuItem *mnuSpeed;
	TMenuItem *mnuEtc;
	TMenuItem *mnuInterlock;
	TMenuItem *mnuUser;
	TMenuItem *N3;
	TMenuItem *mnuAlarmList;
	TMenuItem *mnuWarningList;
	TMenuItem *PPID1;
	TMenuItem *mnuPPID;
	TMenuItem *Help1;
	TMenuItem *HelpAboutItem;
	TOpenDialog *OpenDialog;
	TTimer *tmrView;
	TTimer *tmrLogIn;
	TTimer *tmrFirstRun;
	TMenuItem *mnuEcsSimulation;
    TMenuItem *mnuLogInFun;
    TMenuItem *mnuLogIn;
	TMenuItem *mnuRepeatTest;
	TRadioGroup *rgrpSelectLanguage;
	TMenuItem *mnuLanguageConvertor;
	TMenuItem *Lostglassdatarequest1;
	TPanel *pnlMeasureBase;
	TPanel *pnlMeaTime;
	TSpeedButton *btnLock;
	TPanel *Panel2;
	TPanel *PnlModeSwitch;
	TMenuItem *mnuDebugOption;
	TMenuItem *mnuTransferMode;
	TMenuItem *mnuSystemLock;
	TSpeedButton *btnManualOperation;
	TMenuItem *mnuGlassDataChange;
	TMenuItem *mnuAlarm;
	TSpeedButton *sbtnInit;
	TMenuItem *mnuPM;
	TMenuItem *FTPTEST1;
	TSpeedButton *sbtn_BuzzerOFF;
	TSpeedButton *sbtnPMMove;
	TMenuItem *mnuGoldPlate;
	TSpeedButton *sbtnModeChange;
	TMenuItem *mnuFDCListViewer;
	TMenuItem *mnuStageRoughness;
	TMenuItem *mmuPPIDUpdate;
	TTimer *tmrMemory;
	TSpeedButton *sbtnMuting;
	TMenuItem *mnuAutoRun;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall btnManualOperationClick(TObject *Sender);
	void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
	void __fastcall mnuLogViewClick(TObject *Sender);
	void __fastcall mnuEqpStatusClick(TObject *Sender);
	void __fastcall mnuView2Click(TObject *Sender);
	void __fastcall mnuView1Click(TObject *Sender);
	void __fastcall mnuIOListClick(TObject *Sender);
	void __fastcall mnuManualClick(TObject *Sender);
	void __fastcall mnuCycleTestClick(TObject *Sender);
	void __fastcall mnuTipCleanningClick(TObject *Sender);
	void __fastcall mnuPinControlClick(TObject *Sender);
	void __fastcall mnuAlignDataClick(TObject *Sender);
	void __fastcall mnuScrapClick(TObject *Sender);
	void __fastcall mnuTesterClick(TObject *Sender);
	void __fastcall mnuVisionClick(TObject *Sender);
	void __fastcall mnuPositionClick(TObject *Sender);
	void __fastcall mnuTimeDataClick(TObject *Sender);
	void __fastcall mnuSpeedClick(TObject *Sender);
	void __fastcall mnuEtcClick(TObject *Sender);
	void __fastcall mnuUserClick(TObject *Sender);
	void __fastcall mnuAlarmListClick(TObject *Sender);
	void __fastcall mnuPPIDClick(TObject *Sender);
	void __fastcall btnIonizerClick(TObject *Sender);
	void __fastcall btnLampClick(TObject *Sender);
	void __fastcall btnIlluminatorClick(TObject *Sender);
	void __fastcall btnFFUClick(TObject *Sender);
	void __fastcall btnPPIDClick(TObject *Sender);
	void __fastcall tmrLogInTimer(TObject *Sender);
	void __fastcall tmrViewTimer(TObject *Sender);
	void __fastcall tmrFirstRunTimer(TObject *Sender);
	void __fastcall mnuCalibrationClick(TObject *Sender);
	void __fastcall mnuEcsSimulationClick(TObject *Sender);
	void __fastcall btnUnLockClick(TObject *Sender);
    void __fastcall mnuLogInClick(TObject *Sender);
	void __fastcall mnuRepeatTestClick(TObject *Sender);
	void __fastcall mnuMonitor1Click(TObject *Sender);
	void __fastcall rgrpSelectLanguageClick(TObject *Sender);
	void __fastcall mnuLanguageConvertorClick(TObject *Sender);
	void __fastcall Lostglassdatarequest1Click(TObject *Sender);
	void __fastcall btnLockClick(TObject *Sender);
	void __fastcall mnuDebugOptionClick(TObject *Sender);
	void __fastcall mnuTransferModeClick(TObject *Sender);
	void __fastcall mnuSystemLockClick(TObject *Sender);
	void __fastcall mnuGlassDataChangeClick(TObject *Sender);
	void __fastcall mnuAlarmClick(TObject *Sender);
	void __fastcall sbtnInitClick(TObject *Sender);
	void __fastcall sbtnSystemLockClick(TObject *Sender);
	void __fastcall mnuPMClick(TObject *Sender);
	void __fastcall HelpAboutItemClick(TObject *Sender);
	void __fastcall FTPTEST1Click(TObject *Sender);
	void __fastcall sbtn_BuzzerOFFClick(TObject *Sender);
	void __fastcall sbtnPMMoveClick(TObject *Sender);
	void __fastcall mnuGoldPlateClick(TObject *Sender);
	void __fastcall sbtnModeChangeClick(TObject *Sender);
	void __fastcall mnuFDCListViewerClick(TObject *Sender);
	void __fastcall mnuStageRoughnessClick(TObject *Sender);
	void __fastcall mmuPPIDUpdateClick(TObject *Sender);
	void __fastcall tmrMemoryTimer(TObject *Sender);
	void __fastcall sbtnMutingClick(TObject *Sender);
	void __fastcall mnuAutoRunClick(TObject *Sender);




private:	// User declarations
	int miSeq;
	double    tmTimeOut;
	TDateTime tmTimeStamp;

	bool CheckTimeOut();
	void SetTimeOut(double TimeOut);

    /**
        @brief Help 를 메뉴에 오른쪽 끝으로 보내기
	*/
    void HelpToRightPosition();
//	void _fastcall TestJob(_JobData *Data);

    /**
        @brief Form 생성시 mdi child 로 만들기 위한 함수
	*/
	void InitMDIChildForm(TForm *frm);

    /**
        @brief UI update  용
        @param TMessage
	*/
    void __fastcall UI_EVENT(TMessage &msg);
    /**
        @brief Alarm 발생시 UI Display
        @param TMessage
    */
    void __fastcall ALARM_EVENT(TMessage &msg);
    /**
        @brief Warning 발생시 UI Display , Reserved 사용하지 않음.
        @param TMessage
	*/

    void __fastcall WARNING_EVENT(TMessage &msg);

    /**
        @brief VCR Read fail Keyin 을 받기 위한 함수
    */
	void __fastcall OnVCRKeyIn(TMessage &msg);

	void __fastcall OnVCRReadingFail(TMessage &msg);
	void __fastcall OnVCRMismatch(TMessage &msg);
	void __fastcall OnPermisiton(TMessage &msg);

	// Kevin 2016.06.07 : Modify Contact Image FTP Upload
	void __fastcall OnFtpUpload(TMessage &msg);

	void __fastcall ButtonEvent();

	void __fastcall MouseCheck(int &Seq);

	void __fastcall MaintMode_Button();            //Shinbh 20200716	:  Mainform	Maint Mode Button Limit
	void __fastcall AutoMode_FunctionLock();        //Shinbh 20201117	:  Function Lock at AutoMode

	void GetProcMem();
	SIZE_T GetProcessWorkingSetSize();
	DWORDLONG GetAvailablePhysicalMemory();

private :
	/**
		@brief Login 화면관련 변수
    */
    String m_sTitle;
	bool CloseFlag;
	bool m_bExit;

public:
	virtual __fastcall TMainForm(TComponent *Owner);

	BEGIN_MESSAGE_MAP
		VCL_MESSAGE_HANDLER( UM_UIUPDATE  , TMessage , UI_EVENT      );
		VCL_MESSAGE_HANDLER( UM_ALARM     , TMessage , ALARM_EVENT   );
		VCL_MESSAGE_HANDLER( UM_WARNING   , TMessage , WARNING_EVENT );
		VCL_MESSAGE_HANDLER( UM_VCR_KEYIN , TMessage , OnVCRKeyIn    );
		VCL_MESSAGE_HANDLER( UM_VCR_READING_FAIL , TMessage , OnVCRReadingFail    );
		VCL_MESSAGE_HANDLER( UM_VCR_MISMATCH , TMessage , OnVCRMismatch    );
		VCL_MESSAGE_HANDLER( UM_PERMISION, TMessage, OnPermisiton);

		// Kevin 2016.06.07 : Modify Contact Image FTP Upload
		VCL_MESSAGE_HANDLER( UM_FTP_UPLOAD , TMessage , OnFtpUpload    );
	END_MESSAGE_MAP(TForm);

};
//----------------------------------------------------------------------------
extern TMainForm *MainForm;
//----------------------------------------------------------------------------
#endif
