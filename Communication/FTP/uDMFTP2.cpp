//---------------------------------------------------------------------------
// JJangse 20180720 : FTP Used
#include <vcl.h>
#pragma hdrstop
#include <tlhelp32.h>

#include "uDMFTP2.h"

#include <memory>
#include <IniFiles.hpp>
#include <DateUtils.hpp>


#include "uXMLAlarmDataList.h"
#include "uXMLRunData.h"
#include "uXMLPosData.h"

#include "uLogCommon.h"
#include "uAutoTester.h"
#include "uHWCommon.h"
#include "uDMCIMComm.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma classgroup "System.Classes.TPersistent"
#pragma resource "*.dfm"
TdmFTP2* dmFTP2;
//---------------------------------------------------------------------------

__fastcall TdmFTP2::TdmFTP2(TComponent* Owner)
	: TDataModule(Owner)
{
	Timer = new TTimer(Application);
	Timer->Enabled = false;
	Timer->Interval = 3000;
	Timer->OnTimer = TimerFunc;

	// FTP File Upload Type Selection
	m_nFtpType		= 1;	// 0: Original
							// 1: UploadTypeA
							// 2: UploadTypeB

	m_nCurrRetry	= 0;

	String sPath = ExtractFilePath(Application->ExeName) + "INI\\FTPConfig.ini";
	std::auto_ptr <TIniFile> IniFile(new TIniFile(sPath));

	USE         = IniFile->ReadBool("FTP", "USE", false);
	m_iRETRY 	= IniFile->ReadInteger("FTP", "RETRY", 1);

	mVisionPath = IniFile->ReadString("FTP", "VISION_PATH","Z:\\");
	m_sUID	    = IniFile->ReadString("FTP", "ID", "yes");
	m_sPW	    = IniFile->ReadString("FTP", "PASSWORD", "1");
	m_sPORT	    = IniFile->ReadString("FTP", "PORT", "21");
	m_sHOST	    = IniFile->ReadString("FTP", "IP", "192.168.100.20");
	REMOTE_PATH = IniFile->ReadString("FTP", "REMOTE_PATH", "");
	SOURCE_PATH = IniFile->ReadString("FTP", "SOURCE_PATH", "");	//jeonjaehoon 20190503 : When FTP Upload, FTP_SA Pro. Source Path.

	m_sEQP_ID	= IniFile->ReadString("FTP", "EQP_ID", "2ATE01-EPM");
}

//---------------------------------------------------------------------------

void __fastcall TdmFTP2::DataModuleCreate(TObject *Sender)
{
	// JJangse 20180730 : FTP Used
//	if( HWCommon->VisionPass == false ) NASConnect();
	DirSubList = new TStringList;
}
//---------------------------------------------------------------------------

void __fastcall TdmFTP2::DataModuleDestroy(TObject *Sender)
{
	Timer->Enabled = false;
	delete Timer;
	if( DirSubList ) delete DirSubList;
}
//---------------------------------------------------------------------------

void TdmFTP2::NASConnect()
{
	String sHLog = "[TdmFTP2][NASConnect] - ";
	String sLog  = "";

	LogEqp->AddLog(sHLog + "Start");

	String sPath = ExtractFilePath(Application->ExeName) + "INI\\FTPConfig.ini";
	std::auto_ptr <TIniFile> IniFile(new TIniFile(sPath));

	NETRESOURCE nr;

	nr.dwType = RESOURCETYPE_ANY;
	String Drive = IniFile->ReadString("NAS","DRIVE","V:");
//	String RemoteName = "\\" + IniFile->ReadString("NAS","IP","10.69.2.100") + "\\ARRAY\\TCTEG";
	String RemoteName = "\\" + IniFile->ReadString("NAS","IP","10.69.2.100");

	nr.lpLocalName = Drive.c_str();

	nr.lpRemoteName = RemoteName.c_str();

	nr.lpProvider  = NULL;
	nr.dwScope =   RESOURCE_GLOBALNET;


	String UID = IniFile->ReadString("NAS","ID","yes");
	String PW  = IniFile->ReadString("NAS","PASSWORD","1");

	LogEqp->AddLog(sHLog + "Drive			: " + Drive );
	LogEqp->AddLog(sHLog + "RemoteName	: " + RemoteName );
	LogEqp->AddLog(sHLog + "UID			: " + UID );
	LogEqp->AddLog(sHLog + "PW			: " + PW );

	if (DirectoryExists(Drive) == true)
	{
		LogEqp->AddLog(sHLog + "DirectoryExists = true");
		WNetCancelConnection2(Drive.c_str(),CONNECT_INTERACTIVE,true);
	}

	int ret = WNetAddConnection2W(&nr, PW.c_str() ,UID.c_str(),  CONNECT_PROMPT );

	if( !(ret == 85 || ret == 0) )
	{
		sLog = sHLog + "NAS Connect fail - Code(" + IntToStr(ret) + ")";
		LogEqp->AddLog(sLog);
//		MessageDlg(tmpStr, mtError, TMsgDlgButtons() << mbOK, 0);
	}
	else
	{
		sLog = sHLog + "NAS Connect Success";
		LogEqp->AddLog(sLog);
	}

	LogEqp->AddLog(sHLog + "End");
}
//---------------------------------------------------------------------------

