//---------------------------------------------------------------------------


#pragma hdrstop

#include "uXMLPPID_4Head2.h"
#include "uAutoGlassAlign.h"
#include "uCommon.h"
//---------------------------------------------------------------------------

#pragma package(smart_init)
_XMLPPID4Head2 *PPID;
_XMLPPID4Head2 *PPIDSetup ;
_XMLPPID4Head2 *PPIDSubSetup ;
_XMLPPID4Head2 *PPIDSubSetup1 ;
_XMLPPID4Head2 *PPIDUpdate;

void _XMLPPID4Head2::SetDataValue(String Category, String Name, String Attr, String Value)
{
	DefaultPath = "DATASECTION|" + Category;
	SetAttribute(DefaultPath, Name, Attr, Value);
}

String _XMLPPID4Head2::GetDataValue(String Category, String Name, String Attr)
{
	DefaultPath = "DATASECTION|" + Category;
	return GetAttribute(DefaultPath, Name, Attr);
}


void _XMLPPID4Head2::SetPropertyValue(String Category, String Name, String Attr, String Value)
{
	DefaultPath = "DATASECTION|" + Category;
	SetAttribute(DefaultPath, Name, Attr, Value);
}

String _XMLPPID4Head2::GetPropertyValue(String Category, String Name, String Attr)
{
	DefaultPath = "DATASECTION|" + Category;
	return GetAttribute(DefaultPath, Name, Attr);
}


void _XMLPPID4Head2::InitMeasurePoint()
{
	RecipeNode = GetNode("DATASECTION|MEASURE") ;
	RecipeNode = RecipeNode->FirstChildElement() ;
}

bool _XMLPPID4Head2::NextMesurePoint()
{
	while (RecipeNode != NULL)
    {
		RecipeNode = RecipeNode->NextSiblingElement() ;
		if (RecipeNode ==  NULL) return false;

		if (UpperCase(RecipeNode->Attribute("FL_CHECK")) == "TRUE") return true;
		if (UpperCase(RecipeNode->Attribute("FR_CHECK")) == "TRUE") return true;
		if (UpperCase(RecipeNode->Attribute("RL_CHECK")) == "TRUE") return true;
		if (UpperCase(RecipeNode->Attribute("RR_CHECK")) == "TRUE") return true;
	}
	return false;
}

void  _XMLPPID4Head2::SetRecipeAttr(AnsiString Attr ,  Variant Value)
{
	AnsiString tmpStr = VarToStr(Value);
	RecipeNode->SetAttribute(Attr.c_str(), tmpStr.c_str());
}

Variant _XMLPPID4Head2::GetRecipeAttr(AnsiString Attr)
{
	String data =RecipeNode->Attribute(Attr.c_str());
	data = Trim(data);
	return  data;
}

bool _XMLPPID4Head2::GetGroupXY(String Name, float &X, float &Y)
{
    String x, y;
    x = GetAttribute("DATASECTION|GROUP|POSITION" , Name, "X_Position") ;
    y = GetAttribute("DATASECTION|GROUP|POSITION" , Name, "Y_Position") ;

    if (x != "" && y != "")
    {
        X = StrToFloat(x);
        Y = StrToFloat(y);
        return true;
	}
    return false;
}

Variant _XMLPPID4Head2::FLGroupPosX()
{
	String Name = Recipe["FL"];

    bool   Check = Recipe["FL_CHECK"];

    Variant Ret;
    if (Check == false)
    {
        Ret = "AVOID";
        return Ret;
    }

   String tmp = Recipe["FLX"];

   if( tmp == "NONE" || tmp == "" )
   {
       return "ERROR";
   }

   float X = StrToFloat(Recipe["FLX"]);

    if (Check == true)
    {
		X = X + AutoGlassAlign->FLCenterX;
        return X;
	}

	return NULL;
}

