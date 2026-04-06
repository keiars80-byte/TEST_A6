object frmUserManager: TfrmUserManager
  Left = 0
  Top = 0
  Caption = 'User Manager'
  ClientHeight = 380
  ClientWidth = 518
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnDestroy = FormDestroy
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object PageControl1: TPageControl
    Left = 0
    Top = 0
    Width = 518
    Height = 380
    ActivePage = tbPassword
    Align = alClient
    TabOrder = 0
    object tbPassword: TTabSheet
      Caption = 'Password'
      ImageIndex = 1
      object pnlEngId: TPanel
        Left = 10
        Top = 25
        Width = 122
        Height = 23
        BevelInner = bvLowered
        Caption = 'User ID'
        Color = 14719354
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWhite
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object edtUserID: TEdit
        Left = 138
        Top = 26
        Width = 121
        Height = 22
        Ctl3D = False
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ImeName = '??? ?? ??? (IME 2000)'
        ParentCtl3D = False
        ParentFont = False
        TabOrder = 1
      end
      object Panel1: TPanel
        Left = 10
        Top = 54
        Width = 122
        Height = 23
        BevelInner = bvLowered
        Caption = 'Password'
        Color = 14719354
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWhite
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 2
      end
      object edtPassword: TEdit
        Left = 138
        Top = 54
        Width = 121
        Height = 22
        Ctl3D = False
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ImeName = '??? ?? ??? (IME 2000)'
        ParentCtl3D = False
        ParentFont = False
        PasswordChar = '*'
        TabOrder = 3
      end
      object Button1: TButton
        Left = 278
        Top = 23
        Width = 75
        Height = 25
        Caption = 'Change'
        TabOrder = 4
        OnClick = Button1Click
      end
      object Panel2: TPanel
        Left = 10
        Top = 83
        Width = 122
        Height = 23
        BevelInner = bvLowered
        Caption = 'Password Confirm'
        Color = 14719354
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWhite
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 5
      end
      object edtConfirm: TEdit
        Left = 138
        Top = 82
        Width = 121
        Height = 22
        Ctl3D = False
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ImeName = '??? ?? ??? (IME 2000)'
        ParentCtl3D = False
        ParentFont = False
        PasswordChar = '*'
        TabOrder = 6
      end
    end
  end
end
