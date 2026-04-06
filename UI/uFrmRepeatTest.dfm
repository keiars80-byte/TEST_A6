object FrmRepeatTest: TFrmRepeatTest
  Left = 0
  Top = 0
  Caption = 'Repeat Test'
  ClientHeight = 662
  ClientWidth = 448
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 72
    Top = 29
    Width = 71
    Height = 13
    Caption = 'Delay(Milli Sec)'
  end
  object Label2: TLabel
    Left = 216
    Top = 29
    Width = 67
    Height = 13
    Caption = 'Repeat Count'
  end
  object edtDelay: TEdit
    Left = 72
    Top = 48
    Width = 121
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 0
    Text = '1000'
  end
  object edtCount: TEdit
    Left = 216
    Top = 48
    Width = 121
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 1
    Text = '1'
  end
  object Button2: TButton
    Left = 72
    Top = 96
    Width = 129
    Height = 41
    Caption = 'Guide Push && Pull'
    TabOrder = 2
    OnClick = Button2Click
  end
  object Button3: TButton
    Left = 72
    Top = 168
    Width = 129
    Height = 41
    Caption = 'Align Push && Pull'
    TabOrder = 3
    OnClick = Button3Click
  end
  object Button5: TButton
    Left = 216
    Top = 96
    Width = 121
    Height = 41
    Caption = 'GuideAlign Up && Down'
    TabOrder = 4
    OnClick = Button5Click
  end
  object Button6: TButton
    Left = 216
    Top = 168
    Width = 121
    Height = 41
    Caption = 'GuideAlign Push && Pull'
    TabOrder = 5
    OnClick = Button6Click
  end
  object Button7: TButton
    Left = 72
    Top = 240
    Width = 129
    Height = 41
    Caption = 'Pre Align'
    TabOrder = 6
    OnClick = Button7Click
  end
  object sbtnStop: TButton
    Left = 216
    Top = 535
    Width = 121
    Height = 41
    Caption = 'Stop'
    TabOrder = 7
    OnClick = sbtnStopClick
  end
  object pnlCount: TPanel
    Left = 80
    Top = 534
    Width = 121
    Height = 41
    TabOrder = 8
  end
  object Button1: TButton
    Left = 216
    Top = 240
    Width = 121
    Height = 41
    Caption = 'Lift Up / Down'
    TabOrder = 9
    OnClick = Button1Click
  end
  object Button4: TButton
    Left = 72
    Top = 415
    Width = 129
    Height = 41
    Caption = 'Shutter Open / Close'
    TabOrder = 10
    OnClick = Button4Click
  end
  object Button8: TButton
    Left = 216
    Top = 416
    Width = 121
    Height = 41
    Caption = 'Index Start'
    TabOrder = 11
    OnClick = Button8Click
  end
  object Button9: TButton
    Left = 336
    Top = 487
    Width = 121
    Height = 41
    Caption = 'Index Stop'
    TabOrder = 12
    Visible = False
    OnClick = Button9Click
  end
  object Button10: TButton
    Left = 72
    Top = 472
    Width = 129
    Height = 41
    Caption = 'Make Load / Unload Start'
    TabOrder = 13
    OnClick = Button10Click
  end
  object Button11: TButton
    Left = 72
    Top = 304
    Width = 129
    Height = 41
    Caption = 'PreAlign_Whole'
    TabOrder = 14
    OnClick = Button11Click
  end
  object Button12: TButton
    Left = 216
    Top = 304
    Width = 121
    Height = 41
    Caption = 'PreAlign_Two'
    TabOrder = 15
    OnClick = Button12Click
  end
  object Button13: TButton
    Left = 72
    Top = 360
    Width = 129
    Height = 41
    Caption = 'PreAlign_OneHalf'
    TabOrder = 16
    OnClick = Button13Click
  end
  object Button14: TButton
    Left = 216
    Top = 360
    Width = 121
    Height = 41
    Caption = 'PreAlign_TwoHalf'
    TabOrder = 17
    OnClick = Button14Click
  end
  object tmrRun: TTimer
    Enabled = False
    Interval = 100
    OnTimer = tmrRunTimer
    Left = 376
    Top = 96
  end
  object tmrRun2: TTimer
    Enabled = False
    Interval = 100
    OnTimer = tmrRun2Timer
    Left = 384
    Top = 192
  end
end
