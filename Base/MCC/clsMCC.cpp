//---------------------------------------------------------------------------

#pragma hdrstop

#include <string.h>

#include "clsMCC.h"
#include "uCommon.h"
#include "dm_MCC.h"
#include "uDMCIMComm.h"
#include "uLogCommon.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

TMCC* MCC;
//---------------------------------------------------------------------------

__fastcall TMCC::TMCC()
{
	nowPort = -1;
	nowSlot = -1;

	IndexMccMsg_Init();
	idx_t =0;
	ILogTime = Now();

	StartTime = Now();
	UploadTime = ONE_HOUR;

	LogFile = new TStringList;
//
	tmrMCCSignalCheck = new TTimer(NULL);
	tmrMCCSignalCheck->Interval = 1;
	tmrMCCSignalCheck->OnTimer = MCCSignalCheck;
	tmrMCCSignalCheck->Enabled = false;

}
//---------------------------------------------------------------------------

__fastcall TMCC::~TMCC()
{

	tmrMCCSignalCheck->Enabled = false;
	delete tmrMCCSignalCheck;
	tmrMCCSignalCheck = NULL;

	delete LogFile;
}
//---------------------------------------------------------------------------

void TMCC::IndexMccMsg_Init()
{
	IndexMccMsg_I.Length = 0;
	IndexMccMsg_T.Length = 0;

	String FileName = "";

	FileName = ExtractFilePath(ParamStr(0)) + "csv\\LoaderMCCMap_A3.csv";


	TStringList* buf = new TStringList;
	TStringList* token = new TStringList;

	if( FileExists(FileName) == false ) return;
	buf->LoadFromFile(FileName);

	int i =0;
	while( i < buf->Count )
	{
		token->StrictDelimiter = true;
		token->Delimiter = ',';
		token->DelimitedText = buf->Strings[i];

		if( token->Strings[0] == "I" )
		{
			IndexMccMsg_I.Length++;
			IndexMccMsg_I[IndexMccMsg_I.Length-1].LogType = Trim(token->Strings[0]);
			IndexMccMsg_I[IndexMccMsg_I.Length-1].Msg  = Trim(token->Strings[1]);
			IndexMccMsg_I[IndexMccMsg_I.Length-1].From = Trim(token->Strings[2]);
			IndexMccMsg_I[IndexMccMsg_I.Length-1].To   = Trim(token->Strings[3]);
			IndexMccMsg_I[IndexMccMsg_I.Length-1].Type = Trim(token->Strings[4]);
			IndexMccMsg_I[IndexMccMsg_I.Length-1].Addr = StrToIntDef("0x"+token->Strings[5],0);
			IndexMccMsg_I[IndexMccMsg_I.Length-1].size = StrToIntDef(token->Strings[6],0);
			IndexMccMsg_I[IndexMccMsg_I.Length-1].Start = false;
			IndexMccMsg_I[IndexMccMsg_I.Length-1].End   = false;
			IndexMccMsg_I[IndexMccMsg_I.Length-1].Bit = 0;
			IndexMccMsg_I[IndexMccMsg_I.Length-1].Word = "";
		}
		else
		{
			IndexMccMsg_T.Length++;
			IndexMccMsg_T[IndexMccMsg_T.Length-1].LogType = token->Strings[0];
			IndexMccMsg_T[IndexMccMsg_T.Length-1].Msg  = token->Strings[1];
			IndexMccMsg_T[IndexMccMsg_T.Length-1].From = token->Strings[2];
			IndexMccMsg_T[IndexMccMsg_T.Length-1].To   = token->Strings[3];
			IndexMccMsg_T[IndexMccMsg_T.Length-1].Type = token->Strings[4];
			IndexMccMsg_T[IndexMccMsg_T.Length-1].Addr = StrToIntDef("0x"+token->Strings[5],0);
			IndexMccMsg_T[IndexMccMsg_T.Length-1].size = StrToIntDef(token->Strings[6],0);
			IndexMccMsg_T[IndexMccMsg_T.Length-1].Start = false;
			IndexMccMsg_T[IndexMccMsg_T.Length-1].End   = false;
			IndexMccMsg_T[IndexMccMsg_T.Length-1].Bit = 0;
			IndexMccMsg_T[IndexMccMsg_T.Length-1].Word = "";
        }
		++i;
    }
	delete buf;
	delete token;
}
//---------------------------------------------------------------------------

