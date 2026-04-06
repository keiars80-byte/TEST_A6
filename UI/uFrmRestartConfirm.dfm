object FrmRestartConfirm: TFrmRestartConfirm
  Left = 0
  Top = 0
  Caption = 'Restart Confirmaion'
  ClientHeight = 257
  ClientWidth = 561
  Color = 8158587
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object sbtnRecovery: TSpeedButton
    Left = 15
    Top = 142
    Width = 130
    Height = 55
    Caption = 'Recovery'
    Font.Charset = ANSI_CHARSET
    Font.Color = clBlack
    Font.Height = -13
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    OnClick = sbtnRecoveryClick
  end
  object sbtnRetest: TSpeedButton
    Left = 144
    Top = 142
    Width = 130
    Height = 55
    Caption = 'Retest'
    Font.Charset = ANSI_CHARSET
    Font.Color = clBlack
    Font.Height = -13
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    OnClick = sbtnRetestClick
  end
  object sbtnClose: TSpeedButton
    Left = 402
    Top = 142
    Width = 130
    Height = 55
    Caption = 'Close'
    Font.Charset = ANSI_CHARSET
    Font.Color = clBlack
    Font.Height = -13
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    OnClick = sbtnCloseClick
  end
  object sbtnResume: TSpeedButton
    Left = 273
    Top = 142
    Width = 130
    Height = 55
    Caption = 'Continue'
    Font.Charset = ANSI_CHARSET
    Font.Color = clBlack
    Font.Height = -13
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    OnClick = sbtnResumeClick
  end
  object sbtnSendLED: TSpeedButton
    Left = 15
    Top = 198
    Width = 130
    Height = 55
    Caption = 'Send Lot End'
    Font.Charset = ANSI_CHARSET
    Font.Color = clBlack
    Font.Height = -13
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    OnClick = sbtnSendLEDClick
  end
  object pnlGrid: TPanel
    Left = 0
    Top = 0
    Width = 561
    Height = 123
    Align = alTop
    BevelOuter = bvNone
    Color = 3815994
    ParentBackground = False
    TabOrder = 0
    object pnlMeaInfor: TPanel
      Left = 0
      Top = 0
      Width = 561
      Height = 23
      Align = alTop
      BevelOuter = bvNone
      Caption = 'Glass Information'
      Color = 8158587
      Font.Charset = ANSI_CHARSET
      Font.Color = clWhite
      Font.Height = -13
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 0
    end
    object Panel20: TPanel
      Left = 0
      Top = 23
      Width = 561
      Height = 25
      Align = alTop
      Alignment = taLeftJustify
      BevelOuter = bvNone
      Caption = '    START TIME'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clYellow
      Font.Height = -17
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 1
      object pnlCSTSeqNo: TPanel
        Left = 303
        Top = 0
        Width = 258
        Height = 25
        Align = alRight
        BevelOuter = bvLowered
        Color = 3815994
        Font.Charset = ANSI_CHARSET
        Font.Color = clLime
        Font.Height = -16
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object Panel22: TPanel
        Left = 0
        Top = 0
        Width = 303
        Height = 25
        Align = alClient
        BevelOuter = bvLowered
        Caption = 'Cassette Sequence No'
        Color = 3815994
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -16
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 1
      end
    end
    object Panel23: TPanel
      Left = 0
      Top = 48
      Width = 561
      Height = 25
      Align = alTop
      Alignment = taLeftJustify
      BevelOuter = bvNone
      Caption = '    START TIME'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clYellow
      Font.Height = -17
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 2
      object pnlJobSeqNo: TPanel
        Left = 303
        Top = 0
        Width = 258
        Height = 25
        Align = alRight
        BevelOuter = bvLowered
        Color = 3815994
        Font.Charset = ANSI_CHARSET
        Font.Color = clLime
        Font.Height = -16
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object Panel25: TPanel
        Left = 0
        Top = 0
        Width = 303
        Height = 25
        Align = alClient
        BevelOuter = bvLowered
        Caption = 'Slot Sequence No'
        Color = 3815994
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -16
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 1
      end
    end
    object Panel29: TPanel
      Left = 0
      Top = 98
      Width = 561
      Height = 25
      Align = alTop
      Alignment = taLeftJustify
      BevelOuter = bvNone
      Caption = '    START TIME'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clYellow
      Font.Height = -17
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 3
      object pnlPPID: TPanel
        Left = 303
        Top = 0
        Width = 258
        Height = 25
        Align = alRight
        BevelOuter = bvLowered
        Color = 3815994
        Font.Charset = ANSI_CHARSET
        Font.Color = clLime
        Font.Height = -16
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object Panel31: TPanel
        Left = 0
        Top = 0
        Width = 303
        Height = 25
        Align = alClient
        BevelOuter = bvLowered
        Caption = '  PPID'
        Color = 3815994
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -16
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 1
      end
    end
    object Panel32: TPanel
      Left = 0
      Top = 73
      Width = 561
      Height = 25
      Align = alTop
      Alignment = taLeftJustify
      BevelOuter = bvNone
      Caption = '    START TIME'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clYellow
      Font.Height = -17
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 4
      object Panel34: TPanel
        Left = 0
        Top = 0
        Width = 303
        Height = 25
        Align = alClient
        BevelOuter = bvLowered
        Caption = 'Glass ID'
        Color = 3815994
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -16
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object pnlGlassID: TPanel
        Left = 303
        Top = 0
        Width = 258
        Height = 25
        Align = alRight
        BevelOuter = bvLowered
        Color = 3815994
        Font.Charset = ANSI_CHARSET
        Font.Color = clLime
        Font.Height = -16
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 1
      end
    end
  end
  object chkPointSkip: TCheckBox
    Left = 272
    Top = 125
    Width = 131
    Height = 17
    Caption = 'CONTINUE POINT SKIP'
    TabOrder = 1
  end
  object tmrBtnView: TTimer
    Enabled = False
    Interval = 200
    OnTimer = tmrBtnViewTimer
    Left = 456
    Top = 16
  end
end
