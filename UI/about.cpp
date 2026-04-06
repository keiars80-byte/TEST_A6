//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "About.h"
#include <IniFiles.hpp>
#include <memory>

//---------------------------------------------------------------------------
#pragma resource "*.dfm"
TAboutBox *AboutBox;
//---------------------------------------------------------------------------

__fastcall TAboutBox::TAboutBox(TComponent *Owner)
	: TForm(Owner)
{
	// ---------------- Add Temperary comment here --------------------------
	// GVO V3 Ph1 Start ///////////////////////////////////////////////////////
	//jeonjaehoon 20200121 : When measure fail, Retry function add

	//jeonjaehoon 20200121 : Contact IMG Path send

	//jeonjaehoon 20200128 : BL Measure Head Change modify

	//jeonjaehoon 20200212 : tmp 평탄도 준비

	//jeonjaehoon 20200229 : BL/TS Used option

    //jeonjaehoon 20200304 : gold plate add

	//jeonjaehoon 20200310 : illuminance meter insert

	//jeonjaehoon 20200311 : IO : EFU Alarm delete

	//jeonjaehoon 20200402 : CIM JOB_JUDGE_RESULT_REPORT Modify

	//jeonjaehoon 20200403 : CIM RECIPE_STATE_CHANGE Add

	//jeonjaehoon 20200406 : CIM TACTTIME_DV_DATA_VALUE_FILE_REPORT add

	//jeonjaehoon 20200407 : CIM STATE_REQUEST_ACK Modify

	//jeonjaehoon 20200407 : CIM USER_LOGIN Modify

	//jeonjaehoon 20200407 : CIM RECIPE_PARAMETER_CHANGE_REPORT delete

	//jeonjaehoon 20200409 : Retest function add

	//jeonjaehoon 20200413 : Send FTP Upload Path To Tester

	//jeonjaehoon 20210914 : add

			//jeonjaehoon 20210927 : tmp

	//jeonjaehoon 20211005 : Lux를 Nit로 표현(SDC QD)
}
//---------------------------------------------------------------------------

