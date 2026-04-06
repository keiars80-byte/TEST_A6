//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmStageNavigator.h"

#include "uXMLPPID_4Head2.h"
#include "uXMLEtcData.h"
#include "uXMLPosData.h"

#include "uCommon.h"

#include "uAutoStage.h"
#include "uHWEngineObject.h"
#include "uXMLRunData.h"

#include <math.h>
#include "uHWCommon.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"

//TfrmStageNavigator *frmStageNavigator;


static bool active;
static bool fullscreen;
// 2017.01.06 DongBin Glass 그림 위해 int형으로 변경
static int  glass;
static bool recipe;
static bool chklinear;

float transPos;


//---------------------------------------------------------------------------
__fastcall TfrmStageNavigator::TfrmStageNavigator(TComponent* Owner)
	: TForm(Owner)
{
	
}
//---------------------------------------------------------------------------

void TfrmStageNavigator::DataInit()
{
    angle = -1;
    direction = 0;
	push_pull = 0;
    glass_in_out = 0;
	linearmove = 0;

	transPos = 0;

    hRC   = NULL;
    hDC   = NULL;
    hWnd  = NULL;

    active 	    = true;
    fullscreen  = true;
    glass 	    = false;
    recipe 	    = false;
	chklinear   = true;
	s_StageNavi.VISIBLE_BL_CAL_SENSOR = false;

    xrot = 0.0f;
    yrot = 0.0f;
    zrot = 0.0f;

	// Stage Size
	stage_sizeX = 2390000;
	stage_sizeY = 2740000;

	// Glass Size
	glass_sizeX = 2290000;
	glass_sizeY = 2620000;

	move_stageY = 0.0f;
	move_glassY = 0.0f;

	push_posY   = 235000.0f;
	gout_posY   = 1845000.0f;
	gin_posY 	= 205000.0f;

	stage_zpos  = -100.0f;
	glass_zpos  = -100.0f;

	// Scale
	scale_x	    = 43000.0f;
	scale_y 	= 43000.0f;

//	scale_x	    = 32000.0f;
//	scale_y 	= 32000.0f;

	// Zero point
	stage_zeroX = stage_sizeX/2;
	stage_zeroY	= stage_sizeY/2;

    glass_Panel_Cnt = 0;
    glass_Teg_Cnt   = 0;

    if( !CreateGLWindow("", ViewObj->Width, ViewObj->Height, 16, fullscreen))
    {
        return;
    }
    //ViewProcOrg = this->WindowProc;
	//this->WindowProc = &ViewProc;

	glEnable(GL_POINT_SMOOTH);
//	glEnable(GL_LINE_STIPPLE);
	glEnable(GL_POLYGON_SMOOTH);
	glEnable(GL_LINE_SMOOTH);
}

//The function that handles the mouse clicks glutMouseFunc( )
void TfrmStageNavigator::mouse(int x, int y )
{
	GLdouble modelview[16], projection[16];
	GLint viewport[4];
	GLfloat z;
	//get the projection matrix
	glGetDoublev( GL_PROJECTION_MATRIX, projection );
	//get the modelview matrix
	glGetDoublev( GL_MODELVIEW_MATRIX, modelview );
	//get the viewport
	glGetIntegerv( GL_VIEWPORT, viewport );

	//Read the window z co-ordinate
	//(the z value on that point in unit cube)
	glReadPixels( x, viewport[3]-y, 1, 1,
		 GL_DEPTH_COMPONENT, GL_FLOAT, &z );

	//Unproject the window co-ordinates to
	//find the world co-ordinates.
	gluUnProject( x, viewport[3]-y, z, modelview,
		projection, viewport, &objx, &objy, &objz );
}