// LoaderMCCMap_A3.csv에서 변경된 bit값을 읽어 CommMaps_A3.csv의 MCC Word영역의 Data를 읽어 붙인다
String __fastcall TMCC::MakeActionLog(String actionName, String fP, String tP, int SE)
{
	return "";
//	String ret = "";
//	String sFP = "";
//	String sTP = "";
//	String sSE = "";
//
////	sFP = IndexCtrl->GetASCIIData("MCC ROBOT_FROM");
//	//sFP = IndexCtrl->GetWordAreaStr()
//
//	//jeonjaehoon 20181220 MCC 관련 수정
//	//Component in & Out
//	if( actionName.UpperCase() == "COMPONENT_IN" || actionName.UpperCase() == "COMPONENT_OUT" )
//	{
//		if( fP == "ROBOT_FROM" )
//		{
//			sFP = "LD01_";
//			sFP = sFP + IndexCtrl->GetASCIIData("MCC ROBOT_POS_MOVE_FROM");
//		}
//		else	sFP = fP;
//		if( tP == "ROBOT_TO")
//		{
//			sTP = "LD01_";
//			sTP = sTP + IndexCtrl->GetASCIIData("MCC ROBOT_POS_MOVE_TO");
//		}
//		else	sTP = tP;
//	}
//	//Body Turn
//	else if( actionName.UpperCase() == "LOW_BODY_TURN" || actionName.UpperCase() == "UPP_BODY_TURN" )
//	{
//		if( fP == "ROBOT_FROM" )
//		{
//			sFP = "LD01_";
//			sFP = sFP + IndexCtrl->GetASCIIData("MCC RORT_POS_BODYTURN_FROM");
//		}
//		else	sFP = fP;
//		if( tP == "ROBOT_TO")
//		{
//			sTP = "LD01_";
//			sTP = sTP + IndexCtrl->GetASCIIData("MCC RORT_POS_BODYTURN_TO");
//		}
//		else	sTP = tP;
//	}
//	//Direction
//	else if( actionName.UpperCase() == "LOW_DIRECTION" || actionName.UpperCase() == "UPP_DIRECTION" )
//	{
//		if( fP == "ROBOT_FROM" )
//		{
//			sFP = "LD01_";
//			sFP = sFP + IndexCtrl->GetASCIIData("MCC ROBOT_POS_DIRECTION_FROM");
//		}
//		else	sFP = fP;
//		if( tP == "ROBOT_TO")
//		{
//			sTP = "LD01_";
//			sTP = sTP + IndexCtrl->GetASCIIData("MCC ROBOT_POS_DIRECTION_TO");
//		}
//		else	sTP = tP;
//	}
//	else
//	{
//		if( fP == "ROBOT_FROM" )
//		{
//			sFP = "LD01_";
//			sFP = sFP + IndexCtrl->GetASCIIData("MCC ROBOT_FROM");
//		}
//		else	sFP = fP;
//		if( tP == "ROBOT_TO")
//		{
//			sTP = "LD01_";
//			sTP = sTP + IndexCtrl->GetASCIIData("MCC ROBOT_TO");
//		}
//		else	sTP = tP;
//    }
//
//
//
////****************************************************************************//
////	if( fP == "ROBOT_FROM")
////	{
////		sFP = "LD01_";
////		sFP = sFP + IndexCtrl->GetASCIIData("MCC ROBOT_FROM");    // comm A3
////	}
////	else
////		sFP = fP;
////
////	if( tP == "ROBOT_TO")
////	{
////		sTP = "LD01_";
////		sTP = "LD01_" + IndexCtrl->GetASCIIData("MCC ROBOT_TO");
////	}
////	else
////		sTP = tP;
////****************************************************************************//
//
//	if( SE ) sSE = "START";
//	else sSE = "END";
//
//	ret = actionName.UpperCase() + "=" + sFP + "=" + sTP + "=" + sSE;
//
//	return ret;
}
//---------------------------------------------------------------------------