void __fastcall TAboutBox::FormClose(TObject *Sender, TCloseAction &Action)
{
	Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TAboutBox::FormDestroy(TObject *Sender)
{
	AboutBox = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TAboutBox::FormShow(TObject *Sender)
{
	// -----Add new Function & error modificaation comment here -------------

	// Kevin Modify 2015.07.10 : CSOT T3 TEG 1,2호기 차이때문에 IO 존재 유무 확인 코드 삽입

	// Kevin add 2015.12.22 : to compensate B/L Head Sensor for light color difference(CSOT T3)

	// Kevin Modify for CSOT T3 : Not Used

	// Kevin modify 2016.02.02 : not allow to open ppid on autorun mode

	// Kevin add 2016.02.17 : Copy Contact Images to FTP Server

	// Kevin 2016.03.02 : Loader Door & EMO status check when auto run ( Kim Ilkuk Request )

	// Kevin 2016.07.26 : SAMPLE_FLAG Add ( 사양서 변경 - CSOT 추가 )


	// JJangse 2018.05.25 : Version
//	String sPath = ExtractFilePath(Application->ExeName) + "\\Ini\\About.ini";
//	std::auto_ptr <TIniFile> IniFile(new TIniFile(sPath));
//
//	AnsiString Version = IniFile->ReadString("VERSION","VERSION","0.0");
//	AnsiString Date    = IniFile->ReadString("VERSION","DATE","YYYY/MM/DD");
//
//	pnlVersion->Caption = Version;
	TDateTime FileTime;
	FileAge(Application->ExeName,FileTime,true);
	String sVersion = FormatDateTime("YYYY.MM.DD", FileTime);
	pnlDate->Caption    = sVersion;
	//---------------------------------------

	memoHistory->Lines->Clear();
	memoHistory->Lines->Add("1. 2020/08/03 : SDC SETUP");


//	std::auto_ptr <TStrngList> sData(new TIniFile(TStringList));




}
//---------------------------------------------------------------------------

void __fastcall TAboutBox::FormCreate(TObject *Sender)
{
	// -----Add new Function & error modificaation comment here -------------

	// Kevin 2017.01.16 : Energy Data Management

	// Kevin add : to check Probe Pin position Safty

	// Kevin add : EQP Initialized Flag

	// Kevin Simulation Mode

	// Kevin 2014.11.21 : Fast Simulation

	// Kevin Add : Initialize Vision Data ( ÃÊ±âÈ­ ¾ÈÇÏ°í ½Ã¹Ä·¹ÀÌ¼Ç µ¹¸®¸é ¾²·¹±â°ª¶§¹®¿¡ ¿ÀÀÛµ¿ )

	// Kevin without ioreset Mode( IO Reset 없이 장비 구동하기위해 )

	// Kevin Center Coordinate ( ÁßÁ¡ ÁÂÇ¥°è º¯°æ )

	// Kevin Modify : Alarm form style ( MDI Child form -> Stay On Top )

	// Kevin : Power VaccineÀº Linear main power(LIN_POWER1~3) onµÚ 2~3ÃÊ ÈÄ ON ÇØ¾ßÇÑ´Ù.

	// Kevin Add : Linear Distance calculation ( ¸®´Ï¾î °Å¸® °è»ê )

	// Kevin add : Language convertor ( ¾ð¾îº¯È¯±â Á¦ÀÛ )
	// Kevin add : Language convertor - List Editor ( ¾ð¾îº¯È¯±â ¸®½ºÆ® ¼öÁ¤ ¿¡µðÅÍ Ãß°¡ )

	// Kevin add : check glass exist ( MeasureRun, AllSearch, GlassAlignType1, GlassAlignType2 ½ÃÀÛ ÇÒ¶§ °Ë»ç Ãß°¡ )
	//             °øÀå¿¡¼­ ¼Â¾÷ÇÒ ¶§ Á¶°¢ ±Û¶ó½º °¡Áö°í ÇÒ¶§´Â ÁÖ¼®Ã³¸®ÇÏ°í »ç¿ë. ¼Â¾÷ ¿Ï·á ÈÄ ÁÖ¼®Ã³¸® ÇØÁ¦.

	// Kevin add : Program Version Check ( ÆÄÀÏ »ý¼ºÀÏ È®ÀÎ Ãß°¡ )

	// Kevin Modify : TipCleaning Error modify ( Tip Cleaning µ¥ÀÌÅÍ ¼½¼ÇÀÌ ¼³Á¤µÇÁö ¾Ê¾Æ¼­ µ¥ÀÌÅÍ°¡ ÀúÀåµÇÁö¾Ê°í ·Îµù ¶ÇÇÑ µÇÁö¾Ê´ø ¹®Á¦ )

	// Kevin add : PPID error inspection ( PPID ¿À·ù °Ë»ç±â )

	// Kevin Modify : PPID Grid Error
	//                ±âÁ¸ Insert½Ã ÇöÀç Row¿¡ ¾Æ·¡ÂÊ¿¡ »ðÀÔ -> ÇöÀç RowÀÇ À§ÂÊ¿¡ »ðÀÔÀ¸·Î º¯°æ
	//                (Excelµî ÀÏ¹ÝÀûÀ¸·Î »ç¿ëµÇ´Â Insert´Â ÇöÀç »ç¿ëÁßÀÎ Row¿¡ À§ÂÊ¿¡ »ðÀÔµÊ.)
	//                Insert³ª Delete½Ã Index Number, Check Box µî Á¦´ë·Î Ç¥½Ã ¸øÇÏ´Â ¹®Á¦ ¼öÁ¤

	// Kevin Modify : SubSiteMove Seq Number Error ( JobÀÌ ¹«ÇÑ¹Ýº¹µÇ´Â Çö»ó ¼öÁ¤ )

	// Kevin add : New Message Dialog window

	// Kevin Add : AllStop Hardware on alarm

	// Kevin Error fix 2014.03.25 : PPID Draw error( Select area and RunReady area initialize )

	// Kevin add : Vision Recipe Selection

	// Kevin add MMG

	// Kevin Modify 2014.04.07 : Vision Two head align - Area search error
	// Kevin Modify 2014.04.08 : Vision One head align - Area search error
	// Kevin Amp Check Start Add

	// Kevin Modify : Contact Skip Error ( Contact Skip½Ã Override¿Í SubSite Separate »ý·«ÇØ¾ßÇÔ )

	// Kevin add 2014.11.04 : Blob image Function

	// Kevin add 2014.11.05 : Pin Adjust Function

	// Kevin add 2014.11.05 : Pin LRA (진동 )

	// Kevin add 2014.11.05 : SeparateSubSite, Separate remove when auto probing

	// Kevin add 2014.11.06 : Contact Resist test

	// Kevin add 2014.11.12 : ODT time add( 순간정전시 반복 체크 시간 추가 )

	// Kevin add 2014.11.19 : Probe Card push/pull move to default position.

	// Kevin add 2014.11.19 : add IO Reset when PowerOnInit

   	// Kevin Add : Search fail skip

	// Kevin & Jangse 기준축 확인 - 옵션처리 필요.

	// Kevin Modify : Move IsMovingStage() from HWEngine to AutoStage
	// Kevin Modify : Move IsMovingLinear() from HWEngine to AutoLinear

	// Kevin Add 2015.01.14 : Sensor check add

	// Kevin add 2015.01.20 : B/L Safty Control

	// Kevin add 2015.02.06 : to cover Empty MapData for B/L

	// Kevin Add 2015.07.09 : FFU check add

	// Kevin Modify : Move Transfer Function Selection from uFrmAutorun to uFrmMain
	//                AutoRun Form에 있으면 Space를 누를때 선택되는 버그가 존재하며
	//                실수로 클릭할 가능성이 높아보여 변경함.

	// Kevin 2015.09.07 : Pin Auto Adjust

	// Kevin 2015.10.07 Add : about GN_ENG

	// Kevin Add 2015.10.21 : BL Board Init

	// Kevin Add 2016.01.06 : Auto Angle Offset

	// Kevin 2016.01.22 : Add Tester Abort ( Send INI )

	// Kevin 2016.01.26 : Modify (프로그램 느려짐 현상 때문에 수정)

	// Kevin 2016.02.11 : Lift Brake add after lift up

	// Kevin add 2016.02.17 : Glass Crack Check Enabled option after pre-align

	// Kevin add 2016.02.17 : Lift Disable after lift up

	// Kevin Modify 2016.03.14 : Program Malfunction Fix after Vision Search Fail

	// Kevin Add 2016.03.15 : Door Open Speed Control.

	// Kevin Add 2016.03.15 : Do not allow to open door when shutter open.

	// Kevin 2016.04.04 Modify : GPIB 통신 때문에 Software 느려짐 현상 수정.

	// Kevin 2016.06.16 : NAS Connection & Upload Add

	// Kevin 2016.06.21 : Modify Contact Image FTP Upload -> Move to CIM

	//jeonjaehoon 20170808 : Vacuum 2ea add
	//jeonjaehoon 20170808 : Vacuum destroy 2ea add
	//jeonjaehoon 20170831 : bug modify

	//jeonjaehoon 20170916 : Shutter Ionizer add

	//jeonjaehoon 20171115 : Linear amp Reset

	//jeonjaehoon 20171212 : CIM Interlock add

	//jeonjaehoon 20171214 : VCR modify

	//jeonjaehoon 20171221 : OnlineScenario vcr enable mode report add

	//jeonjaehoon 20171221 : OnlineScenario Machine Mode report add

	//jeonjaehoon 20180109 : VCR modify (key in mode : reading ok, host id <-> reading ID mismatch )

	//jeonjaehoon 20180109 : Tester GLS ID Change ( CIM GLSID -> VCR GLS ID)

	//jeonjaehoon 20180118 : VCR modify (VCR_KeyIn_Mismatch & TimeOut)


	// JJangse 20180720 : FTP Used

	// JJangse 2019.05.23 : Warning Buzzer Modify

	// JJangse 2019.11.14 : Door Open Check in Autorun State


// GVO V2 Ph1 Start //////////////////////////////////////////////////////////

	// JJangse tmp
	// 180316 fixed by james
	/*
	   [uCommon.h] g_bYESFAB = true;  -> YesCo.Ltd. Fab
	   [uCommon.h] g_bYESFAB = false; -> Out of YesCo.Ltd. Fab (Customers Site)
	*/
	// 180330 added by james
	// 180402 fixed by james
	// 180403 fixed by james
	// 180404 fixed by james
	// 180404 added by james
	// 180405 fixed by james
	// 180406 added by james
	// 180406 fixed by james
	// 180410 fixed by james
	/*
	   [uCommon.h] g_nMcChangeMode = false; -> using Original Code.
	   [uCommon.h] g_nMcChangeMode = true;	-> using Machine Mode change request
	*/
	// 180411 fixed by james
	// 180425 fixed by james
	// 180428 fixed by james
	// 180503 added by james
	// 180505 added by james
	// 180505 fixed by james

	// 180506 fixed by JJangse
	// 180507 fixed by james
	// 180508 fixed by james

	// 180508 Temp

	// 180509 Tester Communication Modify
	// JJangse 2018.02.13 : PPID-Transfer Mode Add
	// JJangse 2018.02.28 : Probe Positive Limit
	// Modify

	// JJangse 2018.05.25 : Version
	// JJangse 2018.05.25 : VacuumBlowOn & VacuumOff Delay divide
	// JJangse 2018.05.25 : PM Position Move Function
	// JJangse 2018.05.26 : PPID Save
	// 180530 added by james
	// 180530 fixed by james
	// 180601 fixed by james

	// JJangse 2018.06.01 : Init - Offline Change
	// JJangse 2018.06.01 : Online - UserLogin Add
	// JJangse 2018.06.03 : User Level Report
	// JJangse 2018.06.03 : Recipe List Request Modify
	// JJangse 2018.05.22 : VIS,CAD,VAC Alarm Skip
	// JJangse 2018.06.03 : Group Position Display
	// JJangse 2018.06.03 : Recipe Name Overlap Prevention

	// 180604 fixed by james
	// 180612 added by james

	// JJangse 2018.06.21 : MEA-XY Position for Tester.
	// JJangse 2018.06.30 : Linear AmpError
	// JJangse 2018.06.11 : SemiAuto Interlock
	// JJangse 2018.07.03: PPID Measure can't Save after PPID All Search
	// JJangse 2018.07.04 : Image FTP->NETDrive Change

	// JJangse 2018.07.07: Search Fail Skip Function Modify

	// james 2018.07.10 Group Mark Image Save
	// james 2018.07.16 : When Initialize running, do not execute ppid popup
	// james 2018.07.20 : Open Page Close

	// james 2018.08.07 : UnloadTimeout

	// JJangse 2019.03.12 : Tact Time
	// JJangse 2019.03.12 : FTP Modify
	// JJangse 2019.03.12 : FTP Modify 1

	//jeonjaehoon 20190503 : When FTP Upload, FTP_SA Pro. Source Path.
	//jeonjaehoon 20190508 : Contact repeat count add

	// JJangse 2019.07.29 : Pin State Modify
	// JJangse 2019.11.14 : Door Open Check in Auto Run State(Maintance)
// GVO V2 Ph1 end ////////////////////////////////////////////////////////////

// SDC T8 Start////////////////////////////////////////////////////////////////
	//Shinbh 20200716	:	[add] SDC T8 for Tester(keithley)
	//Shinbh 20200716 	:	[add] Back Flow Prevent Sol
	//Shinbh 20200716	:	RuningPowerOn Flag  (for EMSInterlock Check)
	//Shinbh 20200716	:  Mainform	Maint Mode Button Limit

	//Shinbh 20200717	:	[add] PLC MAP History
	//Shinbh 20200717	:	[add] EFU COMM
	// Shinbh 20200721 	:	[Add] PreAlign Vacuum


	//Shinbh 20200819	:	Linear Position Check (FDC)
	//Shinbh	20200819	:	Linear Speed Check (FDC)

	//Shinbh 20200831	:	[Add]Create FDC Module
	//Shinbh 20200831	:	[Add] Tester FDC Run

	//Shinbh	20200907	:	[Modify] GPIB Connected
	//Shinbh	20200908	:	[add] Box Temp

	// Shinbh	20.10.26	: 	MCC관련 작업 (Vacuum max 2-> max 3)
	//Shinbh 20201124	:	Auto Mode -> Glass in/out -> X-Ray Ionizer ON
	//Shinbh	20201126	:	[Modify] MCC Log Separate
	//Shinbhe  20201130	:	Teaching Mode 에서 Linear Max Speed = 99

	//Shinbh	20201210	:	[Modify] ActionName_Mea Point Count
	//Shinbh	20201210	:	[Modify]  Subsite Name = "PAD1" -> M1 / "PAD2" -> M2

	// 210706 fixed by james : TipCleaning Used

	//jeonjaehoon 20210713 : TL add

	//jeonjaehoon 20210914 : add

	//Shinbh	20230412	:	[add] LightCurtain Muting
}
//---------------------------------------------------------------------------


