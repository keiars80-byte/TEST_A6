    //---------------------------------------------------------------------------

#ifndef uAutoMeasureH
#define uAutoMeasureH
//---------------------------------------------------------------------------
#include "uJobDataList.h"
#include "AdvGrid.hpp"
#include "uCommon.h"
//---------------------------------------------------------------------------

struct _MeasureData
{
	bool FLUse;
	bool FRUse;
	bool RLUse;
	bool RRUse;

	bool FLGroupNo;
	bool FRGroupNo;
	bool RLGroupNo;
	bool RRGroupNo;

	bool FLSubsiteNo;
	bool FRSubsiteNo;
	bool RLSubsiteNo;
	bool RRSubsiteNo;

	bool GlassAlign;
	bool ContactSkip;
	bool TesterSkip;

	// JJangse 2018.07.07: Search Fail Skip Function Modify
	bool SearchFailSkipContact;
	bool FLContact;
	bool FRContact;
	bool RLContact;
	bool RRContact;
	//
};

struct _SubSiteMoveData
{

	int   Axis ; // 0 =fl,1=fr,2=rl,3=rr;
	float GroupX;
	float GroupY;
	float SubSiteX;
	float SubSiteY;
	bool  Contact;
	bool  IlluminatorOff;

} ;

struct S_SUB_OPTION
{
	 bool   bl_use;
	 bool   ts_use;
	 bool   tl_use;

	 String blrname;
	 String blgname;
	 String blpname;
	 float  blnit;
	 int    blio;

	 float  tstemp;
	 String tstype;
};

struct S_IMAGE_NAME_DATA
{
	String Cmd;
	String Spath;
	String Tpath;
	String TFpath;

	void Init()
	{
		Cmd = "";
		Spath = "";
		Tpath = "";
		TFpath= "";
	}
};
//---------------------------------------------------------------------------
class _AutoMeasure
{

private :



	String FLNO, FRNO, RLNO, RRNO;

	Variant flGroupX ;
	Variant frGroupX ;
	Variant rlGroupX ;
	Variant rrGroupX ;
	Variant frontY;
	Variant rearY;
	Variant flGroupY ;
	Variant frGroupY ;
	Variant rlGroupY ;
	Variant rrGroupY ;

	Variant flSubSiteX, flSubSiteY;
	Variant frSubSiteX;
	Variant rlSubSiteX, rlSubSiteY;
	Variant rrSubSiteX;

	double flGroupX_Defect, flGroupY_Defect;
	double frGroupX_Defect, frGroupY_Defect;
	double rlGroupX_Defect, rlGroupY_Defect;
	double rrGroupX_Defect, rrGroupY_Defect;

	double SubSiteX, SubSiteY;

	bool FLbl, FRbl, RLbl, RRbl;
	bool m_bFTPUsed;	// 180506 fixed by JJangse
	bool m_bContactLog;

	int GRetryCnt;

	bool FLX_Mov_Flag;
	bool FRX_Mov_Flag;
	bool RLX_Mov_Flag;
	bool RRX_Mov_Flag;
	bool FLY_Mov_Flag;
	bool RLY_Mov_Flag;

	bool FL_PIN_Z_Flag;
	bool FR_PIN_Z_Flag;
	bool RL_PIN_Z_Flag;
	bool RR_PIN_Z_Flag;

	bool FL_CAM_Z_Flag;
	bool FR_CAM_Z_Flag;
	bool RL_CAM_Z_Flag;
	bool RR_CAM_Z_Flag;

	bool MovingFlag;
	


	S_SUB_OPTION SUB_OPTION[MAX_HEAD];

	void ConvertDefectPos(double &x, double &y, int angle);


	double FLPinPos;
	double FRPinPos;
	double RLPinPos;
	double RRPinPos;


public  :
	_AutoMeasure();
	~_AutoMeasure();

	bool Tester;
	String m_sVCRID;	//jeonjaehoon 20171219 : tmp  '
	int m_nSubsiteNowContactCount;//jeonjaehoon 20190508 : Contact repeat count add

	int MEA_Point_Cnt;

	_MeasureData MeasureData ;

	int ProcessingCnt;
	int SubSitecnt;

public:
	void _fastcall MeasurePxl(_JobData *Data);
	void _fastcall MeasureDataR(_JobData *Data);
	void _fastcall MeasureGateR(_JobData *Data);
	void _fastcall MeasureTEG(_JobData *Data);

	void _fastcall MeasureAllOff(_JobData *Data);

	void _fastcall FLSeparateSubSite(_JobData *Data);
	void _fastcall FRSeparateSubSite(_JobData *Data);
	void _fastcall RLSeparateSubSite(_JobData *Data);
	void _fastcall RRSeparateSubSite(_JobData *Data);

