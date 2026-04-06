object FrmIOAdd: TFrmIOAdd
  Left = 0
  Top = 0
  Caption = 'IO Board '#52628#44032
  ClientHeight = 166
  ClientWidth = 409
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
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 409
    Height = 49
    Align = alTop
    Caption = #50500#47000' '#48264#54840' '#51077#47141#52285#50640' '#52628#44032#54624' Board '#48264#54840#47484' '#51077#47141#54616#44256' '#53440#51077#51012' '#49440#53469#54616#49464#50836
    Color = clGradientInactiveCaption
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentBackground = False
    ParentFont = False
    TabOrder = 0
  end
  object btnAdd: TButton
    Left = 275
    Top = 77
    Width = 75
    Height = 63
    Caption = 'ADD'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 1
    OnClick = btnAddClick
  end
  object Panel2: TPanel
    Left = 59
    Top = 77
    Width = 75
    Height = 30
    Caption = #48264#54840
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
  object edtBoardNo: TEdit
    Left = 59
    Top = 113
    Width = 75
    Height = 27
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ImeName = 'Microsoft IME 2010'
    ParentFont = False
    TabOrder = 3
    Text = '1'
  end
  object cboxBoardType: TComboBox
    Left = 140
    Top = 113
    Width = 101
    Height = 27
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ImeName = 'Microsoft IME 2010'
    ItemIndex = 0
    ParentFont = False
    TabOrder = 4
    Text = '16In'
    Items.Strings = (
      '16In'
      '16Out'
      '8In8Out')
  end
  object Panel3: TPanel
    Left = 140
    Top = 77
    Width = 101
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
    TabOrder = 5
  end
end
