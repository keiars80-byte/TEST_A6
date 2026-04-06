

/*
	Title : Language Convertor    by Kevin

	사용 법 :

	 - 기본 언어는 영어

	 - Open 되어진 Form 이나 Frame 전체를 변환하고 싶을땐 ConvertAll을 실행한다.
		사용예)
		switch( rgrpSelectLanguage->ItemIndex )
		{
			case 0 : LanguageConvertor->ConvertAll = langEng; break;
			case 1 : LanguageConvertor->ConvertAll = langKor; break;
			case 2 : LanguageConvertor->ConvertAll = langChn; break;
		}

	 - 새로생성하는 각각의  Page는 Show에서 영어에서 현재 사용중인 언어로 변환하는 Code를 삽입한다.
	   : ConvertEachPage를 사용한다.
		 LanguageConvertor->ConvertEachPage[langEng] = this; 를 Formshow의 맨 마지막에 삽입하면 끝.
*/


//---------------------------------------------------------------------------

#ifndef uLanguageConvertorH
#define uLanguageConvertorH
//---------------------------------------------------------------------------
#include <SyncObjs.hpp>

enum E_LangType { langEng = 1, langKor = 2, langChn = 3 };

class TLanguageConvertor
{

private :

	TCriticalSection *ConverLangCR; // Data 보호를 위한 임계영역

	E_LangType mFormerLangType;     // 변환전 Language type 변수
	E_LangType mTargetLangType;     // 변환되길 원하는 Language type 변수

	TStringList* LangData;          // 파일로부터 읽어 드린 Language Data base
	TStringList* LangDataEng;       // 파일로부터 읽어 드린 Language Data base
	TStringList* LangDataKor;       // 파일로부터 읽어 드린 Language Data base
	TStringList* LangDataChn;       // 파일로부터 읽어 드린 Language Data base

	void   OpenFromFile(String FileName);     // 파일로부터 LangData Loading
	int    CheckLangListError();              // Language List Error 검출기 ( 잘못된 List의 Index 반환, 0이 아니면 Error )
	void   MakeLangDataList();                    // Error 검출 완료 후 LangData List에 Data Add

	String GetMsg(E_LangType SourceLangType, String SourceString);          // GetMsg( 변환전 언어 타입, 변환될 언어타입, 변환할 Meassge )

	void   SetConvertLangForm(E_LangType SourceLangType, TForm* SelectForm);    // Convertlang( 변환전 언어 타입, 변환하기 원하는 Form)
	void   SetConvertLangFrame(E_LangType SourceLangType, TFrame* SelectFrame); // Convertlang( 변환전 언어 타입, 변환하기 원하는 Frame)

	void   SetConvertAll(E_LangType Type);


public :

	__fastcall TLanguageConvertor();
	__fastcall ~TLanguageConvertor();


	__property TForm*     ConvertEachPage[E_LangType SourceLangType] = { write = SetConvertLangForm }; // 외부에서 개별 페이지 새로 생성시 접근하기위해( FormShow에서 제일 마지막 줄에 추가하면된다 )
	__property E_LangType ConvertAll                                 = { write = SetConvertAll  };     // 외부에서 전체 열린 페이지 언어 변경위해
	__property String     Msg[E_LangType SourceLangType][String SourceString] = { read = GetMsg };

};
//---------------------------------------------------------------------------
extern TLanguageConvertor* LanguageConvertor;
#endif
