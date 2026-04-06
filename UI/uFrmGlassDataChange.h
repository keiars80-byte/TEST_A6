//---------------------------------------------------------------------------

#ifndef uFrmGlassDataChangeH
#define uFrmGlassDataChangeH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <Vcl.Grids.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmGlassDataChange : public TForm
{
__published:	// IDE-managed Components
	TAdvStringGrid *adsGlassData;
	TPanel *Panel1;
	TButton *btnClose;
	TButton *btnLoad;
	TButton *btnSave;
	void __fastcall btnCloseClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall btnLoadClick(TObject *Sender);
	void __fastcall btnSaveClick(TObject *Sender);


private:	// User declarations
	void LoadData();
	void SaveData();


public:		// User declarations
	__fastcall TFrmGlassDataChange(TComponent* Owner);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmGlassDataChange *FrmGlassDataChange;
//---------------------------------------------------------------------------
#endif