bool TdmFTP2::FTPConnect()
{
	String sHLog = "[TdmFTP2][FTPConnect] - ";
	String sLog = "";

	try
	{
		String sPath = ExtractFilePath(Application->ExeName) + "INI\\FTPConfig.ini";
	    std::auto_ptr <TIniFile> IniFile(new TIniFile(sPath));

		String UID      = IniFile->ReadString("FTP","ID","yes");
		String PW       = IniFile->ReadString("FTP","PASSWORD","1");
		String PORT     = IniFile->ReadString("FTP","PORT","21");
		String HOST     = IniFile->ReadString("FTP","IP","10.69.2.100");

		LogEqp->AddLog(sHLog + "UID 	: " + UID 	);
		LogEqp->AddLog(sHLog + "PW 	: " + PW 	);
		LogEqp->AddLog(sHLog + "PORT 	: " + PORT 	);
		LogEqp->AddLog(sHLog + "HOST 	: " + HOST 	);

		idFTP->Username = UID;
		idFTP->Password = PW;
		idFTP->Port     = StrToInt(PORT);
		idFTP->Host     = HOST;
		idFTP->TransferType = ftBinary;

		int iRETRY = IniFile->ReadInteger("FTP","RETRY",1);

		bool bConnected = false;

		if( !HWCommon->CIMGlassSimulation )
		{
			bConnected = idFTP->Connected();
			if( bConnected != true )
			{
				idFTP->Connect();
				bConnected = idFTP->Connected();
			}
		}
		else bConnected = true;

		if( bConnected == false && iRETRY > 0 )
		{
			for( miRetryCount = 0; miRetryCount < iRETRY;  )
			{
				miRetryCount++;
				bConnected = idFTP->Connected();
				if( bConnected != true )
				{
					idFTP->Connect();
					bConnected = idFTP->Connected();
				}

				if( bConnected == true )
				{
					break;
				}

				if( miRetryCount >= iRETRY )
				{
					if( UpperCase( PosData->Value["ETC"]["FTP Alarm Skip"]["Value"] ) != "TRUE" )
						AlarmList->Alarm("8000");
					return false;
				}
			}
		}

		if( bConnected )
		{
			sLog = sHLog + "Connect Success";
		}
		else
		{
			sLog = sHLog + "Connect Fail";
		}

		LogEqp->AddLog(sLog);
		return bConnected;
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception : " + e.Message;
		LogException->AddLog(sLog);

		if( idFTP->Connected() )
		{
			idFTP->Disconnect();
		}

		return false;
	}
}
//---------------------------------------------------------------------------

void TdmFTP2::FTPDisConnect()
{
	String sHLog = "[TdmFTP2][FTPDisConnect] - ";
	String sLog = "";
	try
	{
		if( !HWCommon->CIMGlassSimulation )
		{
			if( idFTP->Connected() )
			{
				idFTP->Quit();	// JJangse 2019.03.12 : FTP Modify 1
				idFTP->Disconnect();
				sLog = sHLog + "Disconnect";
				LogEqp->AddLog(sLog);
			}
		}
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception : " + e.Message;
		LogException->AddLog(sLog);
	}
}
//---------------------------------------------------------------------------

void TdmFTP2::FileUpload(String sSourcePath, String sTargetFileName)
{
	String sHLog = "[TdmFTP2][FileUpload] - ";
//	String sPath = ExtractFilePath(Application->ExeName) + "Ini\\FTPConfig.ini";
//	std::auto_ptr <TIniFile> IniFile(new TIniFile(sPath));
//
//	String Drive = IniFile->ReadString("NAS","DRIVE","V");
//	LogEqp->AddLog(sHLog + "Drive : " + Drive );
//
//	if( DirectoryExists(Drive) == true )
//	{
//		LogEqp->AddLog(sHLog + "Drive : " + Drive + "DriectoryExist" );
//		FileUploadUsingNAS(sSourcePath,sTargetFileName);
//	}
//	else
//	{
//		LogEqp->AddLog(sHLog + "Drive : " + Drive + "DriectoryNotExist" );
		LogEqp->AddLog(sHLog + "sSourcePath 	: " + sSourcePath );
		LogEqp->AddLog(sHLog + "sTargetFileName : " + sTargetFileName );
		FileUploadUsingFTP(sSourcePath,sTargetFileName);

		// 180921 - fixed by james
//		FileUploadUsingFTP(sSourcePath,sTargetFileName);
//		FtpTestHub(m_nFtpType, sSourcePath, sTargetFileName);
		//
}
//---------------------------------------------------------------------------

void TdmFTP2::FileUploadUsingNAS(String sSourcePath, String sTargetFileName)
{
	String sHLog = "[TdmFTP2][FileUploadUsingNAS] - ";
	String sLog;

	String sPath;
	String Drive;
	String EQP_ID;
	String sGlassID;
	String sProdID;
	String sTargetPath;
	String tmpStr = "";
	String sTargetFileName1;
	String sTarget;
	bool ret;
	
	int iFileDate = 0;
	
	LogEqp->AddLog(sHLog + "Start");

	try
	{
		sPath = ExtractFilePath(Application->ExeName) + "Ini\\FTPConfig.ini";
	    std::auto_ptr <TIniFile> IniFile(new TIniFile(sPath));

		//NAS Server를 연결해 놓은 NetWork Drive
		Drive = IniFile->ReadString("NAS","DRIVE","V");
		EQP_ID = AutoTester->ModuleID;
		sGlassID = DMCIMComm->GlassData["GLASSID"];
		sProdID	= DMCIMComm->GlassData["PRODID"];

		if( sProdID.Trim() == "" ) sProdID = "UNKNOWNPRODID";
		LogEqp->AddLog(sHLog + "Drive 	 : " + Drive 	);
		LogEqp->AddLog(sHLog + "EQP_ID 	 : " + EQP_ID 	);
		LogEqp->AddLog(sHLog + "sGlassID : " + sGlassID );

		sTargetPath = sGlassID + "\\";
		
		TDateTime tmpDateTime = Now();

		if( !HWCommon->CIMGlassSimulation )
		{
			iFileDate   = FileAge(sSourcePath);
			tmpDateTime = FileDateToDateTime(iFileDate);
		}

		tmpStr = FormatDateTime("YYYYMMDD_HHNNSS", tmpDateTime);
		sTargetFileName1 = EQP_ID + "_" + sTargetFileName + "_" +  tmpStr + ".jpg";
		sTarget = Drive  + "\\" + sTargetPath;

		sLog = sHLog + "Image file upload Source = " + sSourcePath + " , Target = " + Drive  + "\\" + sTargetPath  + "\\" + sTargetFileName;
		LogEqp->AddLog(sLog);

		if( !HWCommon->CIMGlassSimulation )
		{
			LogEqp->AddLog(sHLog + "sTarget : " + sTarget );
			if( DirectoryExists(sTarget) == false )
			{
				ret = ForceDirectories(sTarget);
				if( ret == false )
				{
					sLog = sHLog + "[Fail] ForceDirectories - " + sTarget;
					LogEqp->AddLog(sLog);

					LogEqp->AddLog(sHLog + "sSourcePath	  : " + sSourcePath		);
					LogEqp->AddLog(sHLog + "sTargetFileName : " + sTargetFileName );

					// 180921 - fixed by james
					//FileUploadUsingFTP(sSourcePath,sTargetFileName);
					FtpTestHub(m_nFtpType, sSourcePath, sTargetFileName);
					//
					return;
				}
			}

			sTarget = sTarget + "\\" + sTargetFileName1;
			LogEqp->AddLog(sHLog + "sTarget 1 	: " + sTarget 		);
			LogEqp->AddLog(sHLog + "sSourcePath 1 : " + sSourcePath 	);

			ret = CopyFile(sSourcePath.c_str(), sTarget.c_str() , false);

			if( ret == false )
			{
				sLog = sHLog + "[Fail] CopyFile";
                LogEqp->AddLog(sLog);

				LogEqp->AddLog(sHLog + "sSourcePath 2	  : " + sSourcePath		);
				LogEqp->AddLog(sHLog + "sTargetFileName 2 : " + sTargetFileName );

				// 180921 - fixed by james
				//FileUploadUsingFTP(sSourcePath,sTargetFileName);
				FtpTestHub(m_nFtpType, sSourcePath, sTargetFileName);
				//
			}
		}
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception = " + e.Message;
		LogException->AddLog(sLog);
	}
	
	LogEqp->AddLog(sHLog + "End");
}
//---------------------------------------------------------------------------

