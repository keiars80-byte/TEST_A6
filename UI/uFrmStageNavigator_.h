//---------------------------------------------------------------------------

#ifndef uFrmStageNavigatorH
#define uFrmStageNavigatorH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>

#include <gl\gl.h>
#include <gl\glu.h>
#include <gl\glaux.h>

struct S_PANEL_POS
{
	GLfloat start_x;
	GLfloat start_y;
	GLfloat end_x;
	GLfloat end_y;
};

enum E_TEG_STATUS { e_None, e_MReady, e_Mea, e_MDone };


LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

//---------------------------------------------------------------------------
class TfrmStageNavigator : public TForm
{
__published:	// IDE-managed Components
	TPanel *pnlView;
	TTimer *Timer1;
	TEdit *Edit1;
	TEdit *Edit2;
	TEdit *Edit3;
	TEdit *Edit4;
	TEdit *Edit5;
	TEdit *Edit6;
	void __fastcall Timer1Timer(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
	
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

	int glass_Panel_Cnt;
	int glass_Teg_Cnt;
	S_PANEL_POS glass_Panel[100];

	int head_cnt;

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

	float FR_OffsetX, FR_OffsetY;
	float RL_OffsetX, RL_OffsetY;
	float RR_OffsetX, RR_OffsetY;

	GLvoid DrawSTAGE();
	GLvoid DrawGLASS();
	GLvoid DrawRECIPE();
	GLvoid DrawHEAD();
	GLvoid DrawBL();             // Draw Back Light
	GLvoid DrawTS_GLASS_CIRCLE();// Draw Thermal Stream( B/L Glass : Circle )
	GLvoid DrawTS_GLASS_RECT();  // Draw Thermal Stream( B/L Glass : Rectangle )
	GLvoid DrawTS_ZONE();        // Draw Thermal Stream( T/S Zone )

	TWndMethod ViewProcOrg;

public:		// User declarations
	__fastcall TfrmStageNavigator(TComponent* Owner);

	void __fastcall ViewProc(TMessage &msg);

	GLvoid ReSizeGLScene(GLsizei width, GLsizei height);

	TPanel* ViewObj;

	void DataInit();
	bool ViewEnabled;


};
//---------------------------------------------------------------------------
//extern PACKAGE TfrmStageNavigator *frmStageNavigator;
//---------------------------------------------------------------------------
#endif
