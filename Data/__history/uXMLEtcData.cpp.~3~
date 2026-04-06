//---------------------------------------------------------------------------

#pragma hdrstop

#include "uXMLEtcData.h"

#include "uCommon.h"
//---------------------------------------------------------------------------

#pragma package(smart_init)

_XMLEtcData *EtcData;

_XMLEtcData::_XMLEtcData()
{

}
_XMLEtcData::~_XMLEtcData()
{

}
//---------------------------------------------------------------------------

void _XMLEtcData::Setdistance(String Name, double value)
{
    SetDefaultPath = "DATASECTION|LINEAR_DISTANCE";
    long double  distance = StrToFloat(Value[Name]["Value"]);
    value = fabs(value)  ;

    distance += value;

	Value[Name]["Value"] = FormatFloat("###########################0.0000000000", distance);
}
//---------------------------------------------------------------------------

void _XMLEtcData::Contact(String Name)
{
    SetDefaultPath = "DATASECTION|CONTACT_COUNT";
    int cnt = StrToFloat(Value[Name]["Value"]);
    cnt++;
	String tmp;
    tmp.sprintf(L"%d", cnt);
    Value[Name]["Value"] = tmp;
	this->Save();
}
//---------------------------------------------------------------------------

String _XMLEtcData::GetDistanceKm(String Name)
{
    SetDefaultPath = "DATASECTION|LINEAR_DISTANCE";
	long double  distance = StrToFloat(Value[Name]["Value"]);
    return FormatFloat("##########0.############", distance / 1000000000.);
}
//---------------------------------------------------------------------------

int _XMLEtcData::GlassCount()
{
    SetDefaultPath = "DATASECTION|ETC";
	return StrToInt(Value["Glass count"]["Value"]);
}
//---------------------------------------------------------------------------

void _XMLEtcData::GlassCountInc()
{
    SetDefaultPath = "DATASECTION|ETC";
    int count = StrToInt(Value["Glass count"]["Value"]);
    count++;
    Value["Glass count"]["Value"] = IntToStr(count);
    this->Save();
}
//---------------------------------------------------------------------------

float _XMLEtcData::GetLinearDistance(String Name)
{
    SetDefaultPath = "DATASECTION|LINEAR_DISTANCE";
	float  distance = StrToFloat(Value[Name]["Value"]);
	return distance;
}
//---------------------------------------------------------------------------

float _XMLEtcData::GetNaviData(String Name, String Data)
{
	SetDefaultPath = "DATASECTION|NAVI";

	float tmp = StrToFloat(Value[Name][Data]);
	return tmp;
}
//---------------------------------------------------------------------------

