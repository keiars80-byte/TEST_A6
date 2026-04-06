object frmBLCalibration: TfrmBLCalibration
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  Caption = 'BL Calibration'
  ClientHeight = 693
  ClientWidth = 1443
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnCloseQuery = FormCloseQuery
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object pnlBLView: TPanel
    Left = 0
    Top = 0
    Width = 602
    Height = 624
    TabOrder = 0
    OnClick = pnlBLViewClick
    OnMouseEnter = pnlBLViewMouseEnter
    OnMouseLeave = pnlBLViewMouseLeave
    OnMouseMove = pnlBLViewMouseMove
  end
  object PageControl1: TPageControl
    Left = 608
    Top = 0
    Width = 832
    Height = 690
    ActivePage = tabTopLight
    TabOrder = 1
    object tabTopLight: TTabSheet
      Caption = 'Top Light'
      ImageIndex = 3
      inline fmTLRL: TfmTL
        Left = 16
        Top = 6
        Width = 260
        Height = 282
        Color = clGradientInactiveCaption
        ParentBackground = False
        ParentColor = False
        TabOrder = 0
        ExplicitLeft = 16
        ExplicitTop = 6
      end
      inline fmTLRR: TfmTL
        Left = 282
        Top = 6
        Width = 260
        Height = 282
        Color = clGradientInactiveCaption
        ParentBackground = False
        ParentColor = False
        TabOrder = 1
        ExplicitLeft = 282
        ExplicitTop = 6
      end
      object GroupBox7: TGroupBox
        Left = 282
        Top = 289
        Width = 260
        Height = 45
        Caption = 'Measurement'
        TabOrder = 2
        object Label14: TLabel
          Left = 50
          Top = 73
          Width = 74
          Height = 14
          Caption = 'Energy Meter'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
          Visible = False
        end
        object Label15: TLabel
          Left = 18
          Top = 18
          Width = 56
          Height = 14
          Caption = 'Lux Meter'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
        end
        object Label16: TLabel
          Left = 241
          Top = 73
          Width = 45
          Height = 14
          Caption = 'cd/cm^2'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
          Visible = False
        end
        object Label17: TLabel
          Left = 209
          Top = 18
          Width = 20
          Height = 14
          Caption = 'Lux'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
        end
        object Panel13: TPanel
          Left = 128
          Top = 70
          Width = 102
          Height = 21
          BevelOuter = bvNone
          Caption = '-'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
          Visible = False
        end
        object pnlLuxMeterRR: TPanel
          Left = 96
          Top = 15
          Width = 102
          Height = 21
          BevelOuter = bvNone
          Caption = '-'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 1
        end
      end
      object GroupBox6: TGroupBox
        Left = 16
        Top = 289
        Width = 260
        Height = 45
        Caption = 'Measurement'
        TabOrder = 3
        object Label10: TLabel
          Left = 50
          Top = 73
          Width = 74
          Height = 14
          Caption = 'Energy Meter'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
          Visible = False
        end
        object Label11: TLabel
          Left = 18
          Top = 18
          Width = 56
          Height = 14
          Caption = 'Lux Meter'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
        end
        object Label12: TLabel
          Left = 241
          Top = 73
          Width = 45
          Height = 14
          Caption = 'cd/cm^2'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
          Visible = False
        end
        object Label13: TLabel
          Left = 209
          Top = 18
          Width = 20
          Height = 14
          Caption = 'Lux'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
        end
        object Panel11: TPanel
          Left = 128
          Top = 70
          Width = 102
          Height = 21
          BevelOuter = bvNone
          Caption = '-'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
          Visible = False
        end
        object pnlLuxMeterRL: TPanel
          Left = 96
          Top = 15
          Width = 102
          Height = 21
          BevelOuter = bvNone
          Caption = '-'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 1
        end
      end
      inline fmTLFL: TfmTL
        Left = 16
        Top = 336
        Width = 260
        Height = 282
        Color = clGradientInactiveCaption
        ParentBackground = False
        ParentColor = False
        TabOrder = 4
        ExplicitLeft = 16
        ExplicitTop = 336
      end
      inline fmTLFR: TfmTL
        Left = 282
        Top = 336
        Width = 260
        Height = 282
        Color = clGradientInactiveCaption
        ParentBackground = False
        ParentColor = False
        TabOrder = 5
        ExplicitLeft = 282
        ExplicitTop = 336
      end
      object GroupBox3: TGroupBox
        Left = 560
        Top = 3
        Width = 249
        Height = 625
        TabOrder = 6
        object sbtnStopTL: TSpeedButton
          Left = 17
          Top = 569
          Width = 216
          Height = 40
          Caption = 'Stop'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnStopTLClick
        end
        object sbtnTLCalibration: TSpeedButton
          Left = 17
          Top = 477
          Width = 216
          Height = 40
          Caption = 'Start Calibration'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnTLCalibrationClick
        end
        object rgrpWL: TRadioGroup
          Left = 184
          Top = 76
          Width = 66
          Height = 85
          ItemIndex = 0
          Items.Strings = (
            'WHITE'
            '625'
            '525'
            '450')
          TabOrder = 4
          Visible = False
        end
        object btnStartTLRun: TButton
          Left = 17
          Top = 523
          Width = 216
          Height = 40
          Caption = 'Start Run'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          TabOrder = 0
          OnClick = btnStartTLRunClick
        end
        object btnMoveToTLCalPos: TButton
          Left = 45
          Top = 426
          Width = 197
          Height = 40
          Caption = 'Move To Calibration Position'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          TabOrder = 1
          Visible = False
        end
        object rgrpTL: TRadioGroup
          Left = 21
          Top = 258
          Width = 97
          Height = 85
          ItemIndex = 1
          Items.Strings = (
            'Eng'
            'Lux')
          TabOrder = 2
        end
        object edtTLValue: TEdit
          Left = 139
          Top = 291
          Width = 97
          Height = 21
          ImeName = 'Microsoft Office IME 2007'
          TabOrder = 3
          Text = '0'
        end
        object Panel2: TPanel
          Left = 184
          Top = 167
          Width = 69
          Height = 19
          BevelOuter = bvNone
          Caption = 'RED (625)'
          Color = clRed
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 5
          Visible = False
        end
        object Panel3: TPanel
          Left = 184
          Top = 189
          Width = 69
          Height = 19
          BevelOuter = bvNone
          Caption = 'GREEN (525)'
          Color = clGreen
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 6
          Visible = False
        end
        object Panel4: TPanel
          Left = 184
          Top = 211
          Width = 69
          Height = 19
          BevelOuter = bvNone
          Caption = 'BLUE (450)'
          Color = clBlue
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 7
          Visible = False
        end
        object GroupBox4: TGroupBox
          Left = 8
          Top = 5
          Width = 234
          Height = 78
          Caption = 'LUX DATA RANGE'
          TabOrder = 8
          object lab_RedLUXRangeValue: TLabel
            Left = 62
            Top = 95
            Width = 108
            Height = 13
            Caption = '---------------------------'
          end
          object lab_GreenLUXRangeValue: TLabel
            Left = 62
            Top = 120
            Width = 108
            Height = 13
            Caption = '---------------------------'
          end
          object lab_BlueLUXRangeValue: TLabel
            Left = 62
            Top = 143
            Width = 108
            Height = 13
            Caption = '---------------------------'
          end
          object lab_WhiteLUXRangeValue: TLabel
            Left = 62
            Top = 39
            Width = 108
            Height = 13
            Caption = '---------------------------'
          end
          object lab_RedEngRangeValue: TLabel
            Left = 142
            Top = 95
            Width = 108
            Height = 13
            Caption = '---------------------------'
            Visible = False
          end
          object lab_GreenEngRangeValue: TLabel
            Left = 142
            Top = 120
            Width = 108
            Height = 13
            Caption = '---------------------------'
            Visible = False
          end
          object lab_BlueEngRangeValue: TLabel
            Left = 126
            Top = 143
            Width = 108
            Height = 13
            Caption = '---------------------------'
            Visible = False
          end
          object lab_WhiteEngRangeValue: TLabel
            Left = 142
            Top = 39
            Width = 108
            Height = 13
            Caption = '---------------------------'
            Visible = False
          end
          object Label4: TLabel
            Left = 85
            Top = 20
            Width = 17
            Height = 13
            Caption = 'Lux'
          end
          object Label5: TLabel
            Left = 173
            Top = 20
            Width = 18
            Height = 13
            Caption = 'Eng'
            Visible = False
          end
          object Panel5: TPanel
            Left = 15
            Top = 93
            Width = 41
            Height = 19
            BevelOuter = bvNone
            Caption = 'RED'
            Color = clRed
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -11
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object Panel6: TPanel
            Left = 15
            Top = 118
            Width = 41
            Height = 19
            BevelOuter = bvNone
            Caption = 'GREEN'
            Color = clGreen
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -11
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 1
          end
          object Panel7: TPanel
            Left = 15
            Top = 143
            Width = 41
            Height = 19
            BevelOuter = bvNone
            Caption = 'BLUE'
            Color = clBlue
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -11
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 2
          end
          object Panel8: TPanel
            Left = 15
            Top = 39
            Width = 41
            Height = 19
            BevelOuter = bvNone
            Caption = 'WHITE'
            Color = clBackground
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -11
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 3
          end
        end
        object rgrpTLHead: TRadioGroup
          Left = 17
          Top = 350
          Width = 216
          Height = 58
          Caption = 'T/L Head Selection'
          Columns = 2
          ItemIndex = 0
          Items.Strings = (
            'R/L'
            'F/L'
            'R/R'
            'F/R')
          TabOrder = 9
          OnClick = rgrpTLHeadClick
        end
        object GroupBox8: TGroupBox
          Left = 10
          Top = 100
          Width = 143
          Height = 86
          Caption = 'LUX TO NIT CONVERT'
          TabOrder = 10
          object edtLuxToNit: TEdit
            Left = 17
            Top = 21
            Width = 63
            Height = 21
            ImeName = 'Microsoft Office IME 2007'
            TabOrder = 0
            Text = '0'
          end
          object edtConvertNit: TEdit
            Left = 17
            Top = 48
            Width = 63
            Height = 21
            ImeName = 'Microsoft Office IME 2007'
            ReadOnly = True
            TabOrder = 1
            Text = '0'
          end
          object BitBtn1: TBitBtn
            Left = 86
            Top = 19
            Width = 54
            Height = 25
            Caption = 'CONVERT'
            TabOrder = 2
            OnClick = BitBtn1Click
          end
        end
      end
      object GroupBox1: TGroupBox
        Left = 16
        Top = 616
        Width = 260
        Height = 45
        Caption = 'Measurement'
        TabOrder = 7
        object Label1: TLabel
          Left = 50
          Top = 73
          Width = 74
          Height = 14
          Caption = 'Energy Meter'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
          Visible = False
        end
        object PV: TLabel
          Left = 18
          Top = 18
          Width = 56
          Height = 14
          Caption = 'Lux Meter'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
        end
        object Label2: TLabel
          Left = 241
          Top = 73
          Width = 45
          Height = 14
          Caption = 'cd/cm^2'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
          Visible = False
        end
        object Label3: TLabel
          Left = 209
          Top = 18
          Width = 20
          Height = 14
          Caption = 'Lux'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
        end
        object pnlEngMeter: TPanel
          Left = 128
          Top = 70
          Width = 102
          Height = 21
          BevelOuter = bvNone
          Caption = '-'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
          Visible = False
        end
        object pnlLuxMeterFL: TPanel
          Left = 101
          Top = 15
          Width = 102
          Height = 21
          BevelOuter = bvNone
          Caption = '-'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 1
        end
      end
      object GroupBox5: TGroupBox
        Left = 282
        Top = 616
        Width = 260
        Height = 45
        Caption = 'Measurement'
        TabOrder = 8
        object Label6: TLabel
          Left = 50
          Top = 73
          Width = 74
          Height = 14
          Caption = 'Energy Meter'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
          Visible = False
        end
        object Label7: TLabel
          Left = 18
          Top = 18
          Width = 56
          Height = 14
          Caption = 'Lux Meter'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
        end
        object Label8: TLabel
          Left = 241
          Top = 73
          Width = 45
          Height = 14
          Caption = 'cd/cm^2'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
          Visible = False
        end
        object Label9: TLabel
          Left = 209
          Top = 18
          Width = 20
          Height = 14
          Caption = 'Lux'
          Color = clGradientInactiveCaption
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentColor = False
          ParentFont = False
          Transparent = True
        end
        object Panel9: TPanel
          Left = 128
          Top = 70
          Width = 102
          Height = 21
          BevelOuter = bvNone
          Caption = '-'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
          Visible = False
        end
        object pnlLuxMeterFR: TPanel
          Left = 96
          Top = 15
          Width = 102
          Height = 21
          BevelOuter = bvNone
          Caption = '-'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 1
        end
      end
    end
    object tabHC: TTabSheet
      Caption = 'Thermo Stream'
      ImageIndex = 2
      inline FmHCRR: TfmHC
        Left = 547
        Top = 8
        Width = 241
        Height = 313
        Color = clMoneyGreen
        ParentBackground = False
        ParentColor = False
        TabOrder = 0
        ExplicitLeft = 547
        ExplicitTop = 8
        inherited PageControl1: TPageControl
          Top = 0
          ExplicitTop = 0
          inherited TabSheet1: TTabSheet
            ExplicitLeft = 4
            ExplicitTop = 24
            ExplicitWidth = 231
            ExplicitHeight = 282
            inherited gbRun: TGroupBox
              inherited btnRunStart: TButton
                Left = 92
                ExplicitLeft = 92
              end
            end
          end
          inherited TabSheet2: TTabSheet
            ExplicitLeft = 4
            ExplicitTop = 24
            ExplicitWidth = 231
            ExplicitHeight = 282
          end
        end
      end
      inline FmHCFL: TfmHC
        Left = 21
        Top = 328
        Width = 241
        Height = 313
        Color = clMoneyGreen
        ParentBackground = False
        ParentColor = False
        TabOrder = 1
        ExplicitLeft = 21
        ExplicitTop = 328
        inherited PageControl1: TPageControl
          Top = 0
          ExplicitTop = 0
          inherited TabSheet1: TTabSheet
            ExplicitLeft = 4
            ExplicitTop = 24
            ExplicitWidth = 231
            ExplicitHeight = 282
            inherited gbRun: TGroupBox
              inherited btnRunStart: TButton
                Left = 92
                ExplicitLeft = 92
              end
            end
          end
          inherited TabSheet2: TTabSheet
            ExplicitLeft = 4
            ExplicitTop = 24
            ExplicitWidth = 231
            ExplicitHeight = 282
          end
        end
      end
      inline FmHCRL: TfmHC
        Left = 21
        Top = 8
        Width = 241
        Height = 313
        Color = clMoneyGreen
        ParentBackground = False
        ParentColor = False
        TabOrder = 2
        ExplicitLeft = 21
        ExplicitTop = 8
        inherited PageControl1: TPageControl
          Top = 0
          ExplicitTop = 0
          inherited TabSheet1: TTabSheet
            ExplicitLeft = 4
            ExplicitTop = 24
            ExplicitWidth = 231
            ExplicitHeight = 282
            inherited gbRun: TGroupBox
              inherited btnRunStart: TButton
                Left = 92
                ExplicitLeft = 92
              end
            end
          end
          inherited TabSheet2: TTabSheet
            ExplicitLeft = 4
            ExplicitTop = 24
            ExplicitWidth = 231
            ExplicitHeight = 282
          end
        end
      end
      inline FmHCFR: TfmHC
        Left = 547
        Top = 328
        Width = 241
        Height = 313
        Color = clMoneyGreen
        ParentBackground = False
        ParentColor = False
        TabOrder = 3
        ExplicitLeft = 547
        ExplicitTop = 328
        inherited PageControl1: TPageControl
          Top = 0
          ExplicitTop = 0
          inherited TabSheet1: TTabSheet
            ExplicitLeft = 4
            ExplicitTop = 24
            ExplicitWidth = 231
            ExplicitHeight = 282
            inherited gbRun: TGroupBox
              inherited btnRunStart: TButton
                Left = 92
                Top = 70
                ExplicitLeft = 92
                ExplicitTop = 70
              end
              inherited btnRunStop: TButton
                Left = 148
                Top = 70
                ExplicitLeft = 148
                ExplicitTop = 70
              end
            end
          end
          inherited TabSheet2: TTabSheet
            ExplicitLeft = 4
            ExplicitTop = 24
            ExplicitWidth = 231
            ExplicitHeight = 282
          end
        end
      end
    end
    object tabBLVerification: TTabSheet
      Caption = 'BL Varification'
      ImageIndex = 2
      TabVisible = False
      object agrdBLDefalutPos: TAdvStringGrid
        Left = 31
        Top = 93
        Width = 362
        Height = 423
        Cursor = crDefault
        ColCount = 4
        DrawingStyle = gdsClassic
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        ScrollBars = ssBoth
        TabOrder = 0
        HoverRowCells = [hcNormal, hcSelected]
        ActiveCellFont.Charset = DEFAULT_CHARSET
        ActiveCellFont.Color = clWindowText
        ActiveCellFont.Height = -11
        ActiveCellFont.Name = 'Tahoma'
        ActiveCellFont.Style = [fsBold]
        ControlLook.FixedGradientHoverFrom = clGray
        ControlLook.FixedGradientHoverTo = clWhite
        ControlLook.FixedGradientDownFrom = clGray
        ControlLook.FixedGradientDownTo = clSilver
        ControlLook.DropDownHeader.Font.Charset = DEFAULT_CHARSET
        ControlLook.DropDownHeader.Font.Color = clWindowText
        ControlLook.DropDownHeader.Font.Height = -11
        ControlLook.DropDownHeader.Font.Name = 'Tahoma'
        ControlLook.DropDownHeader.Font.Style = []
        ControlLook.DropDownHeader.Visible = True
        ControlLook.DropDownHeader.Buttons = <>
        ControlLook.DropDownFooter.Font.Charset = DEFAULT_CHARSET
        ControlLook.DropDownFooter.Font.Color = clWindowText
        ControlLook.DropDownFooter.Font.Height = -11
        ControlLook.DropDownFooter.Font.Name = 'Tahoma'
        ControlLook.DropDownFooter.Font.Style = []
        ControlLook.DropDownFooter.Visible = True
        ControlLook.DropDownFooter.Buttons = <>
        Filter = <>
        FilterDropDown.Font.Charset = DEFAULT_CHARSET
        FilterDropDown.Font.Color = clWindowText
        FilterDropDown.Font.Height = -11
        FilterDropDown.Font.Name = 'Tahoma'
        FilterDropDown.Font.Style = []
        FilterDropDownClear = '(All)'
        FixedRowHeight = 22
        FixedFont.Charset = DEFAULT_CHARSET
        FixedFont.Color = clWindowText
        FixedFont.Height = -11
        FixedFont.Name = 'Tahoma'
        FixedFont.Style = [fsBold]
        FloatFormat = '%.2f'
        PrintSettings.DateFormat = 'dd/mm/yyyy'
        PrintSettings.Font.Charset = DEFAULT_CHARSET
        PrintSettings.Font.Color = clWindowText
        PrintSettings.Font.Height = -11
        PrintSettings.Font.Name = 'Tahoma'
        PrintSettings.Font.Style = []
        PrintSettings.FixedFont.Charset = DEFAULT_CHARSET
        PrintSettings.FixedFont.Color = clWindowText
        PrintSettings.FixedFont.Height = -11
        PrintSettings.FixedFont.Name = 'Tahoma'
        PrintSettings.FixedFont.Style = []
        PrintSettings.HeaderFont.Charset = DEFAULT_CHARSET
        PrintSettings.HeaderFont.Color = clWindowText
        PrintSettings.HeaderFont.Height = -11
        PrintSettings.HeaderFont.Name = 'Tahoma'
        PrintSettings.HeaderFont.Style = []
        PrintSettings.FooterFont.Charset = DEFAULT_CHARSET
        PrintSettings.FooterFont.Color = clWindowText
        PrintSettings.FooterFont.Height = -11
        PrintSettings.FooterFont.Name = 'Tahoma'
        PrintSettings.FooterFont.Style = []
        PrintSettings.PageNumSep = '/'
        SearchFooter.FindNextCaption = 'Find &next'
        SearchFooter.FindPrevCaption = 'Find &previous'
        SearchFooter.Font.Charset = DEFAULT_CHARSET
        SearchFooter.Font.Color = clWindowText
        SearchFooter.Font.Height = -11
        SearchFooter.Font.Name = 'Tahoma'
        SearchFooter.Font.Style = []
        SearchFooter.HighLightCaption = 'Highlight'
        SearchFooter.HintClose = 'Close'
        SearchFooter.HintFindNext = 'Find next occurrence'
        SearchFooter.HintFindPrev = 'Find previous occurrence'
        SearchFooter.HintHighlight = 'Highlight occurrences'
        SearchFooter.MatchCaseCaption = 'Match case'
        ShowDesignHelper = False
        Version = '6.2.1.1'
      end
      object btnBLPosLoad: TButton
        Left = 31
        Top = 38
        Width = 98
        Height = 49
        Caption = 'BL POS LOAD'
        TabOrder = 1
        OnClick = btnBLPosLoadClick
      end
      object btnHeadMoveToBL: TButton
        Left = 431
        Top = 102
        Width = 121
        Height = 25
        Caption = 'MOVE'
        TabOrder = 2
        OnClick = btnRecipePosMove
      end
      object btnBLIOOnOff: TButton
        Left = 558
        Top = 102
        Width = 121
        Height = 25
        Caption = 'IO ON/OFF'
        TabOrder = 3
        OnClick = btnBLIOOnOffClick
      end
      object btnVeriCalStart: TButton
        Left = 431
        Top = 161
        Width = 250
        Height = 91
        Caption = 'CAL START'
        TabOrder = 4
        OnClick = btnVeriCalStartClick
      end
      object btnVeriCalStop: TButton
        Left = 431
        Top = 258
        Width = 250
        Height = 91
        Caption = 'STOP'
        TabOrder = 5
        OnClick = btnVeriCalStopClick
      end
      object btnBLVerification: TButton
        Left = 431
        Top = 355
        Width = 250
        Height = 91
        Caption = 'VERIFICATION START'
        TabOrder = 6
        OnClick = btnBLVerificationClick
      end
      object rgHeadSelect: TRadioGroup
        Left = 135
        Top = 27
        Width = 256
        Height = 60
        Caption = ' Select Head'
        Columns = 2
        ItemIndex = 0
        Items.Strings = (
          'Front Left'
          'Front Right'
          'Rear  Left'
          'Rear Right')
        TabOrder = 7
      end
      object Button2: TButton
        Left = 431
        Top = 452
        Width = 250
        Height = 91
        Caption = 'Uniformity Test START'
        TabOrder = 8
        OnClick = Button2Click
      end
    end
    object tabBL: TTabSheet
      Caption = 'Back Light'
      ImageIndex = 1
      TabVisible = False
      object sbtnBLRecipeCalStart: TSpeedButton
        Left = 665
        Top = 91
        Width = 133
        Height = 40
        Caption = 'Start Calibration'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        OnClick = sbtnBLRecipeCalStartClick
      end
      object sbtnBLRecipeCalStop: TSpeedButton
        Left = 665
        Top = 229
        Width = 133
        Height = 40
        Caption = 'Stop'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        OnClick = sbtnBLRecipeCalStopClick
      end
      object lblMea: TLabel
        Left = 793
        Top = 538
        Width = 30
        Height = 19
        Caption = 'NIT'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -16
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
      end
      object lblRunENG: TLabel
        Left = 793
        Top = 587
        Width = 30
        Height = 19
        Caption = 'NIT'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -16
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
      end
      object pnlMea: TPanel
        Left = 689
        Top = 515
        Width = 98
        Height = 42
        Caption = '-'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -21
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object GroupBox2: TGroupBox
        Left = 287
        Top = 455
        Width = 370
        Height = 159
        Caption = 'Default(Center) Calibration'
        TabOrder = 1
        object sbtnCalStop: TSpeedButton
          Left = 287
          Top = 106
          Width = 80
          Height = 34
          Caption = 'STOP'
          OnClick = sbtnCalStopClick
        end
        object sbtnMapDataCal: TSpeedButton
          Left = 287
          Top = 69
          Width = 80
          Height = 30
          Caption = 'Make Map Data'
          OnClick = sbtnMapDataCalClick
        end
        object sbtnDefaultCal: TSpeedButton
          Left = 287
          Top = 37
          Width = 80
          Height = 30
          Caption = 'Calibration '
          OnClick = sbtnDefaultCalClick
        end
        object sbtnBLDefaultRun: TSpeedButton
          Left = 85
          Top = 96
          Width = 69
          Height = 30
          Caption = 'Start'
          OnClick = sbtnBLDefaultRunClick
        end
        object edtCalHeadNum: TLabeledEdit
          Left = 5
          Top = 56
          Width = 69
          Height = 21
          EditLabel.Width = 65
          EditLabel.Height = 13
          EditLabel.Caption = 'Head Number'
          ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
          TabOrder = 0
        end
        object edtCalIONum: TLabeledEdit
          Left = 85
          Top = 56
          Width = 69
          Height = 21
          EditLabel.Width = 52
          EditLabel.Height = 13
          EditLabel.Caption = 'IO Number'
          ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
          TabOrder = 1
        end
        object edtDefaultRunNit: TLabeledEdit
          Left = 5
          Top = 104
          Width = 69
          Height = 21
          EditLabel.Width = 39
          EditLabel.Height = 13
          EditLabel.Caption = 'Run NIT'
          ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
          TabOrder = 2
        end
        object rgrpSelectMEA: TRadioGroup
          Left = 159
          Top = 35
          Width = 125
          Height = 105
          Caption = 'Select Measure Device'
          ItemIndex = 0
          Items.Strings = (
            '1'
            '2')
          TabOrder = 3
        end
      end
      inline fmBLMea1: TfmBLMea
        Left = 10
        Top = 42
        Width = 260
        Height = 226
        Color = clGradientInactiveCaption
        ParentBackground = False
        ParentColor = False
        TabOrder = 2
        ExplicitLeft = 10
        ExplicitTop = 42
        inherited pnlName: TPanel
          Left = 4
          ExplicitLeft = 4
        end
      end
      object chkMapUse: TCheckBox
        Left = 689
        Top = 492
        Width = 97
        Height = 17
        Caption = 'MAP DATA '
        TabOrder = 3
      end
      object btnBLRecipeLoad: TButton
        Left = 665
        Top = 45
        Width = 133
        Height = 40
        Caption = 'RECIPE LOAD'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        TabOrder = 4
        OnClick = btnBLRecipeLoadClick
      end
      object agrdBLPos: TAdvStringGrid
        Left = 287
        Top = 46
        Width = 372
        Height = 403
        Cursor = crDefault
        ColCount = 7
        DefaultColWidth = 52
        DrawingStyle = gdsClassic
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        ScrollBars = ssBoth
        TabOrder = 5
        HoverRowCells = [hcNormal, hcSelected]
        ActiveCellFont.Charset = DEFAULT_CHARSET
        ActiveCellFont.Color = clWindowText
        ActiveCellFont.Height = -11
        ActiveCellFont.Name = 'Tahoma'
        ActiveCellFont.Style = [fsBold]
        ControlLook.FixedGradientHoverFrom = clGray
        ControlLook.FixedGradientHoverTo = clWhite
        ControlLook.FixedGradientDownFrom = clGray
        ControlLook.FixedGradientDownTo = clSilver
        ControlLook.DropDownHeader.Font.Charset = DEFAULT_CHARSET
        ControlLook.DropDownHeader.Font.Color = clWindowText
        ControlLook.DropDownHeader.Font.Height = -11
        ControlLook.DropDownHeader.Font.Name = 'Tahoma'
        ControlLook.DropDownHeader.Font.Style = []
        ControlLook.DropDownHeader.Visible = True
        ControlLook.DropDownHeader.Buttons = <>
        ControlLook.DropDownFooter.Font.Charset = DEFAULT_CHARSET
        ControlLook.DropDownFooter.Font.Color = clWindowText
        ControlLook.DropDownFooter.Font.Height = -11
        ControlLook.DropDownFooter.Font.Name = 'Tahoma'
        ControlLook.DropDownFooter.Font.Style = []
        ControlLook.DropDownFooter.Visible = True
        ControlLook.DropDownFooter.Buttons = <>
        Filter = <>
        FilterDropDown.Font.Charset = DEFAULT_CHARSET
        FilterDropDown.Font.Color = clWindowText
        FilterDropDown.Font.Height = -11
        FilterDropDown.Font.Name = 'Tahoma'
        FilterDropDown.Font.Style = []
        FilterDropDownClear = '(All)'
        FixedColWidth = 52
        FixedRowHeight = 22
        FixedFont.Charset = DEFAULT_CHARSET
        FixedFont.Color = clWindowText
        FixedFont.Height = -11
        FixedFont.Name = 'Tahoma'
        FixedFont.Style = [fsBold]
        FloatFormat = '%.2f'
        PrintSettings.DateFormat = 'dd/mm/yyyy'
        PrintSettings.Font.Charset = DEFAULT_CHARSET
        PrintSettings.Font.Color = clWindowText
        PrintSettings.Font.Height = -11
        PrintSettings.Font.Name = 'Tahoma'
        PrintSettings.Font.Style = []
        PrintSettings.FixedFont.Charset = DEFAULT_CHARSET
        PrintSettings.FixedFont.Color = clWindowText
        PrintSettings.FixedFont.Height = -11
        PrintSettings.FixedFont.Name = 'Tahoma'
        PrintSettings.FixedFont.Style = []
        PrintSettings.HeaderFont.Charset = DEFAULT_CHARSET
        PrintSettings.HeaderFont.Color = clWindowText
        PrintSettings.HeaderFont.Height = -11
        PrintSettings.HeaderFont.Name = 'Tahoma'
        PrintSettings.HeaderFont.Style = []
        PrintSettings.FooterFont.Charset = DEFAULT_CHARSET
        PrintSettings.FooterFont.Color = clWindowText
        PrintSettings.FooterFont.Height = -11
        PrintSettings.FooterFont.Name = 'Tahoma'
        PrintSettings.FooterFont.Style = []
        PrintSettings.PageNumSep = '/'
        SearchFooter.FindNextCaption = 'Find &next'
        SearchFooter.FindPrevCaption = 'Find &previous'
        SearchFooter.Font.Charset = DEFAULT_CHARSET
        SearchFooter.Font.Color = clWindowText
        SearchFooter.Font.Height = -11
        SearchFooter.Font.Name = 'Tahoma'
        SearchFooter.Font.Style = []
        SearchFooter.HighLightCaption = 'Highlight'
        SearchFooter.HintClose = 'Close'
        SearchFooter.HintFindNext = 'Find next occurrence'
        SearchFooter.HintFindPrev = 'Find previous occurrence'
        SearchFooter.HintHighlight = 'Highlight occurrences'
        SearchFooter.MatchCaseCaption = 'Match case'
        ShowDesignHelper = False
        Version = '6.2.1.1'
      end
      object cboxRealENG: TCheckBox
        Left = 689
        Top = 469
        Width = 97
        Height = 17
        Caption = 'REAL_ENG'
        TabOrder = 6
        Visible = False
      end
      object Button1: TButton
        Left = 665
        Top = 137
        Width = 133
        Height = 40
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        TabOrder = 7
        OnClick = Button1Click
      end
      object pnlRecipeName: TPanel
        Left = 391
        Top = 5
        Width = 268
        Height = 39
        Color = clSilver
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 8
      end
      object btnBLRunStart: TButton
        Left = 665
        Top = 183
        Width = 133
        Height = 40
        Caption = 'Start Run'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        TabOrder = 9
        OnClick = btnBLRunStartClick
      end
      object Panel1: TPanel
        Left = 287
        Top = 5
        Width = 103
        Height = 39
        Caption = 'Recipe Name :'
        Color = clGray
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 10
      end
      object rgrpBLHead: TRadioGroup
        Left = 12
        Top = 274
        Width = 258
        Height = 58
        Caption = 'B/L Head Selection'
        Columns = 3
        ItemIndex = 0
        Items.Strings = (
          'R/L'
          'F/L'
          'R/R'
          'F/R')
        TabOrder = 11
        OnClick = rgrpBLHeadClick
      end
      object pnlRunENG: TPanel
        Left = 689
        Top = 563
        Width = 98
        Height = 42
        Caption = '-'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -21
        Font.Name = 'Arial'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 12
      end
      inline fmBLFL: TfmBL
        Left = 10
        Top = 332
        Width = 260
        Height = 282
        Color = clGradientInactiveCaption
        ParentBackground = False
        ParentColor = False
        TabOrder = 13
        ExplicitLeft = 10
        ExplicitTop = 332
      end
      object rgrpBLMEA: TRadioGroup
        Left = 12
        Top = 3
        Width = 258
        Height = 41
        Caption = 'B/L Measurement Selection'
        Columns = 2
        ItemIndex = 0
        Items.Strings = (
          'Front Right'
          'Rear Left')
        TabOrder = 14
        OnClick = rgrpBLMEAClick
      end
    end
  end
  object rgRot: TRadioGroup
    Left = 0
    Top = 630
    Width = 420
    Height = 60
    Caption = 'Rotation'
    Columns = 5
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ItemIndex = 0
    Items.Strings = (
      '0'
      '90'
      '180'
      '-90'
      'Real')
    ParentFont = False
    TabOrder = 2
  end
  object pnlBLNum: TPanel
    Left = 426
    Top = 636
    Width = 176
    Height = 54
    Caption = 'BL : '
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 3
  end
  object tmrViewBLCal: TTimer
    Enabled = False
    Interval = 100
    OnTimer = tmrViewBLCalTimer
    Left = 488
    Top = 72
  end
  object tmrBLVeriCal: TTimer
    Enabled = False
    Interval = 50
    OnTimer = tmrBLVeriCalTimer
    Left = 1280
    Top = 344
  end
  object tmrBLVerification: TTimer
    Enabled = False
    Interval = 50
    OnTimer = tmrBLVerificationTimer
    Left = 1320
    Top = 336
  end
  object tmrUniformaityTest: TTimer
    Enabled = False
    Interval = 50
    OnTimer = tmrUniformaityTestTimer
    Left = 1320
    Top = 424
  end
end
