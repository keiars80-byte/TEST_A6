//---------------------------------------------------------------------------

#include <vcl.h>
#include "uCommon.h"
#pragma hdrstop

#include "uFrmLinearStatus.h"
#include <memory>         // INI Files
#include <inifiles.hpp>   // INI Files
#include "uThrScheduler.h"
#include "uHWEngineObject.h"
#include "uXMLPosData.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfrmLinearStatus *frmLinearStatus;
//---------------------------------------------------------------------------
__fastcall TfrmLinearStatus::TfrmLinearStatus(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TfrmLinearStatus::FormShow(TObject *Sender)
{

    String path = ExtractFilePath(Application->ExeName) + "ini\\" + "System.ini";

    std::auto_ptr <TIniFile > iniF(new TIniFile(path));

    this->Left   =  iniF->ReadInteger (this->Name , "LEFT"  , 0);
    this->Top    =  iniF->ReadInteger (this->Name , "TOP"   , 400);
    this->Width  =  iniF->ReadInteger (this->Name , "WIDTH" , 720  );
    this->Height =  iniF->ReadInteger (this->Name , "HEIGHT"    , 195  );

//  ControlRounded(pnlPixelSafe,20);
//  ControlRounded(pnlDataSafe,20);
//  ControlRounded(pnlGateSafe,20);
//  ControlRounded(pnlDataCameraPull,20);
//  ControlRounded(pnlDataCameraPush,20);

    tmrMonitor->Enabled = true;

}
//---------------------------------------------------------------------------
void __fastcall TfrmLinearStatus::FormClose(TObject *Sender,
        TCloseAction &Action)
{
    Action = caFree;
}
//---------------------------------------------------------------------------
void __fastcall TfrmLinearStatus::FormDestroy(TObject *Sender)
{
    frmLinearStatus = NULL;
}
//---------------------------------------------------------------------------
void __fastcall TfrmLinearStatus::tmrMonitorTimer(TObject *Sender)
{

//    if (HWEngine->IsMoving["LIN_DATA_X"] == true
//            || HWEngine->IsMoving["LIN_DATA_Y"] == true     )
//        pnlDataAxis->Brush->Color = clYellow;

//    else  pnlDataAxis->Brush->Color = clWhite;

    pnlRearGantry->Color = clSkyBlue;
    if (HWEngine->IsMoving["REAR_LEFT_HEAD"]    == true) pnlRearGantry->Color = clLime  ;
    if (HWEngine->IsMoving["REAR_RIGHT_HEAD"]   == true) pnlRearGantry->Color = clLime  ;
    if (HWEngine->IsMoving["REAR_GANTRY"]       == true) pnlRearGantry->Color = clLime  ;

    pnlFrontGantry->Color = clSkyBlue;
    if (HWEngine->IsMoving["FRONT_LEFT_HEAD"]   == true) pnlFrontGantry->Color = clLime ;
    if (HWEngine->IsMoving["FRONT_RIGHT_HEAD"]  == true) pnlFrontGantry->Color = clLime ;
    if (HWEngine->IsMoving["FRONT_GANTRY"]      == true) pnlFrontGantry->Color = clLime ;


//    if (HWEngine->OnOff["DATA_CAMERA_PUSH_CHECK"] == ioOn ) pnlDataCameraPush->Brush->Color = clLime ;
//    else pnlDataCameraPush->Brush->Color = clRed ;
//    if (HWEngine->OnOff["DATA_CAMERA_PULL_CHECK"] == ioOn ) pnlDataCameraPull->Brush->Color = clLime ;
//    else pnlDataCameraPull->Brush->Color = clRed ;
//    if (HWEngine->OnOff["GATE_CAMERA_PUSH_CHECK"] == ioOn ) pnlGateCameraPush->Brush->Color = clLime ;
//    else pnlGateCameraPush->Brush->Color = clRed ;
//    if (HWEngine->OnOff["GATE_CAMERA_PULL_CHECK"] == ioOn ) pnlGateCameraPull->Brush->Color = clLime ;
//    else pnlGateCameraPull->Brush->Color = clRed ;

    if (HWEngine->OnOff["DOOR_FRONT_LEFT"] == ioOn ) pnlLeftDoorOpen->Brush->Color = clLime ;
    else pnlLeftDoorOpen->Brush->Color = clRed ;
    if (HWEngine->OnOff["DOOR_FRONT_RIGHT"] == ioOn ) pnlRightDoorOpen->Brush->Color = clLime ;
    else pnlRightDoorOpen->Brush->Color = clRed ;


    if (HWEngine->OnOff["GLASS_EXIST_CHECK_1"] == ioOn ) shpGlassCheck1->Brush->Color = clLime ;
    else shpGlassCheck1->Brush->Color = clRed ;
    if (HWEngine->OnOff["GLASS_EXIST_CHECK_2"] == ioOn ) shpGlassCheck2->Brush->Color = clLime ;
    else shpGlassCheck2->Brush->Color = clRed ;
    if (HWEngine->OnOff["GLASS_EXIST_CHECK_3"] == ioOn ) shpGlassCheck3->Brush->Color = clLime ;
    else shpGlassCheck3->Brush->Color = clRed ;
    if (HWEngine->OnOff["GLASS_EXIST_CHECK_4"] == ioOn ) shpGlassCheck4->Brush->Color = clLime ;
    else shpGlassCheck4->Brush->Color = clRed ;
    if (HWEngine->OnOff["GLASS_EXIST_CHECK_5"] == ioOn ) shpGlassCheck5->Brush->Color = clLime ;
    else shpGlassCheck5->Brush->Color = clRed ;
    if (HWEngine->OnOff["GLASS_EXIST_CHECK_6"] == ioOn ) shpGlassCheck6->Brush->Color = clLime ;
    else shpGlassCheck6->Brush->Color = clRed ;

    if (HWEngine->EdgeGet("FRONT_LEFT_PROBER", 3 ) == true) shpEdgeSensorFL->Brush->Color = clLime ;
    else shpEdgeSensorFL->Brush->Color = clRed ;


//  if (HWEngine->EdgeGet("FRONT_RIGHT_PROBER",1 ) == true) shpEdgeSensorFL->Brush->Color = clLime ;
//  else shpEdgeSensorFL->Brush->Color = clRed ;

    if (HWEngine->EdgeGet("FRONT_RIGHT_PROBER", 3 ) == true) shpEdgeSensorFR->Brush->Color = clLime ;
    else shpEdgeSensorFR->Brush->Color = clRed ;
//
//  if (HWEngine->EdgeGet("FRONT_RIGHT_PROBER",3 ) == true) shpEdgeSensorRL->Brush->Color = clLime ;
//  else shpEdgeSensorRL->Brush->Color = clRed ;
//
//  if (HWEngine->EdgeGet("FRONT_RIGHT_PROBER",4 ) == true) shpEdgeSensorRR->Brush->Color = clLime ;
//  else shpEdgeSensorRR->Brush->Color = clRed ;


    if (HWEngine->EdgeGet("REAR_LEFT_PROBER", 3 ) == true) shpEdgeSensorRL->Brush->Color = clLime ;
    else shpEdgeSensorRL->Brush->Color = clRed ;

    if (HWEngine->EdgeGet("REAR_RIGHT_PROBER", 3 ) == true) shpEdgeSensorRR->Brush->Color = clLime ;
    else shpEdgeSensorRR->Brush->Color = clRed ;

    if (HWEngine->EdgeGet("REAR_RIGHT_PROBER", 3 ) == true) shpEdgeSensorRR->Brush->Color = clLime ;
    else shpEdgeSensorRR->Brush->Color = clRed ;

    if (HWEngine->OnOff["FL_HEAD_SAFETY_POS"] == ioOn) pnlFLSafe->Color = clLime ;
    else pnlFLSafe->Color = clRed ;
    if (HWEngine->OnOff["FR_HEAD_SAFETY_POS"] == ioOn) pnlFRSafe->Color = clLime ;
    else pnlFRSafe->Color = clRed ;
    if (HWEngine->OnOff["RL_HEAD_SAFETY_POS"] == ioOn) pnlRLSafe->Color = clLime ;
    else pnlRLSafe->Color = clRed ;
    if (HWEngine->OnOff["RR_HEAD_SAFETY_POS"] == ioOn) pnlRRSafe->Color = clLime ;
    else pnlRRSafe->Color = clRed ;

//  SetFL_View();

}
//---------------------------------------------------------------------------

void TfrmLinearStatus:: ControlRounded(TWinControl *Control, int RoundPer )
{
    TRect R;
    HRGN rgn;

    R = Control->ClientRect ;
    rgn  = CreateRoundRectRgn(R.Left, R.Top, R.Right, R.Bottom, RoundPer, RoundPer);
    Control->Perform(EM_GETRECT, 0, (Longint ) &R) ;
    InflateRect(&R, - 4, - 4) ;
    Control->Perform(EM_SETRECTNP, 0, (Longint ) &R) ;
    SetWindowRgn(Control->Handle, rgn, true) ;

}


void TfrmLinearStatus::SetFL_View(double X, double Y, bool Value)
{
//
//  double XRatio, YRatio;
//  int nWidth, nHeight;
//
//  double XPos, YPos;
//  int nLeft, nTop;
//
//  nWidth = imgStage->Width;
//  nHeight= imgStage->Height;
//
////    XPos = s_LinLimitLock.Front_Left_PX;
////    YPos = s_LinLimitLock.Front_Left_PY;
//
//  XPos = StrToFloat(PosData->Value["LINEAR_AVOID"]["Left-Right" ]["Right"]);
//  YPos = StrToFloat(PosData->Value["LINEAR_AVOID"]["Front" ]["Gantry"]);
//  if(XPos <=0)
//  {
//      XPos = 1;
//  }
//  if(YPos <=0)
//  {
//      YPos =1;
//  }
//  XRatio = nWidth / XPos;
//  YRatio = nHeight / YPos;
//
//  //Linear um -> pixel move
//  XPos = X * XRatio;
//  YPos = Y * YRatio;
//
//  nLeft = RoundTo(XPos, 0) - (imgFrontLeft->Width/2);
//  nTop  = RoundTo(YPos, 0) + (imgFrontLeft->Height/2);
//  nTop = nHeight - nTop;
//
//  imgFrontLeft->Left = nLeft;
//  imgFrontLeft->Top = nTop;

}
void __fastcall TfrmLinearStatus::FormResize(TObject *Sender)
{

    if (Setup.Simulation == true)
    {
        String LogMsg;
        LogMsg.sprintf(L"Left:%d, Top : %d, Width : %d, Height : %d", this->Left
                       , this->Top , this->Width , this->Height) ;
        this->Caption = LogMsg;
    }


}
//---------------------------------------------------------------------------