String __fastcall TMCC::MakeInfoLog(String paraName, int value)
{
	String ret = "";
	String sValue = IntToStr(value);

	ret = paraName.UpperCase() + "=" + sValue;

	return ret;
}
//---------------------------------------------------------------------------

String __fastcall TMCC::MakeErrorLog(int ONOFF, String alarmID, String alarmText)
{
	String ret = "";
	String sONOFF = "";

	if( ONOFF ) sONOFF = "SET";
	else sONOFF = "RESET";

	ret = sONOFF + "=" + alarmID + "=" + alarmText;

	return ret;
}
//---------------------------------------------------------------------------

void __fastcall TMCC::MCCSignalCheck(TObject *Sender)
{
	tmrMCCSignalCheck->Enabled = false;

//	int getBitData = 0;
//	int getWordIntData = 0;
//	String getWordStrData = "";
//	String log = "";
//
//	if( idx_t >= IndexMccMsg_T.Length ) idx_t = 0;
//
//	int a = IndexMccMsg_T[idx_t].Addr;
//
//	getBitData = IndexCtrl->GetBit(IndexMccMsg_T[idx_t].Addr);
//
//	if( getBitData != IndexMccMsg_T[idx_t].Bit )
//	{
//		IndexMccMsg_T[idx_t].Bit = getBitData;
//
//		if( IndexMccMsg_T[idx_t].Start == false && getBitData == 1 )
//		{
//			IndexMccMsg_T[idx_t].Start = true;
////			log = MakeActionLog(IndexMccMsg_T[idx_t].Msg, IndexMccMsg_T[idx_t].From,IndexMccMsg_T[idx_t].To,getBitData);
//			log = MakeLog(2,IndexMccMsg_T[idx_t].LogType , log);
//		}
//		else if( IndexMccMsg_T[idx_t].Start == true && getBitData == 0)
//		{
//			IndexMccMsg_T[idx_t].Start = false;
////			log = MakeActionLog(IndexMccMsg_T[idx_t].Msg, IndexMccMsg_T[idx_t].From,IndexMccMsg_T[idx_t].To,getBitData);
//			log = MakeLog(2, IndexMccMsg_T[idx_t].LogType, log);
//		}
//	}
//	idx_t++;

	//Index
//	TDateTime tmp = 1 * ONE_SEC;
//
//	if( Now() - ILogTime > tmp )
//	{
//		ILogTime = Now();
//		float value = 0;
//		log = "";
//		char tmp[3] = {NULL,};
//		for(int i = 0; i < IndexMccMsg_I.Length; i++)
//		{
//			value = 0;
//			IndexCtrl->GetMCCNumData(IndexMccMsg_I[i].Addr,IndexMccMsg_I[i].size,value);
//			log = log + FormatFloat("0.000",value) + ",";
//		}
//		log.Delete(log.Length(),1);
//		MakeLog(2, "I",log);
//	}

	tmrMCCSignalCheck->Enabled = true;
}
//---------------------------------------------------------------------------

