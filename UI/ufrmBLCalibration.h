//---------------------------------------------------------------------------

#ifndef ufrmBLCalibrationH
#define ufrmBLCalibrationH
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include "ufmBL.h"
#include "ufmBLMea.h"
#include "ufmHC.h"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Grids.hpp>
#include <Vcl.StdCtrls.hpp>
#include "uFmTL.h"

#include <gl\gl.h>
#include <gl\glu.h>
#include <gl\glaux.h>

#include "uXMLPPID_4Head2.h"

//---------------------------------------------------------------------------
class TfrmBLCalibration : public TForm
{
__published:	// IDE-managed Components
	TPanel *pnlBLView;
	TTimer *tmrViewBLCal;
	TPageControl *PageControl1;
	TTabSheet *tabBL;
	TTabSheet *tabHC;
	TPanel *pnlMea;
	TGroupBox *GroupBox2;
	TSpeedButton *sbtnCalStop;
	TLabeledEdit *edtCalHeadNum;
	TLabeledEdit *edtCalIONum;
	TSpeedButton *sbtnMapDataCal;
	TSpeedButton *sbtnDefaultCal;
	TRadioGroup *rgRot;
    TfmBLMea *fmBLMea1;
    TCheckBox *chkMapUse;
	TButton *btnBLRecipeLoad;
    TAdvStringGrid *agrdBLPos;
	TSpeedButton *sbtnBLRecipeCalStart;
	TSpeedButton *sbtnBLRecipeCalStop;
	TfmHC *FmHCRR;
	TfmHC *FmHCFL;
	TfmHC *FmHCRL;
	TfmHC *FmHCFR;
	TSpeedButton *sbtnBLDefaultRun;
	TLabeledEdit *edtDefaultRunNit;
	TTabSheet *tabBLVerification;
	TAdvStringGrid *agrdBLDefalutPos;
	TButton *btnBLPosLoad;
	TButton *btnHeadMoveToBL;
	TButton *btnBLIOOnOff;
	TButton *btnVeriCalStart;
	TCheckBox *cboxRealENG;
	TTimer *tmrBLVeriCal;
	TButton *btnVeriCalStop;
	TButton *btnBLVerification;
	TTimer *tmrBLVerification;
	TPanel *pnlBLNum;
	TButton *Button1;
	TPanel *pnlRecipeName;
	TButton *btnBLRunStart;
	TRadioGroup *rgHeadSelect;
	TPanel *Panel1;
	TRadioGroup *rgrpBLHead;
	TPanel *pnlRunENG;
	TLabel *lblMea;
	TLabel *lblRunENG;
	TfmBL *fmBLFL;
	TButton *Button2;
	TTimer *tmrUniformaityTest;
	TRadioGroup *rgrpSelectMEA;
	TRadioGroup *rgrpBLMEA;
	TTabSheet *tabTopLight;
	TfmTL *fmTLRL;
	TfmTL *fmTLRR;
	TGroupBox *GroupBox7;
	TLabel *Label14;
	TLabel *Label15;
	TLabel *Label16;
	TLabel *Label17;
	TPanel *Panel13;
	TPanel *pnlLuxMeterRR;
	TGroupBox *GroupBox6;
	TLabel *Label10;
	TLabel *Label11;
	TLabel *Label12;
	TLabel *Label13;
	TPanel *Panel11;
	TPanel *pnlLuxMeterRL;
	TfmTL *fmTLFL;
	TfmTL *fmTLFR;
	TGroupBox *GroupBox3;
	TSpeedButton *sbtnStopTL;
	TSpeedButton *sbtnTLCalibration;
	TRadioGroup *rgrpWL;
	TButton *btnStartTLRun;
	TButton *btnMoveToTLCalPos;
	TRadioGroup *rgrpTL;
	TEdit *edtTLValue;
	TPanel *Panel2;
	TPanel *Panel3;
	TPanel *Panel4;
	TGroupBox *GroupBox4;
	TLabel *lab_RedLUXRangeValue;
	TLabel *lab_GreenLUXRangeValue;
	TLabel *lab_BlueLUXRangeValue;
	TLabel *lab_WhiteLUXRangeValue;
	TLabel *lab_RedEngRangeValue;
	TLabel *lab_GreenEngRangeValue;
	TLabel *lab_BlueEngRangeValue;
	TLabel *lab_WhiteEngRangeValue;
	TLabel *Label4;
	TLabel *Label5;
	TPanel *Panel5;
	TPanel *Panel6;
	TPanel *Panel7;
	TPanel *Panel8;
	TRadioGroup *rgrpTLHead;
	TGroupBox *GroupBox1;
	TLabel *Label1;
	TLabel *PV;
	TLabel *Label2;
	TLabel *Label3;
	TPanel *pnlEngMeter;
	TPanel *pnlLuxMeterFL;
	TGroupBox *GroupBox5;
	TLabel *Label6;
	TLabel *Label7;
	TLabel *Label8;
	TLabel *Label9;
	TPanel *Panel9;
	TPanel *pnlLuxMeterFR;
	TGroupBox *GroupBox8;
	TEdit *edtLuxToNit;
	TEdit *edtConvertNit;
	TBitBtn *BitBtn1;
	void __fastcall pnlBLViewMouseMove(TObject *Sender, TShiftState Shift, int X,
		  int Y);
	void __fastcall tmrViewBLCalTimer(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall btnBLRecipeLoadClick(TObject *Sender);
	void __fastcall pnlBLViewMouseEnter(TObject *Sender);
	void __fastcall pnlBLViewMouseLeave(TObject *Sender);
	void __fastcall pnlBLViewClick(TObject *Sender);
	void __fastcall sbtnCalStopClick(TObject *Sender);
	void __fastcall sbtnMapDataCalClick(TObject *Sender);
	void __fastcall sbtnDefaultCalClick(TObject *Sender);
	void __fastcall sbtnBLRecipeCalStartClick(TObject *Sender);
	void __fastcall sbtnBLDefaultRunClick(TObject *Sender);
	void __fastcall btnBLPosLoadClick(TObject *Sender);
	void __fastcall btnRecipePosMove(TObject *Sender);
	void __fastcall btnBLIOOnOffClick(TObject *Sender);
	void __fastcall btnVeriCalStartClick(TObject *Sender);
	void __fastcall tmrBLVeriCalTimer(TObject *Sender);
	void __fastcall btnVeriCalStopClick(TObject *Sender);
	void __fastcall sbtnBLRecipeCalStopClick(TObject *Sender);
	void __fastcall btnBLVerificationClick(TObject *Sender);
	void __fastcall tmrBLVerificationTimer(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall btnBLRunStartClick(TObject *Sender);
	void __fastcall rgrpBLHeadClick(TObject *Sender);
	void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
	void __fastcall Button2Click(TObject *Sender);
	void __fastcall tmrUniformaityTestTimer(TObject *Sender);
	void __fastcall rgrpBLMEAClick(TObject *Sender);
	void __fastcall sbtnTLCalibrationClick(TObject *Sender);
	void __fastcall rgrpTLHeadClick(TObject *Sender);
	void __fastcall btnStartTLRunClick(TObject *Sender);
	void __fastcall sbtnStopTLClick(TObject *Sender);
	void __fastcall BitBtn1Click(TObject *Sender);



private:	// User declarations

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

	bool CreateGLWindow(char* title, int width, int height, int bits, bool fullscreenflag);
	GLvoid KillGLWindow(GLvoid);
	int DrawGLScene(GLvoid);
	int InitGL(GLvoid);
	int LoadGLTextures();
	void mouse(int x, int y );

	void BLDefalutLoadPosition();
	void LoadPosition();
	void RecipeLoad();

	GLvoid DrawSTAGE();
	GLvoid DrawGLASS();
	GLvoid DrawRECIPE();
	GLvoid DrawHEAD();
	GLvoid DrawBL();             // Draw Back Light
	GLvoid DrawTS_GLASS_CIRCLE();// Draw Thermal Stream( B/L Glass : Circle )
	GLvoid DrawTS_GLASS_RECT();  // Draw Thermal Stream( B/L Glass : Rectangle )
	GLvoid DrawTS_ZONE();        // Draw Thermal Stream( T/S Zone )


	bool m_MouseFlag;
	int ActiveHead;

	String blio;

	String OpenDialog(String Path, String Filter);

	_XMLPPID4Head2 *PPIDSetup ;

	int AddGrid(TAdvStringGrid *grid, int Count, char *Name, ...);
	GLvoid ReSizeGLScene(GLsizei width, GLsizei height);

	TPanel* ViewObj;
	void DataInit();
	GLint mouse_x;
	GLint mouse_y;


public:		// User declarations
	__fastcall TfrmBLCalibration(TComponent* Owner);

	void MakeBLCalData(void *tmp,String Name,float nit, TiXmlElement* tmpNode);



};
//---------------------------------------------------------------------------
extern PACKAGE TfrmBLCalibration *frmBLCalibration;
//---------------------------------------------------------------------------
#endif
