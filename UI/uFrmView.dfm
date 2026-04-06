object frmView: TfrmView
  Left = 0
  Top = 0
  ActiveControl = PageControl1
  BorderIcons = [biMinimize, biMaximize]
  Caption = 'View'
  ClientHeight = 736
  ClientWidth = 732
  Color = clBtnFace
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
  object PageControl1: TPageControl
    Left = 0
    Top = 8
    Width = 732
    Height = 729
    ActivePage = tbStage
    PopupMenu = PopupMenu1
    Style = tsFlatButtons
    TabOrder = 0
    OnChange = PageControl1Change
    object tbStage: TTabSheet
      Caption = 'Stage'
    end
    object tbNavigator: TTabSheet
      Caption = 'Navigator'
      ImageIndex = 1
    end
    object tbFlow: TTabSheet
      Caption = 'Flow'
      ImageIndex = 2
      TabVisible = False
    end
    object tbEtc: TTabSheet
      Caption = 'Utility'
      ImageIndex = 3
    end
    object TabSheet2: TTabSheet
      Caption = 'Camera'
      ImageIndex = 4
      TabVisible = False
    end
    object tbSensorStatus: TTabSheet
      Caption = 'SensorStatus'
      ImageIndex = 5
    end
    object tbClampSensor: TTabSheet
      Caption = 'ClampSensor'
      ImageIndex = 6
    end
  end
  object PopupMenu1: TPopupMenu
    Left = 544
    Top = 16
    object SetDefault1: TMenuItem
      Caption = 'Set Default'
      OnClick = SetDefault1Click
    end
  end
end