String __fastcall TMCC::MakeLog(int module, String type, String msg)
{
	String time = FormatDateTime("MMDD_hhmm_ss.ZZZ", Now());
	String moduleID = module; // module 이 0 이면 DCTU, 0 이 아니면 TM01 을 넣는다.
	String glassID = "";
	String stepID = "";
	String lotID = "";
	String ppID = "";
	String ret = "";

	try
	{
//	    if( module == 1 ) 	   moduleID = MainData->ROBOT.ModuleID;
//	    else if( module == 2 ) moduleID = MainData->INDEXER.ModuleID;
//	    else moduleID = MainData->EQ[0].ModuleID;

		moduleID = DMCIMComm->GlassData["MODULEID"];
		stepID   = DMCIMComm->GlassData["STEPID"];
		glassID  = DMCIMComm->GlassData["GLASSID"];
		lotID    = DMCIMComm->GlassData["LOTID"];
		ppID     = DMCIMComm->GlassData["PPID"];

//
//	    if( nowPort != -1 && nowSlot != -1 )
//	    {
//	    	stepID = MainData->PORT[nowPort].LOT.GLASS[nowSlot].StepID;
//	    	glassID = MainData->PORT[nowPort].LOT.GLASS[nowSlot].HostGlassID;
//	    	lotID = MainData->PORT[nowPort].LOT.GLASS[nowSlot].LotID;
//	    	ppID = MainData->PORT[nowPort].LOT.GLASS[nowSlot].PPID;
//	    }
//
	    if( type != "I" )
	    {
	    	ret = time + "," + moduleID + "," + type + "," + stepID + "," + glassID + "," +
	    		  lotID + "," + ppID + "," + msg;
	    }
	    else
	    {
	    	ret = time + "," + type + "," + msg;
		}
//
//	    if( module == 1 || module == 2 ) moduleID = MainData->INDEXER.ModuleID;
//	    else                             moduleID = MainData->EQ[0].ModuleID;
//
	    if( type != "I" ) type = "T";
		SaveLog(ret, type, moduleID);

		return ret;
	}
	catch(Exception &e)
	{
//		Log("Exception - MakeLog re :" + ret);
	}

	return ret;
}
//---------------------------------------------------------------------------

