//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uFrmRunFlow.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmRunFlow *frmRunFlow;
//---------------------------------------------------------------------------
__fastcall TfrmRunFlow::TfrmRunFlow(TComponent* Owner)
    : TForm(Owner)
{



}
//---------------------------------------------------------------------------



void __fastcall TfrmRunFlow::FormShow(TObject *Sender)
{

//    TPanel      *Main[10];
//    TPanel      *Loading[10];
//    TPanel      *TipCleaning[10];
//    TPanel      *VCR[10];
//    TPanel      *GlassAlign[10];
//    TPanel      *Measure[10];

    for (int i =0 ; i < 10; i++)
    {
        Main[i]         =  NULL;
        Loading[i]      =  NULL;
        TipCleaning[i]  =  NULL;
        VCR[i]          =  NULL;
        GlassAlign[i]   =  NULL;
        Measure[i]      =  NULL;
    }

    Main[0] =  pnlMainLoading;
    Main[1] =  plnMainTipCleaning;
    Main[2] =  plnMainVCR;
    Main[3] =  pnlMainGlassAlign;
    Main[4] =  pnlMainMeasure;


	Measure[0] =  lblMoveToGroup;
	Measure[1] =  lblVisionSearch;
	Measure[2] =  lblMoveToSubSite;
	Measure[3] =  lblContact;
	Measure[4] =  lblMeasure;


	GlassAlign[0] =  pnlAlgMoveToAlign;
	GlassAlign[1] =  pnlAlgVisionSearch;
	GlassAlign[2] =  pnlAlgThetaAlign;
	GlassAlign[3] =  pnlAlgStageRotation;


	Loading[0] =  lbLoadingMoveToLoad;
	Loading[1] =  lbLoadingLiftUp;
	Loading[2] =  lbLoadingGlassInOut;
	Loading[3] =  lbLoadingLiftDown;
	Loading[4] =  lbLoadingPreAlign;
	Loading[5] =  lbLoadingTestPos;


	TabVisibleAll();

	tmrMonitor->Enabled = true;

}
//---------------------------------------------------------------------------

void __fastcall TfrmRunFlow::tmrMonitorTimer(TObject *Sender)
{

	for (int i = 0; i < 10; i++)
	{
		Status(RunFlow->Main[i].Status              ,Main[i]);
		Status(RunFlow->TipCleaning [i].Status      ,TipCleaning[i]);
		Status(RunFlow->VCR[i].Status               ,VCR[i]);
		Status(RunFlow->GlassAlign[i].Status        ,GlassAlign[i]);

		StatusLbl(RunFlow->Measure[i].Status        ,Measure[i]);
		StatusLbl(RunFlow->Loading[i].Status        ,Loading[i]);

		if (RunFlow->Main[i].Status == flsExecute)
		{
			switch(i)
			{
				case 0:
					if ( tbLoading->TabVisible == false)
					{
						TabVisibleAll();
						tbLoading->TabVisible = true;
					}
					break;
				case 1:
					if ( tbTipCleaning->TabVisible == false)
					{
						TabVisibleAll();
						tbTipCleaning->TabVisible = true;
					}

					break;
				case 2:
					if ( tbVCR->TabVisible == false)
					{
						TabVisibleAll();
						tbVCR->TabVisible = true;
					}
					break;
				case 3:
					if ( tbGlassAlign->TabVisible == false)
					{
						TabVisibleAll();
						tbGlassAlign->TabVisible = true;
					}

					break;
				case 4:
					if ( tbMeasure->TabVisible == false)
					{
						TabVisibleAll();
						tbMeasure->TabVisible = true;
					}
					break;
				default :
					TabVisibleAll();
					break;
			}
		}


////
//        if (RunFlow->Main[i].Status == flsExecute )
//        {
//            TPanel *pnl = Main[i].Panel;
//
//            if (pnl->Tag == 1)
//            {
//                pnl->Color = clLime;
//                pnl->Tag = 2;
//            }
//           else
//            {
//                pnl->Color = clInactiveBorder;
//                pnl->Tag = 1;
//            }
//            tbLoading->TabVisible = true;
//        }
//        else if (RunFlow->Main[i].Status == flsSkip )
//        {
//            if (pnl->Tag != 3)
//            {
//                pnl->Color = clYellow;
//                pnl->Tag =3;
//            }
//
//        }
//        else if (RunFlow->Main[i].Status == flsNone )
//        {
//            if (pnl->Tag != 0)
//            {
//                pnl->Color = clInactiveBorder;
//                pnl->Tag =0;
//            }
//        }


//        if () {
//
//        }   
    }
}
//---------------------------------------------------------------------------




void TfrmRunFlow::Status(int Status, TPanel *Pnl)
{
    TPanel *pnl = Pnl;

    if (Pnl == NULL) return;

    if (Status == flsExecute )
    {
          if (pnl->Color == clLime)
          {
                pnl->Color = clInactiveBorder;
          }
          else
          {
                pnl->Color = clLime;
          }
          
//        if (pnl->Tag != 1)
//        {
//            pnl->Color = clLime;
//            pnl->Tag = 1;
//        }
//        else if (pnl->Tag == 1)
//        {
//            pnl->Color = clInactiveBorder;
//            pnl->Tag = 3;
//        }

    }
    else if (Status == flsSkip )
    {
//        if (pnl->Tag != 3)
		{
			pnl->Color = clYellow;
			pnl->Tag =3;
		}

	}
	else if (Status == flsNone )
	{
//      if (pnl->Tag != 0)
		{
			pnl->Color = clInactiveBorder;
			pnl->Tag =0;
		}
	}
	else if (Status == flsFinished )
	{
//		if (pnl->Tag != 0)
		{
            pnl->Color = clLime;
			pnl->Tag =0;
		}
	}

}




void TfrmRunFlow::TabVisibleAll()
{
    for (int i = 0; i < PageControl1->PageCount; i++)
    {
        TTabSheet *tsh = PageControl1->Pages[i];
        tsh->TabVisible = false;
    }
}

void TfrmRunFlow::StatusLbl(int Status, TLabel *lbl)
{

	if (lbl == NULL) return;

    if (Status == flsExecute )
    {
		  if (lbl->Font->Color == clLime)
          {
				lbl->Font->Color = clWhite;
          }
          else
		  {
				lbl->Font->Color = clLime;
          }
          
//        if (pnl->Tag != 1)
//        {
//            pnl->Color = clLime;
//            pnl->Tag = 1;
//        }
//        else if (pnl->Tag == 1)
//        {
//            pnl->Color = clInactiveBorder;
//            pnl->Tag = 3;
//        }

    }
    else if (Status == flsSkip )
    {
//        if (pnl->Tag != 3)
		{
			lbl->Font->Color = clYellow;
			lbl->Tag =3;
		}

	}
	else if (Status == flsNone )
	{
//      if (pnl->Tag != 0)
		{
			lbl->Font->Color = clWhite;
			lbl->Tag =0;
		}
	}
	else if (Status == flsFinished )
	{
//		if (pnl->Tag != 0)
		{
			lbl->Font->Color = clLime;
			lbl->Tag =0;
		}
	}

}


void __fastcall TfrmRunFlow::Button2Click(TObject *Sender)
{
	RunFlow->SetMeasure(1,flsExecute) ;
}
//---------------------------------------------------------------------------

