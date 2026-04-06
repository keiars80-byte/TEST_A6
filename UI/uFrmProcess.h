//---------------------------------------------------------------------------

#ifndef uFrmProcessH
#define uFrmProcessH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include "uJobDataList.h"
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFrmProcess : public TForm
{
__published:	// IDE-managed Components
	TProgressBar *pbarRunningProcess;
	TLabel *lblRunningProcessName;
	TTimer *tmrView;
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall tmrViewTimer(TObject *Sender);

private:	// User declarations
	_JobData* ProcData;
	String    mProcessName;

	void Start(String sProcessName, _JobData* Data);

public:		// User declarations
	__fastcall TFrmProcess(TComponent* Owner);

};
//---------------------------------------------------------------------------
extern PACKAGE TFrmProcess *FrmProcess;
//---------------------------------------------------------------------------
#endif
