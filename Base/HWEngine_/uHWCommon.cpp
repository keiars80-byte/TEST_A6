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
	FSmark          = false;
}
//---------------------------------------------------------------------------

__fastcall THWCommon::~THWCommon()
{
	if( NULL != CSection )
	{
		delete CSection;
		CSection = NULL;
	}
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
//---------------------------------------------------------------------------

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
//---------------------------------------------------------------------------

bool THWCommon::GetSmark()
{
	CSection->Enter();
	try
	{
		return FSmark;
	}
	__finally
	{
		CSection->Leave();
	}

	return false;
}
//---------------------------------------------------------------------------

void THWCommon::SetSmark(bool Smark)
{
	CSection->Enter();
	try
	{
		FSmark = Smark;
	}
	__finally
	{
		CSection->Leave();
	}
}
//---------------------------------------------------------------------------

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
// Shinbh 20191211	:	[add] Glass Type Select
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
