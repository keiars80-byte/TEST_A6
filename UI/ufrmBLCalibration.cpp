//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "ufrmBLCalibration.h"

#include "uHWEngineObject.h"
#include "uCommon.h"
#include "uLogCommon.h"
#include "uJobEndMessage.h"
#include "uJobDataList.h"
#include "uLanguageConvertor.h"  // Kevin add : Language convertor

#include "uXMLRunData.h"
#include "uXMLEtcData.h"
#include "uXMLPosData.h"

#include "uAutoGlassAlign.h"
#include "uAutoStage.h"

#include "uHCSeq.h"
#include "uBLSeq.h"
#include "uBLMeaComm.h"
#include "uTLSeq.h"
#include "uTLMeacomm.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "ufmBL"
#pragma link "ufmHC"
#pragma link "ufmBLMea"
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma link "ufmBL"
#pragma link "ufmBLMea"
#pragma link "ufmHC"
#pragma link "uFmTL"
#pragma resource "*.dfm"

TfrmBLCalibration *frmBLCalibration;

static bool active;
static bool fullscreen;
static bool glass;
static bool recipe;
static bool chklinear;

TStringList* VeriCalStepList;
int VeriSeq;
int VeriStepNum;

//---------------------------------------------------------------------------
__fastcall TfrmBLCalibration::TfrmBLCalibration(TComponent* Owner)
	: TForm(Owner)
{
	PPIDSetup  = new _XMLPPID4Head2;
}
//---------------------------------------------------------------------------

void TfrmBLCalibration::DataInit()
{
	m_MouseFlag = false;
	
	angle = -1;
	direction = 0;
	push_pull = 0;
	glass_in_out = 0;
	linearmove = 0;

	stage_zeroX = stage_sizeX/2;
	stage_zeroY	= stage_sizeY/2;
	glass_Panel_Cnt = 4;
	glass_Teg_Cnt = 3;

	hRC = NULL;
	hDC = NULL;

	hWnd = NULL;

	active 		= true;
	fullscreen  = true;
	glass 		= false;
	recipe 		= false;
	chklinear   = true;

	xrot = 0.0f;
	yrot = 0.0f;
	zrot = 0.0f;

//	// Stage Size
//	stage_sizeX = 1600000;
//	stage_sizeY = 1950000;
//
//	// Glass Size
//	glass_sizeX = 1500000;
//	glass_sizeY = 1850000;

	// Stage Size
	stage_sizeX = 2350000;
	stage_sizeY = 2700000;

	// Glass Size
	glass_sizeX = 2250000;
	glass_sizeY = 2600000;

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

	mouse_x = 0;
	mouse_y = 0;

	D_X = 0.0f;
	D_Y = 0.0f;

	glass_Panel_Cnt = 0;
	glass_Teg_Cnt   = 0;

	ViewObj = pnlBLView;

	if( !CreateGLWindow("", ViewObj->Width, ViewObj->Height, 16, fullscreen))
	{
		return;
	}

	//ViewProcOrg = pnlBLView->WindowProc;
	//pnlBLView->WindowProc = &ViewProc;

	ActiveHead = 4;
//	fmBLFL->Init(ActiveHead);
//	fmBLMea1->Init(1);


	rgrpSelectMEA->Items->Clear();

//	for( int i = 0; i < MAX_BL_MEA; i++ )
//	{
//		rgrpSelectMEA->Items->Add(IntToStr(i+1));
//		BL_MEACOMM[i]->COMM_USE = true;
//	}
	rgrpSelectMEA->ItemIndex = 0;

	fmTLFL->Init(1);
	fmTLFR->Init(2);
	fmTLRL->Init(3);
	fmTLRR->Init(4);

	for( int i = 0; i < MAX_TL; i++ )
	{
		TL_MEACOMM[i]->COMM_USE = true;
	}

	if( RunData->RunData["MODEL"]["TYPE"] == "1" )
	{
		FmHCFL->Init(1);
		FmHCFR->Init(2);
		FmHCRL->Init(3);
		FmHCRR->Init(4);

		tabHC->TabVisible = true;
	}
	else if( RunData->RunData["MODEL"]["TYPE"] == "2" )
	{
	}

	rgHeadSelect->ItemIndex = 0;

//	tmrBLVeriCal->Enabled = false;
//	tmrBLVerification->Enabled = false;
}
//---------------------------------------------------------------------------

//The function that handles the mouse clicks glutMouseFunc( )
void TfrmBLCalibration::mouse(int x, int y )
{
	if( m_MouseFlag == true )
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
}
//---------------------------------------------------------------------------