Variant _XMLPPID4Head2::FLGroupPosY()
{
	String Name = Recipe["FL"];
	bool   Check = Recipe["FL_CHECK"];

	Variant Ret;
    if (Check == false)
    {
        Ret = "AVOID";
        return Ret;
    }

   String tmp = Recipe["FLY"];

   if( tmp == "NONE" || tmp == "" )
   {
       return "ERROR";
   }
	float Y = StrToFloat(Recipe["FLY"]);

    if (Check == true)
    {
		Y = Y + AutoGlassAlign->FLCenterY;
        return Y;
	}
	return NULL;
}

Variant _XMLPPID4Head2::FRGroupPosX()
{
	String Name = Recipe["FR"];
	bool   Check = Recipe["FR_CHECK"];

	Variant Ret;
    if (Check == false)
    {
        Ret = "AVOID";
        return Ret;
    }

   String tmp = Recipe["FRX"];

   if( tmp == "NONE" || tmp == "" )
   {
       return "ERROR";
   }

    float X = StrToFloat(Recipe["FRX"]);

    if (Check == true)
    {
		X = X + AutoGlassAlign->FRCenterX;
		return X;
	}
	return NULL;
}

Variant _XMLPPID4Head2::FRGroupPosY()
{
	String Name = Recipe["FR"];
	bool   Check = Recipe["FR_CHECK"];

	Variant Ret;
    if (Check == false)
    {
        Ret = "AVOID";
        return Ret;
    }

   String tmp = Recipe["FRY"];

   if( tmp == "NONE" || tmp == "" )
   {
       return "ERROR";
   }
	float Y = StrToFloat(Recipe["FRY"]);

    if (Check == true)
    {
		Y = Y + AutoGlassAlign->FRCenterY;
        return Y;
	}
	return NULL;
}

Variant _XMLPPID4Head2::RLGroupPosX()
{
	String Name = Recipe["RL"];
	bool   Check = Recipe["RL_CHECK"];

	Variant Ret;
	if (Check == false)
	{
        Ret = "AVOID";
		return Ret;
	}

   String tmp = Recipe["RLX"];

   if( tmp == "NONE" || tmp == "" )
   {
       return "ERROR";
   }
    float X = StrToFloat(Recipe["RLX"]);

	if (Check == true)
	{
		X = X + AutoGlassAlign->RLCenterX;
		return X;
	}
	return NULL;
}

Variant _XMLPPID4Head2::RLGroupPosY()
{
	String Name = Recipe["RL"];
	bool   Check = Recipe["RL_CHECK"];

	Variant Ret;
	if (Check == false)
    {
        Ret = "AVOID";
		return Ret;
    }


   String tmp = Recipe["RLY"];

   if( tmp == "NONE" || tmp == "" )
   {
	   return "ERROR";
   }
	float Y = StrToFloat(Recipe["RLY"]);

	if (Check == true)
	{
		Y = Y + AutoGlassAlign->RLCenterY;
		return Y;
	}
	return NULL;
}

Variant _XMLPPID4Head2::RRGroupPosX()
{
	String Name = Recipe["RR"];
	bool   Check = Recipe["RR_CHECK"];

	Variant Ret;
    if (Check == false)
    {
        Ret = "AVOID";
        return Ret;
    }


   String tmp = Recipe["RRX"];

   if( tmp == "NONE" || tmp == "" )
   {
       return "ERROR";
   }
    float X = StrToFloat(Recipe["RRX"]);

    if (Check == true)
    {
		X = X + AutoGlassAlign->RRCenterX;
        return X;
	}
	return NULL;
}

Variant _XMLPPID4Head2::RRGroupPosY()
{
	String Name = Recipe["RR"];
	bool   Check = Recipe["RR_CHECK"];

    Variant Ret;
    if (Check == false)
    {
        Ret = "AVOID";
        return Ret;
    }

   String tmp = Recipe["RRY"];

   if( tmp == "NONE" || tmp == "" )
   {
       return "ERROR";
   }
	float Y = StrToFloat(Recipe["RRY"]);

    if (Check == true)
    {
        Y = Y + AutoGlassAlign->RRCenterY;
        return Y;
	}
	return NULL;
}

bool _XMLPPID4Head2::CheckExist()
{
    if (RecipeNode == NULL)
    {
        return false;
    }
    else
    {
        return true;
    }
}