int TfrmStageNavigator::LoadGLTextures()
{
	int Status = false;

	AUX_RGBImageRec *TextureImage[1];

	memset(TextureImage, 0, sizeof(void*)*1);

	String sFileName = "STAGE.bmp";
	if( HWEngine->IOExist["H1B1"] ) sFileName = "STAGE_BL.bmp";
	String tmp = ExtractFilePath(Application->ExeName) + "Image\\" + sFileName;

	TextureImage[0] = LoadBMP(tmp.c_str());
	if( TextureImage[0] )
	{
		Status = true;

		glGenTextures(1, &texture[0]);

		glBindTexture(GL_TEXTURE_2D, texture[0]);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexImage2D(GL_TEXTURE_2D, 0, 3, TextureImage[0]->sizeX, TextureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, TextureImage[0]->data);
	}
	if( TextureImage[0] )
	{
		if( TextureImage[0]->data )
		{
			free(TextureImage[0]->data);
		}
		free(TextureImage[0]);
	}
	return Status;
}

GLvoid TfrmStageNavigator::ReSizeGLScene(GLsizei width, GLsizei height)
{
	if( height == 0 ) height = 1;

	glViewport(0,0,width,height);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	gluPerspective(45.0f, (GLfloat)width/(GLfloat)height,0.01f,100.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

int TfrmStageNavigator::InitGL(GLvoid)
{
	if( !LoadGLTextures() )
	{
		return false;
	}
	glEnable(GL_TEXTURE_2D);
	glShadeModel(GL_SMOOTH);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

	glEnable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);

	return true;
}

GLvoid TfrmStageNavigator::DrawBL()
{
	int i=0;
	float tR,tG,tB;
	float sizeX, sizeY;

	while( i < MAX_SDPOS )
	{
		if( s_StageNavi.SD_Pos[i].Type == "BL" )
		{
//			int iHeadNum = 0;
//			while( iHeadNum < MAX_HEAD )
//			{
//				ioname = "";
//				ioname = ioname + "H" + IntToStr(iHeadNum+1) + "_B" + IntToStr(iSD+1);
//
//				ret = HWEngine->OnOff[ioname];
//            }
			tR = s_StageNavi.BL_RGB[i].R;
		    tG = s_StageNavi.BL_RGB[i].G;
		    tB = s_StageNavi.BL_RGB[i].B;

		    sizeX = s_StageNavi.SD_Pos[i].sizex;
		    sizeY = s_StageNavi.SD_Pos[i].sizey;

			if( tR != 0 && tG != 0 && tB != 0 )
		    {
		    	glColor4f(tR, tG, tB, 1.0f);
		    	glBegin(GL_QUADS);
		    		glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    		glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    		glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    		glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    	glEnd();
		    }
		}
		++i;
	}
}

GLvoid TfrmStageNavigator::DrawTS_GLASS_CIRCLE()
{
	int i =0;
	float tR,tG,tB;
	float sizeX, sizeY;

//		glBegin(GL_LINE_LOOP);
//
//		glColor4f(1.0f,0.0f,0.0f,1.0f);
//		glTranslatef(0.0f,0.0f,0.0f);
//
//		for( int i = 0; i < 360; i++ )
//		{
//			glVertex3f(cos(PI/180 * i) * 45000, sin(PI/180*i)*45000,glass_zpos); // 원그리기
//			glVertex3f(cos(PI/180 * i) * 0, sin(PI/180*i)*0,glass_zpos); // 채우기
//		}
//		glEnd();

	while( i < MAX_SDPOS )
	{
//		tR = s_StageNavi.BL_RGB[i].R_TS;
//		tG = s_StageNavi.BL_RGB[i].G_TS;
//		tB = s_StageNavi.BL_RGB[i].B_TS;

		tR = 1.0f;
		tG = 0.0f;
		tB = 0.0f;

		glColor4f(tR, tG, tB, 1.0f);
		glBegin(GL_QUADS);
		if( s_StageNavi.SD_Pos[i].Type == "BL" && s_StageNavi.SD_Pos[i].GlassShape == "CIRCLE" )
		{
//			for( int j = 0; j < 360; j++ )
//			{
//				glVertex3f(cos(PI/180 * j) * 45000, sin(PI/180*j)*45000,glass_zpos); // 원그리기
//				glVertex3f(cos(PI/180 * j) * 0, sin(PI/180*j)*0,glass_zpos);         // 채우기
//			}
//			glVertex3f(s_StageNavi.SD_Pos[i].posx - s_StageNavi.SD_Pos[i].sizex/2, s_StageNavi.SD_Pos[i].posy - s_StageNavi.SD_Pos[i].sizey/2, glass_zpos);
//			glVertex3f(s_StageNavi.SD_Pos[i].posx + s_StageNavi.SD_Pos[i].sizex/2, s_StageNavi.SD_Pos[i].posy - s_StageNavi.SD_Pos[i].sizey/2, glass_zpos);
//			glVertex3f(s_StageNavi.SD_Pos[i].posx + s_StageNavi.SD_Pos[i].sizex/2, s_StageNavi.SD_Pos[i].posy + s_StageNavi.SD_Pos[i].sizey/2, glass_zpos);
//			glVertex3f(s_StageNavi.SD_Pos[i].posx - s_StageNavi.SD_Pos[i].sizex/2, s_StageNavi.SD_Pos[i].posy + s_StageNavi.SD_Pos[i].sizey/2, glass_zpos);
		}
		glEnd();
		++i;
	}
}

GLvoid TfrmStageNavigator::DrawTS_GLASS_RECT()
{
	int i =0;
	float tR,tG,tB;
	float sizeX, sizeY;

	while( i < MAX_SDPOS )
	{
		tR = s_StageNavi.BL_RGB[i].R_TS;
		tG = s_StageNavi.BL_RGB[i].G_TS;
		tB = s_StageNavi.BL_RGB[i].B_TS;

		if( tR != 0 && tG !=0 && tB != 0 )
		{
		    glColor4f(tR, tG, tB, 1.0f);
		    glBegin(GL_QUADS);
			if( s_StageNavi.SD_Pos[i].Type == "BL" && s_StageNavi.SD_Pos[i].GlassShape == "RECT" )
			{
		    	sizeX = s_StageNavi.SD_Pos[i].sizex;
		    	sizeY = s_StageNavi.SD_Pos[i].sizey;

		    	if( sizeX == 50000 )
		    	{
		    		sizeX = 84000;
		    	}
		    	else if( sizeX == 100000 )
		    	{
		    		sizeX = 118000;
		    	}
		    	if( sizeY == 100000 )
		    	{
		    		sizeY = 118000;
		    	}
		    	else if( sizeY == 50000 )
		    	{
		    		sizeY = 84000;
		    	}

		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    }
			glEnd();
		}
		++i;
	}
}

GLvoid TfrmStageNavigator::DrawTS_ZONE()
{
	int i =0;
	float tR,tG,tB;
	float sizeX, sizeY;

	while( i < MAX_SDPOS )
	{
		tR = s_StageNavi.BL_RGB[i].R_TS;
		tG = s_StageNavi.BL_RGB[i].G_TS;
		tB = s_StageNavi.BL_RGB[i].B_TS;

		if( tR != 0 && tG !=0 && tB != 0 )
		{
		    glColor4f(tR, tG, tB, 1.0f);
		    glBegin(GL_QUADS);
		    if( s_StageNavi.SD_Pos[i].Type == "TS"  )
			{
		    	sizeX = s_StageNavi.SD_Pos[i].sizex;
		    	sizeY = s_StageNavi.SD_Pos[i].sizey;

		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy - sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx + sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    	glVertex3f(s_StageNavi.SD_Pos[i].posx - sizeX/2, s_StageNavi.SD_Pos[i].posy + sizeY/2, glass_zpos);
		    }
			glEnd();
		}
		++i;
	}
}

GLvoid TfrmStageNavigator::DrawSTAGE()
{
	glBlendFunc(GL_ONE, GL_ZERO);
	glBegin(GL_QUADS);

		glBindTexture(GL_TEXTURE_2D, texture[0]);
		glColor4f(1.0f,1.0f,1.0f,1.0f);

		GLfloat sx = stage_sizeX/2;
		GLfloat sy = stage_sizeY/2;

		glTexCoord2f(0.0f,0.0f);  glVertex3f(-sx, -sy + move_stageY, stage_zpos);
		glTexCoord2f(1.0f,0.0f);  glVertex3f( sx, -sy + move_stageY, stage_zpos);
		glTexCoord2f(1.0f,1.0f);  glVertex3f( sx,  sy + move_stageY, stage_zpos);
		glTexCoord2f(0.0f,1.0f);  glVertex3f(-sx,  sy + move_stageY, stage_zpos);

	glEnd();
}

GLvoid TfrmStageNavigator::DrawGLASS()
{
    // Shinbh 20191211	:	[add] Glass Type Select
//	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
//	else							{	glass = AutoStage->CheckGlassExist();	}
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	if( glass == Full_Glass )
	{
		GLfloat r = 1.0f;
		GLfloat g = 1.0f;
		GLfloat b = 0.0f;
		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(r,g,b,0.5f);
		glTranslatef(0.0f,0.0f,0.0f);

		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		GLfloat gx = glass_sizeX/2;
		GLfloat gy = glass_sizeY/2;

		glBegin(GL_POLYGON);
			glVertex3f(-gx, -gy+40000, glass_zpos);
			glVertex3f(-gx+40000, -gy, glass_zpos);
			glVertex3f( gx, -gy, glass_zpos);
			glVertex3f( gx,  gy, glass_zpos);
			glVertex3f(-gx,  gy, glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f( -gx,  -gy + 40000, glass_zpos);
			glVertex3f( -gx+40000,  -gy, glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();
	}
	else if( glass == TwoGlass )
	{
		GLfloat r = 1.0f;
		GLfloat g = 1.0f;
		GLfloat b = 0.0f;
		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(r,g,b,0.5f);
		glTranslatef(0.0f,0.0f,0.0f);

		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		GLfloat gx = glass_sizeX/2;
		GLfloat gy = glass_sizeY/2;

		GLfloat gx2 = glass_sizeX/2;
		GLfloat gy2 = glass_sizeY/2;

		glBegin(GL_POLYGON);
			glVertex3f(-gx, 80000, glass_zpos);
			glVertex3f(-gx+40000, 40000, glass_zpos);
			glVertex3f( gx, 40000, glass_zpos);
			glVertex3f( gx,  gy, glass_zpos);
			glVertex3f(-gx,  gy, glass_zpos);
		glEnd();
		glBegin(GL_POLYGON);
			glVertex3f(-gx, -gy+40000, glass_zpos);
			glVertex3f(-gx+40000, -gy, glass_zpos);
			glVertex3f( gx, -gy, glass_zpos);
			glVertex3f( gx,  -40000, glass_zpos);
			glVertex3f(-gx,  -40000, glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f(-gx, 80000, glass_zpos);
			glVertex3f(-gx+40000, 40000, glass_zpos);
			glVertex3f( -gx ,  40000 , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f( -gx,  -gy + 40000, glass_zpos);
			glVertex3f( -gx+40000,  -gy, glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();
	}
	else if( glass == One_HalfGlass )
	{
     	GLfloat r = 1.0f;
		GLfloat g = 1.0f;
		GLfloat b = 0.0f;
		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(r,g,b,0.5f);
		glTranslatef(0.0f,0.0f,0.0f);

		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		GLfloat gx = glass_sizeX/2;
		GLfloat gy = glass_sizeY/2;

		glBegin(GL_POLYGON);
			glVertex3f( -gx, -gy + 40000, glass_zpos);
			glVertex3f( -gx + 40000, -gy, glass_zpos);
			glVertex3f( gx, -gy, glass_zpos);
			glVertex3f( gx,  -40000, glass_zpos);
			glVertex3f( -gx,  -40000, glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f( -gx,  -gy + 40000, glass_zpos);
			glVertex3f( -gx+40000,  -gy, glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();
	}
	else if( glass == Two_HalfGlass )
	{
     	GLfloat r = 1.0f;
		GLfloat g = 1.0f;
		GLfloat b = 0.0f;
		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

		glColor4f(r,g,b,0.5f);
		glTranslatef(0.0f,0.0f,0.0f);

		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		GLfloat gx = glass_sizeX/2;
		GLfloat gy = glass_sizeY/2;

		glBegin(GL_POLYGON);
			glVertex3f(-gx, 80000, glass_zpos);
			glVertex3f(-gx+40000, 40000, glass_zpos);
			glVertex3f( gx, 40000, glass_zpos);
			glVertex3f( gx,  gy, glass_zpos);
			glVertex3f(-gx,  gy, glass_zpos);
		glEnd();

		// Shinsw 2024.08.28 Edge tmp
		glColor4f(1.0,0,0,1.0f);
		glBegin(GL_POLYGON);
			glVertex3f(-gx, 80000, glass_zpos);
			glVertex3f(-gx+40000, 40000, glass_zpos);
			glVertex3f( -gx ,  40000 , glass_zpos);
			glVertex3f( -gx ,  -gy , glass_zpos);
		glEnd();
	}
}

GLvoid TfrmStageNavigator::DrawRECIPE()
{
	// Shinsw 2024.08.22 : Glass Type 수정 예정
	int CheckGlass = 0;
//	CheckGlass = 1;//StrToIntDef(RunData->RunData["GLASS"]["CURRUNT_GLASS"],0);

	String sGlassType = RunData->RunData["GLASS"]["RUN_GLASS"];

//	if( HWCommon->GlassCheckPass )
//	{
//		CheckGlass = 3;
//	}
//	else
	{
		if( RunData->RunData["GLASS"]["CST_TYPE"] == "TSP" )
		{
			if		( sGlassType == "A" )	{	CheckGlass = 1;		}	//Type_A_REAR_1
			else if	( sGlassType == "B" )	{	CheckGlass = 2;		}	//Type_B_FRONT_2
		}
		else								{	CheckGlass = 3;		}
	}

	double tmpX, tmpY;
	if( CheckGlass == 3 )
	{
		tmpX = 0;
		tmpY = 0;
	}
	else if( CheckGlass == 1 )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_0 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_0 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_A_0;//
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_90 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_90 - s_StageNavi.Stage_BaseY;
//			tmpX = s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_A_90;
//			tmpY = 0;
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_180 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_180 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = -(s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseY_A_180);
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_A_270 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_A_270 - s_StageNavi.Stage_BaseY;
//			tmpX = -(s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_A_270);
//			tmpY = 0;
		}
	}
	else if( CheckGlass == 2 )
	{
		if( HWEngine->OnOff["STAGE_ANGLE_0"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_0 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_0 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = -(s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_B_0);
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_90"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_90 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_90 - s_StageNavi.Stage_BaseY;
//			tmpX = -(s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_B_90);
//			tmpY = 0;
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_180"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_180 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_180 - s_StageNavi.Stage_BaseY;
//			tmpX = 0;
//			tmpY = (s_StageNavi.Stage_BaseY - s_StageNavi.Glass_BaseY_B_180);
		}
		else if( HWEngine->OnOff["STAGE_ANGLE_270"] == ioOn )
		{
			tmpX = s_StageNavi.Glass_BaseX_B_270 - s_StageNavi.Stage_BaseX;
			tmpY = s_StageNavi.Glass_BaseY_B_270 - s_StageNavi.Stage_BaseY;
//			tmpX = (s_StageNavi.Stage_BaseX - s_StageNavi.Glass_BaseX_B_270);
//			tmpY = 0;
		}
	}
	if( glass != false && PPID->RecipeOpen == true && s_StageNavi.GlassTegPos->Count > 0)
	{
		glLineWidth(0.5);
		glBlendFunc(GL_ONE, GL_ZERO);
		int i = 0;
		S_TEG_POS* tegpos;

		while( i < s_StageNavi.GlassTegPos->Count )
		{
			tegpos = (S_TEG_POS*)s_StageNavi.GlassTegPos->Items[i];

			if( tegpos->RunReady == true )
			{
				glColor4f(0.2f,0.5f,0.5f,1.0f);
				glBegin(GL_QUADS);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY-20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY-20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY+20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY+20000 + tmpY, glass_zpos);
				glEnd();
			}
			else if( tegpos->RunDone == true )
			{
				glColor4f(1.0f,0.0f,0.0f,1.0f);
				glBegin(GL_QUADS);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY-20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY-20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY+20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY+20000 + tmpY, glass_zpos);
				glEnd();
			}

			else if( tegpos->RunMeawaite == true )
			{
				glColor4f(0.5f,0.5f,0.0f,1.0f);
				glBegin(GL_QUADS);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY-20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY-20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY+20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY+20000 + tmpY, glass_zpos);
				glEnd();
			}
			else
			{
				glColor4f(1.0f,0.0f,0.0f,1.0f);
				glBegin(GL_LINE_STRIP);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY-20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY-20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX +20000 + tmpX, tegpos->PosY+20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY+20000 + tmpY, glass_zpos);
				glVertex3f(tegpos->PosX -20000 + tmpX, tegpos->PosY-20000 + tmpY, glass_zpos);
				glEnd();
			}
			++i;
		}
	}
}

GLvoid TfrmStageNavigator::DrawHEAD()
{
	glPushMatrix();

	glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
	glRotatef(0.0f, 0.0f, 0.0f, 1.0f);
	if( chklinear == true )
	{
		glColor4f(1.0f,0.0f,0.0f,1.0f);
		glBlendFunc(GL_ONE, GL_ZERO);
		glTranslatef(0.0f,0.0f,0.0f);

		glLineWidth(5.0);

		for(int i = 0; i < MAX_HEAD; i++)
		{
			glBegin(GL_LINE_STRIP);
			glVertex3f(s_StageNavi.Linear[i].x, s_StageNavi.Linear[i].y-30000, glass_zpos);
			glVertex3f(s_StageNavi.Linear[i].x, s_StageNavi.Linear[i].y+30000, glass_zpos);
			glEnd();

			glBegin(GL_LINE_STRIP);
			glVertex3f(s_StageNavi.Linear[i].x-30000, s_StageNavi.Linear[i].y, glass_zpos);
			glVertex3f(s_StageNavi.Linear[i].x+30000, s_StageNavi.Linear[i].y, glass_zpos);
			glEnd();
		}
	}

	if( s_StageNavi.VISIBLE_BL_CAL_SENSOR )
	{
		glColor4f(1.0f,0.0f,0.0f,1.0f);
		glBlendFunc(GL_ONE, GL_ZERO);
		glTranslatef(0.0f,0.0f,0.0f);

		float PosX = 0;
		float PosY = 0;
		//Shinbh 20191219	:	EQP Select
		EtcData->SetDefaultPath = "DATASECTION|ETC";
		if (EtcData->Value["355 EQP Select"]["Value"] == "True")
		{
			PosX = s_StageNavi.Linear[RL_HEAD].x + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position1", "OffsetX_RL"),0);
			PosY = s_StageNavi.Linear[RL_HEAD].y + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position1", "OffsetY_RL"),0);
		}
		else
		{
			PosX = s_StageNavi.Linear[RC_HEAD].x + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_L"),0);
			PosY = s_StageNavi.Linear[RC_HEAD].y + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_L"),0);		
		
		}
		glLineWidth(3.0);

		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX, PosY-20000, glass_zpos);
		glVertex3f(PosX, PosY+20000, glass_zpos);
		glEnd();

		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX-20000, PosY, glass_zpos);
		glVertex3f(PosX+20000, PosY, glass_zpos);
		glEnd();
		//Shinbh 20191219	:	EQP Select
		EtcData->SetDefaultPath = "DATASECTION|ETC";
		if (EtcData->Value["355 EQP Select"]["Value"] == "True")
		{
			PosX = s_StageNavi.Linear[RR_HEAD].x + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position1", "OffsetX_RR"),0);
			PosY = s_StageNavi.Linear[RR_HEAD].y + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position1", "OffsetY_RR"),0);
		}
		else
		{
			PosX = s_StageNavi.Linear[RC_HEAD].x + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"),0);
			PosY = s_StageNavi.Linear[RC_HEAD].y + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"),0);
		}
		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX, PosY-20000, glass_zpos);
		glVertex3f(PosX, PosY+20000, glass_zpos);
		glEnd();

		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX-20000, PosY, glass_zpos);
		glVertex3f(PosX+20000, PosY, glass_zpos);
		glEnd();
	}

	glPopMatrix();
}

