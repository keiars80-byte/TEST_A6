//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "clsTMSTableMng.h"

//---------------------------------------------------------------------------

#pragma package(smart_init)

TTmsMaptableMng::TTmsMaptableMng()
{
	Init();
}

TTmsMaptableMng::~TTmsMaptableMng()
{
	Close();
}

void TTmsMaptableMng::Init()
{
	FileLoad("TM2_MBS_MAPPING_TABLE.csv");
}

void TTmsMaptableMng::FileLoad(String spath)
{
	TStringList* table = new TStringList;
	TStringList* token = new TStringList;
	TStringList* ftoken = new TStringList;

	String path = ExtractFilePath(Application->ExeName) + "\\Ini\\RS_Comm\\" + spath;

	table->LoadFromFile(path);

	token->StrictDelimiter = true;
	token->Delimiter = ',';

	ftoken->StrictDelimiter = true;
	ftoken->Delimiter = '\\';
	
	int index  = 1;
	int mindex = 0;
	int findex = 0;

	MapData.reserve(table->Count);

	while( index < table->Count )
	{
		token->DelimitedText = table->Strings[index];

		if( token->Strings[0] != "" )
		{
			MapData.push_back(new S_TMS_MAPTABLE);

		    MapData[mindex]->Address 	= token->Strings[0];
			MapData[mindex]->Channel 	= token->Strings[1];

		    ftoken->DelimitedText = token->Strings[2];

			MapData[mindex]->Func = new TStringList;
			while( findex < ftoken->Count )
			{
		    	MapData[mindex]->Func->Add(ftoken->Strings[findex]);
		    	findex++;
		    }

			MapData[mindex]->PName 			= token->Strings[3];
			MapData[mindex]->Parameter 		= token->Strings[4];
			MapData[mindex]->Description 	= token->Strings[5];
			MapData[mindex]->SetRange 		= token->Strings[6];
			MapData[mindex]->Unit 			= token->Strings[7];
			MapData[mindex]->Default 		= token->Strings[8];
			mindex++;
		}

		token->Clear();
		findex = 0;
		index++;
	}
	std::vector<S_TMS_MAPTABLE*>(MapData).swap(MapData);

	delete ftoken;
	delete token;
	delete table;
}


S_TMS_MAPTABLE* TTmsMaptableMng::MAP_DATA(String channel, String cmd)
{
	std::vector<S_TMS_MAPTABLE*>::const_iterator v = MapData.begin();

	while( v != MapData.end() )
	{
		if( ((*v)->PName == cmd )&& ((*v)->Channel == channel || (*v)->Channel == "0") ) return *v;
		++v;
	}
	return NULL;
}

template <class T>
void VectorClear(std::vector<T>& tmpObj)
{
	std::vector<T> obj;
	obj.swap(tmpObj);
}

void TTmsMaptableMng::Close()
{
	std::vector<S_TMS_MAPTABLE*>::iterator v = MapData.begin();

	while( v != MapData.end() )
	{
		delete (TStringList*)(*v)->Func;
		MapData.erase(v);
	}
	MapData.clear();
	VectorClear(MapData);
}
