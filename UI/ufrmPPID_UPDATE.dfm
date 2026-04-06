object frmPPIDUpdate: TfrmPPIDUpdate
  Left = 0
  Top = 0
  Caption = 'PPID UPDATE'
  ClientHeight = 99
  ClientWidth = 518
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
  object btnUpdate: TButton
    Left = 8
    Top = 24
    Width = 193
    Height = 57
    Caption = 'UPDATE'
    TabOrder = 0
    OnClick = btnUpdateClick
  end
  object pnlMsg: TPanel
    Left = 248
    Top = 31
    Width = 185
    Height = 41
    Caption = 'NONE'
    TabOrder = 1
  end
  object tmrUpdate: TTimer
    Enabled = False
    Left = 480
    Top = 56
  end
end
