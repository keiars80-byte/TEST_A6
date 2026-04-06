//---------------------------------------------------------------------------
// JJangse 20180720 : FTP Used
#include <vcl.h>
#pragma hdrstop

#include "ufrmFTPTest.h"
#include "uDMFTP2.h"
#include "uDMCIMComm.h"
#include "uAutoTester.h"
#include "uXMLRunData.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmFTPTest *frmFTPTest;
//---------------------------------------------------------------------------
__fastcall TfrmFTPTest::TfrmFTPTest(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TfrmFTPTest::Button1Click(TObject *Sender)
{
	//실제 Ini\FTPConfig.ini 파일에서 VISION_PATH(비젼 이미지 네트워크드라이브 에서
	//실제 Vision ImageSave 함수에 제공하는 ImageFilaName 입력
	//String path = "FTP_TEST_IMAGE_1-0";
//	String path = "-20201126122918_FL_C_---FL-15-SS1-20201126-123628";
	String GlassID  = Trim(DMCIMComm->GlassData["H_PANELID"]);
	String ImageNameHeader = FormatDateTime("YYYY-MM-DD_", Now()) +  GlassID;
	if( ImageNameHeader != "" ) ImageNameHeader += "_";

	String ImgName     = "";
	String ImgFileName = "";
	String SubName     = "";
    sFLVisionImgFileName = "";

	String StepID      = DMCIMComm->GlassData["OPERID"];
	String EQID        = AutoTester->ModuleID;
	String PanelID     = "";
	String Date        = FormatDateTime("YYYYMMDD", Now());;
	String Time        = FormatDateTime("hhnnss_", Now());

	ImgName = ImageNameHeader + Time +"FL_C";
	ImgFileName =  "_" + RunData->RunData["MEA1"]["GROUP"] + "-" +  RunData->RunData["MEA1"]["SUBSITE"] ;
	ImgName = ImgName + Trim(ImgFileName);
	sFLVisionImgFileName = ImgName;
	JobDataList->Variable["FLSaveImage"]["IMGNAME"] = ImgName;
	JobDataList->Start("FLSaveImage");


//	dmFTP2->AddFTPSendFile(path,"MEA1");
}
//---------------------------------------------------------------------------
void __fastcall TfrmFTPTest::Button3Click(TObject *Sender)
{
	String path = "FTP_TEST_IMAGE_2-0";

	dmFTP2->AddFTPSendFile(path,"MEA2");
}
//---------------------------------------------------------------------------
void __fastcall TfrmFTPTest::Button4Click(TObject *Sender)
{
	String path = "FTP_TEST_IMAGE_3-0";

	dmFTP2->AddFTPSendFile(path,"MEA3");
}
//---------------------------------------------------------------------------
void __fastcall TfrmFTPTest::Button5Click(TObject *Sender)
{
	String path = "FTP_TEST_IMAGE_4-0";

	dmFTP2->AddFTPSendFile(path,"MEA4");
}
//---------------------------------------------------------------------------
void __fastcall TfrmFTPTest::Button2Click(TObject *Sender)
{
	//Ini\ftp\SendList.dat 에 들어가 있는 Image List를 실제 FTP로 업로드 하는 함수
//	if( dmFTP2->USE ) dmFTP2->FTPUpload_Start();
	String TargetPath = "Y:\\";

	String FLSrcPath    = "V:\\2020-12-04\\PANELCM101\\132723\\FL\\C\\-.jpg";//dmFTP2->MakeSourceFilePath(sFLVisionImgFileName);
	String FLTargetPath = TargetPath + sFLVisionImgFileName;

	CopyFile(FLSrcPath.c_str(), FLTargetPath.c_str(), false);
}
//---------------------------------------------------------------------------
void __fastcall TfrmFTPTest::Button6Click(TObject *Sender)
{
	dmFTP2->FTPConnect();

	if( dmFTP2->FTPConnect() == true )
	{
		MessageDlg("Connent OK.", mtWarning, TMsgDlgButtons() << mbOK, 0);
	}
}
//---------------------------------------------------------------------------

