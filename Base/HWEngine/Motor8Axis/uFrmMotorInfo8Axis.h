//---------------------------------------------------------------------------

#ifndef uFrmMotorInfo8AxisH
#define uFrmMotorInfo8AxisH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
#include "AdvUtil.hpp"
//---------------------------------------------------------------------------
class TFrmMotorInfo8Axis : public TForm
{
__published:	// IDE-managed Components
	TAdvStringGrid *adsMotorInfo;
	TPanel *pnlTopMenu;
	TSpeedButton *sbtnLoad;
	TSpeedButton *sbtnAdd;
	TSpeedButton *sbtnSave;
	TSpeedButton *sbtnInsert;
	TSpeedButton *sbtnDelete;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall sbtnLoadClick(TObject *Sender);
	void __fastcall sbtnSaveClick(TObject *Sender);
	void __fastcall adsMotorInfoGetEditorType(TObject *Sender, int ACol, int ARow, TEditorType &AEditor);
	void __fastcall adsMotorInfoKeyPress(TObject *Sender, System::WideChar &Key);
	void __fastcall sbtnAddClick(TObject *Sender);
	void __fastcall sbtnInsertClick(TObject *Sender);
	void __fastcall sbtnDeleteClick(TObject *Sender);

private:	// User declarations
	TStringList* stList;
	TStringList* SubList;

	void InitGrid();
	void LoadData();
	void SaveData();

	String ValidDataCheck(int ColNo, int RowNo, String sData);

	void ValidKeyCheck(System::WideChar &Key);

public:		// User declarations
	__fastcall TFrmMotorInfo8Axis(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFrmMotorInfo8Axis *FrmMotorInfo8Axis;
//---------------------------------------------------------------------------
#endif