void _XMLEtcData::LoadNavi()
{
	SetDefaultPath = "DATASECTION|NAVI";

	s_StageNavi.Stage_BaseX	   = StrToFloatDef(Value["Stage Base"]["X"],0);
	s_StageNavi.Stage_BaseY	   = StrToFloatDef(Value["Stage Base"]["Y"],0);
	s_StageNavi.Glass_BaseX	   = StrToFloatDef(Value["Glass Base"]["X"],0);
	s_StageNavi.Glass_BaseY	   = StrToFloatDef(Value["Glass Base"]["Y"],0);

	s_StageNavi.Glass_BaseX_A_0	   = StrToFloatDef(Value["Glass Base_A_0"]["X"],0);
	s_StageNavi.Glass_BaseY_A_0	   = StrToFloatDef(Value["Glass Base_A_0"]["Y"],0);
	s_StageNavi.Glass_BaseX_A_90   = StrToFloatDef(Value["Glass Base_A_90"]["X"],0);
	s_StageNavi.Glass_BaseY_A_90   = StrToFloatDef(Value["Glass Base_A_90"]["Y"],0);
	s_StageNavi.Glass_BaseX_A_180  = StrToFloatDef(Value["Glass Base_A_180"]["X"],0);
	s_StageNavi.Glass_BaseY_A_180  = StrToFloatDef(Value["Glass Base_A_180"]["Y"],0);
	s_StageNavi.Glass_BaseX_A_270  = StrToFloatDef(Value["Glass Base_A_270"]["X"],0);
	s_StageNavi.Glass_BaseY_A_270  = StrToFloatDef(Value["Glass Base_A_270"]["Y"],0);

	s_StageNavi.Glass_BaseX_B_0	   = StrToFloatDef(Value["Glass Base_B_0"]["X"],0);
	s_StageNavi.Glass_BaseY_B_0	   = StrToFloatDef(Value["Glass Base_B_0"]["Y"],0);
	s_StageNavi.Glass_BaseX_B_90   = StrToFloatDef(Value["Glass Base_B_90"]["X"],0);
	s_StageNavi.Glass_BaseY_B_90   = StrToFloatDef(Value["Glass Base_B_90"]["Y"],0);
	s_StageNavi.Glass_BaseX_B_180  = StrToFloatDef(Value["Glass Base_B_180"]["X"],0);
	s_StageNavi.Glass_BaseY_B_180  = StrToFloatDef(Value["Glass Base_B_180"]["Y"],0);
	s_StageNavi.Glass_BaseX_B_270  = StrToFloatDef(Value["Glass Base_B_270"]["X"],0);
	s_StageNavi.Glass_BaseY_B_270  = StrToFloatDef(Value["Glass Base_B_270"]["Y"],0);

	s_StageNavi.FL_OffsetX = StrToFloatDef(Value["FLOFFSET"]["X"], 0);
	s_StageNavi.FL_OffsetY = StrToFloatDef(Value["FLOFFSET"]["Y"], 0);
	s_StageNavi.FR_OffsetX = StrToFloatDef(Value["FROFFSET"]["X"], 0);
	s_StageNavi.FR_OffsetY = StrToFloatDef(Value["FROFFSET"]["Y"], 0);
	s_StageNavi.RL_OffsetX = StrToFloatDef(Value["RLOFFSET"]["X"], 0);
	s_StageNavi.RL_OffsetY = StrToFloatDef(Value["RLOFFSET"]["Y"], 0);
	s_StageNavi.RR_OffsetX = StrToFloatDef(Value["RROFFSET"]["X"], 0);
	s_StageNavi.RR_OffsetY = StrToFloatDef(Value["RROFFSET"]["Y"], 0);

	int ChildCount = GetChildCount("DATASECTION|NAVI|SDPOS");

	String Header = "BL_";
	int Index = 1;

	for (int i = 1; i <= ChildCount; i++)
	{
		String Name = Header + IntToStr(Index);

		String CheckExist = GetAttribute("DATASECTION|NAVI|SDPOS",Name, "Name");

		if (CheckExist == "")
		{
			Header = "TS_";
			Index = 1;
			Name = "TS_" + IntToStr(Index);
		}

		s_StageNavi.SD_Pos[i-1].name       = GetAttribute("DATASECTION|NAVI|SDPOS",Name, "Name");
		s_StageNavi.SD_Pos[i-1].Type       = GetAttribute("DATASECTION|NAVI|SDPOS",Name, "Type");
		s_StageNavi.SD_Pos[i-1].posx       =   StrToFloatDef(GetAttribute("DATASECTION|NAVI|SDPOS",Name, "PosX"),0);
		s_StageNavi.SD_Pos[i-1].posy       =   StrToFloatDef(GetAttribute("DATASECTION|NAVI|SDPOS",Name, "PosY"),0);
		s_StageNavi.SD_Pos[i-1].sizex	   =   StrToFloatDef(GetAttribute("DATASECTION|NAVI|SDPOS",Name, "SizeX"),0);
		s_StageNavi.SD_Pos[i-1].sizey      =   StrToFloatDef(GetAttribute("DATASECTION|NAVI|SDPOS",Name, "SizeY"),0);
		s_StageNavi.SD_Pos[i-1].GlassShape =   GetAttribute("DATASECTION|NAVI|SDPOS",Name, "GlassShape");

		if( s_StageNavi.SD_Pos[i-1].Type == "BL" )
		{
			s_StageNavi.SD_Pos[i-1].IO         = s_StageNavi.SD_Pos[i-1].name.SubString( s_StageNavi.SD_Pos[i-1].name.Pos("_")+1 , s_StageNavi.SD_Pos[i-1].name.Length() );
		}
		Index++;
	}
}
//---------------------------------------------------------------------------

