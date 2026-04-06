object FrmIOScanAll: TFrmIOScanAll
  Left = 0
  Top = 0
  Caption = 'IO Board '#49828#52884
  ClientHeight = 514
  ClientWidth = 313
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object sbtnIOScan: TSpeedButton
    Left = 0
    Top = 0
    Width = 313
    Height = 57
    Caption = 'IO Scan'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    OnClick = sbtnIOScanClick
  end
  object lboxIOBoardList: TListBox
    Left = 0
    Top = 56
    Width = 209
    Height = 457
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ImeName = 'Microsoft IME 2010'
    ParentFont = False
    TabOrder = 0
  end
  object cboxBoardType: TComboBox
    Left = 215
    Top = 193
    Width = 93
    Height = 27
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ImeName = 'Microsoft IME 2010'
    ItemIndex = 0
    ParentFont = False
    TabOrder = 1
    Text = '16In'
    Items.Strings = (
      '16In'
      '16Out'
      '8In8Out')
  end
  object Panel3: TPanel
    Left = 215
    Top = 157
    Width = 93
    Height = 30
    Caption = #53440#51077
    Color = clGradientInactiveCaption
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentBackground = False
    ParentFont = False
    TabOrder = 2
  end
  object btnSet: TButton
    Left = 215
    Top = 226
    Width = 93
    Height = 63
    Caption = 'SET'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 3
    OnClick = btnSetClick
  end
end
