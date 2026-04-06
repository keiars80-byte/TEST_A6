object FrmVCRMismatch: TFrmVCRMismatch
  Left = 0
  Top = 0
  BorderIcons = []
  Caption = 'VCR Mismatch'
  ClientHeight = 307
  ClientWidth = 635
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
  object btnOk: TBitBtn
    Left = 32
    Top = 252
    Width = 577
    Height = 49
    Caption = 'Ok'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 0
    OnClick = btnOkClick
  end
  object BitBtn1: TBitBtn
    Left = 506
    Top = 171
    Width = 103
    Height = 49
    Caption = 'Buzzer Off'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 1
    OnClick = BitBtn1Click
  end
  object rgrpOption: TRadioGroup
    Left = 32
    Top = 80
    Width = 577
    Height = 73
    Caption = 'Select Glass ID to use'
    Columns = 2
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ItemIndex = 0
    Items.Strings = (
      'Host Glass ID'
      'VCR ID')
    ParentFont = False
    TabOrder = 2
  end
  object pnTitle: TPanel
    Left = 0
    Top = 0
    Width = 635
    Height = 65
    Align = alTop
    BevelKind = bkFlat
    Caption = 'ALARM ( VCR Mismatch )'
    Color = clSkyBlue
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clRed
    Font.Height = -19
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentBackground = False
    ParentFont = False
    TabOrder = 3
  end
end
