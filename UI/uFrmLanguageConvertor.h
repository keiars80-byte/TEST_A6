//---------------------------------------------------------------------------

#ifndef uFrmLanguageConvertorH
#define uFrmLanguageConvertorH
//---------------------------------------------------------------------------
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
//---------------------------------------------------------------------------
class TfrmLanguageConvertor : public TForm
{
__published:	// IDE-managed Components
	TPanel *Panel2;
	TSpeedButton *btnLoadData;
	TSpeedButton *btnSaveData;
	TSpeedButton *btnClose;
	TPanel *Panel1;
	TAdvStringGrid *adsLangItem;
	TSpeedButton *sbtnDelete;
	TSpeedButton *sbtnInsert;
	TSpeedButton *sbtnAdd;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall sbtnDeleteClick(TObject *Sender);
	void __fastcall sbtnAddClick(TObject *Sender);
	void __fastcall sbtnInsertClick(TObject *Sender);
	void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall btnLoadDataClick(TObject *Sender);
	void __fastcall btnSaveDataClick(TObject *Sender);


private:

	String mFileName;                     // List 파일이름 변수

	TStringList* LangData;                // 파일로부터 읽어 드린 Language Data base


private:	// User declarations

	void InitGrid(); // Grid 초기화

	void AddItem();    // Item 추가
	void InsertItem(); // Item 삽입
	void DeleteItem(); // Item 삭제

	void LoadFromFile(String Path); // 파일로부터 List 로딩
	void SaveToFile(String Path);   // 리스트내용 파일에 저장

	int    CheckLangListError();          // Language List Error 검출기 ( 잘못된 List의 Index 반환, 0이 아니면 Error )
	void   DisplayLangDataList();   // List내용 Grid에 Display


public:		// User declarations
	__fastcall TfrmLanguageConvertor(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmLanguageConvertor *frmLanguageConvertor;
//---------------------------------------------------------------------------
#endif
