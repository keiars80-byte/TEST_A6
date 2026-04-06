object frmScrap: TfrmScrap
  Left = 0
  Top = 0
  Caption = 'Job Data Remove'
  ClientHeight = 147
  ClientWidth = 367
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object btnScrap: TSpeedButton
    Left = 8
    Top = 97
    Width = 167
    Height = 33
    Caption = 'Report'
    OnClick = btnScrapClick
  end
  object SpeedButton3: TSpeedButton
    Left = 174
    Top = 97
    Width = 181
    Height = 33
    Caption = 'Cancel'
    OnClick = SpeedButton3Click
  end
  object Panel1: TPanel
    Left = 5
    Top = 61
    Width = 350
    Height = 30
    Alignment = taLeftJustify
    BevelOuter = bvNone
    Caption = '    START TIME'
    Color = clWhite
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clYellow
    Font.Height = -17
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentBackground = False
    ParentFont = False
    TabOrder = 0
    object pnlGlassID: TPanel
      Left = 169
      Top = 0
      Width = 181
      Height = 30
      BevelOuter = bvLowered
      Caption = 'Glass-01'
      Color = clBlack
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clLime
      Font.Height = -16
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 0
    end
    object Panel3: TPanel
      Left = 1
      Top = 0
      Width = 169
      Height = 30
      BevelOuter = bvLowered
      Caption = ' Glass ID'
      Color = clBlack
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWhite
      Font.Height = -16
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 1
      object SpeedButton2: TSpeedButton
        Left = 264
        Top = 128
        Width = 23
        Height = 22
      end
    end
  end
  object Panel2: TPanel
    Left = 413
    Top = 48
    Width = 163
    Height = 30
    BevelOuter = bvLowered
    Caption = 'RESON'
    Color = clBlack
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWhite
    Font.Height = -16
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentBackground = False
    ParentFont = False
    TabOrder = 1
    Visible = False
    object SpeedButton1: TSpeedButton
      Left = 264
      Top = 128
      Width = 23
      Height = 22
    end
  end
  object cbReson: TComboBox
    Left = 413
    Top = 18
    Width = 181
    Height = 24
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = []
    ImeName = 'Microsoft IME 2010'
    ParentFont = False
    TabOrder = 2
    Text = 'BK : BREAKAGE'
    Visible = False
    Items.Strings = (
      'BK : BREAKAGE'
      'LY : LOW PRODUCTION RATE'
      'EP : PROCESS SAMPLING'
      'IP : PROCESS ERROR SCRAP'
      'MQ : MQC GLASS SCRAP'
      'DM : DUMMY GLASS SCRAP'
      'BS : INPUT ERROR SCRAP'
      'OT : ETC')
  end
  object rgScrap: TRadioGroup
    Left = 8
    Top = 8
    Width = 347
    Height = 49
    Caption = 'Scrap/Unscrap'
    Columns = 2
    ItemIndex = 0
    Items.Strings = (
      'SCRAP'
      'UNSCRAP')
    TabOrder = 3
  end
end