void TdmFTP2::FileUploadUsingFTP(String sSourcePath, String sTargetPath)
{
	String sHLog = "[TdmFTP2][FileUploadUsingFTP] - ";
	String sLog;
	String sPath;
	String sDirPath = "";
	String sDir;
	String sDirSub;

	bool bIsMake = true;
	int i = 0;
	int j = 0;

	try
	{
		LogEqp->AddLog(sHLog + "Start");

		if (FileExists(sSourcePath) == false)
    	{
			// file 이 없는 경우 list 에서 삭제
			DeleteSendList();

			sLog = sHLog + "Not Found File : " + sSourcePath;
			LogEqp->AddLog(sLog);

			return;
		}

		if( FTPConnect() == false )
		{
			if( m_iRETRY <= m_nCurrRetry )
			{
				m_nCurrRetry = 0;
				DeleteSendList();

				sLog = sHLog + "Upload File List Deleted : " + sSourcePath;
				LogEqp->AddLog(sLog);
			}
			else
			{
				m_nCurrRetry++;
			}
			return;
		}

		sPath = ExtractFilePath(Application->ExeName) + "Ini\\FTPConfig.ini";

		std::auto_ptr <TIniFile> IniFile(new TIniFile(sPath));
		std::auto_ptr <TStringList> DirList(new TStringList);

		if( FileExists(sSourcePath) == false )
		{
			if( !HWCommon->CIMGlassSimulation )
			{
				LogEqp->AddLog(sHLog + " " + sSourcePath + " File Not Found.");
				//AlarmList->Alarm("56052");
				return;
			}
		}

		REMOTE_PATH = IniFile->ReadString("FTP","REMOTE_PATH","");
		LogEqp->AddLog(sHLog + "REMOTE_PATH : " + REMOTE_PATH);

		bIsMake = true;

		DirList->StrictDelimiter = true;
		DirList->Delimiter = '/';
		DirList->DelimitedText = sTargetPath;

		if( !HWCommon->CIMGlassSimulation )
		{
			idFTP->ChangeDir(REMOTE_PATH);
			LogEqp->AddLog(sHLog + "Change Directory : " + REMOTE_PATH);
		}

		for( i = 0; i < DirList->Count-1; i++ )
		{
			sDir = DirList->Strings[i];

			if( !HWCommon->CIMGlassSimulation )
			{
				idFTP->List(DirSubList,"",false);
				LogEqp->AddLog(sHLog + "[CMD] Directory List");
			}

			bIsMake = true;

			for( j = 0; j < DirSubList->Count; j++ )
			{
				sDirSub = DirSubList->Strings[j];
				if( sDir == sDirSub )
				{
					bIsMake = false;
					break;
				}
			}

			sDirPath += sDir + "/";

			if( !HWCommon->CIMGlassSimulation )
			{
				if( bIsMake )
				{
					idFTP->MakeDir(REMOTE_PATH + "/" + sDirPath);
					LogEqp->AddLog(sHLog + "Make Directory : " + REMOTE_PATH + "/" + sDirPath);
                }

				idFTP->ChangeDir(REMOTE_PATH + "/" + sDirPath);
				LogEqp->AddLog(sHLog + "Change Directory : " + REMOTE_PATH + "/" + sDirPath);
			}
		}

		if( !HWCommon->CIMGlassSimulation )
		{
			idFTP->Put(sSourcePath, DirList->Strings[DirList->Count-1]);
		}

		sLog = sHLog + "Image file upload Source = " + sSourcePath + " , Target = " + REMOTE_PATH  + "/" + sTargetPath;
		LogEqp->AddLog(sLog);

		FTPDisConnect();
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception = " + e.Message;
		LogException->AddLog(sLog);

		FTPDisConnect();

		DeleteSendList();
	}

	LogEqp->AddLog(sHLog + "End");
}
//---------------------------------------------------------------------------

