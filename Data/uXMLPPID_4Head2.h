//---------------------------------------------------------------------------

#ifndef uXMLPPID_4Head2H
#define uXMLPPID_4Head2H
//---------------------------------------------------------------------------
#include "uXMLDataObjectN.h"
#include <ComCtrls.hpp>
//---------------------------------------------------------------------------

class _XMLPPID4Head2 : public _XMLDataObjectN
{

private :
    void  SetDataValue (String Category, String Name , String Attr ,  String Value);
    String GetDataValue(String Category, String Name , String Attr );

    void  SetPropertyValue (String Category, String Name , String Attr ,  String Value);
    String GetPropertyValue(String Category, String Name , String Attr );

public :
    __property String   Value[String Category][String Name][String Attr]   = {write = SetDataValue            , read = GetDataValue    };
    __property String   Property[String Category][String Name][String Attr]   = {write = SetPropertyValue     , read = GetPropertyValue    };

private :
	TiXmlElement    *RecipeNode;
	TiXmlElement    *SubSiteNode;
	TiXmlElement    *GroupNode;
//	TiXmlElement    *MeasureNode;


	void  SetRecipeAttr(AnsiString Attr ,  Variant Value);
	Variant GetRecipeAttr(AnsiString Attr);

	void  SetSubSiteAttr(AnsiString Attr ,  Variant Value);
	Variant GetSubSiteAttr(AnsiString Attr);


	AnsiString GetGroupAttr(AnsiString AttrName)       ;
	void SetGroupAttr(AnsiString AttrName,AnsiString Value)    ;


public :
    void InitMeasurePoint();
    void InitSubSitePoint(String Name);

    bool  NextMesurePoint();
    bool  NextSubSite();

	__property Variant  	Recipe[AnsiString Attr]  = {write = SetRecipeAttr            , read = GetRecipeAttr    };
	__property Variant  	SubSite[AnsiString Attr]  = {write = SetSubSiteAttr          , read = GetSubSiteAttr    };
	__property AnsiString  	Group[AnsiString Attr]    = {write = SetGroupAttr         , read = GetGroupAttr      };

    bool GetGroupXY(String Name, float &X, float &Y);

    // Group
	Variant FLGroupPosX();
	Variant FLGroupPosY();

	Variant FRGroupPosX();
	Variant FRGroupPosY();

	Variant RLGroupPosX();
	Variant RLGroupPosY();

    Variant RRGroupPosX();
    Variant RRGroupPosY();

    // SubSite
    Variant FLSubSitePosX(Variant X);
    Variant FLSubSitePosY(Variant Y);

	Variant FRSubSitePosX(Variant X);
	Variant FRSubSitePosY(Variant Y);

	Variant RLSubSitePosX(Variant X);
	Variant RLSubSitePosY(Variant Y);

	Variant RRSubSitePosX(Variant X);
    Variant RRSubSitePosY(Variant Y);

    bool CheckExist();
    bool GetGroupBLIO(String Name, String &BLIo);

	bool CheckMeasurePointValid(String &Msg);

	bool CheckPositionData(String Pos);

	void InitGlassTegPos();
	void LoadGlassTegPos();

	bool RecipeOpen;

	int  GroupCount();
	void FirstGroup();
	bool GroupNextSibling();
	bool AddGroup();
	int  RecipeCount();
	void InitRecipe();

	bool AddMeasure();
	bool MeasureNextSibling();

	int  SubSiteCount(AnsiString SubSiteName);
	bool AddSubSite(String SiteName);

	void GetBLEnableValue(TStringList *lst) ;
	void GetTSEnableValue(TStringList *lst);
	void GetTLEnableValue(TStringList *lst);

	void GetMultiEnableValue(TStringList *blLst,TStringList *tsLst );
	void GetBLMultiEnableValue(TStringList *lst);

	// JJangse 2018.06.03 : Recipe List Request Modify
	String GetVersion(String ppid);
	//

	int MeaCnt;
};
//---------------------------------------------------------------------------
extern _XMLPPID4Head2 *PPID;
extern _XMLPPID4Head2 *PPIDSetup ;
extern _XMLPPID4Head2 *PPIDSubSetup ;
extern _XMLPPID4Head2 *PPIDSubSetup1 ;
extern _XMLPPID4Head2 *PPIDUpdate;
//---------------------------------------------------------------------------
#endif
