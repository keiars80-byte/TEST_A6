object frmFTPTest: TfrmFTPTest
  Left = 0
  Top = 0
  Caption = 'frmFTPTest'
  ClientHeight = 220
  ClientWidth = 175
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object Button1: TButton
    Left = 48
    Top = 16
    Width = 75
    Height = 25
    Caption = 'ListAdd FL'
    TabOrder = 0
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 48
    Top = 187
    Width = 75
    Height = 25
    Caption = 'UpLoad'
    TabOrder = 1
    OnClick = Button2Click
  end
  object Button3: TButton
    Left = 48
    Top = 47
    Width = 75
    Height = 25
    Caption = 'ListAdd FR'
    TabOrder = 2
    OnClick = Button3Click
  end
  object Button4: TButton
    Left = 48
    Top = 78
    Width = 75
    Height = 25
    Caption = 'ListAdd RL'
    TabOrder = 3
    OnClick = Button4Click
  end
  object Button5: TButton
    Left = 48
    Top = 109
    Width = 75
    Height = 25
    Caption = 'ListAdd RR'
    TabOrder = 4
    OnClick = Button5Click
  end
  object Button6: TButton
    Left = 48
    Top = 135
    Width = 75
    Height = 25
    Caption = 'Connect'
    TabOrder = 5
    OnClick = Button6Click
  end
end
