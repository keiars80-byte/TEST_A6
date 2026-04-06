//---------------------------------------------------------------------------

#ifndef uFrmJobControlH
#define uFrmJobControlH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>

#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>

#include "uJobData.h"
//---------------------------------------------------------------------------
class TFrmJobControl : public TForm
{
__published:	// IDE-managed Components
	TSpeedButton *sbtnSetState;
	TSpeedButton *sbtnClose;
	TSpeedButton *sbtnSetSeq;
	TComboBox *cmbJobState;
	TStaticText *StaticText1;
	TLabeledEdit *lbeJobSeq;
	TLabeledEdit *lbeJobName;
	TAdvStringGrid *adsGrid;
	TSpeedButton *sbtnSetVarible;
	void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall sbtnSetStateClick(TObject *Sender);
	void __fastcall sbtnSetSeqClick(TObject *Sender);
	void __fastcall sbtnCloseClick(TObject *Sender);
	void __fastcall sbtnSetVaribleClick(TObject *Sender);


private:	// User declarations
	void IntGrid(String sJobName);

	String FJobName;

	_JobData* FJob;


public:		// User declarations
	__fastcall TFrmJobControl(TComponent* Owner, String JobName);


};
//---------------------------------------------------------------------------
extern PACKAGE TFrmJobControl *FrmJobControl;
//---------------------------------------------------------------------------
#endif