int TfrmBLCalibration::LoadGLTextures()
{
	int Status = false;

	AUX_RGBImageRec *TextureImage[1];

	memset(TextureImage, 0, sizeof(void*)*1);

	String sFileName = "STAGE.bmp";
//	if( HWEngine->IOExist["H1B1"] ) sFileName = "STAGE_BL.bmp";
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
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::ReSizeGLScene(GLsizei width, GLsizei height)
{
	if( height == 0 ) height = 1;

	glViewport(0,0,width,height);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	gluPerspective(45.0f, (GLfloat)width/(GLfloat)height,0.01f,100.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}
//---------------------------------------------------------------------------

int TfrmBLCalibration::InitGL(GLvoid)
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
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::DrawBL()
{
	int i=0;
	float tR,tG,tB;
	float sizeX, sizeY;

	while( i < MAX_SDPOS )
	{
		tR = s_StageNavi.BL_RGB[i].R;
		tG = s_StageNavi.BL_RGB[i].G;
		tB = s_StageNavi.BL_RGB[i].B;

		sizeX = s_StageNavi.SD_Pos[i].sizex;
		sizeY = s_StageNavi.SD_Pos[i].sizey;

		if( tR != 0 && tG !=0 && tB != 0 )
		{
		    glColor4f(tR, tG, tB, 1.0f);
		    glBegin(GL_QUADS);
		    if( s_StageNavi.SD_Pos[i].Type == "BL" )
			{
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
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::DrawTS_GLASS_CIRCLE()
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
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::DrawTS_GLASS_RECT()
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
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::DrawTS_ZONE()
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
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::DrawSTAGE()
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
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::DrawGLASS()
{
	glass = AutoStage->CheckGlassExist();

	if( glass == true )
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
			glVertex3f(-gx, -gy+30000, glass_zpos);
			glVertex3f(-gx+30000, -gy, glass_zpos);
			glVertex3f( gx, -gy, glass_zpos);
			glVertex3f( gx,  gy, glass_zpos);
			glVertex3f(-gx,  gy, glass_zpos);
		glEnd();
	}
}
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::DrawRECIPE()
{
	if( recipe == true )
	{
		glLineWidth(1.0);
		glBlendFunc(GL_ONE, GL_ZERO);

		S_BLCAL_DATA* caldata;
		for(int i = 0; i < BLSeq->BLCalDataList->Count; i++ )
		{
			caldata = (S_BLCAL_DATA*)BLSeq->BLCalDataList->Items[i];

			glColor4f(1.0f,0.0f,0.0f,1.0f);
			glBegin(GL_LINE_STRIP);
			glVertex3f(caldata->posx -20000 , caldata->posy-20000, glass_zpos);
			glVertex3f(caldata->posx +20000 , caldata->posy-20000, glass_zpos);
			glVertex3f(caldata->posx +20000 , caldata->posy+20000, glass_zpos);
			glVertex3f(caldata->posx -20000 , caldata->posy+20000, glass_zpos);
			glVertex3f(caldata->posx -20000 , caldata->posy-20000, glass_zpos);
			glEnd();
		}
	}
}
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::DrawHEAD()
{
	glPushMatrix();

	glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
	glRotatef(0.0f, 0.0f, 0.0f, 1.0f);
	if( chklinear == true )
	{
		glColor4f(1.0f,0.0f,0.0f,1.0f);
		glBlendFunc(GL_ONE, GL_ZERO);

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

		PosX = s_StageNavi.Linear[RL_HEAD].x + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_L"),0);
		PosY = s_StageNavi.Linear[RL_HEAD].y + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_L"),0);

		glLineWidth(3.0);

		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX, PosY-20000, glass_zpos);
		glVertex3f(PosX, PosY+20000, glass_zpos);
		glEnd();

		glBegin(GL_LINE_STRIP);
		glVertex3f(PosX-20000, PosY, glass_zpos);
		glVertex3f(PosX+20000, PosY, glass_zpos);
		glEnd();

//		PosX = s_StageNavi.Linear[RR_HEAD].x + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"),0);
//		PosY = s_StageNavi.Linear[RR_HEAD].y + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"),0);
		PosX = s_StageNavi.Linear[FR_HEAD].x + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetX_R"),0);
		PosY = s_StageNavi.Linear[FR_HEAD].y + StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "OffsetY_R"),0);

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
//---------------------------------------------------------------------------

int TfrmBLCalibration::DrawGLScene(GLvoid)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	if( rgRot->ItemIndex == 4 ) zrot = -s_StageNavi.Stage_Rotation;
	else	zrot = rgRot->ItemIndex * -90;

	glScalef(1.0f / scale_x,1.0f / scale_y, 1.0f);

	glTranslatef(0.0f,0.0f,0.0f);

	mouse(mouse_x, mouse_y);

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
		glRotatef(0.0f, 1.0f, 0.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(0.0f, 0.0f, 0.0f, 1.0f);

		DrawRECIPE();
	glPopMatrix();

	DrawHEAD();

	D_X = objx;
	D_Y = objy;

	glPushMatrix();

	return 1;
}
//---------------------------------------------------------------------------

GLvoid TfrmBLCalibration::KillGLWindow(GLvoid)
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
			MessageBox(NULL,L"Release of DC and RC failed.",L"SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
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
	/*
	if( !UnregisterClass("OpenGL", hInstance) )
	{
		MessageBox(NULL, "Could not unregister class.","SHUTDOWN ERROR", MB_OK | MB_ICONINFORMATION);
		hInstance = NULL;
	}
	*/
}
//---------------------------------------------------------------------------

bool TfrmBLCalibration::CreateGLWindow(char* title, int width, int height, int bits, bool fullscreenflag)
{
	GLuint PixelFormat;

	fullscreen = fullscreenflag;

	//hInstance = GetModuleHandle(NULL);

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
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::pnlBLViewMouseMove(TObject *Sender,
	  TShiftState Shift, int X, int Y)
{
	mouse_x = X;
	mouse_y = Y;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::tmrViewBLCalTimer(TObject *Sender)
{
	tmrViewBLCal->Enabled = false;

	MSG msg;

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

//	if( ActiveHead != BLSeq->HEAD_ID )
//	{
//		ActiveHead = BLSeq->HEAD_ID;
//		fmBLFL->Init(ActiveHead);
//	}

//	float NowHeadPos = HWEngine->ReadLP["REAR_LEFT_HEAD"] -  AutoGlassAlign->RLCenterX;
	int SelectMea = 1;
//	if( NowHeadPos < 0 )
//	{
//		SelectMea = 1;
//	}
//	else
//	{
//		SelectMea = 2;
//	}
	SelectMea = BLSeq->SELECT_MEA;
	if( fmBLMea1->Index + 1 != SelectMea )	fmBLMea1->Init(SelectMea);

	if( BL_MEACOMM[SelectMea-1]->CTRL->Name == "YLC101" )
    {
		if( chkMapUse->Checked == false )
        {
			pnlMea->Caption = BL_MEACOMM[SelectMea-1]->Get_Value("SENSOR");
        }
        else
        {
			double tmp = StrToFloatDef(BL_MEACOMM[SelectMea-1]->Get_Value("SENSOR"),0);
			int    bit = StrToIntDef(BL_MEACOMM[SelectMea-1]->Get_Value("BIT"),0);

			double ret = BLSeq->MAP_DATA[tmp][bit];

			pnlMea->Caption = FormatFloat("0.0", ret);
        }
    }
	else
	{
		pnlMea->Caption = BL_MEACOMM[SelectMea-1]->Get_Value("PV");
	}

	if( cboxRealENG->Checked == true )
	{
		pnlRunENG->Caption = BLSeq->REAL_ENG;
	}

	//jeonjaehoon 20180528 : TopLight add
	pnlLuxMeterFL->Caption = TL_MEACOMM[0]->Get_Value("PV");
	pnlLuxMeterFR->Caption = TL_MEACOMM[1]->Get_Value("PV");
	pnlLuxMeterRL->Caption = TL_MEACOMM[2]->Get_Value("PV");
	pnlLuxMeterRR->Caption = TL_MEACOMM[3]->Get_Value("PV");

	tmrViewBLCal->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::FormClose(TObject *Sender,
      TCloseAction &Action)
{
	tmrViewBLCal->Enabled = false;
	tmrBLVeriCal->Enabled = false;
	tmrBLVerification->Enabled = false;

	fmBLFL->tmrView->Enabled  = false;
	fmBLMea1->tmrView->Enabled  = false;

	if( fmBLFL ) delete fmBLFL;
	if( fmBLMea1 ) delete fmBLMea1;

	KillGLWindow();
	delete PPIDSetup;

	frmBLCalibration = NULL;
	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::FormShow(TObject *Sender)
{
	DataInit();

	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;

	TLSeq[0]->TLBITReadInfo();
	lab_WhiteLUXRangeValue->Caption  =  FloatToStr(s_TL.WHITE_LUX_MIN) 	+ " ~ " + FloatToStr(s_TL.WHITE_LUX_MAX);
	lab_RedLUXRangeValue->Caption    =  FloatToStr(s_TL.RED_LUX_MIN) 		+ " ~ " + FloatToStr(s_TL.RED_LUX_MAX);
	lab_GreenLUXRangeValue->Caption  =  FloatToStr(s_TL.GREEN_LUX_MIN) 	+ " ~ " + FloatToStr(s_TL.GREEN_LUX_MAX);
	lab_BlueLUXRangeValue->Caption   =  FloatToStr(s_TL.BLUE_LUX_MIN) 	+ " ~ " + FloatToStr(s_TL.BLUE_LUX_MAX);

	tmrViewBLCal->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::btnBLRecipeLoadClick(TObject *Sender)
{
	String Path = OpenDialog("PPID\\", "PPID|*.xml");

	if (Path == "" ) return;
    Path = ExtractFileName(Path);
    Path = "PPID\\" + Path;

	PPIDSetup->Open(Path);

	String filename = ExtractFileName(Path);

	filename = filename.SubString(1,filename.Pos(".")-1);

	pnlRecipeName->Caption = filename;

	LoadPosition();
}
//---------------------------------------------------------------------------

String TfrmBLCalibration::OpenDialog(String Path, String Filter)
{
    TOpenDialog *OpenDlg;
    String sDir = "", sFileName = "";

    OpenDlg = new TOpenDialog(NULL);

	OpenDlg->Filter = Filter ;

	sDir = ExtractFilePath(Application->ExeName) +  Path;
	OpenDlg->FileName = "";
	OpenDlg->InitialDir = sDir;

	String DialogData;

    if(OpenDlg->Execute() == true)
    {
		DialogData = OpenDlg->FileName;
    }

    delete OpenDlg;
    OpenDlg = NULL;
    return DialogData;
}
//---------------------------------------------------------------------------

void TfrmBLCalibration::LoadPosition()
{
	BLSeq->BLCalDataInit();

	recipe = true;

	agrdBLPos->ClearAll();

	agrdBLPos->ColCount = 7;
	agrdBLPos->RowCount = 2;

	agrdBLPos->Cells[0][0] = "";
	agrdBLPos->Cells[1][0] = "Group Name";
	agrdBLPos->Cells[2][0] = "X";
	agrdBLPos->Cells[3][0] = "Y";
	agrdBLPos->Cells[4][0] = "IO";
	agrdBLPos->Cells[5][0] = "Head";
	agrdBLPos->Cells[6][0] = "NIT";

	agrdBLPos->ColWidths[0] = 20;
	agrdBLPos->ColWidths[1] = 80;
	agrdBLPos->ColWidths[2] = 70;
	agrdBLPos->ColWidths[3] = 70;
	agrdBLPos->ColWidths[4] = 30;
	agrdBLPos->ColWidths[5] = 40;
	agrdBLPos->ColWidths[6] = 50;


	String alignname = PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Align recipe", "Value");

	AutoGlassAlign->LoadAlignData(alignname);

	TiXmlElement*  GeneralNode = PPIDSetup->GetNode("DATASECTION|GROUP|POSITION");;
	TiXmlElement*  GeneralNode1 = PPIDSetup->GetNode("DATASECTION|MEASURE");


	GeneralNode = GeneralNode->FirstChildElement() ;
	GeneralNode1 = GeneralNode1->FirstChildElement() ;


	TStringList *blNitList = new TStringList;

	// JHCho 2014-11-12
	PPIDSetup->GetBLMultiEnableValue(blNitList);


	while (GeneralNode != NULL)  // group
	{
		String data5 = GeneralNode->Attribute("Name");
		String BLIO = GeneralNode->Attribute("BLIO") ;

		if( BLIO != "" )
		{
			String data1 = GeneralNode->Attribute("Name");

			GeneralNode1 = PPIDSetup->GetNode("DATASECTION|MEASURE");
			GeneralNode1 = GeneralNode1->FirstChildElement() ;

			while (GeneralNode1 != NULL)
			{
				if( GeneralNode1->Attribute("FL") == data1 )
				{
					for (int i = 0 ; i < blNitList->Count ; i++)
					{
						S_BLCAL_DATA* caldata = new S_BLCAL_DATA;
						caldata->HeadID = 1;
						MakeBLCalData(caldata,data1,StrToFloat(blNitList->Strings[i]),GeneralNode);
					}
				}
				else if( GeneralNode1->Attribute("FR") == data1 )
				{
					for (int i = 0 ; i < blNitList->Count ; i++)
					{
						S_BLCAL_DATA* caldata = new S_BLCAL_DATA;
						caldata->HeadID = 2;
						MakeBLCalData(caldata,data1,StrToFloat(blNitList->Strings[i]),GeneralNode);
					}
				}
				else if( GeneralNode1->Attribute("RL") == data1 )
				{
					for (int i = 0 ; i < blNitList->Count ; i++)
					{
						S_BLCAL_DATA* caldata = new S_BLCAL_DATA;
						caldata->HeadID = 3;
						MakeBLCalData(caldata,data1,StrToFloat(blNitList->Strings[i]),GeneralNode);
					}
				}
				else if( GeneralNode1->Attribute("RR") == data1 )
				{
					for (int i = 0 ; i < blNitList->Count ; i++)
					{
						S_BLCAL_DATA* caldata = new S_BLCAL_DATA;
						caldata->HeadID = 4;
						MakeBLCalData(caldata,data1,StrToFloat(blNitList->Strings[i]),GeneralNode);
					}
				}
			   GeneralNode1 = 	GeneralNode1->NextSiblingElement();
			}
		}
	   GeneralNode = GeneralNode->NextSiblingElement();
	}

	for( int i = 1; i <= agrdBLPos->RowCount; i++ )
	{
		agrdBLPos->RowColor[i] = clWindow;
    }
}
//---------------------------------------------------------------------------

void TfrmBLCalibration::BLDefalutLoadPosition()
{
	agrdBLDefalutPos->ClearAll();

	agrdBLDefalutPos->ColCount = 6;
	agrdBLDefalutPos->RowCount = 2;

	agrdBLDefalutPos->Cells[0][0] = "";
	agrdBLDefalutPos->Cells[1][0] = "Name";
	agrdBLDefalutPos->Cells[2][0] = "X";
	agrdBLDefalutPos->Cells[3][0] = "Y";
	agrdBLDefalutPos->Cells[4][0] = "IO";
	agrdBLDefalutPos->Cells[5][0] = "Head";

	agrdBLDefalutPos->ColWidths[0] = 50;
	agrdBLDefalutPos->ColWidths[1] = 50;
	agrdBLDefalutPos->ColWidths[2] = 70;
	agrdBLDefalutPos->ColWidths[3] = 70;
	agrdBLDefalutPos->ColWidths[4] = 50;
	agrdBLDefalutPos->ColWidths[5] = 50;

	for( int i = 0; i < MAX_SDPOS; i++ )
	{
		String data1 = "";
		String data2 = "";
		String data3 = "";
		String data4 = "";
		String data5 = "";

		data1 = s_StageNavi.SD_Pos[i].name;

		if( data1.Pos("BL") > 0 )
		{
			data2 = FloatToStr(s_StageNavi.SD_Pos[i].posx);
			data3 = FloatToStr(s_StageNavi.SD_Pos[i].posy);

			data4 = s_StageNavi.SD_Pos[i].IO;

			switch( rgHeadSelect->ItemIndex )
			{
				case 0 : data5 = 1; break;
				case 1 : data5 = 2; break;
				case 2 : data5 = 3; break;
				case 3 : data5 = 4; break;
			}

			AddGrid(agrdBLDefalutPos, 6," ", data1.c_str(), data2.c_str(), data3.c_str(), data4.c_str(), data5.c_str() );
		}
	}
}
//---------------------------------------------------------------------------

int TfrmBLCalibration::AddGrid(TAdvStringGrid *grid, int Count, char *Name, ...)
{
    //std::auto_ptr <TStringList > NameList(new TStringList);

    TStringList *NameList = new TStringList;

	va_list ap;

    va_start(ap, Name); /* °¡º¯ ÆÄ¶ó¸ÞÅÍ°¡ a ´ÙÀ½ºÎÅÍ ½ÃÀÛµÊÀ» ¾Ë¸² */

    String JobName ;
    JobName = Name;

	wchar_t *tmpName ;

    NameList->Add(Trim(JobName));
    for (int i = 0; i < Count - 1; i++)
    {
		tmpName = va_arg(ap, wchar_t * );
        JobName = tmpName;
        NameList->Add(Trim(JobName));
    }

    va_end(ap); /* °¡º¯ ÆÄ¶ó¸ÞÅÍ¸¦ ´Ù »ç¿ëÇÔ */

    int RowIndex = 0;
    if (grid->RowCount == 2 )
    {

        bool flag = false;
        for (int i = 0; i < NameList->Count ; i++)
        {
            if (Trim(grid->Cells[i][1]) != "")
            {
                flag = true;
            }
        }
        if (flag == false)
        {
			RowIndex = 1;
        }
    }

    if (RowIndex == 0)
    {
        grid->AddRow();
	}

    RowIndex = grid->RowCount - 1;
	for (int i = 0; i < NameList->Count ; i++)
	{
        grid->Cells[i][RowIndex] = NameList->Strings[i];
    }

	NameList->Clear();
	delete NameList;

	return RowIndex;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::pnlBLViewMouseEnter(TObject *Sender)
{
	m_MouseFlag = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::pnlBLViewMouseLeave(TObject *Sender)
{
	m_MouseFlag = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::pnlBLViewClick(TObject *Sender)
{
	float nxs, nxe, nys, nye, sizex, sizey;

	String ioname = "";
	bool ret;

	float rotation = 0.0;

	if( rgRot->ItemIndex == 4 )
	{
		rotation = -s_StageNavi.Stage_Rotation;
	}
	else
	{
		rotation = rgRot->ItemIndex * -90;
	}

	for( int i = 0; i < MAX_SDPOS; i++ )
	{
		sizex = s_StageNavi.SD_Pos[i].sizex;
		sizey = s_StageNavi.SD_Pos[i].sizey;

		rot(&nxs,&nys, s_StageNavi.SD_Pos[i].posx - sizex/2, s_StageNavi.SD_Pos[i].posy - sizey/2,0,0,rotation*PI/180);
		rot(&nxe,&nye, s_StageNavi.SD_Pos[i].posx + sizex/2, s_StageNavi.SD_Pos[i].posy + sizey/2,0,0,rotation*PI/180);

		if( nxs > nxe ) swap(nxs, nxe);
		if( nys > nye ) swap(nys, nye);

		if( s_StageNavi.SD_Pos[i].Type == "BL" )
		{
			if(  D_X > nxs && D_X < nxe &&
				 D_Y > nys && D_Y < nye )
			{
				ioname = ioname + "H" + ActiveHead + "_B" + s_StageNavi.SD_Pos[i].IO;

				ret = HWEngine->OnOff[ioname];

				BLSeq->AllOffIO();

				if( ret == ioOff )
				{
					pnlBLNum->Caption = "BL : " + ioname;
					HWEngine->OnOff[ioname] = ioOn;
				}
				else
				{
					pnlBLNum->Caption = "BL : ";
				}
				return;
			}
		}
	}

	pnlBLNum->Caption = "BL : ";
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::sbtnCalStopClick(TObject *Sender)
{
	BLSeq->AllOffIO();
	cboxRealENG->Checked = false;
	int ret = MessageDlg("Do you want to stop all back light?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;
	JobDataList->Start("BL_STOP_DEFAULT");
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::sbtnMapDataCalClick(TObject *Sender)
{
	BLSeq->AllOffIO();
	cboxRealENG->Checked = true;
	BLSeq->HEAD_ID = edtCalHeadNum->Text.ToIntDef(1);
	BLSeq->IO_NAME = edtCalIONum->Text.ToIntDef(1);
	BLSeq->SELECT_MEA = StrToIntDef(rgrpSelectMEA->Items->Strings[rgrpSelectMEA->ItemIndex],1);
	String tmpJobName = "BL_Make_MapData";
	JobDataList->Start(tmpJobName);
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::sbtnDefaultCalClick(TObject *Sender)
{
	int ret = MessageDlg("Would you like to execute B/L calibration?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	BLSeq->AllOffIO();
	BLSeq->HEAD_ID = edtCalHeadNum->Text.ToIntDef(1);
	BLSeq->IO_NAME = edtCalIONum->Text.ToIntDef(1);
	BLSeq->SELECT_MEA = StrToIntDef(rgrpSelectMEA->Items->Strings[rgrpSelectMEA->ItemIndex],1);
	String tmpJobName = "BL_CAL_DEFAULT";
	JobDataList->Start(tmpJobName);
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::sbtnBLRecipeCalStartClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to execute B/L calibration?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	String tmpJobName = "BL_Calibration";

	if( pnlRecipeName->Caption == "" )
	{
	    MessageDlg("Recipe is not selected.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	if (JobDataList->GetState(tmpJobName) != jbsRun)
	{
		BLSeq->AllOffIO();
		JobDataList->Start(tmpJobName);
		JobEndCheck->AddMsg(tmpJobName, "Back light calibration finished.");

		BLSeq->BLCalGrid = (void*) agrdBLPos;
	}
	else
	{
		MessageDlg("Back light calibration is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::sbtnBLDefaultRunClick(TObject *Sender)
{
	BLSeq->AllOffIO();

	cboxRealENG->Checked = true;
	for( int i = 0; i < MAX_BL_MEA; i++ )
	{
		BL_MEACOMM[i]->COMM_USE = true;
	}

	BLSeq->HEAD_ID = edtCalHeadNum->Text.ToIntDef(1);
	BLSeq->IO_NAME = edtCalIONum->Text.ToIntDef(1);
	BLSeq->NOW_ENG = edtDefaultRunNit->Text.ToIntDef(1000);
	String tmpJobName = "BLMEA_DEFAULT";
	JobDataList->Start(tmpJobName);
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::btnBLPosLoadClick(TObject *Sender)
{
	BLDefalutLoadPosition();
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::btnRecipePosMove(TObject *Sender)
{
	float posx = 0;
	float posy = 0;

	float nx = 0;
	float ny = 0;

	posx = StrToFloatDef(agrdBLDefalutPos->Cells[2][agrdBLDefalutPos->Row],0);
	posy = StrToFloatDef(agrdBLDefalutPos->Cells[3][agrdBLDefalutPos->Row],0);

	int Ret = MessageDlg("Do you want to move to the selected B/L position?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";

	rot(&nx,&ny, posx, posy,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);

	EtcData->SetDefaultPath = "DATASECTION|NAVI";

	switch( rgHeadSelect->ItemIndex )
	{
		case 0 :
			JobDataList->Variable["MoveLinearAll"]["RL"] = nx + AutoGlassAlign->RLCenterX;
			JobDataList->Variable["MoveLinearAll"]["RG"] = ny + AutoGlassAlign->RLCenterY;
		break;

		case 1 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = nx + AutoGlassAlign->FLCenterX;
			JobDataList->Variable["MoveLinearAll"]["FG"] = ny + AutoGlassAlign->FLCenterY;
		break;

		case 2 :
			JobDataList->Variable["MoveLinearAll"]["RR"] = nx + AutoGlassAlign->RRCenterX;
			JobDataList->Variable["MoveLinearAll"]["RG"] = ny + AutoGlassAlign->RRCenterY;
		break;

		case 3 :
			JobDataList->Variable["MoveLinearAll"]["FR"] = nx + AutoGlassAlign->FRCenterX;
			JobDataList->Variable["MoveLinearAll"]["FG"] = ny + AutoGlassAlign->FRCenterY;
		break;
	}
	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::btnBLIOOnOffClick(TObject *Sender)
{
	String headname = IntToStr(rgHeadSelect->ItemIndex + 1) ;
	String ioname = agrdBLDefalutPos->Cells[4][agrdBLDefalutPos->Row];

	ioname = "H" + headname + "_B" + ioname;

	_IOOnOff io = HWEngine->OnOff[ioname];

	BLSeq->HeadIOOff(StrToIntDef(headname,0));

	if( io == ioOn )
	{
		pnlBLNum->Caption = "BL : ";
		HWEngine->OnOff[ioname] = ioOff;
	}
	else
	{
		pnlBLNum->Caption = "BL : " + ioname;
        HWEngine->OnOff[ioname] = ioOn;
    }
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::btnVeriCalStartClick(TObject *Sender)
{
	BLSeq->AllOffIO();

	BLSeq->BLCalGrid = NULL;

	VeriSeq = 0;
	tmrBLVeriCal->Enabled = true;
	tmrUniformaityTest->Enabled = false;
	tmrBLVerification->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::tmrBLVeriCalTimer(TObject *Sender)
{
	tmrBLVeriCal->Enabled = false;

	switch( VeriSeq )
	{
		case 0 :
			BLSeq->BLCalDataInit();

			VeriCalStepList = new TStringList;
			VeriCalStepList->Clear();

			agrdBLDefalutPos->Row = 1;

			VeriCalStepList->Add("300");
//			VeriCalStepList->Add("500");
//			VeriCalStepList->Add("1000");
//			VeriCalStepList->Add("1500");
//			VeriCalStepList->Add("2000");
//			VeriCalStepList->Add("2500");
//			VeriCalStepList->Add("3000");
//			VeriCalStepList->Add("3500");
			VeriCalStepList->Add("4000");
//			VeriCalStepList->Add("4500");
//			VeriCalStepList->Add("5000");
//			VeriCalStepList->Add("5500");
//			VeriCalStepList->Add("6000");
//			VeriCalStepList->Add("6500");
			VeriCalStepList->Add("7000");
//			VeriCalStepList->Add("7500");
//			VeriCalStepList->Add("8000");
//			VeriCalStepList->Add("8500");
//			VeriCalStepList->Add("9000");
//			VeriCalStepList->Add("9500");
//			VeriCalStepList->Add("10000");
//			VeriCalStepList->Add("10500");
			VeriCalStepList->Add("11000");
//			VeriCalStepList->Add("11500");
//			VeriCalStepList->Add("12000");
//			VeriCalStepList->Add("12500");
//			VeriCalStepList->Add("13000");
//			VeriCalStepList->Add("13500");
//			VeriCalStepList->Add("14000");
//			VeriCalStepList->Add("14500");
			VeriCalStepList->Add("15000");

			VeriSeq++;
		break;

		case 1 :
		{

			EtcData->SetDefaultPath = "DATASECTION|NAVI";

			for( int i = 1; i < agrdBLDefalutPos->RowCount; i++ )
			{
				for( int j = 0; j < VeriCalStepList->Count; j++ )
				{
					S_BLCAL_DATA* VeriCalData = new S_BLCAL_DATA;

					VeriCalData->recipename = "VERI" + agrdBLDefalutPos->Cells[5][i];
					VeriCalData->gname = "VERI";
					VeriCalData->pname = "VERI";

					VeriCalData->ioname = agrdBLDefalutPos->Cells[4][i];
					VeriCalData->HeadID = StrToFloatDef(agrdBLDefalutPos->Cells[5][i],0);

					float nx, ny, posx, posy;
					posx = StrToFloatDef(agrdBLDefalutPos->Cells[2][i],0);
					posy = StrToFloatDef(agrdBLDefalutPos->Cells[3][i],0);
					rot(&nx,&ny, posx, posy,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);

					VeriCalData->posx = nx;
					VeriCalData->posy = ny;

					VeriCalData->Index  = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "Index"),0);;//StrToFloatDef(PosData->GetAttribute("DATASECTION|STAGE_POS", "Angle 270", "Value"),0);
					VeriCalData->Theta  = StrToFloatDef(PosData->GetAttribute("DATASECTION|BL", "Position", "Theta"),0);//StrToFloatDef(PosData->GetAttribute("DATASECTION|THETA_POS", "Theta 270", "Value"),0);

					VeriCalData->nit = StrToFloatDef(VeriCalStepList->Strings[j],0);

					BLSeq->BLCalDataList->Add((void*)VeriCalData);
				}
			}

//			if( agrdBLDefalutPos->RowCount-1 > agrdBLDefalutPos->Row )
//			{
//				agrdBLDefalutPos->Row = agrdBLDefalutPos->Row+1;
//			}
//			else
//			{
				VeriSeq++;
//			}
		}
		break;

		case 2 :
			tmrBLVeriCal->Enabled = false;
			delete VeriCalStepList;
			JobDataList->Start("BL_Calibration");
			JobEndCheck->AddMsg("BL_Calibration", "Back light calibration for verification is finished.");
			return;
	}

	tmrBLVeriCal->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::btnVeriCalStopClick(TObject *Sender)
{
	BLSeq->AllOffIO();

	tmrBLVeriCal->Enabled = false;
	tmrBLVerification->Enabled = false;

	JobDataList->Start("BL_STOP_DEFAULT");
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::sbtnBLRecipeCalStopClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to stop B/L calibration?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	JobDataList->Start("BL_STOP_DEFAULT");
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::btnBLVerificationClick(TObject *Sender)
{
	BLSeq->AllOffIO();

	VeriSeq = 0;
	tmrBLVeriCal->Enabled = false;
	tmrUniformaityTest->Enabled = false;
	tmrBLVerification->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::tmrBLVerificationTimer(TObject *Sender)
{
	tmrBLVerification->Enabled = false;

	switch( VeriSeq )
	{
		case 0 :
			VeriCalStepList = new TStringList;
			VeriCalStepList->Clear();
			BLSeq->BLCalDataInit();

			VeriStepNum = 0;

			agrdBLDefalutPos->Row = 1;

			VeriCalStepList->Add("300");
//			VeriCalStepList->Add("1000");
//			VeriCalStepList->Add("2000");
//			VeriCalStepList->Add("3000");
			VeriCalStepList->Add("4000");
//			VeriCalStepList->Add("5000");
//			VeriCalStepList->Add("6000");
			VeriCalStepList->Add("7000");
//			VeriCalStepList->Add("8000");
//			VeriCalStepList->Add("9000");
//			VeriCalStepList->Add("10000");
			VeriCalStepList->Add("11000");
//			VeriCalStepList->Add("12000");
//			VeriCalStepList->Add("13000");
//			VeriCalStepList->Add("14000");
			VeriCalStepList->Add("15000");

			VeriSeq++;
		break;

		case 1 :
			EtcData->SetDefaultPath = "DATASECTION|NAVI";

			for( int i = 1; i < agrdBLDefalutPos->RowCount; i++ )
			{
				for( int j = 0; j < VeriCalStepList->Count; j++ )
				{
					S_BLCAL_DATA* VeriCalData = new S_BLCAL_DATA;

					VeriCalData->recipename = "VERI" + agrdBLDefalutPos->Cells[5][i];
					VeriCalData->gname = "VERI";
					VeriCalData->pname = "VERI";

					VeriCalData->ioname = agrdBLDefalutPos->Cells[4][i];
					VeriCalData->HeadID = StrToFloatDef(agrdBLDefalutPos->Cells[5][i],0);

					float nx, ny, posx, posy;
					posx = StrToFloatDef(agrdBLDefalutPos->Cells[2][i],0);
					posy = StrToFloatDef(agrdBLDefalutPos->Cells[3][i],0);
					rot(&nx,&ny, posx, posy,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);

					VeriCalData->posx = nx;
					VeriCalData->posy = ny;

			    	VeriCalData->Index  = StrToFloatDef(PosData->GetAttribute("DATASECTION|STAGE_POS", "Angle 0", "Value"),0);
					VeriCalData->Theta  = StrToFloatDef(PosData->GetAttribute("DATASECTION|THETA_POS", "Theta 0", "Value"),0);

					VeriCalData->nit = StrToFloatDef(VeriCalStepList->Strings[j],0);

					BLSeq->BLCalDataList->Add((void*)VeriCalData);
				}
			}

			VeriSeq++;
		break;

		case 2 :
			tmrBLVerification->Enabled = false;
			delete VeriCalStepList;
			JobDataList->Start("BLMea_Verification");
			JobEndCheck->AddMsg("BLMea_Verification", "Back light Verification finished.");
			return;
	}

	tmrBLVerification->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::Button1Click(TObject *Sender)
{
	int Ret = MessageDlg("Do you want to move to the selected B/L position?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (Ret != mrYes) return;

	float posx = 0;
	float posy = 0;

	int HeadID = StrToIntDef(agrdBLPos->Cells[5][agrdBLPos->Row],0);

	posx = StrToFloatDef(agrdBLPos->Cells[2][agrdBLPos->Row],0);
	posy = StrToFloatDef(agrdBLPos->Cells[3][agrdBLPos->Row],0);

	JobDataList->Variable["MoveLinearAll"]["FL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["FG"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RL"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RR"] = "AVOID";
	JobDataList->Variable["MoveLinearAll"]["RG"] = "AVOID";

	EtcData->SetDefaultPath = "DATASECTION|NAVI";

	switch( HeadID )
	{
		case 1 :
			JobDataList->Variable["MoveLinearAll"]["FL"] = posx + AutoGlassAlign->FLCenterX;
			JobDataList->Variable["MoveLinearAll"]["FG"] = posy + AutoGlassAlign->FLCenterY;
		break;

		case 2 :
			JobDataList->Variable["MoveLinearAll"]["FR"] = posx + AutoGlassAlign->FRCenterX;
			JobDataList->Variable["MoveLinearAll"]["FG"] = posy + AutoGlassAlign->FRCenterY;
		break;

		case 3 :
			JobDataList->Variable["MoveLinearAll"]["RL"] = posx + AutoGlassAlign->RLCenterX;
			JobDataList->Variable["MoveLinearAll"]["RG"] = posy + AutoGlassAlign->RLCenterY;
		break;

		case 4 :
			JobDataList->Variable["MoveLinearAll"]["RR"] = posx + AutoGlassAlign->RRCenterX;
			JobDataList->Variable["MoveLinearAll"]["RG"] = posy + AutoGlassAlign->RRCenterY;
		break;
	}

	JobDataList->Start("MoveLinearAll");
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::btnBLRunStartClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to execute B/L Run?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	if( pnlRecipeName->Caption == "" )
	{
		MessageDlg("Recipe is not open.", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

//	float nit = StrToFloatDef(PPIDSetup->GetAttribute("DATASECTION|GENERAL|BASIC" , "Back light", "Value"),0);

	int Row = agrdBLPos->Row;
	int headid = StrToIntDef(agrdBLPos->Cells[5][Row],0);

	if( ActiveHead != headid )
	{
		BLSeq->HEAD_ID = headid;
		ActiveHead = headid;
		fmBLFL->Init(ActiveHead);
	}

	BLSeq->BL_MEA[headid-1]->RECIPE_NAME = pnlRecipeName->Caption;
	BLSeq->BL_MEA[headid-1]->IO_NAME     = agrdBLPos->Cells[4][Row];
//	BLSeq->BL_MEA[headid-1]->MEA_ENG	 = nit;
	BLSeq->BL_MEA[headid-1]->MEA_ENG	 = StrToInt(agrdBLPos->Cells[6][Row]);
	BLSeq->BL_MEA[headid-1]->GROUPNAME   = agrdBLPos->Cells[1][Row];
	BLSeq->BL_MEA[headid-1]->PAD_NAME	 = "1";

	BLSeq->SELECT_MEA = 1;

	String Name = "";
	switch( headid )
	{
		case 1 : Name = "FL"; break;
		case 2 : Name = "FR"; break;
		case 3 : Name = "RL"; break;
		case 4 : Name = "RR"; break;
	}

	BLSeq->HeadIOOff(headid);

	JobDataList->Start("MachineLampOff");
	JobDataList->Start("IonizerOff");
	JobDataList->Start("MachineLampOff");
	JobDataList->Start("IlluminatorOff");
	JobDataList->Start("FFUOff");
	JobDataList->Start("ServoOff");

	String tmpJobName = Name + "_BLMEA";
	JobDataList->Start(tmpJobName);
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::rgrpBLHeadClick(TObject *Sender)
{
	switch( rgrpBLHead->ItemIndex )
	{
		case 0 : ActiveHead = 3; break;
		case 1 : ActiveHead = 1; break;
		case 2 : ActiveHead = 4; break;
		case 3 : ActiveHead = 2; break;
	}

	fmBLFL->Init(ActiveHead);
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::FormCloseQuery(TObject *Sender, bool &CanClose)

{
	int ret = MessageDlg("Do you want to close ?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0);
	if (ret == mrYes)
	{
		CanClose = true;
	}
	else
	{
		CanClose = false;
	}

}
//---------------------------------------------------------------------------

void TfrmBLCalibration::MakeBLCalData(void *tmp, String Name,float nit,TiXmlElement* tmpNode)
{
	S_BLCAL_DATA* caldata  = (S_BLCAL_DATA*) tmp;
	if( caldata->HeadID == 0 ) return;

	float posx,posy;

	if (tmpNode->Attribute ("X_Position") == "") return;
	if (tmpNode->Attribute("Y_Position") == "") return;
	if (tmpNode->Attribute("BLIO") == "") return;

	posx  = StrToFloatDef(tmpNode->Attribute("X_Position"),0);
	posy  = StrToFloatDef(tmpNode->Attribute("Y_Position"),0);

	String data2 = FormatFloat("0.0",posx);
	String data3 = FormatFloat("0.0",posy);
	String data4 = tmpNode->Attribute("BLIO");

	caldata->gname = Name;
	caldata->pname = "1";
	caldata->nit   = nit;
	caldata->ioname = data4;

	caldata->posx =  posx;
	caldata->posy =  posy;

	caldata->Index  = AutoGlassAlign->GetStageAnglePos();
	caldata->Theta  = AutoGlassAlign->GetThetaAnglePos();

	String rname = ExtractFileName(PPIDSetup->FileName());
	rname =  rname.SubString(0,rname.Pos(".")-1);
	caldata->recipename = rname;

	String data5 = "";
	String data6 = FloatToStr(nit);

	if( caldata->HeadID != 0 )
	{
		data5 = IntToStr(caldata->HeadID);
		BLSeq->BLCalDataList->Add((void*)caldata);
		AddGrid(agrdBLPos, 7," ", Name.c_str(), data2.c_str(), data3.c_str(), data4.c_str(), data5.c_str(), data6.c_str());
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::Button2Click(TObject *Sender)
{
	BLSeq->AllOffIO();

	VeriSeq = 0;
	tmrBLVeriCal->Enabled = false;
	tmrUniformaityTest->Enabled = true;
	tmrBLVerification->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::tmrUniformaityTestTimer(TObject *Sender)
{
	tmrUniformaityTest->Enabled = false;

	switch( VeriSeq )
	{
		case 0 :
			VeriCalStepList = new TStringList;
			VeriCalStepList->Clear();
			BLSeq->BLCalDataInit();

			agrdBLDefalutPos->Row = 1;

			VeriSeq++;
		break;

		case 1 :
			EtcData->SetDefaultPath = "DATASECTION|NAVI";

			for( int i = 1; i < agrdBLDefalutPos->RowCount; i++ )
			{
				S_BLCAL_DATA* VeriCalData = new S_BLCAL_DATA;

				VeriCalData->recipename = "VERI" + agrdBLDefalutPos->Cells[5][i];
				VeriCalData->gname = "VERI";
				VeriCalData->pname = "VERI";

				VeriCalData->ioname = agrdBLDefalutPos->Cells[4][i];
				VeriCalData->HeadID = StrToFloatDef(agrdBLDefalutPos->Cells[5][i],0);

				float nx, ny, posx, posy;
				posx = StrToFloatDef(agrdBLDefalutPos->Cells[2][i],0);
				posy = StrToFloatDef(agrdBLDefalutPos->Cells[3][i],0);
				rot(&nx,&ny, posx, posy,0,0,(-s_StageNavi.Stage_Rotation)*PI/180);

				VeriCalData->posx = nx;
				VeriCalData->posy = ny;

				VeriCalData->Index  = StrToFloatDef(PosData->GetAttribute("DATASECTION|STAGE_POS", "Angle 0", "Value"),0);
				VeriCalData->Theta  = StrToFloatDef(PosData->GetAttribute("DATASECTION|THETA_POS", "Theta 0", "Value"),0);

				VeriCalData->nit = StrToFloatDef("7000",7000);

				BLSeq->BLCalDataList->Add((void*)VeriCalData);
			}


			VeriSeq++;
		break;

		case 2 :
			tmrUniformaityTest->Enabled = false;
			delete VeriCalStepList;
			JobDataList->Start("BLMea_UniformityTest");
			JobEndCheck->AddMsg("BLMea_UniformityTest", "Back light Uniformity test is finished.");
			return;
	}

	tmrUniformaityTest->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::rgrpBLMEAClick(TObject *Sender)
{
	BLSeq->SELECT_MEA = rgrpBLMEA->ItemIndex + 1;
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::rgrpTLHeadClick(TObject *Sender)
{
	switch( rgrpTLHead->ItemIndex )
	{
		case 0 : ActiveHead = 3; break; //RL
		case 1 : ActiveHead = 1; break; //FL
		case 2 : ActiveHead = 4; break; //RR
		case 3 : ActiveHead = 2; break; //FR
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::sbtnTLCalibrationClick(TObject *Sender)
{
	int ret = MessageDlg("Do you want to execute T/L calibration?", mtConfirmation, TMsgDlgButtons() << mbYes<<mbNo, 0);
	if( ret != mrYes ) return;

	String TLWL = rgrpWL->Items->Strings[rgrpWL->ItemIndex];

	String tmpJobName = "";
	String IOName = "";
    String HeadName = "";
	int    m_HeadNum = 0;
	m_HeadNum  = rgrpTLHead->ItemIndex;

	switch( m_HeadNum )
	{
		case 0 : HeadName = "RL"; break;
		case 1 : HeadName = "FL"; break;
		case 2 : HeadName = "RR"; break;
		case 3 : HeadName = "FR"; break;
	}
//	IOName = HeadName + "_TL_WHITE";

	tmpJobName = "TL_Calibration_" + HeadName;

	if (JobDataList->GetState(tmpJobName) != jbsRun)
	{
//		TLSeq[m_HeadNum]->AllOffIO();
		TLSeq[m_HeadNum]->WL = TLWL;
//		if     ( TLWL == "625"   ) TLSeq[m_HeadNum]->IO_NAME = HeadName + "_TL_R";
//		else if( TLWL == "525"   ) TLSeq[m_HeadNum]->IO_NAME = HeadName + "_TL_G";
//		else if( TLWL == "450"   ) TLSeq[m_HeadNum]->IO_NAME = HeadName + "_TL_B";
//		else if( TLWL == "WHITE" ) TLSeq[m_HeadNum]->IO_NAME = HeadName + "_TL_W";

		JobDataList->Start(tmpJobName);
		JobEndCheck->AddMsg(tmpJobName, "Top light calibration finished.");
	}
	else
	{
		MessageDlg("Top light calibration is already running.", mtCustom, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------



void __fastcall TfrmBLCalibration::btnStartTLRunClick(TObject *Sender)
{
	String TLWL  = rgrpWL->Items->Strings[rgrpWL->ItemIndex];
//	String TLWL  = "WHITE";
	float  TLEng = StrToFloatDef(edtTLValue->Text,0);

	String tmpJobName = "";
	String IOName = "";
	String HeadName = "";
	int    m_HeadNum = 0;
	m_HeadNum  = rgrpTLHead->ItemIndex;

	switch( m_HeadNum )
	{
		case 0 : HeadName = "RL"; m_HeadNum = 2; break;
		case 1 : HeadName = "FL"; m_HeadNum = 0; break;
		case 2 : HeadName = "RR"; m_HeadNum = 3; break;
		case 3 : HeadName = "FR"; m_HeadNum = 1; break;
	}

//	IOName = HeadName + "_TL_WHITE";

//	switch( rgrpTL->ItemIndex )
//	{
//		case 0 : TLSeq[0]->RUN_TYPE = e_RUN_ENG; break;
//		case 1 : TLSeq[0]->RUN_TYPE = e_RUN_LUX; break;
//	}

	if( rgrpTL->ItemIndex == 1)
	{
		TLSeq[m_HeadNum]->RUN_TYPE = e_RUN_LUX;
		TLSeq[m_HeadNum]->WL      = TLWL;
		TLSeq[m_HeadNum]->NOW_ENG = TLEng;
		TLSeq[m_HeadNum]->TLBITReadInfo();
	}
	else if( rgrpTL->ItemIndex == 0)
	{
		TLSeq[m_HeadNum]->RUN_TYPE = e_RUN_NIT;
		TLSeq[m_HeadNum]->WL      = TLWL;
		TLSeq[m_HeadNum]->NOW_ENG = TLEng;
		TLSeq[m_HeadNum]->TLBITReadInfo();
    }

	if( rgrpWL->ItemIndex == 0 )
	{
		if( TLEng < s_TL.WHITE_LUX_MIN || TLEng > s_TL.WHITE_LUX_MAX)
		{
			MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
			return;
		}
	}
//	if( rgrpWL->ItemIndex == 1 )
//	{
//		if( TLEng < s_TL.RED_LUX_MIN || TLEng > s_TL.RED_LUX_MAX)
//		{
//			MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//			return;
//		}
//	}
//	if( rgrpWL->ItemIndex == 2 )
//	{
//		if( TLEng < s_TL.GREEN_LUX_MIN || TLEng > s_TL.GREEN_LUX_MAX)
//		{
//			MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//			return;
//		}
//	}
//	if( rgrpWL->ItemIndex == 3 )
//	{
//		if( TLEng < s_TL.BLUE_LUX_MIN || TLEng > s_TL.BLUE_LUX_MAX)
//		{
//			MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//			return;
//		}
//	}
//
//		//RED : 625 , GREEN : 525, BLUE : 450
//	if     ( TLWL == "625"   ) TLSeq[m_HeadNum]->IO_NAME = HeadName + "_TL_R";
//	else if( TLWL == "525"   ) TLSeq[m_HeadNum]->IO_NAME = HeadName + "_TL_G";
//	else if( TLWL == "450"   ) TLSeq[m_HeadNum]->IO_NAME = HeadName + "_TL_B";
//	else if( TLWL == "WHITE" ) TLSeq[m_HeadNum]->IO_NAME = HeadName + "_TL_W";

//	tmpJobName = "TL_Measurement_" + HeadName;
	tmpJobName = HeadName + "_TLMEA";
	JobDataList->Start(tmpJobName);

//	if( rgrpTL->ItemIndex == 0 ) //ENG
//	{
//		if( TLWL == "625" )
//		{
//			if( TLEng < s_TL.RED_MIN_NIT || TLEng > s_TL.RED_MAX_NIT)
//	    	{
//				MessageDlg("TopLight Value Error", mtWarning, TMsgDlgButtons() << mbOK, 0);
//	    		return;
//	    	}
//		}
//		else if( TLWL == "525" )
//		{
//			if( TLEng < s_TL.GREEN_MIN_NIT || TLEng > s_TL.GREEN_MAX_NIT)
//			{
//	    		MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//	    		return;
//	    	}
//		}
//	    else if( TLWL == "450" )
//	    {
//			if( TLEng < s_TL.BLUE_MIN_NIT || TLEng > s_TL.BLUE_MAX_NIT)
//	    	{
//	    		MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//	    		return;
//			}
//	    }
//		else if( TLWL == "WHITE" )
//		{
//			if( TLEng < s_TL.WHITE_MIN_NIT || TLEng > s_TL.WHITE_MAX_NIT)
//			{
//				MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//				return;
//			}
//		}
//		if( TLEng < s_TL.WHITE_MIN_NIT || TLEng > s_TL.WHITE_MAX_NIT)
//		{
//			MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//			return;
//		}
//	}
//	else
//	{
//		if( TLWL == "625" )
//		{
//			if( TLEng < s_TL.RED_LUX_MIN || TLEng > s_TL.RED_LUX_MAX)
//			{
//				MessageDlg("TopLight Value Error", mtWarning, TMsgDlgButtons() << mbOK, 0);
//				return;
//			}
//		}
//		else if( TLWL == "525" )
//		{
//	    	if( TLEng < s_TL.GREEN_LUX_MIN || TLEng > s_TL.GREEN_LUX_MAX)
//	    	{
//	    		MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//	    		return;
//			}
//	    }
//	    else if( TLWL == "450" )
//		{
//	    	if( TLEng < s_TL.BLUE_LUX_MIN || TLEng > s_TL.BLUE_LUX_MAX)
//	    	{
//				MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//	    		return;
//			}
//	    }
//		else if( TLWL == "WHITE" )
//		{
//			if( TLEng < s_TL.WHITE_LUX_MIN || TLEng > s_TL.WHITE_LUX_MAX)
//			{
//				MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//				return;
//			}
//		}
//		if( TLEng < s_TL.WHITE_LUX_MIN || TLEng > s_TL.WHITE_LUX_MAX)
//		{
//			MessageDlg("TopLight Value Over", mtWarning, TMsgDlgButtons() << mbOK, 0);
//			return;
//		}
//	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmBLCalibration::sbtnStopTLClick(TObject *Sender)
{
	//jeonjaehoon 20180528 : TopLight add
	JobDataList->Start("FL_TLMEASTOP");
	JobDataList->Start("FR_TLMEASTOP");
	JobDataList->Start("RL_TLMEASTOP");
	JobDataList->Start("RR_TLMEASTOP");
	JobDataList->Stop("TL_Calibration_FL");
	JobDataList->Stop("TL_Calibration_FR");
	JobDataList->Stop("TL_Calibration_RL");
	JobDataList->Stop("TL_Calibration_RR");
}
//---------------------------------------------------------------------------



void __fastcall TfrmBLCalibration::BitBtn1Click(TObject *Sender)
{
	double lux = StrToFloatDef(edtLuxToNit->Text,0);
	double nit = TLSeq[0]->Get_LuxToNit(lux);

	edtConvertNit->Text = FormatFloat("0.0",nit);
}
//---------------------------------------------------------------------------