int TfrmStageNavigator::DrawGLScene(GLvoid)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	glScalef(1.0f / scale_x,1.0f / scale_y, 1.0f);

	zrot = -s_StageNavi.Stage_Rotation;

	glTranslatef(0.0f,0.0f,0.0f);

	glPushMatrix();
		glRotatef(xrot, 1.0f, 0.0f, 0.0f);
		glRotatef(yrot, 0.0f, 1.0f, 0.0f);
		glRotatef(zrot, 0.0f, 0.0f, 1.0f);

		DrawSTAGE();

		DrawTS_ZONE();
		DrawTS_GLASS_CIRCLE();
		DrawTS_GLASS_RECT();
		DrawBL();

		DrawGLASS();
	glPopMatrix();

	glPushMatrix();
		glRotatef(0.0, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0, 0.0f, 0.0f, 1.0f);

		DrawRECIPE();
	glPopMatrix();

	DrawHEAD();

	return 1;
}


GLvoid TfrmStageNavigator::KillGLWindow(GLvoid)
{
	if( fullscreen )
	{
		ChangeDisplaySettings(NULL,0);
		ShowCursor(true);
	}

	if(hRC)
	{
		if( !wglMakeCurrent(NULL, NULL))
		{
//			MessageBox(NULL,L"Release of DC and RC failed.",L"SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		}

		if( !wglDeleteContext(hRC) )
		{
			MessageBox(NULL, L"Release rendering context failed.",L"SHUTDOWN ERROR",MB_OK | MB_ICONINFORMATION);
		}
		hRC = NULL;
	}

	if( hDC && !ReleaseDC(hWnd,hDC) )
	{
		MessageBox(NULL, L"Release device context failed.",L"SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		hDC = NULL;
	}

	if( hWnd && !DestroyWindow(hWnd) )
	{
		MessageBox(NULL, L"Could not release hWnd",L"SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION );
		hWnd = NULL;
	}
}


bool TfrmStageNavigator::CreateGLWindow(char* title, int width, int height, int bits, bool fullscreenflag)
{
	GLuint PixelFormat;

	fullscreen = fullscreenflag;

	static PIXELFORMATDESCRIPTOR pfd =
	{
		sizeof(PIXELFORMATDESCRIPTOR),
		1,
		PFD_DRAW_TO_WINDOW |
		PFD_SUPPORT_OPENGL |
		PFD_DOUBLEBUFFER,
		PFD_TYPE_RGBA,
		bits,
		0,0,0,0,0,0,
		0,
		0,
		0,
		0,0,0,0,
		16,
		0,
		0,
		PFD_MAIN_PLANE,
		0,
		0,0,0
	};

	hDC = GetDC(ViewObj->Handle);
	if( !hDC )
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't create a GL device context",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	PixelFormat = ChoosePixelFormat(hDC, &pfd);
	if( !PixelFormat )
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't find a suitable pixelformat.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	if( !SetPixelFormat(hDC, PixelFormat,&pfd))
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't set the pixelformat.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	hRC = wglCreateContext(hDC);
	if( !hRC )
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't create a GL rendering context.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	if( !wglMakeCurrent(hDC, hRC))
	{
		KillGLWindow();
		MessageBox(NULL, L"Can't activate the GL rendering context.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	//SetForegroundWindow(hWnd);
	//::SetFocus(hWnd);
	ReSizeGLScene(width, height);

	if( !InitGL() )
	{
		KillGLWindow();
		MessageBox(NULL, L"Initialization failed.",L"ERROR",MB_OK | MB_ICONEXCLAMATION);
		return false;
	}

	return true;
}
/*
LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
		case WM_ACTIVATE :
		{
			if( !HIWORD(wParam) )
			{
				active = true;
			}
			else
			{
				active = false;
			}
			return 0;
		}

		case WM_SYSCOMMAND :
		{
			switch(wParam)
			{
				case SC_SCREENSAVE :
				case SC_MONITORPOWER :
				return 0;
			}
			break;
		}

		case WM_CLOSE :
		{
			PostQuitMessage(0);
			return 0;
		}

		case WM_KEYDOWN :
		{
//			keys[wParam] = true;
			return 0;
		}

		case WM_KEYUP :
		{
//			keys[wParam] = false;
			return 0;
		}

		case WM_SIZE :
		{
			//frmStageNavigator->ReSizeGLScene(LOWORD(lParam),HIWORD(lParam));
			return 0;
		}
	}
	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}
*/

void __fastcall TfrmStageNavigator::Timer1Timer(TObject *Sender)
{
	if (ViewEnabled == false)
	{
		return ;
	}

	Timer1->Enabled = false;

	MSG msg;
	//bool done = false;

	/*
	if( !DrawGLScene() )
	{
		done = true;
	}
	else
	{
		wglMakeCurrent(hDC, hRC);
		SwapBuffers(hDC);
	}
	*/


	if(PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
	{
		if(msg.message == WM_QUIT )
		{
        	return;
		}
		else
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	wglMakeCurrent(hDC, hRC);
	DrawGLScene();
	SwapBuffers(hDC);

//	if( push_pull == 1 )
//	{
//		move_stageY = 100000;
//		if( move_stageY <= push_posY ) move_stageY += stage_speed;
//
//		if( glass == true )
//		{
//			if( move_glassY  <= push_posY ) move_glassY  += stage_speed;
//		}
//		if( move_stageY >= push_posY && move_glassY  >= push_posY ) push_pull = 0;
//	}
//	else if( push_pull == 2 )
//	{
//		move_stageY = -100000;
//		if( move_stageY >= 0.0f  ) move_stageY -= stage_speed;
//
//		if( glass == true )
//		{
//			if( move_glassY >= 0.0f  ) move_glassY -= stage_speed;
//		}
//
//		if( move_stageY <= 0.0f && move_glassY <= 0.0f ) push_pull = 0;
//
//	}
//
//	if( glass_in_out == 1 )
//	{
//		if( move_glassY > push_posY   ) move_glassY -= glass_speed;
//		else
//		{
//			move_glassY = push_posY;
//			glass_in_out = 0;
//		}
//	}
//	else if( glass_in_out == 2 )
//	{
//		if( move_glassY < gout_posY   ) move_glassY += glass_speed;
//		else
//		{
//			glass = false;
//			recipe = false;
//			move_glassY = gout_posY;
//			glass_in_out = 0;
//		}
//	}

//	glass = AutoStage->CheckGlassExist();

	// Shinbh 20191211	:	[add] Glass Type Select
	if( HWCommon->GlassCheckPass )	{	glass = HWCommon->GlassPassType;		}
	else							{	glass = AutoStage->CheckGlassType();	}

	Timer1->Enabled = true;
}
//---------------------------------------------------------------------------
void __fastcall TfrmStageNavigator::FormClose(TObject *Sender,
      TCloseAction &Action)
{
	Timer1->Enabled = false;

	KillGLWindow();

	Action = caFree;
}
//---------------------------------------------------------------------------
void __fastcall TfrmStageNavigator::FormShow(TObject *Sender)
{
	Timer1->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmStageNavigator::ViewProc(TMessage &msg)
{
	switch( msg.Msg )
	{
		case WM_ACTIVATE :
		{
			if( !HIWORD(msg.WParam) )
			{
				active = true;

			}
			else
			{
				active = false;
            }
		}

		case WM_SYSCOMMAND :
		{
			switch( msg.WParam )
			{
				case SC_SCREENSAVE:
				case SC_MONITORPOWER:
				break;
			}
			break;
		}

		case WM_CLOSE :
		{
			PostQuitMessage(0);
			break;
		}


		case WM_SIZE :
		{
			ReSizeGLScene(msg.LParamLo, msg.LParamHi);
			break;
		}
	}
	ViewProcOrg(msg);
}
//---------------------------------------------------------------------------
