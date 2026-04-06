//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ufrmClampSensor.h"
#include "uHWEngineObject.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmClampIOMap *frmClampIOMap;
//---------------------------------------------------------------------------
__fastcall TfrmClampIOMap::TfrmClampIOMap(TComponent* Owner)
	: TForm(Owner)
{
	ClampParam[0].ioname = "GUIDE_CLAMP_UP_CHECK_1";
	ClampParam[0].pnl    = pnlG1_UP;

	ClampParam[1].ioname = "GUIDE_CLAMP_DOWN_CHECK_1";
	ClampParam[1].pnl    = pnlG1_DN;

	ClampParam[2].ioname = "GUIDE_CLAMP_PUSH_CHECK_1";
	ClampParam[2].pnl    = pnlG1_PH;

	ClampParam[3].ioname = "GUIDE_CLAMP_PULL_CHECK_1";
	ClampParam[3].pnl    = pnlG1_PL;

	ClampParam[4].ioname = "GUIDE_CLAMP_UP_CHECK_2";
	ClampParam[4].pnl    = pnlG2_UP;

	ClampParam[5].ioname = "GUIDE_CLAMP_DOWN_CHECK_2";
	ClampParam[5].pnl    = pnlG2_DN;

	ClampParam[6].ioname = "GUIDE_CLAMP_PUSH_CHECK_2";
	ClampParam[6].pnl    = pnlG2_PH;

	ClampParam[7].ioname = "GUIDE_CLAMP_PULL_CHECK_2";
	ClampParam[7].pnl    = pnlG2_PL;

	ClampParam[8].ioname = "GUIDE_CLAMP_UP_CHECK_3";
	ClampParam[8].pnl    = pnlG3_UP;

	ClampParam[9].ioname = "GUIDE_CLAMP_DOWN_CHECK_3";
	ClampParam[9].pnl    = pnlG3_DN;

	ClampParam[10].ioname = "GUIDE_CLAMP_PUSH_CHECK_3";
	ClampParam[10].pnl    = pnlG3_PH;

	ClampParam[11].ioname = "GUIDE_CLAMP_PULL_CHECK_3";
	ClampParam[11].pnl    = pnlG3_PL;

	ClampParam[12].ioname = "GUIDE_CLAMP_UP_CHECK_4";
	ClampParam[12].pnl    = pnlG4_UP;

	ClampParam[13].ioname = "GUIDE_CLAMP_DOWN_CHECK_4";
	ClampParam[13].pnl    = pnlG4_DN;

	ClampParam[14].ioname = "GUIDE_CLAMP_PUSH_CHECK_4";
	ClampParam[14].pnl    = pnlG4_PH;

	ClampParam[15].ioname = "GUIDE_CLAMP_PULL_CHECK_4";
	ClampParam[15].pnl    = pnlG4_PL;


	ClampParam[16].ioname = "ALIGN_CLAMP_UP_CHECK_1";
	ClampParam[16].pnl    = pnlA1_UP;

	ClampParam[17].ioname = "ALIGN_CLAMP_DOWN_CHECK_1";
	ClampParam[17].pnl    = pnlA1_DN;

	ClampParam[18].ioname = "ALIGN_CLAMP_PUSH_CHECK_1";
	ClampParam[18].pnl    = pnlA1_PH;

	ClampParam[19].ioname = "ALIGN_CLAMP_PULL_CHECK_1";
	ClampParam[19].pnl    = pnlA1_PL;

	ClampParam[20].ioname = "ALIGN_CLAMP_UP_CHECK_2";
	ClampParam[20].pnl    = pnlA2_UP;

	ClampParam[21].ioname = "ALIGN_CLAMP_DOWN_CHECK_2";
	ClampParam[21].pnl    = pnlA2_DN;

	ClampParam[22].ioname = "ALIGN_CLAMP_PUSH_CHECK_2";
	ClampParam[22].pnl    = pnlA2_PH;

	ClampParam[23].ioname = "ALIGN_CLAMP_PULL_CHECK_2";
	ClampParam[23].pnl    = pnlA2_PL;

	ClampParam[24].ioname = "ALIGN_CLAMP_UP_CHECK_3";
	ClampParam[24].pnl    = pnlA3_UP;

	ClampParam[25].ioname = "ALIGN_CLAMP_DOWN_CHECK_3";
	ClampParam[25].pnl    = pnlA3_DN;

	ClampParam[26].ioname = "ALIGN_CLAMP_PUSH_CHECK_3";
	ClampParam[26].pnl    = pnlA3_PH;

	ClampParam[27].ioname = "ALIGN_CLAMP_PULL_CHECK_3";
	ClampParam[27].pnl    = pnlA3_PL;

	ClampParam[28].ioname = "ALIGN_CLAMP_UP_CHECK_4";
	ClampParam[28].pnl    = pnlA4_UP;

	ClampParam[29].ioname = "ALIGN_CLAMP_DOWN_CHECK_4";
	ClampParam[29].pnl    = pnlA4_DN;

	ClampParam[30].ioname = "ALIGN_CLAMP_PUSH_CHECK_4";
	ClampParam[30].pnl    = pnlA4_PH;

	ClampParam[31].ioname = "ALIGN_CLAMP_PULL_CHECK_4";
	ClampParam[31].pnl    = pnlA4_PL;

	ClampParam[32].ioname = "GUIDE_HALF_CLAMP_UP_CHECK_1";
	ClampParam[32].pnl    = pnlOG1_UP;

	ClampParam[33].ioname = "GUIDE_HALF_CLAMP_DOWN_CHECK_1";
	ClampParam[33].pnl    = pnlOG1_DN;

	ClampParam[34].ioname = "GUIDE_HALF_CLAMP_PUSH_CHECK_1";
	ClampParam[34].pnl    = pnlOG1_PH;

	ClampParam[35].ioname = "GUIDE_HALF_CLAMP_PULL_CHECK_1";
	ClampParam[35].pnl    = pnlOG1_PL;

	ClampParam[36].ioname = "GUIDE_HALF_CLAMP_UP_CHECK_2";
	ClampParam[36].pnl    = pnlOG2_UP;

	ClampParam[37].ioname = "GUIDE_HALF_CLAMP_DOWN_CHECK_2";
	ClampParam[37].pnl    = pnlOG2_DN;

	ClampParam[38].ioname = "GUIDE_HALF_CLAMP_PUSH_CHECK_2";
	ClampParam[38].pnl    = pnlOG2_PH;

	ClampParam[39].ioname = "GUIDE_HALF_CLAMP_PULL_CHECK_2";
	ClampParam[39].pnl    = pnlOG2_PL;

	ClampParam[40].ioname = "ALIGN_HALF_CLAMP_UP_CHECK_1";
	ClampParam[40].pnl    = pnlOA1_UP;

	ClampParam[41].ioname = "ALIGN_HALF_CLAMP_DOWN_CHECK_1";
	ClampParam[41].pnl    = pnlOA1_DN;

	ClampParam[42].ioname = "ALIGN_HALF_CLAMP_PUSH_CHECK_1";
	ClampParam[42].pnl    = pnlOA1_PH;

	ClampParam[43].ioname = "ALIGN_HALF_CLAMP_PULL_CHECK_1";
	ClampParam[43].pnl    = pnlOA1_PL;

	ClampParam[44].ioname = "ALIGN_HALF_CLAMP_UP_CHECK_2";
	ClampParam[44].pnl    = pnlOA2_UP;

	ClampParam[45].ioname = "ALIGN_HALF_CLAMP_DOWN_CHECK_2";
	ClampParam[45].pnl    = pnlOA2_DN;

	ClampParam[46].ioname = "ALIGN_HALF_CLAMP_PUSH_CHECK_2";
	ClampParam[46].pnl    = pnlOA2_PH;

	ClampParam[47].ioname = "ALIGN_HALF_CLAMP_PULL_CHECK_2";
	ClampParam[47].pnl    = pnlOA2_PL;

	ClampParam[48].ioname = "ALIGN_HALF_CLAMP_UP_CHECK_3";
	ClampParam[48].pnl    = pnlOA3_UP;

	ClampParam[49].ioname = "ALIGN_HALF_CLAMP_DOWN_CHECK_3";
	ClampParam[49].pnl    = pnlOA3_DN;

	ClampParam[50].ioname = "ALIGN_HALF_CLAMP_PUSH_CHECK_3";
	ClampParam[50].pnl    = pnlOA3_PH;

	ClampParam[51].ioname = "ALIGN_HALF_CLAMP_PULL_CHECK_3";
	ClampParam[51].pnl    = pnlOA3_PL;

	ClampParam[52].ioname = "ALIGN_HALF_CLAMP_UP_CHECK_4";
	ClampParam[52].pnl    = pnlOA4_UP;

	ClampParam[53].ioname = "ALIGN_HALF_CLAMP_DOWN_CHECK_4";
	ClampParam[53].pnl    = pnlOA4_DN;

	ClampParam[54].ioname = "ALIGN_HALF_CLAMP_PUSH_CHECK_4";
	ClampParam[54].pnl    = pnlOA4_PH;

	ClampParam[55].ioname = "ALIGN_HALF_CLAMP_PULL_CHECK_4";
	ClampParam[55].pnl    = pnlOA4_PL;
}
//---------------------------------------------------------------------------


void TfrmClampIOMap::SetPnl(String ioname, TPanel* pnl)
{
	bool chk = HWEngine->OnOff[ioname];

	if( chk == true ) pnl->Color = clRed;
	else			  pnl->Color = clLime;
}
void __fastcall TfrmClampIOMap::Timer1Timer(TObject *Sender)
{
	for(int i = 0; i < 56; i++)
	{
        SetPnl(ClampParam[i].ioname, ClampParam[i].pnl);
    }
}
//---------------------------------------------------------------------------

