object frmModeChange: TfrmModeChange
  Left = 0
  Top = 0
  Caption = 'Maintenance Mode Change'
  ClientHeight = 348
  ClientWidth = 547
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
  object btnModeChange: TSpeedButton
    Left = 384
    Top = 72
    Width = 122
    Height = 45
    AllowAllUp = True
    GroupIndex = 104
    Caption = 'Door Interlock On'
    OnClick = btnModeChangeClick
  end
  object btnLock: TSpeedButton
    Left = 384
    Top = 21
    Width = 122
    Height = 45
    AllowAllUp = True
    GroupIndex = 104
    Caption = 'Door Interlock Off'
    OnClick = btnLockClick
  end
  object pnlDoorInterlock: TPanel
    Left = 23
    Top = 21
    Width = 345
    Height = 49
    Caption = '1. Door Lock  Status : '
    ParentBackground = False
    TabOrder = 0
  end
  object pnlMaintModeSwitchStatus: TPanel
    Left = 23
    Top = 76
    Width = 345
    Height = 49
    Caption = '2. Maintenance Switch Status :'
    ParentBackground = False
    TabOrder = 1
  end
  object PageControl1: TPageControl
    Left = 23
    Top = 131
    Width = 498
    Height = 198
    ActivePage = TabSheet1
    TabOrder = 2
    object TabSheet1: TTabSheet
      Caption = '->Maintenane Mode'
      object pnlMaintModeSwitch: TPanel
        Left = 24
        Top = 32
        Width = 221
        Height = 25
        Caption = '1. Mode Switch Turn Right'
        ParentBackground = False
        TabOrder = 0
      end
      object pnlMaintDoorInterlock: TPanel
        Left = 24
        Top = 63
        Width = 221
        Height = 25
        Caption = '2. Door Interlock Off'
        ParentBackground = False
        TabOrder = 1
      end
      object pnlMaintDoor: TPanel
        Left = 24
        Top = 94
        Width = 221
        Height = 25
        Caption = '3. Door Open'
        ParentBackground = False
        TabOrder = 2
      end
    end
    object TabSheet2: TTabSheet
      Caption = '->Operation Mode'
      ImageIndex = 1
      object pnlAutoModeDoor: TPanel
        Left = 24
        Top = 32
        Width = 221
        Height = 25
        Caption = '1. Door Close'
        ParentBackground = False
        TabOrder = 0
      end
      object pnlAutoDoorInterlock: TPanel
        Left = 24
        Top = 63
        Width = 221
        Height = 25
        Caption = '2. Door Interlock On'
        ParentBackground = False
        TabOrder = 1
      end
      object pnlAutoModeSwitch: TPanel
        Left = 24
        Top = 94
        Width = 221
        Height = 25
        Caption = '3. Mode Switch Turn Left'
        ParentBackground = False
        TabOrder = 2
      end
    end
  end
  object tmrMonitor: TTimer
    OnTimer = tmrMonitorTimer
    Left = 423
    Top = 108
  end
end
