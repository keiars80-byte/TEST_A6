//---------------------------------------------------------------------------


#pragma hdrstop

#include "clsPinBlobMng.h"
#include "uXMLPosData.h"

#include <IniFiles.hpp>
//---------------------------------------------------------------------------

#pragma package(smart_init)

TclsPinBlobMng* PinBlobMng;

TclsPinBlobMng::TclsPinBlobMng()
{
	RET_FL_BLOBRESULT = false;
	RET_FR_BLOBRESULT = false;
	RET_RL_BLOBRESULT = false;
	RET_RR_BLOBRESULT = false;

	Read();
	BlobResultInit();
	ContactRead();
	OffsetRead();
	BlobRun = false;

	FLFR_Y_OFFSET = 0;
	RLRR_Y_OFFSET = 0;

	OnlyLog = false;
}

TclsPinBlobMng::~TclsPinBlobMng()
{

}

void TclsPinBlobMng::Read()
{
	TIniFile* IniFile = new TIniFile(PinBlobPath);

	String tmp = "";

	tmp = IniFile->ReadString("BLOB","FL","");

	for(int i = 0; i < tmp.Length(); i++)
	{
		if( tmp.c_str()[i] == '1' ) s_PinSearch.FL[i] = true;
		else                        s_PinSearch.FL[i] = false;
	}

	tmp = IniFile->ReadString("BLOB","FR","");

	for(int i = 0; i < tmp.Length(); i++)
	{
		if( tmp.c_str()[i] == '1' ) s_PinSearch.FR[i] = true;
		else                        s_PinSearch.FR[i] = false;
    }

	tmp = IniFile->ReadString("BLOB","RL","");

	for(int i = 0; i < tmp.Length(); i++)
	{
		if( tmp.c_str()[i] == '1' ) s_PinSearch.RL[i] = true;
		else                        s_PinSearch.RL[i] = false;
    }

	tmp = IniFile->ReadString("BLOB","RR","");

	for(int i = 0; i < tmp.Length(); i++)
	{
		if( tmp.c_str()[i] == '1' ) s_PinSearch.RR[i] = true;
		else                        s_PinSearch.RR[i] = false;
	}

	delete IniFile;
}

void TclsPinBlobMng::Write()
{
	TIniFile* IniFile = new TIniFile(PinBlobPath);

	String tmp = "";


	for(int i = 0; i < Max_PinCount; i++)
	{
		if( s_PinSearch.FL[i] == true ) tmp += "1";
		else							tmp += "0";
	}

	IniFile->WriteString("BLOB","FL",tmp);

	tmp = "";

	for(int i = 0; i < Max_PinCount; i++)
	{
		if( s_PinSearch.FR[i] == true ) tmp += "1";
		else							tmp += "0";
	}

	IniFile->WriteString("BLOB","FR",tmp);

	tmp = "";

	for(int i = 0; i < Max_PinCount; i++)
	{
		if( s_PinSearch.RL[i] == true ) tmp += "1";
		else							tmp += "0";
	}

	IniFile->WriteString("BLOB","RL",tmp);

	tmp = "";

	for(int i = 0; i < Max_PinCount; i++)
	{
		if( s_PinSearch.RR[i] == true ) tmp += "1";
		else							tmp += "0";
	}

	IniFile->WriteString("BLOB","RR",tmp);

	tmp = "";

	delete IniFile;
}

void TclsPinBlobMng::BlobResultInit()
{
	for(int i = 0; i < Max_PinCount; i++)
	{
		s_BlobResult.FL[i].X = 0;
		s_BlobResult.FL[i].Y = 0;
		s_BlobResult.FR[i].X = 0;
		s_BlobResult.FR[i].Y = 0;
		s_BlobResult.RL[i].X = 0;
		s_BlobResult.RL[i].Y = 0;
		s_BlobResult.RR[i].X = 0;
		s_BlobResult.RR[i].Y = 0;
	}
}