void __fastcall TMCC::SaveLog(AnsiString log, String type, String module)
{
//	TFileStream  *FStrIndexFile = NULL;
//	TFileStream  *EQ_TFStr = NULL;
//	TFileStream  *EQ_IFStr = NULL;
////	TFileStream  *LD_TFStr = NULL;
////	TFileStream  *LD_IFStr = NULL;
//
//	String filepath    = "";
//	String mccLogDir   = ""; ///< Log Directory Path를 저장하고 있는 문자열.
//
//	String time = FormatDateTime("YYYYMMDDhh0000", Now());
//	String Path_time = FormatDateTime("YYMMDD", Now());
//
//	String EQ_FileName =  "1AFCM01_DC01";//DMCIMComm->GlassData["MODULEID"];// + MainData->EQ[0].ModuleID;
////	String LD_FileName =  MainData->ModuleID + "_" + MainData->INDEXER.ModuleID;
//
//	String EQ_IndexFileName  = EQ_FileName + "-" + time + ".csv";
////	String LD_IndexFileName  = LD_FileName + "-" + time + ".csv";
//
//	String EQ_TFileName = "T-" + EQ_IndexFileName;
//	String EQ_IFileName = "I-" + EQ_IndexFileName;
//	String EQ_IDXFileName = "index-" + EQ_IndexFileName;
//
////	String LD_TFileName = "T-" + LD_IndexFileName;
////	String LD_IFileName = "I-" + LD_IndexFileName;
////	String LD_IDXFileName = "index-" + LD_IndexFileName;
//
//	mccLogDir = ExtractFilePath(Application->ExeName) + "MCCLog\\";
//	String EQ_mccILogCategory = ExtractFilePath(Application->ExeName) + "ini\\MCC_ILog_Category_DCTU.csv";
////	String LD_mccILogCategory = ExtractFilePath(Application->ExeName) + "ini\\MCC_ILog_Category_LD01.csv";
//
//	if( DirectoryExists(mccLogDir) == false )
//	{
//		::Sleep(0);
//		CreateDir(mccLogDir);
//	}
//
//	if( FileExists(mccLogDir + EQ_TFileName) == false || FileExists(mccLogDir + EQ_IFileName) == false )
////	  ||	FileExists(mccLogDir + LD_TFileName) == false || FileExists(mccLogDir + LD_IFileName) == false )
//	{
//		// 해당 파일이 존재하지 않으면
//		// 이전에 존재하던 파일을 전부 C:\Probe_FTP 폴더로 옮긴다.
//		TSearchRec sr;
//		int iAttributes = faAnyFile;//faReadOnly | faHidden | faSysFile;
//
//		if( FindFirst( mccLogDir + "*.*", iAttributes, sr ) == 0 )
//		{
//			do
//			{
//				if( sr.Attr == faArchive ) // 파일만 가져오기
//				{
//					int ret = 0;
//					filepath = "";
//
//					if( sr.Name.Pos("T-" + EQ_FileName) > 0 )
//					{
//						filepath = "C:\\Probe_FTP\\" + EQ_FileName + "\\T\\";
//					}
//					else if( sr.Name.Pos("I-" + EQ_FileName) > 0 )
//					{
////						filepath = "C:\\Probe_FTP\\" + EQ_FileName + "\\I\\";
//						filepath = "D:\\MCCLOG\\1AFCM04\\1AFCM04_DC01\\" + Path_time + "\\I\\";
//					}
//					else if( sr.Name.Pos("index-" + EQ_FileName) > 0 )
//					{
//						filepath = "C:\\Probe_FTP\\" + EQ_FileName + "\\index\\";
//					}
////					else if( sr.Name.Pos("T-" + LD_FileName) > 0 )
////					{
////						filepath = "C:\\Probe_FTP\\" + LD_FileName + "\\T\\";
////					}
////					else if( sr.Name.Pos("I-" + LD_FileName) > 0 )
////					{
////						filepath = "C:\\Probe_FTP\\" + LD_FileName + "\\I\\";
////					}
////					else if( sr.Name.Pos("index-" +LD_FileName) > 0 )
////					{
////						filepath = "C:\\Probe_FTP\\" + LD_FileName + "\\index\\";
////					}
//
//					if(filepath != "" )
//					{
//						if( DirectoryExists(filepath) == false )	ForceDirectories(filepath);
//						filepath = filepath + sr.Name;
//
//						ret = CopyFile((mccLogDir + sr.Name).c_str(), filepath.c_str(),true);
//					}
//
//					if( ret == 1 )
//					{
//						DeleteFile(mccLogDir + sr.Name);
//					}
//				}
//			} while( FindNext( sr ) == 0 );
//			FindClose( sr );
//		}
//
//		// 기존에 생성된 파일이 있는지 검사 , 없을 경우 Create
//		FStrIndexFile = new TFileStream(mccLogDir + EQ_IDXFileName, Classes::fmCreate);
//		FStrIndexFile->Seek(0, soFromEnd);
//		FStrIndexFile->Write("index",5);
//		delete FStrIndexFile;
//
//		// 기존에 생성된 파일이 있는지 검사 , 없을 경우 Create
////		FStrIndexFile = new TFileStream(mccLogDir + LD_IDXFileName, Classes::fmCreate);
////		FStrIndexFile->Seek(0, soFromEnd);
////		FStrIndexFile->Write("index",5);
////		delete FStrIndexFile;
//
//		EQ_TFStr = new TFileStream(mccLogDir + EQ_TFileName, Classes::fmCreate);
//		EQ_TFStr->Seek(0, soFromEnd);
//
//		CopyFile(EQ_mccILogCategory.c_str(), (mccLogDir + EQ_IFileName).c_str(),true);
//		EQ_IFStr = new TFileStream(mccLogDir + EQ_IFileName, Sysutils::fmOpenReadWrite);
//		EQ_IFStr->Seek(0, soFromEnd);
//
////		LD_TFStr = new TFileStream(mccLogDir + LD_TFileName, Classes::fmCreate);
////		LD_TFStr->Seek(0, soFromEnd);
//
////		CopyFile(LD_mccILogCategory.c_str(), (mccLogDir + LD_IFileName).c_str(),true);
////		LD_IFStr = new TFileStream(mccLogDir + LD_IFileName, Sysutils::fmOpenReadWrite);
////		LD_IFStr->Seek(0, soFromEnd);
//
//	}
//	else
//	{
//		// 존재하면 본 파일에 덮어 쓴다.
//		if( type == "I" )//&& module == MainData->EQ[0].ModuleID )
//		{
//			EQ_IFStr = new TFileStream(mccLogDir + EQ_IFileName, Sysutils::fmOpenReadWrite);
//			EQ_IFStr->Seek(0, soFromEnd);
//		}
//		else if( type == "T" )//&& module == MainData->EQ[0].ModuleID )
//		{
//			EQ_TFStr = new TFileStream(mccLogDir + EQ_TFileName, Sysutils::fmOpenReadWrite);
//			EQ_TFStr->Seek(0, soFromEnd);
//		}
////		else if( module == MainData->INDEXER.ModuleID && type == "I" )
////		{
////			LD_IFStr = new TFileStream(mccLogDir + LD_IFileName, Sysutils::fmOpenReadWrite);
////			LD_IFStr->Seek(0, soFromEnd);
////		}
////		else if( module == MainData->INDEXER.ModuleID && type == "T" )
////		{
////			LD_TFStr = new TFileStream(mccLogDir + LD_TFileName, Sysutils::fmOpenReadWrite);
////			LD_TFStr->Seek(0, soFromEnd);
////		}
//	}
//
//	if(  type == "I")// && module == MainData->EQ[0].ModuleID )             //나중에 필요하면 해제
//	{
//		int nCnt = log.Length();
//		EQ_IFStr->WriteBuffer( log.c_str(), nCnt );
//		EQ_IFStr->WriteBuffer( "\r\n", 2 );
//	}
//	else if( type == "T")// && module == MainData->EQ[0].ModuleID &&  )
//	{
//		EQ_TFStr->WriteBuffer( log.c_str(), log.Length() );
//		EQ_TFStr->WriteBuffer( "\r\n", 2 );
//	}
////	else if( module == MainData->INDEXER.ModuleID && type == "I" )
////	{
////		LD_IFStr->WriteBuffer( log.c_str(), log.Length() );
////		LD_IFStr->WriteBuffer( "\r\n", 2 );
////	}
////	else if( module == MainData->INDEXER.ModuleID && type == "T" )
////	{
////		LD_TFStr->WriteBuffer( log.c_str(), log.Length() );
////		LD_TFStr->WriteBuffer( "\r\n", 2 );
////	}
//
//	if( EQ_TFStr != NULL ) delete EQ_TFStr;
//	if( EQ_IFStr != NULL ) delete EQ_IFStr;
////	if( LD_TFStr != NULL ) delete LD_TFStr;
////	if( LD_IFStr != NULL ) delete LD_IFStr;
//
//	EQ_TFStr = NULL;
//	EQ_IFStr = NULL;
////	LD_TFStr = NULL;
////	LD_IFStr = NULL;

}
//---------------------------------------------------------------------------

