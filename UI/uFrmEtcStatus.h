//---------------------------------------------------------------------------

#ifndef uFrmEtcStatusH
#define uFrmEtcStatusH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
#include "AdvGrid.hpp"
#include "AdvObj.hpp"
#include "BaseGrid.hpp"
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Grids.hpp>
//---------------------------------------------------------------------------
class TfrmEtcStatus : public TForm
{
__published:    // IDE-managed Components
	TTimer *tmrView;
	TPageControl *PageControl2;
	TTabSheet *tabI_7107;
	TAdvStringGrid *advI_7107;
	TTabSheet *tabKM50C_0;
	TAdvStringGrid *advKM50C_0;
	TTabSheet *tabKM50C_1;
	TAdvStringGrid *advKM50C_1;
	TTabSheet *tabGPS;
	TAdvStringGrid *advGPS;
	TTabSheet *tabUPS;
	TAdvStringGrid *advUPS;
	TTabSheet *tabTGW10;
	TAdvStringGrid *advTGW10;
	TTabSheet *tabTotalView;
	TAdvStringGrid *advFDCview;
	TTabSheet *tabTime;
	TAdvStringGrid *advTime;
	TTabSheet *tabION;
	TAdvStringGrid *advION;
	TTabSheet *tabEFU;
	TAdvStringGrid *advEFU;
	TTabSheet *tbTemp;
	TAdvStringGrid *advTemp;
	TTabSheet *tabESD;
	TAdvStringGrid *advESD;
	TTimer *tmrFDCView;
    void __fastcall FormShow(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall tmrViewTimer(TObject *Sender);
	void __fastcall tabTotalViewShow(TObject *Sender);
	void __fastcall tmrFDCViewTimer(TObject *Sender);

private:    // User declarations
	TThreadList* LstFDC;
	TStringList* LstUseFDC;
	TStringList* Lst_L_Range;
	TStringList* Lst_H_Range;

	bool CountState[2000];
	bool First_chk;

	String CountResetTime;
	String ColorMonitoringCount;

	struct _FDCData
	{

		String Number;		// FDC ﹉易卹o
		String ID;			// FDC ID
		String Name;		// FDC Name
		String Value;		// FDC ﹉見
		String LowRange;	// FDC ﹉見AC 易uA＝
		String HighRange;
		String Count;		// FDC 易uA＝ AE﹉u E卦卹o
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

private:    // User declarations
	void __fastcall DisplayUtility();
	void __fastcall DisplayFDC();
	void __fastcall DisplayRunningTime();
	void __fastcall DisplayION();
	void __fastcall DisplayFDCSpecOver();
	void __fastcall ClearFDCCount();

	void __fastcall ReadInfoFDC();
	double ESVMMapData(double Sensor);

public:     // User declarations
	int RowCnt;

public:     // User declarations
	__fastcall TfrmEtcStatus(TComponent* Owner);

	void FDCViewInit();             //Shinbh 20200812	:	[Add]FDCViewer
	void LoadData();
	void LoadUseViewData();
	void ClearFDCData();
	int CheckRowCnt();

	void ESDViewInit();

};
//---------------------------------------------------------------------------
extern PACKAGE TfrmEtcStatus *frmEtcStatus;
//---------------------------------------------------------------------------
#endif