void TdmFTP2::FileUploadFTPA(String sSource, String sTarget)
{
	String sHLog = "[TdmFTP2][FileUploadFTPA] -- ";
	String sLog;
	String sTargetPath = "";
	String sDirPath = "";
	String sDir;
	String sDirSub;

	double dTime 	= 0.0;
	bool bIsMake 	= true;
	bool bConnect 	= false;
	bool bRes 		= false;
	
	int i = 0;
	int j = 0;

	try
	{
		if( m_iRETRY <= m_nCurrRetry )
		{
			sLog = sHLog + "List Deleted : " + sSource;
			LogEqp->AddLog(sLog);

			m_nCurrRetry = 0;

			DeleteSendList();

			return;
		}

		bConnect = idFTP->Connected();
		if( bConnect )
		{
			LogEqp->AddLog(sHLog + "FTP Disconnect");

			idFTP->Quit();
			idFTP->Disconnect();
		}

		LogEqp->AddLog(sHLog + "Start");

		idFTP->Username     = m_sUID;
		idFTP->Password     = m_sPW;
		idFTP->Port         = StrToInt(m_sPORT);
		idFTP->Host         = m_sHOST;
		idFTP->TransferType = ftBinary;

		if( FileExists(sSource) == false )
		{
			// file 이 없는 경우 list 에서 삭제
			DeleteSendList();

			sLog = sHLog + "Not Found File : " + sSource;
			LogEqp->AddLog(sLog);

			return;
		}

		bConnect = idFTP->Connected();
		if( true != bConnect )
		{
			idFTP->Connect();
			LogEqp->AddLog(sHLog + "Connect");
		}

		bConnect = idFTP->Connected();
		if( true == bConnect )
		{
			LogEqp->AddLog(sHLog + "Connected");

			// DirList = OperID/EqpID/L4/L3/L2/Source/GlassID-IMG/GlassID-DATETIME_FL_C_FileName.jpg
			std::auto_ptr <TStringList> DirList(new TStringList);
			DirList->StrictDelimiter = true;
			DirList->Delimiter = '_';
			DirList->DelimitedText = sTarget;

			bIsMake = true;

			for( i = 0; i < DirList->Count-1; i++ )
			{
				sDir = DirList->Strings[i];
				if( i == 7 )
				{
					continue;
				}

				idFTP->List(DirSubList,"",false);

				bIsMake = true;
				for( j = 0; j < DirSubList->Count; j++ )
				{
					sDirSub = DirSubList->Strings[j];
					if( sDir == sDirSub )
					{
						bIsMake = false;
						break;
					}
				}

				//sDirPath += sDir + "/";
				sDirPath += "/" + sDir;
				if( bIsMake )
				{
					//idFTP->MakeDir(REMOTE_PATH + "/" + sDirPath);
					idFTP->MakeDir(sDirPath);
				}
				idFTP->ChangeDir(sDirPath);
			}
				
			dTime = GetCurrentTime();
			LogEqp->AddLog(sHLog + "Put Start");

			idFTP->Put(sSource, DirList->Strings[DirList->Count-1]);

			dTime = GetCurrentTime() - dTime;
			LogEqp->AddLog(sHLog + "Put End, UpLoading Time = " + FloatToStr(dTime/1000));

        	m_nCurrRetry = 0;
		}
		else
		{
			m_nCurrRetry++;
		}

//		FTPDisConnect();
		if( idFTP->Connected() )
		{
			idFTP->Quit();
			idFTP->Disconnect();
			LogEqp->AddLog(sHLog + "Disconnect");
		}
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception : " + e.Message ;
		LogException->AddLog(sLog);

		m_nCurrRetry++;
	}

	try
	{
		if( idFTP->Connected() )
		{
			idFTP->Quit();
			idFTP->Disconnect();
			LogEqp->AddLog(sHLog + "Disconnect");
		}
	}
	catch(...)
	{
         LogException->AddLog(sHLog + "Disconnected Fail");
    }

	LogEqp->AddLog(sHLog + "End");
}
//---------------------------------------------------------------------------
#include <wininet.h>
#pragma comment(lib, "Wininet")
void TdmFTP2::FileUploadFTPB(String sSource, String sTarget)
{
	String sHLog = "[TdmFTP2][FileUploadFTPB] - ";
	String sLog;
	HINTERNET hInternet;
	HINTERNET hFtpSession;

	bool bRet = false;

	try
	{
		LogEqp->AddLog(sHLog + "Start");

		do
		{
			hInternet = InternetOpen(
										NULL,
										INTERNET_OPEN_TYPE_DIRECT,
										NULL,
										NULL,
										0);
			if( !hInternet )	return;

			hFtpSession = InternetConnect(
								hInternet,
								m_sHOST.c_str(), 	//"FTPHOST",
								//m_sPORT.ToInt(),
								INTERNET_DEFAULT_FTP_PORT,
								m_sUID.c_str(),		//"FTPUSER",
								m_sPW.c_str(),		//"FTPPASS",
								INTERNET_SERVICE_FTP,
								INTERNET_FLAG_PASSIVE,
								0);
			if( !hFtpSession )
			{
				InternetCloseHandle(hInternet);
				return;
			}

			bRet = FtpPutFile(
						hFtpSession,
						sSource.c_str(),	//"D:/test.txt",
						sTarget.c_str(),	//"test.txt",
						FTP_TRANSFER_TYPE_BINARY,
						0);
			if( bRet )
			{
				LogEqp->AddLog(sHLog + "FTP Upload Success");
			}
			else
			{
				LogEqp->AddLog(sHLog + "FTP Upload Fail");
			}

			InternetCloseHandle(hFtpSession);
			InternetCloseHandle(hInternet);
		}while(FALSE);
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception : " + e.Message;
		LogException->AddLog(sLog);
	}

	LogEqp->AddLog(sHLog + "End");
}
//---------------------------------------------------------------------------
// JJangse 2019.03.12 : FTP Modify 1
void TdmFTP2::FileUploadFTPC(String sSource, String sTarget)
{
	String sHLog = "[TdmFTP2][FileUploadFTPC] -- ";
	String sLog;
	String sTargetPath = "";
	String sDirPath = "";
	String sDir;
	String sDirSub;

	double dTime 	= 0.0;
	bool bIsMake 	= true;
	bool bConnect 	= false;
	bool bRes 		= false;

	int i = 0;
	int j = 0;

	try
	{
		if( m_iRETRY <= m_nCurrRetry )
		{
			sLog = sHLog + "List Deleted : " + sSource;
			LogEqp->AddLog(sLog);

			m_nCurrRetry = 0;

			DeleteSendList();

			return;
		}

		LogEqp->AddLog(sHLog + "Start");

		if( FileExists(sSource) == false )
		{
			// file 이 없는 경우 list 에서 삭제
			DeleteSendList();

			sLog = sHLog + "Not Found File : " + sSource;
			LogEqp->AddLog(sLog);

			return;
		}


		bConnect = idFTP->Connected();
		if( bConnect == true )
		{
			LogEqp->AddLog(sHLog + "Connected");

			idFTP->ChangeDir("/");

			// DirList = OperID/EqpID/L4/L3/L2/Source/GlassID-IMG/GlassID-DATETIME_FL_C_FileName.jpg
			std::auto_ptr <TStringList> DirList(new TStringList);
			DirList->StrictDelimiter = true;
			DirList->Delimiter = '_';
			DirList->DelimitedText = sTarget;

			bIsMake = true;

			for( i = 0; i < DirList->Count-1; i++ )
			{
				sDir = DirList->Strings[i];
//				if( i == 7 )
//				{
//					continue;
//				}

				idFTP->List(DirSubList,"",false);

				bIsMake = true;
				for( j = 0; j < DirSubList->Count; j++ )
				{
					sDirSub = DirSubList->Strings[j];
					if( sDir == sDirSub )
					{
						bIsMake = false;
						break;
					}
				}

				//sDirPath += sDir + "/";
				sDirPath += "/" + sDir;
				if( bIsMake )
				{
					//idFTP->MakeDir(REMOTE_PATH + "/" + sDirPath);
					idFTP->MakeDir(sDirPath);
				}
				idFTP->ChangeDir(sDirPath);
			}

			dTime = GetCurrentTime();
			LogEqp->AddLog(sHLog + "Put Start");

			idFTP->Put(sSource, DirList->Strings[DirList->Count-1]);

			dTime = GetCurrentTime() - dTime;
			LogEqp->AddLog(sHLog + "Put End, UpLoading Time = " + FloatToStr(dTime/1000));

        	m_nCurrRetry = 0;
		}
		else
		{
			m_nCurrRetry++;
		}
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception : " + e.Message ;
		LogException->AddLog(sLog);

		m_nCurrRetry++;
	}

	LogEqp->AddLog(sHLog + "End");
}
//---------------------------------------------------------------------------
// JJangse 2019.03.12 : FTP Modify 1
bool TdmFTP2::FTPConnectConfirm()
{
	bool ret = false;
	bool bConnect = false;

	String sHLog = "[TdmFTP2][FTPConnectConfirm] ";

	try
	{
	    bConnect = idFTP->Connected();
	    if( bConnect )
	    {
			LogEqp->AddLog(sHLog + "FTP Disconnect");

	    	idFTP->Quit();
	    	idFTP->Disconnect();
	    }
	    LogEqp->AddLog(sHLog + "Start");

	    idFTP->Username     = m_sUID;
	    idFTP->Password     = m_sPW;
	    idFTP->Port         = StrToInt(m_sPORT);
	    idFTP->Host         = m_sHOST;
	    idFTP->TransferType = ftBinary;
	    LogEqp->AddLog(sHLog + "m_sUID  : " + m_sUID);
	    LogEqp->AddLog(sHLog + "m_sPW   : " + m_sPW);
	    LogEqp->AddLog(sHLog + "m_sPORT : " + m_sPORT);
	    LogEqp->AddLog(sHLog + "m_sHOST : " + m_sHOST);

	    bConnect = idFTP->Connected();
	    if( true != bConnect )
	    {
	    	idFTP->Connect();
			LogEqp->AddLog(sHLog + "Connect");
	    }

	    bConnect = idFTP->Connected();
	    if( true == bConnect )
		{
	    	LogEqp->AddLog(sHLog + "Connected");
	    	ret = true;
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog(sHLog + e.Message);
		return false;
	}

	return ret;
}
//---------------------------------------------------------------------------

void TdmFTP2::FtpTestHub(int _nType, String sSource, String sTarget)
{
   switch( _nType )
   {
	   case 0 :
		FileUploadUsingFTP( sSource, sTarget );
	   break;

	   case 1 :
//		FileUploadFTPA( sSource, sTarget );
		FileUploadFTPC( sSource, sTarget );	// JJangse 2019.03.12 : FTP Modify 1
	   break;

	   case 2 :
		FileUploadFTPB( sSource, sTarget );
	   break;
   }
}
//---------------------------------------------------------------------------

String TdmFTP2::GetNextSendFile()
{
	// send list file에 파일명이 있는지 확인 후  있으면 return
	String Path;
    String NowFile;

	Path = ExtractFilePath(Application->ExeName) + "Ini\\ftp\\SendList.dat";

	if( FileExists(Path) == false ) CreateSendListPath();

	std::unique_ptr <TStringList> SendFileList(new TStringList);
	SendFileList->LoadFromFile(Path);

	if (SendFileList->Count <= 0)
	{
		return "";
	}

	TDateTime age;

	while(SendFileList->Count > 0 )
	{
		NowFile = SendFileList->Strings[0];

		// 다른 프로세스 에서 사용중 오류가 발생하는 경우가 있어서 mSendDelay(500ms) 만큼 지연 삽입
		// file 생성 후 500ms 가 지나지 않은 경우 나중에 재시도
//		FileAge(NowFile,age);
//		int temp = MilliSecondsBetween(Now(),age);
//		if (temp < mSendDelay)  return "";
		if (Trim(NowFile) != "")
		{
			return NowFile;
		}

		SendFileList->Delete(0);
		SendFileList->SaveToFile(Path);
	}

	return "";
}
//---------------------------------------------------------------------------

void TdmFTP2::DeleteSendList()
{
	String sHLog = "[TdmFTP2][DeleteSendList] - ";
	String sLog = "";
	String Path = "";
	// 완료 시 Send List 목록에서 삭제
	try
	{
        Path = ExtractFilePath(Application->ExeName) + "Ini\\ftp\\SendList.dat";

		if( FileExists(Path) == false )
		{
			CreateSendListPath();
			// 181025 added by SDB
			std::unique_ptr <TStringList> SendFileList(new TStringList);
			SendFileList->LoadFromFile(Path);
			//
			return;
		}

		std::unique_ptr <TStringList> SendFileList(new TStringList);
		SendFileList->Clear();
		SendFileList->LoadFromFile(Path);

		SendFileList->Delete(0);
		SendFileList->SaveToFile(Path);
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception = " + e.Message;
		LogException->AddLog(sLog);
	}
}
//---------------------------------------------------------------------------

String TdmFTP2::MakeTargetFilePath(String tFileName, String sType)
{
	String sHLog = "[TdmFTP2][MakeTargetFilePath] - ";
	String sLog	 = "";

	String sGlassID;
	String sStepID;
	String sOperID;
	String sLotID;
	String sFlowID;

	String HeadName    = "";
	String sFileName;
	String sTargetPath;

	try
	{
    	LogEqp->AddLog(sHLog + "Start");

		sGlassID    = RunData->RunData["GLASS"]["GLASSID"]; //DMCIMComm->GlassData["H_PANELID_A"];
	//	sStepID     = DMCIMComm->GlassData["OPERID"];
		sFlowID     = RunData->RunData["GLASS"]["FLOWID"]; //DMCIMComm->GlassData["FLOWID_A"];
		sStepID     = RunData->RunData["GLASS"]["STEP_ID"]; //DMCIMComm->GlassData["STEPID_A"];
		sLotID		= RunData->RunData["GLASS"]["LOTID"]; //DMCIMComm->GlassData["CSTID_A"];

	//	String EQID        = AutoTester->ModuleID;
	//	String PanelID 	   = RunData->RunData[msg]["PANELID"];
		String sDate	   = FormatDateTime("YYYYMMDD",Now());
	//	String sTime       = FormatDateTime("hhnnss",Now());
	//	String sGroup      = RunData->RunData[msg]["GROUP"];
	//	String SubName     = "SS" + RunData->RunData[msg]["SUBSITE"];

		if( sType == "MEA1" ) 	 HeadName = "FL";
		else if( sType == "MEA2" ) HeadName = "FR";
		else if( sType == "MEA3" ) HeadName = "RL";
		else if( sType == "MEA4" ) HeadName = "RR";
		else if( sType == "ALIGN") HeadName = "ALIGN";

		//String tFileName = sGlassID + "_" + HeadName + "_" + sGroup + "_" + SubName + "_" + sDate + "_" + sTime + ".jpg";
		sFileName = tFileName + ".jpg";
		if( sStepID.Trim() == "" ) sStepID = "UNKNOWNPRODID";
//		if( sOperID.Trim() == "" ) 	sOperID = "UNKNOWNOPERID";
		if( sLotID.Trim() == "" ) 	sLotID 	= "UNKNOWNLOTID";
		if( sGlassID.Trim() == "" ) sGlassID = "UNKNOWNGLASSID";
		/*
		String sTargetPath = sStepID + "/" +
							 sGlassID.SubString(1,4) + "/" +
							 sGlassID.SubString(5,2) + "/" +
							 sGlassID.SubString(7,4) + "/" +
							 sGlassID.SubString(11,2) + "/" +
							 tFileName;
		*/
		// 181028 fixed
		//String sTargetPath = sGlassID + "/" + sFileName;
// JJangse 2019.02.20 : FTP 별도 프로그램으로 장비에서는 리스트만 만듬
//		sTargetPath = sOperID + "_" +
//						 m_sEQP_ID + "_" +
//						 sLotID.SubString(0,4) + "_" +
//						 sLotID.SubString(5,3) + "_" +
//						 sLotID.SubString(8,2) + "_" +
//						 "Source_" +
//						 sGlassID + "-IMG" + "_" +
//						 sFileName;
//		//
//		sTargetPath = sOperID + "_" +
//						 m_sEQP_ID + "_" +
//						 sLotID.SubString(0,4) + "_" +
//						 sLotID.SubString(5,3) + "_" +
//						 sLotID.SubString(8,2) + "_" +
//						 "Source_" +
//						 sGlassID + "-IMG" + "_" +
//						 sFileName;

//		sTargetPath =  m_sEQP_ID + "_" + sDate + "_" +
//						sGlassID + "_" + sFileName;

		sTargetPath = m_sEQP_ID + "/" + sFlowID + "." + sStepID + "/" + sDate + "/" + "Image";

	//	String sGlassID    	= DMCIMComm->GlassData["GLASSID"];
	//	String tFileName	= msg + ".jpg";
	//	String sTargetPath 	= sGlassID + "/" + tFileName;

		LogEqp->AddLog(sHLog + "sTargetPath : " + sTargetPath);
		LogEqp->AddLog(sHLog + "End");
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception = " + e.Message;
		LogException->AddLog(sLog);
	}

	return sTargetPath;
	//return sFileName;
}
//---------------------------------------------------------------------------

String TdmFTP2::MakeSourceFilePath(String sFileName)
{
	String sHLog = "[TdmFTP2][MakeSourceFilePath] - ";
	String sLog  = "";
	String sFilePath;

	try
	{
		LogEqp->AddLog(sHLog + "Start");

		std::auto_ptr <TStringList> DirList(new TStringList);
		DirList->StrictDelimiter = true;
		DirList->Delimiter = '_';
		DirList->DelimitedText = sFileName;

		sFilePath = mVisionPath;

		for(int i = 0; i < DirList->Count-1; i++)
		{
			sFilePath += DirList->Strings[i] + "\\";
		}
		sFilePath += DirList->Strings[DirList->Count-1] + ".jpg";

		LogEqp->AddLog(sHLog + "sFilePath : " + sFilePath);
		LogEqp->AddLog(sHLog + "End");
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception = " + e.Message;
		LogException->AddLog(sLog);
	}

	return sFilePath;
}
//---------------------------------------------------------------------------

void TdmFTP2::AddFTPSendFile(String spath, String tpath, String tfpath)
{

}


void TdmFTP2::AddFTPSendFile(String sFileName, String tFileName)
{
	String sHLog = "[TdmFTP2][AddFTPSendFile] - ";
	String sLog = "";
	String Path;
	String sFile;
	String sGlassID;
	String sOperID;
	String sLotID;
	String SourcePathFileName;
	String FullPath;

	try
	{
		if (sFileName == "") return;

		//jeonjaehoon 20190503 : When FTP Upload, FTP_SA Pro. Source Path.
//		Path = ExtractFilePath(Application->ExeName) + "Ini\\ftp\\SendList.dat";
		Path = SOURCE_PATH;
		sGlassID = RunData->RunData["GLASS"]["GLASSID"]; //DMCIMComm->GlassData["H_PANELID_A"];
		TDateTime tmpDateTime = Now();
		String tmpStr = FormatDateTime("YYYYMMDDHHMMSS", tmpDateTime);

//		Path = Path;
		SourcePathFileName =  "\\" + sGlassID + "_" + tmpStr + ".txt";
		m_SOURCE_PATH = Path;
		m_SOURCE_FILENAME = SourcePathFileName;
		FullPath = Path + SourcePathFileName;


//		SaveSendFile->Add(sFile);
//		std::unique_ptr <TStringList> SaveSendFile(new TStringList);
//		SaveSendFile->SaveToFile(Path);

		if( FileExists(Path) == false )
		{
			CreateSendListPath();
		}

//		Sleep(100);

		std::unique_ptr <TStringList> SaveSendFile(new TStringList);
		SaveSendFile->LoadFromFile(FullPath);

		//String sFile = MakeSourceFilePath(sFileName) + "," + MakeTargetFilePath(tFileName);
		sFile = MakeSourceFilePath(sFileName) + "," + MakeTargetFilePath(sFileName, tFileName);
		LogEqp->AddLog("[TdmFTP2][AddFTPSendFile] sFile : " + sFile );

		SaveSendFile->Add(sFile);
		SaveSendFile->SaveToFile(FullPath);
		LogEqp->AddLog("[TdmFTP2][AddFTPSendFile] - End");
	}
	catch(Exception &e)
	{
    	sLog = sHLog + "Exception = " + e.Message;
		LogException->AddLog(sLog);
    }
}
//---------------------------------------------------------------------------

void __fastcall TdmFTP2::idFTPAfterPut(TObject *Sender)
{
	DeleteSendList();
}
//---------------------------------------------------------------------------

void __fastcall TdmFTP2::TimerFunc(TObject *Sender)
{
	String sHLog = "[TdmFTP2][TimerFunc] - ";
	String sLog = "";
	String NowFile = "";
	String sFileName = "";
	String tFileName = "";

	bool bConnect = false;

	try
	{
		Timer->Enabled = false;

        if( PosData->Value["ETC"]["FTP Used"]["Value"] == "FALSE")
		{
			return;
		}

//		bConnect = idFTP->Connected();
//		// JJangse 2019.03.12 : FTP Modify 1
////		if( bConnect == false )
		if( bConnect == true )
		{
			NowFile = GetNextSendFile();

			if (Trim(NowFile) == "")
			{
				FTPDisConnect();	// JJangse 2019.03.12 : FTP Modify 1
				Timer->Enabled = false;
				return;
			}
			else
			{
				Timer->Enabled = true;
			}

			sFileName = NowFile.SubString(1, NowFile.Pos(",")-1);
			tFileName = NowFile.SubString(NowFile.Pos(",") + 1, NowFile.Length() - sFileName.Length() + 1);

			LogEqp->AddLog(sHLog + "sFileName : " + sFileName);
			LogEqp->AddLog(sHLog + "tFileName : " + tFileName);

			// 180921 - fixed by james
		//	FileUploadUsingFTP(sFileName,tFileName);
			FtpTestHub(m_nFtpType, sFileName, tFileName);
			//
		}

		// JJangse 2019.03.12 : FTP Modify 1
//		if( idFTP->Connected() )
//		{
//			idFTP->Quit();
//			idFTP->Disconnect();
//
//			Timer->Enabled = true;
//		}
	}
	catch(Exception &e)
	{
		sLog = "[TdmFTP2][TimerFunc] - Exception = " + e.Message;
		LogException->AddLog(sLog);
	}
}
//---------------------------------------------------------------------------

void TdmFTP2::CreateSendListPath()
{
	String sHLog = "[TdmFTP2][CreateSendListPath] - ";
	String sLog = sHLog + "Exception";
//jeonjaehoon 20190503 : When FTP Upload, FTP_SA Pro. Source Path.
//	String Path = ExtractFilePath(Application->ExeName) + "Ini\\ftp";
	String Path = m_SOURCE_PATH;
	String FileName = m_SOURCE_FILENAME;

	if( DirectoryExists(Path) == false )
	{
		ForceDirectories(Path);
    }

//	Path += "\\SendList.dat";
	Path = Path+FileName;

	TFileStream *inHandle = NULL;

	if( FileExists(Path) == false )
	{
		try
		{
			inHandle = new TFileStream(Path, fmCreate | fmShareDenyWrite );
	    	delete inHandle;
		}
	    catch(...)
		{
			if (inHandle != NULL) delete inHandle;
			LogException->AddLog(sLog);
	    	return ;
		}
	}
}
//----------------------------------------------------------------------------

void TdmFTP2::FTPUpload_Start()
{
	String sHLog = "[TdmFTP2][FTPUpload_Start] - ";

	// JJangse 2019.02.20 : FTP 별도 프로그램으로 장비에서는 리스트만 만듬
//	// JJangse 2019.01.24 : FTP Modify 1
//	bool ret = false;
//	ret = FTPConnectConfirm();
//	if( ret != true )
//	{
//		LogEqp->AddLog(sHLog + "FALSE");
//		return;
//	}
//	//
//
//	Timer->Enabled = true;
//
//	LogEqp->AddLog(sHLog + "TRUE");

	//jeonjaehoon 20190503 : When FTP Unload, Modify
////////////////////////////////////////////////////////////////////////////////
//	String SrcFile = ExtractFilePath(Application->ExeName) + "Ini\\ftp\\SendList.dat";
//	String Target  = ExtractFilePath(Application->ExeName) + "Ini\\ftp\\FTP_Bin\\Ini\\SendList.dat";
//
//	try
//	{
//	    if (FileExists(SrcFile) == true)
//	    {
//	    	LogEqp->AddLog(sHLog + "SrcFile is Exist!!");
//	    	bool ret = CopyFile(SrcFile.c_str(), Target.c_str(), false);
//
//	    	LogTester->AddLog(sHLog + "SrcFile : " + SrcFile);
//
//	    	if( ret == true )
//	    	{
//	    		LogTester->AddLog("SendList.dat Copy  : " + Target);
//	    		Sleep(1000);
//	    		DeleteFile(SrcFile);
//	    	}
//	    	else
//	    	{
//	    		LogTester->AddLog("[Fail] SendList.dat Copy  : " + Target);
//	    	}
//	    }
//	    else
//		{
//			LogTester->AddLog("[Fail] Contact Image Copy : Source File Not found - " + SrcFile);
//		}
//	}
//	catch(Exception &e)
//	{
//		LogException->AddLog("Exception Error - FTPUpload_Start : " + e.Message );
//	}
////////////////////////////////////////////////////////////////////////////////

	try
	{
		bool ret = IsExistProcess("ftp_SA.exe");
		if( ret == false )
		{
			LogEqp->AddLog(sHLog + "FTP_SA Program restart!!");
			String sPath = ExtractFilePath(Application->ExeName) + "ftp_SA.exe";
			STARTUPINFO si;
			::ZeroMemory (&si, sizeof (STARTUPINFO));
			si.cb = sizeof (STARTUPINFO);
			PROCESS_INFORMATION pi;
			if (::CreateProcess (NULL,sPath.c_str(), NULL,
				NULL, FALSE, NORMAL_PRIORITY_CLASS, NULL, NULL, &si, &pi))
			{
			   ::CloseHandle (pi.hThread);
			   ::CloseHandle (pi.hProcess);
			}
		}
	}
	catch(Exception &e)
	{
		LogException->AddLog("Exception Error - FTPUpload_Start : " + e.Message );
	}


}
//----------------------------------------------------------------------------

bool TdmFTP2::IsExistProcess(UnicodeString ProcessName)
{
    bool           ret = false;
    HANDLE         hProcess = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if(hProcess != 0)  {
        PROCESSENTRY32 pe32     = {0};
        pe32.dwSize = sizeof(PROCESSENTRY32);

        if(Process32First(hProcess, &pe32)) {
            do  {
                if(UnicodeString(pe32.szExeFile) == ProcessName)    {
                    ret = true;
                    break;
                }
            } while (Process32Next(hProcess, &pe32));
        }
        CloseHandle(hProcess);
    }

    return ret;
}

void TdmFTP2::FileUpload_NAS(String spath, String tpath, String tfpath)
{
	int ret = 0;
	String sLog = "";
	String sHLog = "[TdmFTP2][FileUploadUsingNAS] - ";
	LogEqp->AddLog(sHLog + "Start");

	try
	{
		LogEqp->AddLog(sHLog + "Source Path 	 	 : " + spath 	);
		LogEqp->AddLog(sHLog + "Target Full Path 	 : " + tfpath 	);

		if( !HWCommon->CIMGlassSimulation )
		{
			if( DirectoryExists(tpath) == false )
			{
				ret = ForceDirectories(tpath);
				if( ret == false )
				{
					sLog = sHLog + "[Fail] ForceDirectories - " + tpath;
					LogEqp->AddLog(sLog);
					return;
				}
			}

			ret = CopyFile(spath.c_str(), tfpath.c_str() , false);

			if( ret == false )
			{
				sLog = sHLog + "[Fail] CopyFile";
                LogEqp->AddLog(sLog);
			}
		}
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception = " + e.Message;
		LogException->AddLog(sLog);
	}

	LogEqp->AddLog(sHLog + "End");
}

void TdmFTP2::DirCheckAndRename(String tpath)
{
	int ret = 0;
	String sLog = "";
	String sHLog = "[TdmFTP2][DirCheck And Rename] - ";
	LogEqp->AddLog(sHLog + "Start");

	try
	{
		LogEqp->AddLog(sHLog + "Target Path 	 : " + tpath 	);

		if( !HWCommon->CIMGlassSimulation )
		{
			if( DirectoryExists(tpath) == false )
			{
				ret = ForceDirectories(tpath);
				if( ret == false )
				{
					sLog = sHLog + "[Fail] ForceDirectories - " + tpath;
					LogEqp->AddLog(sLog);
					return;
				}
			}
			else
			{
				String rpath = tpath + "_" + FormatDateTime("YYYYMMDD_hhnnss",Now());
				RenameFile(tpath,rpath);
			}
		}
	}
	catch(Exception &e)
	{
		sLog = sHLog + "Exception = " + e.Message;
		LogException->AddLog(sLog);
	}

	LogEqp->AddLog(sHLog + "End");
}




