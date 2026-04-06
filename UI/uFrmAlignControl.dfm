object frmAlignControl: TfrmAlignControl
  Left = 0
  Top = 0
  Caption = 'Align Control'
  ClientHeight = 817
  ClientWidth = 575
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
  object pgDataGrid: TPageControl
    Left = 0
    Top = 0
    Width = 575
    Height = 817
    ActivePage = TabSheet1
    Align = alClient
    TabOrder = 0
    object TabSheet1: TTabSheet
      Caption = '1.Manual Align'
      ImageIndex = 3
      object GroupBox7: TGroupBox
        Left = 83
        Top = 87
        Width = 393
        Height = 81
        Caption = '1. First '
        TabOrder = 0
        object sbtnAlignNew: TSpeedButton
          Left = 11
          Top = 27
          Width = 94
          Height = 36
          Caption = 'New'
          OnClick = sbtnAlignNewClick
        end
        object sbtnAlignOpen: TSpeedButton
          Left = 108
          Top = 27
          Width = 94
          Height = 36
          Caption = 'Open'
          OnClick = sbtnAlignOpenClick
        end
        object sbtnAlignDelete: TSpeedButton
          Left = 205
          Top = 27
          Width = 94
          Height = 36
          Caption = 'Delete'
          OnClick = sbtnAlignDeleteClick
        end
      end
      object GroupBox1: TGroupBox
        Left = 83
        Top = 183
        Width = 393
        Height = 142
        Caption = '2. Control'
        TabOrder = 1
        object btnOneHDAlign: TButton
          Left = 20
          Top = 71
          Width = 173
          Height = 40
          Caption = '1 Head Align'
          Enabled = False
          TabOrder = 0
          OnClick = btnOneHDAlignClick
        end
        object btnTwoHDAlign: TButton
          Left = 20
          Top = 25
          Width = 173
          Height = 40
          Caption = '2 Head Align'
          Enabled = False
          TabOrder = 1
          OnClick = btnTwoHDAlignClick
        end
        object btnAlignStop: TButton
          Left = 228
          Top = 25
          Width = 141
          Height = 86
          Caption = 'Stop'
          TabOrder = 2
          OnClick = btnAlignStopClick
        end
      end
      object pnlAlignName: TPanel
        AlignWithMargins = True
        Left = 83
        Top = 32
        Width = 401
        Height = 49
        Caption = 'NONE'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clBlue
        Font.Height = -21
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 2
      end
    end
    object TabSheet2: TTabSheet
      Caption = '2.Data Setting'
      ImageIndex = 1
      object GroupBox2: TGroupBox
        Left = 3
        Top = 126
        Width = 399
        Height = 334
        Caption = '3. Align Mark Position(FL)'
        TabOrder = 0
        object btnFLSet1: TSpeedButton
          Left = 255
          Top = 25
          Width = 65
          Height = 53
          Caption = 'Set'
          OnClick = btnFLSet1Click
        end
        object btnFLMove1: TSpeedButton
          Left = 319
          Top = 25
          Width = 65
          Height = 53
          Caption = 'Move'
          Enabled = False
          OnClick = btnFLMove1Click
        end
        object btnDistanceSetY: TSpeedButton
          Left = 255
          Top = 264
          Width = 65
          Height = 26
          Caption = 'Set'
          OnClick = btnDistanceSetYClick
        end
        object btnDistanceMoveY: TSpeedButton
          Left = 319
          Top = 264
          Width = 65
          Height = 26
          Caption = 'Move'
          Enabled = False
          OnClick = btnDistanceMoveYClick
        end
        object btnFLSet2: TSpeedButton
          Left = 255
          Top = 91
          Width = 65
          Height = 53
          Caption = 'Set'
          OnClick = btnFLSet2Click
        end
        object btnFLMove2: TSpeedButton
          Left = 319
          Top = 91
          Width = 65
          Height = 53
          Caption = 'Move'
          Enabled = False
          OnClick = btnFLMove2Click
        end
        object btnMakeIndexAlign: TSpeedButton
          Left = 319
          Top = 219
          Width = 65
          Height = 35
          Caption = 'MOVE'
          Enabled = False
          OnClick = btnMakeIndexAlignClick
        end
        object sbtnMakeIndex: TSpeedButton
          Left = 255
          Top = 219
          Width = 65
          Height = 35
          Caption = 'MAKE'
          OnClick = sbtnMakeIndexClick
        end
        object btnDistanceSetX: TSpeedButton
          Left = 255
          Top = 296
          Width = 65
          Height = 26
          Caption = 'Set'
          OnClick = btnDistanceSetXClick
        end
        object btnDistanceMoveX: TSpeedButton
          Left = 319
          Top = 296
          Width = 65
          Height = 26
          Caption = 'Move'
          Enabled = False
          OnClick = btnDistanceMoveXClick
        end
        object btnFLSet3: TSpeedButton
          Left = 255
          Top = 157
          Width = 65
          Height = 53
          Caption = 'Set'
          OnClick = btnFLSet3Click
        end
        object btnFLMove3: TSpeedButton
          Left = 319
          Top = 157
          Width = 65
          Height = 53
          Caption = 'Move'
          Enabled = False
          OnClick = btnFLMove3Click
        end
        object Panel2: TPanel
          Left = 14
          Top = 23
          Width = 110
          Height = 27
          Caption = 'FL - X1'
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
        object edtAlignMarkFLX1: TEdit
          Left = 131
          Top = 25
          Width = 109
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
        object edtAlignMarkFLY1: TEdit
          Left = 131
          Top = 54
          Width = 109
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
        object Panel9: TPanel
          Left = 14
          Top = 52
          Width = 110
          Height = 27
          Caption = 'FL - Y1'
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
        object Panel5: TPanel
          Left = 14
          Top = 263
          Width = 110
          Height = 27
          Caption = 'Distance Y'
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
        object edtAlignMarkLDistanceY: TEdit
          Left = 131
          Top = 265
          Width = 109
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
        object Panel7: TPanel
          Left = 14
          Top = 89
          Width = 110
          Height = 27
          Caption = 'FL - X2'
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
        object Panel8: TPanel
          Left = 14
          Top = 118
          Width = 110
          Height = 27
          Caption = 'FL - Y2'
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
        object edtAlignMarkFLY2: TEdit
          Left = 131
          Top = 120
          Width = 109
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
        object edtAlignMarkFLX2: TEdit
          Left = 131
          Top = 91
          Width = 109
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
        object edtMakeIndex: TEdit
          Left = 131
          Top = 225
          Width = 109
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
        object Panel10: TPanel
          Left = 15
          Top = 222
          Width = 110
          Height = 27
          Caption = 'Make Index'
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
        object Panel11: TPanel
          Left = 14
          Top = 295
          Width = 110
          Height = 27
          Caption = 'Distance X'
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
        object edtAlignMarkLDistanceX: TEdit
          Left = 131
          Top = 297
          Width = 109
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
        object Panel12: TPanel
          Left = 14
          Top = 184
          Width = 110
          Height = 27
          Caption = 'FL - Y3'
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
        object Panel13: TPanel
          Left = 14
          Top = 155
          Width = 110
          Height = 27
          Caption = 'FL - X3'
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
        object edtAlignMarkFLX3: TEdit
          Left = 130
          Top = 156
          Width = 109
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ParentFont = False
          TabOrder = 16
          Text = '0'
        end
        object edtAlignMarkFLY3: TEdit
          Left = 131
          Top = 186
          Width = 109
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
        end
        object Panel14: TPanel
          Left = 384
          Top = 24
          Width = 185
          Height = 41
          Caption = 'Panel14'
          TabOrder = 18
        end
      end
      object GroupBox6: TGroupBox
        Left = 3
        Top = 672
        Width = 399
        Height = 53
        Caption = '6. Align Judge'
        TabOrder = 1
        object Panel6: TPanel
          Left = 11
          Top = 16
          Width = 110
          Height = 27
          Caption = 'Judge'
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
        object edtAlignJudge: TEdit
          Left = 128
          Top = 17
          Width = 65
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
          Left = 199
          Top = 15
          Width = 110
          Height = 27
          Caption = 'FL - RL X'
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 2
          object chkFLRLX: TCheckBox
            Left = 4
            Top = 5
            Width = 97
            Height = 17
            TabOrder = 0
          end
        end
        object edtFLRLX: TEdit
          Left = 315
          Top = 17
          Width = 65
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
      end
      object GroupBox8: TGroupBox
        Left = 3
        Top = 732
        Width = 399
        Height = 55
        Caption = '7. Final'
        TabOrder = 2
        object sbtnAlignSave: TSpeedButton
          Left = 14
          Top = 14
          Width = 370
          Height = 36
          Caption = 'Save'
          OnClick = sbtnAlignSaveClick
        end
      end
      object rdoStageAngle: TRadioGroup
        Left = 3
        Top = 64
        Width = 399
        Height = 51
        Caption = '2.Stage angle'
        Columns = 4
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ItemIndex = 0
        Items.Strings = (
          '0'#39
          '90'#39
          '180'#39
          '-90'#39' (270)')
        ParentFont = False
        TabOrder = 3
        OnClick = rdoStageAngleClick
      end
      object GroupBox3: TGroupBox
        Left = 3
        Top = 549
        Width = 399
        Height = 117
        Caption = '5. Stage Position'
        TabOrder = 4
        object btnIndexSet: TSpeedButton
          Left = 251
          Top = 19
          Width = 65
          Height = 25
          Caption = 'Set'
          OnClick = btnIndexSetClick
        end
        object btnIndexMove: TSpeedButton
          Left = 319
          Top = 19
          Width = 65
          Height = 25
          Caption = 'Move'
          Enabled = False
          OnClick = btnIndexMoveClick
        end
        object btnThethSet: TSpeedButton
          Left = 251
          Top = 75
          Width = 65
          Height = 26
          Caption = 'Set'
          OnClick = btnThethSetClick
        end
        object btnThetaMove: TSpeedButton
          Left = 319
          Top = 75
          Width = 65
          Height = 26
          Caption = 'Move'
          Enabled = False
          OnClick = btnThetaMoveClick
        end
        object btnIndexOn: TSpeedButton
          Left = 251
          Top = 46
          Width = 65
          Height = 25
          Caption = 'ON'
          OnClick = btnIndexOnClick
        end
        object btnIndexOff: TSpeedButton
          Left = 319
          Top = 46
          Width = 65
          Height = 25
          Caption = 'OFF'
          OnClick = btnIndexOffClick
        end
        object Panel1: TPanel
          Left = 11
          Top = 17
          Width = 110
          Height = 27
          Caption = 'INDEX MOTOR'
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
        object edtIndexPos: TEdit
          Left = 128
          Top = 19
          Width = 109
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
        object Panel4: TPanel
          Left = 11
          Top = 74
          Width = 110
          Height = 27
          Caption = 'THETA MOTOR'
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
        object edtThetaPos: TEdit
          Left = 128
          Top = 76
          Width = 109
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
      end
      object GroupBox4: TGroupBox
        Left = 3
        Top = 463
        Width = 399
        Height = 81
        Caption = '4. Vision'
        TabOrder = 5
        object btnRecipeLoad: TSpeedButton
          Left = 14
          Top = 46
          Width = 161
          Height = 25
          Caption = 'Recipe Load'
          OnClick = btnRecipeLoadClick
        end
        object btnFLSearch: TSpeedButton
          Left = 286
          Top = 20
          Width = 108
          Height = 51
          Caption = 'FL GlassMark Search'
          OnClick = btnFLSearchClick
        end
        object btnFLAutofocus: TSpeedButton
          Left = 176
          Top = 20
          Width = 109
          Height = 51
          Caption = 'FL Auto Focus'
          OnClick = btnFLAutofocusClick
        end
        object Panel3: TPanel
          Left = 14
          Top = 20
          Width = 52
          Height = 24
          Caption = 'Name'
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
        object cboxVisionRecipe: TComboBox
          Left = 69
          Top = 20
          Width = 106
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft Office IME 2007'
          ParentFont = False
          TabOrder = 1
        end
      end
      object rdoGlassType: TRadioGroup
        Left = 3
        Top = 3
        Width = 399
        Height = 55
        Caption = '1. Glass Type'
        Columns = 4
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ItemIndex = 0
        Items.Strings = (
          'TYPE_A'
          'TYPE_B'
          'WHOLE')
        ParentFont = False
        TabOrder = 6
        OnClick = rdoGlassTypeClick
      end
      object pnlHalf_90: TPanel
        Left = 408
        Top = 11
        Width = 158
        Height = 165
        Color = clGray
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentBackground = False
        ParentFont = False
        TabOrder = 10
        object TPanel
          Left = 25
          Top = 29
          Width = 70
          Height = 110
          Caption = 'Glass'
          Color = clYellow
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clRed
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
      end
      object pnlHalf_270: TPanel
        Left = 408
        Top = 11
        Width = 158
        Height = 165
        Color = clGray
        ParentBackground = False
        TabOrder = 12
        object TPanel
          Left = 70
          Top = 29
          Width = 70
          Height = 110
          Caption = 'Glass'
          Color = clYellow
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clRed
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
      end
      object pnlHalf_180: TPanel
        Left = 408
        Top = 9
        Width = 158
        Height = 165
        Color = clGray
        ParentBackground = False
        TabOrder = 11
        object TPanel
          Left = 25
          Top = 21
          Width = 110
          Height = 70
          Caption = 'Glass'
          Color = clYellow
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clRed
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
      end
      object pnlHalf_0: TPanel
        Left = 408
        Top = 11
        Width = 158
        Height = 165
        Color = clGray
        ParentBackground = False
        TabOrder = 9
        object TPanel
          Left = 25
          Top = 77
          Width = 110
          Height = 70
          Caption = 'Glass'
          Color = clYellow
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clRed
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
      end
      object pnlFull_90: TPanel
        Left = 408
        Top = 11
        Width = 158
        Height = 165
        Color = clGray
        ParentBackground = False
        TabOrder = 8
        object TPanel
          Left = 10
          Top = 28
          Width = 140
          Height = 110
          Caption = 'Glass'
          Color = clYellow
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clRed
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
      end
      object pnlFull_0: TPanel
        Left = 408
        Top = 10
        Width = 158
        Height = 165
        Color = clGray
        ParentBackground = False
        TabOrder = 7
        object TPanel
          Left = 25
          Top = 13
          Width = 110
          Height = 140
          Caption = 'Glass'
          Color = clYellow
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clRed
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
      end
      object Memo1: TMemo
        Left = 408
        Top = 197
        Width = 158
        Height = 44
        BorderStyle = bsNone
        Color = clBtnFace
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clRed
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        Lines.Strings = (
          #54788#51116' Glass Type'#44284' Stage '
          'Angle'#51012' '#44845' '#54869#51064#54644#51452#49464#50836'.')
        ParentFont = False
        ReadOnly = True
        TabOrder = 13
      end
    end
  end
  object Timer1: TTimer
    Left = 288
    Top = 432
  end
end
