//---------------------------------------------------------------------------

#ifndef uFrmStageRoughnessH
#define uFrmStageRoughnessH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
//---------------------------------------------------------------------------
class TFrmStageRough : public TForm
{
__published:	// IDE-managed Components
	TAdvStringGrid *adsPositionList;
	TButton *btnRoughCheck;
	TRadioGroup *rgUseHead;
	TGroupBox *GroupBox1;
	TPanel *X;
	TEdit *edtCameraStep;
	TPanel *Panel1;
	TEdit *edtCameraPos;
	TButton *btnSetCameraPosition;
	TButton *btnSetLinearPosition;
	TButton *btnClear;
	TButton *btnSaveList;
	TButton *btnAdd;
	TButton *btnClose;
	TTimer *tmrStageRoughness;
	void __fastcall btnAddClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall btnSetLinearPositionClick(TObject *Sender);
	void __fastcall adsPositionListSelectCell(TObject *Sender, int ACol, int ARow, bool &CanSelect);
	void __fastcall rgUseHeadClick(TObject *Sender);
	void __fastcall btnSaveListClick(TObject *Sender);
	void __fastcall btnRoughCheckClick(TObject *Sender);
	void __fastcall btnClearClick(TObject *Sender);
	void __fastcall btnSetCameraPositionClick(TObject *Sender);
	void __fastcall adsPositionListClickCell(TObject *Sender, int ARow, int ACol);
	void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall tmrStageRoughnessTimer(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);

private:	// User declarations
	int m_iSelectCell;

//	int m_iCameraReady[4];
//	int m_iCameraStep[4];
//
//	String m_sCameraPos;
//	String m_sCameraStep;

	TStringList* m_pListLinear;

	void SetLinearPosition( int iHead );
	void SetCameraPosition( int iHead );

	void InitList();
	void UpdateList(int iHead);

	void LoadInfo(int iHead);
	void SaveInfo(int iHead);
public:		// User declarations
	__fastcall TFrmStageRough(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFrmStageRough *FrmStageRough;
//---------------------------------------------------------------------------
#endif