String __fastcall TMCC::MakeVLog(String actionName, String Data1, String Data2)
{
	String ret = "";

	if( actionName == "CEID_16" )
	{
		if( Data1 == "1" )
		{
			Data1 = "LD01_TM01";
			Data2 = "DCTU";
		}
		else
		{
			Data1 = "DCTU";
			Data2 = "LD01_TM01";
        }
		ret = actionName + "=" + "COMPONENT_IN" + "=" + Data1 + "=" + Data2;
	}
	else if( actionName == "CEID_17"  )
	{
		if( Data1 == "1" )
		{
			Data1 = "LD01_TM01";
			Data2 = "DCTU";
		}
		else
		{
			Data1 = "DCTU";
			Data2 = "LD01_TM01";
        }
		ret = actionName + "=" + "COMPONENT_OUT" + "=" + Data1 + "=" + Data2;
	}
	else if( actionName == "CEID_51" || actionName == "CEID_53" || actionName == "CEID_131")
	{
		ret = actionName + "=" + Data1 + "=" + Data2;
	}
	else if( actionName == "CEID_31"  || actionName == "CEID_32"  || actionName == "CEID_33"  ||
			 actionName == "CEID_34"  || actionName == "CEID_35"  || actionName == "CEID_36"  )
	{
		ret = actionName + "=" + Data1 + "=" + Data2;
	}

	//Version 1.0.7 - 2015.03.11 : Tract Out관련 수정
	//MakeLog(2,IndexMccMsg_T[idx_t].LogType , ret);
//	Log("MakeVLog - ret : " + ret);
//	MakeLog(3, "V" , ret);
	return ret;
}
//---------------------------------------------------------------------------