	void _fastcall SubSiteMove(_JobData *Data);
	void _fastcall GroupMove(_JobData *Data);

	void _fastcall VCRRun(_JobData *Data);
	void _fastcall VCRRead(_JobData *Data);

	void BLAllOff();
	void TLAllOff();
	void m_fnRunDataClear(int nHeadNo);
	void _fastcall MeasureRun(_JobData *Data);

	void CheckMeasurePoint();
	void SetVisionOffset();
	void SetVisionOffset1();	// JJangse 2018.07.07: Search Fail Skip Function Modify
	void IonizerControl(int OnOff);

	// alss search
	void _fastcall AllSearch(_JobData *Data);
	void  *MeasureGrid;
	int   SearchRow;
	float XPoint, YPoint;
	float Focus;

	bool fls, frs, rls, rrs;

	Variant flX;
	Variant frX;
	Variant rlX;
	Variant rrX;
	Variant fgY;
	Variant rgY;

	TStringList* SourceImage;
	TStringList* TargetImage;
	TStringList* SaveImagePath;
	void __fastcall FTP_ImageUpload(_JobData *Data);
	bool IsExistProcess(UnicodeString ProcessName);

	// Kevin 2016.06.07 : Modify Contact Image FTP Upload
	String SourcePath[MAX_HEAD];
	String TargetPath[MAX_HEAD];

	_SubSiteMoveData SubSiteMoveData;
	TAdvStringGrid   *adsMeasure;

	void   YMotorMove();
	bool   KeyInFinished;
	int    VCRRetryCount;
	String VCRMode;

	void GetBLData(int Head, String gname);
	void GetTSData(int Head, String gname);

	void SetNaviTEGStatus(String gname, String status);

	// 6/26/2014 JHCHo
	void _fastcall MeasureDark(_JobData *Data);
	void _fastcall MeasureBL(_JobData *Data);
	void _fastcall MeasureTemp(_JobData *Data);
	void _fastcall MeasureMulti(_JobData *Data);
	// JJangse 20180220 : TopLight Add
	void _fastcall MeasureTL(_JobData *Data);

	void __fastcall GroupSearch(_JobData *Data);

	// Kevin CIM VCR B8
	void __fastcall B8_VCR_ReadingFail(_JobData *Data);
	void __fastcall B8_VCR_Mismatch(_JobData *Data);
	//jeonjaehoon 20180109 : VCR modify (key in mode : reading ok, host id <-> reading ID mismatch )
	void __fastcall VCR_KeyIn_Mismatch(_JobData *Data);

	// 2014-11-13 JHCho
	bool FLBLUse;
	bool FRBLUse;
	bool RLBLUse;
	bool RRBLUse;

	bool FLTSUse;
	bool FRTSUse;
	bool RLTSUse;
	bool RRTSUse;

	TStringList *BLValueList;
	TStringList *TempValueList;
	TStringList *TLValueList;

	int LBTSIndex;

	// JJangse 2018.06.21 : MEA-XY Position for Tester.
//	void SetGlassOriginPos(float x, float y, String Name);
	void SetGlassOriginPos(float x, float y, String Name, String sGroupName );

	//------------------------------------
	// JJangse 2018.07.04 : Image FTP->NETDrive Change
	void FileCopy(String ImagePath, String ImageFileName);

	// JJangse 2018.07.07: Search Fail Skip Function Modify
	void GroupSearchFailFileMake(AnsiString sHead, AnsiString GroupNo);
	//

	// JJangse 20180720 : FTP Used
	void AddFTPSendFile(String sFile);
	void FTPUpload_Start();
	//

	//jeonjaehoon 20200409 : Retest function add
	void MeasureNGFileMake(String Group, String Subsite, String BL, String TS );

	String MeasureStartTime;
	String flmsCmd,frmsCmd,rlmsCmd,rrmsCmd;
	String flmsSpath,frmsSpath,rlmsSpath,rrmsSpath;
	String flmstPath,frmstPath,rlmstPath,rrmstPath;
	String flmstfPath,frmstfPath,rlmstfPath,rrmstfPath;

	S_IMAGE_NAME_DATA DIR_CHECK;
	S_IMAGE_NAME_DATA FL_IMAGE;
	S_IMAGE_NAME_DATA FR_IMAGE;
	S_IMAGE_NAME_DATA RL_IMAGE;
	S_IMAGE_NAME_DATA RR_IMAGE;

	void MakeImageFile(String mHead, String mType, String &cmd, String &spath, String &tpath, String &tfpath);

	void ProbeCalMove(int type);
};
//---------------------------------------------------------------------------
extern _AutoMeasure *AutoMeasure;
#endif
