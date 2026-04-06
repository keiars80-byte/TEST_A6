object FrmVCRKeyIn: TFrmVCRKeyIn
  Left = 442
  Top = 352
  BorderStyle = bsSingle
  Caption = 'VCR Key In'
  ClientHeight = 272
  ClientWidth = 349
  Color = clBtnFace
  Font.Charset = ANSI_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Arial'
  Font.Style = [fsBold]
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Scaled = False
  OnDestroy = FormDestroy
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 14
  object Label1: TLabel
    Left = 21
    Top = 121
    Width = 68
    Height = 15
    Caption = 'User VCR ID'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object Label3: TLabel
    Left = 21
    Top = 9
    Width = 105
    Height = 15
    Caption = 'VCR Reading Code'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object Label2: TLabel
    Left = 21
    Top = 65
    Width = 75
    Height = 15
    Caption = 'Host Glass ID'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object sbtnSource: TSpeedButton
    Left = 303
    Top = 142
    Width = 34
    Height = 27
    Caption = '<<'
    OnClick = sbtnSourceClick
  end
  object btnOk: TBitBtn
    Left = 16
    Top = 202
    Width = 103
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
  object btnCancel: TBitBtn
    Left = 125
    Top = 202
    Width = 103
    Height = 49
    Caption = 'Pass'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 1
    OnClick = btnCancelClick
  end
  object BitBtn1: TBitBtn
    Left = 234
    Top = 202
    Width = 103
    Height = 49
    Caption = 'Buzzer Off'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 2
    OnClick = BitBtn1Click
  end
  object edtUserVCRCode: TEdit
    Left = 16
    Top = 142
    Width = 281
    Height = 22
    CharCase = ecUpperCase
    ImeName = 'Microsoft IME 2010'
    TabOrder = 3
  end
  object edtVCRCode: TEdit
    Left = 16
    Top = 30
    Width = 281
    Height = 22
    Enabled = False
    ImeName = 'Microsoft IME 2010'
    TabOrder = 4
  end
  object edtHostGlassId: TEdit
    Left = 16
    Top = 86
    Width = 281
    Height = 22
    Enabled = False
    ImeName = 'Microsoft IME 2010'
    TabOrder = 5
  end
  object tmrKeyInTimeOut: TTimer
    Enabled = False
    OnTimer = tmrKeyInTimeOutTimer
    Left = 304
    Top = 2
  end
end
