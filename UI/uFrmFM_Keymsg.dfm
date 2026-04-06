object frmPMKeyMsg: TfrmPMKeyMsg
  Left = 0
  Top = 0
  Caption = 'PM Message'
  ClientHeight = 141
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
  object btnClose: TButton
    Left = 8
    Top = 96
    Width = 619
    Height = 37
    Caption = 'Close'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 0
    OnClick = btnCloseClick
  end
  object Panel1: TPanel
    Left = 18
    Top = 8
    Width = 603
    Height = 81
    Caption = #45236#48512' '#46608#45716' '#50808#48512#50640' Maint Key'#47484' '#51109#52265#54616#50668' '#49324#50857#54616#49884#44592' '#48148#46989#45768#45796'.'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clRed
    Font.Height = -19
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 1
  end
end
