//---------------------------------------------------------------------------

#ifndef ufrmEcsSimulH
#define ufrmEcsSimulH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
#include "TreeList.hpp"
//---------------------------------------------------------------------------
class TfrmECSSimul : public TForm
{
__published:	// IDE-managed Components
	TTreeList *treeEcsMsg;
	TButton *btnConnect;
	TButton *btnDisconnect;
	TEdit *edtName;
	TLabel *Label2;
	TEdit *edtData1;
	TLabel *Label4;
	TEdit *edtData2;
	TLabel *Label5;
	TButton *btnSend;
	TEdit *edtTime;
	TLabel *Label1;
	TRadioGroup *rgrpEQPStatus;
	TButton *Button1;
	TButton *btnSetAlarm;
	TButton *Button2;
	TEdit *edtAlarmTxt;
	TEdit *edtSetDvPath;
	void __fastcall treeEcsMsgChange(TObject *Sender, TTreeNode *Node);
	void __fastcall btnSendClick(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall btnSetAlarmClick(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);


private:	// User declarations
public:		// User declarations
	__fastcall TfrmECSSimul(TComponent* Owner);

	void ViewInit();


};
//---------------------------------------------------------------------------
extern PACKAGE TfrmECSSimul *frmECSSimul;
//---------------------------------------------------------------------------
#endif
