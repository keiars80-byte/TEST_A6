object frmGoldenPlate: TfrmGoldenPlate
  Left = 0
  Top = 0
  Caption = 'Gold Plated'
  ClientHeight = 690
  ClientWidth = 486
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnCloseQuery = FormCloseQuery
  OnCreate = FormCreate
  OnDestroy = FormDestroy
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object pgDataGrid: TPageControl
    Left = 0
    Top = 0
    Width = 486
    Height = 690
    ActivePage = TabSheet1
    Align = alClient
    TabOrder = 0
    object TabSheet1: TTabSheet
      Caption = '1.Manual Control'
      ImageIndex = 3
      object grboxFL: TGroupBox
        Left = 3
        Top = 104
        Width = 230
        Height = 95
        Caption = 'Front left'
        TabOrder = 0
        object sbtnLinearSetFL: TSpeedButton
          Tag = 1
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFLClick
        end
        object sbtnLinearMoveFL: TSpeedButton
          Tag = 2
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearSetFLClick
        end
        object sbtnCameraSetFL: TSpeedButton
          Tag = 3
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFLClick
        end
        object Panel7: TPanel
          Left = 5
          Top = 18
          Width = 66
          Height = 23
          Caption = 'X'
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
        object edtFLX: TEdit
          Left = 72
          Top = 19
          Width = 85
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
        object edtFLY: TEdit
          Left = 72
          Top = 42
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 2
          Text = '0'
        end
        object Panel8: TPanel
          Left = 5
          Top = 41
          Width = 66
          Height = 23
          Caption = 'Y'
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
        object pnlCameraFL: TPanel
          Left = 5
          Top = 64
          Width = 66
          Height = 23
          Caption = 'Camera'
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
        object edtCameraFL: TEdit
          Left = 72
          Top = 65
          Width = 85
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
      end
      object grboxFR: TGroupBox
        Left = 239
        Top = 104
        Width = 230
        Height = 95
        Caption = 'Front right'
        TabOrder = 1
        object sbtnLinearSetFR: TSpeedButton
          Tag = 1
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFRClick
        end
        object sbtnLinearMoveFR: TSpeedButton
          Tag = 2
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearSetFRClick
        end
        object sbtnCameraSetFR: TSpeedButton
          Tag = 3
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFRClick
        end
        object Panel9: TPanel
          Left = 5
          Top = 18
          Width = 66
          Height = 23
          Caption = 'X'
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
        object edtFRX: TEdit
          Left = 72
          Top = 19
          Width = 85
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
        object edtFRY: TEdit
          Left = 72
          Top = 42
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 2
          Text = '0'
        end
        object Panel10: TPanel
          Left = 5
          Top = 41
          Width = 66
          Height = 23
          Caption = 'Y'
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
        object edtCameraFR: TEdit
          Left = 72
          Top = 65
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 4
          Text = '0'
        end
        object pnlCameraFR: TPanel
          Left = 5
          Top = 64
          Width = 66
          Height = 23
          Caption = 'Camera'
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
      end
      object grboxRR: TGroupBox
        Left = 239
        Top = 3
        Width = 230
        Height = 95
        Caption = 'Rear right'
        TabOrder = 2
        object sbtnLinearSetRR: TSpeedButton
          Tag = 1
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRRClick
        end
        object sbtnLinearMoveRR: TSpeedButton
          Tag = 2
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearSetRRClick
        end
        object sbtnCameraSetRR: TSpeedButton
          Tag = 3
          Left = 159
          Top = 64
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRRClick
        end
        object Panel11: TPanel
          Left = 5
          Top = 18
          Width = 66
          Height = 23
          Caption = 'X'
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
        object edtRRX: TEdit
          Left = 72
          Top = 19
          Width = 85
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
        object edtRRY: TEdit
          Left = 72
          Top = 42
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 2
          Text = '0'
        end
        object Panel16: TPanel
          Left = 5
          Top = 41
          Width = 66
          Height = 23
          Caption = 'Y'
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
        object edtCameraRR: TEdit
          Left = 72
          Top = 65
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 4
          Text = '0'
        end
        object pnlCameraRR: TPanel
          Left = 5
          Top = 64
          Width = 66
          Height = 23
          Caption = 'Camera'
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
      end
      object grboxRL: TGroupBox
        Left = 3
        Top = 3
        Width = 230
        Height = 95
        Caption = 'Rear left '
        TabOrder = 3
        object sbtnLinearSetRL: TSpeedButton
          Tag = 1
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRLClick
        end
        object sbtnLinearMoveRL: TSpeedButton
          Tag = 2
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearSetRLClick
        end
        object sbtnCameraSetRL: TSpeedButton
          Tag = 3
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRLClick
        end
        object Panel17: TPanel
          Left = 5
          Top = 18
          Width = 66
          Height = 23
          Caption = 'X'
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
        object edtRLX: TEdit
          Left = 72
          Top = 19
          Width = 85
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
        object edtRLY: TEdit
          Left = 72
          Top = 42
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 2
          Text = '0'
        end
        object Panel18: TPanel
          Left = 5
          Top = 41
          Width = 66
          Height = 23
          Caption = 'Y'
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
        object edtCameraRL: TEdit
          Left = 72
          Top = 65
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 4
          Text = '0'
        end
        object pnlCameraRL: TPanel
          Left = 5
          Top = 64
          Width = 66
          Height = 23
          Caption = 'Camera'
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
      end
      object GroupBox9: TGroupBox
        Left = 3
        Top = 591
        Width = 466
        Height = 66
        Caption = 'Control'
        TabOrder = 4
        object btnStart: TButton
          Left = 44
          Top = 23
          Width = 120
          Height = 40
          Caption = 'Start'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          TabOrder = 0
          OnClick = btnStartClick
        end
        object btnStop: TButton
          Left = 170
          Top = 23
          Width = 120
          Height = 40
          Caption = 'Stop'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          TabOrder = 1
          OnClick = btnStopClick
        end
        object btnSave: TButton
          Left = 296
          Top = 22
          Width = 120
          Height = 40
          Caption = 'Save'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          TabOrder = 2
          OnClick = btnSaveClick
        end
      end
      object GroupBox1: TGroupBox
        Left = 3
        Top = 303
        Width = 466
        Height = 71
        Caption = 'Stage'
        TabOrder = 5
        object sbtnIndexPosSet: TSpeedButton
          Left = 228
          Top = 44
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnIndexPosSetClick
        end
        object sbtnThetaPosMove: TSpeedButton
          Left = 293
          Top = 17
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnThetaPosMoveClick
        end
        object sbtnIndexPosMove: TSpeedButton
          Left = 293
          Top = 44
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnIndexPosMoveClick
        end
        object sbtnThetaPosSet: TSpeedButton
          Left = 228
          Top = 17
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnThetaPosSetClick
        end
        object edtIndex: TEdit
          Left = 74
          Top = 44
          Width = 152
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 0
          Text = '0'
        end
        object edtTheta: TEdit
          Left = 74
          Top = 17
          Width = 152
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
        object Panel3: TPanel
          Left = 6
          Top = 17
          Width = 66
          Height = 23
          Caption = 'Theta'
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
        object Panel2: TPanel
          Left = 5
          Top = 44
          Width = 66
          Height = 23
          Caption = 'Index'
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
      end
      object rgrpEnabled: TRadioGroup
        Left = 3
        Top = 509
        Width = 222
        Height = 76
        Caption = 'Golden Plate Enabled'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        Items.Strings = (
          'Disable'
          'Enable')
        ParentFont = False
        TabOrder = 6
      end
      object grboxFC: TGroupBox
        Left = 3
        Top = 206
        Width = 230
        Height = 95
        Caption = 'Front Center'
        TabOrder = 7
        object sbtnLinearSetFC: TSpeedButton
          Tag = 1
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFCClick
        end
        object sbtnLinearMoveFC: TSpeedButton
          Tag = 2
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearSetFCClick
        end
        object sbtnCameraSetFC: TSpeedButton
          Tag = 3
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFCClick
        end
        object Panel1: TPanel
          Left = 5
          Top = 18
          Width = 66
          Height = 23
          Caption = 'X'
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
        object edtFCX: TEdit
          Left = 72
          Top = 19
          Width = 85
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
        object edtFCY: TEdit
          Left = 72
          Top = 42
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 2
          Text = '0'
        end
        object Panel4: TPanel
          Left = 5
          Top = 41
          Width = 66
          Height = 23
          Caption = 'Y'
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
        object edtCameraFC: TEdit
          Left = 72
          Top = 65
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 4
          Text = '0'
        end
        object Panel5: TPanel
          Left = 5
          Top = 64
          Width = 66
          Height = 23
          Caption = 'Camera'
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
      end
      object grboxRC: TGroupBox
        Left = 239
        Top = 206
        Width = 230
        Height = 95
        Caption = 'Rear Center'
        TabOrder = 8
        object sbtnLinearSetRC: TSpeedButton
          Tag = 1
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRCClick
        end
        object sbtnLinearMoveRC: TSpeedButton
          Tag = 2
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearSetRCClick
        end
        object sbtnCameraSetRC: TSpeedButton
          Tag = 3
          Left = 159
          Top = 64
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRCClick
        end
        object Panel6: TPanel
          Left = 5
          Top = 18
          Width = 66
          Height = 23
          Caption = 'X'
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
        object edtRCX: TEdit
          Left = 72
          Top = 19
          Width = 85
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
        object edtRCY: TEdit
          Left = 72
          Top = 42
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 2
          Text = '0'
        end
        object Panel12: TPanel
          Left = 5
          Top = 41
          Width = 66
          Height = 23
          Caption = 'Y'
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
        object edtCameraRC: TEdit
          Left = 72
          Top = 65
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 4
          Text = '0'
        end
        object Panel13: TPanel
          Left = 5
          Top = 64
          Width = 66
          Height = 23
          Caption = 'Camera'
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
      end
      object rgrpTesterEnabled: TRadioGroup
        Left = 247
        Top = 509
        Width = 222
        Height = 76
        Caption = 'Tester Enabled'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        Items.Strings = (
          'Disable'
          'Enable')
        ParentFont = False
        TabOrder = 9
      end
      object GroupBox11: TGroupBox
        Left = 3
        Top = 376
        Width = 466
        Height = 129
        Caption = 'Etc'
        TabOrder = 10
        object sbtnCountReset: TSpeedButton
          Left = 331
          Top = 55
          Width = 85
          Height = 56
          Caption = 'Reset'
          OnClick = sbtnCountResetClick
        end
        object Panel21: TPanel
          Left = 12
          Top = 56
          Width = 66
          Height = 23
          Caption = 'FL Count'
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
        object edtFLCount: TEdit
          Left = 79
          Top = 56
          Width = 85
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
        object edtRLCount: TEdit
          Left = 238
          Top = 56
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 2
          Text = '0'
        end
        object Panel22: TPanel
          Left = 169
          Top = 56
          Width = 66
          Height = 23
          Caption = 'RL Count'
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
        object Panel23: TPanel
          Left = 12
          Top = 86
          Width = 66
          Height = 23
          Caption = 'FR Count'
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
        object edtFRCount: TEdit
          Left = 80
          Top = 86
          Width = 85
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
        object edtRRCount: TEdit
          Left = 238
          Top = 86
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 6
          Text = '0'
        end
        object Panel24: TPanel
          Left = 169
          Top = 85
          Width = 66
          Height = 23
          Caption = 'RR Count'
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
        object Panel14: TPanel
          Left = 169
          Top = 22
          Width = 66
          Height = 23
          Caption = 'Max'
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
        object edtMaxCounter: TEdit
          Left = 238
          Top = 21
          Width = 85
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
      end
    end
  end
end