Variant _XMLPPID4Head2::FLSubSitePosX(Variant X)
{
	String Name = Recipe["FL"];
	bool   Check = Recipe["FL_CHECK"];

    Variant Ret;
    if (Check == false)
    {
        Ret = "NONE";
        return Ret;
	}
	return NULL;
}

void _XMLPPID4Head2::InitSubSitePoint(String Name)
{
	AnsiString tmpName = "DATASECTION|SUBSITE|"  ;
	tmpName += Name;
	SubSiteNode = GetNode(tmpName);
	if( SubSiteNode )
	{
		SubSiteNode = SubSiteNode->FirstChildElement() ;
	}
}

bool _XMLPPID4Head2::  NextSubSite()
{
	SubSiteNode = SubSiteNode->NextSiblingElement();
	if (SubSiteNode == NULL) return false;
	return true;
}

void  _XMLPPID4Head2::SetSubSiteAttr(AnsiString Attr ,  Variant Value)
{
	AnsiString tmpStr = VarToStr(Value);
	SubSiteNode->SetAttribute(Attr.c_str(), tmpStr.c_str());
}

Variant _XMLPPID4Head2::GetSubSiteAttr(AnsiString Attr)
{
	String data = SubSiteNode->Attribute(Attr.c_str()) ;
	data = Trim(data);
	return  data;
}

bool _XMLPPID4Head2::GetGroupBLIO(String Name, String &BLIo)
{
    String tmpblIO;
    tmpblIO = GetAttribute("DATASECTION|GROUP|POSITION" , Name, "BLIO") ;

	BLIo = tmpblIO;
	
	if (tmpblIO != "" )
    {
		if (tmpblIO != "")
        {
            return true;
        }
        return false;
    }
	return false;
}
//----------------------------------------------------------------------------
// JJangse 2018.06.03 : Recipe List Request Modify
String _XMLPPID4Head2::GetVersion(String ppid)
{
	String sVersion = "";
	String Path		= "";

//	Path = ExtractFilePath(Application->ExeName);
	Path = "PPID\\" + ppid + ".xml";
	PPIDSubSetup1->Open(Path);

	sVersion = GetAttribute("DATASECTION|GENERAL|BASIC" , "Revision", "Value");

	return sVersion;
}
//----------------------------------------------------------------------------

