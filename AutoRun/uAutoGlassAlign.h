//---------------------------------------------------------------------------

#ifndef uAutoGlassAlignH
#define uAutoGlassAlignH
//---------------------------------------------------------------------------

#include "uJobDataList.h"

/**
    @brief Vision search ½ÇÆÐ½Ã search ¿µ¿ªÀ» ÀúÀåÇÏ±â À§ÇÑ ±¸Á¶Ã¼
*/

struct _SearchAreaPos
{
    float XOffset;
    float YOffset;
};

/**
	@brief Glass Align µ¿ÀÛÀ» À§ÇÑ Class
*/

class _AutoGlassAlign
{
private :
	TCriticalSection 	*CRAlign;
	/**
        @brief Search ¿µ¿ªÀ» Ã³¸®ÇÏ±â À§ÇÑ List
        _SearchAreaPos ±¸Á¶Ã¼¸¦ ÀúÀåÇÑ´Ù.
        @See _SearchAreaPos
        @see LoadSeachArea
    */

	TList *SearchAreaList;
	int  FLSearchIndex;
	int  RLSearchIndex;

	bool SearchOffset(int Index, float &XOffset, float &YOffset);

    bool FLSearchFlag;
	bool RLSearchFlag;

	int glass;
	int  AlignTry;
	String AlignType;

private:
	float LeftAlignPosX, LeftAlignPosY;
    float RightAlignPosX, RightAlignPosY;

	float AreaSearchOriginX, AreaSearchOriginY;

    float flxOffset, flyOffset;
    float rlxOffset, rlyOffset;

	int   VisionDiff;
	float ThetaValue;
	bool FLX_Mov_Flag;
	bool RLX_Mov_Flag;
	bool FLY_Mov_Flag;
	bool RLY_Mov_Flag;
	bool MovingFlag;

	bool  AlignFocusSkip;
	float RLOffsetX;
	float RLOffsetY;
	float AlignJudge;

	int AlignAngle;
	String ThetaAngle;

	float FLAlignPosX, FLAlignPosY;
	float RLAlignPosX, RLAlignPosY;

	// JJangse 2018.07.04 : Image FTP->NETDrive Change
	String FLImgPath;
	String FLImgFName;
	String RLImgPath;
	String RLImgFName;

	int AlignRetryCnt;
	int AlignTryCnt;

	void FileCopy(String ImagePath, String ImageFileName);

	void ChangeStageBase();
    //-----------------------------------------

public :
	_AutoGlassAlign();
    ~_AutoGlassAlign();

	void LoadSeachArea();

    /**
        @brief align recipe Name ¿¡ ÇØ´çÇÏ´Â ÆÄÀÏÀÌ ÀÖ´ÂÁö È®ÀÎ

    */
    bool  CheckAlignRecipe(String Name);

    /**
        @brief °¢µµº° Index À§Ä¡ °ª
    */

	float GetStageAnglePos();


    /**
        @brief °¢µµº° Theata °ª
    */

	float GetThetaAnglePos();

    /**
        @brief align ½Ã Theta °ª ÀÌµ¿À» À§ÇÑ °è»êÀ» À§ÇÑ º¯¼ö, ±âÁ¸ 3 Head µ¿ÀÏÇÑ °ø½Ä »ç¿ë
    */
    float GetThetaAlign();

    /**
        @brief Glasss Align ÈÄ Á¤»ó ¿Ï·á½Ã True
    */

	bool AlignFinished;


public  :
    /**
        @brief FL 1 Head align , Glass align recipe ÀÛ¼º¶§ »ç¿ë
    */

	void _fastcall GlassAlignType1      (_JobData *Data) ;// 1 head  , 3 head °ú µ¿ÀÏ ¹æ½Ä

    /**
        @brief FL,RL 2 Head align , Auto µ¿ÀÛ¿¡¼­ »ç¿ë
    */
    void _fastcall GlassAlignType2      (_JobData *Data) ;// 2 head  , 4 head °ú µ¿ÀÏ ¹æ½Ä

	void _fastcall FLAreaSearch          (_JobData *Data) ;

	void _fastcall HeadPinAirBlow		(_JobData * Data);


    float   GetFLAlignMarkX();
    float   GetFLAlignMarkY();

	// Kevin Center Coordinate
	//--------------------------
	float   GetFLCenterX();
	float   GetFLCenterY();

	float   GetFRCenterX();
	float   GetFRCenterY();

	float   GetRLCenterX();
	float   GetRLCenterY();

	float   GetRRCenterX();
	float   GetRRCenterY();
	//---------------------------

	// Kevin Center Coordinate
	//----------------------------------------------------
	__property float  FLCenterX = { read = GetFLCenterX };
	__property float  FLCenterY = { read = GetFLCenterY };

	__property float  FRCenterX = { read = GetFRCenterX };
	__property float  FRCenterY = { read = GetFRCenterY };

	__property float  RLCenterX = { read = GetRLCenterX };
	__property float  RLCenterY = { read = GetRLCenterY };

	__property float  RRCenterX = { read = GetRRCenterX };
	__property float  RRCenterY = { read = GetRRCenterY };

	__property int    AlignCnt = {read = AlignTryCnt };
	// Kevin Center Coordinate----------------------------

	void LoadAlignData(String RecipeName);


};

extern _AutoGlassAlign *AutoGlassAlign;
#endif
