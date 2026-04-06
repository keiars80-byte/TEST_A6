//---------------------------------------------------------------------------

#ifndef uFrmFDCListViewerH
#define uFrmFDCListViewerH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <Vcl.Grids.hpp>
//---------------------------------------------------------------------------
//struct _FDCData
//{
//	/// FDC 갯수
//	String  Number;
//	/// FDC ID
//	String ID;
//	/// FDC Name
//	String  Name;
//	/// FDC 값
//	String  Value;
//	/// FDC 값의 범위
//	String  LowRange;
//	String  HighRange;
//	/// FDC 범위 초과 횟수
//	String  Count;
//	/// FDC Viewer Enable
//	String  Enable;
//
//	_FDCData()
//	{
//		Number  	= "";
//		ID			= "";
//		Name		= "";
//		Value		= "";
//		LowRange	= "";
//		HighRange	= "";
//		Count		= "";
//		Enable		= "";
//	};
//};

class TFrmFDCList : public TForm
{
__published:	// IDE-managed Components
	TAdvStringGrid *gridFDCList;
	TButton *btnSave;
	TButton *btnLoad;
	TButton *btnClsoe;
	TLabel *Label1;
	TButton *btnAdd;
	TButton *btnInsert;
	TButton *btnDelete;
	TGroupBox *GroupBox1;
	TEdit *edtColorMonitoringCount;
	TLabel *Label4;
	TLabel *Label3;
	TEdit *edtCountResetTime;
	TLabel *Label2;
	TLabel *Label5;
	TLabel *Label6;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall btnLoadClick(TObject *Sender);
	void __fastcall btnSaveClick(TObject *Sender);
	void __fastcall btnAddClick(TObject *Sender);
	void __fastcall btnInsertClick(TObject *Sender);
	void __fastcall btnDeleteClick(TObject *Sender);
	void __fastcall gridFDCListCheckBoxClick(TObject *Sender, int ACol, int ARow, bool State);
	void __fastcall btnClsoeClick(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);

private:	// User declarations
	int ListCnt;
	bool chk;
	TThreadList* LstFDC;

	struct _FDCData
	{

		String Number;		// FDC 갯수
		String ID;			// FDC ID
		String Name;		// FDC Name
		String Value;		// FDC 값
		String LowRange;	// FDC 값의 범위
		String HighRange;
		String Count;		// FDC 범위 초과 횟수
		String Enable;		// FDC Viewer Enable

		_FDCData()
		{
			Number  	= "";
			ID			= "";
			Name		= "";
			Value		= "";
			LowRange	= "";
			HighRange	= "";
			Count		= "";
			Enable		= "";
		};
	};

private :	// User declarations
	void LoadData();
	void SaveData();
	void LoadViewData();
	void ClearFDCData();
	void SaveResetTime();
	void _fastcall ReadInfo();
	void _fastcall WriteInfo();

public:		// User declarations
	__fastcall TFrmFDCList(TComponent* Owner);

	String CountResetTime;
};
//---------------------------------------------------------------------------
extern PACKAGE TFrmFDCList *FrmFDCList;
//---------------------------------------------------------------------------
#endif
