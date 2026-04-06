//---------------------------------------------------------------------------

#include <vcl.h>
#include <Vcl.Buttons.hpp>
#pragma hdrstop

#include "uLanguageConvertor.h"
#include "ufrmMain.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TLanguageConvertor* LanguageConvertor;
__fastcall TLanguageConvertor::TLanguageConvertor()
{
	ConverLangCR = new TCriticalSection;

	LangData     = new TStringList;
	LangDataEng  = new TStringList;
	LangDataKor  = new TStringList;
	LangDataChn  = new TStringList;

	mFormerLangType = langEng;
	mTargetLangType = langEng;

	OpenFromFile("Language.txt");

	MakeLangDataList();
}
//---------------------------------------------------------------------------

__fastcall TLanguageConvertor::~TLanguageConvertor()
{
	LangData->Clear();
	delete LangData;
	delete LangDataEng;
	delete LangDataKor;
	delete LangDataChn;
	delete ConverLangCR;
}
//---------------------------------------------------------------------------

void TLanguageConvertor::OpenFromFile(String FileName)
{
	String sData = "";
	TStringList* stList;

	String path = ExtractFilePath(Application->ExeName) + "\\Data\\" + FileName;

	if(FileExists(path) == false)
	{
		String tmpStr = FileName + " file not found";
		MessageDlg(tmpStr, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	stList = new TStringList;
	stList->Clear();
	stList->LoadFromFile(path);

	LangData->Clear();

	for(int nRow = 0; nRow < stList->Count; nRow++)
	{
		sData = stList->Strings[nRow];
		if( sData[1] == '[' ) continue;
		LangData->Add(sData);
	}

	delete stList;
}
//---------------------------------------------------------------------------

int TLanguageConvertor::CheckLangListError()
{
	int retIndex = 0;

	String tmpStr = "";

	//------------ 텝으로 연결되어 있는 문장을 분리 -----------------
	TStringList *Recv_Data = new TStringList;
	Sysutils::TSysCharSet tmpSeparators;
	Sysutils::TSysCharSet tmpWhiteSpace;
	//------------------------------------------------------------------

	tmpSeparators << 0x09;    // 0x09 = ,

	for( int i = 0; i < LangData->Count; i++ )
	{
		Recv_Data->Clear();
		tmpStr = LangData->Strings[i];
		ExtractStrings(tmpSeparators, tmpWhiteSpace, tmpStr.c_str(), Recv_Data);

		retIndex = StrToInt(Recv_Data->Strings[0]);

		if( Recv_Data->Count != 4 )
		{
			return retIndex;
		}
	}
	delete Recv_Data;

	return 0;
}
//---------------------------------------------------------------------------

void TLanguageConvertor::MakeLangDataList()
{
	ConverLangCR->Enter();

	try
	{
		String tmpStr = "";
    	String tmpStr1 = "";
    	String tmpStr2 = "";

    	LangDataEng->Clear();
    	LangDataKor->Clear();
    	LangDataChn->Clear();

		//------------ 텝으로 연결되어 있는 문장을 분리 -----------------
    	TStringList *Recv_Data   = new TStringList;
    	Sysutils::TSysCharSet tmpSeparators;
    	Sysutils::TSysCharSet tmpWhiteSpace;
    	//------------------------------------------------------------------

    	tmpSeparators << 0x09;    // 0x09 = ,

    	for( int i = 0; i < LangData->Count; i++ )
		{
    		Recv_Data->Clear();
    		tmpStr = LangData->Strings[i];
    		ExtractStrings(tmpSeparators, tmpWhiteSpace, tmpStr.c_str(), Recv_Data);

			LangDataEng->Add( Recv_Data->Strings[langEng] );
			LangDataKor->Add( Recv_Data->Strings[langKor] );
			LangDataChn->Add( Recv_Data->Strings[langChn] );
    	}
		delete Recv_Data;
	}
	__finally
	{
		ConverLangCR->Leave();
	}
}
//---------------------------------------------------------------------------

String TLanguageConvertor::GetMsg(E_LangType SourceLangType, String SourceString)
{
	ConverLangCR->Enter();

	String retStr = "";
	try
	{
		switch( SourceLangType )
		{
			case langEng :
				for( int i = 0; i < LangDataEng->Count; i++ )
				{
					if( SourceString == LangDataEng->Strings[i] )
					{
						switch( mTargetLangType )
						{
							case langEng : retStr = LangDataEng->Strings[i]; break;
							case langKor : retStr = LangDataKor->Strings[i]; break;
							case langChn : retStr = LangDataChn->Strings[i]; break;
						}
						break;
					}
				}
			break;

			case langKor :
				for( int i = 0; i < LangDataKor->Count; i++ )
				{
					if( SourceString == LangDataKor->Strings[i] )
					{
						switch( mTargetLangType )
						{
							case langEng : retStr = LangDataEng->Strings[i]; break;
							case langKor : retStr = LangDataKor->Strings[i]; break;
							case langChn : retStr = LangDataChn->Strings[i]; break;
						}
						break;
					}
				}
			break;

			case langChn :
				for( int i = 0; i < LangDataChn->Count; i++ )
				{
					if( SourceString == LangDataChn->Strings[i] )
					{
						switch( mTargetLangType )
						{
							case langEng : retStr = LangDataEng->Strings[i]; break;
							case langKor : retStr = LangDataKor->Strings[i]; break;
							case langChn : retStr = LangDataChn->Strings[i]; break;
						}
						break;
					}
				}
			break;
		}
		return retStr;
	}
	__finally
	{
		ConverLangCR->Leave();
	}

	return retStr;
}
//---------------------------------------------------------------------------

void TLanguageConvertor::SetConvertLangForm(E_LangType SourceLangType, TForm* SelectForm)
{
	TClass Class;
	TList* CompList = new TList;
	String tmpStr  = "";
	String tmpStr1 = "";
	String tmpStr2 = "";

	String tmpClassName = "";

	for( int i = 0; i < SelectForm->ComponentCount; i++ )
	{
		CompList->Add((void*)SelectForm->Components[i]);
	}

	for( int i = 0; i < CompList->Count; i++ )
	{
		TComponent *TmpComp;
		TmpComp = (TComponent*) CompList->Items[i];
		Class = TmpComp->ClassType();
		tmpClassName = Class->ClassName();

		if( tmpClassName == "TPanel" )
		{
			TPanel *Tmp;
			Tmp = dynamic_cast<TPanel *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TSpeedButton" )
		{
			TSpeedButton *Tmp;
			Tmp = dynamic_cast<TSpeedButton *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TButton" )
		{
			TButton *Tmp;
			Tmp = dynamic_cast<TButton *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TBitBtn" )
		{
			TBitBtn *Tmp;
			Tmp = dynamic_cast<TBitBtn *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TLabel" )
		{
			TLabel *Tmp;
			Tmp = dynamic_cast<TLabel *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TMenuItem" )
		{
			TMenuItem *Tmp;
			Tmp = dynamic_cast<TMenuItem *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr1 = "";
				tmpStr2 = Tmp->Caption.SubString(1,1);

				if( tmpStr2 == '&' )
				{
					tmpStr1 = Tmp->Caption.SubString(2,Tmp->Caption.Length());
				}
				else
				{
					tmpStr1 = Tmp->Caption;
				}

				tmpStr = GetMsg( SourceLangType, tmpStr1 );

				if( tmpStr != "" ) Tmp->Caption = "&" + tmpStr;
			}
		}
		else
		{
			Class = Class->ClassParent();

			if( Class->ClassName() == "TForm" )
			{
				TForm *TmpForm;
				TmpForm = (TForm*) TmpComp;
				SetConvertLangForm(SourceLangType, TmpForm);   // 재귀호출 과정
			}
			else if( Class->ClassName() == "TFrame" )
			{
				TFrame *TmpFrame;
				TmpFrame = (TFrame*) TmpComp;
				SetConvertLangFrame(SourceLangType, TmpFrame);  // 재귀호출 과정
			}
		}
	}

	delete CompList;
}
//---------------------------------------------------------------------------

void TLanguageConvertor::SetConvertLangFrame(E_LangType SourceLangType, TFrame* SelectFrame)
{
	TClass Class;
	TList* CompList = new TList;
	String tmpStr = "";
	String tmpStr1 = "";
	String tmpStr2 = "";
	String tmpClassName = "";

	for( int i = 0; i < SelectFrame->ComponentCount; i++ )
	{
		CompList->Add((void*)SelectFrame->Components[i]);
	}

	for( int i = 0; i < CompList->Count; i++ )
	{
		TComponent *TmpComp;
		TmpComp = (TComponent*) CompList->Items[i];
		Class = TmpComp->ClassType();
		tmpClassName = Class->ClassName();

		if( tmpClassName == "TPanel" )
		{
			TPanel *Tmp;
			Tmp = dynamic_cast<TPanel *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TSpeedButton" )
		{
			TSpeedButton *Tmp;
			Tmp = dynamic_cast<TSpeedButton *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TButton" )
		{
			TButton *Tmp;
			Tmp = dynamic_cast<TButton *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TBitBtn" )
		{
			TBitBtn *Tmp;
			Tmp = dynamic_cast<TBitBtn *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TLabel" )
		{
			TLabel *Tmp;
			Tmp = dynamic_cast<TLabel *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr = GetMsg(SourceLangType,  Tmp->Caption);
				if( tmpStr != "" ) Tmp->Caption = tmpStr;
			}
		}
		else if( tmpClassName == "TMenuItem" )
		{
			TMenuItem *Tmp;
			Tmp = dynamic_cast<TMenuItem *>(TmpComp);
			if( Tmp->Caption != "" )
			{
				tmpStr1 = "";
				tmpStr2 = Tmp->Caption.SubString(1,1);

				if( tmpStr2 == '&' )
				{
					tmpStr1 = Tmp->Caption.SubString(2,Tmp->Caption.Length());
				}
				else
				{
					tmpStr1 = Tmp->Caption;
				}

				tmpStr = GetMsg( SourceLangType, tmpStr1 );

				if( tmpStr != "" ) Tmp->Caption = "&" + tmpStr;
			}
		}
		else
		{
			Class = Class->ClassParent();

			if( Class->ClassName() == "TForm" )
			{
				TForm *TmpForm;
				TmpForm = (TForm*) TmpComp;
				SetConvertLangForm(SourceLangType, TmpForm);   // 재귀호출 과정
			}
			else if( Class->ClassName() == "TFrame" )
			{
				TFrame *TmpFrame;
				TmpFrame = (TFrame*) TmpComp;
				SetConvertLangFrame(SourceLangType, TmpFrame);  // 재귀호출 과정
			}
		}
	}

	delete CompList;
}
//---------------------------------------------------------------------------

void TLanguageConvertor::SetConvertAll(E_LangType Type)
{
	if( mFormerLangType == Type ) return;          // 이전 Type과 같으면 Return

	String tmpStr = "";
	int    CheckError = CheckLangListError();
	if( CheckError != 0 )
	{
		tmpStr = "Language Convertor List Error \n\n\rPlease check a below item.\n\n";
		tmpStr = tmpStr + "Index number : " + IntToStr(CheckError);
		MessageDlg(tmpStr, mtWarning, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	MakeLangDataList();

	mTargetLangType = Type;                        // Target Language 타입 설정

	SetConvertLangForm(mFormerLangType,MainForm);  // Main Form 언어변환( Main Form을 변환하면 Main Form 아래 노드의 Form과 Frame 모두 재귀호출에 의해 변환되어진다.

	mFormerLangType = mTargetLangType;             // 변환하고 이전 타입 변경
}
//---------------------------------------------------------------------------