//. 7/1/2014 사용하는 곳이 없음.
bool _XMLPPID4Head2::CheckMeasurePointValid(String &Msg)
{
	return false;
//	_di_IXMLNode tmpNode = xmlDocument->DocumentElement;
//    tmpNode = tmpNode->ChildNodes->FindNode("DATASECTION");
//	tmpNode = tmpNode->ChildNodes->FindNode("MEASURE");
//
//	for (int i = 0; i < tmpNode->ChildNodes->Count ; i++)
//	{
//		_di_IXMLNode childNode = tmpNode->ChildNodes->Nodes[i];
//
//		bool   Check = childNode->Attributes["FL_CHECK"];
//		if (Check == true)
//		{
//			if (childNode->Attributes["FL"]   == "" )
//			{
//				Msg = "Invalid FL No : " + childNode->Attributes["Name"];
//				return false;
//			}
//
//			if (CheckPositionData(childNode->Attributes["FLX"])  == false )
//			{
//				Msg = "Invalid FLX data : " + childNode->Attributes["Name"];;
//				return false;
//			}
//
//			if (CheckPositionData(childNode->Attributes["FLY"])  == false )
//			{
//				Msg = "Invalid FLY data : " + childNode->Attributes["Name"];;
//				return false;
//			}
//
//		}
//
//		Check = childNode->Attributes["FR_CHECK"];
//		if (Check == true)
//		{
//			if (childNode->Attributes["FR"]   == "" )
//			{
//				Msg = "Invalid FR No : "+ childNode->Attributes["Name"];;
//				return false;
//			}
//			if (CheckPositionData(childNode->Attributes["FRX"])  == false )
//			{
//				Msg = "Invalid FRX data : "+ childNode->Attributes["Name"];;
//				return false;
//			}
//
//			if (CheckPositionData(childNode->Attributes["FRY"])  == false )
//			{
//				Msg = "Invalid FRY data : "+ childNode->Attributes["Name"];;
//				return false;
//			}
//
//		}
//
//		Check = childNode->Attributes["RL_CHECK"];
//		if (Check == true)
//		{
//			if (childNode->Attributes["RL"]   == "" )
//			{
//				Msg = "Invalid RLY data : "+ childNode->Attributes["Name"];;
//				return false;
//			}
//			if (CheckPositionData(childNode->Attributes["RLX"])  == false )
//			{
//				Msg = "Invalid RLY data : "+ childNode->Attributes["Name"];;
//				return false;
//			}
//			if (CheckPositionData(childNode->Attributes["RLY"])  == false )
//			{
//				Msg = "Invalid RLY data : "+ childNode->Attributes["Name"];;
//				return false;
//			}
//
//		}
//
//		Check = childNode->Attributes["RR_CHECK"];
//		if (Check == true)
//		{
//			if (childNode->Attributes["RR"]   == "" )
//			{
//				Msg = "Invalid RRY data : "+ childNode->Attributes["Name"];;
//				return false;
//			}
//			if (CheckPositionData(childNode->Attributes["RRX"])  == false )
//			{
//				Msg = "Invalid RRX data : "+ childNode->Attributes["Name"];;
//				return false;
//			}
//			if (CheckPositionData(childNode->Attributes["RRY"])  == false )
//			{
//				Msg = "Invalid RRY data : "+ childNode->Attributes["Name"];;
//				return false;
//			}
//		}
//	}
//	return true;
}

bool _XMLPPID4Head2::CheckPositionData(String Pos)
{
	try
	{
		StrToFloat(Pos.Trim());
		return true;
	}
	catch(...)
	{
		return false;
    }
}

void _XMLPPID4Head2::InitGlassTegPos()
{
	RecipeOpen = false;
	while(  s_StageNavi.GlassTegPos->Count )
	{
		delete (S_TEG_POS*) s_StageNavi.GlassTegPos->Items[0];
		s_StageNavi.GlassTegPos->Delete(0);
	}

	 s_StageNavi.GlassTegPos->Clear();
}

void _XMLPPID4Head2::LoadGlassTegPos()
{
	RecipeOpen = false;

	TiXmlElement*  GeneralNode ;
	TiXmlElement*  tmpNode;

	GeneralNode = GetNode("DATASECTION|GROUP|POSITION");

	GeneralNode = GeneralNode->FirstChildElement() ;
	while (GeneralNode != NULL)
	{

		S_TEG_POS* tmp = new S_TEG_POS;

		AnsiString data1 = GeneralNode->Attribute("Name");
		AnsiString data2 = GeneralNode->Attribute("X_Position");
		AnsiString data3 = GeneralNode->Attribute("Y_Position");
		AnsiString data6 = GeneralNode->Attribute("BLIO");
		AnsiString data7 = GeneralNode->Attribute("TEMP");
		AnsiString data8 = GeneralNode->Attribute("HCTYPE");

		tmp->TegName = data1;

		// Kevin Center Coordinate
		tmp->PosX    = StrToFloatDef(data2,0);
		tmp->PosY 	 = StrToFloatDef(data3,0);

		tmp->BLIO	 = data6;
		tmp->HCUse	 = data7;
		tmp->HCType	 = data8;

		if( data6 != "" ) tmp->BLUse = "Y";
		else			  tmp->BLUse = "N";

		tmp->RunDone = false;
		tmp->RunReady = false;
		tmp->RunMeawaite = false;

		s_StageNavi.GlassTegPos->Add((void*)tmp);

		GeneralNode = GeneralNode->NextSiblingElement();
    }

	GeneralNode = GetNode("DATASECTION|MEASURE");

	GeneralNode = GeneralNode->FirstChildElement() ;

	int j = 0;
	String FLNo = "";
	String FRNo = "";
	String RLNo = "";
	String RRNo = "";
	String FLCheck = "";
	String FRCheck = "";
	String RLCheck = "";
	String RRCheck = "";

	MeaCnt = 0;

	while (GeneralNode != NULL)
	{
		j = 0;
		S_TEG_POS* tegpos;

		while( j < s_StageNavi.GlassTegPos->Count )
		{
			tegpos = (S_TEG_POS*)s_StageNavi.GlassTegPos->Items[j];

			FLNo 	= GeneralNode->Attribute("FL");
			FLCheck = GeneralNode->Attribute("FL_CHECK");

			FRNo 	= GeneralNode->Attribute("FR");
			FRCheck = GeneralNode->Attribute("FR_CHECK");

			RLNo 	= GeneralNode->Attribute("RL");
			RLCheck = GeneralNode->Attribute("RL_CHECK");

			RRNo 	= GeneralNode->Attribute("RR");
			RRCheck = GeneralNode->Attribute("RR_CHECK");

			if( tegpos->TegName == FLNo && FLCheck == "True"       )
			{
				tegpos->RunReady = true;
				MeaCnt++;
			}
			if( tegpos->TegName == FRNo && FRCheck == "True"       )
			{
				tegpos->RunReady = true;
				MeaCnt++;
			}
			if(tegpos->TegName == RLNo && RLCheck == "True"       )
			{
				tegpos->RunReady = true;
				MeaCnt++;
			}
			if( tegpos->TegName == RRNo && RRCheck == "True"       )
			{
				tegpos->RunReady = true;
				MeaCnt++;
			}

			++j;
		}

		GeneralNode = GeneralNode->NextSiblingElement();
	}

	RecipeOpen = true;
}


