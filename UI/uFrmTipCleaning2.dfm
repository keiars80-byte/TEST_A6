object frmTipCleaning2: TfrmTipCleaning2
  Left = 0
  Top = 0
  Caption = 'Tip Cleaning'
  ClientHeight = 401
  ClientWidth = 982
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
  object pgDataGrid: TPageControl
    Left = 0
    Top = 0
    Width = 982
    Height = 401
    ActivePage = TabSheet1
    Align = alClient
    TabOrder = 0
    object TabSheet1: TTabSheet
      Caption = '1.Gel Type'
      ImageIndex = 3
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object GroupBox3: TGroupBox
        Left = 11
        Top = 8
        Width = 230
        Height = 95
        Caption = 'Front left'
        TabOrder = 0
        object sbtnLinearSetFL: TSpeedButton
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFLClick
        end
        object sbtnLinearMoveFL: TSpeedButton
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearMoveFLClick
        end
        object sbtnCameraSetFL: TSpeedButton
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnCameraSetFLClick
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
      object GroupBox4: TGroupBox
        Left = 11
        Top = 103
        Width = 230
        Height = 95
        Caption = 'Front right'
        TabOrder = 1
        object sbtnLinearSetFR: TSpeedButton
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFRClick
        end
        object sbtnLinearMoveFR: TSpeedButton
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearMoveFRClick
        end
        object sbtnCameraSetFR: TSpeedButton
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnCameraSetFRClick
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
      object GroupBox5: TGroupBox
        Left = 247
        Top = 103
        Width = 230
        Height = 95
        Caption = 'Rear right'
        TabOrder = 2
        object sbtnLinearSetRR: TSpeedButton
          Left = 160
          Top = 18
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRRClick
        end
        object sbtnLinearMoveRR: TSpeedButton
          Left = 160
          Top = 41
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearMoveRRClick
        end
        object sbtnCameraSetRR: TSpeedButton
          Left = 160
          Top = 64
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnCameraSetRRClick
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
      object GroupBox7: TGroupBox
        Left = 247
        Top = 8
        Width = 230
        Height = 95
        Caption = 'Rear left '
        TabOrder = 3
        object sbtnLinearSetRL: TSpeedButton
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRLClick
        end
        object sbtnLinearMoveRL: TSpeedButton
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearMoveRLClick
        end
        object sbtnCameraSetRL: TSpeedButton
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnCameraSetRLClick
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
      object GroupBox11: TGroupBox
        Left = 503
        Top = 8
        Width = 466
        Height = 111
        Caption = 'Contact Info'
        TabOrder = 4
        object sbtnCountReset: TSpeedButton
          Left = 329
          Top = 52
          Width = 85
          Height = 56
          Caption = 'Reset'
          OnClick = sbtnCountResetClick
        end
        object edtContact: TEdit
          Left = 78
          Top = 15
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 0
          Text = '3'
        end
        object Panel20: TPanel
          Left = 11
          Top = 14
          Width = 67
          Height = 23
          Caption = 'Count'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 1
        end
        object Panel21: TPanel
          Left = 12
          Top = 48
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
          TabOrder = 2
        end
        object edtFLCount: TEdit
          Left = 79
          Top = 48
          Width = 85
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
        object edtRLCount: TEdit
          Left = 238
          Top = 48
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
        object Panel22: TPanel
          Left = 169
          Top = 48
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
          TabOrder = 5
        end
        object Panel23: TPanel
          Left = 12
          Top = 78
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
          TabOrder = 6
        end
        object edtFRCount: TEdit
          Left = 80
          Top = 78
          Width = 85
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
        object edtRRCount: TEdit
          Left = 238
          Top = 78
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 8
          Text = '0'
        end
        object Panel24: TPanel
          Left = 169
          Top = 77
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
          TabOrder = 9
        end
        object Panel1: TPanel
          Left = 169
          Top = 14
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
          TabOrder = 10
        end
        object edtMaxCounter: TEdit
          Left = 238
          Top = 13
          Width = 85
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
      end
      object GroupBox9: TGroupBox
        Left = 503
        Top = 294
        Width = 466
        Height = 66
        Caption = 'Control'
        TabOrder = 5
        object btnStart: TButton
          Left = 44
          Top = 22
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
          Top = 22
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
        Left = 11
        Top = 217
        Width = 466
        Height = 71
        Caption = 'Stage'
        TabOrder = 6
        object sbtnIndexPosSet: TSpeedButton
          Left = 242
          Top = 20
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnIndexPosSetClick
        end
        object sbtnThetaPosMove: TSpeedButton
          Left = 308
          Top = 44
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnThetaPosMoveClick
        end
        object sbtnIndexPosMove: TSpeedButton
          Left = 308
          Top = 20
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnIndexPosMoveClick
        end
        object sbtnThetaPosSet: TSpeedButton
          Left = 242
          Top = 44
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnThetaPosSetClick
        end
        object Panel2: TPanel
          Left = 5
          Top = 18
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
          TabOrder = 0
        end
        object edtIndex: TEdit
          Left = 72
          Top = 19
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
        object edtTheta: TEdit
          Left = 72
          Top = 41
          Width = 152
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
        object Panel3: TPanel
          Left = 5
          Top = 41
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
          TabOrder = 3
        end
      end
      object rgrpEnabled: TRadioGroup
        Left = 342
        Top = 290
        Width = 130
        Height = 76
        Caption = 'Tip Cleaning Enabled'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        Items.Strings = (
          'Disable'
          'Enable')
        ParentFont = False
        TabOrder = 7
      end
      object btnHeadPinAirBlowOn: TButton
        Left = 23
        Top = 314
        Width = 129
        Height = 33
        Caption = 'AIR BLOW ON'
        TabOrder = 8
        OnClick = btnHeadPinAirBlowOnClick
      end
      object btnHeadPinAirBlowOff: TButton
        Left = 158
        Top = 314
        Width = 129
        Height = 34
        Caption = 'AIR BLOW OFF'
        TabOrder = 9
        OnClick = btnHeadPinAirBlowOffClick
      end
      object GroupBox8: TGroupBox
        Left = 503
        Top = 136
        Width = 466
        Height = 152
        Caption = 'TIP PAD INFO && RECIPE'
        TabOrder = 10
        object edt_Rcp_IdxReset: TSpeedButton
          Left = 327
          Top = 68
          Width = 85
          Height = 56
          Caption = 'Reset'
          OnClick = edt_Rcp_IdxResetClick
        end
        object Panel4: TPanel
          Left = 13
          Top = 21
          Width = 76
          Height = 23
          Caption = 'X_RANGE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object edt_Rcp_XRange: TEdit
          Left = 95
          Top = 25
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 1
          Text = '0'
        end
        object Panel13: TPanel
          Left = 13
          Top = 47
          Width = 76
          Height = 23
          Caption = 'Y_RANGE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 2
        end
        object edt_Rcp_YRange: TEdit
          Left = 95
          Top = 50
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 3
          Text = '0'
        end
        object Panel29: TPanel
          Left = 13
          Top = 72
          Width = 76
          Height = 23
          Caption = 'X_STEP'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 4
        end
        object Panel30: TPanel
          Left = 13
          Top = 98
          Width = 76
          Height = 23
          Caption = 'Y_STEP'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 5
        end
        object edt_Rcp_YStep: TEdit
          Left = 95
          Top = 101
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 6
          Text = '0'
        end
        object edt_Rcp_XStep: TEdit
          Left = 95
          Top = 76
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 7
          Text = '0'
        end
        object Panel31: TPanel
          Left = 170
          Top = 22
          Width = 76
          Height = 23
          Caption = 'X_IDX'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 8
        end
        object edt_Rcp_XIdx: TEdit
          Left = 252
          Top = 24
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          ReadOnly = True
          TabOrder = 9
          Text = '0'
        end
        object edt_Rcp_YIdx: TEdit
          Left = 252
          Top = 47
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          ReadOnly = True
          TabOrder = 10
          Text = '0'
        end
        object Panel32: TPanel
          Left = 170
          Top = 43
          Width = 76
          Height = 23
          Caption = 'Y_IDX'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 11
        end
        object Panel33: TPanel
          Left = 170
          Top = 71
          Width = 76
          Height = 23
          Caption = 'CYCLE CNT'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 12
        end
        object edt_Rcp_CycleCnt: TEdit
          Left = 252
          Top = 75
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          ReadOnly = True
          TabOrder = 13
          Text = '0'
        end
        object Panel34: TPanel
          Left = 170
          Top = 98
          Width = 76
          Height = 23
          Caption = 'USER CNT'
          Color = clMaroon
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 14
        end
        object edt_Set_User_Cnt: TEdit
          Left = 252
          Top = 102
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 15
          Text = '0'
        end
      end
    end
    object TabSheet2: TTabSheet
      Caption = '2.Cylinder Type'
      ImageIndex = 1
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object rgrpEnabled_2: TRadioGroup
        Left = 342
        Top = 289
        Width = 130
        Height = 76
        Caption = 'Tip Cleaning Enabled'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        Items.Strings = (
          'Disable'
          'Enable')
        ParentFont = False
        TabOrder = 0
      end
      object Button1: TButton
        Left = 23
        Top = 314
        Width = 129
        Height = 33
        Caption = 'AIR BLOW ON'
        TabOrder = 1
        OnClick = btnHeadPinAirBlowOnClick
      end
      object GroupBox6: TGroupBox
        Left = 503
        Top = 136
        Width = 466
        Height = 152
        Caption = 'TIP PAD INFO && RECIPE'
        TabOrder = 2
        object edt_Rcp_IdxReset_2: TSpeedButton
          Left = 327
          Top = 68
          Width = 85
          Height = 56
          Caption = 'Reset'
          OnClick = edt_Rcp_IdxReset_2Click
        end
        object Panel12: TPanel
          Left = 13
          Top = 21
          Width = 76
          Height = 23
          Caption = 'X_RANGE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object edt_Rcp_XRange_2: TEdit
          Left = 95
          Top = 25
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 1
          Text = '0'
        end
        object Panel14: TPanel
          Left = 13
          Top = 47
          Width = 76
          Height = 23
          Caption = 'Y_RANGE'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 2
        end
        object edt_Rcp_YRange_2: TEdit
          Left = 95
          Top = 50
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 3
          Text = '0'
        end
        object Panel15: TPanel
          Left = 13
          Top = 72
          Width = 76
          Height = 23
          Caption = 'X_STEP'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 4
        end
        object Panel19: TPanel
          Left = 13
          Top = 98
          Width = 76
          Height = 23
          Caption = 'Y_STEP'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 5
        end
        object edt_Rcp_YStep_2: TEdit
          Left = 95
          Top = 101
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 6
          Text = '0'
        end
        object edt_Rcp_XStep_2: TEdit
          Left = 95
          Top = 76
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 7
          Text = '0'
        end
        object Panel25: TPanel
          Left = 170
          Top = 22
          Width = 76
          Height = 23
          Caption = 'X_IDX'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 8
        end
        object edt_Rcp_XIdx_2: TEdit
          Left = 252
          Top = 24
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          ReadOnly = True
          TabOrder = 9
          Text = '0'
        end
        object edt_Rcp_YIdx_2: TEdit
          Left = 252
          Top = 47
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          ReadOnly = True
          TabOrder = 10
          Text = '0'
        end
        object Panel26: TPanel
          Left = 170
          Top = 43
          Width = 76
          Height = 23
          Caption = 'Y_IDX'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 11
        end
        object Panel27: TPanel
          Left = 170
          Top = 71
          Width = 76
          Height = 23
          Caption = 'CYCLE CNT'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 12
        end
        object edt_Rcp_CycleCnt_2: TEdit
          Left = 252
          Top = 75
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          ReadOnly = True
          TabOrder = 13
          Text = '0'
        end
        object Panel28: TPanel
          Left = 170
          Top = 98
          Width = 76
          Height = 23
          Caption = 'USER CNT'
          Color = clMaroon
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 14
        end
        object edt_Set_User_Cnt_2: TEdit
          Left = 252
          Top = 102
          Width = 69
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 15
          Text = '0'
        end
      end
      object Button2: TButton
        Left = 158
        Top = 314
        Width = 129
        Height = 34
        Caption = 'AIR BLOW OFF'
        TabOrder = 3
        OnClick = btnHeadPinAirBlowOffClick
      end
      object GroupBox10: TGroupBox
        Left = 503
        Top = 294
        Width = 466
        Height = 66
        Caption = 'Control'
        TabOrder = 4
        object Button3: TButton
          Left = 44
          Top = 22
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
        object Button4: TButton
          Left = 170
          Top = 22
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
        object Button5: TButton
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
      object GroupBox12: TGroupBox
        Left = 11
        Top = 103
        Width = 230
        Height = 95
        Caption = 'Front right'
        TabOrder = 5
        object sbtnLinearSetFR_2: TSpeedButton
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFR_2Click
        end
        object sbtnLinearMoveFR_2: TSpeedButton
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearMoveFR_2Click
        end
        object sbtnCameraSetFR_2: TSpeedButton
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnCameraSetFR_2Click
        end
        object Panel35: TPanel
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
        object edtFRX_2: TEdit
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
        object edtFRY_2: TEdit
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
        object Panel36: TPanel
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
        object edtCameraFR_2: TEdit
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
        object Panel37: TPanel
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
      object GroupBox13: TGroupBox
        Left = 11
        Top = 8
        Width = 230
        Height = 95
        Caption = 'Front left'
        TabOrder = 6
        object sbtnLinearSetFL_2: TSpeedButton
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetFL_2Click
        end
        object sbtnLinearMoveFL_2: TSpeedButton
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearMoveFL_2Click
        end
        object sbtnCameraSetFL_2: TSpeedButton
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnCameraSetFL_2Click
        end
        object Panel38: TPanel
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
        object edtFLX_2: TEdit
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
        object edtFLY_2: TEdit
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
        object Panel39: TPanel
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
        object Panel40: TPanel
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
        object edtCameraFL_2: TEdit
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
      object GroupBox14: TGroupBox
        Left = 247
        Top = 103
        Width = 230
        Height = 95
        Caption = 'Rear right'
        TabOrder = 7
        object sbtnLinearSetRR_2: TSpeedButton
          Left = 160
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRR_2Click
        end
        object sbtnLinearMoveRR_2: TSpeedButton
          Left = 160
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearMoveRR_2Click
        end
        object sbtnCameraSetRR_2: TSpeedButton
          Left = 160
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnCameraSetRR_2Click
        end
        object Panel41: TPanel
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
        object edtRRX_2: TEdit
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
        object edtRRY_2: TEdit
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
        object Panel42: TPanel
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
        object edtCameraRR_2: TEdit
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
        object Panel43: TPanel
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
      object GroupBox15: TGroupBox
        Left = 503
        Top = 8
        Width = 466
        Height = 111
        Caption = 'Contact Info'
        TabOrder = 8
        object sbtnCountReset_2: TSpeedButton
          Left = 329
          Top = 52
          Width = 85
          Height = 56
          Caption = 'Reset'
          OnClick = sbtnCountReset_2Click
        end
        object edtContact_2: TEdit
          Left = 78
          Top = 15
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 0
          Text = '3'
        end
        object Panel44: TPanel
          Left = 11
          Top = 14
          Width = 67
          Height = 23
          Caption = 'Count'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 1
        end
        object Panel45: TPanel
          Left = 12
          Top = 48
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
          TabOrder = 2
        end
        object edtFLCount_2: TEdit
          Left = 79
          Top = 48
          Width = 85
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
        object edtRLCount_2: TEdit
          Left = 238
          Top = 48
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
        object Panel46: TPanel
          Left = 169
          Top = 48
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
          TabOrder = 5
        end
        object Panel47: TPanel
          Left = 12
          Top = 78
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
          TabOrder = 6
        end
        object edtFRCount_2: TEdit
          Left = 80
          Top = 78
          Width = 85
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
        object edtRRCount_2: TEdit
          Left = 238
          Top = 78
          Width = 85
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 8
          Text = '0'
        end
        object Panel48: TPanel
          Left = 169
          Top = 77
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
          TabOrder = 9
        end
        object Panel49: TPanel
          Left = 169
          Top = 14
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
          TabOrder = 10
        end
        object edtMaxCounter_2: TEdit
          Left = 238
          Top = 13
          Width = 85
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
      end
      object GroupBox16: TGroupBox
        Left = 247
        Top = 8
        Width = 230
        Height = 95
        Caption = 'Rear left '
        TabOrder = 9
        object sbtnLinearSetRL_2: TSpeedButton
          Left = 159
          Top = 19
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnLinearSetRL_2Click
        end
        object sbtnLinearMoveRL_2: TSpeedButton
          Left = 159
          Top = 42
          Width = 65
          Height = 23
          Caption = 'Move'
          OnClick = sbtnLinearMoveRL_2Click
        end
        object sbtnCameraSetRL_2: TSpeedButton
          Left = 159
          Top = 65
          Width = 65
          Height = 23
          Caption = 'Set'
          OnClick = sbtnCameraSetRL_2Click
        end
        object Panel50: TPanel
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
        object edtRLX_2: TEdit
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
        object edtRLY_2: TEdit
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
        object Panel51: TPanel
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
        object edtCameraRL_2: TEdit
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
        object Panel52: TPanel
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
    end
  end
end
