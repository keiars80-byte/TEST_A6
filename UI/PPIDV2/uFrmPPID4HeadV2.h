//---------------------------------------------------------------------------

#ifndef uFrmPPID4HeadV2H
#define uFrmPPID4HeadV2H
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "AdvSpin.hpp"
#include "BaseGrid.hpp"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Graphics.hpp>
#include <Vcl.Grids.hpp>
#include <Vcl.Mask.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------

#include <gl\gl.h>
#include <gl\glu.h>
#include <gl\glaux.h>

#define _SUCC  1
#define _FAIL  0
#define _ING   2
#define ITEMCNT 1000

//---------------------------------------------------------------------------
// JJangse 2018.06.03 : Recipe Name Overlap Prevention
struct S_PPID
{
	int ITEM_CNT;

	String IDX[ITEMCNT];
	String NAME[ITEMCNT];
	String TEXT[ITEMCNT];
};
extern S_PPID sPPID;
//---------------------------------------------------------------------------
class TfrmPPID4HeadV2 : public TForm
{
__published:    // IDE-managed Components
	TPanel 			*Panel30;
	TPageControl *s;
	TTabSheet 		*tbGroup;
	TPageControl 	*pgGroup;
	TTabSheet 		*TabSheet5;
	TSpeedButton    *btnGroupAllSearch;
	TSpeedButton    *btnGroupSearchStop;
	TSpeedButton    *btnMoveSearch;
	TSpeedButton    *btnGroupMove;
	TSpeedButton    *btnLoadGroupCSV;
	TSpeedButton    *btnSaveGroupCSV;
	TSpeedButton    *btnGroupDelAll;
	TSpeedButton    *btnGroupSet;
	TRadioGroup 	*rdoHeadSelect;
	TTabSheet 		*TabSheet6;
	TPageControl 	*PageControl2;
	TTabSheet 		*TabSheet7;
	TGroupBox 		*GroupBox1;
	TSpeedButton    *sbtnGroupNowSet;
	TSpeedButton    *btnWizardGroupAppend;
	TSpeedButton    *btnAppendGroupSpace;
	TPanel 			*pnlGroupNowPos;
	TPanel 			*pnlGroupNowX;
	TPanel 			*pnlGroupNowY;
	TEdit 			*edtGroupNowY;
	TEdit 			*edtGroupNowX;
	TPanel 			*Panel2;
	TEdit           *edtXGroupCount;
	TEdit           *edtYGroupCount;
	TPanel          *Panel3;
	TPanel          *Panel4;
	TPanel          *Panel5;
	TPanel          *Panel6;
	TPanel          *Panel7;
	TEdit 			*edtYGroupPitch;
	TEdit 			*edtXGroupPitch;
	TCheckBox 		*chkXSpaceEnabled;
	TPanel 			*Panel8;
	TPanel 			*Panel9;
	TPanel 			*Panel10;
	TPanel 			*Panel11;
	TEdit 			*edtYGroupSpacePitch;
	TEdit 			*edtXGroupSpacePitch;
	TEdit 			*edtXGroupSpaceNo;
	TPanel 			*Panel12;
	TPanel 			*Panel13;
	TEdit 			*edtYGroupSpaceNo;
	TCheckBox 		*chkYSpaceEnabled;
	TTabSheet 		*TabSheet8;
	TSpeedButton 	*sbtnLoadGroupCSV;
	TSpeedButton 	*sbtnSaveGroupCSV;
	TSpeedButton 	*sbtnDeleteGroupCSVAll;
	TAdvStringGrid 	*adsWizardGlass;
	TTabSheet 		*tbSubSite;
	TSpeedButton 	*btnLoadSubSiteCSV;
	TSpeedButton 	*btnSaveSubSiteCSV;
	TSpeedButton 	*btnSubSiteApply;
	TSpeedButton 	*btnSubSiteDeleteAll;
	TComboBox 		*cmbSubSite;
	TGroupBox 		*GroupBox11;
	TSpeedButton 	*btnSubSiteNew;
	TSpeedButton 	*btnSubSiteDel;
	TEdit 			*edtNewSubSiteName;
	TAdvStringGrid 	*adsSubSite;
	TAdvSpinEdit 	*spnSubSiteCount;
	TTabSheet 		*tbMeasure;
	TSpeedButton 	*btnLoadMeasureCSV;
	TSpeedButton 	*btnSaveMeasureCSV;
	TAdvStringGrid 	*adsMeasure;
	TGroupBox 		*GroupBox13;
	TSpeedButton 	*btnMeasureStart;
	TSpeedButton 	*btnMeasureStop;
	TGroupBox 		*GroupBox10;
	TCheckBox 		*chkContactSkip;
	TCheckBox 		*chkRepeate;
	TCheckBox 		*chkTesterSkip;
	TCheckBox 		*chkGlassAlign;
	TTabSheet 		*tbGenral;
	TGroupBox 		*GroupBox16;
	TEdit 			*edtAlignRecipe;
	TPanel 			*pnlALRRDistance;
	TRadioGroup 	*rdoStageAngle;
	TRadioGroup 	*rdoIonizerControl;
	TGroupBox 		*GroupBox17;
	TEdit 			*edtRevision;
	TEdit 			*edtUpdateDate;
	TPanel 			*Panel34;
	TPanel 			*Panel35;
	TGroupBox 		*GroupBox14;
	TEdit 			*edtFrontLeft;
	TEdit 			*edtFrontRight;
	TEdit 			*edtRearLeft;
	TEdit 			*edtRearRight;
	TPanel 			*Panel19;
	TPanel 			*Panel20;
	TPanel 			*Panel21;
	TPanel 			*Panel22;
	TGroupBox 		*GroupBox15;
	TPanel          *Panel23;
	TPanel          *Panel24;
	TPanel          *Panel25;
	TPanel          *Panel26;
	TPanel          *Panel27;
	TPanel          *Panel28;
	TPanel          *Panel37;
	TSpeedButton    *btnOpen;
	TSpeedButton    *btnSave;
	TSpeedButton    *btnSaveAs;
	TSpeedButton    *btnNew;
	TSpeedButton    *btnMoveAvoid;
	TSpeedButton    *btnClose;
	TSpeedButton    *btnAlignRecipeOpen;
	TSpeedButton    *sbtnLoadVisionRecipe;
	TSpeedButton    *sbtnExecuteAlignRecipe;
	TGroupBox       *GroupBox19;
	TCheckBox       *chkGroupSearchEnable;
	TGroupBox       *GroupBox20;
	TCheckBox       *chkSearchFailSkip;
	TGroupBox       *GroupBox21;
	TCheckBox       *chkImageSaveContact;
	TGroupBox       *GroupBox22;
	TCheckBox       *chkImageSaveAlign;
	TGroupBox *grpAllSearch;
	TSpeedButton    *sbtnStopAllSearch;
	TSpeedButton    *btnMeasueAllSearch;
	TCheckBox 		*chkMeasureHide;
	TPanel 			*Panel1;
	TGroupBox       *GroupBox24;
	TCheckBox       *chkFocusMap;
	TSpeedButton 	*btnAllJobStop;
	TPanel 			*Panel36;
	TGroupBox 		*GroupBox25;
	TCheckBox 		*chkPadSearchEnable;
	TSpeedButton 	*btnDelete;
	TButton 		*btnCoorAll;
	TSpeedButton 	*btnMeaPosSet;
	TSpeedButton 	*btnMeaMove;
	TGroupBox 		*GroupBox26;
	TLabel 			*Label1;
	TEdit 			*edtSubSiteMoveGroup;
	TSpeedButton 	*btnSubSiteMove;
	TRadioGroup 	*rdoSubSiteMove;
	TCheckBox 		*chkSubSiteMoveContact;
	TCheckBox 		*chkSubSiteMoveIlluminatorOff;
	TTimer 			*tmrView;
	TGroupBox 		*GroupBox18;
	TCheckBox 		*chkFocusEnable;
	TPanel 			*pnlView;
	TSpeedButton    *btnBLCheck;
	TSpeedButton    *btnThCheck;
	TSpeedButton    *btnGroupAdd;
	TSpeedButton    *btnGroupDel;
	TCheckBox 		*chkArea;
	TEdit 			*edtRCnt;
	TCheckBox       *chkCopyInsert;
	TCheckBox       *chkInType1;
	TGroupBox       *GroupBox27;
	TRadioButton    *rgNO4;
	TRadioButton    *rgNO3;
	TRadioButton    *rgNO2;
	TRadioButton    *rgNO1;
	TImage 			*Image5;
	TGroupBox 		*GroupBox28;
	TRadioButton    *rgD1;
	TRadioButton    *rgD2;
	TRadioButton    *rgD3;
	TRadioButton    *rgD4;
	TLabel          *Label3;
	TLabel          *Label4;
	TLabel          *Label5;
	TLabel          *Label6;
	TPanel          *Panel41;
	TPanel          *pnlTegName;
	TAdvStringGrid 	*adsGroup;
	TSpeedButton    *sbtnGroupInsert;
	TSpeedButton    *sbtnMeasureAdd;
	TSpeedButton    *sbtnMeasureDelete;
	TSpeedButton    *sbtnMeasureInsert;
	TGroupBox 		*GroupBox4;
	TSpeedButton    *sbtnDeleteSubsite;
	TSpeedButton    *sbtnSubsiteInsert;
	TSpeedButton    *sbtnAddSubsite;
	TSpeedButton    *sbtnGroupMove;
	TSpeedButton    *sbtnSetSubsite;
	TComboBox       *cboxVisionRecipe;
	TGroupBox       *MMG;
	TPanel 			*Panel14;
	TEdit 			*edtMMGPPID;
	TSpeedButton 	*sbtnSubPPIDOpen;
	TPanel 			*pnlALFLDistance;
	TButton 		*btnGroupPosToMeasurePos;
	TGroupBox 		*GroupBox2;
	TCheckBox 		*chkBlobImagecheck;
	TPanel 			*Panel15;
	TGroupBox       *GroupBox3;
	TCheckBox       *chkPadScratch;
	TTabSheet       *tbBLTemp;
	TPageControl 	*PageControl3;
	TTabSheet *pgLBTSBackLight;
	TAdvStringGrid 	*gridBackLightValue;
	TCheckBox 		*chkBLEnable;
	TTabSheet 		*Temperature;
	TAdvStringGrid 	*gridTempValue;
	TCheckBox 		*chkTempEnable;
	TTabSheet 		*Multi;
	TAdvStringGrid 	*gridMultiValue;
	TCheckBox 		*chkMultiEnable;
	TRadioGroup 	*rgrpSourceDataType;
	TComboBox 		*cboxAngleOffsetConvert;
	TSpeedButton 	*sbtnAngleOffsetConvert;
	TSpeedButton 	*sbtnResume;
	TTimer 			*tmrBtnView;
	TGroupBox 		*GroupBox5;
	TEdit 			*edtPosOffsetX;
	TPanel 			*Panel17;
	TEdit 			*edtPosOffsetY;
	TPanel 			*Panel16;
	TSpeedButton 	*sbtnSetPosOffset;
	TSpeedButton 	*sbtnRecipeCheck;
	TGroupBox 		*GroupBox6;
	TCheckBox 		*chk_TransferMode;
	TEdit 			*edtRCurCnt;
	TPanel 			*pnlRCurCnt;
	TLabel *lbComent;
	TLabel *Label2;
	TCheckBox *chkSearchFailSkip_ContactUse;
	TButton *Button1;
	TButton *Button2;
	TButton *Button3;
	TButton *Button4;
	TCheckBox *chk_RecipeUseEnable;
	TPanel *Panel29;
	TComboBox *cboxTesterRecipe;
	TTabSheet *pgLBTSTopLight;
	TAdvStringGrid *gridTopLightValue;
	TPanel *Panel38;
	TPanel *Panel39;
	TPanel *Panel42;
	TPanel *Panel43;
	TPanel *Panel44;
	TPanel *pnl_WHITERange;
	TPanel *Panel18;
	TPanel *Panel31;
	TPanel *Panel32;
	TPanel *Panel33;
	TPanel *Panel40;
	TPanel *Panel45;
	TPanel *Panel46;
	TPanel *Panel47;
	TPanel *pnl_REDRange;
	TPanel *Panel48;
	TPanel *Panel49;
	TPanel *Panel50;
	TPanel *Panel51;
	TPanel *Panel52;
	TPanel *Panel53;
	TPanel *Panel54;
	TPanel *Panel55;
	TPanel *pnl_GREENRange;
	TPanel *Panel56;
	TPanel *Panel57;
	TPanel *Panel58;
	TPanel *Panel59;
	TPanel *Panel60;
	TPanel *Panel61;
	TPanel *Panel62;
	TPanel *Panel63;
	TPanel *pnl_BLUERange;
	TCheckBox *chkTLEnable;
	TPanel *Panel64;
	TMemo *Memo1;
	TRadioGroup *rdoGlassType;
	TGroupBox *GroupBox7;
	TPanel *Panel65;
	TEdit *edtMeaRetryCount;
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall btnOpenClick(TObject *Sender);
    void __fastcall btnBLCheckClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall adsGeneralGetEditorType(TObject *Sender, int ACol, int ARow,
                                            TEditorType &AEditor);
    void __fastcall adsGroupGetEditorType(TObject *Sender, int ACol, int ARow,
                                          TEditorType &AEditor);
    void __fastcall adsGroupGetAlignment(TObject *Sender, int ARow, int ACol,
                                         TAlignment &HAlign, TVAlignment &VAlign);
    void __fastcall btnSaveClick(TObject *Sender);
    void __fastcall adsGroupAutoInsertRow(TObject *Sender, int ARow);
    void __fastcall adsMeasureGetEditorType(TObject *Sender, int ACol, int ARow,
                                            TEditorType &AEditor);
    void __fastcall adsGroupCheckBoxClick(TObject *Sender, int ACol, int ARow,
                                          bool State);
    void __fastcall adsGroupClickCell(TObject *Sender, int ARow, int ACol);
    void __fastcall adsMeasureGetAlignment(TObject *Sender, int ARow, int ACol,
                                           TAlignment &HAlign, TVAlignment &VAlign);
    void __fastcall adsMeasureAutoInsertRow(TObject *Sender, int ARow);
    void __fastcall adsMeasureCheckBoxClick(TObject *Sender, int ACol, int ARow,
                                            bool State);
    void __fastcall cmbSubSiteChange(TObject *Sender);
    void __fastcall btnSaveAsClick(TObject *Sender);
    void __fastcall btnSaveGroupCSVClick(TObject *Sender);
    void __fastcall btnLoadGroupCSVClick(TObject *Sender);
    void __fastcall btnCloseClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall adsWizardGlassAutoDeleteRow(TObject *Sender, int ARow);
    void __fastcall adsGroupAutoDeleteRow(TObject *Sender, int ARow);
    void __fastcall btnSubSiteNewClick(TObject *Sender);
    void __fastcall btnSubSiteDelClick(TObject *Sender);
    void __fastcall btnAppendGroupSpaceClick(TObject *Sender);
    void __fastcall btnGroupDelAllClick(TObject *Sender);
    void __fastcall btnGroupSetClick(TObject *Sender);
    void __fastcall adsMeasureAutoDeleteRow(TObject *Sender, int ARow);
    void __fastcall btnLoadSubSiteCSVClick(TObject *Sender);
    void __fastcall btnSaveSubSiteCSVClick(TObject *Sender);
    void __fastcall btnLoadMeasureCSVClick(TObject *Sender);
    void __fastcall btnSaveMeasureCSVClick(TObject *Sender);
    void __fastcall sbtnLoadGroupCSVClick(TObject *Sender);
    void __fastcall sbtnSaveGroupCSVClick(TObject *Sender);
    void __fastcall sbtnDeleteGroupCSVAllClick(TObject *Sender);
    void __fastcall adsSubSiteGetAlignment(TObject *Sender, int ARow, int ACol,
                                           TAlignment &HAlign, TVAlignment &VAlign);
    void __fastcall adsSubSiteClickCell(TObject *Sender, int ARow, int ACol);
    void __fastcall btnSubSiteApplyClick(TObject *Sender);
    void __fastcall btnGroupAllSearchClick(TObject *Sender);
    void __fastcall btnGroupMoveClick(TObject *Sender);
    void __fastcall btnMoveSearchClick(TObject *Sender);
    void __fastcall btnMeasureStartClick(TObject *Sender);
    void __fastcall btnSubSiteDeleteAllClick(TObject *Sender);
    void __fastcall adsSubSiteGetEditorType(TObject *Sender, int ACol, int ARow,
                                            TEditorType &AEditor);
    void __fastcall btnAlignRecipeOpenClick(TObject *Sender);
    void __fastcall btnMoveAvoidClick(TObject *Sender);
    void __fastcall btnGroupSearchStopClick(TObject *Sender);
    void __fastcall sbtnExecuteAlignRecipeClick(TObject *Sender);
    void __fastcall sbtnLoadVisionRecipeClick(TObject *Sender);
    void __fastcall btnMeasueAllSearchClick(TObject *Sender);
    void __fastcall sbtnStopAllSearchClick(TObject *Sender);
    void __fastcall chkMeasureHideClick(TObject *Sender);
    void __fastcall btnMeasureStopClick(TObject *Sender);
    void __fastcall chkGroupSearchEnableClick(TObject *Sender);
    void __fastcall chkFocusMapClick(TObject *Sender);
    void __fastcall btnAllJobStopClick(TObject *Sender);
    void __fastcall btnNewClick(TObject *Sender);
    void __fastcall btnDeleteClick(TObject *Sender);
	void __fastcall btnCoorAllClick(TObject *Sender);
	void __fastcall btnMeaPosSetClick(TObject *Sender);
	void __fastcall btnMeaMoveClick(TObject *Sender);
	void __fastcall btnSubSiteMoveClick(TObject *Sender);
	void __fastcall tmrViewTimer(TObject *Sender);
	void __fastcall btnThCheckClick(TObject *Sender);
	void __fastcall pnlViewClick(TObject *Sender);
	void __fastcall pnlViewMouseMove(TObject *Sender, TShiftState Shift, int X,
		  int Y);
	void __fastcall pnlViewMouseLeave(TObject *Sender);
	void __fastcall pnlViewMouseEnter(TObject *Sender);
	void __fastcall btnWizardGroupAppendClick(TObject *Sender);
	void __fastcall adsGroupSelectCell(TObject *Sender, int ACol, int ARow,
          bool &CanSelect);
	void __fastcall btnGroupAddClick(TObject *Sender);
	void __fastcall btnGroupDelClick(TObject *Sender);
	void __fastcall chkAreaClick(TObject *Sender);
	void __fastcall rdoStageAngleClick(TObject *Sender);
	void __fastcall sbtnAddSubsiteClick(TObject *Sender);
	void __fastcall sbtnDeleteSubsiteClick(TObject *Sender);
	void __fastcall sbtnGroupInsertClick(TObject *Sender);
	void __fastcall sbtnSubsiteInsertClick(TObject *Sender);
	void __fastcall sbtnMeasureAddClick(TObject *Sender);
	void __fastcall sbtnMeasureInsertClick(TObject *Sender);
	void __fastcall sbtnMeasureDeleteClick(TObject *Sender);
	void __fastcall sbtnGroupMoveClick(TObject *Sender);
	void __fastcall sbtnSetSubsiteClick(TObject *Sender);
	void __fastcall sbtnSubPPIDOpenClick(TObject *Sender);
	void __fastcall btnGroupPosToMeasurePosClick(TObject *Sender);
	void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
	void __fastcall chkFocusEnableClick(TObject *Sender);
	void __fastcall gridBackLightValueGetAlignment(TObject *Sender, int ARow, int ACol,
          TAlignment &HAlign, TVAlignment &VAlign);
	void __fastcall gridTempValueGetAlignment(TObject *Sender, int ARow, int ACol, TAlignment &HAlign,
          TVAlignment &VAlign);
	void __fastcall gridMultiValueGetAlignment(TObject *Sender, int ARow, int ACol,
          TAlignment &HAlign, TVAlignment &VAlign);
	void __fastcall chkBLEnableClick(TObject *Sender);
	void __fastcall chkTLEnableClick(TObject *Sender);
	void __fastcall chkTempEnableClick(TObject *Sender);
	void __fastcall chkMultiEnableClick(TObject *Sender);
	void __fastcall gridBackLightValueCanDeleteRow(TObject *Sender, int ARow, bool &CanDelete);
	void __fastcall gridBackLightValueCanInsertRow(TObject *Sender, int ARow, bool &CanInsert);
	void __fastcall gridTempValueCanDeleteRow(TObject *Sender, int ARow, bool &CanDelete);
	void __fastcall gridTempValueCanInsertRow(TObject *Sender, int ARow, bool &CanInsert);
	void __fastcall gridMultiValueCanDeleteRow(TObject *Sender, int ARow, bool &CanDelete);
	void __fastcall gridMultiValueCanInsertRow(TObject *Sender, int ARow, bool &CanInsert);
	void __fastcall gridMultiValueEditCellDone(TObject *Sender, int ACol, int ARow);
	void __fastcall gridTempValueEditCellDone(TObject *Sender, int ACol, int ARow);
	void __fastcall gridBackLightValueEditCellDone(TObject *Sender, int ACol, int ARow);
	void __fastcall adsSubSiteAutoInsertRow(TObject *Sender, int ARow);
	void __fastcall adsSubSiteAutoDeleteRow(TObject *Sender, int ARow);
	void __fastcall sbtnGroupNowSetClick(TObject *Sender);
	void __fastcall sbtnAngleOffsetConvertClick(TObject *Sender);
	void __fastcall sbtnPauseClick(TObject *Sender);
	void __fastcall sbtnResumeClick(TObject *Sender);
	void __fastcall tmrBtnViewTimer(TObject *Sender);
	void __fastcall sbtnSetPosOffsetClick(TObject *Sender);
	void __fastcall sbtnRecipeCheckClick(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
	void __fastcall Button3Click(TObject *Sender);
	void __fastcall Button4Click(TObject *Sender);
	void __fastcall gridTopLightValueCanDeleteRow(TObject *Sender, int ARow, bool &CanDelete);
	void __fastcall gridTopLightValueCanInsertRow(TObject *Sender, int ARow, bool &CanInsert);
	void __fastcall gridTopLightValueEditCellDone(TObject *Sender, int ACol, int ARow);
	void __fastcall gridTopLightValueGetAlignment(TObject *Sender, int ARow, int ACol,
          TAlignment &HAlign, TVAlignment &VAlign);
	void __fastcall gridTopLightValueGetEditorType(TObject *Sender, int ACol, int ARow,
          TEditorType &AEditor);






private:    // User declarations
    TStringList *rdoAngle;
    TStringList *BLIOList;
	TStringList *rdoIonizer;

	String OldSubSiteName;

	int WizardUIMidX, WizardUIMidY;

	int AddGrid(TAdvStringGrid *grid, int Count, char *Name, ...);

	void InitVisionRecipe(); // Kevin add : Vision Recipe Selection
	void InitTesterRecipe(); // Shinbh 20201119	:	Tester Recipe Selection

    void LoadGroupPosition();
    void SaveGroupPosition();
    void LoadMeasurePosition();
    void SaveMeasurePosition();
    void LoadWizardGlassCoordinate();
    void SaveWizardGlassCoordinate();

    void LoadSubSite(String SiteName);
	void SaveSubSite(String SiteName);

    void SetSubSiteGrid() ;
	void InitGrid();
	void InitGroupGrid();
	void InitSubSiteGrid();
    void InitMeasureGrid();
    void InitWizardCoordinateGrid();

    void LoadGeneral();
    void SaveGeneral();

	int AllSearchSeq;
    int SearchRow;
    float XPoint, YPoint;
	float Focus;

	bool abc();

	Variant flX;
	Variant fcX;
	Variant frX;
	Variant rlX;
	Variant rcX;
    Variant rrX;
	Variant fgY;
    Variant rgY;

    bool fls, fcs, frs, rls, rcs, rrs;
    bool blExist;
    int BLIO;

    Variant GetGroupPosX(String Name);;
	Variant GetGroupPosY(String Name);;

	void GridNumbering(TAdvStringGrid *grid);


//Navigator
private :
	HGLRC hRC;
	HDC hDC;
	HWND hWnd;

	GLdouble objx, objy, objz;
	GLdouble objwx, objwy, objwz;

	GLfloat xrot;
	GLfloat yrot;
	GLfloat zrot;

	GLfloat stage_sizeX;
	GLfloat stage_sizeY;
	GLfloat glass_sizeX;
	GLfloat glass_sizeY;
	GLfloat move_stageY;
	GLfloat move_glassY;
	GLfloat push_posY;
	GLfloat gout_posY;
	GLfloat gin_posY;
	GLfloat stage_speed;
	GLfloat glass_speed;
	GLfloat linear_speed;
	GLfloat stage_zpos;
	GLfloat glass_zpos;
	GLfloat rot_speed;
	GLfloat scale_x;
	GLfloat scale_y;
	GLfloat stage_zeroX;
	GLfloat stage_zeroY;

	GLfloat D_X;
	GLfloat D_Y;

	int glass_Panel_Cnt;
	int glass_Teg_Cnt;


    GLuint texture[1];
	GLuint filter;

	int direction;
	int Ldirection;
	int angle;
	int push_pull;
	int glass_in_out;
	int linearmove;

	void move_rotation(TObject* tmp);
	void move_direction(TObject* tmp);
	void move_angle(TObject* tmp);
	void move_Linear(TObject* tmp);

	bool   CreateGLWindow(char* title, int width, int height, int bits, bool fullscreenflag);
	GLvoid KillGLWindow(GLvoid);
	int    DrawGLScene(GLvoid);
	int    InitGL(GLvoid);
	int    LoadGLTextures();
	void   mouse(int x, int y );

	bool m_MouseFlag;

	int acal_selcol;
	int acal_selrow;
	void DataInit();
	GLvoid ReSizeGLScene(GLsizei width, GLsizei height);
	GLint mouse_x;
	GLint mouse_y;

	TPanel* ViewObj;

	void InitRecipeTegPos();
	int SetedStageAngle;

	bool CheckArea;

	GLvoid DrawSTAGE();
	GLvoid DrawGLASS();
	GLvoid DrawRECIPE();
	GLvoid DrawHEAD();
	GLvoid DrawBL();             // Draw Back Light
	GLvoid DrawTS_GLASS_CIRCLE();// Draw Thermal Stream( B/L Glass : Circle )
	GLvoid DrawTS_GLASS_RECT();  // Draw Thermal Stream( B/L Glass : Rectangle )
	GLvoid DrawTS_ZONE();        // Draw Thermal Stream( T/S Zone )

	void LoadBackLight();
	void SaveBackLight();

	void LoadTemperature();
	void SaveTemperature();

	void LoadMulti();
	void SaveMulti();

	void LoadTopLight();
	void SaveTopLight();

	// Kevin Add 2016.01.06 : Auto Angle Offset
	int SetAngleIndex;
	bool NewFlagForAngleOffset;

        TStringList* m_pRecipeDataList;
        String m_sPathRecipeBody;
        String m_sPathRecipeBodyName;
	void AddToList(String sData);

	void _fastcall SetGlassCheck(GLfloat &DX,GLfloat &DY);

public:     // User declarations
	__fastcall TfrmPPID4HeadV2(TComponent* Owner);
	bool CheckFloatType(String data);

	bool CheckMeaError(String & ErrMsg);
	//void CheckGroupToMea();	// JJangse 2018.07.03: PPID Measure can't Save after PPID All Search
	void CheckGroupToMea(bool bGroupAxis);	// JJangse 2018.07.03: PPID Measure can't Save after PPID All Search
	void GroupCellInit();

	// JJangse 2018.06.03 : Recipe Name Overlap Prevention
	bool PPID_FIND(String ppid);

	int  SAME_PPID_FIND(String ppid);

	void PPID_LIST_LOAD();
	void PPID_LIST_SAVE(AnsiString ppid,AnsiString name);
	void PPID_LIST_RESAVE(AnsiString ppid);
	//----------------------------------------------------


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmPPID4HeadV2 *frmPPID4HeadV2;
//---------------------------------------------------------------------------
#endif