int _XMLPPID4Head2::GroupCount()
{
	int count = GetChildCount("DATASECTION|GROUP|POSITION") ;
	return count;
}

void _XMLPPID4Head2::FirstGroup()
{
	GroupNode = GetNode("DATASECTION|GROUP|POSITION") ;
	GroupNode = GroupNode->FirstChildElement() ;
}

AnsiString _XMLPPID4Head2::GetGroupAttr(AnsiString AttrName)
{
	if (GroupNode == NULL) return "";
	AnsiString tmp = GroupNode->Attribute(AttrName.c_str() )       ;
	return tmp;
}

void _XMLPPID4Head2::SetGroupAttr(AnsiString AttrName,AnsiString Value)
{
	if (GroupNode == NULL) return ;
	GroupNode->SetAttribute(AttrName.c_str() ,Value.c_str())       ;
}

bool _XMLPPID4Head2::GroupNextSibling()
{
	GroupNode = GroupNode->NextSiblingElement();
	if (GroupNode == NULL) return false;
	return true;
}

bool _XMLPPID4Head2::MeasureNextSibling()
{
	RecipeNode = RecipeNode->NextSiblingElement();
	if (RecipeNode == NULL) return false;
	return true;
}

bool _XMLPPID4Head2::AddGroup()
{
	TiXmlElement    *tmpNode = AddItem("DATASECTION|GROUP|POSITION","DATA");

	GroupNode  = tmpNode;
	if (GroupNode == NULL) return false;
	return true;
}

int _XMLPPID4Head2::RecipeCount()
{
	int count = GetChildCount("DATASECTION|MEASURE") ;
	return count;
}

void _XMLPPID4Head2::InitRecipe()
{
	RecipeNode = GetNode("DATASECTION|MEASURE") ;
	RecipeNode = RecipeNode->FirstChildElement() ;
}

bool _XMLPPID4Head2::AddMeasure()
{

	TiXmlElement    *tmpNode = AddItem("DATASECTION|MEASURE","DATA");

	RecipeNode  = tmpNode;
	if (RecipeNode == NULL) return false;
	return true;
}

bool _XMLPPID4Head2::AddSubSite(String SiteName)
{

	TiXmlElement    *tmpNode = AddItem("DATASECTION|SUBSITE|"+SiteName,"DATA");

	SubSiteNode  = tmpNode;
	if (SubSiteNode == NULL) return false;
	return true;
}

