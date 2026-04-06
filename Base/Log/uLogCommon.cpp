//---------------------------------------------------------------------------

#pragma hdrstop

#include "uLogCommon.h"

TLogObject *LogEqp;
TLogObject *LogVision;
TLogObject *LogTester;
TLogObject *LogCIM;
TLogObject *LogUI;
TLogObject *LogException;
TLogObject *LogTime;
TLogObject *LogAll;
TLogObject *LogMCC;

TLogObject *LogESD;

//---------------------------------------------------------------------------

TLogCommon* LogCommon;

#pragma package(smart_init)

__fastcall TLogCommon::TLogCommon()
{
	LogEqp       = NULL;
	LogVision    = NULL;
	LogTester    = NULL;
	LogCIM       = NULL;
	LogUI        = NULL;
	LogException = NULL;
	LogTime		 = NULL;
	LogAll       = NULL;
	LogMCC	     = NULL;

	LogESD       = NULL;

	LogEqp = new TLogObject(false);
	LogEqp->FileName     = "EQP.log";
	LogEqp->ViewMaxLines = 100;
	LogEqp->ViewEnable   = false;
	LogEqp->Format       = "YYYYMMDD HH:MM:SS:ZZZ";
	LogEqp->MaxFileSize  = 10;

	LogVision = new TLogObject(false);
	LogVision->FileName     = "Vision.log";
	LogVision->ViewMaxLines = 100;
	LogVision->ViewEnable   = false;
	LogVision->Format       = "YYYYMMDD HH:MM:SS:ZZZ";
	LogVision->MaxFileSize  = 10;

	LogTester = new TLogObject(false);
	LogTester->FileName     = "Tester.log";
	LogTester->ViewMaxLines = 100;
	LogTester->ViewEnable   = false;
	LogTester->Format       = "YYYYMMDD HH:MM:SS:ZZZ";
	LogTester->MaxFileSize  = 10;

	LogCIM = new TLogObject(false);
	LogCIM->FileName          = "CIM.log";
	LogCIM->ViewMaxLines      = 100;
	LogCIM->ViewEnable        = false;
	LogCIM->Format            = "YYYYMMDD HH:MM:SS:ZZZ";
	LogCIM->MaxFileSize       = 10;

	LogUI = new TLogObject(false);
	LogUI->FileName          = "UI.log";
	LogUI->ViewMaxLines      = 100;
	LogUI->ViewEnable        = false;
	LogUI->Format            = "YYYYMMDD HH:MM:SS:ZZZ";
	LogUI->MaxFileSize       = 10;

	LogException = new TLogObject(false);
	LogException->FileName     = "Exception.log";
	LogException->ViewMaxLines = 100;
	LogException->ViewEnable   = false;
	LogException->Format       = "YYYYMMDD HH:MM:SS:ZZZ";
	LogException->MaxFileSize  = 10;

	LogTime = new TLogObject(false);
	LogTime->FileName     = "Time.log";
	LogTime->ViewMaxLines = 100;
	LogTime->ViewEnable   = false;
	LogTime->Format       = "YYYYMMDD HH:MM:SS:ZZZ";
	LogTime->MaxFileSize  = 10;

	LogAll = new TLogObject(false);
	LogAll->FileName     = "AllLog.log";
	LogAll->ViewMaxLines = 100;
	LogAll->ViewEnable   = false;
	LogAll->Format       = "YYYYMMDD HH:MM:SS:ZZZ";
	LogAll->MaxFileSize  = 10;


	LogMCC = new TLogObject(false);
	LogMCC->FileName     = "MCC.log";
	LogMCC->ViewMaxLines = 100;
	LogMCC->ViewEnable   = false;
	LogMCC->Format       = "";
	LogMCC->MaxFileSize  = 10;

	LogESD = new TLogObject(false);
	LogESD->FileName     = "ESD.log";
	LogESD->ViewMaxLines = 100;
	LogESD->ViewEnable   = false;
	LogESD->Format       = "YYYYMMDD HH:MM:SS:ZZZ";
	LogESD->MaxFileSize  = 10;

	LogEqp->Forward       = LogAll;
	LogVision->Forward    = LogAll;
	LogTester->Forward    = LogAll;
	LogCIM->Forward       = LogAll;
	LogUI->Forward        = LogAll;
	LogTime->Forward      = LogAll;
	LogException->Forward = LogAll;
}
//---------------------------------------------------------------------------

__fastcall TLogCommon::~TLogCommon()
{
	if( LogEqp       ) delete LogEqp;
	if( LogVision    ) delete LogVision;
	if( LogTester    ) delete LogTester;
	if( LogCIM       ) delete LogCIM;
	if( LogUI        ) delete LogUI;
	if( LogException ) delete LogException;
	if( LogTime      ) delete LogTime;
	if( LogAll       ) delete LogAll;
	if( LogMCC       ) delete LogMCC;

	if( LogESD       ) delete LogESD;

	LogEqp       = NULL;
	LogVision    = NULL;
	LogTester    = NULL;
	LogCIM       = NULL;
	LogUI        = NULL;
	LogException = NULL;
	LogTime		 = NULL;
	LogAll       = NULL;
	LogMCC	 	 = NULL;

	LogESD		 = NULL;
}
//---------------------------------------------------------------------------
