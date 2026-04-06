object frmTesterControl: TfrmTesterControl
  Left = 0
  Top = 0
  Caption = 'Tester Control'
  ClientHeight = 627
  ClientWidth = 622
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
  object btnStart: TSpeedButton
    Left = 435
    Top = 520
    Width = 81
    Height = 32
    Caption = 'Start'
    OnClick = btnStartClick
  end
  object btnStop: TSpeedButton
    Left = 536
    Top = 520
    Width = 81
    Height = 32
    Caption = 'Stop'
    OnClick = btnStopClick
  end
  object btnLoad: TSpeedButton
    Left = 238
    Top = 522
    Width = 81
    Height = 32
    Caption = 'Load'
    OnClick = btnLoadClick
  end
  object btnSave: TSpeedButton
    Left = 337
    Top = 520
    Width = 81
    Height = 32
    Caption = 'Save'
    OnClick = btnSaveClick
  end
  object sbtnDummyLoad: TSpeedButton
    Left = 139
    Top = 520
    Width = 81
    Height = 32
    Caption = 'Dummy Load'
    OnClick = sbtnDummyLoadClick
  end
  object pgTester: TPageControl
    Left = 139
    Top = 27
    Width = 478
    Height = 487
    ActivePage = tbGlassStart
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = []
    ParentFont = False
    TabOrder = 0
    object tbLotStart: TTabSheet
      Caption = 'Lot Data'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -13
      Font.Name = 'Tahoma'
      Font.Style = []
      ImageIndex = 5
      ParentFont = False
      TabVisible = False
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object GroupBox1: TGroupBox
        Left = 3
        Top = 4
        Width = 330
        Height = 354
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
      end
    end
    object tbGlassStart: TTabSheet
      Caption = 'Glass Data'
      ImageIndex = 6
      object GroupBox2: TGroupBox
        Left = 3
        Top = 1
        Width = 464
        Height = 452
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        object Panel35: TPanel
          Left = 3
          Top = 69
          Width = 100
          Height = 23
          Caption = 'LOTID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object edtLOTID: TEdit
          Left = 106
          Top = 69
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 1
        end
        object edtGLASSID: TEdit
          Left = 107
          Top = 119
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 2
        end
        object Panel9: TPanel
          Left = 3
          Top = 119
          Width = 100
          Height = 23
          Caption = 'GLASSID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 3
        end
        object Panel36: TPanel
          Left = 3
          Top = 44
          Width = 100
          Height = 23
          Caption = 'OPERID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 4
        end
        object edtOPERID: TEdit
          Left = 107
          Top = 44
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 5
        end
        object edtGLASS_CODE: TEdit
          Left = 337
          Top = 69
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 6
        end
        object Panel6: TPanel
          Left = 234
          Top = 69
          Width = 100
          Height = 23
          Caption = 'GLASS CODE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 7
        end
        object Panel5: TPanel
          Left = 3
          Top = 166
          Width = 111
          Height = 23
          Caption = 'JUDGE CODE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 8
        end
        object edtJUDGE_CODE: TEdit
          Left = 120
          Top = 166
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 9
        end
        object edtGRADE_CODE: TEdit
          Left = 120
          Top = 191
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 10
        end
        object Panel37: TPanel
          Left = 3
          Top = 216
          Width = 111
          Height = 23
          Caption = 'PROC FLAG'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 11
        end
        object Panel4: TPanel
          Left = 3
          Top = 94
          Width = 100
          Height = 23
          Caption = 'PPID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 12
        end
        object edtPPID: TEdit
          Left = 106
          Top = 94
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 13
        end
        object edtPRODID: TEdit
          Left = 107
          Top = 19
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 14
        end
        object Panel66: TPanel
          Left = 3
          Top = 19
          Width = 100
          Height = 23
          Caption = 'PRODID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 15
        end
        object edtPROC_FLAG: TEdit
          Left = 120
          Top = 216
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 16
        end
        object Panel7: TPanel
          Left = 3
          Top = 391
          Width = 111
          Height = 23
          Caption = 'SKIP_FLAG'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 17
        end
        object edtSKIP_FLAG: TEdit
          Left = 120
          Top = 391
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 18
        end
        object Panel39: TPanel
          Left = 3
          Top = 366
          Width = 111
          Height = 23
          Caption = 'INSPECT_FLAG'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 19
        end
        object edtINSPECT_FLAG: TEdit
          Left = 120
          Top = 366
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 20
        end
        object edtINLINE_EQDATA: TEdit
          Left = 120
          Top = 416
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 21
        end
        object Panel60: TPanel
          Left = 3
          Top = 416
          Width = 111
          Height = 23
          Caption = 'INLINE EQ DATA'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 22
        end
        object Panel61: TPanel
          Left = 3
          Top = 291
          Width = 111
          Height = 23
          Caption = 'GLASS TYPE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 23
        end
        object edtGLASS_TYPE: TEdit
          Left = 120
          Top = 291
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 24
        end
        object Panel63: TPanel
          Left = 3
          Top = 341
          Width = 111
          Height = 23
          Caption = 'PROC_COUNT'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 25
        end
        object edtPROC_COUNT: TEdit
          Left = 120
          Top = 341
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 26
        end
        object Panel65: TPanel
          Left = 3
          Top = 316
          Width = 111
          Height = 23
          Caption = 'LOT CODE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 27
        end
        object edtLOT_CODE: TEdit
          Left = 120
          Top = 316
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 28
        end
        object Panel69: TPanel
          Left = 234
          Top = 19
          Width = 100
          Height = 23
          Caption = 'CST SEQ NO'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 29
        end
        object edtCST_SEQNO: TEdit
          Left = 338
          Top = 19
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 30
        end
        object edtSLOT_POS: TEdit
          Left = 337
          Top = 94
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 31
        end
        object edtSLOT_SEQNO: TEdit
          Left = 338
          Top = 44
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 32
        end
        object Panel70: TPanel
          Left = 234
          Top = 44
          Width = 100
          Height = 23
          Caption = 'SLOT_SEQ NO'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 33
        end
        object Panel71: TPanel
          Left = 234
          Top = 94
          Width = 100
          Height = 23
          Caption = 'SLOT POS'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 34
        end
        object edtCUT_SEQNO: TEdit
          Left = 337
          Top = 119
          Width = 122
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 35
        end
        object Panel72: TPanel
          Left = 234
          Top = 119
          Width = 100
          Height = 23
          Caption = 'CUT SEQ NO'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 36
        end
        object Panel73: TPanel
          Left = 3
          Top = 191
          Width = 111
          Height = 23
          Caption = 'GRADE CODE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 37
        end
        object edtSIZE_CODE: TEdit
          Left = 120
          Top = 241
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 38
        end
        object Panel74: TPanel
          Left = 3
          Top = 241
          Width = 111
          Height = 23
          Caption = 'SIZE CODE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 39
        end
        object edtTHICK_CODE: TEdit
          Left = 120
          Top = 266
          Width = 341
          Height = 24
          ImeName = 'Microsoft IME 2010'
          TabOrder = 40
        end
        object Panel75: TPanel
          Left = 3
          Top = 266
          Width = 111
          Height = 23
          Caption = 'THICK CODE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 41
        end
      end
    end
    object tbMeasurement: TTabSheet
      Caption = 'Measure'
      ImageIndex = 6
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object chkMea1: TCheckBox
        Left = 16
        Top = 8
        Width = 65
        Height = 17
        Caption = 'Head 1'
        TabOrder = 0
      end
      object chkMea2: TCheckBox
        Left = 83
        Top = 8
        Width = 65
        Height = 17
        Caption = 'Head 2'
        TabOrder = 1
      end
      object chkMea3: TCheckBox
        Left = 151
        Top = 8
        Width = 65
        Height = 17
        Caption = 'Head 3'
        TabOrder = 2
      end
      object chkMea4: TCheckBox
        Left = 215
        Top = 8
        Width = 65
        Height = 17
        Caption = 'Head 4'
        TabOrder = 3
      end
      object pgMeasure: TPageControl
        Left = 3
        Top = 69
        Width = 429
        Height = 304
        ActivePage = TabSheet1
        TabOrder = 4
        object TabSheet1: TTabSheet
          Caption = 'Head1'
          ExplicitLeft = 5
          ExplicitTop = 0
          ExplicitWidth = 0
          ExplicitHeight = 0
          object GroupBox3: TGroupBox
            Left = 5
            Top = 4
            Width = 320
            Height = 262
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            TabOrder = 0
            object Panel2: TPanel
              Left = 11
              Top = 70
              Width = 140
              Height = 27
              Caption = 'Group No'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 0
            end
            object edtGroupNo1: TEdit
              Left = 160
              Top = 71
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 1
              Text = '1'
            end
            object Panel3: TPanel
              Left = 11
              Top = 100
              Width = 140
              Height = 27
              Caption = 'Sub Site'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 2
            end
            object edtSubSiteNo1: TEdit
              Left = 160
              Top = 101
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 3
              Text = '1'
            end
            object Panel8: TPanel
              Left = 11
              Top = 131
              Width = 140
              Height = 27
              Caption = 'X'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 4
            end
            object edtXPos1: TEdit
              Left = 160
              Top = 132
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 5
              Text = '0'
            end
            object Panel10: TPanel
              Left = 11
              Top = 162
              Width = 140
              Height = 27
              Caption = 'Y'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 6
            end
            object edtYPos1: TEdit
              Left = 160
              Top = 163
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 7
              Text = '0'
            end
            object Panel11: TPanel
              Left = 11
              Top = 193
              Width = 140
              Height = 27
              Caption = 'Temperature'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 8
            end
            object edtTemp1: TEdit
              Left = 160
              Top = 194
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 9
              Text = '0'
            end
            object Panel12: TPanel
              Left = 11
              Top = 224
              Width = 140
              Height = 27
              Caption = 'Back Light'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 10
            end
            object edtBackLight1: TEdit
              Left = 160
              Top = 225
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 11
              Text = '0'
            end
            object edtPanelID01: TEdit
              Left = 160
              Top = 11
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 12
              Text = '01'
            end
            object Panel1: TPanel
              Left = 11
              Top = 9
              Width = 140
              Height = 27
              Caption = 'Panel ID'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 13
            end
            object Panel59: TPanel
              Left = 11
              Top = 40
              Width = 140
              Height = 27
              Caption = 'Panel Size'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 14
            end
            object edtMeaPanelSize01: TEdit
              Left = 160
              Top = 41
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 15
              Text = '01'
            end
          end
        end
        object TabSheet2: TTabSheet
          Caption = 'Head2'
          ImageIndex = 1
          ExplicitLeft = 0
          ExplicitTop = 0
          ExplicitWidth = 0
          ExplicitHeight = 0
          object GroupBox4: TGroupBox
            Left = 5
            Top = 5
            Width = 320
            Height = 263
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            TabOrder = 0
            object Panel14: TPanel
              Left = 11
              Top = 69
              Width = 140
              Height = 27
              Caption = 'Group No'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 0
            end
            object edtGroupNo2: TEdit
              Left = 160
              Top = 70
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 1
              Text = '0'
            end
            object Panel15: TPanel
              Left = 11
              Top = 99
              Width = 140
              Height = 27
              Caption = 'Sub Site'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 2
            end
            object edtSubSiteNo2: TEdit
              Left = 160
              Top = 100
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 3
              Text = '0'
            end
            object Panel16: TPanel
              Left = 11
              Top = 130
              Width = 140
              Height = 27
              Caption = 'X'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 4
            end
            object edtXPos2: TEdit
              Left = 160
              Top = 131
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 5
              Text = '0'
            end
            object Panel17: TPanel
              Left = 11
              Top = 161
              Width = 140
              Height = 27
              Caption = 'Y'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 6
            end
            object edtYPos2: TEdit
              Left = 160
              Top = 162
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 7
              Text = '0'
            end
            object Panel18: TPanel
              Left = 11
              Top = 192
              Width = 140
              Height = 27
              Caption = 'Temperature'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 8
            end
            object edtTemp2: TEdit
              Left = 160
              Top = 193
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 9
              Text = '0'
            end
            object Panel19: TPanel
              Left = 11
              Top = 223
              Width = 140
              Height = 27
              Caption = 'Back Light'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 10
            end
            object edtBackLight2: TEdit
              Left = 160
              Top = 224
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 11
              Text = '0'
            end
            object edtMeaPanelSize02: TEdit
              Left = 160
              Top = 40
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 12
              Text = '01'
            end
            object edtPanelID02: TEdit
              Left = 160
              Top = 10
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 13
              Text = '01'
            end
            object Panel13: TPanel
              Left = 11
              Top = 8
              Width = 140
              Height = 27
              Caption = 'Panel ID'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 14
            end
            object Panel58: TPanel
              Left = 11
              Top = 39
              Width = 140
              Height = 27
              Caption = 'Panel Size'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 15
            end
          end
        end
        object TabSheet3: TTabSheet
          Caption = 'Head3'
          ImageIndex = 2
          ExplicitLeft = 0
          ExplicitTop = 0
          ExplicitWidth = 0
          ExplicitHeight = 0
          object GroupBox5: TGroupBox
            Left = 5
            Top = 5
            Width = 320
            Height = 260
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            TabOrder = 0
            object Panel21: TPanel
              Left = 11
              Top = 69
              Width = 140
              Height = 27
              Caption = 'Group No'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 0
            end
            object edtGroupNo3: TEdit
              Left = 160
              Top = 70
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 1
              Text = '0'
            end
            object Panel22: TPanel
              Left = 11
              Top = 99
              Width = 140
              Height = 27
              Caption = 'Sub Site'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 2
            end
            object edtSubSiteNo3: TEdit
              Left = 160
              Top = 100
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 3
              Text = '0'
            end
            object Panel23: TPanel
              Left = 11
              Top = 130
              Width = 140
              Height = 27
              Caption = 'X'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 4
            end
            object edtXPos3: TEdit
              Left = 160
              Top = 131
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 5
              Text = '0'
            end
            object Panel24: TPanel
              Left = 11
              Top = 161
              Width = 140
              Height = 27
              Caption = 'Y'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 6
            end
            object edtYPos3: TEdit
              Left = 160
              Top = 162
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 7
              Text = '0'
            end
            object Panel25: TPanel
              Left = 11
              Top = 192
              Width = 140
              Height = 27
              Caption = 'Temperature'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 8
            end
            object edtTemp3: TEdit
              Left = 160
              Top = 193
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 9
              Text = '0'
            end
            object Panel31: TPanel
              Left = 11
              Top = 223
              Width = 140
              Height = 27
              Caption = 'Back Light'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 10
            end
            object edtBackLight3: TEdit
              Left = 160
              Top = 224
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 11
              Text = '0'
            end
            object edtMeaPanelSize03: TEdit
              Left = 160
              Top = 40
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 12
              Text = '01'
            end
            object edtPanelID03: TEdit
              Left = 160
              Top = 10
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 13
              Text = '01'
            end
            object Panel20: TPanel
              Left = 11
              Top = 8
              Width = 140
              Height = 27
              Caption = 'Panel ID'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 14
            end
            object Panel57: TPanel
              Left = 11
              Top = 39
              Width = 140
              Height = 27
              Caption = 'Panel Size'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 15
            end
          end
        end
        object TabSheet4: TTabSheet
          Caption = 'Head4'
          ImageIndex = 3
          ExplicitLeft = 5
          ExplicitTop = 0
          ExplicitWidth = 0
          ExplicitHeight = 0
          object GroupBox6: TGroupBox
            Left = 5
            Top = 5
            Width = 320
            Height = 275
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            TabOrder = 0
            object Panel27: TPanel
              Left = 11
              Top = 69
              Width = 140
              Height = 27
              Caption = 'Group No'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 0
            end
            object edtGroupNo4: TEdit
              Left = 160
              Top = 70
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 1
              Text = '0'
            end
            object Panel28: TPanel
              Left = 11
              Top = 99
              Width = 140
              Height = 27
              Caption = 'Sub Site'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 2
            end
            object edtSubSiteNo4: TEdit
              Left = 160
              Top = 100
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 3
              Text = '0'
            end
            object Panel29: TPanel
              Left = 11
              Top = 130
              Width = 140
              Height = 27
              Caption = 'X'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 4
            end
            object edtXPos4: TEdit
              Left = 160
              Top = 131
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 5
              Text = '0'
            end
            object Panel30: TPanel
              Left = 11
              Top = 161
              Width = 140
              Height = 27
              Caption = 'Y'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 6
            end
            object edtYPos4: TEdit
              Left = 160
              Top = 162
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 7
              Text = '0'
            end
            object Panel32: TPanel
              Left = 11
              Top = 192
              Width = 140
              Height = 27
              Caption = 'Temperature'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 8
            end
            object edtTemp4: TEdit
              Left = 160
              Top = 193
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 9
              Text = '0'
            end
            object Panel33: TPanel
              Left = 11
              Top = 223
              Width = 140
              Height = 27
              Caption = 'Back Light'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 10
            end
            object edtBackLight4: TEdit
              Left = 160
              Top = 224
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 11
              Text = '0'
            end
            object edtPanelID04: TEdit
              Left = 160
              Top = 10
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 12
              Text = '01'
            end
            object Panel26: TPanel
              Left = 11
              Top = 8
              Width = 140
              Height = 27
              Caption = 'Panel ID'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 13
            end
            object Panel56: TPanel
              Left = 11
              Top = 39
              Width = 140
              Height = 27
              Caption = 'Panel Size'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 14
            end
            object edtMeaPanelSize04: TEdit
              Left = 160
              Top = 40
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 15
              Text = '01'
            end
          end
        end
        object tabHead5: TTabSheet
          Caption = 'Head5'
          ImageIndex = 4
          TabVisible = False
          ExplicitLeft = 0
          ExplicitTop = 0
          ExplicitWidth = 0
          ExplicitHeight = 0
          object Panel41: TPanel
            Left = 19
            Top = 61
            Width = 140
            Height = 27
            Caption = 'Group No'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object edtGroupNo5: TEdit
            Left = 168
            Top = 62
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 1
            Text = '1'
          end
          object Panel42: TPanel
            Left = 19
            Top = 91
            Width = 140
            Height = 27
            Caption = 'Sub Site'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 2
          end
          object edtSubSiteNo5: TEdit
            Left = 168
            Top = 92
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 3
            Text = '1'
          end
          object Panel43: TPanel
            Left = 19
            Top = 122
            Width = 140
            Height = 27
            Caption = 'X'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 4
          end
          object edtXPos5: TEdit
            Left = 168
            Top = 123
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 5
            Text = '0'
          end
          object Panel44: TPanel
            Left = 19
            Top = 153
            Width = 140
            Height = 27
            Caption = 'Y'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 6
          end
          object edtYPos5: TEdit
            Left = 168
            Top = 154
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 7
            Text = '0'
          end
          object Panel45: TPanel
            Left = 19
            Top = 184
            Width = 140
            Height = 27
            Caption = 'Temperature'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 8
          end
          object Panel46: TPanel
            Left = 19
            Top = 215
            Width = 140
            Height = 27
            Caption = 'Back Light'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 9
          end
          object edtTemp5: TEdit
            Left = 168
            Top = 185
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 10
            Text = '0'
          end
          object edtBackLight5: TEdit
            Left = 168
            Top = 216
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 11
            Text = '0'
          end
          object edtPanelID05: TEdit
            Left = 168
            Top = 2
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 12
            Text = '01'
          end
          object Panel40: TPanel
            Left = 19
            Top = 0
            Width = 140
            Height = 27
            Caption = 'Panel ID'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 13
          end
          object Panel55: TPanel
            Left = 19
            Top = 31
            Width = 140
            Height = 27
            Caption = 'Panel Size'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 14
          end
          object edtMeaPanelSize05: TEdit
            Left = 168
            Top = 32
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 15
            Text = '01'
          end
        end
        object tabHead6: TTabSheet
          Caption = 'Head6'
          ImageIndex = 5
          TabVisible = False
          ExplicitLeft = 0
          ExplicitTop = 0
          ExplicitWidth = 0
          ExplicitHeight = 0
          object Panel47: TPanel
            Left = 27
            Top = 39
            Width = 140
            Height = 27
            Caption = 'Panel Size'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object edtMeaPanelSize06: TEdit
            Left = 176
            Top = 40
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 1
            Text = '01'
          end
          object Panel48: TPanel
            Left = 27
            Top = 69
            Width = 140
            Height = 27
            Caption = 'Group No'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 2
          end
          object edtGroupNo6: TEdit
            Left = 176
            Top = 70
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 3
            Text = '1'
          end
          object Panel49: TPanel
            Left = 27
            Top = 99
            Width = 140
            Height = 27
            Caption = 'Sub Site'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 4
          end
          object edtSubSiteNo6: TEdit
            Left = 176
            Top = 100
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 5
            Text = '1'
          end
          object Panel50: TPanel
            Left = 27
            Top = 130
            Width = 140
            Height = 27
            Caption = 'X'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 6
          end
          object edtXPos6: TEdit
            Left = 176
            Top = 131
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 7
            Text = '0'
          end
          object Panel51: TPanel
            Left = 27
            Top = 161
            Width = 140
            Height = 27
            Caption = 'Y'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 8
          end
          object edtYPos6: TEdit
            Left = 176
            Top = 161
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 9
            Text = '0'
          end
          object Panel52: TPanel
            Left = 27
            Top = 192
            Width = 140
            Height = 27
            Caption = 'Temperature'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 10
          end
          object Panel53: TPanel
            Left = 27
            Top = 223
            Width = 140
            Height = 27
            Caption = 'Back Light'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 11
          end
          object edtTemp6: TEdit
            Left = 176
            Top = 193
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 12
            Text = '0'
          end
          object edtBackLight6: TEdit
            Left = 176
            Top = 224
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 13
            Text = '0'
          end
          object edtPanelID06: TEdit
            Left = 176
            Top = 10
            Width = 140
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 14
            Text = '01'
          end
          object Panel54: TPanel
            Left = 27
            Top = 8
            Width = 140
            Height = 27
            Caption = 'Panel ID'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 15
          end
        end
      end
      object Panel34: TPanel
        Left = 12
        Top = 36
        Width = 109
        Height = 27
        Caption = 'Measure Type'
        Color = 14520184
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 5
      end
      object edtMeasureType: TEdit
        Left = 127
        Top = 39
        Width = 63
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 6
        Text = '1'
      end
      object edtRecontact: TEdit
        Left = 311
        Top = 39
        Width = 63
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 7
        Text = '0'
      end
      object Panel68: TPanel
        Left = 196
        Top = 36
        Width = 109
        Height = 27
        Caption = 'Recontact'
        Color = 14520184
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 8
      end
    end
    object tbGlassEnd: TTabSheet
      Caption = 'Glass End'
      ImageIndex = 5
      TabVisible = False
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
    end
    object tbLotEnd: TTabSheet
      Caption = 'Lot End'
      ImageIndex = 4
      TabVisible = False
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
    end
  end
  object Button1: TButton
    Left = 139
    Top = 558
    Width = 478
    Height = 47
    Caption = 'Leakage Test ( Measure All Off )'
    TabOrder = 1
    OnClick = Button1Click
  end
  object rgrpAction: TRadioGroup
    Left = 13
    Top = 19
    Width = 120
    Height = 470
    Caption = 'Action'
    Ctl3D = False
    ItemIndex = 0
    Items.Strings = (
      'Initialization(INI)'
      'Time Sync(TMS)'
      'Comm Test(TST)'
      'ReStart(RST)'
      'Lot Start(LST)'
      'Glass Start(GST)'
      'Measurement(MEA)'
      'Glass End(GED)'
      'Lot End(LED)'
      'INI->GST'
      'Leakage(LKST)')
    ParentCtl3D = False
    TabOrder = 2
  end
end