int _XMLPPID4Head2::SubSiteCount(AnsiString SubSiteName)
{

	String tmpName = "DATASECTION|SUBSITE|" ;
	tmpName += SubSiteName;

	int count = GetChildCount( tmpName ) ;
	return count;

}

void _XMLPPID4Head2::GetBLEnableValue(TStringList *lst)
{

	lst->Clear();

	int Count = GetChildCount("DATASECTION|BACKLIGHT") ;

	int index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
	    String Nit = GetAttribute("DATASECTION|BACKLIGHT"  , "NO" + IntToStr(index), "Value") ;

		String Check = GetAttribute("DATASECTION|BACKLIGHT"  , "NO" + IntToStr(index), "Enable") ;
		if (UpperCase(Check) == "TRUE" )
		{
			lst->Add(Trim(Nit));
		}
		index++;
	}
}

void _XMLPPID4Head2::GetTSEnableValue(TStringList *lst)
{

	lst->Clear();

	int Count = GetChildCount("DATASECTION|TEMPERATURE") ;

	int index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
		String Nit = GetAttribute("DATASECTION|TEMPERATURE"  , "NO" + IntToStr(index), "Value") ;

		String Check = GetAttribute("DATASECTION|TEMPERATURE"  , "NO" + IntToStr(index), "Enable") ;
		if (UpperCase(Check) == "TRUE" )
		{
			lst->Add(Trim(Nit));
		}
		index++;
	}
}


void _XMLPPID4Head2::GetMultiEnableValue(TStringList *blLst,TStringList *tsLst )
{
	blLst->Clear();
	tsLst->Clear();

	int Count = GetChildCount("DATASECTION|MULTI") ;

	int index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
//		String Nit = GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "BL") ;
		String Nit = GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "TL") ;
		String Temp = GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "Temp") ;

		String Check = GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "Enable") ;

		if (UpperCase(Check) == "TRUE" )
		{
			blLst->Add(Trim(Nit));
			tsLst->Add(Trim(Temp));

		}
		index++;
	}

}

void _XMLPPID4Head2::GetTLEnableValue(TStringList *lst)
{

	lst->Clear();

	int Count = GetChildCount("DATASECTION|TOPLIGHT") ;

	int index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
		String Eng = GetAttribute("DATASECTION|TOPLIGHT"  , "NO" + IntToStr(index), "Value") ;
		String Type = GetAttribute("DATASECTION|TOPLIGHT"  , "NO" + IntToStr(index), "Type") ;
		String Check = GetAttribute("DATASECTION|TOPLIGHT"  , "NO" + IntToStr(index), "Enable") ;

		if (UpperCase(Check) == "TRUE" )
		{
			lst->Add(Trim(Eng + "," + Type));
		}
		index++;
	}
}
//-----------------------------------------------------------------------------

void _XMLPPID4Head2::GetBLMultiEnableValue(TStringList *lst)
{
	lst->Clear();

	int Count = GetChildCount("DATASECTION|BACKLIGHT") ;

	int index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
		String Nit = GetAttribute("DATASECTION|BACKLIGHT"  , "NO" + IntToStr(index), "Value") ;

		String Check = GetAttribute("DATASECTION|BACKLIGHT"  , "NO" + IntToStr(index), "Enable") ;
		if (UpperCase(Check) == "TRUE" )
		{
			lst->Add(Trim(Nit));
		}
		index++;
	}

	Count = GetChildCount("DATASECTION|MULTI") ;

	index = 1;
	for (int i = 0 ; i < Count ; i++)
	{
		String Nit = GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "BL") ;
		String Check = GetAttribute("DATASECTION|MULTI"  , "NO" + IntToStr(index), "Enable") ;

		if (UpperCase(Check) == "TRUE" )
		{

			bool find = false;
			for (int j =0 ; j < lst->Count ; j++)
			{
				if (lst->Strings[j] == Nit) {find = true;break;}
			}

			if (find == false) 	lst->Add(Trim(Nit));
		}
		index++;
	}
}

