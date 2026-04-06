//---------------------------------------------------------------------------

#ifndef uFrmIOControlH
#define uFrmIOControlH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>

#include "uIOList.h"
//---------------------------------------------------------------------------
class TFrmIOControl : public TForm
{
__published:	// IDE-managed Components
	TPanel *pnlTopMenu;
	TPanel *pnlIOBoardBack;
	TSpeedButton *sbtnSave;
	TSpeedButton *sbtnLoad;
	TSpeedButton *sbtnAdd;
	TSpeedButton *sbtnRemove;
	TSpeedButton *sbtnConfig;
	TSpeedButton *sbtnIOReset;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall FormMouseWheelDown(TObject *Sender, TShiftState Shift, TPoint &MousePos,
          bool &Handled);
	void __fastcall FormMouseWheelUp(TObject *Sender, TShiftState Shift, TPoint &MousePos,
          bool &Handled);
	void __fastcall sbtnAddClick(TObject *Sender);
	void __fastcall sbtnRemoveClick(TObject *Sender);
	void __fastcall sbtnLoadClick(TObject *Sender);
	void __fastcall sbtnSaveClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall sbtnScanAll(TObject *Sender);
	void __fastcall sbtnIOResetClick(TObject *Sender);

private:	// User declarations
	int BoardCount;
	bool ListOpen;
	int  FMaxShow;
	TStringList* LstIO;


private:	// User declarations
	void LoadData();
	void ClearData();
	void SaveData();
	void DisplaySlaveBoard();

	bool ExistBoard(int BoardNo);


public:		// User declarations
	__fastcall TFrmIOControl(TComponent* Owner);

	void AddBoard(int BoardNo, _IOBoardType Type);
	void RemoveBoard(int BoardNo);

	__property int MaxShow = { write = FMaxShow };


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmIOControl *FrmIOControl;
//---------------------------------------------------------------------------
#endif
