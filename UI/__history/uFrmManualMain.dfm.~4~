object frmManualMain: TfrmManualMain
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu, biMinimize]
  Caption = 'Manual Operation'
  ClientHeight = 675
  ClientWidth = 976
  Color = 8093052
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnDestroy = FormDestroy
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object sbtn_AVoid: TSpeedButton
    Left = 330
    Top = 592
    Width = 326
    Height = 82
    Caption = 'AVOID'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clBlue
    Font.Height = -27
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    OnClick = sbtn_AVoidClick
  end
  object btnAllStop: TSpeedButton
    Left = 2
    Top = 592
    Width = 326
    Height = 82
    Caption = 'ALL STOP'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clRed
    Font.Height = -27
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    OnClick = btnAllStopClick
  end
  object btnProbeCardUp: TSpeedButton
    Left = 658
    Top = 592
    Width = 314
    Height = 82
    Caption = 'ALL PIN UP'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clLime
    Font.Height = -27
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    OnClick = btnProbeCardUpClick
  end
  inline fmJogStageObject1: TfmJogStageObject
    Left = 659
    Top = 23
    Width = 311
    Height = 567
    Color = clBtnHighlight
    ParentBackground = False
    ParentColor = False
    TabOrder = 0
    ExplicitLeft = 659
    ExplicitTop = 23
    ExplicitWidth = 311
    ExplicitHeight = 567
    inherited pgLiftControl: TPageControl
      inherited TabSheet1: TTabSheet
        ExplicitLeft = 4
        ExplicitTop = 24
        ExplicitWidth = 298
        ExplicitHeight = 108
      end
      inherited TabSheet2: TTabSheet
        ExplicitLeft = 4
        ExplicitTop = 24
        ExplicitWidth = 298
        ExplicitHeight = 108
      end
    end
  end
  object PageControl1: TPageControl
    Left = 2
    Top = 2
    Width = 654
    Height = 588
    ActivePage = tbFront
    TabOrder = 1
    object tbFront: TTabSheet
      Caption = 'FRONT HEAD'
      inline fmHeadFR: TfmHeadObject
        Left = 0
        Top = 296
        Width = 646
        Height = 264
        Align = alBottom
        Color = clBtnHighlight
        ParentBackground = False
        ParentColor = False
        TabOrder = 0
        ExplicitTop = 296
        ExplicitWidth = 646
        inherited pnlXY: TPanel
          Color = clBtnHighlight
        end
      end
      inline fmHeadFL: TfmHeadObject
        Left = -2
        Top = 8
        Width = 642
        Height = 264
        Color = clBtnFace
        ParentBackground = False
        ParentColor = False
        TabOrder = 1
        ExplicitLeft = -2
        ExplicitTop = 8
      end
    end
    object tbRear: TTabSheet
      Caption = 'REAR HEAD'
      ImageIndex = 1
      inline fmHeadRL: TfmHeadObject
        Left = 0
        Top = 0
        Width = 646
        Height = 263
        Align = alTop
        Color = clBtnHighlight
        ParentBackground = False
        ParentColor = False
        TabOrder = 0
        ExplicitWidth = 646
        ExplicitHeight = 263
        inherited pnlXY: TPanel
          Color = clBtnHighlight
        end
      end
      inline fmHeadRR: TfmHeadObject
        Left = 0
        Top = 296
        Width = 646
        Height = 264
        Align = alBottom
        Color = clBtnHighlight
        ParentBackground = False
        ParentColor = False
        TabOrder = 1
        ExplicitTop = 296
        ExplicitWidth = 646
        inherited pnlXY: TPanel
          Color = clBtnHighlight
        end
      end
    end
  end
end
