object FrmVCRReadingFail: TFrmVCRReadingFail
  Left = 0
  Top = 0
  BorderIcons = []
  Caption = 'VCR Reading Fail'
  ClientHeight = 229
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
  object lbledtVCRKeyIn: TLabeledEdit
    Left = 32
    Top = 94
    Width = 281
    Height = 27
    EditLabel.Width = 48
    EditLabel.Height = 13
    EditLabel.Caption = 'VCR Code'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ImeName = 'Microsoft IME 2003'
    ParentFont = False
    TabOrder = 0
  end
  object btnOk: TBitBtn
    Left = 32
    Top = 164
    Width = 457
    Height = 49
    Caption = 'Ok'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 1
    OnClick = btnOkClick
  end
  object BitBtn1: TBitBtn
    Left = 506
    Top = 83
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
  object pnTitle: TPanel
    Left = 0
    Top = 0
    Width = 635
    Height = 65
    Align = alTop
    BevelKind = bkFlat
    Caption = 'VCR Reading fail ( Key-In )'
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
  object Button1: TButton
    Left = 504
    Top = 164
    Width = 105
    Height = 49
    Caption = 'PASS'
    TabOrder = 4
    OnClick = Button1Click
  end
end
