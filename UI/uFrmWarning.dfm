object frmWarning: TfrmWarning
  Left = 0
  Top = 0
  Caption = 'Warning'
  ClientHeight = 462
  ClientWidth = 534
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
  object pnTitle: TPanel
    Left = 0
    Top = 0
    Width = 534
    Height = 65
    Align = alTop
    BevelKind = bkFlat
    Caption = 'WARNING'
    Color = clInactiveCaption
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clHotLight
    Font.Height = -19
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentBackground = False
    ParentFont = False
    TabOrder = 0
  end
  object Panel1: TPanel
    Left = 0
    Top = 65
    Width = 534
    Height = 397
    Align = alClient
    TabOrder = 1
    object btnClose: TSpeedButton
      Left = 400
      Top = 332
      Width = 123
      Height = 41
      Caption = 'Confirm'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clBlue
      Font.Height = -16
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      OnClick = btnCloseClick
    end
    object pnlDate: TPanel
      Left = 140
      Top = 14
      Width = 120
      Height = 24
      BevelInner = bvLowered
      Caption = '2010-06-07 00:00:00'
      Color = 15717318
      ParentBackground = False
      TabOrder = 0
    end
    object Panel2: TPanel
      Left = 12
      Top = 14
      Width = 125
      Height = 24
      BevelInner = bvSpace
      BevelOuter = bvLowered
      Caption = 'Date'
      Color = clMoneyGreen
      ParentBackground = False
      TabOrder = 1
    end
    object Panel3: TPanel
      Left = 12
      Top = 40
      Width = 125
      Height = 24
      BevelInner = bvSpace
      BevelOuter = bvLowered
      Caption = 'Code'
      Color = clMoneyGreen
      ParentBackground = False
      TabOrder = 2
    end
    object pnlCode: TPanel
      Left = 140
      Top = 40
      Width = 120
      Height = 24
      BevelInner = bvLowered
      Caption = '2010-06-07 00:00:00'
      Color = 15717318
      ParentBackground = False
      TabOrder = 3
    end
    object Panel4: TPanel
      Left = 12
      Top = 73
      Width = 125
      Height = 24
      BevelInner = bvSpace
      BevelOuter = bvLowered
      Caption = 'Message'
      Color = clMoneyGreen
      ParentBackground = False
      TabOrder = 4
    end
    object lstMessage: TListBox
      Left = 140
      Top = 73
      Width = 383
      Height = 94
      Align = alCustom
      BevelInner = bvNone
      BevelOuter = bvNone
      Ctl3D = False
      ImeName = 'Microsoft IME 2003'
      ItemHeight = 13
      ParentCtl3D = False
      TabOrder = 5
    end
    object Panel5: TPanel
      Left = 12
      Top = 173
      Width = 125
      Height = 24
      BevelInner = bvSpace
      BevelOuter = bvLowered
      Caption = 'Action'
      Color = clMoneyGreen
      ParentBackground = False
      TabOrder = 6
    end
    object lstAction: TListBox
      Left = 140
      Top = 173
      Width = 383
      Height = 94
      Align = alCustom
      BevelInner = bvNone
      BevelOuter = bvNone
      Ctl3D = False
      ImeName = 'Microsoft IME 2003'
      ItemHeight = 13
      ParentCtl3D = False
      TabOrder = 7
    end
  end
end
