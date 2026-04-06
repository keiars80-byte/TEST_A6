//---------------------------------------------------------------------------

#include <vcl.h>

#pragma hdrstop

#include "uFrmEtcStatus.h"

#include <memory>         // INI Files
#include <IniFiles.hpp>
#include "uI7107Comm.h"
#include "uKM50_CComm.h"
#include "uTGW10Comm.h"		// JJangse 2018.07.12 : TGW Add
#include "uCommAccura.h"	// JJangse 2018.07.12 : Accura - Utility Add

#include "uCommPA10041.h"	// Shinsw 2024.05.21 : ESD add.

#include "uLanguageConvertor.h"
#include "uCommon.h"
#include "uLogCommon.h"
#include "uIONComm.h"
#include "clsDevVSC108E.h"
#include "uFrmFDCListViewer.h"
#include "uEFUComm.h"
#include "uHCComm.h"
#include "uHWEngineObject.h"
#include "dm_FDC.h"
#include "clsESVMMng.h"

// Kevin add : Language convertor
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "AdvGrid"
#pragma link "AdvObj"
#pragma link "BaseGrid"
#pragma resource "*.dfm"
TfrmEtcStatus *frmEtcStatus;
//---------------------------------------------------------------------------

__fastcall TfrmEtcStatus::TfrmEtcStatus(TComponent* Owner)
    : TForm(Owner)
{
	LstFDC = NULL;
	LstFDC = new TThreadList;
	LstUseFDC = new TStringList;
	Lst_L_Range = new TStringList;
	Lst_H_Range = new TStringList;

	ReadInfoFDC();
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::FormShow(TObject *Sender)
{
	// Kevin add : Language convertor
	LanguageConvertor->ConvertEachPage[langEng] = this;

	FDCViewInit();       //Shinbh 20200812	:	[Add]FDCViewer

	advTime->RowCount    = 15;
	advTime->ColCount    = 5;
	advTime->ColWidths[1] = 50;
	advTime->ColWidths[2] = 50;
	advTime->ColWidths[3] = 50;
	advTime->ColWidths[4] = 50;
	advTime->Cells[0][0] = "Pre Align";
	advTime->Cells[1][0] = "Up";
	advTime->Cells[2][0] = "Down";
	advTime->Cells[3][0] = "Push";
	advTime->Cells[4][0] = "Pull";
	advTime->Cells[0][1] = "GUIDE_1";
	advTime->Cells[0][2] = "GUIDE_2";
	advTime->Cells[0][3] = "GUIDE_3";
	advTime->Cells[0][4] = "GUIDE_4";
	advTime->Cells[0][5] = "ALIGN_1";
	advTime->Cells[0][6] = "ALIGN_2";
	advTime->Cells[0][7] = "ALIGN_3";
	advTime->Cells[0][8] = "ALIGN_4";
	advTime->Cells[0][9] = "LIFT PIN";
	advTime->Cells[0][10] = "M2->Up";
	advTime->Cells[0][11] = "M1->M2";
	advTime->Cells[0][12] = "DOWN->M1";
	advTime->Cells[0][13] = "LIFT_UP";
	advTime->Cells[0][14] = "LIFT_DOWN";
	advTime->CellProperties[1][9]->BrushColor = clBtnFace;
	advTime->CellProperties[2][9]->BrushColor = clBtnFace;
	advTime->CellProperties[3][9]->BrushColor = clBtnFace;
	advTime->CellProperties[4][9]->BrushColor = clBtnFace;

	advI_7107->Cells[0][ 0] = "ITEMS" ;
	advI_7107->Cells[1][ 0] = "VALUE" ;
//	advI_7107->Cells[2][ 0] = "UNIT" ;
	advI_7107->RowCount     = I7107Comm[0]->iQty+1;
	for(int i = 0; i < I7107Comm[0]->iQty; i++)
	{
		advI_7107->Cells[0][i+1] = I7107Comm[0]->s_7107[i].sName + "[" + I7107Comm[0]->s_7107[i].sOutUnit + "]";
	}

//	advKM50C_0->Cells[0][ 0] = "ITEMS" 	;
//	advKM50C_0->Cells[1][ 0] = "VALUE" 	;
//	advKM50C_0->RowCount     = KM50_CComm[0]->iQty+1;
//	for(int i=0;i<KM50_CComm[0]->iQty;i++)
//	{
//		advKM50C_0->Cells[0][i+1] = KM50_CComm[0]->s_KM50_C[i].sName + "[" + KM50_CComm[0]->s_KM50_C[i].sOutUnit + "]";
//	}
//
//	advKM50C_1->Cells[0][ 0] = "ITEMS" 	;
//	advKM50C_1->Cells[1][ 0] = "VALUE" 	;
//	advKM50C_1->RowCount     = KM50_CComm[1]->iQty+1;
//	for(int i=0;i<KM50_CComm[1]->iQty;i++)
//	{
//		advKM50C_1->Cells[0][i+1] = KM50_CComm[1]->s_KM50_C[i].sName + "[" + KM50_CComm[1]->s_KM50_C[i].sOutUnit + "]";
//	}

	// JJangse 2018.07.12 : TGW Add
//	if( MAX_TGW10 > 0 )
//	{
//		advTGW10->Cells[0][ 0] = "ITEMS" 	;
//		advTGW10->Cells[1][ 0] = "VALUE" 	;
//		advTGW10->RowCount     = MAX_TGW10+1;
//		advTGW10->Cells[0][1]  = "CDA1.F";
//		advTGW10->Cells[0][2]  = "CDA2.F";
//		advTGW10->Cells[0][3]  = "CDA3.F";
//		advTGW10->Cells[0][4]  = "CDA4.F";
//
//		advTGW10->Cells[1][1] = "0";
//		advTGW10->Cells[1][2] = "0";
//		advTGW10->Cells[1][3] = "0";
//		advTGW10->Cells[1][4] = "0";
//	}
	//-----------------------------------------

//	// JJangse 2018.07.13 : AZBIL == MCF Comunication
//	advMCF->Cells[0][ 0] = "ITEMS" 	;
//	advMCF->Cells[1][ 0] = "VALUE" 	;
//	advMCF->RowCount     = 6;
//	for(int i=0; i<advMCF->RowCount; i++)
//	{
//		advMCF->Cells[0][i+1] = MCFComm[i]->s_MCF[0].sName;
//		advMCF->Cells[1][i+1] = "";
//	}
//	//------------------------------------------------
//
	// JJangse 2018.07.12 : Accura - Utility Add
//	advGPS->Cells[0][ 0] = "ITEMS" 	;
//	advGPS->Cells[1][ 0] = "VALUE" 	;
//	advGPS->RowCount     = 16;
//	advGPS->RowCount     = 14;

//	advUPS->Cells[0][ 0] = "ITEMS" 	;
//	advUPS->Cells[1][ 0] = "VALUE" 	;
//	advUPS->RowCount     = 8;
//	advUPS->RowCount     = 7;

//	for( int i=0;i<15;i++)
//	for( int i=0;i<13;i++)
//	{
//		advGPS->Cells[0][i+1] = CommAccura->GetUtilNameGPS(i);
//	}
//	for( int i=0;i<7;i++)
//	for( int i=0;i<6;i++)
//	{
//		advUPS->Cells[0][i+1] = CommAccura->GetUtilNameUPS(i);
//	}
	//----------------------------------------------
//
//	// JJangse 2018.07.13 : EFU Comunication
	advEFU->Cells[0][0] = "ITEMS";
	advEFU->Cells[1][0] = "VALUE";
	advEFU->RowCount     = EFUCOMM->MAX_EFU_COUNT + 1;
	for( int i=0;i<advEFU->RowCount;i++)
	{
		advEFU->Cells[0][i+1] = "EFU_"+IntToStr(i+1);
	}
//----------------------------------------------

	//Shinbh	20200908	:	[add] Box Temp
	advTemp->Cells[0][0] = "ITEMS";
	advTemp->Cells[1][0] = "VALUE";
	advTemp->RowCount    = 2;
	advTemp->Cells[0][1] = "Temperature['C]";

//	//----------------------------------------------
//
//	// JJangse 2018.07.13 : Temperature, Humidity Comunication
//	advTempHumi->Cells[0][0] = "ITEMS";
//	advTempHumi->Cells[1][0] = "VALUE";
//	advTempHumi->RowCount    = 3;
//	advTempHumi->Cells[0][1] = "Temperature['C]";
//	advTempHumi->Cells[0][2] = "Humidity[%RH]";
//	//----------------------------------------------
//
//	// JJangse 2018.10.17 : Energy Display
//	advENERGY->Cells[0][0] = "ITEMS";
//	advENERGY->Cells[1][0] = "VALUE";
//	advENERGY->RowCount = 30;
//	for(int i = 0; i < 30; i++)
//	{
//		advENERGY->Cells[0][i+1] = a_Energy.ItemName[i];
//		advENERGY->Cells[1][i+1] = a_Energy.ItemValue[i];
//    }
//    //----------------------------------------------


	advION->Cells[0][0] = "ITEMS";
	advION->Cells[1][0] = "VALUE";
	advION->RowCount    = IONComm[0]->MAX_UNIT*4*4 + 1;
	//HEEHO : ION TMP
	for( int i = 0; i < IONComm[0]->MAX_UNIT*4*4; i++ )
	{
		advION->Cells[0][(i*4)+1] = "Connect_"  + IntToStr(i+1);
		advION->Cells[0][(i*4)+2] = "OverTime_" + IntToStr(i+1);
		advION->Cells[0][(i*4)+3] = "Alarm_"    + IntToStr(i+1);
		advION->Cells[0][(i*4)+4] = "RunTime_"  + IntToStr(i+1);
	}

	// Shinsw 2024.05.21 : ESD add.
	advESD->Cells[0][0] = "ITEMS";
	advESD->Cells[1][0] = "VALUE";
	advESD->RowCount	= CommPA10041->ESD_Count * 4 + 1;

	advESD->Cells[0][1] = "ESD1_PV [V]";
	advESD->Cells[0][2] = "ESD1_AVG [V]";
	advESD->Cells[0][3] = "ESD1_MIN [V]";
	advESD->Cells[0][4] = "ESD1_MAX [V]";

	advESD->Cells[0][5] = "ESD2_PV [V]";
	advESD->Cells[0][6] = "ESD2_AVG [V]";
	advESD->Cells[0][7] = "ESD2_MIN [V]";
	advESD->Cells[0][8] = "ESD2_MAX [V]";

	tmrView->Enabled = true;
	tmrFDCView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::FormClose(TObject *Sender, TCloseAction &Action)
{
	tmrView->Enabled = false;
	tmrFDCView->Enabled = false;

	if( NULL != LstFDC ){
		delete LstFDC;
		LstFDC = NULL;
	}
	if( NULL != Lst_L_Range ){
		delete Lst_L_Range;
		Lst_L_Range = NULL;
	}
	if( NULL != Lst_H_Range ){
		delete Lst_H_Range;
		Lst_H_Range = NULL;
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::DisplayUtility()
{
	AnsiString fData;

	for( int i = 0; i < I7107Comm[0]->iQty; i++ )
	{
		fData.sprintf("%10.3f",I7107Comm[0]->s_7107[i].fData);

		if(  i != 6 )
		{
			advI_7107->Cells[1][i+1]=fData;
		}
		else
		{
			advI_7107->Cells[1][i+1]=I7107Comm[0]->s_7107[i].fPeak;
		}
	}

	//--------------------------------------------

//	JJangse 2018.07.13 : EFU Comunication
	for( int i = 0; i < EFUCOMM->MAX_EFU_COUNT; i++ )
	{
		float efuValue = StrToFloatDef( EFUCOMM->Get_Value("PV" + IntToStr(i+1)),0.0);
		if( HWEngine->OnOff["EFU_POWER"]  == ioOn
		 && HWEngine->OnOff["EFU_ALARM"]  == ioOff)
		{
			if( efuValue > 10000 ) efuValue = 0;
			advEFU->Cells[1][i+1] = FormatFloat("0.000",efuValue);
		}
		else
		{
			advEFU->Cells[1][i+1] = FormatFloat("0.000",0);
		}

	}

	//----------------------------------------------

	advESD->Cells[1][1] = FormatFloat("0.00",CommPA10041->s_PA10041[0].PV);
	advESD->Cells[1][2] = FormatFloat("0.00",CommPA10041->s_PA10041[0].AVG);
	advESD->Cells[1][3] = FormatFloat("0.00",CommPA10041->s_PA10041[0].MIN);
	advESD->Cells[1][4] = FormatFloat("0.00",CommPA10041->s_PA10041[0].MAX);
	advESD->Cells[1][5] = FormatFloat("0.00",CommPA10041->s_PA10041[1].PV);
	advESD->Cells[1][6] = FormatFloat("0.00",CommPA10041->s_PA10041[1].AVG);
	advESD->Cells[1][7] = FormatFloat("0.00",CommPA10041->s_PA10041[1].MIN);
	advESD->Cells[1][8] = FormatFloat("0.00",CommPA10041->s_PA10041[1].MAX);
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::tmrViewTimer(TObject *Sender)
{
	tmrView->Enabled = false;

	DisplayUtility();
	DisplayRunningTime();
	DisplayION();

	tmrView->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::DisplayFDC()
{
	LoadData();
//	LoadUseViewData();
	advFDCview->RowCount = RowCnt;

	TList *tmpList = LstFDC->LockList() ;

	float Low_Range  = 0;
	float High_Range = 0;
	float Value		 = 0;

	try
	{
		LstUseFDC->Clear();
		Lst_L_Range->Clear();
		Lst_H_Range->Clear();

		for(int i = 0; i< tmpList->Count ; i++)
		{
			_FDCData* tmpFDC = (_FDCData*) tmpList->Items[i];
			if(tmpFDC->Enable == "FALSE") continue;

			LstUseFDC->Add(tmpFDC->Value);
			Lst_L_Range->Add(tmpFDC->LowRange);
			Lst_H_Range->Add(tmpFDC->HighRange);
		}

		for (int i = 0; i < advFDCview->RowCount-1; i++)
		{
			Low_Range  = StrToFloatDef(Lst_L_Range->Strings[i],0);
			High_Range = StrToFloatDef(Lst_H_Range->Strings[i],0);

			if( i == advFDCview->RowCount-2 )
			{
				advFDCview->Cells[3][i+1] = LstUseFDC->Strings[i];
				CountState[i] = false;
			}
			else
			{
				Value	   = StrToFloat(LstUseFDC->Strings[i]);
				advFDCview->Cells[3][i+1] = LstUseFDC->Strings[i];

				// 센서가 한번체크 되면 카운트 + 1
				// 정상상태로 되돌아가고 나서 카운트 가능
				// (센서가 체크되어 있는상태로 계속해서 카운트 증가하는것을 방지)
				if (Low_Range <= Value && Value < High_Range)
				{
					CountState[i] = false;
				}
				else if (( Low_Range > Value || Value >= High_Range ) && CountState[i] == false)
				{
					CountState[i] = true;
					advFDCview->Cells[6][i+1] = StrToInt(advFDCview->Cells[6][i+1]) + 1;
				}
			}
		}
	}
	__finally
	{
		LstFDC->UnlockList();
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::DisplayFDCSpecOver()
{
	for(int i = 0 ; i< advFDCview->RowCount-1 ;i++)
	{
		if	   (advFDCview->Cells[6][i+1]  == 0) 				   	{ advFDCview->RowColor[i+1] = clLime;}
		else if(advFDCview->Cells[6][i+1]  <= ColorMonitoringCount)	{ advFDCview->RowColor[i+1] = clYellow;}
		else												 	   	{ advFDCview->RowColor[i+1] = clRed;}
	}
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::ClearFDCCount()
{
//	if(	FormatDateTime("HH", Now()) == 24)
//	{
//     	for(int i = 0 ; i< advFDCview->RowCount-1 ;i++)
//		{
//			advFDCview->Cells[6][i+1] = 0;
//		}
//	}
}//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::DisplayRunningTime()
{
	for(int i = 0; i < 8 ; i++)
	{
		advTime->Cells[1][i+1] =	s_Running_time.Clamp_Up[i];
		advTime->Cells[2][i+1] =	s_Running_time.Clamp_Down[i];
		advTime->Cells[3][i+1] =	s_Running_time.Clamp_Push[i];
		advTime->Cells[4][i+1] =	s_Running_time.Clamp_Pull[i];
	}

	advTime->Cells[1][10] = s_Running_time.LiftUp_Time[2];     //Lift M1->UP Total
	advTime->Cells[1][11] = s_Running_time.LiftUp_Time[1];     //Lift M1->M2 Total
	advTime->Cells[1][12] = s_Running_time.LiftUp_Time[0];     //Lift DOWN->M1 Total
	advTime->Cells[1][13] =	s_Running_time.LiftUp_Time[3];     //Lift up Total
	advTime->Cells[1][14] = s_Running_time.LiftDown_Time[3];   //Lift Down Total
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::DisplayION()
{
	float fConnect = 0;
	float fOverTime = 0;
	float fAlarm = 0;
	float fRunTime = 0;

	for (int i = 0; i < 12; i++)
	{
		int groupIndex = i / 4;             // 0~3 → 그룹 0, 4~7 → 그룹 1, 8~11 → 그룹 2
		int dataIndex  = (i % 4) + 1;       // 1~4 (문자열에 붙일 인덱스)
		int cellIndex  = (i * 4) + 1;       // 셀 위치

		if (IONComm[groupIndex] == NULL)
        {
            // 예외 로그 또는 무시하고 0으로 설정
			advION->Cells[1][cellIndex + 0] = "0";
            advION->Cells[1][cellIndex + 1] = "0";
            advION->Cells[1][cellIndex + 2] = "0";
            advION->Cells[1][cellIndex + 3] = "0";
            continue;
		}

		try
        {
            AnsiString sConnect  = IONComm[groupIndex]->Get_Value("CONNECT_"  + IntToStr(dataIndex));
            AnsiString sOverTime = IONComm[groupIndex]->Get_Value("OVERTIME_" + IntToStr(dataIndex));
            AnsiString sAlarm    = IONComm[groupIndex]->Get_Value("ALARM_"    + IntToStr(dataIndex));
			AnsiString sRunTime  = IONComm[groupIndex]->Get_Value("RUNTIME_"  + IntToStr(dataIndex));

			// 유효한 문자열인지 확인하고 변환
            fConnect  = (sConnect  != "") ? StrToFloatDef(sConnect, 0) : 0;
            fOverTime = (sOverTime != "") ? StrToFloatDef(sOverTime, 0) : 0;
			fAlarm    = (sAlarm    != "") ? StrToFloatDef(sAlarm, 0) : 0;
            fRunTime  = (sRunTime  != "") ? StrToFloatDef(sRunTime, 0) : 0;
        }
        catch (...)
		{
			LogException->AddLog("[DisplayION] Value Fail. Value Reset 0 CONNECT : "  + FormatFloat("0", fConnect)  + " / " +
																		"OVERTIME : " + FormatFloat("0", fOverTime) + " / " +
																		"ALAMR : "    + FormatFloat("0", fAlarm)    + " / " +
																		"RUNTIME : "  + FormatFloat("0", fRunTime));
			// 변환 실패 시 0으로 초기화
			fConnect = fOverTime = fAlarm = fRunTime = 0;
		}

		// 셀에 값 표시
		advION->Cells[1][cellIndex + 0] = FormatFloat("0", fConnect);
		advION->Cells[1][cellIndex + 1] = FormatFloat("0", fOverTime);
		advION->Cells[1][cellIndex + 2] = FormatFloat("0", fAlarm);
		advION->Cells[1][cellIndex + 3] = FormatFloat("0", fRunTime);
	}

//	fConnect  = StrToFloatDef(IONComm[groupIndex]->Get_Value("CONNECT_"  + IntToStr(dataIndex)), 0);
//	fOverTime = StrToFloatDef(IONComm[groupIndex]->Get_Value("OVERTIME_" + IntToStr(dataIndex)), 0);
//	fAlarm    = StrToFloatDef(IONComm[groupIndex]->Get_Value("ALARM_"    + IntToStr(dataIndex)), 0);
//	fRunTime  = StrToFloatDef(IONComm[groupIndex]->Get_Value("RUNTIME_"  + IntToStr(dataIndex)), 0);
//
//	advION->Cells[1][cellIndex + 0] = FormatFloat("0", fConnect);
//	advION->Cells[1][cellIndex + 1] = FormatFloat("0", fOverTime);
//	advION->Cells[1][cellIndex + 2] = FormatFloat("0", fAlarm);
//	advION->Cells[1][cellIndex + 3] = FormatFloat("0", fRunTime);

//	for(int i = 0; i < 4; i++ )
//	{
//		fConnect  = StrToFloatDef( IONComm[0]->Get_Value("CONNECT_"+IntToStr(i+1)),0);
//		fOverTime = StrToFloatDef( IONComm[0]->Get_Value("OVERTIME_"+IntToStr(i+1)),0);
//		fAlarm 	  = StrToFloatDef( IONComm[0]->Get_Value("ALARM_"+IntToStr(i+1)),0);
//		fRunTime  = StrToFloatDef( IONComm[0]->Get_Value("RUNTIME_"+IntToStr(i+1)),0);
//
//		advION->Cells[1][(i*4)+1] = FormatFloat("0",fConnect);
//		advION->Cells[1][(i*4)+2] = FormatFloat("0",fOverTime);
//		advION->Cells[1][(i*4)+3] = FormatFloat("0",fAlarm);
//		advION->Cells[1][(i*4)+4] = FormatFloat("0",fRunTime);
//	}
//	for(int i = 4; i < 8; i++ )
//	{
//		fConnect  = StrToFloatDef( IONComm[1]->Get_Value("CONNECT_"+IntToStr(i-3)),0);
//		fOverTime = StrToFloatDef( IONComm[1]->Get_Value("OVERTIME_"+IntToStr(i-3)),0);
//		fAlarm 	  = StrToFloatDef( IONComm[1]->Get_Value("ALARM_"+IntToStr(i-3)),0);
//		fRunTime  = StrToFloatDef( IONComm[1]->Get_Value("RUNTIME_"+IntToStr(i-3)),0);
//
//		advION->Cells[1][(i*4)+1] = FormatFloat("0",fConnect);
//		advION->Cells[1][(i*4)+2] = FormatFloat("0",fOverTime);
//		advION->Cells[1][(i*4)+3] = FormatFloat("0",fAlarm);
//		advION->Cells[1][(i*4)+4] = FormatFloat("0",fRunTime);
//	}
//	for(int i = 8; i < 12; i++ )
//	{
//		fConnect  = StrToFloatDef( IONComm[2]->Get_Value("CONNECT_"+IntToStr(i-7)),0);
//		fOverTime = StrToFloatDef( IONComm[2]->Get_Value("OVERTIME_"+IntToStr(i-7)),0);
//		fAlarm 	  = StrToFloatDef( IONComm[2]->Get_Value("ALARM_"+IntToStr(i-7)),0);
//		fRunTime  = StrToFloatDef( IONComm[2]->Get_Value("RUNTIME_"+IntToStr(i-7)),0);
//
//		advION->Cells[1][(i*4)+1] = FormatFloat("0",fConnect);
//		advION->Cells[1][(i*4)+2] = FormatFloat("0",fOverTime);
//		advION->Cells[1][(i*4)+3] = FormatFloat("0",fAlarm);
//		advION->Cells[1][(i*4)+4] = FormatFloat("0",fRunTime);
//	}
}
//---------------------------------------------------------------------------

void TfrmEtcStatus::FDCViewInit()	//Shinbh 20200812	:	[Add]FDCViewer
{
	advFDCview->RowCount = 1;
	First_chk = true;

    advFDCview->ColCount = 7;

	advFDCview->Cells[0][0] = "No";
	advFDCview->Cells[1][0] = "ID";
	advFDCview->Cells[2][0] = "Name";
	advFDCview->Cells[3][0] = "Value";
	advFDCview->Cells[4][0] = "Low";
	advFDCview->Cells[5][0] = "High";
	advFDCview->Cells[6][0] = "Count";

	advFDCview->ColWidths[0] = 30;
	advFDCview->ColWidths[1] = 50;
	advFDCview->ColWidths[2] = 250;
	advFDCview->ColWidths[3] = 70;
	advFDCview->ColWidths[4] = 50;
	advFDCview->ColWidths[5] = 70;
	advFDCview->ColWidths[6] = 50;

	LoadData();
//	LoadUseViewData();
	advFDCview->Refresh();
}
//---------------------------------------------------------------------------

void TfrmEtcStatus::ESDViewInit()	//Shinbh 20200812	:	[Add]FDCViewer
{
	advFDCview->RowCount = 1;
	First_chk = true;

    advFDCview->ColCount = 7;

	advFDCview->Cells[0][0] = "No";
	advFDCview->Cells[1][0] = "ID";
	advFDCview->Cells[2][0] = "Name";
	advFDCview->Cells[3][0] = "Value";
	advFDCview->Cells[4][0] = "Low";
	advFDCview->Cells[5][0] = "High";
	advFDCview->Cells[6][0] = "Count";

	advFDCview->ColWidths[0] = 30;
	advFDCview->ColWidths[1] = 50;
	advFDCview->ColWidths[2] = 250;
	advFDCview->ColWidths[3] = 50;
	advFDCview->ColWidths[4] = 50;
	advFDCview->ColWidths[5] = 50;
	advFDCview->ColWidths[6] = 50;

	LoadData();
//	LoadUseViewData();
	advFDCview->Refresh();
}
//---------------------------------------------------------------------------

void TfrmEtcStatus::LoadData()
{
	ClearFDCData();
	RowCnt = 1;

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "ini\\FDC\\" + "FDCList.lst";

	if( !FileExists(Path) ) return;

	TList *tmpList = LstFDC->LockList();

	TStringList* stList   = NULL;
	TStringList* sSubList = NULL;

    try
	{
		sSubList = new TStringList();
		sSubList->StrictDelimiter = true;
		sSubList->Delimiter = ',';
		sSubList->Clear();

		stList = new TStringList();
		stList->LoadFromFile(Path);

		int ListCnt = 0; //FDC List 개수

		for( int i = 1; i < stList->Count; i++ )
		{
			if( Trim(stList->Strings[i]) == "" ) continue; // Data가 빈공간은 패스 ~

			sSubList->DelimitedText = Trim(stList->Strings[i]);

			_FDCData* tmpFDC = new _FDCData;

			tmpFDC->Number 	= sSubList->Strings[0];
			tmpFDC->ID	   	= sSubList->Strings[1];
			tmpFDC->Name    = sSubList->Strings[2];
			tmpFDC->Value	= sSubList->Strings[3];
			tmpFDC->LowRange= sSubList->Strings[4];
			tmpFDC->HighRange=sSubList->Strings[5];
			tmpFDC->Count	= sSubList->Strings[6];
			tmpFDC->Enable  = sSubList->Strings[7];

			tmpList->Add(tmpFDC);
			ListCnt++;

			if (tmpFDC->Enable == "TRUE")
			{
				RowCnt += 1;
				advFDCview->RowCount += 1;

				if (First_chk == true)
				{
					int nRow = advFDCview->RowCount -1;
					advFDCview->Cells[0][nRow] = tmpFDC->Number;
					advFDCview->Cells[1][nRow] = tmpFDC->ID;
					advFDCview->Cells[2][nRow] = tmpFDC->Name;
					advFDCview->Cells[3][nRow] = tmpFDC->Value;
					advFDCview->Cells[4][nRow] = tmpFDC->LowRange;
					advFDCview->Cells[5][nRow] = tmpFDC->HighRange;
					advFDCview->Cells[6][nRow] = tmpFDC->Count;
				}
			}                 //View RowCount 체크
		}
	}
	__finally
	{
		if( NULL != stList )
		{
			stList->Clear();
			delete stList;
			stList = NULL;
		}
		if( NULL != sSubList )
		{
			sSubList->Clear();
			delete sSubList;
			sSubList = NULL;
		}
	}

	LstFDC->UnlockList();
}
//---------------------------------------------------------------------------

void TfrmEtcStatus::ClearFDCData()
{
	TList *tmpList = LstFDC->LockList() ;

	try
	{
		for (int i = 0; i < tmpList->Count ; i++)
		{
			_FDCData* tmpFDC = (_FDCData *) tmpList->Items[i] ;
			if( NULL != tmpFDC )
			{
				delete tmpFDC;
				tmpFDC= NULL;
			}
		}

		tmpList->Clear();
	}
	catch(Exception &e)
	{
    	LogException->AddLog("[FrmEtcStatus] ClearFDCData : " + e.Message);
	}

	LstFDC->UnlockList();
}
//---------------------------------------------------------------------------

void TfrmEtcStatus::LoadUseViewData()
{
	TList *tmpList = LstFDC->LockList();

	advFDCview->RowCount = 1;   //CheckRowCnt();
	try
	{
		for(int i = 0; i< tmpList->Count ; i++)
		{
			_FDCData* tmpFDC = (_FDCData*) tmpList->Items[i];

			if( NULL == tmpFDC )	continue;

//			if(tmpFDC->Enable == "FALSE") continue;
//
//			advFDCview->RowCount += 1;
//
//			advFDCview->Cells[0][advFDCview->RowCount-1] = advFDCview->RowCount;
//			advFDCview->Cells[1][advFDCview->RowCount-1] = tmpFDC->ID;
//			advFDCview->Cells[2][advFDCview->RowCount-1] = tmpFDC->Name;
//			advFDCview->Cells[3][advFDCview->RowCount-1] = tmpFDC->Value;
//			advFDCview->Cells[4][advFDCview->RowCount-1] = tmpFDC->LowRange;
//			advFDCview->Cells[5][advFDCview->RowCount-1] = tmpFDC->HighRange;
//			advFDCview->Cells[6][advFDCview->RowCount-1] = tmpFDC->Count;
			if(tmpFDC->Enable == "TRUE")
			{
				advFDCview->Cells[3][advFDCview->RowCount-1] = tmpFDC->Value;
			}
		}
//		delete tmpFDC;
	}
	__finally
	{
		LstFDC->UnlockList();
	}
}
//---------------------------------------------------------------------------

//int TfrmEtcStatus::CheckRowCnt()
//{
//	int RowCnt = 1;
//	TList *tmpList = LstFDC->LockList() ;
//	_FDCData* tmpFDC;
//	for(int i = 0; i< tmpList->Count ; i++)
//	{
//		tmpFDC = (_FDCData*) tmpList->Items[i];
//
//		if(tmpFDC->Enable == "FALSE") continue;
//
//		RowCnt += 1;
//	}
//	return RowCnt;
//}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::tabTotalViewShow(TObject *Sender)
{
	FDCViewInit();
}
//---------------------------------------------------------------------------

void __fastcall TfrmEtcStatus::ReadInfoFDC()
{
	String sFileName = "FDC_Config.ini";

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "Ini\\FDC\\" + sFileName;

	if( FileExists(Path) == false )
	{
		MessageDlg(sFileName + " file not found!", mtError, TMsgDlgButtons() << mbOK, 0);
		return;
	}

	std::auto_ptr<TIniFile> IniFile(new TIniFile(Path));

	CountResetTime 			= IniFile->ReadString ("Option" , "Count Reset Time"  		  , "");
	ColorMonitoringCount 	= IniFile->ReadString ("Option" , "Color Monitoring Count"    , "");
}
//---------------------------------------------------------------------------



void __fastcall TfrmEtcStatus::tmrFDCViewTimer(TObject *Sender)
{
	tmrFDCView->Enabled = false;

	DisplayFDC();
	DisplayFDCSpecOver();
//	ClearFDCCount();

	tmrFDCView->Enabled = true;
}
//---------------------------------------------------------------------------

