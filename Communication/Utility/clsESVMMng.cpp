//---------------------------------------------------------------------------

#pragma hdrstop

#include "clsESVMMng.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

TclsESVMMng* ESVMMng;
//---------------------------------------------------------------------------

TclsESVMMng::TclsESVMMng()
{
	MapDataList = new TList();
	MapDataLoad();
	NotUse = false;
}
//---------------------------------------------------------------------------

TclsESVMMng::~TclsESVMMng()
{
	if( NULL != MapDataList )
	{
		delete MapDataList;
		MapDataList = NULL;
	}
}
//---------------------------------------------------------------------------

void TclsESVMMng::MapDataInit()
{
	S_ESVM_DATA* tmpData = NULL;

	for( int i = 0; i < MapDataList->Count; i++ )
	{
		tmpData = (S_ESVM_DATA*) MapDataList->Items[i];

		if( NULL != tmpData )
		{
			delete tmpData;
			tmpData = NULL;
		}
	}
	MapDataList->Clear();
}
//---------------------------------------------------------------------------

bool TclsESVMMng::MapDataLoad()
{
	MapDataInit();

	TStringList* stList  = NULL;
	TStringList* SubList = NULL;

	try
	{
		String sFileName = "MapData.csv";

		stList  = new TStringList();
		SubList = new TStringList();
		SubList->StrictDelimiter = true;
		SubList->Delimiter = ',';

		String Path = ExtractFilePath(Application->ExeName);
		Path = Path + "_CalData\\ESVM\\";
		ForceDirectories(Path);
		Path += sFileName;

		if( FileExists(Path) == false )
		{
			return false;
		}

		stList->LoadFromFile(Path);

		for( int i = 1; i < stList->Count; i++ )
		{
			SubList->DelimitedText = stList->Strings[i];

			S_ESVM_DATA* tmpData = new S_ESVM_DATA;

			tmpData->sVolt = StrToFloat(SubList->Strings[0]);
			tmpData->tVolt = StrToFloat(SubList->Strings[1]);

			MapDataList->Add((void*)tmpData);
		}

		stList->Clear();
		SubList->Clear();
	}
	__finally
	{
		if( NULL != stList )
		{
			stList->Clear();
			delete stList;
			stList = NULL;
		}
		if( NULL != SubList )
		{
			SubList->Clear();
			delete SubList;
			SubList = NULL;
		}
	}

	return true;
}
//---------------------------------------------------------------------------

double TclsESVMMng::Get_RealMapData(double Sensor)
{
	try
	{
		if( NotUse == true )
		{
			return Sensor;
		}

		float Reverse_Gradient_ENG = 0;
		double Run_ENG = 0;
		bool Find1 = false;
		bool Find2 = false;

		S_ESVM_DATA* tmp  = NULL;
		S_ESVM_DATA* tmp1 = NULL;
		S_ESVM_DATA* tmp2 = NULL;

		TList* tmpMapList = NULL;

		try
		{
			tmp1 = new S_ESVM_DATA;
			tmp2 = new S_ESVM_DATA;

			tmpMapList = MapDataList;
			float HeadSensorOffset = 0.1;

			for( int i = 0; i < tmpMapList->Count; i++ )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î ÀÛÀº°ª ±¸ÇÔ
			{
				tmp = (S_ESVM_DATA*) tmpMapList->Items[i];

				if( i == 0 && Sensor < tmp->sVolt )
				{
					return 0;
				}

				if( tmp->sVolt > Sensor )
				{
					Find1 = true;
					tmp1->tVolt  = tmp->tVolt * HeadSensorOffset;
					tmp1->sVolt	 = tmp->sVolt;
					i = tmpMapList->Count;
				}
			}

			for( int i = tmpMapList->Count-1; i > 0; i-- )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î Å«°ª ±¸ÇÔ
			{
				tmp = (S_ESVM_DATA*) tmpMapList->Items[i];
				if( tmp->sVolt < Sensor )
				{
					Find2 = true;
					tmp2->tVolt 	= tmp->tVolt * HeadSensorOffset;
					tmp2->sVolt		= tmp->sVolt;
					i = 0;
				}
			}

			// Kevin add 2015.02.06 : to cover Empty MapData for B/L
			if( Find1 == false )
			{
				int Count = 0;
				for( int i = tmpMapList->Count-1; i > 0; i-- )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î ÀÛÀº°ª ±¸ÇÔ
				{
					tmp = (S_ESVM_DATA*) tmpMapList->Items[i];

					if( tmp->sVolt < Sensor )
					{
						Count++;
						if( Count == 2 )
						{
							tmp1->tVolt  = tmp->tVolt * HeadSensorOffset;
							tmp1->sVolt	 = tmp->sVolt;
							i = 0;
						}
					}
				}
			}
			if( Find2 == false )
			{
				int Count = 0;
				for( int i = 0; i < tmpMapList->Count; i++ )   // Value(Sensor°ª)°ú °¡Àå °¡±î¿î ÀÛÀº°ª ±¸ÇÔ
				{
					tmp = (S_ESVM_DATA*) tmpMapList->Items[i];
					if( i == 0 && Sensor < tmp->tVolt )
					{
						return 0;
					}

					if( tmp->sVolt > Sensor )
					{
						Count++;
						if( Count == 2 )
						{
							tmp2->tVolt = tmp->tVolt * HeadSensorOffset;
							tmp2->sVolt = tmp->sVolt;
							i = tmpMapList->Count;
						}
					}
				}
			}
	//		if( tmp2->Energy <= 50 || tmp1->Energy <= 50 )
	//		{
	//			delete tmp1;
	//			delete tmp2;
	//	    	return 0;
	//		}

			Reverse_Gradient_ENG = ( tmp2->tVolt - tmp1->tVolt ) / ( tmp2->sVolt - tmp1->sVolt );

			Run_ENG              = ( Reverse_Gradient_ENG * ( Sensor - tmp1->sVolt ) ) + tmp1->tVolt;
		}
		__finally
		{
//			if( NULL != tmp )	{	delete tmp;  tmp = NULL;	}
			if( NULL != tmp1 )	{	delete tmp1; tmp1 = NULL;	}
			if( NULL != tmp2 )	{	delete tmp2; tmp2 = NULL;	}
			//Run_ENG = ConvertRealENG(Run_ENG);
		}

		return Run_ENG;
	}
	catch(...)
	{
        return 0;
    }
}
//---------------------------------------------------------------------------


