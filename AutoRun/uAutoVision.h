//---------------------------------------------------------------------------

#ifndef uAutoVisionH
#define uAutoVisionH
//---------------------------------------------------------------------------

#include "uJobDataList.h"
#include "uComm.hpp"

//---------------------------------------------------------------------------
#define MAX_CAMERA 10
#define PACKET_TERMINAL 'T'

#define cmrRL       0x00
#define cmrRR       0x01
#define cmrFL       0x02
#define cmrFR       0x03
#define cmrC5       0x04
#define cmrC6		0x05
#define cmrC7       0x06
#define cmrC8       0x07


struct S_ROUGHNESS_PARAM
{
	int iHead;
	String sMotorName;
	String sCameraReadyPos ;
	String sCameraStep;

	String sCameraPos;		//Shinbh 20200922	:	[Add] Camera Pos Save
	bool bCameraPosChk;

	int iCheckCount;
	TStringList* pLstCheckPosition;

};
extern S_ROUGHNESS_PARAM s_RoughnessParam;

enum _VisionMode
{
    vmsNone, vmsFocus, vmsDataPad, vmsGatePad, vmsPixelPad, vmsDataGroup
    , vmsGateGroup, vmsDataLineR, vmsGateLineR , vmsRecipe, vmsSaveImage
    , vmsCell, vmsAlign, vmsCmrChange, vmsIlluminator, vmsError
	, vmsFLGroup, vmsFRGroup, vmsRLGroup, vmsRRGroup
	, vmsGroup, vmsPad, vmsUMSearch
	, vmsSaveImageB  // Kevin add 2014.11.04 : Blob image Function
	, vmsSetBlob     // Kevin add 2014.11.04 : Blob image Function
	, vmsTegPin      // Kevin add 2014.11.05 : Pin Adjust Function
	, vmsScreenClear
	, vmsModelSave
};

struct _VisionStatus
{
    _VisionMode Mode;
    float XPos, YPos;

};
class _AutoVision
{

private :
	AnsiString RecipeName;
	AnsiString RcvBuffer;
    TpsmTminTCPServer   *PMServer;
	int Port;
	float FocusStart[MAX_CAMERA];
	int VisionTestCount;
	int FocusStep[10];
	TCriticalSection *CrSection;
	_VisionStatus VisionStatus[MAX_CAMERA];
	_VisionMode FGetMode(int CameraNo);

	// Kevin 2015.09.07 : Pin Auto Adjust
	bool XPinStopFlag;
	bool YPinStopFlag;
	AnsiString Direction, Old_Direction;
	int  PinSearchFailCount;

private :

	AnsiString SetCommand32(AnsiString vcmd, char CameraNo, int inch, AnsiString Value);
	AnsiString SetCommand108(AnsiString vcmd, char CameraNo, int inch, AnsiString Value);

	void Send(AnsiString cmd);

	void FSetXPos(int CameraNo, float value);
	float FGetXPos(int CameraNo);

	void FSetYPos(int CameraNo, float value);
	float FGetYPos(int CameraNo);

	void __fastcall PacketAnalsys(AnsiString VsnCmd);
	void __fastcall PMServerAccept(TObject *Sender, int Socket);
	void __fastcall PMServerData(TObject *Sender, int Socket);
	void __fastcall PMServerClose(TObject *Sender, int Socket);
	void __fastcall PMServerError(TObject *Sender, int Error, AnsiString Msg);

	void LoadConfig();

private :

	void _fastcall FLAlignMarkSearch(_JobData *Data);
	void _fastcall FRAlignMarkSearch(_JobData *Data);
	void _fastcall RLAlignMarkSearch(_JobData *Data);
	void _fastcall RRAlignMarkSearch(_JobData *Data);

	void _fastcall FLGroupSearch(_JobData *Data);
	void _fastcall FRGroupSearch(_JobData *Data);
	void _fastcall RLGroupSearch(_JobData *Data);
	void _fastcall RRGroupSearch(_JobData *Data);

	void _fastcall FLLinearPoint(_JobData *Data);
	void _fastcall FRLinearPoint(_JobData *Data);
	void _fastcall RLLinearPoint(_JobData *Data);
	void _fastcall RRLinearPoint(_JobData *Data);

	void _fastcall FLPadSearch(_JobData *Data);
	void _fastcall FRPadSearch(_JobData *Data);
	void _fastcall RLPadSearch(_JobData *Data);
	void _fastcall RRPadSearch(_JobData *Data);

	void _fastcall RecipeLoad(_JobData *Data);

	void _fastcall FLIlluminator(_JobData *Data);
	void _fastcall FRIlluminator(_JobData *Data);
	void _fastcall RLIlluminator(_JobData *Data);
	void _fastcall RRIlluminator(_JobData *Data);

	void _fastcall C5Illuminator(_JobData *Data);
	void _fastcall C6Illuminator(_JobData *Data);
	void _fastcall C7Illuminator(_JobData *Data);
	void _fastcall C8Illuminator(_JobData *Data);

	void _fastcall IlluminatorOn(_JobData *Data);
	void _fastcall IlluminatorOff(_JobData *Data);

	void _fastcall VCRIlluminatorOn(_JobData *Data);
	void _fastcall VCRIlluminatorOff(_JobData *Data);

