//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "uIOList.h"

#include <memory>
#include "HSL.H"
#include <uHWCommon.h>


#pragma package(smart_init)

_IOList* IOList;

__fastcall _IOList::_IOList()
{
	LstIO = NULL;
	LstIO = new TThreadList;

	LoadData();
}
//---------------------------------------------------------------------------

__fastcall _IOList::~_IOList()
{
	ClearIOData();
	delete LstIO;
	LstIO = NULL;

	Close();
}
//---------------------------------------------------------------------------

void _IOList::Open(bool IOReset)
{
	FIOReset = IOReset;

	if( FIOReset )
	{
		HSL_initial(0);
		HSL_auto_start(0, 0);
		if( HWCommon->BoardCnt > 1)
		{
//			HSL_initial(1);
			HSL_auto_start(0, 1);
        }
	}
	else
	{
		HSL_initial_without_reset(0);
		HSL_auto_start_without_reset(0,0);
        if( HWCommon->BoardCnt > 1)
		{
//			HSL_initial_without_reset(1);
			HSL_auto_start_without_reset(0,1);
		}
	}
}
//---------------------------------------------------------------------------

void _IOList::ClearIOData()
{
	TList *tmpList = LstIO->LockList() ;

	try
	{
		_IOData* tmpIO;
        for (int i = 0; i < tmpList->Count ; i++)
        {
			tmpIO = (_IOData *) tmpList->Items[i] ;
			delete tmpIO;
		}

		tmpList->Clear();
	}
	__finally
	{
		LstIO->UnlockList();
	}
}
//---------------------------------------------------------------------------

void _IOList::LoadData()
{
	ClearIOData();

	TList *tmpList = LstIO->LockList();
	try
	{
		String Path = ExtractFilePath(Application->ExeName);
		Path = Path + "IOList.lst";

		if( !FileExists(Path) ) return;

		std::auto_ptr <TStringList > stList(new TStringList);

		TStringList* sSubList = new TStringList;
		sSubList->StrictDelimiter = true;
		sSubList->Delimiter = ',';
		sSubList->Clear();

		stList->LoadFromFile(Path);

		int Index = 0;

		for( int i = 0; i < stList->Count; i++ )
		{
			if( Trim(stList->Strings[i]) == "" ) continue; // Data가 빈공간은 패스 ~

			sSubList->DelimitedText = Trim(stList->Strings[i]);

			if( sSubList->Strings[0].Pos("Board_") > 0 )
			{
				Index = 0;
				continue;   // Board 이름도 패스 ~
            }

			_IOData* tmpIO = new _IOData;                            // 나머지 IO Data는 리스트에 저장

			tmpIO->Label  = sSubList->Strings[0];
			tmpIO->Name   = sSubList->Strings[1];
			tmpIO->OnType =	sSubList->Strings[2];
			tmpIO->BitNo  = Index;
			tmpIO->OnOff  = ioOff;

			tmpList->Add(tmpIO);
			Index++;
		}
	}
	__finally
	{
		LstIO->UnlockList();
    }
}
//---------------------------------------------------------------------------

_IOData* _IOList::FindIO(String IOName)
{
	TList *tmpList = LstIO->LockList() ;

	try
	{
		_IOData* tmpIO;

		for( int i = 0; i < tmpList->Count; i++ )
		{
			tmpIO = (_IOData*) tmpList->Items[i];

			if( tmpIO->Name == IOName )
			{
				return tmpIO;
			}
			else if( tmpIO->Label == IOName )
			{
				return tmpIO;
			}
		}
		return NULL;
	}
	__finally
	{
		LstIO->UnlockList();
	}

	return NULL;
}
//---------------------------------------------------------------------------