void TclsPinBlobMng::BlobResultLoad(String cmrname)
{
	String filepath = PosData->Value["ETC"]["BLOB_RESULT_PATH"]["Value"];
	String filename	= "";

	if( cmrname == "FL" )
	{
		filename = "FRONT_LEFT.ini";
	}
	else if( cmrname == "FR" )
	{
		filename = "FRONT_RIGHT.ini";
	}
	else if( cmrname == "RL" )
	{
		filename = "REAR_LEFT.ini";
	}
	else if( cmrname == "RR" )
	{
		filename = "REAR_RIGHT.ini";
    }

	filepath = filepath + filename;
	
	if( FileExists(filepath) == false )
	{
		return;
	}

	TIniFile *IniFile = new TIniFile(filepath);

	s_BlobResult.FL_OK = 0;
	s_BlobResult.FR_OK = 0;
	s_BlobResult.RL_OK = 0;
	s_BlobResult.RR_OK = 0;


	for(int i = 0; i < Max_PinCount; i++)
	{
		if( cmrname == "FL" )
		{
			s_BlobResult.FL[i].X = IniFile->ReadFloat("RESULT","X"+IntToStr(i+1),0);
			s_BlobResult.FL[i].Y = IniFile->ReadFloat("RESULT","Y"+IntToStr(i+1),0);
			s_BlobResult.FL[i].R = IniFile->ReadInteger("RESULT","R"+IntToStr(i+1),0);

			if( s_BlobResult.FL[i].R == 1 ) s_BlobResult.FL_OK++;
		}
		else if( cmrname == "FR" )
		{
			s_BlobResult.FR[i].X = IniFile->ReadFloat("RESULT","X"+IntToStr(i+1),0);
			s_BlobResult.FR[i].Y = IniFile->ReadFloat("RESULT","Y"+IntToStr(i+1),0);
			s_BlobResult.FR[i].R = IniFile->ReadInteger("RESULT","R"+IntToStr(i+1),0);
			if( s_BlobResult.FR[i].R == 1 ) s_BlobResult.FR_OK++;
		}
		else if( cmrname == "RL" )
		{
			s_BlobResult.RL[i].X = IniFile->ReadFloat("RESULT","X"+IntToStr(i+1),0);
			s_BlobResult.RL[i].Y = IniFile->ReadFloat("RESULT","Y"+IntToStr(i+1),0) * -1;
			s_BlobResult.RL[i].R = IniFile->ReadInteger("RESULT","R"+IntToStr(i+1),0);
			if( s_BlobResult.RL[i].R == 1 ) s_BlobResult.RL_OK++;
		}
		else if( cmrname == "RR" )
		{
			s_BlobResult.RR[i].X = IniFile->ReadFloat("RESULT","X"+IntToStr(i+1),0);
			s_BlobResult.RR[i].Y = IniFile->ReadFloat("RESULT","Y"+IntToStr(i+1),0) * -1;
			s_BlobResult.RR[i].R = IniFile->ReadInteger("RESULT","R"+IntToStr(i+1),0);
			if( s_BlobResult.RR[i].R == 1 ) s_BlobResult.RR_OK++;
		}
	}

	delete IniFile;
}

void TclsPinBlobMng::ContactSave()
{
	TIniFile* IniFile = new TIniFile(PinBlobPath);

	IniFile->WriteInteger("CONTACT","COUNT",ContactCount_Now);

	delete IniFile;
}
void TclsPinBlobMng::ContactRead()
{
	TIniFile* IniFile = new TIniFile(PinBlobPath);

	ContactCount_Now = IniFile->ReadInteger("CONTACT","COUNT",0);

	delete IniFile;
}


void TclsPinBlobMng::OffsetSave()
{
	TIniFile* IniFile = new TIniFile(PinBlobPath);

	IniFile->WriteInteger("OFFSET","FLX",FL_OFFSET.X);
	IniFile->WriteInteger("OFFSET","FLY",FL_OFFSET.Y);
	IniFile->WriteInteger("OFFSET","FRX",FR_OFFSET.X);
	IniFile->WriteInteger("OFFSET","FRY",FR_OFFSET.Y);
	IniFile->WriteInteger("OFFSET","RLX",RL_OFFSET.X);
	IniFile->WriteInteger("OFFSET","RLY",RL_OFFSET.Y);
	IniFile->WriteInteger("OFFSET","RRX",RR_OFFSET.X);
	IniFile->WriteInteger("OFFSET","RRY",RR_OFFSET.Y);

	delete IniFile;
}

void TclsPinBlobMng::OffsetRead()
{
	TIniFile* IniFile = new TIniFile(PinBlobPath);

	MAX_OFFSET_X = IniFile->ReadInteger("MAX_OFFSET","X",0);
	MAX_OFFSET_Y = IniFile->ReadInteger("MAX_OFFSET","Y",0);

	FL_OFFSET.X = IniFile->ReadInteger("OFFSET","FLX",0);
	FL_OFFSET.Y = IniFile->ReadInteger("OFFSET","FLY",0);
	FR_OFFSET.X = IniFile->ReadInteger("OFFSET","FRX",0);
	FR_OFFSET.Y = IniFile->ReadInteger("OFFSET","FRY",0);
	RL_OFFSET.X = IniFile->ReadInteger("OFFSET","RLX",0);
	RL_OFFSET.Y = IniFile->ReadInteger("OFFSET","RLY",0);
	RR_OFFSET.X = IniFile->ReadInteger("OFFSET","RRX",0);
	RR_OFFSET.Y = IniFile->ReadInteger("OFFSET","RRY",0);

	delete IniFile;
}

void TclsPinBlobMng::OffsetInit()
{
	FL_OFFSET.X = 0;
	FL_OFFSET.Y = 0;
	FR_OFFSET.X = 0;
	FR_OFFSET.Y = 0;
	RL_OFFSET.X = 0;
	RL_OFFSET.Y = 0;
	RR_OFFSET.X = 0;
	RR_OFFSET.Y = 0;

	OffsetSave();
}

