object FrmProcess: TFrmProcess
  Left = 0
  Top = 0
  BorderStyle = bsNone
  Caption = 'FrmProcess'
  ClientHeight = 65
  ClientWidth = 446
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
  object lblRunningProcessName: TLabel
    Left = 8
    Top = 13
    Width = 115
    Height = 13
    Caption = 'Running Porecess Name'
  end
  object pbarRunningProcess: TProgressBar
    Left = 8
    Top = 32
    Width = 433
    Height = 17
    TabOrder = 0
  end
  object tmrView: TTimer
    Enabled = False
    Interval = 200
    OnTimer = tmrViewTimer
    Left = 400
    Top = 8
  end
end
