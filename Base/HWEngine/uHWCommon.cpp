//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uHWCommon.h"

#include "uHWEngineObject.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

THWCommon* HWCommon;

__fastcall THWCommon::THWCommon()
{
	CSection = new TCriticalSection;

	FSimulation     = false;
	FFastSimulation = false;
	FIOReset        = true;
	FMaxColumn      = 3;
	FTXRXLogEnable  = false;

	FVisionPass     = false;
	FGlassCheckPass = false;
	FCIMGlassSimulation = false;
	FTesterPass     = false;

	FGripPass 		= false;

	FBoardCnt = 1;
	FBoard_1_Num = FBoard_2_Num = FBoard_3_Num = FBoard_4_Num = FBoard_5_Num = FBoard_6_Num = FBoard_7_Num = FBoard_8_Num = FBoard_9_Num = FBoard_10_Num = 100;
	FKindOfMotor    = "MC8020"; //cglim 20220829
	FGlassPassType = 0; //None Glass
}
//---------------------------------------------------------------------------

__fastcall THWCommon::~THWCommon()
{
	delete CSection;
}
//---------------------------------------------------------------------------

bool THWCommon::GetSimulation()
{
	CSection->Enter();
	try
	{
		return FSimulation;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------

void THWCommon::SetSimulation(bool SimulModeOnOff)
{
	CSection->Enter();
	try
	{
		FSimulation = SimulModeOnOff;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

// Kevin 2014.11.21 : Fast Simulation
bool THWCommon::GetFastSimulation()
{
	CSection->Enter();
	try
	{
		return FFastSimulation;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------

// Kevin 2014.11.21 : Fast Simulation
void THWCommon::SetFastSimulation(bool FastSimulModeOnOff)
{
	CSection->Enter();
	try
	{
		FFastSimulation = FastSimulModeOnOff;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

bool THWCommon::GetIOReset()
{
	CSection->Enter();
	try
	{
		return FIOReset;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------

void THWCommon::SetIOReset(bool Reset)
{
	CSection->Enter();
	try
	{
		FIOReset = Reset;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

int THWCommon::GetMaxColumn()
{
	CSection->Enter();
	try
	{
		return FMaxColumn;
	}
	__finally
	{
		CSection->Leave();
	}

	return 3;
}
//---------------------------------------------------------------------------

void THWCommon::SetMaxColumn(int MaxColumn)
{
	CSection->Enter();
	try
	{
		FMaxColumn = MaxColumn;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

bool THWCommon::GetTXRXLogEnable()
{
	CSection->Enter();
	try
	{
		return FTXRXLogEnable;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------

void THWCommon::SetTXRXLogEnable(bool Enable)
{
	CSection->Enter();
	try
	{
		FTXRXLogEnable = Enable;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

bool THWCommon::GetVisionPass()
{
	CSection->Enter();
	try
	{
		return FVisionPass;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------

void THWCommon::SetVisionPass(bool VisionPass)
{
	CSection->Enter();
	try
	{
		FVisionPass = VisionPass;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

bool THWCommon::GetGlassCheckPass()
{
	CSection->Enter();
	try
	{
		return FGlassCheckPass;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------

void THWCommon::SetGlassCheckPass(bool GlassCheckPass)
{
	CSection->Enter();
	try
	{
		FGlassCheckPass = GlassCheckPass;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

bool THWCommon::GetCIMGlassSimulation()
{
	CSection->Enter();
	try
	{
		return FCIMGlassSimulation;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------

void THWCommon::SetCIMGlassSimulation(bool GlassSimulation)
{
	CSection->Enter();
	try
	{
		FCIMGlassSimulation = GlassSimulation;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

bool THWCommon::GetTesterPass()
{
	CSection->Enter();
	try
	{
		return FTesterPass;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
void THWCommon::SetTesterPass(bool TesterPass)
{
	CSection->Enter();
	try
	{
		FTesterPass = TesterPass;
	}
	__finally
	{
		CSection->Leave();
	}
}
//-------------------------------------------------------------------------

bool THWCommon::GetGripPass()
{
	CSection->Enter();
	try
	{
		return FGripPass;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
void THWCommon::SetGripPass(bool GripPass)
{
	CSection->Enter();
	try
	{
		FGripPass = GripPass;
	}
	__finally
	{
		CSection->Leave();
	}
}
//-------------------------------------------------------------------------

void THWCommon::LoadSysInfo()
{
	CSection->Enter();
	try
	{
//		String DataHWPath = ExtractFilePath(Application->ExeName) + "Ini\\";
//		String DataFileName = "HWConfig.ini";
//		TDataObject* DataHW = new TDataObject(DataHWPath, DataFileName);
//
//		HWCommon->Simulation     = DataHW->Value["System"]["Simulation"];
//		HWCommon->MaxColumn      = DataHW->Value["System"]["MaxColumn"];
//		HWCommon->FTXRXLogEnable = DataHW->Value["System"]["TXRXLogEnable"];
//
//		delete DataHW;

		String DataHWPath = ExtractFilePath(Application->ExeName) + "Ini\\";
		String DataFileName = "StartOption.ini";
		TDataObject* DataHW = new TDataObject(DataHWPath, DataFileName);

		HWCommon->IOReset     			= true;	//StrToBool(DataHW->Value["System"]["IOReset"]);
		HWCommon->Simulation      		= StrToBool(DataHW->Value["System"]["Simulation"]);
		HWCommon->VisionPass 			= StrToBool(DataHW->Value["System"]["VisionPass"]);
		HWCommon->GlassCheckPass 		= StrToBool(DataHW->Value["System"]["GlassCheckPass"]);
		HWCommon->FastSimulation 		= StrToBool(DataHW->Value["System"]["FastSimulation"]);
		HWCommon->CIMGlassSimulation 	= StrToBool(DataHW->Value["System"]["CIMGlassSimulation"]);
		HWCommon->TesterPass 			= StrToBool(DataHW->Value["System"]["TesterPass"]);
		HWCommon->GripPass 				= StrToBool(DataHW->Value["System"]["GripPass"]);

        //kog add 2019.5.3 : Board Type Add
		HWCommon->FBoardCnt       = DataHW->Value["System"]["BoardCnt"];
		HWCommon->FBoard_1_Num    = DataHW->Value["System"]["Board_1_Num"];
		HWCommon->FBoard_2_Num    = DataHW->Value["System"]["Board_2_Num"];
		HWCommon->FBoard_3_Num    = DataHW->Value["System"]["Board_3_Num"];
		HWCommon->FBoard_4_Num    = DataHW->Value["System"]["Board_4_Num"];
		HWCommon->FBoard_5_Num    = DataHW->Value["System"]["Board_5_Num"];
		HWCommon->FBoard_6_Num    = DataHW->Value["System"]["Board_6_Num"];
		HWCommon->FBoard_7_Num    = DataHW->Value["System"]["Board_7_Num"];
		HWCommon->FBoard_8_Num    = DataHW->Value["System"]["Board_8_Num"];
		HWCommon->FBoard_9_Num    = DataHW->Value["System"]["Board_9_Num"];
		HWCommon->FBoard_10_Num    = DataHW->Value["System"]["Board_10_Num"];

		delete DataHW;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

void THWCommon::SaveSysInfo()
{
	CSection->Enter();
	try
	{
//    	String DataHWPath = ExtractFilePath(Application->ExeName) + "Ini\\";
//		String DataFileName = "HWConfig.ini";
//		TDataObject* DataHW = new TDataObject(DataHWPath, DataFileName);
//
//		DataHW->Value["System"]["Simulation"]    = HWCommon->Simulation;
//    	DataHW->Value["System"]["MaxColumn"]     = HWCommon->MaxColumn;
//		DataHW->Value["System"]["TXRXLogEnable"] = HWCommon->FTXRXLogEnable;
//
//		delete DataHW;

		String DataHWPath = ExtractFilePath(Application->ExeName) + "Ini\\";
		String DataFileName = "StartOption.ini";
		TDataObject* DataHW = new TDataObject(DataHWPath, DataFileName);

//		DataHW->Value["System"]["IOReset"]              = HWCommon->IOReset;
//		DataHW->Value["System"]["Simulation"]           = HWCommon->Simulation;
//		DataHW->Value["System"]["VisionPass"]           = HWCommon->VisionPass;
//		DataHW->Value["System"]["GlassCheckPass"]       = HWCommon->GlassCheckPass;
//		DataHW->Value["System"]["FastSimulation"]       = HWCommon->FastSimulation;
//		DataHW->Value["System"]["CIMGlassSimulation"]	= HWCommon->CIMGlassSimulation;
//		DataHW->Value["System"]["TesterPass"]           = HWCommon->TesterPass;
		DataHW->Value["System"]["GripPass"]             = HWCommon->GripPass;

		delete DataHW;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

void THWCommon::AddItem(TAdvStringGrid* adsGrid)
{
	CSection->Enter();
	try
	{
		if( adsGrid->RowCount == 2 )
	    {
	    	if( adsGrid->Cells[0][1] == "" )
	    	{
	    		adsGrid->Cells[0][1] = IntToStr(1);
	    		return;
			}
	    }

	    adsGrid->RowCount++;

	    int ItemIndex = adsGrid->RowCount - 1;

	    adsGrid->Cells[0][ItemIndex] = IntToStr(ItemIndex);
	    adsGrid->Row = ItemIndex;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

void THWCommon::InsertItem(TAdvStringGrid* adsGrid)
{
	CSection->Enter();
	try
	{
		int Row = adsGrid->Row;
	    adsGrid->InsertRows(Row,1);

	    for (int i = 1; i < adsGrid->RowCount; i++)
	    {
	    	adsGrid->Cells[0][i] = IntToStr(i);
	    }
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

void THWCommon::DeleteItem(TAdvStringGrid* adsGrid)
{
	CSection->Enter();
	try
	{
		int Row = adsGrid->Row;

	    if( Row == 1 && adsGrid->RowCount <= 2 )
	    {
	    	adsGrid->ClearRows(Row,1);
	    	return;
	    }

	    adsGrid->RemoveSelectedRows();

	    for (int i = 1 ; i < adsGrid->RowCount; i++)
	    {
	    	adsGrid->Cells[0][i] = IntToStr(i);
	    }
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------


int THWCommon::GetBoardCnt()
{
	CSection->Enter();
	try
	{
		return FBoardCnt;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------

int THWCommon::GetBoard_1_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_1_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}

//---------------------------------------------------------------------------

int THWCommon::GetBoard_2_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_2_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}

//---------------------------------------------------------------------------

int THWCommon::GetBoard_3_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_3_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}

//---------------------------------------------------------------------------

int THWCommon::GetBoard_4_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_4_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}

//---------------------------------------------------------------------------

int THWCommon::GetBoard_5_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_5_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}

//---------------------------------------------------------------------------

int THWCommon::GetBoard_6_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_6_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}

//---------------------------------------------------------------------------

int THWCommon::GetBoard_7_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_7_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}

//---------------------------------------------------------------------------

int THWCommon::GetBoard_8_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_8_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}

//---------------------------------------------------------------------------

int THWCommon::GetBoard_9_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_9_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}

//---------------------------------------------------------------------------

int THWCommon::GetBoard_10_Num()
{
	CSection->Enter();
	try
	{
		return FBoard_10_Num;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------
int THWCommon::GetGlassPassType()
{
	CSection->Enter();
	try
	{
		return FGlassPassType;
	}
	__finally
	{
		CSection->Leave();
	}

	return 0;
}
//---------------------------------------------------------------------------

void THWCommon::SetGlassPassType(int GlassPassType)
{
	CSection->Enter();
	try
	{
		FGlassPassType = GlassPassType;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------