	void _fastcall FLAutoFocus(_JobData *Data); // From Focus Ready
	void _fastcall FRAutoFocus(_JobData *Data); // From Focus Ready
	void _fastcall RLAutoFocus(_JobData *Data); // From Focus Ready
	void _fastcall RRAutoFocus(_JobData *Data); // From Focus Ready

	void _fastcall FLAutoFocus2(_JobData *Data); // From now position
	void _fastcall FRAutoFocus2(_JobData *Data); // From now position
	void _fastcall RLAutoFocus2(_JobData *Data); // From now position
	void _fastcall RRAutoFocus2(_JobData *Data); // From now position

	void _fastcall AutoFocus_RoughnessCheck(_JobData *Data); // From Focus Ready

	void _fastcall FLSaveImage(_JobData *Data);
	void _fastcall FRSaveImage(_JobData *Data);
	void _fastcall RLSaveImage(_JobData *Data);
	void _fastcall RRSaveImage(_JobData *Data);

	void _fastcall FLUMSearch(_JobData *Data);
	void _fastcall FRUMSearch(_JobData *Data);
	void _fastcall RLUMSearch(_JobData *Data);
	void _fastcall RRUMSearch(_JobData *Data);

	void _fastcall FLAlignMarkSearchAndMove(_JobData *Data);
	void _fastcall FRAlignMarkSearchAndMove(_JobData *Data);
	void _fastcall RLAlignMarkSearchAndMove(_JobData *Data);
	void _fastcall RRAlignMarkSearchAndMove(_JobData *Data);

	void _fastcall VisionRecipeLoad(_JobData *Data);

	// Kevin add 2014.11.04 : Blob image Function
	void _fastcall FLSaveImageB(_JobData *Data);
	void _fastcall FRSaveImageB(_JobData *Data);
	void _fastcall RLSaveImageB(_JobData *Data);
	void _fastcall RRSaveImageB(_JobData *Data);
	void _fastcall FLSetBlobImage(_JobData *Data);
	void _fastcall FRSetBlobImage(_JobData *Data);
	void _fastcall RLSetBlobImage(_JobData *Data);
	void _fastcall RRSetBlobImage(_JobData *Data);

	// Kevin add 2014.11.05 : Pin Adjust Function
	void _fastcall FLTEGPinSearch(_JobData *Data);
	void _fastcall FRTEGPinSearch(_JobData *Data);
	void _fastcall RLTEGPinSearch(_JobData *Data);
	void _fastcall RRTEGPinSearch(_JobData *Data);

	// Kevin add 2014.11.18 : Model Range & Search Range
	void _fastcall FLModelRange(_JobData* Data);
	void _fastcall FRModelRange(_JobData* Data);
	void _fastcall RLModelRange(_JobData* Data);
	void _fastcall RRModelRange(_JobData* Data);

	void _fastcall FLSearchRange(_JobData* Data);
	void _fastcall FRSearchRange(_JobData* Data);
	void _fastcall RLSearchRange(_JobData* Data);
	void _fastcall RRSearchRange(_JobData* Data);

	void _fastcall FLScreenClear(_JobData* Data);
	void _fastcall FRScreenClear(_JobData* Data);
	void _fastcall RLScreenClear(_JobData* Data);
	void _fastcall RRScreenClear(_JobData* Data);

	void _fastcall FLModelSave(_JobData* Data);
	void _fastcall FRModelSave(_JobData* Data);
	void _fastcall RLModelSave(_JobData* Data);
	void _fastcall RRModelSave(_JobData* Data);

	void _fastcall FLSetPinAdjust(_JobData* Data);
	void _fastcall FRSetPinAdjust(_JobData* Data);
	void _fastcall RLSetPinAdjust(_JobData* Data);
	void _fastcall RRSetPinAdjust(_JobData* Data);

	void _fastcall FLPinAdjust(_JobData* Data);
	void _fastcall FRPinAdjust(_JobData* Data);
	void _fastcall RLPinAdjust(_JobData* Data);
	void _fastcall RRPinAdjust(_JobData* Data);

	void _fastcall FLRegisterTEGPin(_JobData* Data);
	void _fastcall FRRegisterTEGPin(_JobData* Data);
	void _fastcall RLRegisterTEGPin(_JobData* Data);
	void _fastcall RRRegisterTEGPin(_JobData* Data);

    void _fastcall StageRoughnessCheck(_JobData* Data);

public :
	bool Connected;
	int m_nAutoDelay;

//	ROUGHNESS_PARAM
//	S_ROUGHNESS_PARAM s_RoughnessParam;
	TStringList* tmpList;
	int m_iTemp;
public :

	_AutoVision();
	~_AutoVision();

	void FSetMode(int CameraNo, _VisionMode value);
	void Open();

	__property  _VisionMode Mode[int CameraNo] = {write = FSetMode, read = FGetMode}; //Front Left axis view;
	__property  float XPos[int CameraNo] = {write = FSetXPos, read = FGetXPos}; //Front Left axis view;
	__property  float YPos[int CameraNo] = {write = FSetYPos, read = FGetYPos}; //Front Left axis view;


};
extern _AutoVision *AutoVision;
#endif
