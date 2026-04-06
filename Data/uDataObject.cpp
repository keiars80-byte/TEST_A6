//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uDataObject.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

__fastcall TDataObject::TDataObject(String path, String filename)
{
	mFileName = filename;
	mPath = path + mFileName;

	if( FileExists(mPath) == false )
	{
		MessageDlg( mFileName + " file not found." , mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	mIniFile = new TIniFile(Path);
	CSection = new TCriticalSection;
}
//---------------------------------------------------------------------------
__fastcall TDataObject::~TDataObject()
{
	if( mIniFile ) delete mIniFile;
	if( CSection ) delete CSection;
}
//---------------------------------------------------------------------------

float TDataObject::GetData(String Section, String Ident)
{
	CSection->Enter();
	try
	{
		float ret = mIniFile->ReadFloat( Section , Ident , 0 );
		return ret;
	}
	__finally
	{
		CSection->Leave();
	}

	return 0;
}
//---------------------------------------------------------------------------

void TDataObject::SetData(String Section, String Ident, float Value)
{
	CSection->Enter();
	try
	{
		mIniFile->WriteFloat( Section , Ident , Value );
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

String TDataObject::GetSData(String Section, String Ident)
{
	CSection->Enter();
	try
	{
	    String ret = "";

	    ret = mIniFile->ReadString( Section , Ident , 0 );

		return ret;
	}
	__finally
	{
		CSection->Leave();
	}

	return "";
}
//---------------------------------------------------------------------------

void TDataObject::SetSData(String Section, String Ident, String Value)
{
	CSection->Enter();
	try
	{
		mIniFile->WriteString( Section , Ident , Value );
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------
