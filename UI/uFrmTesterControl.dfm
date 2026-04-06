object frmTesterControl: TfrmTesterControl
  Left = 0
  Top = 0
  Caption = 'Tester Control'
  ClientHeight = 545
  ClientWidth = 620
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
    Top = 460
    Width = 81
    Height = 32
    Caption = 'Start'
    OnClick = btnStartClick
  end
  object btnStop: TSpeedButton
    Left = 536
    Top = 460
    Width = 81
    Height = 32
    Caption = 'Stop'
    OnClick = btnStopClick
  end
  object btnLoad: TSpeedButton
    Left = 238
    Top = 460
    Width = 81
    Height = 32
    Caption = 'Load'
    OnClick = btnLoadClick
  end
  object btnSave: TSpeedButton
    Left = 339
    Top = 460
    Width = 81
    Height = 32
    Caption = 'Save'
    OnClick = btnSaveClick
  end
  object sbtnDummyLoad: TSpeedButton
    Left = 139
    Top = 460
    Width = 81
    Height = 32
    Caption = 'Dummy Load'
    OnClick = sbtnDummyLoadClick
  end
  object pgTester: TPageControl
    Left = 139
    Top = 27
    Width = 478
    Height = 406
    ActivePage = tbMeasurement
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
      object GroupBox7: TGroupBox
        Left = 0
        Top = -17
        Width = 464
        Height = 389
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        object edtGlassCnt: TEdit
          Left = 107
          Top = 171
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 0
        end
        object edtEqpID: TEdit
          Left = 107
          Top = 267
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 1
        end
        object edtInCstID: TEdit
          Left = 107
          Top = 219
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 2
        end
        object edtOperID: TEdit
          Left = 107
          Top = 315
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 3
        end
        object edtMGlassCnt: TEdit
          Left = 107
          Top = 195
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 4
        end
        object edtFlowID: TEdit
          Left = 107
          Top = 51
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 5
        end
        object edtLotID: TEdit
          Left = 107
          Top = 27
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 6
        end
        object edtEqpState: TEdit
          Left = 107
          Top = 291
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 7
        end
        object edtStepID: TEdit
          Left = 107
          Top = 75
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 8
        end
        object edtLotPPID: TEdit
          Left = 107
          Top = 147
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 9
        end
        object edtStepName: TEdit
          Left = 107
          Top = 99
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 10
        end
        object edtProductID: TEdit
          Left = 107
          Top = 123
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 11
        end
        object edtOutCstID: TEdit
          Left = 107
          Top = 243
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 12
        end
        object Panel62: TPanel
          Left = 4
          Top = 27
          Width = 100
          Height = 23
          Caption = 'LOT ID'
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
        object Panel69: TPanel
          Left = 4
          Top = 147
          Width = 100
          Height = 23
          Caption = 'LOT PPID'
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
        object Panel71: TPanel
          Left = 4
          Top = 291
          Width = 100
          Height = 23
          Caption = 'EQP STATE'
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
        object Panel72: TPanel
          Left = 4
          Top = 75
          Width = 100
          Height = 23
          Caption = 'STEP ID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 16
        end
        object Panel73: TPanel
          Left = 4
          Top = 123
          Width = 100
          Height = 23
          Caption = 'PRODUCT ID'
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
        object Panel74: TPanel
          Left = 4
          Top = 219
          Width = 100
          Height = 23
          Caption = 'IN CST ID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 18
        end
        object Panel75: TPanel
          Left = 4
          Top = 243
          Width = 100
          Height = 23
          Caption = 'OUT CST ID'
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
        object Panel76: TPanel
          Left = 4
          Top = 267
          Width = 100
          Height = 23
          Caption = 'EQP ID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 20
        end
        object Panel77: TPanel
          Left = 4
          Top = 195
          Width = 100
          Height = 23
          Caption = 'MGLASS CNT'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 21
        end
        object Panel78: TPanel
          Left = 4
          Top = 171
          Width = 100
          Height = 23
          Caption = 'GLASS CNT'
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
        object Panel79: TPanel
          Left = 4
          Top = 315
          Width = 100
          Height = 23
          Caption = 'OPER ID'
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
        object Panel80: TPanel
          Left = 4
          Top = 51
          Width = 100
          Height = 23
          Caption = 'FLOW ID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 24
        end
        object Panel70: TPanel
          Left = 4
          Top = 99
          Width = 100
          Height = 23
          Caption = 'STEP NAME'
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
        object Panel65: TPanel
          Left = 4
          Top = 339
          Width = 100
          Height = 23
          Caption = 'COORD'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 26
        end
        object edtCoord: TEdit
          Left = 107
          Top = 339
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 27
        end
      end
    end
    object tbGlassStart: TTabSheet
      Caption = 'Glass Data'
      ImageIndex = 6
      object GroupBox1: TGroupBox
        Left = 3
        Top = 1
        Width = 464
        Height = 374
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        object Panel81: TPanel
          Left = 3
          Top = 195
          Width = 100
          Height = 23
          Caption = 'GST TIME'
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
        object edtGSTTime: TEdit
          Left = 107
          Top = 195
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 1
        end
        object edtReCnt: TEdit
          Left = 107
          Top = 219
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 2
        end
        object Panel82: TPanel
          Left = 3
          Top = 219
          Width = 100
          Height = 23
          Caption = 'RECNT'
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
        object Panel83: TPanel
          Left = 3
          Top = 51
          Width = 100
          Height = 23
          Caption = 'SLOT ID'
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
        object edtSlotID: TEdit
          Left = 107
          Top = 51
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 5
        end
        object edtTotalTPCnt: TEdit
          Left = 107
          Top = 171
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 6
        end
        object Panel84: TPanel
          Left = 3
          Top = 171
          Width = 100
          Height = 23
          Caption = 'TOTALTPCNT'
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
        object Panel85: TPanel
          Left = 3
          Top = 99
          Width = 100
          Height = 23
          Caption = 'CELL CNT'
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
        object edtCellCnt: TEdit
          Left = 107
          Top = 99
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 9
        end
        object edtMPointCnt: TEdit
          Left = 107
          Top = 123
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 10
        end
        object Panel86: TPanel
          Left = 3
          Top = 123
          Width = 100
          Height = 23
          Caption = 'MPOINT CNT'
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
        object Panel87: TPanel
          Left = 3
          Top = 75
          Width = 100
          Height = 23
          Caption = 'GLASS PPID'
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
        object edtGlassPPID: TEdit
          Left = 107
          Top = 75
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 13
        end
        object edtHPanelID: TEdit
          Left = 107
          Top = 3
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 14
        end
        object Panel88: TPanel
          Left = 3
          Top = 3
          Width = 100
          Height = 23
          Caption = 'H_PANELID'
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
        object Panel89: TPanel
          Left = 3
          Top = 147
          Width = 100
          Height = 23
          Caption = 'TOTAL P CNT'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 16
        end
        object edtTotalPCnt: TEdit
          Left = 107
          Top = 147
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 17
        end
        object Panel90: TPanel
          Left = 3
          Top = 339
          Width = 100
          Height = 23
          Caption = 'HEADER_CODE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 18
        end
        object edtHeaderCode: TEdit
          Left = 107
          Top = 339
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 19
        end
        object edtEPanelID: TEdit
          Left = 107
          Top = 27
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 20
        end
        object Panel91: TPanel
          Left = 3
          Top = 27
          Width = 100
          Height = 23
          Caption = 'E_PANELID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 21
        end
        object Edit6: TEdit
          Left = 258
          Top = 439
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 22
          Visible = False
        end
        object Panel92: TPanel
          Left = 3
          Top = 267
          Width = 100
          Height = 23
          Caption = 'USER'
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
        object edtUser: TEdit
          Left = 107
          Top = 267
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 24
        end
        object edtCompCount: TEdit
          Left = 107
          Top = 291
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 25
        end
        object Panel93: TPanel
          Left = 3
          Top = 291
          Width = 100
          Height = 23
          Caption = 'COMP_COUNT'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 26
        end
        object Panel94: TPanel
          Left = 3
          Top = 315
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
          TabOrder = 27
        end
        object edtPPID: TEdit
          Left = 107
          Top = 315
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 28
        end
        object edtGST_LotID: TEdit
          Left = 107
          Top = 243
          Width = 354
          Height = 24
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 29
        end
        object Panel95: TPanel
          Left = 3
          Top = 243
          Width = 100
          Height = 23
          Caption = 'LOT ID'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 30
        end
      end
    end
    object tbMeasurement: TTabSheet
      Caption = 'Measure'
      ImageIndex = 6
      object chkMea1: TCheckBox
        Left = 16
        Top = 8
        Width = 65
        Height = 17
        Caption = 'FL'
        TabOrder = 0
      end
      object chkMea2: TCheckBox
        Left = 83
        Top = 8
        Width = 65
        Height = 17
        Caption = 'FR'
        TabOrder = 1
      end
      object chkMea3: TCheckBox
        Left = 151
        Top = 8
        Width = 65
        Height = 17
        Caption = 'RL'
        TabOrder = 2
      end
      object chkMea4: TCheckBox
        Left = 215
        Top = 8
        Width = 65
        Height = 17
        Caption = 'RR'
        TabOrder = 3
      end
      object pgMeasure: TPageControl
        Left = 3
        Top = 69
        Width = 429
        Height = 324
        ActivePage = TabSheet1
        TabOrder = 4
        object TabSheet1: TTabSheet
          Caption = 'FL'
          object GroupBox3: TGroupBox
            Left = 4
            Top = 13
            Width = 320
            Height = 265
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            TabOrder = 0
            object Panel2: TPanel
              Left = 11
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
            object edtGroupNo1: TEdit
              Left = 160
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
            object Panel3: TPanel
              Left = 11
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
            object edtSubSiteNo1: TEdit
              Left = 160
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
            object Panel8: TPanel
              Left = 11
              Top = 119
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
              Top = 120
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
              Top = 147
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
              Top = 148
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
              Top = 175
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
              Visible = False
            end
            object edtTemp1: TEdit
              Left = 160
              Top = 176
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
              Visible = False
            end
            object Panel12: TPanel
              Left = 11
              Top = 235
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
              Visible = False
            end
            object edtBackLight1: TEdit
              Left = 160
              Top = 236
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
              Visible = False
            end
            object edtPanelID01: TEdit
              Left = 160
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
            object Panel1: TPanel
              Left = 11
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
            object Panel59: TPanel
              Left = 11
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
            object edtMeaPanelSize01: TEdit
              Left = 160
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
            object Panel39: TPanel
              Left = 11
              Top = 205
              Width = 140
              Height = 27
              Caption = 'Top Light'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 16
              Visible = False
            end
            object edtTopLight1: TEdit
              Left = 160
              Top = 206
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 17
              Text = '0'
              Visible = False
            end
          end
        end
        object TabSheet2: TTabSheet
          Caption = 'FR'
          ImageIndex = 1
          object GroupBox4: TGroupBox
            Left = 4
            Top = 5
            Width = 320
            Height = 276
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
              Visible = False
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
              Visible = False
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
              Visible = False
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
              Visible = False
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
          Caption = 'RL'
          ImageIndex = 2
          object GroupBox5: TGroupBox
            Left = 4
            Top = 5
            Width = 320
            Height = 285
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            TabOrder = 0
            object Panel21: TPanel
              Left = 11
              Top = 77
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
              Top = 78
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
              Top = 107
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
              Top = 108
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
              Top = 134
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
              Top = 135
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
            object edtYPos3: TEdit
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
            object Panel25: TPanel
              Left = 11
              Top = 190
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
              Visible = False
            end
            object edtTemp3: TEdit
              Left = 160
              Top = 191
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
              Visible = False
            end
            object Panel31: TPanel
              Left = 11
              Top = 248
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
              Visible = False
            end
            object edtBackLight3: TEdit
              Left = 160
              Top = 249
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
              Visible = False
            end
            object edtMeaPanelSize03: TEdit
              Left = 160
              Top = 48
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
              Top = 18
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
              Top = 16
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
              Top = 47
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
            object Panel61: TPanel
              Left = 11
              Top = 219
              Width = 140
              Height = 27
              Caption = 'Top Light'
              Color = 14520184
              Font.Charset = ANSI_CHARSET
              Font.Color = clWhite
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 16
              Visible = False
            end
            object edtTopLight3: TEdit
              Left = 160
              Top = 220
              Width = 140
              Height = 24
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              ImeName = 'Microsoft IME 2003'
              ParentFont = False
              TabOrder = 17
              Text = '0'
              Visible = False
            end
          end
        end
        object TabSheet4: TTabSheet
          Caption = 'RR'
          ImageIndex = 3
          object GroupBox6: TGroupBox
            Left = 4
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
              Visible = False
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
              Visible = False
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
              Visible = False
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
              Visible = False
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
    end
    object tbLotEnd: TTabSheet
      Caption = 'Lot End'
      ImageIndex = 4
      TabVisible = False
    end
  end
  object Button1: TButton
    Left = 146
    Top = 544
    Width = 478
    Height = 47
    Caption = 'Leakage Test ( Measure All Off )'
    TabOrder = 1
    Visible = False
    OnClick = Button1Click
  end
  object rgrpAction: TRadioGroup
    Left = 8
    Top = 20
    Width = 120
    Height = 523
    Caption = 'Action'
    Ctl3D = False
    ItemIndex = 0
    Items.Strings = (
      'Initialization(INI)'
      'Lot Start(LST)'
      'Glass Start(GST)'
      'Measurement(MEA)'
      'Glass End(GED)'
      'Lot End(LED)'
      'INI->GST'
      'FDC'
      'INI->LST->GST')
    ParentCtl3D = False
    TabOrder = 2
  end
  object Panel38: TPanel
    Left = 150
    Top = 435
    Width = 100
    Height = 23
    Caption = 'Tester Rcipe'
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
  object edtTesterRecipe: TEdit
    Left = 251
    Top = 435
    Width = 354
    Height = 21
    ImeName = 'Microsoft Office IME 2007'
    TabOrder = 4
  end
  object rgrpCommType: TRadioGroup
    Left = 134
    Top = 498
    Width = 478
    Height = 45
    Caption = 'Communication Type'
    Columns = 2
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = []
    ItemIndex = 0
    Items.Strings = (
      'GPIB'
      'TCP/IP')
    ParentFont = False
    TabOrder = 5
    OnClick = rgrpCommTypeClick
  end
end
