object FrmLogView: TFrmLogView
  Left = 0
  Top = 0
  BorderIcons = [biMinimize, biMaximize]
  Caption = 'Log'
  ClientHeight = 157
  ClientWidth = 710
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Scaled = False
  OnClose = FormClose
  OnDestroy = FormDestroy
  OnResize = FormResize
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object PageControl1: TPageControl
    Left = 0
    Top = 0
    Width = 710
    Height = 157
    ActivePage = tbException
    Align = alClient
    TabOrder = 0
    object pgEqpLog: TTabSheet
      Caption = 'Equipment'
      object memEqp: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = clWhite
        ImeName = '<???> ?? ??? (IME)'
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
    object pgVision: TTabSheet
      Caption = 'Vision'
      ImageIndex = 1
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object memVision: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = clWhite
        ImeName = '<???> ?? ??? (IME)'
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
    object pgTester: TTabSheet
      Caption = 'Tester'
      ImageIndex = 2
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object memTester: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = clWhite
        ImeName = '<???> ?? ??? (IME)'
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
    object pgIndexer: TTabSheet
      Caption = 'Indexer'
      ImageIndex = 3
      TabVisible = False
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object memIndexer: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = 8093052
        ImeName = '<???> ?? ??? (IME)'
        Lines.Strings = (
          'memEqp')
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
    object pgCIM: TTabSheet
      Caption = 'CIM'
      ImageIndex = 4
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object memCIM: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = clWhite
        ImeName = '<???> ?? ??? (IME)'
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
    object tbAlarmHistory: TTabSheet
      Caption = 'Alarm History'
      ImageIndex = 5
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object memAlarmHistory: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = clWhite
        ImeName = '<???> ?? ??? (IME)'
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
    object tbException: TTabSheet
      Caption = 'Exception'
      ImageIndex = 6
      object memException: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = clWhite
        ImeName = '<???> ?? ??? (IME)'
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
    object tbAllLog: TTabSheet
      Caption = 'All Log'
      ImageIndex = 7
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object memAllLog: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = clWhite
        ImeName = '<???> ?? ??? (IME)'
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
    object tbMCC: TTabSheet
      Caption = 'MCC'
      ImageIndex = 8
      TabVisible = False
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object memMCC: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = clWhite
        ImeName = '<???> ?? ??? (IME)'
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
    object tbTime: TTabSheet
      Caption = 'Time'
      ImageIndex = 9
      TabVisible = False
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object memTime: TMemo
        Left = 0
        Top = 0
        Width = 702
        Height = 129
        Align = alClient
        Color = clWhite
        ImeName = '<???> ?? ??? (IME)'
        ReadOnly = True
        ScrollBars = ssVertical
        TabOrder = 0
      end
    end
  end
end