_IOOnOff _IOList::GetOnOff(String IOName)
{
	_IOData* tmpIO = FindIO(IOName);

	if( !tmpIO ) return ioOff;              // 해당 IO 정보 없으면 OFF값 Return

	_IOOnOff OnOff = ioOff;

	U16 InData;

	if( HWCommon->Simulation ) return tmpIO->OnOff;

	try
	{
	    int SlaveNo = StrToInt(tmpIO->Label.SubString(2,2));

//		if( SlaveNo >= HWCommon->Board_1_Num && HWCommon->Board_2_Num >= SlaveNo) //kog add 2019.5.3 : Board Type Add
//		{
//			if( tmpIO->Label.SubString(1,1) == "X" )
//				HSL_D_read_slave_input(0,1, SlaveNo, &InData);
//			else
//				HSL_D_read_slave_output(0,1, SlaveNo, &InData);
//		}
//		else if( SlaveNo >= HWCommon->Board_3_Num && HWCommon->Board_4_Num >= SlaveNo )  //kog add 2019.5.3 : Board Type Add
//		{
//			if( tmpIO->Label.SubString(1,1) == "X" )
//				HSL_D_read_slave_input(0,1, SlaveNo, &InData);
//			else
//				HSL_D_read_slave_output(0,1, SlaveNo, &InData);
//		}
//		else if( SlaveNo >= HWCommon->Board_5_Num && HWCommon->Board_6_Num >= SlaveNo )  //kog add 2019.5.3 : Board Type Add
//		{
//			if( tmpIO->Label.SubString(1,1) == "X" )
//				HSL_D_read_slave_input(0,1, SlaveNo, &InData);
//			else
//				HSL_D_read_slave_output(0,1, SlaveNo, &InData);
//		}
//		else if( SlaveNo >= HWCommon->Board_7_Num && HWCommon->Board_8_Num >= SlaveNo )  //kog add 2019.5.3 : Board Type Add
//		{
//			if( tmpIO->Label.SubString(1,1) == "X" )
//				HSL_D_read_slave_input(0,1, SlaveNo, &InData);
//			else
//				HSL_D_read_slave_output(0,1, SlaveNo, &InData);
//		}
//		else if( SlaveNo >= HWCommon->Board_9_Num && HWCommon->Board_10_Num >= SlaveNo )  //kog add 2019.5.3 : Board Type Add
//		{
//			if( tmpIO->Label.SubString(1,1) == "X" )
//				HSL_D_read_slave_input(0,1, SlaveNo, &InData);
//			else
//				HSL_D_read_slave_output(0,1, SlaveNo, &InData);
//		}

//		else
		{
			if( tmpIO->Label.SubString(1,1) == "X" )
				HSL_D_read_slave_input(0,0, SlaveNo, &InData);
			else
				HSL_D_read_slave_output(0,0, SlaveNo, &InData);
        }

	    if( InData & (1 << tmpIO->BitNo) )
	    {
	    	if(tmpIO->OnType == "A") OnOff = ioOn;
	    	else		             OnOff = ioOff;
		}
	    else
		{
			if(tmpIO->OnType == "A") OnOff = ioOff;
	    	else					 OnOff = ioOn;
		}
	}
	catch(...)
	{
		// Exception 처리 해줘야함.
	}

	return OnOff;
}
//---------------------------------------------------------------------------

void _IOList::SetOnOff(String IOName, _IOOnOff OnOff)
{
	_IOData* tmpIO = FindIO(IOName);

	if( !tmpIO ) return;               // 해당 IO 없으면 Return

	U16 InData;

	if( HWCommon->Simulation )
	{
		tmpIO->OnOff = OnOff;
		return;
	}

	if( tmpIO->BitNo == -1 || tmpIO->OnType == "" )
	{
		return;
	}

	try
	{
		int SlaveNo = StrToInt(tmpIO->Label.SubString(2,2));
		HSL_D_read_slave_output(0,0, SlaveNo, &InData);

		if (tmpIO->OnType == "A")
	    {
	    	if (OnOff == ioOn)
	    	{
	    		InData |= (1 << (tmpIO->BitNo)) ;
	    	}
	    	else
	    	{
	    		InData &= ~(1 << (tmpIO->BitNo)) ;
	    	}
	    }
	    else
		{
	    	if (OnOff == ioOn)
	    	{
	    		InData &= ~(1 << (tmpIO->BitNo)) ;
	    	}
	    	else
			{
	    		InData |= (1 << (tmpIO->BitNo)) ;
	    	}
	    }
		HSL_D_write_slave_output(0,0, SlaveNo, InData);
	}
	catch(...)
	{
		// Exception 처리 해줘야함.
	}
}
//---------------------------------------------------------------------------

bool _IOList::GetIOExist(String IOName)
{
	_IOData* tmpIO = FindIO(IOName);

	if( tmpIO ) return true;
	else        return false;
}
//---------------------------------------------------------------------------

void _IOList::Close()
{
	if( FIOReset )
	{
		HSL_initial(0);
	}
	else
	{
		HSL_initial_without_reset(0);
	}

	HSL_stop(0, 0);
	HSL_close(0) ;
}
//---------------------------------------------------------------------------


void _IOList::GetIOList(TStringList* lst)
{
	TList *tmpList = LstIO->LockList() ;

	_IOData *tmpData;

	try
	{
	    for (int i = 0; i < tmpList->Count ; i++)
		{
			tmpData = (_IOData *) tmpList->Items[i]  ;

			String tmpIO = tmpData->Label + "," + tmpData->Name;
			lst->Add(tmpIO);
		}
	}
	__finally
	{
		LstIO->UnlockList();
	}
}
//---------------------------------------------------------------------------




