//---------------------------------------------------------------------------

#ifndef ufrmClampSensorH
#define ufrmClampSensorH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Graphics.hpp>
//---------------------------------------------------------------------------
class TfrmClampIOMap : public TForm
{
__published:	// IDE-managed Components
	TImage *Img_ETCStatus;
	TPanel *pnl_VISRLUp;
	TPanel *Panel1;
	TPanel *Panel2;
	TPanel *Panel3;
	TShape *shp_GlassExist3;
	TShape *Shape1;
	TShape *Shape2;
	TShape *Shape3;
	TShape *Shape4;
	TShape *Shape5;
	TShape *Shape6;
	TShape *Shape7;
	TShape *Shape8;
	TShape *Shape9;
	TPanel *Panel4;
	TPanel *Panel5;
	TPanel *Panel6;
	TPanel *Panel7;
	TPanel *Panel8;
	TPanel *Panel9;
	TShape *Shape10;
	TShape *Shape11;
	TShape *Shape12;
	TShape *Shape13;
	TShape *Shape14;
	TPanel *Panel10;
	TPanel *Panel11;
	TPanel *Panel12;
	TPanel *Panel13;
	TPanel *pnlG2;
	TPanel *pnlG2_UP;
	TPanel *pnlG2_DN;
	TPanel *pnlG2_PH;
	TPanel *pnlG2_PL;
	TPanel *pnlG1;
	TPanel *pnlG1_UP;
	TPanel *pnlG1_DN;
	TPanel *pnlG1_PH;
	TPanel *pnlG1_PL;
	TPanel *pnlG3BG;
	TPanel *pnlG3_UP;
	TPanel *pnlG3_DN;
	TPanel *pnlG3_PH;
	TPanel *pnlG3_PL;
	TPanel *pnlA4;
	TPanel *pnlA4_UP;
	TPanel *pnlA4_DN;
	TPanel *pnlA4_PH;
	TPanel *pnlA4_PL;
	TPanel *pnlG4;
	TPanel *pnlG4_UP;
	TPanel *pnlG4_DN;
	TPanel *pnlG4_PH;
	TPanel *pnlG4_PL;
	TPanel *pnlA3;
	TPanel *pnlA3_UP;
	TPanel *pnlA3_DN;
	TPanel *pnlA3_PH;
	TPanel *pnlA3_PL;
	TPanel *pnlA1;
	TPanel *pnlA1_UP;
	TPanel *pnlA1_DN;
	TPanel *pnlA1_PH;
	TPanel *pnlA1_PL;
	TPanel *pnlA2;
	TPanel *pnlA2_UP;
	TPanel *pnlA2_DN;
	TPanel *pnlA2_PH;
	TPanel *pnlA2_PL;
	TPanel *pnlOA3;
	TPanel *pnlOA3_UP;
	TPanel *pnlOA3_DN;
	TPanel *pnlOA3_PH;
	TPanel *pnlOA3_PL;
	TPanel *pnlOA4;
	TPanel *pnlOA4_UP;
	TPanel *pnlOA4_DN;
	TPanel *pnlOA4_PH;
	TPanel *pnlOA4_PL;
	TPanel *pnlOG1;
	TPanel *pnlOG1_UP;
	TPanel *pnlOG1_DN;
	TPanel *pnlOG1_PH;
	TPanel *pnlOG1_PL;
	TPanel *pnlOG2;
	TPanel *pnlOG2_UP;
	TPanel *pnlOG2_DN;
	TPanel *pnlOG2_PH;
	TPanel *pnlOG2_PL;
	TPanel *pnlOA1;
	TPanel *pnlOA1_UP;
	TPanel *pnlOA1_DN;
	TPanel *pnlOA1_PH;
	TPanel *pnlOA1_PL;
	TPanel *pnlOA2;
	TPanel *pnlOA2_UP;
	TPanel *pnlOA2_DN;
	TPanel *pnlOA2_PH;
	TPanel *pnlOA2_PL;
	TTimer *Timer1;
	void __fastcall Timer1Timer(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfrmClampIOMap(TComponent* Owner);

	void SetPnl(String ioname, TPanel* pnl);

	struct S_CLAMP_PARAM
	{
		String ioname;
		TPanel* pnl;
	} ;

	S_CLAMP_PARAM ClampParam[56];
	bool ViewEnabled;
};
//---------------------------------------------------------------------------
extern PACKAGE TfrmClampIOMap *frmClampIOMap;
//---------------------------------------------------------------------------
#endif
