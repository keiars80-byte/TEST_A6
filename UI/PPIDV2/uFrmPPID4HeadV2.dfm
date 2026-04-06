object frmPPID4HeadV2: TfrmPPID4HeadV2
  Left = 0
  Top = 0
  ActiveControl = s
  BorderIcons = [biSystemMenu, biMinimize]
  Caption = 'PPID'
  ClientHeight = 752
  ClientWidth = 1184
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnCloseQuery = FormCloseQuery
  OnDestroy = FormDestroy
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Panel30: TPanel
    Left = 0
    Top = 0
    Width = 1184
    Height = 753
    Align = alTop
    Caption = 'Panel30'
    TabOrder = 0
    object Panel37: TPanel
      Left = 1
      Top = 711
      Width = 1182
      Height = 41
      Align = alBottom
      TabOrder = 1
      object btnOpen: TSpeedButton
        Left = 680
        Top = 0
        Width = 98
        Height = 33
        Caption = 'Open'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        OnClick = btnOpenClick
      end
      object btnSave: TSpeedButton
        Left = 778
        Top = 0
        Width = 93
        Height = 33
        Caption = 'Save'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        OnClick = btnSaveClick
      end
      object btnSaveAs: TSpeedButton
        Left = 872
        Top = 0
        Width = 93
        Height = 33
        Caption = 'Save as'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        OnClick = btnSaveAsClick
      end
      object btnNew: TSpeedButton
        Left = 570
        Top = 0
        Width = 109
        Height = 33
        Caption = 'New'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        OnClick = btnNewClick
      end
      object btnMoveAvoid: TSpeedButton
        Left = 5
        Top = -1
        Width = 288
        Height = 33
        Caption = 'Move to avoid'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clFuchsia
        Font.Height = -19
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnMoveAvoidClick
      end
      object btnClose: TSpeedButton
        Left = 1059
        Top = 0
        Width = 109
        Height = 33
        Caption = 'Close'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clBlue
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        OnClick = btnCloseClick
      end
      object btnAllJobStop: TSpeedButton
        Left = 305
        Top = 0
        Width = 211
        Height = 33
        Caption = 'All Stop'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clBlue
        Font.Height = -19
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnAllJobStopClick
      end
      object btnDelete: TSpeedButton
        Left = 965
        Top = 0
        Width = 93
        Height = 33
        Caption = 'Delete'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        OnClick = btnDeleteClick
      end
    end
    object s: TPageControl
      Left = 570
      Top = 0
      Width = 603
      Height = 705
      ActivePage = tbSubSite
      TabOrder = 0
      object tbGenral: TTabSheet
        Caption = 'General'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clBlack
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ImageIndex = 5
        ParentFont = False
        object GroupBox16: TGroupBox
          Left = 3
          Top = -3
          Width = 406
          Height = 308
          Caption = 'Basic'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          TabOrder = 0
          object btnAlignRecipeOpen: TSpeedButton
            Left = 345
            Top = 22
            Width = 27
            Height = 24
            Caption = '...'
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = btnAlignRecipeOpenClick
          end
          object sbtnExecuteAlignRecipe: TSpeedButton
            Left = 371
            Top = 22
            Width = 27
            Height = 24
            Caption = '->'
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = sbtnExecuteAlignRecipeClick
          end
          object edtAlignRecipe: TEdit
            Left = 208
            Top = 23
            Width = 134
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
          object pnlALRRDistance: TPanel
            Left = 11
            Top = 23
            Width = 194
            Height = 27
            Caption = '    Align recipe'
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
          object rdoStageAngle: TRadioGroup
            Left = 11
            Top = 137
            Width = 331
            Height = 51
            Caption = 'Stage angle'
            Columns = 4
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            Items.Strings = (
              '0'#39
              '90'#39
              '180'#39
              '-90'#39)
            ParentFont = False
            TabOrder = 2
            OnClick = rdoStageAngleClick
          end
          object rdoIonizerControl: TRadioGroup
            Left = 11
            Top = 190
            Width = 331
            Height = 56
            Caption = 'Ionizer control'
            Columns = 3
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            Items.Strings = (
              'On/Off'
              'Always ON'
              'Always Off')
            ParentFont = False
            TabOrder = 3
            Visible = False
          end
          object GroupBox3: TGroupBox
            Left = 11
            Top = 248
            Width = 331
            Height = 52
            Caption = 'Pad Scratch'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            TabOrder = 4
            Visible = False
            object chkPadScratch: TCheckBox
              Left = 9
              Top = 26
              Width = 97
              Height = 12
              Caption = 'ON'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 0
              OnClick = chkGroupSearchEnableClick
            end
          end
          object Panel29: TPanel
            Left = 11
            Top = 56
            Width = 194
            Height = 27
            Caption = '  Tester Recipe'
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
          object cboxTesterRecipe: TComboBox
            Left = 209
            Top = 56
            Width = 131
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2010'
            ParentFont = False
            TabOrder = 6
          end
          object rdoGlassType: TRadioGroup
            Left = 11
            Top = 84
            Width = 331
            Height = 51
            Caption = 'Glass Type'
            Columns = 4
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            Items.Strings = (
              'Full Glass'
              'One Half'
              'Two Half')
            ParentFont = False
            TabOrder = 7
            OnClick = rdoStageAngleClick
          end
        end
        object GroupBox17: TGroupBox
          Left = 3
          Top = 306
          Width = 406
          Height = 87
          Caption = 'Etc'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          TabOrder = 1
          object edtRevision: TEdit
            Left = 208
            Top = 24
            Width = 134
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
          object edtUpdateDate: TEdit
            Left = 208
            Top = 51
            Width = 134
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
          object Panel34: TPanel
            Left = 11
            Top = 23
            Width = 194
            Height = 27
            Caption = 'Revision'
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
          object Panel35: TPanel
            Left = 11
            Top = 51
            Width = 194
            Height = 27
            Caption = 'Update date'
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
        object GroupBox14: TGroupBox
          Left = 412
          Top = 3
          Width = 178
          Height = 182
          Caption = 'Override'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          TabOrder = 2
          object Label2: TLabel
            Left = 20
            Top = 149
            Width = 146
            Height = 16
            Caption = 'Override Max Value : 100'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clRed
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
          end
          object edtFrontLeft: TEdit
            Left = 115
            Top = 24
            Width = 52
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
          object edtFrontRight: TEdit
            Left = 115
            Top = 56
            Width = 52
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
          object edtRearLeft: TEdit
            Left = 115
            Top = 88
            Width = 52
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
          object edtRearRight: TEdit
            Left = 115
            Top = 121
            Width = 52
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
          object Panel19: TPanel
            Left = 11
            Top = 23
            Width = 102
            Height = 27
            Caption = 'Front left'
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
          object Panel20: TPanel
            Left = 11
            Top = 55
            Width = 102
            Height = 27
            Caption = 'Front right'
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
          object Panel21: TPanel
            Left = 11
            Top = 87
            Width = 102
            Height = 27
            Caption = 'Rear left'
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
          object Panel22: TPanel
            Left = 11
            Top = 119
            Width = 102
            Height = 27
            Caption = 'Rear right'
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
        end
        object GroupBox15: TGroupBox
          Left = 3
          Top = 395
          Width = 406
          Height = 279
          Caption = 'Vision'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          TabOrder = 3
          object sbtnLoadVisionRecipe: TSpeedButton
            Left = 369
            Top = 23
            Width = 27
            Height = 24
            Caption = '->'
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = sbtnLoadVisionRecipeClick
          end
          object Panel23: TPanel
            Left = 11
            Top = 23
            Width = 194
            Height = 27
            Caption = 'Vision recipe'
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
          object Panel24: TPanel
            Left = 11
            Top = 79
            Width = 194
            Height = 27
            Caption = 'Group auto focus'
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
          object Panel25: TPanel
            Left = 11
            Top = 51
            Width = 194
            Height = 27
            Caption = 'Group search'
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
          object Panel26: TPanel
            Left = 11
            Top = 161
            Width = 194
            Height = 27
            Caption = 'Search fail skip'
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
          object Panel27: TPanel
            Left = 11
            Top = 189
            Width = 194
            Height = 27
            Caption = 'Image save(contact)'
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
          object Panel28: TPanel
            Left = 11
            Top = 217
            Width = 194
            Height = 27
            Caption = 'Image save(align)'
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
          object GroupBox19: TGroupBox
            Left = 208
            Top = 51
            Width = 155
            Height = 26
            TabOrder = 6
            object chkGroupSearchEnable: TCheckBox
              Left = 15
              Top = 10
              Width = 97
              Height = 12
              Caption = 'ON'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 0
              OnClick = chkGroupSearchEnableClick
            end
          end
          object GroupBox20: TGroupBox
            Left = 208
            Top = 161
            Width = 155
            Height = 26
            TabOrder = 7
            object chkSearchFailSkip: TCheckBox
              Left = 15
              Top = 7
              Width = 42
              Height = 12
              Caption = 'ON'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 0
            end
            object chkSearchFailSkip_ContactUse: TCheckBox
              Left = 69
              Top = 7
              Width = 83
              Height = 12
              Caption = 'Contact Skip'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 1
            end
          end
          object GroupBox21: TGroupBox
            Left = 208
            Top = 190
            Width = 155
            Height = 27
            TabOrder = 8
            object chkImageSaveContact: TCheckBox
              Left = 15
              Top = 7
              Width = 97
              Height = 12
              Caption = 'ON'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 0
            end
          end
          object GroupBox22: TGroupBox
            Left = 208
            Top = 219
            Width = 155
            Height = 26
            TabOrder = 9
            object chkImageSaveAlign: TCheckBox
              Left = 15
              Top = 7
              Width = 97
              Height = 12
              Caption = 'ON'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 0
            end
          end
          object Panel1: TPanel
            Left = 11
            Top = 133
            Width = 194
            Height = 27
            Caption = 'Focus map'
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
          object GroupBox24: TGroupBox
            Left = 208
            Top = 133
            Width = 155
            Height = 25
            TabOrder = 11
            object chkFocusMap: TCheckBox
              Left = 15
              Top = 10
              Width = 97
              Height = 12
              Caption = 'ON'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 0
              OnClick = chkFocusMapClick
            end
          end
          object Panel36: TPanel
            Left = 11
            Top = 106
            Width = 194
            Height = 27
            Caption = 'Pad search'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 12
            Visible = False
          end
          object GroupBox25: TGroupBox
            Left = 208
            Top = 106
            Width = 155
            Height = 26
            TabOrder = 13
            Visible = False
            object chkPadSearchEnable: TCheckBox
              Left = 15
              Top = 7
              Width = 97
              Height = 12
              Caption = 'ON'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 0
            end
          end
          object GroupBox18: TGroupBox
            Left = 208
            Top = 79
            Width = 155
            Height = 26
            TabOrder = 14
            object chkFocusEnable: TCheckBox
              Left = 15
              Top = 8
              Width = 97
              Height = 12
              Caption = 'ON'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 0
              OnClick = chkFocusEnableClick
            end
          end
          object cboxVisionRecipe: TComboBox
            Left = 208
            Top = 23
            Width = 155
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2010'
            ParentFont = False
            TabOrder = 15
          end
          object GroupBox2: TGroupBox
            Left = 208
            Top = 247
            Width = 155
            Height = 26
            TabOrder = 16
            Visible = False
            object chkBlobImagecheck: TCheckBox
              Left = 15
              Top = 7
              Width = 97
              Height = 12
              Caption = 'ON'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = []
              ParentFont = False
              TabOrder = 0
              Visible = False
            end
          end
          object Panel15: TPanel
            Left = 11
            Top = 245
            Width = 194
            Height = 27
            Caption = 'Blob Image Check'
            Color = 14520184
            Font.Charset = ANSI_CHARSET
            Font.Color = clWhite
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 17
            Visible = False
          end
        end
        object MMG: TGroupBox
          Left = 412
          Top = 296
          Width = 178
          Height = 106
          Caption = 'MMG'
          TabOrder = 4
          object sbtnSubPPIDOpen: TSpeedButton
            Left = 140
            Top = 61
            Width = 27
            Height = 24
            Caption = '...'
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = sbtnSubPPIDOpenClick
          end
          object Panel14: TPanel
            Left = 11
            Top = 28
            Width = 156
            Height = 27
            Caption = 'SUB-PPID'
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
          object edtMMGPPID: TEdit
            Left = 11
            Top = 61
            Width = 126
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
        end
        object GroupBox6: TGroupBox
          Left = 414
          Top = 408
          Width = 178
          Height = 93
          Caption = 'Function'
          TabOrder = 5
          object chk_TransferMode: TCheckBox
            Left = 15
            Top = 26
            Width = 122
            Height = 12
            Caption = 'TRANSFER MODE'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            TabOrder = 0
            OnClick = chkGroupSearchEnableClick
          end
          object chk_RecipeUseEnable: TCheckBox
            Left = 15
            Top = 58
            Width = 122
            Height = 12
            Caption = 'Recipe Use Enable'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            TabOrder = 1
            Visible = False
            OnClick = chkGroupSearchEnableClick
          end
        end
        object GroupBox7: TGroupBox
          Left = 415
          Top = 507
          Width = 178
          Height = 68
          Caption = 'Mea Retry Count'
          TabOrder = 6
          Visible = False
          object Panel65: TPanel
            Left = 8
            Top = 28
            Width = 62
            Height = 27
            Caption = 'Count'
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
          object edtMeaRetryCount: TEdit
            Left = 72
            Top = 29
            Width = 92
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
        end
      end
      object tbGroup: TTabSheet
        Caption = 'Group'
        ImageIndex = 1
        object pgGroup: TPageControl
          Left = -1
          Top = 3
          Width = 595
          Height = 671
          ActivePage = TabSheet5
          TabOrder = 0
          object TabSheet5: TTabSheet
            Caption = 'Group'
            object btnGroupAllSearch: TSpeedButton
              Left = 1
              Top = 503
              Width = 180
              Height = 41
              Caption = 'All Search'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentFont = False
              OnClick = btnGroupAllSearchClick
            end
            object btnGroupSearchStop: TSpeedButton
              Left = 0
              Top = 548
              Width = 180
              Height = 41
              Caption = 'All Stop'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentFont = False
              OnClick = btnGroupSearchStopClick
            end
            object btnMoveSearch: TSpeedButton
              Left = 0
              Top = 459
              Width = 180
              Height = 41
              Caption = 'Move && Search'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentFont = False
              Visible = False
              OnClick = btnMoveSearchClick
            end
            object btnGroupMove: TSpeedButton
              Left = 0
              Top = 415
              Width = 180
              Height = 41
              Caption = 'Move '
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentFont = False
              OnClick = btnGroupMoveClick
            end
            object btnLoadGroupCSV: TSpeedButton
              Left = 0
              Top = 29
              Width = 105
              Height = 28
              Caption = 'Load CSV'
              OnClick = btnLoadGroupCSVClick
            end
            object btnSaveGroupCSV: TSpeedButton
              Left = 111
              Top = 29
              Width = 105
              Height = 28
              Caption = 'Save CSV'
              OnClick = btnSaveGroupCSVClick
            end
            object btnGroupDelAll: TSpeedButton
              Left = 193
              Top = 547
              Width = 85
              Height = 38
              Caption = 'Delete all'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentFont = False
              OnClick = btnGroupDelAllClick
            end
            object btnGroupSet: TSpeedButton
              Left = 284
              Top = 415
              Width = 85
              Height = 38
              Caption = 'Set'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clFuchsia
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentFont = False
              OnClick = btnGroupSetClick
            end
            object btnBLCheck: TSpeedButton
              Left = 222
              Top = -5
              Width = 90
              Height = 28
              Caption = 'Auto BL Check'
              Visible = False
              OnClick = btnBLCheckClick
            end
            object btnThCheck: TSpeedButton
              Left = 318
              Top = 29
              Width = 90
              Height = 28
              Caption = 'Auto TH Check'
              OnClick = btnThCheckClick
            end
            object btnGroupAdd: TSpeedButton
              Left = 193
              Top = 415
              Width = 85
              Height = 38
              Caption = 'Add'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clFuchsia
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentFont = False
              OnClick = btnGroupAddClick
            end
            object btnGroupDel: TSpeedButton
              Left = 193
              Top = 503
              Width = 85
              Height = 38
              Caption = 'Delete'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentFont = False
              OnClick = btnGroupDelClick
            end
            object sbtnGroupInsert: TSpeedButton
              Left = 193
              Top = 459
              Width = 85
              Height = 38
              Caption = 'Insert'
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -11
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ParentFont = False
              OnClick = sbtnGroupInsertClick
            end
            object sbtnAngleOffsetConvert: TSpeedButton
              Left = 495
              Top = 415
              Width = 73
              Height = 38
              Caption = 'Apply Offset'
              Visible = False
              OnClick = sbtnAngleOffsetConvertClick
            end
            object rdoHeadSelect: TRadioGroup
              Left = 284
              Top = 456
              Width = 277
              Height = 127
              Caption = 'Axis'
              Columns = 2
              ItemIndex = 1
              Items.Strings = (
                'Rear left'
                'Front left'
                'Rear right'
                'Front right')
              TabOrder = 0
            end
            object chkArea: TCheckBox
              Left = 103
              Top = 6
              Width = 113
              Height = 17
              Caption = 'Show Acitve Area'
              TabOrder = 1
              Visible = False
              OnClick = chkAreaClick
            end
            object chkCopyInsert: TCheckBox
              Left = 3
              Top = 3
              Width = 97
              Height = 21
              Caption = 'Copy Insert'
              TabOrder = 2
            end
            object adsGroup: TAdvStringGrid
              Left = 3
              Top = 63
              Width = 585
              Height = 350
              Cursor = crDefault
              ColCount = 8
              DefaultRowHeight = 20
              DrawingStyle = gdsClassic
              FixedCols = 0
              RowCount = 2
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goEditing]
              ParentFont = False
              ScrollBars = ssBoth
              TabOrder = 3
              OnSelectCell = adsGroupSelectCell
              ActiveRowShow = True
              HoverRowCells = [hcNormal, hcSelected]
              OnGetAlignment = adsGroupGetAlignment
              OnAutoInsertRow = adsGroupAutoInsertRow
              OnAutoDeleteRow = adsGroupAutoDeleteRow
              OnClickCell = adsGroupClickCell
              OnGetEditorType = adsGroupGetEditorType
              OnCheckBoxClick = adsGroupCheckBoxClick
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
              FixedRowHeight = 20
              FixedFont.Charset = DEFAULT_CHARSET
              FixedFont.Color = clWindowText
              FixedFont.Height = -11
              FixedFont.Name = 'Tahoma'
              FixedFont.Style = [fsBold]
              FloatFormat = '%.2f'
              Navigation.AllowInsertRow = True
              Navigation.AllowDeleteRow = True
              Navigation.AdvanceInsert = True
              Navigation.HomeEndKey = heFirstLastRow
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
            object cboxAngleOffsetConvert: TComboBox
              Left = 399
              Top = 425
              Width = 90
              Height = 21
              ImeName = 'Microsoft IME 2010'
              TabOrder = 4
              Text = 'Selection'
              Visible = False
              Items.Strings = (
                '0->90'
                '0->180'
                '0->270'
                '90->0'
                '90->180'
                '90->270'
                '180->0'
                '180->90'
                '180->270'
                '270->0'
                '270->90'
                '270->180')
            end
            object GroupBox5: TGroupBox
              Left = 411
              Top = 1
              Width = 174
              Height = 62
              Caption = 'POSITION OFFSET'
              TabOrder = 5
              object sbtnSetPosOffset: TSpeedButton
                Left = 126
                Top = 16
                Width = 43
                Height = 41
                Caption = 'SET'
                OnClick = sbtnSetPosOffsetClick
              end
              object edtPosOffsetX: TEdit
                Left = 38
                Top = 16
                Width = 82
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
              object Panel17: TPanel
                Left = 10
                Top = 16
                Width = 22
                Height = 19
                Caption = 'X'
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
              object edtPosOffsetY: TEdit
                Left = 38
                Top = 38
                Width = 82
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
                Left = 10
                Top = 38
                Width = 22
                Height = 19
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
            end
          end
          object TabSheet6: TTabSheet
            Caption = 'Wizard'
            ImageIndex = 1
            object PageControl2: TPageControl
              Left = 0
              Top = 0
              Width = 587
              Height = 643
              ActivePage = TabSheet8
              Align = alClient
              TabOrder = 0
              object TabSheet8: TTabSheet
                Caption = 'Glass Coordinate'
                ImageIndex = 1
                object sbtnLoadGroupCSV: TSpeedButton
                  Left = 3
                  Top = 354
                  Width = 150
                  Height = 41
                  Caption = 'Load CSV'
                  OnClick = sbtnLoadGroupCSVClick
                end
                object sbtnSaveGroupCSV: TSpeedButton
                  Left = 171
                  Top = 354
                  Width = 150
                  Height = 41
                  Caption = 'Save CSV'
                  OnClick = sbtnSaveGroupCSVClick
                end
                object sbtnDeleteGroupCSVAll: TSpeedButton
                  Left = 5
                  Top = 444
                  Width = 80
                  Height = 40
                  Caption = 'Delete All'
                  OnClick = sbtnDeleteGroupCSVAllClick
                end
                object adsWizardGlass: TAdvStringGrid
                  Left = 3
                  Top = 7
                  Width = 564
                  Height = 341
                  Cursor = crDefault
                  ColCount = 2
                  DefaultRowHeight = 20
                  DrawingStyle = gdsClassic
                  FixedCols = 0
                  RowCount = 2
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clWindowText
                  Font.Height = -13
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goEditing]
                  ParentFont = False
                  ScrollBars = ssBoth
                  TabOrder = 0
                  HoverRowCells = [hcNormal, hcSelected]
                  OnGetAlignment = adsGroupGetAlignment
                  OnAutoInsertRow = adsGroupAutoInsertRow
                  OnAutoDeleteRow = adsWizardGlassAutoDeleteRow
                  OnClickCell = adsGroupClickCell
                  OnGetEditorType = adsGroupGetEditorType
                  OnCheckBoxClick = adsGroupCheckBoxClick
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
                  FixedRowHeight = 20
                  FixedFont.Charset = DEFAULT_CHARSET
                  FixedFont.Color = clWindowText
                  FixedFont.Height = -11
                  FixedFont.Name = 'Tahoma'
                  FixedFont.Style = [fsBold]
                  FloatFormat = '%.2f'
                  Navigation.AllowInsertRow = True
                  Navigation.AllowDeleteRow = True
                  Navigation.AdvanceInsert = True
                  Navigation.InsertPosition = pInsertAfter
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
                object btnCoorAll: TButton
                  Left = 3
                  Top = 398
                  Width = 318
                  Height = 40
                  Caption = 'CONVERT'
                  TabOrder = 1
                  OnClick = btnCoorAllClick
                end
                object rgrpSourceDataType: TRadioGroup
                  Left = 327
                  Top = 354
                  Width = 114
                  Height = 84
                  Caption = 'Source Data Type'
                  ItemIndex = 0
                  Items.Strings = (
                    'um'
                    'mm'
                    'cm')
                  TabOrder = 2
                end
              end
              object TabSheet7: TTabSheet
                Caption = 'Normal'
                TabVisible = False
                object GroupBox1: TGroupBox
                  Left = 11
                  Top = 133
                  Width = 278
                  Height = 344
                  Caption = 'Wizard'
                  TabOrder = 0
                  object sbtnGroupNowSet: TSpeedButton
                    Left = 24
                    Top = 87
                    Width = 118
                    Height = 22
                    Caption = 'Now Position Set'
                    OnClick = sbtnGroupNowSetClick
                  end
                  object btnWizardGroupAppend: TSpeedButton
                    Left = 24
                    Top = 193
                    Width = 236
                    Height = 22
                    Caption = 'Append'
                    OnClick = btnWizardGroupAppendClick
                  end
                  object btnAppendGroupSpace: TSpeedButton
                    Left = 24
                    Top = 292
                    Width = 236
                    Height = 22
                    Caption = 'Append'
                    OnClick = btnAppendGroupSpaceClick
                  end
                  object pnlGroupNowPos: TPanel
                    Left = 25
                    Top = 23
                    Width = 118
                    Height = 20
                    BevelKind = bkFlat
                    Caption = 'FL(1)-Now Pos'
                    Color = 14520184
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clWhite
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = [fsBold]
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 0
                  end
                  object pnlGroupNowX: TPanel
                    Left = 25
                    Top = 45
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'X'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 1
                  end
                  object pnlGroupNowY: TPanel
                    Left = 25
                    Top = 66
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'Y'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 2
                  end
                  object edtGroupNowY: TEdit
                    Left = 75
                    Top = 66
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 3
                    Text = '0'
                  end
                  object edtGroupNowX: TEdit
                    Left = 75
                    Top = 45
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 4
                    Text = '0'
                  end
                  object Panel2: TPanel
                    Left = 24
                    Top = 147
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'X'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 5
                  end
                  object edtXGroupCount: TEdit
                    Left = 74
                    Top = 147
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 6
                    Text = '0'
                  end
                  object edtYGroupCount: TEdit
                    Left = 74
                    Top = 168
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 7
                    Text = '0'
                  end
                  object Panel3: TPanel
                    Left = 24
                    Top = 168
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'Y'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 8
                  end
                  object Panel4: TPanel
                    Left = 24
                    Top = 125
                    Width = 118
                    Height = 20
                    BevelKind = bkFlat
                    Caption = 'X,Y Count'
                    Color = 14520184
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clWhite
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = [fsBold]
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 9
                  end
                  object Panel5: TPanel
                    Left = 143
                    Top = 125
                    Width = 118
                    Height = 20
                    BevelKind = bkFlat
                    Caption = 'X,Y Pitch'
                    Color = 14520184
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clWhite
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = [fsBold]
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 10
                  end
                  object Panel6: TPanel
                    Left = 143
                    Top = 147
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'X'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 11
                  end
                  object Panel7: TPanel
                    Left = 143
                    Top = 168
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'Y'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 12
                  end
                  object edtYGroupPitch: TEdit
                    Left = 193
                    Top = 168
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 13
                    Text = '0'
                  end
                  object edtXGroupPitch: TEdit
                    Left = 193
                    Top = 147
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 14
                    Text = '0'
                  end
                  object chkXSpaceEnabled: TCheckBox
                    Left = 4
                    Top = 244
                    Width = 15
                    Height = 17
                    TabOrder = 15
                  end
                  object Panel8: TPanel
                    Left = 25
                    Top = 224
                    Width = 118
                    Height = 20
                    BevelKind = bkFlat
                    Caption = 'Space Position'
                    Color = 14520184
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clWhite
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = [fsBold]
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 16
                  end
                  object Panel9: TPanel
                    Left = 142
                    Top = 224
                    Width = 118
                    Height = 20
                    BevelKind = bkFlat
                    Caption = 'Space Pitch'
                    Color = 14520184
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clWhite
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = [fsBold]
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 17
                  end
                  object Panel10: TPanel
                    Left = 144
                    Top = 246
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'X'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 18
                  end
                  object Panel11: TPanel
                    Left = 144
                    Top = 267
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'Y'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 19
                  end
                  object edtYGroupSpacePitch: TEdit
                    Left = 193
                    Top = 267
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 20
                    Text = '0'
                  end
                  object edtXGroupSpacePitch: TEdit
                    Left = 193
                    Top = 246
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 21
                    Text = '0'
                  end
                  object edtXGroupSpaceNo: TEdit
                    Left = 75
                    Top = 246
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 22
                    Text = '0'
                  end
                  object Panel12: TPanel
                    Left = 25
                    Top = 246
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'X'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 23
                  end
                  object Panel13: TPanel
                    Left = 25
                    Top = 267
                    Width = 49
                    Height = 19
                    BevelKind = bkFlat
                    Caption = 'Y'
                    Color = clSilver
                    Font.Charset = ANSI_CHARSET
                    Font.Color = clBlack
                    Font.Height = -11
                    Font.Name = 'Arial'
                    Font.Style = []
                    ParentBackground = False
                    ParentFont = False
                    TabOrder = 24
                  end
                  object edtYGroupSpaceNo: TEdit
                    Left = 75
                    Top = 267
                    Width = 67
                    Height = 21
                    ImeName = 'Microsoft IME 2003'
                    TabOrder = 25
                    Text = '0'
                  end
                  object chkYSpaceEnabled: TCheckBox
                    Left = 4
                    Top = 263
                    Width = 15
                    Height = 17
                    TabOrder = 26
                  end
                end
                object GroupBox27: TGroupBox
                  Left = 11
                  Top = 9
                  Width = 93
                  Height = 118
                  Caption = 'First Pos'
                  TabOrder = 1
                  Visible = False
                  object Image5: TImage
                    Left = 5
                    Top = 17
                    Width = 83
                    Height = 96
                    AutoSize = True
                    Picture.Data = {
                      07544269746D6170B67C0000424DB67C00000000000036000000280000005300
                      0000600000000100200000000000807C0000130B0000130B0000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000000000000000000000000000000000000000000000000000000000000000
                      0000D29D1A24D29D1A37D29D1A36D29D1A36D29D1A36D29D1A36D29D1A36D29D
                      1A36D29D1A36D29D1A36D29D1A36D29D1A36D29D1A36D29D1A36D29D1A36D29D
                      1A36D29D1A36D29D1A36D29D1A36D29D1A36D29D1A36D29D1A36D29D1A36D29D
                      1A36D29D1A36D29D1A36D29D1A36D29D1A36D29C1A36D29E1B36D39E1C36D29E
                      1E36D4A01F36D3A02036D5A02236D5A22336D5A22436D6A22636D5A42736D7A4
                      2836D7A42A36D7A62B36D8A52D36D7A72D36D9A72F36D9A73036D9A93136DAA9
                      3336D9A93436DBAB3536DBAB3736DAAC3736DCAC3936DCAC3A36DCAE3C36DDAE
                      3C36DCAF3E36DEAF3F36DEB04036DDB04136DFB04236DFB24336DEB14436E0B3
                      4636E0B34736E0B44836E1B44936E1B44A36E1B64B36E2B54C36E2B74E37E2B7
                      4F2400000000000000000000000000000000000000000000000000000000D29D
                      1A0000000000D29D1A4AD29D1A99D29D1A9DD29D1A9BD29D1A9BD29D1A9BD29D
                      1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D
                      1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D
                      1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D1A9BD29D199BD19D
                      1A9BD29D1C9BD39E1D9BD39F1E9BD49F209BD4A0219BD5A1229BD4A1249BD5A2
                      259BD6A3269BD6A3289BD7A4299BD6A52A9BD7A62C9BD8A62D9BD8A62E9BD9A7
                      2F9BD8A8319BD9A8329BDAA9339BDAAA349BDBAA369BDBAB379BDBAB389BDCAC
                      399BDBAD3B9BDCAD3C9BDDAE3D9BDDAE3E9BDEAF3F9BDDB0419BDEB0429BDEB1
                      439BDEB1449BDFB2459BE0B3469BE0B4489BE1B4499BE1B44A9BE1B54B9BE2B5
                      4C9BE2B64D9BE2B74E9BE3B8509DE2B85199E4B9524A00000000E4BA55000000
                      0000000000000000000000000000D29D1A6CD29D1A9BD29D1A99D29D1A99D29D
                      1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D
                      1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D
                      1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D
                      1A99D29D1999D19D1B99D29E1C99D39E1D99D39F1F99D4A02099D4A02199D5A1
                      2399D4A22499D5A22599D6A32799D6A42899D7A42999D6A52B99D7A62C99D8A6
                      2D99D8A72E99D9A73099D8A83199D9A93299DAA93399DAAA3599DBAB3699DBAB
                      3799DBAB3899DCAC3A99DBAD3B99DCAE3C99DDAE3D99DDAE3E99DEAF4099DDB0
                      4199DEB14299DEB14399DEB14499DFB24599E0B34799E0B44899E1B44999E1B5
                      4A99E1B54B99E2B54C99E2B64D99E2B74F99E3B85099E2B85199E3B95299E3B9
                      539BE3B9546C00000000000000000000000000000000D29D1A4AD29D1A9BD29D
                      1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D
                      1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D
                      1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D29D
                      1A99D29D1A99D29D1A99D29D1999D19D1B99D29E1C99D39E1D99D39F1F99D4A0
                      2099D4A02199D5A12399D4A22499D5A22599D6A32799D6A42899D7A42999D6A5
                      2B99D7A62C99D8A62D99D8A72E99D9A73099D8A83199D9A93299DAA93399DAAA
                      3599DBAB3699DBAB3799DBAB3899DCAC3A99DBAD3B99DCAE3C99DDAE3D99DDAE
                      3E99DEAF4099DDB04199DEB14299DEB14399DEB14499DFB24599E0B34799E0B4
                      4899E1B44999E1B54A99E1B54B99E2B54C99E2B64D99E2B74F99E3B85099E2B8
                      5199E3B95299E3B95399E3BA5499E4BA559BE4BA564A00000000000000000000
                      0000D29D1A99D29D1A99D29D1A99D29D1A99D29D1A99D19C1A99D59F1996CF9B
                      199ACC981A9ECC981A9ECC991A9ECC991A9ECC991A9ECC991B9ECC991A9ECC99
                      1A9ECC991A9ECC991A9ECC991B9ECC991B9ECD991B9ECD991B9ECD9A1B9ECD9A
                      1B9ECD9A1B9ECD9A1B9ECD9A1B9ECD9A1B9ECD9A1C9ECE9B1C9ECE9B1E9ECF9C
                      209ECF9D209ED09E229ED09E249ED19F259ED1A0269ED2A0289ED2A1299ED5A5
                      2F9FD6A631A0D3A32C9ED4A32E9ED4A42F9ED4A5309ED5A5319ED5A6339ED5A6
                      349ED5A6359ED6A7369ED6A8379ED6A8389ED7A9399ED7A93A9ED7AA3C9ED8AA
                      3C9ED8AB3E9ED8AB3F9ED8AB409ED8AC419ED9AD429ED9AD439ED9AE449ED9AE
                      459EDAAE469EDAAF479EDAB0489EDAB0499EDBB04A9EDBB14B9EDBB14C9EDCB2
                      4D9EE0B64F9AE6BA5296E3B85299E3B95399E3BA5499E4BA5599E4BA5699E4BB
                      57990000000000000000D29D1A24D29D1A9DD29D1A99D29D1A99D29D1A99D29D
                      1A98C5941AA4A27B1ED49B771FE49C7820E39D7921E39E7A21E39F7A22E39F7C
                      23E3A17D23E3A27D24E3A37E24E3A37F25E3A47F26E3A58027E3A68127E3A682
                      28E3A78329E3A88329E3A9842AE3AA852BE3AB852CE3AB862CE3AC872DE3AD88
                      2EE3AF8930E3B08B32E3B18B33E3B28D34E3B38F36E3B58F38E3B69139E3B692
                      3BE3B8923DE3B8933EE2CFAF62F7D3B56AFCB9943FE2B99541E3B99541E3B895
                      41E3B89442E3B79442E3B79442E3B59342E3B59342E3B49342E3B49242E3B392
                      43E3B29143E3B29143E3B19143E3B19043E3B09043E3B09043E3AF8F44E3AF8F
                      43E3AE8F43E3AD8E43E3AC8D44E3AC8D44E3AC8D44E3AB8C44E3AA8C44E3AA8B
                      44E3A98B44E3A88B44E3A88A45E3A78A45E4AF9047D4D6AE50A4E4BA5498E4BA
                      5599E4BA5699E4BB5799E5BB589DE5BC592100000000D29D1A37D29D1A9BD29D
                      1A99D29D1A99D19C1A99C6941AA39B771DE19D771FDF9D781FE09F7A20DFA07B
                      21DEA17C21DEA27C22DEA27D23DEA37F23DEA47F24DEA58024DEA68125DEA781
                      26DEA78227DEA98328DEA98428DEAA8529DEAB852ADEAC862ADEAD872BDEAE87
                      2CDEAE882CDEAF892EDEB18B30DEB28C31DEB38E32DEB58E34DEB59036DEB791
                      38DEB89239DEB9933BDEBA953CDEBB963EDEBC973FDED0B062F2D4B569F7BC97
                      41DDBD9842DEBC9843DEBC9743DEBB9743DEBA9743DEBA9643DEB99644DEB896
                      44DEB89543DEB89544DEB69544DEB79445DEB59444DEB59344DEB49344DEB393
                      45DEB39245DEB39245DEB29245DEB19145DEB19145DEB09045DEAF9045DEAF90
                      45DEAE9046DEAE8F46DEAD8F45DEAC8E46DEAC8D46DEAA8C46DFAA8C45E0A88B
                      45DFA78B46E1D8B052A3E4BA5699E4BB5799E5BB5899E5BC599BE6BC5A370000
                      0000D29D1A36D29D1A9BD29D1A99D29D1A99D59F1996A27B1CD29C781EDF9D77
                      1FDF9A761EE48F6E1EF68B6B1DFC8C6B1DFC8B6B1EFC8C6C1EFC8C6C1EFC8C6C
                      1EFC8C6C1EFC8C6C1EFC8C6C1EFC8C6C1EFC8C6C1EFC8C6C1EFC8C6C1EFC8D6C
                      1EFC8D6C1EFC8D6C1EFC8C6C1EFC8C6C1EFC8D6C1FFC8D6D20FC8D6E21FC8E6D
                      22FC8F6F23FC8F6F24FC8F6F25FC8F7025FC8F7026FC907127FC907128FC8F70
                      28FCC0A259FECAAC64FE8F7029FC91732CFC91732CFC92742DFC92742EFC9274
                      2FFC92742FFC927630FC937631FC937632FC937632FC937733FC937733FC9376
                      34FC937735FC937836FC957836FC957837FC947837FC947938FC947939FC9579
                      3AFC95793AFC957A3AFC957B3CFC957B3CFC957B3DFC957B3DFC967C3EFC967C
                      3FFC9A7F41F6A68945E4A88C47DFA98C47DFB09249D2E8BE5896E5BB5899E5BC
                      5999E5BD5B9BE6BE5C3600000000D29D1A36D29D1A9BD29D1A99D29D1A99CB98
                      1A9E98751DE49C781EE098751EE5896A1EFF8B6B1EFE8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B
                      1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F
                      26FF8E6F27FF8E6F27FF8C6E27FFBFA159FFCAAC64FF8C6E28FF8E712BFF8F72
                      2CFF8F722DFF90722DFF90732EFF90732FFF907330FF917430FF917431FF9175
                      32FF917533FF917433FF927534FF917635FF927736FF927736FF937637FF9377
                      37FF937738FF937839FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A
                      3DFF957B3EFF947B3FFF957B3FFF967B40FE957B40FFA58846E5A98B47E0A58A
                      47E4DFB6569EE5BC5999E5BD5B99E6BE5C9BE6BD5D3600000000D29D1A36D29D
                      1A9BD29D1A99D29D1A99C1911AA899761DE29C781EDE8B6B1EFC8B6B1EFE8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E
                      24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8C6E28FFBFA159FFCAAC
                      65FF8C6E28FF8F722CFF8F722DFF90722DFF90732EFF90732FFF907330FF9174
                      30FF917431FF917532FF917533FF917433FF927534FF917635FF927736FF9277
                      36FF937637FF937737FF937738FF937839FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FE977D42FCA98D48DEA78A47E2D3AE54A8E5BD5B99E6BE5C99E6BE5D9BE7BF
                      5E3600000000D29D1A36D29D1A9BD29D1A99D29D1A99C1911AA899761DE29774
                      1EE68A6A1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D
                      22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E70
                      29FF8C6F28FFBFA25AFFCAAD66FF8D6F29FF8F722DFF90722DFF90732EFF9073
                      2FFF907330FF917430FF917431FF917532FF917533FF917433FF927534FF9176
                      35FF927736FF927736FF937637FF937737FF937738FF937839FF94783AFF9479
                      3AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B
                      40FF967C40FF967C41FF967C41FF957C42FFA58947E6A78C48E2D3AE56A8E6BE
                      5C99E6BE5D99E6BF5E9BE7BE5F3600000000D29D1A36D29D1A9BD29D1A99D29D
                      1A99C1911AA899761DE294721EEB8A6A1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B
                      21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F
                      27FF8E7028FF8E7029FF8E712AFF8D6F29FFBFA25BFFCBAD66FF8D6F2AFF9072
                      2DFF90732EFF90732FFF907330FF917430FF917431FF917532FF917533FF9174
                      33FF927534FF917635FF927736FF927736FF937637FF937737FF937738FF9378
                      39FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B
                      3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D42FF967C42FFA286
                      47EBA78B49E2D4AF57A8E6BE5D99E6BF5E99E7BF5F9BE7C0603600000000D29D
                      1A36D29D1A9BD29D1A99D29D1A99C1911AA899761DE294721EEB8A6A1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B
                      1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F
                      26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F712AFF8D6F2AFFC0A3
                      5CFFCBAD67FF8D6F2BFF90732EFF90732FFF907330FF917430FF917431FF9175
                      32FF917533FF917433FF927534FF917635FF927736FF927736FF937637FF9377
                      37FF937738FF937839FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A
                      3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D
                      42FF967C42FF967D43FFA28748EBA78C4AE2D4AF58A8E6BF5E99E7BF5F99E7C0
                      609BE8BF613600000000D29D1A36D29D1A9BD29D1A99D29D1A99C1911AA89976
                      1DE294721EEB8A6A1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E
                      24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F71
                      2AFF8E712BFF8E702BFFC0A35CFFCBAE68FF8D702BFF90732FFF907330FF9174
                      30FF917431FF917532FF917533FF917433FF927534FF917635FF927736FF9277
                      36FF937637FF937737FF937738FF937839FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FF967C41FF957D42FF967C42FF967D43FF967D44FFA28748EBA88C4BE2D4B0
                      58A8E7BF5F99E7C06099E8C0619BE7C1623600000000D29D1A36D29D1A9BD29D
                      1A99D29D1A99C1911AA899761DE294721EEB8A6A1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D
                      22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E70
                      29FF8E712AFF8F712AFF8E712BFF8F722CFF8E702BFFC0A35DFFCBAF69FF8D71
                      2CFF907330FF917430FF917431FF917532FF917533FF917433FF927534FF9176
                      35FF927736FF927736FF937637FF937737FF937738FF937839FF94783AFF9479
                      3AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B
                      40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D43FF977D44FF967D
                      45FFA28749EBA88C4BE2D5B059A8E7C06099E8C06199E8C1629BE9C063360000
                      0000D29D1A36D29D1A9BD29D1A99D29D1A99C1911AA899761DE294721EEB8A6A
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B
                      21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F
                      27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF8E70
                      2CFFC1A45EFFCBAF69FF8D712DFF917430FF917431FF917532FF917533FF9174
                      33FF927534FF917635FF927736FF927736FF937637FF937737FF937738FF9378
                      39FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B
                      3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D
                      43FF977D44FF977E45FF967E45FFA2884AEBA88D4CE2D5B15AA8E8C06199E8C1
                      6299E9C1639BE9C2643600000000D29D1A36D29D1A9BD29D1A99D29D1A99C191
                      1AA899761DE294721EEB8A6A1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B
                      1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F
                      26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F72
                      2CFF8F722DFF90722DFF8E712DFFC1A45FFFCCAF6AFF8E712EFF917431FF9175
                      32FF917533FF917433FF927534FF917635FF927736FF927736FF937637FF9377
                      37FF937738FF937839FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A
                      3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D
                      42FF967C42FF967D43FF977D44FF977E45FF977E46FF967E46FFA3884AEBA88D
                      4DE2D5B15BA8E8C16299E9C16399E9C2649BE8C1653600000000D29D1A36D29D
                      1A9BD29D1A99D29D1A99C1911AA899761DE294721EEB8A6A1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E
                      24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F71
                      2AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF8E722EFFC1A45FFFCCAF
                      6BFF8E712EFF917532FF917533FF917433FF927534FF917635FF927736FF9277
                      36FF937637FF937737FF937738FF937839FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F
                      46FF977F47FFA3884BEBA88D4DE2D6B25CA8E9C16399E9C26499E9C2659BEAC3
                      663600000000D29D1A36D29D1A9BD29D1A99D29D1A99C1911AA899761DE29472
                      1EEB8A6A1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D
                      22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E70
                      29FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF9073
                      2FFF8E722EFFC1A560FFCCB06CFF8E722FFF917533FF917433FF927534FF9176
                      35FF927736FF927736FF937637FF937737FF937738FF937839FF94783AFF9479
                      3AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B
                      40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E
                      45FF977E46FF967F46FF977F47FF977F47FFA3894CEBA98E4EE2D6B25DA8E9C2
                      6499E9C26599EAC3669BEAC2673600000000D29D1A36D29D1A9BD29D1A99D29D
                      1A99C1911AA899761DE294721EEB8A6A1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B
                      21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F
                      27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF9072
                      2DFF90732EFF90732FFF907330FF8F722FFFC1A561FFCCB06CFF8E7230FF9174
                      33FF927534FF917635FF927736FF927736FF937637FF937737FF937738FF9378
                      39FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B
                      3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D
                      43FF977D44FF977E45FF977E46FF967F46FF977F47FF978048FF977F48FFA389
                      4CEBA98E4FE2D6B35EA8E9C26599EAC36699EAC3679BEAC4683600000000D29D
                      1A36D29D1A9BD29D1A99D29D1A99C1911AA899761DE294721EEB8A6A1EFF8B6B
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B
                      1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F
                      26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F72
                      2CFF8F722DFF90722DFF90732EFF90732FFF907330FF917430FF8F7230FFC2A6
                      62FFCCB06DFF8E7231FF927534FF917635FF927736FF927736FF937637FF9377
                      37FF937738FF937839FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A
                      3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D
                      42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F46FF977F47FF9780
                      48FF988048FF977F48FFA4894DEBA98E4FE2D6B35FA8EAC36699EAC36799E9C4
                      689BEAC3693600000000D29D1A36D29D1A9BD29D1A99D29D1A99C1911AA89976
                      1DE294721EEB8A6A1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B
                      1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E
                      24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F71
                      2AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF90732FFF907330FF9174
                      30FF917431FF8F7331FFC2A662FFCDB16EFF8F7331FF917635FF927736FF9277
                      36FF937637FF937737FF937738FF937839FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F
                      46FF977F47FF978048FF988048FF988049FF988049FFA48A4EEBA98F50E2D7B3
                      60A8EAC36799E9C46899EAC4699BEAC56A3600000000D29D1A36D29D1A9BD29D
                      1A99D29D1A99C1911AA899761DE294721EEB8A6A1EFF8B6B1EFF8B6B1EFF8B6B
                      1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D
                      22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E70
                      29FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF9073
                      2FFF907330FF917430FF917431FF917532FF8F7331FFC2A663FFCDB16FFF8F73
                      32FF927736FF927736FF937637FF937737FF937738FF937839FF94783AFF9479
                      3AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B
                      40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E
                      45FF977E46FF967F46FF977F47FF978048FF988048FF988049FF998049FF9880
                      4AFFA48A4EEBAA8F51E2D7B461A8E9C46899EAC46999EAC56A9BEBC56B360000
                      0000D29D1A36D29D1A9BD29D1A99D29D1A99C1911AA899761DE294721EEB8A6A
                      1EFF8B6B1EFF8B6B1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B
                      21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F
                      27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF9072
                      2DFF90732EFF90732FFF907330FF917430FF917431FF917532FF917533FF8F73
                      32FFC2A764FFCDB26FFF907433FF927736FF937637FF937737FF937738FF9378
                      39FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B
                      3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D
                      43FF977D44FF977E45FF977E46FF967F46FF977F47FF978048FF988048FF9880
                      49FF998049FF99814AFF98804AFFA48A4FEBAA8F51E2D7B461A8EAC46999EAC5
                      6A99EAC46B9BEBC56C3600000000D29D1A36D29D1A9BD29D1A99D29D1A99C191
                      1AA899761DE294721EEB8A6A1EFF8B6B1EFF8B6B1EFF8B6B1DFF8B6A1EFF8B6B
                      1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F
                      26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F72
                      2CFF8F722DFF90722DFF90732EFF90732FFF907330FF917430FF917431FF9175
                      32FF917533FF917433FF907433FFC2A765FFCEB270FF907433FF937637FF9377
                      37FF937738FF937839FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A
                      3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D
                      42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F46FF977F47FF9780
                      48FF988048FF988049FF998049FF99814AFF99814BFF98804BFFA48B4FEBAA90
                      52E2D8B562A8EAC56A99EAC46B99EBC56C9BEBC56D3600000000D29D1A36D29D
                      1A9BD29D1A99D29D1A99C1911AA899761DE294721EEB8A6A1EFF8B6B1EFF8B6B
                      1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E
                      24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F71
                      2AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF90732FFF907330FF9174
                      30FF917431FF917532FF917533FF917433FF927534FF907434FFC3A765FFCEB2
                      70FF907434FF937737FF937738FF937839FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F
                      46FF977F47FF978048FF988048FF988049FF998049FF99814AFF99814BFF9981
                      4BFF98814BFFA48B50EBAA9053E2D8B563A8EAC46B99EBC56C99EBC56D9BECC6
                      6D3600000000D29D1A36D29D1A9BD29D1A99D29D1A99C1911AA899761DE29472
                      1EEB8A6A1EFF8B6B1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D
                      22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E70
                      29FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF9073
                      2FFF907330FF917430FF917431FF917532FF917533FF917433FF927534FF9176
                      35FF917534FFC3A866FFCEB372FF907535FF937738FF937839FF94783AFF9479
                      3AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B
                      40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E
                      45FF977E46FF967F46FF977F47FF978048FF988048FF988049FF998049FF9981
                      4AFF99814BFF99814BFF99814CFF98814CFFA58B51EBAA9053E2D8B564A8EBC5
                      6C99EBC56D99ECC66D9BEBC66E3600000000D29D1A36D29D1A9BD29D1A99D29D
                      1A99C1911AA899761DE294721EEB8A6A1DFF8B6A1EFF8B6B1FFF8B6B20FF8C6B
                      21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F
                      27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF9072
                      2DFF90732EFF90732FFF907330FF917430FF917431FF917532FF917533FF9174
                      33FF927534FF917635FF927736FF917534FFC3A867FFCEB372FF907536FF9378
                      39FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B
                      3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D
                      43FF977D44FF977E45FF977E46FF967F46FF977F47FF978048FF988048FF9880
                      49FF998049FF99814AFF99814BFF99814BFF99814CFF98824CFF99824DFFA58C
                      51EBAA9054E2D9B665A8EBC56D99ECC66D99ECC66E9BEDC76F3600000000D29D
                      1A36D29D1A9BD29D1A99D29D1A99C1911AA899761CE295731EEB8A6A1EFF8B6B
                      1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F
                      26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F72
                      2CFF8F722DFF90722DFF90732EFF90732FFF907330FF917430FF917431FF9175
                      32FF917533FF917433FF927534FF917635FF927736FF927736FF917535FFC4A9
                      67FFCEB373FF907536FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A
                      3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D
                      42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F46FF977F47FF9780
                      48FF988048FF988049FF998049FF99814AFF99814BFF99814BFF99814CFF9882
                      4CFF99824DFF99824DFFA58C52EBAB9255E2D9B666A8ECC66D99ECC66E99EDC7
                      6F9BEDC7703600000000D29D1A36D29D1A9BD29D1A99D29D1A99C1911AA89976
                      1EE295721EEB8A6B1FFF8B6B20FF8C6B21FF8C6C22FF8D6D22FF8D6E23FF8D6E
                      24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F71
                      2AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF90732FFF907330FF9174
                      30FF917431FF917532FF917533FF917433FF927534FF917635FF927736FF9277
                      36FF937637FF917636FFC4A968FFCFB373FF917537FF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F
                      46FF977F47FF978048FF988048FF988049FF998049FF99814AFF99814BFF9981
                      4BFF99814CFF98824CFF99824DFF99834EFF99824EFFA58C53EBAB9155E2D9B7
                      66A8ECC66E99EDC76F99EDC7709BEDC7713600000000D29D1A36D29D1A9BD29D
                      1A99D29D1999C1911BA89A771FE2957320EB8A6B20FF8C6B21FF8C6C22FF8D6D
                      22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E70
                      29FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF9073
                      2FFF907330FF917430FF917431FF917532FF917533FF917433FF927534FF9176
                      35FF927736FF927736FF937637FF937737FF917637FFC4A969FFCFB474FF9176
                      37FF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B
                      40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E
                      45FF977E46FF967F46FF977F47FF978048FF988048FF988049FF998049FF9981
                      4AFF99814BFF99814BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9982
                      4FFFA58C53EBAB9256E2D9B767A8EDC76F99EDC87099ECC8719BEDC971360000
                      0000D29D1A36D29D1A9BD29D1999D19D1B99C2921CA89A7720E2957321EB8B6B
                      21FF8C6C22FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F
                      27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF9072
                      2DFF90732EFF90732FFF907330FF917430FF917431FF917532FF917533FF9174
                      33FF927534FF917635FF927736FF927736FF937637FF937737FF937738FF9176
                      38FFC4A96AFFCFB575FF917739FF94793BFF947A3CFF947A3DFF957B3EFF947B
                      3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D
                      43FF977D44FF977E45FF977E46FF967F46FF977F47FF978048FF988048FF9880
                      49FF998049FF99814AFF99814BFF99814BFF99814CFF98824CFF99824DFF9983
                      4EFF9A834EFF9A834FFF99824EFFA58D53EBAB9256E2D9B868A8EDC87099ECC8
                      7199EDC9729BEDC8733600000000D29D1A36D29D199BD19D1B99D29E1C99C293
                      1EA89B7721E2967422EB8B6C21FF8D6D22FF8D6E23FF8D6E24FF8D6E25FF8D6F
                      26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F72
                      2CFF8F722DFF90722DFF90732EFF90732FFF907330FF917430FF917431FF9175
                      32FF917533FF917433FF927534FF917635FF927736FF927736FF937637FF9377
                      37FF937738FF937839FF927638FFC4AA6AFFCFB576FF917739FF947A3CFF947A
                      3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D
                      42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F46FF977F47FF9780
                      48FF988048FF988049FF998049FF99814AFF99814BFF99814BFF99814CFF9882
                      4CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF99834FFFA68D55EBAC93
                      57E2D9B869A8ECC87199EDC97299EDC9739BEECA743600000000D29C1A36D19D
                      1A9BD29E1C99D39E1D99C2931FA89B7821E2967522EB8C6C22FF8D6E23FF8D6E
                      24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F71
                      2AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF90732FFF907330FF9174
                      30FF917431FF917532FF917533FF917433FF927534FF917635FF927736FF9277
                      36FF937637FF937737FF937738FF937839FF94783AFF927738FFC4AA6BFFCFB5
                      76FF91773AFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F
                      46FF977F47FF978048FF988048FF988049FF998049FF99814AFF99814BFF9981
                      4BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A83
                      4FFF998350FFA68D55EBAC9358E2DAB86AA8EDC97299EDC97399EECA749BEECA
                      753600000000D29E1B36D29D1C9BD39E1D99D39F1F99C39420A89B7922E29674
                      23EB8C6D23FF8D6E24FF8D6E25FF8D6F26FF8E6F27FF8E6F27FF8E7028FF8E70
                      29FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF9073
                      2FFF907330FF917430FF917431FF917532FF917533FF917433FF927534FF9176
                      35FF927736FF927736FF937637FF937737FF937738FF937839FF94783AFF9479
                      3AFF92783AFFC5AA6BFFCFB577FF91773AFF957B3EFF947B3FFF957B3FFF957B
                      40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E
                      45FF977E46FF967F46FF977F47FF978048FF988048FF988049FF998049FF9981
                      4AFF99814BFF99814BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A83
                      4FFF9A824EFF9A834FFF9A8350FF9A8350FFA68D55EBAC9359E2DAB96BA8EDC9
                      7399EECA7499EDC9759BEECA763600000000D39E1C36D39E1D9BD39F1F99D4A0
                      2099C39421A89B7923E2977524EB8C6D24FF8D6E25FF8D6F26FF8E6F27FF8E6F
                      27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF9072
                      2DFF90732EFF90732FFF907330FF917430FF917431FF917532FF917533FF9174
                      33FF927534FF917635FF927736FF927736FF937637FF937737FF937738FF9378
                      39FF94783AFF94793AFF94793BFF92783AFFC5AB6CFFD0B678FF92783BFF947B
                      3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D
                      43FF977D44FF977E45FF977E46FF967F46FF977F47FF978048FF988048FF9880
                      49FF998049FF99814AFF99814BFF99814BFF99814CFF98824CFF99824DFF9983
                      4EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B8450FF9A8351FFA68E
                      56EBAC9359E2DABA6BA8EECA7499EDC97599EECA769BEECA763600000000D29E
                      1E36D39F1E9BD4A02099D4A02199C49523A89B7924E2977625EB8C6E25FF8D6F
                      26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F72
                      2CFF8F722DFF90722DFF90732EFF90732FFF907330FF917430FF917431FF9175
                      32FF917533FF917433FF927534FF917635FF927736FF927736FF937637FF9377
                      37FF937738FF937839FF94783AFF94793AFF94793BFF94793BFF92783BFFC5AB
                      6DFFD0B678FF92783CFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D
                      42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F46FF977F47FF9780
                      48FF988048FF988049FF998049FF99814AFF99814BFF99814BFF99814CFF9882
                      4CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B84
                      50FF9B8451FF9A8451FFA78E56EBAC945AE2DABA6CA8EDC97599EECA7699EECA
                      769BEFCA773600000000D4A01F36D49F209BD4A02199D5A12399C49624A89C79
                      25E2977725EB8C6E26FF8E6F27FF8E6F27FF8E7028FF8E7029FF8E712AFF8F71
                      2AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF90732FFF907330FF9174
                      30FF917431FF917532FF917533FF917433FF927534FF917635FF927736FF9277
                      36FF937637FF937737FF937738FF937839FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF92783CFFC5AC6EFFD0B679FF93783CFF957B40FF967C40FF967C
                      41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F
                      46FF977F47FF978048FF988048FF988049FF998049FF99814AFF99814BFF9981
                      4BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A83
                      4FFF9A8350FF9B8450FF9B8451FF9A8452FF9B8452FFA78F58EBAC945AE2DABA
                      6DA8EECA7699EECB7699EFCB779BEECC773600000000D3A02036D4A0219BD5A1
                      2399D4A22499C59725A89C7A26E2977627EB8D6E26FF8E6F27FF8E7028FF8E70
                      29FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF9073
                      2FFF907330FF917430FF917431FF917532FF917533FF917433FF927534FF9176
                      35FF927736FF927736FF937637FF937737FF937738FF937839FF94783AFF9479
                      3AFF94793BFF94793BFF947A3CFF947A3DFF93793DFFC5AC6EFFD1B679FF9378
                      3DFF967C40FF967C41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E
                      45FF977E46FF967F46FF977F47FF978048FF988048FF988049FF998049FF9981
                      4AFF99814BFF99814BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A83
                      4FFF9A824EFF9A834FFF9A8350FF9B8450FF9B8451FF9A8452FF9B8552FF9B85
                      53FFA78F58EBAC945BE2DBBB6EA8EECB7699EFCB7799EFCC789BF0CC79360000
                      0000D5A02236D5A1229BD4A22499D5A22599C59726A89D7B27E2977728EB8D6F
                      27FF8E7028FF8E7029FF8E712AFF8F712AFF8E712BFF8F722CFF8F722DFF9072
                      2DFF90732EFF90732FFF907330FF917430FF917431FF917532FF917533FF9174
                      33FF927534FF917635FF927736FF927736FF937637FF937737FF937738FF9378
                      39FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF9379
                      3DFFC6AC6FFFD1B77AFF93793EFF967C41FF967C41FF957D42FF967C42FF967D
                      43FF977D44FF977E45FF977E46FF967F46FF977F47FF978048FF988048FF9880
                      49FF998049FF99814AFF99814BFF99814BFF99814CFF98824CFF99824DFF9983
                      4EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B8450FF9B8451FF9A84
                      52FF9B8552FF9B8553FF9B8553FFA78F59EBAD955BE2DBBB6FA8EFCB7799EFCC
                      7899F0CB799BF0CC7A3600000000D5A22336D4A1249BD5A22599D6A32799C597
                      27A89D7B27E2987728EB8D6F28FF8E7029FF8E712AFF8F712AFF8E712BFF8F72
                      2CFF8F722DFF90722DFF90732EFF90732FFF907330FF917430FF917431FF9175
                      32FF917533FF917433FF927534FF917635FF927736FF927736FF937637FF9377
                      37FF937738FF937839FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A
                      3DFF957B3EFF947B3FFF94793EFFC6AC70FFD1B87BFF937A3FFF967C41FF957D
                      42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F46FF977F47FF9780
                      48FF988048FF988049FF998049FF99814AFF99814BFF99814BFF99814CFF9882
                      4CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B84
                      50FF9B8451FF9A8452FF9B8552FF9B8553FF9C8654FF9B8554FFA78F59EBAD95
                      5CE2DBBB6FA8EFCC7899F0CB7999F0CC7A9BF0CC7B3600000000D5A22436D5A2
                      259BD6A32799D6A42899C69829A89D7B29E2987829EB8D7029FF8E712AFF8F71
                      2AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF90732FFF907330FF9174
                      30FF917431FF917532FF917533FF917433FF927534FF917635FF927736FF9277
                      36FF937637FF937737FF937738FF937839FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF94793EFFC6AD70FFD1B8
                      7CFF937A3FFF957D42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F
                      46FF977F47FF978048FF988048FF988049FF998049FF99814AFF99814BFF9981
                      4BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A83
                      4FFF9A8350FF9B8450FF9B8451FF9A8452FF9B8552FF9B8553FF9C8654FF9C86
                      54FF9B8554FFA78F5AEBAD955DE2DCBC70A8F0CB7999F0CC7A99F0CC7B9BEFCC
                      7B3600000000D6A22636D6A3269BD6A42899D7A42999C69929A89D7C29E29879
                      2AEB8D7029FF8F712AFF8E712BFF8F722CFF8F722DFF90722DFF90732EFF9073
                      2FFF907330FF917430FF917431FF917532FF917533FF917433FF927534FF9176
                      35FF927736FF927736FF937637FF937737FF937738FF937839FF94783AFF9479
                      3AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B
                      40FF947A3FFFC7AD71FFD1B87CFF937A40FF967C42FF967D43FF977D44FF977E
                      45FF977E46FF967F46FF977F47FF978048FF988048FF988049FF998049FF9981
                      4AFF99814BFF99814BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A83
                      4FFF9A824EFF9A834FFF9A8350FF9B8450FF9B8451FF9A8452FF9B8552FF9B85
                      53FF9C8654FF9C8654FF9C8655FF9B8554FFA7905AEBAD955DE2DCBC71A8F0CC
                      7A99F0CD7B99F0CD7B9BF1CE7C3600000000D5A42736D6A3289BD7A42999D6A5
                      2B99C7992BA89D7C2AE299782BEB8E702AFF8E712BFF8F722CFF8F722DFF9072
                      2DFF90732EFF90732FFF907330FF917430FF917431FF917532FF917533FF9174
                      33FF927534FF917635FF927736FF927736FF937637FF937737FF937738FF9378
                      39FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B
                      3FFF957B3FFF957B40FF967C40FF947B40FFC7AD71FFD2B87DFF947A40FF967D
                      43FF977D44FF977E45FF977E46FF967F46FF977F47FF978048FF988048FF9880
                      49FF998049FF99814AFF99814BFF99814BFF99814CFF98824CFF99824DFF9983
                      4EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B8450FF9B8451FF9A84
                      52FF9B8552FF9B8553FF9C8654FF9C8654FF9C8655FF9C8654FF9B8655FFA890
                      5BEBAE955EE2DCBD72A8F0CD7B99F0CD7B99F1CE7C9BF1CE7C3600000000D7A4
                      2836D7A4299BD6A52B99D7A62C99C7992CA89D7D2BE299792BEB8E712BFF8F72
                      2CFF8F722DFF90722DFF90732EFF90732FFF907330FF917430FF917431FF9175
                      32FF917533FF917433FF927534FF917635FF927736FF927736FF937637FF9377
                      37FF937738FF937839FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A
                      3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C41FF947B40FFC7AE
                      72FFD2B97EFF947B41FF977D44FF977E45FF977E46FF967F46FF977F47FF9780
                      48FF988048FF988049FF998049FF99814AFF99814BFF99814BFF99814CFF9882
                      4CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B84
                      50FF9B8451FF9A8452FF9B8552FF9B8553FF9C8654FF9C8654FF9C8655FF9C86
                      54FF9C8655FF9B8656FFA8905CEBAE965EE2DCBD72A8F0CD7B99F1CE7C99F1CD
                      7D9BF1CE7E3600000000D7A42A36D6A52A9BD7A62C99D8A62D99C79A2DA89E7D
                      2CE299792DEB8F712CFF8F722DFF90722DFF90732EFF90732FFF907330FF9174
                      30FF917431FF917532FF917533FF917433FF927534FF917635FF927736FF9277
                      36FF937637FF937737FF937738FF937839FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FF967C41FF947B41FFC7AE73FFD2B97EFF947B42FF977E45FF977E46FF967F
                      46FF977F47FF978048FF988048FF988049FF998049FF99814AFF99814BFF9981
                      4BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A83
                      4FFF9A8350FF9B8450FF9B8451FF9A8452FF9B8552FF9B8553FF9C8654FF9C86
                      54FF9C8655FF9C8654FF9C8655FF9C8756FF9C8656FFA8915CEBAE965FE2DDBD
                      73A8F1CE7C99F1CD7D99F1CE7E9BF1CE7E3600000000D7A62B36D7A62C9BD8A6
                      2D99D8A72E99C79A2CA79A7827E0957529E98B6D28FF8B6D29FF8B6E29FF8B6F
                      2AFF8B6F2BFF8C6F2CFF8C6F2CFF8C702DFF8C702EFF8C702FFF8D712FFF8D71
                      30FF8E7231FF8E7231FF8E7232FF8E7333FF8E7334FF8E7334FF8F7335FF8F74
                      35FF8F7537FF8F7537FF8F7538FF8F7538FF907639FF90763AFF91763AFF9176
                      3BFF91773CFF91783DFF91783DFF91783EFF90763CFFC5AD71FFD1B87EFF8F76
                      3EFF927941FF927A41FF937A42FF937B43FF937B43FF937B44FF947B44FF947C
                      45FF947C46FF947C46FF947C47FF947D47FF957D48FF957E49FF957E49FF957E
                      4AFF957E4AFF957F4BFF957F4CFF967F4CFF967F4DFF967F4DFF97804DFF9780
                      4EFF97814FFF97814FFF978150FF978150FF978151FF978251FF988252FF9881
                      52FFA48C58E9AA925AE0DCBC73A7F1CD7D99F1CE7E99F0CE7E9BF1CE7F360000
                      0000D8A52D36D8A62D9BD8A72E99D9A73099DAB048AFDFC37CFFDFC27CFFE0C4
                      7DFEE1C47EFFE1C47EFFE1C47FFFE1C580FFE1C581FFE2C681FFE2C682FFE2C6
                      83FFE2C784FFE2C784FFE3C785FFE3C885FFE3C887FFE4C987FFE4C988FFE4C9
                      88FFE4C989FFE4CA8AFFE4CA8BFFE5CA8BFFE5CB8CFFE5CB8DFFE5CC8DFFE5CC
                      8EFFE6CC8EFFE6CC8FFFE6CD90FFE7CD91FFE7CD91FFE7CE92FFE7CE93FFE7CF
                      93FFE4CC91FFE4CC91FFE8D096FFE8D096FFE8D096FFE8D097FFE8D097FFE8D1
                      98FFE9D199FFE9D299FFE9D29AFFEAD29AFFEAD29BFFEAD39CFFEAD39CFFEAD3
                      9DFFEAD39DFFEBD49EFFEBD49FFFEBD59FFFEBD5A0FFEBD5A0FFEBD5A1FFEBD5
                      A2FFECD6A2FFECD6A2FFECD6A3FFECD6A3FFEDD7A4FFEDD7A5FFEDD7A5FFEDD8
                      A5FFEDD8A6FFEDD8A6FFEDD8A7FEECD7A7FFEDD8A8FFEFD18AAFF1CE7E99F0CF
                      7E99F1CF7F9BF1D07F3600000000D7A72D36D8A62E9BD9A73099D8A83199D1A6
                      3DABBFA156F2BC9E55F5B69953FFB69A54FFB69A55FFB79A56FFB79A57FFB79B
                      57FFB79B58FFB79B59FFB89C5AFFB79C5AFFB89D5BFFB89D5BFFB99D5CFFB99E
                      5DFFB99E5EFFB99E5EFFBA9E5FFFBA9F60FFB9A061FFBAA061FFBAA062FFBAA0
                      63FFBBA163FFBAA164FFBBA164FFBBA165FFBCA266FFBCA367FFBCA367FFBCA3
                      68FFBDA368FFBDA469FFBCA369FFD5BD82FFDBC288FFBCA46BFFBEA56CFFBEA6
                      6DFFBEA56DFFBEA66EFFBFA66FFFBFA76FFFBEA770FFBFA770FFBFA771FFBFA8
                      72FFC0A872FFC0A973FFC0A973FFC0A974FFC0A975FFC0AA75FFC0AA76FFC1AA
                      76FFC1AA77FFC0AA77FFC1AB78FFC1AB78FFC2AC79FFC2AC79FFC2AC7AFFC2AC
                      7AFFC2AC7BFFC2AD7BFFC3AD7CFFC3AD7CFFC3AD7DFFC2AD7DFFCAB482F5CEB8
                      84F2E6C780ABF0CF7E99F1CF7F99F1D0809BF2D0813600000000D9A72F36D9A7
                      2F9BD8A83199D9A93299C89C32A8A07F2FE29B7B2FEB8F732FFF907330FF9174
                      30FF917431FF917532FF917533FF917433FF927534FF917635FF927736FF9277
                      36FF937637FF937737FF937738FF937839FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FF967C41FF957D42FF967C42FF967D43FF977D44FF957C44FFC8AF76FFD3BA
                      81FF957C44FF978048FF988048FF988049FF998049FF99814AFF99814BFF9981
                      4BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A83
                      4FFF9A8350FF9B8450FF9B8451FF9A8452FF9B8552FF9B8553FF9C8654FF9C86
                      54FF9C8655FF9C8654FF9C8655FF9C8756FF9D8757FF9D8757FF9D8758FF9D87
                      57FF9C8758FFA8915EEBAF9761E2DDBE76A8F1CF7F99F1D08099F2D0819BF2CF
                      813600000000D9A73036D8A8319BD9A93299DAA93399C99D33A8A07F30E29A7C
                      31EB8F732FFF917430FF917431FF917532FF917533FF917433FF927534FF9176
                      35FF927736FF927736FF937637FF937737FF937738FF937839FF94783AFF9479
                      3AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B
                      40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E
                      45FF957C44FFC8B076FFD3BB81FF957D45FF988048FF988049FF998049FF9981
                      4AFF99814BFF99814BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A83
                      4FFF9A824EFF9A834FFF9A8350FF9B8450FF9B8451FF9A8452FF9B8552FF9B85
                      53FF9C8654FF9C8654FF9C8655FF9C8654FF9C8655FF9C8756FF9D8757FF9D87
                      57FF9D8758FF9D8757FF9D8858FF9C8759FFA8935FEBAF9761E2DEBF77A8F1D0
                      8099F2D08199F2D0819BF1D1813600000000D8A62B34D8A52B96D8A62A92D8A6
                      2C92C69A2CA29B7A2AE096762CE98C6F2CFF8D702DFF8F7330FF907432FF9174
                      33FF927534FF917635FF927736FF927736FF937637FF937737FF937738FF9378
                      39FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A3DFF957B3EFF947B
                      3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D
                      43FF977D44FF977E45FF977E46FF957D45FFC8B077FFD3BB82FF957D45FF9880
                      49FF998049FF99814AFF99814BFF99814BFF99814CFF98824CFF99824DFF9983
                      4EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B8450FF9B8451FF9A84
                      52FF9B8552FF9B8553FF9C8654FF9C8654FF9C8655FF9C8654FF9C8655FF9C87
                      56FF9D8757FF9D8757FF9D8758FF9D8757FF9D8858FF9D8759FF9C8859FFA892
                      5FEBAF9862E2DEBF77A8F2D08199F2D08199F2D1829BF3D1833600000000E8C9
                      8058E8CA82FDE9CD88FFE9CE89FFEACE8AFFEDD18CFFEFD38EFFE3C783FEDCBF
                      7BFFCDB16EFFBDA15FFFAB8F4DFF957938FF8E7332FF927635FF937637FF9377
                      37FF937738FF937839FF94783AFF94793AFF94793BFF94793BFF947A3CFF947A
                      3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D
                      42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F46FF967D46FFC8B0
                      77FFD3BB82FF957D46FF998049FF99814AFF99814BFF99814BFF99814CFF9882
                      4CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B84
                      50FF9B8451FF9A8452FF9B8552FF9B8553FF9C8654FF9C8654FF9C8655FF9C86
                      54FF9C8655FF9C8756FF9D8757FF9D8757FF9D8758FF9D8757FF9D8858FF9D87
                      59FF9D885AFF9C8859FFAA9360EBAF9862E2DEBF78A8F2D08199F2D18299F3D1
                      839BF3D0843600000000E9CB855BE9CC85FFE9CD86FFE9CD87FFE9CC88FFEACD
                      88FFE9CD89FFEACD8AFFEACE8BFFEBCE8BFFEBCF8CFFEDD28FFFF0D593FFE2C6
                      84FFC8AD6BFFAE9352FF917637FF907536FF94783AFF94793AFF94793BFF9479
                      3BFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B40FF967C40FF967C
                      41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F
                      46FF977F47FF967E46FFC8B078FFD3BB83FF967D46FF99814AFF99814BFF9981
                      4BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A83
                      4FFF9A8350FF9B8450FF9B8451FF9A8452FF9B8552FF9B8553FF9C8654FF9C86
                      54FF9C8655FF9C8654FF9C8655FF9C8756FF9D8757FF9D8757FF9D8758FF9D87
                      57FF9D8858FF9D8759FF9D885AFF9C8859FF9D885AFFA99360EBAF9863E2DEC0
                      78A8F2D18299F3D18399F3D1849BF3D2843600000000E9CD855BE9CD86FFE9CD
                      87FFE9CC88FFEACD88FFE9CD89FFEACD8AFFEACE8BFFEBCE8BFFEBCF8CFFEACF
                      8DFFEBCF8EFFEBD08EFFECD08FFFEBD08FFFEDD392FFEFD494FFD5B97AFFB297
                      58FF917739FF92783AFF947A3CFF947A3DFF957B3EFF947B3FFF957B3FFF957B
                      40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D43FF977D44FF977E
                      45FF977E46FF967F46FF977F47FF978048FF967E47FFC8B179FFD4BC84FF967E
                      47FF99814BFF99814BFF99814CFF98824CFF99824DFF99834EFF9A834EFF9A83
                      4FFF9A824EFF9A834FFF9A8350FF9B8450FF9B8451FF9A8452FF9B8552FF9B85
                      53FF9C8654FF9C8654FF9C8655FF9C8654FF9C8655FF9C8756FF9D8757FF9D87
                      57FF9D8758FF9D8757FF9D8858FF9D8759FF9D885AFF9C8859FF9D895AFF9D88
                      5AFFA99360EBAF9863E2DFC079A8F3D18399F3D18499F3D2849BF3D284360000
                      0000E9CD875BE9CD87FFE9CC88FFEACD88FFE9CD89FFEACD8AFFEACE8BFFEBCE
                      8BFFEBCF8CFFEACF8DFFEBCF8EFFEBD08EFFECD08FFFECD18FFFECD190FFECD2
                      91FFEDD292FFECD392FFEED495FFF0D596FFD2B879FFAC9255FF91773AFF947A
                      3EFF957B3FFF957B40FF967C40FF967C41FF967C41FF957D42FF967C42FF967D
                      43FF977D44FF977E45FF977E46FF967F46FF977F47FF978048FF988048FF967E
                      47FFC9B179FFD4BC84FF967E48FF99814BFF99814CFF98824CFF99824DFF9983
                      4EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B8450FF9B8451FF9A84
                      52FF9B8552FF9B8553FF9C8654FF9C8654FF9C8655FF9C8654FF9C8655FF9C87
                      56FF9D8757FF9D8757FF9D8758FF9D8757FF9D8858FF9D8759FF9D885AFF9C88
                      59FF9D895AFF9D895AFF9D885AFFA99361EBB09964E2DFC07AA8F3D18499F3D2
                      8499F2D2859BF3D1863600000000E8CD885BE9CC87FFEACD88FFE9CD89FFEACD
                      8AFFEACE8BFFEBCE8BFFEBCF8CFFEACF8DFFEBCF8EFFEBD08EFFECD08FFFECD1
                      8FFFECD190FFECD291FFEDD292FFEDD392FFEDD393FFEED293FFEED394FFEDD3
                      95FFF0D698FFE9CF92FFC2A76AFF9B8145FF92783DFF957C41FF967C41FF957D
                      42FF967C42FF967D43FF977D44FF977E45FF977E46FF967F46FF977F47FF9780
                      48FF988048FF988049FF977E48FFC9B27AFFD4BC85FF967E48FF99814CFF9882
                      4CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A834FFF9A8350FF9B84
                      50FF9B8451FF9A8452FF9B8552FF9B8553FF9C8654FF9C8654FF9C8655FF9C86
                      54FF9C8655FF9C8756FF9D8757FF9D8757FF9D8758FF9D8757FF9D8858FF9D87
                      59FF9D885AFF9C8859FF9D895AFF9D895AFF9E895AFF9D895BFFAA9361EBB099
                      64E2DFC07BA8F3D28499F2D28599F3D2869BF3D3853600000000EACD885BEACD
                      88FFE9CD89FFEACD8AFFEACE8BFFEBCE8BFFEBCF8CFFEACF8DFFEBCF8EFFEBD0
                      8EFFECD08FFFECD18FFFECD190FFECD291FFEDD292FFEDD392FFEDD393FFEED2
                      93FFEED394FFEED395FFEED496FFEDD497FFEED597FFEFD598FFF2D99CFFE0C6
                      8AFFC1A86DFFA88F54FF947A40FF947B40FF967D44FF977E45FF977E46FF967F
                      46FF977F47FF978048FF988048FF988049FF998049FF977F49FFC9B27AFFD4BC
                      85FF967E49FF98824CFF99824DFF99834EFF9A834EFF9A834FFF9A824EFF9A83
                      4FFF9A8350FF9B8450FF9B8451FF9A8351FF9A8350FF9A8351FF998452FF9983
                      51FF998352FF998352FF998453FF9A8554FF9B8555FF9C8656FF9D8758FF9D87
                      57FF9D8858FF9D8759FF9D885AFF9C8859FF9D895AFF9D895AFF9E895AFF9E89
                      5BFF9D895CFFAA9362EBB09965E2DFC17BA8F2D28599F3D28699F3D3869BF4D3
                      873600000000EACE885BE9CE89FFEACD8AFFEACE8BFFEBCE8BFFEBCF8CFFEACF
                      8DFFEBCF8EFFEBD08EFFECD08FFFECD18FFFECD190FFECD291FFEDD292FFEDD3
                      92FFEDD393FFEED293FFEED394FFEED395FFEED496FFEDD497FFEED597FFEED5
                      98FFEDD498FFECD397FFEBD296FFEAD195FFEBD297FFE9D196FFD7BF84FFC2AA
                      70FFB39B62FFA38A52FF987F47FF947C44FF957D45FF967E47FF987F48FF9880
                      4AFF977F49FFCAB27BFFD4BD86FF967F49FF99824DFF99834EFF99824EFF9982
                      4EFF98814DFF98814DFF97814EFF9B8451FFA28B59FFAD9664FFB6A06DFFBEA8
                      75FFC3AD7BFFC3AE7CFFC9B482FFC8B281FFC7B180FFC3AD7CFFC0AA79FFB9A4
                      74FFB49F6FFFAD9767FFA59161FF9D8759FF9C8759FF9C8959FF9D895AFF9D89
                      5AFF9E895AFF9E895BFF9E8A5CFF9E895CFFAA9462EBB09966E2DFC17CA8F3D2
                      8699F3D38699F4D3879BF4D2873600000000EACE8A5BEACD8AFFEACE8BFFEBCE
                      8BFFEBCF8CFFEACF8DFFEBCF8EFFEBD08EFFECD08FFFECD18FFFECD190FFECD2
                      91FFEDD292FFEDD392FFEDD393FFEED293FFEED394FFEED395FFEED496FFEDD4
                      97FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD195FFE9CF94FFE7CE
                      94FFE6CD93FFE5CC92FFE3CB91FFE3CB92FFE4CC92FFE4CC93FFDCC58CFFD3BB
                      83FFCAB27AFFC3AB74FFBBA36DFFB8A06AFFD8C18AFFDEC891FFB69E69FFB7A0
                      6BFFB69F6AFFB69F6BFFBDA772FFC1AB76FFC6AF7BFFCDB682FFCFB986FFCDB7
                      84FFCBB582FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE
                      7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBEA879FFBEA979FFB5A1
                      72FFAA9467FF9F8A5CFF9D885AFF9E895BFF9E8A5CFF9F8A5DFF9E895CFFAA95
                      63EBB09966E2E0C17CA8F3D38699F4D38799F4D3879BF4D4873600000000EBCE
                      8B5BEBCE8AFFEBCE8BFFEBCF8CFFEACF8DFFEBCF8EFFEBD08EFFECD08FFFECD1
                      8FFFECD190FFECD291FFEDD292FFEDD392FFEDD393FFEED293FFEED394FFEED3
                      95FFEED496FFEDD497FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD1
                      95FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C8
                      8FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD7C089FFE5CF
                      97FFE9D29BFFD4BC87FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCFB884FFCEB7
                      84FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF
                      7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBDA8
                      79FFBCA778FFBBA778FFBAA677FFBAA577FFB9A577FFAF9B6DFFA18D5FFF9E89
                      5CFF9F8A5CFF9E895DFFAA9563EBB09966E2E0C27DA8F4D38799F4D38799F4D4
                      889BF3D4893600000000EBCF8B5BEBCE8BFFEBCF8CFFEACF8DFFEBCF8EFFEBD0
                      8EFFECD08FFFECD18FFFECD190FFECD291FFEDD292FFEDD392FFEDD393FFEED2
                      93FFEED394FFEED395FFEED496FFEDD497FFEED597FFEED598FFEDD498FFECD3
                      97FFEBD296FFEAD195FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA
                      91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C2
                      8BFFD8C08AFFD6BF89FFE6CF98FFE9D29BFFD2BB87FFD2BB86FFD1BA86FFD0B9
                      85FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B2
                      80FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA
                      7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A3
                      75FFB6A274FFB7A376FFAD996CFF9F8A5EFF9E895DFFAA9463EBB19A67E2E0C2
                      7DA8F4D38799F4D48899F4D4899BF5D4893600000000EBCF8C5BEBCF8CFFEACF
                      8DFFEBCF8EFFEBD08EFFECD08FFFECD18FFFECD190FFECD291FFEDD292FFEDD3
                      92FFEDD393FFEED293FFEED394FFEED395FFEED496FFEDD497FFEED597FFEED5
                      98FFEDD498FFECD397FFEBD296FFEAD195FFE9CF94FFE7CE94FFE6CD93FFE5CC
                      92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC4
                      8CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD5BE88FFE5CE98FFE8D19CFFD2BA
                      85FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFCAB4
                      80FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC
                      7CFFC0AB7BFFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A5
                      76FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A073FFB39F73FFA590
                      64FFAA9463EAB19A67E2E0C37EA8F4D48899F4D48999F5D3899BF5D489360000
                      0000EBD08C5BEAD08DFFEBCF8EFFEBD08EFFECD08FFFECD18FFFECD190FFECD2
                      91FFEDD292FFEDD392FFEDD393FFEED293FFEED394FFEED395FFEED496FFEDD4
                      97FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD195FFE9CF94FFE7CE
                      94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC6
                      8DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD
                      87FFE5CE98FFE8D19BFFD0BA85FFD0B985FFCFB884FFCEB784FFCCB683FFCCB5
                      82FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE
                      7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA7
                      78FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A0
                      73FFB39F72FFB29E71FFB29E71FFB09B6CF5B19A67E0E0C37EA8F4D48999F5D3
                      8999F5D4899BF5D48A3600000000EAD08D5BEBCF8EFFEBD08EFFECD08FFFECD1
                      8FFFECD190FFECD291FFEDD292FFEDD392FFEDD393FFEED293FFEED394FFEED3
                      95FFEED496FFEDD497FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD1
                      95FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C8
                      8FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF
                      89FFD6BE89FFD4BD88FFD2BC87FFE4CD98FFE8D19CFFCFB984FFCFB884FFCEB7
                      84FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF
                      7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBDA8
                      79FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A1
                      74FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D71FFAE9B6EFFAD99
                      6BFAE3C580A6F4D38999F5D48999F5D48A9BF5D58A3600000000ECCF8E5BEBD0
                      8EFFECD08FFFECD18FFFECD190FFECD291FFEDD292FFEDD392FFEDD393FFEED2
                      93FFEED394FFEED395FFEED496FFEDD497FFEED597FFEED598FFEDD498FFECD3
                      97FFEBD296FFEAD195FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA
                      91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C2
                      8BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFE4CD98FFE7D1
                      9CFFCEB783FFCEB784FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B2
                      80FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA
                      7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A3
                      75FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D
                      71FFB09C70FFAE9A6EFFAD996CFFB09B6AE8FAD98C94F5D48A99F5D58A9BF5D5
                      8B3600000000ECD18E5BECD08EFFECD18FFFECD190FFECD291FFEDD292FFEDD3
                      92FFEDD393FFEED293FFEED394FFEED395FFEED496FFEDD497FFEED597FFEED5
                      98FFEDD498FFECD397FFEBD296FFEAD195FFE9CF94FFE7CE94FFE6CD93FFE5CC
                      92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC4
                      8CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB
                      86FFD0BA85FFE3CD98FFE7D19CFFCDB683FFCCB683FFCCB582FFCBB581FFCAB4
                      80FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC
                      7CFFC0AB7BFFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A5
                      76FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E
                      71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAD996DFFAC986CFFA39063FFB69F
                      6BD9F9D88D95F4D48B9BF5D58B3600000000ECD18E5BECD18FFFECD190FFECD2
                      91FFEDD292FFEDD392FFEDD393FFEED293FFEED394FFEED395FFEED496FFEDD4
                      97FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD195FFE9CF94FFE7CE
                      94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC6
                      8DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD
                      88FFD3BC87FFD2BB86FFD1BA86FFCFB984FFE3CC97FFE7D09CFFCBB582FFCCB5
                      82FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE
                      7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA7
                      78FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A0
                      73FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAD98
                      6DFFAB986BFFA28F63FF9E8B60FFCEB478BAF6D58C9BF5D58C3600000000ECD1
                      8F5BECD190FFECD291FFEDD292FFEDD392FFEDD393FFEED293FFEED394FFEED3
                      95FFEED496FFEDD497FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD1
                      95FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C8
                      8FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF
                      89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCEB884FFE3CC
                      98FFE7D09CFFCAB481FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF
                      7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBDA8
                      79FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A1
                      74FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B
                      6FFFAE9A6EFFAE9A6EFFAB986CFFAA966AFFA28F62FF9F8C60FE9E8B5FFFEFD0
                      899FF5D58C3600000000ECD1915BECD291FFEDD292FFEDD392FFEDD393FFEED2
                      93FFEED394FFEED395FFEED496FFEDD497FFEED597FFEED598FFEDD498FFECD3
                      97FFEBD296FFEAD195FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA
                      91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C2
                      8BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B9
                      85FFCFB884FFCEB783FFE2CB98FFE7D09CFFCAB380FFCAB480FFC9B380FFC7B2
                      80FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA
                      7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A3
                      75FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D
                      71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAB976CFFA99669FFA08D
                      62FF9E8B5FFF9E8A5FFFB19B68E0FFDF933400000000ECD2915BEDD292FFEDD3
                      92FFEDD393FFEED293FFEED394FFEED395FFEED496FFEDD497FFEED597FFEED5
                      98FFEDD498FFECD397FFEBD296FFEAD195FFE9CF94FFE7CE94FFE6CD93FFE5CC
                      92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC4
                      8CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB
                      86FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB682FFE2CC98FFE6D19CFFC9B3
                      7FFFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC
                      7CFFC0AB7BFFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A5
                      76FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E
                      71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAC98
                      6DFFAA976AFFA8956AFFA08D61FF9E8A5FFF9D8A5EFF9A875CFFC5AC73450000
                      0000EDD2915BEDD392FFEDD393FFEED293FFEED394FFEED395FFEED496FFEDD4
                      97FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD195FFE9CF94FFE7CE
                      94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC6
                      8DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD
                      88FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB683FFCBB5
                      82FFE1CB97FFE6D09DFFC7B17FFFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE
                      7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA7
                      78FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A0
                      73FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAE9A
                      6EFFAD996EFFAC986DFFAB976DFFA9966AFFA89468FF9F8C61FF9D8A5EFF9C89
                      5DFF9B885CFF99875C5B00000000EDD3925BEDD393FFEED293FFEED394FFEED3
                      95FFEED496FFEDD497FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD1
                      95FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C8
                      8FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF
                      89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCFB884FFCEB7
                      84FFCCB683FFCCB582FFCAB481FFE1CB98FFE5D09DFFC6B07EFFC6B07FFFC5AF
                      7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBDA8
                      79FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A1
                      74FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B
                      6FFFAE9A6EFFAE9A6EFFAD996EFFAC986DFFAB976DFFAA966CFFA89569FFA794
                      68FF9E8B5FFF9C895DFF9B885CFF9A875BFF9A875C5B00000000EDD3945BEED2
                      93FFEED394FFEED395FFEED496FFEDD497FFEED597FFEED598FFEDD498FFECD3
                      97FFEBD296FFEAD195FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA
                      91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C2
                      8BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B9
                      85FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFC9B380FFE0CB98FFE5D0
                      9DFFC5AF7DFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA
                      7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A3
                      75FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D
                      71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAC986DFFAB976DFFAA96
                      6CFFA9966CFFA89469FFA79468FF9E8A5FFF9B885CFF9A875BFF99865BFF9987
                      5B5B00000000EED2935BEED394FFEED395FFEED496FFEDD497FFEED597FFEED5
                      98FFEDD498FFECD397FFEBD296FFEAD195FFE9CF94FFE7CE94FFE6CD93FFE5CC
                      92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC4
                      8CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB
                      86FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFCAB4
                      80FFC8B280FFE0CA98FFE5D09DFFC4AE7DFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC
                      7CFFC0AB7BFFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A5
                      76FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E
                      71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAC98
                      6DFFAB976DFFAA966CFFA9966CFFA9966BFFA79468FFA69267FF9D8A5EFF9A87
                      5BFF99875BFF98865AFF99865B5B00000000EED4955BEED395FFEED496FFEDD4
                      97FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD195FFE9CF94FFE7CE
                      94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC6
                      8DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD
                      88FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB683FFCCB5
                      82FFCBB581FFCAB480FFC9B380FFC7B17FFFE0CA97FFE5CF9DFFC3AD7CFFC3AE
                      7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA7
                      78FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A0
                      73FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAE9A
                      6EFFAD996EFFAC986DFFAB976DFFAA966CFFA9966CFFA9966BFFA8956BFFA693
                      68FFA59266FF9C895EFF99875BFF98865AFF98855AFF98845A5B00000000EED4
                      955BEED496FFEDD497FFEED597FFEED598FFEDD498FFECD397FFEBD296FFEAD1
                      95FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C8
                      8FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF
                      89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCFB884FFCEB7
                      84FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07EFFE0CA
                      98FFE5CF9DFFC2AC7BFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA7AFFBEA979FFBDA8
                      79FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A1
                      74FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B
                      6FFFAE9A6EFFAE9A6EFFAD996EFFAC986DFFAB976DFFAA966CFFA9966CFFA996
                      6BFFA8956BFFA7946AFFA69368FFA49166FF9C895EFF98865AFF98855AFF9785
                      59FF97855A5B00000000EED4965BEDD497FFEED597FFEED598FFEDD497FFECD3
                      97FFEBD296FFEAD195FFE9CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA
                      91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C2
                      8BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B9
                      85FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B2
                      80FFC6B07FFFC5AF7EFFDFCA98FFE4CF9DFFC1AB7BFFC1AC7CFFC0AB7BFFBFAA
                      7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A3
                      75FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D
                      71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAC986DFFAB976DFFAA96
                      6CFFA9966CFFA9966BFFA8956BFFA7946AFFA7946AFFA59267FFA39065FF9B88
                      5DFF98855AFF988559FF978459FF9783585B00000000EDD4975BEED597FFEED5
                      98FFEDD497FFECD396FFEAD296FFE9D195FFE9CF94FFE7CE94FFE6CD93FFE5CC
                      92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC4
                      8CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB
                      86FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFCAB4
                      80FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AE7DFFDFC997FFE5CF9DFFC0AA
                      7AFFC0AB7BFFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA778FFBAA677FFB9A5
                      76FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E
                      71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAC98
                      6DFFAB976DFFAA966CFFA9966CFFA9966BFFA8956BFFA7946AFFA7946AFFA693
                      69FFA49167FFA39065FF9B875DFF988559FF978459FF968358FF9684595B0000
                      0000EFD5975BEED598FFEDD497FFECD396FFEAD195FFE9D195FFE8CF94FFE7CE
                      94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC6
                      8DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD
                      88FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB683FFCCB5
                      82FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AD
                      7CFFDEC997FFE4CF9EFFBEA979FFBFAA7AFFBEA979FFBDA879FFBCA778FFBBA7
                      78FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A0
                      73FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAE9A
                      6EFFAD996EFFAC986DFFAB976DFFAA966CFFA9966CFFA9966BFFA8956BFFA794
                      6AFFA7946AFFA69369FFA59269FFA49066FFA28F64FF9A875CFF978459FF9683
                      58FF958359FF9582585B00000000EED5985BEDD497FFECD396FFEAD195FFE9D0
                      94FFE8CF94FFE7CE94FFE6CD93FFE5CC92FFE3CB91FFE2CA91FFE1C990FFE0C8
                      8FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF
                      89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCFB884FFCEB7
                      84FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF
                      7EFFC4AF7DFFC3AE7CFFC2AC7CFFDEC998FFE3CE9DFFBEA978FFBEA979FFBDA8
                      79FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A1
                      74FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B
                      6FFFAE9A6EFFAE9A6EFFAD996EFFAC986DFFAB976DFFAA966CFFA9966CFFA996
                      6BFFA8956BFFA7946AFFA7946AFFA69369FFA59269FFA59268FFA39066FFA28F
                      64FF99865BFF968358FF968359FF958258FF9582585B00000000EDD4975BECD3
                      96FFEAD195FFE9D094FFE7CF93FFE7CE93FFE6CD92FFE5CC92FFE3CB91FFE2CA
                      91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C2
                      8BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B9
                      85FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B2
                      80FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AB7BFFDDC897FFE3CE
                      9DFFBDA878FFBDA879FFBCA778FFBBA778FFBAA677FFB9A576FFB8A475FFB7A3
                      75FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D
                      71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAC986DFFAB976DFFAA96
                      6CFFA9966CFFA9966BFFA8956BFFA7946AFFA7946AFFA69369FFA59269FFA492
                      68FFA59168FFA38F66FFA18F63FF99865BFF968359FF958358FF958258FF9582
                      575B00000000EBD2965BEAD195FFE9D094FFE8CF93FFE6CD92FFE5CD92FFE4CC
                      91FFE3CB91FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC4
                      8CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB
                      86FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFCAB4
                      80FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC
                      7CFFC6AB74FFE9CB91FFF0D398FFC4A771FFBCA778FFBBA778FFBAA677FFB9A5
                      76FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E
                      71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAC98
                      6DFFAB976DFFAA966CFFA9966CFFA9966BFFA8956BFFA7946AFFA7946AFFA693
                      69FFA59269FFA49268FFA49168FFA49168FFA29065FFA08E63FF98855BFF9583
                      58FF958258FF958257FF9482575B00000000EAD1955BE9D094FFE8CF93FFE5CD
                      92FFE4CC92FFE4CC91FFE3CB90FFE2CA91FFE1C990FFE0C88FFFDFC78EFFDDC6
                      8DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD
                      88FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB683FFCCB5
                      82FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE
                      7CFFC2AD7CFFC1AC7CFFC7AC75FF2A93EDFF0587FBFF0587FAFF2191F4FFBBA7
                      77FFBAA677FFB9A576FFB8A475FFB7A375FFB7A274FFB6A174FFB5A174FFB4A0
                      73FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAE9A
                      6EFFAD996EFFAC986DFFAB976DFFAA966CFFA9966CFFA9966BFFA8956BFFA794
                      6AFFA7946AFFA69369FFA59269FFA49268FFA49168FFA49168FFA39067FFA18E
                      64FFA08E63FF97855AFF958258FF958257FF948257FF9482575B00000000E9D0
                      945BE8CF93FFE5CD92FFE4CC91FFE3CB90FFE3CB91FFE2CA90FFE1C990FFE0C8
                      8FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF
                      89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B985FFCFB884FFCEB7
                      84FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B280FFC6B07FFFC5AF
                      7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFC9AC72FF2899FEFFFFFF
                      FFFFFFFFFFFF2A99FCFFAEA481FFB9A576FFB8A475FFB7A375FFB7A274FFB6A1
                      74FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D71FFB09C70FFAF9B
                      6FFFAE9A6EFFAE9A6EFFAD996EFFAC986DFFAB976DFFAA966CFFA9966CFFA996
                      6BFFA8956BFFA7946AFFA7946AFFA69369FFA59269FFA49268FFA49168FFA491
                      68FFA39067FFA28F67FFA18E64FFA08D63FF97845AFF958257FF948257FF9482
                      57FF9482575B00000000E7CE935BE5CD92FFE4CC91FFE3CB90FFE2C98FFFE2CA
                      90FFE1C88FFFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC48CFFDAC38BFFD9C2
                      8BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB86FFD1BA86FFD0B9
                      85FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFCAB480FFC9B380FFC7B2
                      80FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC7CFFC0AB7BFFBFAA
                      7AFFC8AB72FF2798FEFFFFFFFFFFFFFFFFFF2999FCFFADA380FFB8A475FFB7A3
                      75FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E71FFB19D70FFB19D
                      71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAC986DFFAB976DFFAA96
                      6CFFA9966CFFA9966BFFA8956BFFA7946AFFA7946AFFA69369FFA59269FFA492
                      68FFA49168FFA49168FFA39067FFA28F67FFA28F67FFA08D63FF9F8D62FF9784
                      59FF948257FF948257FF948257FF9482575B00000000E5CD915BE4CC91FFE3CB
                      90FFE1C98FFFE0C88EFFE1C98FFFE0C88FFFDFC78EFFDDC68DFFDCC58CFFDBC4
                      8CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD6BE89FFD4BD88FFD3BC87FFD2BB
                      86FFD1BA86FFD0B985FFCFB884FFCEB784FFCCB683FFCCB582FFCBB581FFCAB4
                      80FFC9B380FFC7B280FFC6B07FFFC5AF7EFFC4AF7DFFC3AE7CFFC2AD7CFFC1AC
                      7CFFC0AB7BFFBFAA7AFFBEA979FFC7A971FF2799FEFFFFFFFFFFFFFFFFFF2999
                      FCFFACA27FFFB7A375FFB7A274FFB6A174FFB5A174FFB4A073FFB39F72FFB29E
                      71FFB19D70FFB19D71FFB09C70FFAF9B6FFFAE9A6EFFAE9A6EFFAD996EFFAC98
                      6DFFAB976DFFAA966CFFA9966CFFA9966BFFA8956BFFA7946AFFA7946AFFA693
                      69FFA59269FFA49268FFA49168FFA49168FFA39067FFA28F67FFA29066FFA18F
                      65FFA08D62FF9F8C62FF968358FF948257FF948257FF948257FF9482575B0000
                      0000E4CC915BE3CB90FFE1C98FFFE0C88EFFDFC78DFFE0C88EFFDFC78EFFDDC6
                      8DFFDCC58DFFDBC48CFFDAC38BFFD9C28BFFD8C08AFFD7BF89FFD5BE88FFD4BD
                      88FFD3BC87FFD2BB86FFD1BA85FFD0B985FFCFB884FFCEB783FFCCB683FFCBB5
                      82FFCBB481FFCAB480FFC8B280FFC7B17FFFC6B07FFFC5AF7EFFC4AE7DFFC3AE
                      7CFFC2AD7CFFC1AC7BFFBFAB7BFFBFAA7AFFBEA979FFBDA778FFC6A870FF2799
                      FEFFFFFFFFFFFFFFFFFF2999FCFFABA17FFFB6A274FFB6A174FFB5A073FFB4A0
                      73FFB29F72FFB29E71FFB19D70FFB09C70FFB09C70FFAE9B6FFFAE9A6EFFAD99
                      6EFFAC996DFFAC986DFFAB976CFFAA966CFFA9966BFFA9956BFFA8956AFFA794
                      6AFFA6936AFFA69369FFA59268FFA49168FFA59168FFA49068FFA39067FFA28F
                      67FFA29066FFA28F64FFA18D63FFA08D62FF9E8C61FF938156FF948257FF9482
                      57FF948257FF9482575B00000000E3CA905CE1C98FFFE0C88EFFDFC78DFFDEC5
                      8CFFDDC68DFFDDC68DFFDCC58CFFDBC48BFFDAC38BFFD9C28BFFD8C18AFFD7C0
                      89FFD6C089FFD5BE89FFD4BD87FFD4BD87FFD3BC86FFD1BB86FFD0BA85FFD0BA
                      85FFCFB885FFCFB884FFCEB783FFCDB783FFCCB683FFCBB582FFCBB582FFCAB4
                      81FFC9B381FFC9B380FFC8B280FFC8B280FFC7B180FFC6B17FFFC6B07FFFC5AF
                      7FFFC5AF7EFFCFB177FF2698FDFFFFFFFFFFFFFFFFFF2999FCFFB4A985FFC0AA
                      7BFFBFA97AFFBDA879FFBCA879FFBCA678FFBAA677FFB9A476FFB8A375FFB7A2
                      75FFB6A174FFB5A073FFB39F72FFB29E72FFB19D70FFB09C70FFAF9B6EFFAE9A
                      6EFFAD996DFFAC986DFFAB986CFFAA976BFFA9956AFFA89569FFA79369FFA693
                      68FFA59267FFA49167FFA39065FFA28F65FFA18F64FFA08E62FF9F8C62FF9987
                      5CFF938156FF948257FF948257FF948257FF9482575C00000000E1C98F3DE0C8
                      8EFFDFC78DFFDEC68CFFDCC48BFFDBC38AFFDBC48BFFDBC48CFFDAC38BFFD9C2
                      8AFFD8C18AFFD7C089FFD7BF88FFD5BF88FFD5BE87FFD4BD87FFD3BC87FFD2BC
                      86FFD1BB86FFD1BB85FFD0BA86FFCFB985FFCFB885FFCFB884FFCEB883FFCEB7
                      84FFCDB783FFCCB683FFCCB683FFCBB682FFCCB583FFCBB583FFCAB582FFCBB4
                      82FFCAB482FFCAB381FFC9B482FFC9B382FFD4B57AFF2698FDFFFFFFFFFFFFFF
                      FFFF2998FCFFB9AD88FFC5AF7FFFC3AE7EFFC2AD7DFFC1AB7CFFC0AA7BFFBEA9
                      7AFFBDA879FFBCA779FFBAA577FFB9A576FFB8A476FFB7A275FFB5A173FFB4A0
                      73FFB39F72FFB29E71FFB19D70FFAF9B6FFFAE9A6DFFAD996CFFAB986CFFAA97
                      6AFFA9956AFFA89569FFA79467FFA59267FFA49166FFA39065FFA28F64FFA18E
                      63FFA08D63FF9B895EFF938156FF948257FF948257FF948257FF948257FF9482
                      573D0000000000000000DFC78DFFDEC68CFFDCC48BFFDBC38AFFDAC28AFFD8C0
                      89FFD8C189FFD8C089FFD6BF88FFD5BE87FFD4BE87FFD3BC86FFD2BB85FFD1BB
                      85FFD0BA84FFCFB983FFCFB783FFCEB883FFCDB682FFCCB681FFCCB581FFCAB4
                      80FFC9B380FFC9B37FFFC8B27FFFC7B27EFFC6B07EFFC6B07DFFC6AF7DFFC4AF
                      7CFFC4AE7CFFC3AD7CFFC2AD7BFFC2AC7BFFC1AC7BFFC0AB7AFFC0AB7AFFCAAC
                      72FF2798FEFFFFFFFFFFFFFFFFFF2999FCFFAFA580FFBBA576FFBAA475FFB8A4
                      74FFB7A274FFB6A173FFB5A072FFB39F71FFB39E70FFB19D70FFB09C6FFFAF9B
                      6EFFAE9A6DFFAD996CFFAC986BFFAB976AFFAA9669FFA99569FFA89467FFA693
                      67FFA59266FFA49165FFA49065FFA28F64FFA18E63FFA18D62FF9F8C61FF9E8C
                      60FF9D8A60FF9D8A5FFF9B895EFF97855AFF938156FF948257FF948257FF9482
                      57FF948257FF948257FF000000000000000000000000DDC58C8ADCC48BFFDBC3
                      8AFFDAC28AFFD8C189FFD7BF88FFD6BE87FFD4BD86FFD3BC85FFD2BA84FFD0B9
                      83FFCFB882FFCDB781FFCCB680FFCAB47FFFC9B37EFFC8B27DFFC7B17DFFC6B0
                      7CFFC5AF7BFFC3AE7AFFC2AC79FFC1AB78FFC0AA77FFBEA876FFBDA876FFBCA7
                      74FFBBA674FFB9A573FFB8A372FFB7A272FFB6A170FFB5A070FFB39F6EFFB29E
                      6EFFB19D6EFFB09C6CFFB89B63FF289AFFFFFFFFFFFFFFFFFFFF2B9AFDFF9F95
                      73FFA99567FFA89466FFA79365FFA69264FFA59164FFA49163FFA38F62FFA28E
                      62FFA18E61FFA08D60FF9F8C60FF9E8B5FFF9E8B5EFF9D8A5EFF9C895DFF9B88
                      5DFF9A885CFF99875BFF99865BFF98865AFF98845AFF978459FF968459FF9683
                      58FF958358FF948257FF948157FF948156FF938156FF938156FF948257FF9482
                      57FF948257FF948257FF948257FF948257FF9482578A00000000000000000000
                      000000000000DBC38AD3DAC28AFFD8C189FFD7BF88FFD6BE87FFD4BD86FFD3BC
                      85FFD2BB84FFD0B983FFCFB882FFCEB781FFCCB680FFCAB57FFFCAB37EFFC8B2
                      7EFFC7B17DFFC6B07CFFC5AF7BFFC4AE7AFFC2AD79FFC1AB78FFC0AA77FFBFA9
                      77FFBDA876FFBCA775FFBBA674FFBAA573FFB9A473FFB8A372FFB6A171FFB5A0
                      70FFB49F6FFFB39E6FFFB29D6EFFB19C6DFFB09B6CFFB59B65FF2592F1FF2B9A
                      FDFF2B9AFDFF2092F6FFAA9567FFA89567FFA79466FFA69365FFA59264FFA491
                      64FFA49063FFA38F62FFA28F62FFA18E61FFA08D61FF9F8C60FF9E8B5FFF9E8A
                      5FFF9D8A5EFF9C895DFF9B885CFF9A875BFF99875BFF98865AFF98855AFF9885
                      59FF978459FF968358FF968359FF958358FF958258FF958257FF948257FF9482
                      57FF948257FF948257FF948257FF948257FF948257FF948257FF948257D30000
                      0000000000000000000000000000DCC48B0000000000D8C1898ED7BF88FFD6BE
                      87FFD4BD86FFD3BC85FFD2BB84FFD0B983FFCFB882FFCEB781FFCCB680FFCAB5
                      7FFFCAB37EFFC8B27EFFC7B17DFFC6B07CFFC5AF7BFFC4AE7AFFC2AD79FFC1AB
                      78FFC0AA77FFBFA977FFBDA876FFBCA775FFBBA674FFBAA573FFB9A473FFB8A3
                      72FFB6A171FFB5A070FFB49F6FFFB39E6FFFB29D6EFFB19C6DFFB09B6CFFAE9A
                      6BFFAD996BFFB29865FF9F9775FF9E9674FFAF9662FFA89467FFA79466FFA693
                      65FFA59264FFA49164FFA49063FFA38F62FFA28F62FFA18E61FFA08D61FF9F8C
                      60FF9E8B5FFF9E8A5FFF9D8A5EFF9C895DFF9B885CFF9A875BFF99875BFF9886
                      5AFF98855AFF988559FF978459FF968358FF968359FF958358FF958258FF9582
                      57FF948257FF948257FF948257FF948257FF948257FF948257FF948257FF9482
                      57FF9482578E0000000094825700000000000000000000000000000000000000
                      000000000000D3BE8304D4BD864FD3BC8577D2BB847FD0B9837FCFB8837FCEB7
                      817FCCB6807FCBB57F7FC9B37E7FC9B27D7FC7B17D7FC6B07C7FC5AF7B7FC4AE
                      7A7FC2AD7A7FC1AB787FC0AA777FBFA9767FBDA8767FBCA7757FBBA6757FBAA5
                      737FB9A4727FB7A2727FB7A2717FB5A0707FB49F6F7FB39E6F7FB29D6E7FB19D
                      6D7FB09B6C7FAE9A6C7FAD996A7FAD986A7FAC97697FAA97697FA995677FA894
                      677FA794657FA693657FA592657FA492637FA390637FA38F637FA28F617FA18E
                      617FA08C617F9F8C607F9F8C5F7F9D8A5F7F9D895E7F9C895E7F9B895C7F9A87
                      5B7F9A865C7F98865A7F99855B7F9785597F97855A7F9783587F9584597F9582
                      587F9582587F9582577F9482577F9482577F9482577F9482577F9482577F9482
                      577F948257779482574F94825704000000000000000000000000000000000000
                      0000}
                    Transparent = True
                  end
                  object rgNO4: TRadioButton
                    Left = 13
                    Top = 94
                    Width = 11
                    Height = 12
                    Color = clBtnFace
                    ParentColor = False
                    TabOrder = 0
                  end
                  object rgNO3: TRadioButton
                    Left = 69
                    Top = 94
                    Width = 11
                    Height = 12
                    TabOrder = 1
                  end
                  object rgNO2: TRadioButton
                    Left = 12
                    Top = 22
                    Width = 11
                    Height = 12
                    TabOrder = 2
                  end
                  object rgNO1: TRadioButton
                    Left = 68
                    Top = 22
                    Width = 11
                    Height = 12
                    Checked = True
                    TabOrder = 3
                    TabStop = True
                  end
                end
                object GroupBox28: TGroupBox
                  Left = 110
                  Top = 9
                  Width = 179
                  Height = 118
                  Caption = 'Direction'
                  TabOrder = 2
                  Visible = False
                  object Label3: TLabel
                    Left = 40
                    Top = 23
                    Width = 30
                    Height = 13
                    Caption = 'L -> R'
                  end
                  object Label4: TLabel
                    Left = 40
                    Top = 44
                    Width = 30
                    Height = 13
                    Caption = 'R -> L'
                  end
                  object Label5: TLabel
                    Left = 40
                    Top = 65
                    Width = 32
                    Height = 13
                    Caption = 'D -> U'
                  end
                  object Label6: TLabel
                    Left = 40
                    Top = 86
                    Width = 32
                    Height = 13
                    Caption = 'U -> D'
                  end
                  object rgD1: TRadioButton
                    Left = 7
                    Top = 22
                    Width = 14
                    Height = 17
                    TabOrder = 0
                  end
                  object rgD2: TRadioButton
                    Left = 7
                    Top = 43
                    Width = 14
                    Height = 17
                    TabOrder = 1
                  end
                  object rgD3: TRadioButton
                    Left = 7
                    Top = 64
                    Width = 14
                    Height = 17
                    TabOrder = 2
                  end
                  object rgD4: TRadioButton
                    Left = 7
                    Top = 85
                    Width = 14
                    Height = 17
                    Checked = True
                    TabOrder = 3
                    TabStop = True
                  end
                end
              end
            end
          end
        end
      end
      object tbSubSite: TTabSheet
        Caption = 'SubSite'
        ImageIndex = 2
        object btnLoadSubSiteCSV: TSpeedButton
          Left = 417
          Top = 24
          Width = 80
          Height = 35
          Caption = 'Load CSV'
          OnClick = btnLoadSubSiteCSVClick
        end
        object btnSaveSubSiteCSV: TSpeedButton
          Left = 497
          Top = 24
          Width = 80
          Height = 35
          Caption = 'Save CSV'
          OnClick = btnSaveSubSiteCSVClick
        end
        object btnSubSiteApply: TSpeedButton
          Left = 154
          Top = 4
          Width = 67
          Height = 22
          Caption = 'Apply'
          Visible = False
          OnClick = btnSubSiteApplyClick
        end
        object btnSubSiteDeleteAll: TSpeedButton
          Left = 227
          Top = 4
          Width = 113
          Height = 21
          Caption = 'Delete all'
          Visible = False
          OnClick = btnSubSiteDeleteAllClick
        end
        object cmbSubSite: TComboBox
          Left = 3
          Top = 32
          Width = 145
          Height = 21
          Style = csDropDownList
          ImeName = '<???> ?? ??? (IME)'
          TabOrder = 0
          OnChange = cmbSubSiteChange
          Items.Strings = (
            'PAD1'
            'PAD2')
        end
        object GroupBox11: TGroupBox
          Left = 154
          Top = 31
          Width = 261
          Height = 28
          TabOrder = 1
          object btnSubSiteNew: TSpeedButton
            Left = 130
            Top = 4
            Width = 60
            Height = 21
            Caption = 'New'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = btnSubSiteNewClick
          end
          object btnSubSiteDel: TSpeedButton
            Left = 196
            Top = 3
            Width = 60
            Height = 21
            Caption = 'Delete'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = btnSubSiteDelClick
          end
          object edtNewSubSiteName: TEdit
            Left = 7
            Top = 3
            Width = 121
            Height = 21
            ImeName = '<???> ?? ??? (IME)'
            TabOrder = 0
          end
        end
        object adsSubSite: TAdvStringGrid
          Left = 3
          Top = 64
          Width = 582
          Height = 313
          Cursor = crDefault
          ColCount = 2
          DefaultRowHeight = 20
          DrawingStyle = gdsClassic
          FixedCols = 0
          RowCount = 2
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goEditing]
          ParentFont = False
          ScrollBars = ssBoth
          TabOrder = 2
          GridLineColor = 15527152
          GridFixedLineColor = 13947601
          HoverRowCells = [hcNormal, hcSelected]
          OnGetAlignment = adsSubSiteGetAlignment
          OnAutoInsertRow = adsSubSiteAutoInsertRow
          OnAutoDeleteRow = adsSubSiteAutoDeleteRow
          OnClickCell = adsSubSiteClickCell
          OnGetEditorType = adsSubSiteGetEditorType
          OnCheckBoxClick = adsGroupCheckBoxClick
          ActiveCellFont.Charset = DEFAULT_CHARSET
          ActiveCellFont.Color = clWindowText
          ActiveCellFont.Height = -11
          ActiveCellFont.Name = 'Tahoma'
          ActiveCellFont.Style = [fsBold]
          ActiveCellColor = 16575452
          ActiveCellColorTo = 16571329
          ControlLook.FixedGradientMirrorFrom = 16049884
          ControlLook.FixedGradientMirrorTo = 16247261
          ControlLook.FixedGradientHoverFrom = 16710648
          ControlLook.FixedGradientHoverTo = 16446189
          ControlLook.FixedGradientHoverMirrorFrom = 16049367
          ControlLook.FixedGradientHoverMirrorTo = 15258305
          ControlLook.FixedGradientDownFrom = 15853789
          ControlLook.FixedGradientDownTo = 15852760
          ControlLook.FixedGradientDownMirrorFrom = 15522767
          ControlLook.FixedGradientDownMirrorTo = 15588559
          ControlLook.FixedGradientDownBorder = 14007466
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
          FixedRowHeight = 20
          FixedFont.Charset = DEFAULT_CHARSET
          FixedFont.Color = clWindowText
          FixedFont.Height = -11
          FixedFont.Name = 'Tahoma'
          FixedFont.Style = [fsBold]
          FloatFormat = '%.2f'
          Look = glWin7
          Navigation.AllowInsertRow = True
          Navigation.AllowDeleteRow = True
          Navigation.AdvanceInsert = True
          Navigation.HomeEndKey = heFirstLastRow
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
          SearchFooter.Color = 16645370
          SearchFooter.ColorTo = 16247261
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
          SortSettings.HeaderColor = 16579058
          SortSettings.HeaderColorTo = 16579058
          SortSettings.HeaderMirrorColor = 16380385
          SortSettings.HeaderMirrorColorTo = 16182488
          Version = '6.2.1.1'
        end
        object spnSubSiteCount: TAdvSpinEdit
          Left = 3
          Top = 4
          Width = 145
          Height = 22
          Value = 0
          DateValue = 45854.587484212960000000
          HexValue = 0
          IncrementFloat = 0.100000000000000000
          IncrementFloatPage = 1.000000000000000000
          LabelFont.Charset = DEFAULT_CHARSET
          LabelFont.Color = clWindowText
          LabelFont.Height = -11
          LabelFont.Name = 'Tahoma'
          LabelFont.Style = []
          TabOrder = 3
          Visible = False
          Version = '1.5.2.1'
        end
        object GroupBox26: TGroupBox
          Left = 3
          Top = 383
          Width = 332
          Height = 242
          TabOrder = 4
          object Label1: TLabel
            Left = 13
            Top = 21
            Width = 49
            Height = 13
            Caption = 'Group No.'
          end
          object btnSubSiteMove: TSpeedButton
            Left = 13
            Top = 197
            Width = 208
            Height = 33
            Caption = 'Subsite Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = btnSubSiteMoveClick
          end
          object sbtnGroupMove: TSpeedButton
            Left = 148
            Top = 10
            Width = 73
            Height = 21
            Caption = 'Group Move'
            OnClick = sbtnGroupMoveClick
          end
          object sbtnSetSubsite: TSpeedButton
            Left = 148
            Top = 37
            Width = 73
            Height = 21
            Caption = 'Set Subsite'
            OnClick = sbtnSetSubsiteClick
          end
          object edtSubSiteMoveGroup: TEdit
            Left = 72
            Top = 18
            Width = 57
            Height = 21
            ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
            TabOrder = 0
            Text = '1'
          end
          object rdoSubSiteMove: TRadioGroup
            Left = 13
            Top = 68
            Width = 316
            Height = 100
            Caption = 'Axis'
            Columns = 2
            ItemIndex = 1
            Items.Strings = (
              'Rear left'
              'Front Left'
              'Rear Right'
              'Front right')
            TabOrder = 1
          end
          object chkSubSiteMoveContact: TCheckBox
            Left = 13
            Top = 174
            Width = 97
            Height = 17
            Caption = 'Contact '
            TabOrder = 2
          end
          object chkSubSiteMoveIlluminatorOff: TCheckBox
            Left = 121
            Top = 174
            Width = 97
            Height = 17
            Caption = 'Illuminator Off'
            TabOrder = 3
          end
        end
        object GroupBox4: TGroupBox
          Left = 337
          Top = 383
          Width = 248
          Height = 62
          TabOrder = 5
          object sbtnDeleteSubsite: TSpeedButton
            Left = 167
            Top = 17
            Width = 66
            Height = 27
            Caption = 'Delete'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -12
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = sbtnDeleteSubsiteClick
          end
          object sbtnSubsiteInsert: TSpeedButton
            Left = 95
            Top = 17
            Width = 66
            Height = 27
            Caption = 'Insert'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -12
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = sbtnSubsiteInsertClick
          end
          object sbtnAddSubsite: TSpeedButton
            Left = 23
            Top = 17
            Width = 66
            Height = 27
            Caption = 'Add'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -12
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = sbtnAddSubsiteClick
          end
        end
        object Panel64: TPanel
          Left = 347
          Top = 463
          Width = 230
          Height = 26
          Caption = '[[ SubSite Item Info ]]'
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
        object Memo1: TMemo
          Left = 348
          Top = 489
          Width = 228
          Height = 89
          ImeName = 'Microsoft IME 2010'
          Lines.Strings = (
            'Temp : 50 ~ 59'#48264' '#49324#50857
            'Top Light : 60 ~ 69'#48264' '#49324#50857
            'Multi(TL/Temp) : 70 ~ 79'#48264' '#49324#50857)
          TabOrder = 7
        end
      end
      object tbMeasure: TTabSheet
        Caption = 'Measure'
        ImageIndex = 3
        object btnLoadMeasureCSV: TSpeedButton
          Left = 229
          Top = 22
          Width = 105
          Height = 32
          Caption = 'Load CSV'
          OnClick = btnLoadMeasureCSVClick
        end
        object btnSaveMeasureCSV: TSpeedButton
          Left = 340
          Top = 22
          Width = 105
          Height = 32
          Caption = 'Save CSV'
          OnClick = btnSaveMeasureCSVClick
        end
        object btnMeaPosSet: TSpeedButton
          Left = 3
          Top = 22
          Width = 107
          Height = 32
          Caption = 'Set'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clFuchsia
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = btnMeaPosSetClick
        end
        object btnMeaMove: TSpeedButton
          Left = 116
          Top = 22
          Width = 107
          Height = 32
          Caption = 'Move'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clFuchsia
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = btnMeaMoveClick
        end
        object sbtnMeasureAdd: TSpeedButton
          Left = 15
          Top = 461
          Width = 66
          Height = 27
          Caption = 'Add'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnMeasureAddClick
        end
        object sbtnMeasureDelete: TSpeedButton
          Left = 160
          Top = 461
          Width = 66
          Height = 27
          Caption = 'Delete'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnMeasureDeleteClick
        end
        object sbtnMeasureInsert: TSpeedButton
          Left = 87
          Top = 461
          Width = 66
          Height = 27
          Caption = 'Insert'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnMeasureInsertClick
        end
        object sbtnRecipeCheck: TSpeedButton
          Left = 479
          Top = 461
          Width = 105
          Height = 27
          Caption = 'PPID Check'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          Visible = False
          OnClick = sbtnRecipeCheckClick
        end
        object lbComent: TLabel
          Left = 9
          Top = 446
          Width = 548
          Height = 13
          Caption = 
            #8251' When you fixed data of group position, shold be execute transf' +
            'er button.  (Group Position ->Measure Position)'
          Color = clBlue
          ParentColor = False
        end
        object adsMeasure: TAdvStringGrid
          Left = 3
          Top = 60
          Width = 584
          Height = 385
          Cursor = crDefault
          ColCount = 22
          DefaultRowHeight = 20
          DrawingStyle = gdsClassic
          FixedCols = 0
          RowCount = 2
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goRowMoving, goEditing]
          ParentFont = False
          ScrollBars = ssBoth
          TabOrder = 0
          HoverRowCells = [hcNormal, hcSelected]
          OnGetAlignment = adsMeasureGetAlignment
          OnAutoInsertRow = adsMeasureAutoInsertRow
          OnAutoDeleteRow = adsMeasureAutoDeleteRow
          OnGetEditorType = adsMeasureGetEditorType
          OnCheckBoxClick = adsMeasureCheckBoxClick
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
          FixedRowHeight = 20
          FixedFont.Charset = DEFAULT_CHARSET
          FixedFont.Color = clWindowText
          FixedFont.Height = -11
          FixedFont.Name = 'Tahoma'
          FixedFont.Style = [fsBold]
          FloatFormat = '%.2f'
          Navigation.AllowInsertRow = True
          Navigation.AllowDeleteRow = True
          Navigation.AdvanceInsert = True
          Navigation.HomeEndKey = heFirstLastRow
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
        object GroupBox13: TGroupBox
          Left = 95
          Top = 511
          Width = 386
          Height = 161
          Caption = 'Measure Control'
          TabOrder = 1
          object btnMeasureStart: TSpeedButton
            Left = 207
            Top = 25
            Width = 80
            Height = 41
            Caption = 'Start'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clFuchsia
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = btnMeasureStartClick
          end
          object btnMeasureStop: TSpeedButton
            Left = 207
            Top = 72
            Width = 80
            Height = 41
            Caption = 'Stop'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = btnMeasureStopClick
          end
          object sbtnResume: TSpeedButton
            Left = 629
            Top = 568
            Width = 80
            Height = 41
            Caption = 'Continue'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = sbtnResumeClick
          end
          object GroupBox10: TGroupBox
            Left = 3
            Top = 25
            Width = 198
            Height = 80
            TabOrder = 0
            object chkContactSkip: TCheckBox
              Left = 16
              Top = 52
              Width = 97
              Height = 17
              Caption = 'Contact Skip'
              TabOrder = 0
            end
            object chkRepeate: TCheckBox
              Left = 119
              Top = 13
              Width = 97
              Height = 17
              Caption = 'Repeat'
              TabOrder = 1
            end
            object chkTesterSkip: TCheckBox
              Left = 119
              Top = 52
              Width = 97
              Height = 17
              Caption = 'Tester skip'
              TabOrder = 2
            end
            object chkGlassAlign: TCheckBox
              Left = 16
              Top = 13
              Width = 97
              Height = 17
              Caption = 'Glass Align skip'
              TabOrder = 3
            end
          end
          object edtRCnt: TEdit
            Left = 99
            Top = 108
            Width = 102
            Height = 21
            ImeName = 'Microsoft IME 2010'
            TabOrder = 1
            Text = '0'
          end
          object pnlALFLDistance: TPanel
            Left = 3
            Top = 108
            Width = 91
            Height = 21
            Caption = 'Repeat Count'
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
          object edtRCurCnt: TEdit
            Left = 99
            Top = 132
            Width = 102
            Height = 21
            Color = clSilver
            ImeName = 'Microsoft IME 2010'
            ReadOnly = True
            TabOrder = 3
            Text = '0'
          end
          object pnlRCurCnt: TPanel
            Left = 3
            Top = 133
            Width = 91
            Height = 21
            Caption = 'Current Count'
            Color = 14520184
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWhite
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 4
          end
        end
        object grpAllSearch: TGroupBox
          Left = 0
          Top = 511
          Width = 89
          Height = 161
          Caption = 'All search'
          TabOrder = 2
          object sbtnStopAllSearch: TSpeedButton
            Left = 14
            Top = 72
            Width = 60
            Height = 41
            Caption = 'Stop'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = sbtnStopAllSearchClick
          end
          object btnMeasueAllSearch: TSpeedButton
            Left = 14
            Top = 25
            Width = 60
            Height = 41
            Caption = 'Start'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = btnMeasueAllSearchClick
          end
        end
        object chkMeasureHide: TCheckBox
          Left = 404
          Top = 495
          Width = 89
          Height = 17
          Caption = 'Hide position'
          Checked = True
          State = cbChecked
          TabOrder = 3
          OnClick = chkMeasureHideClick
        end
        object chkInType1: TCheckBox
          Left = 487
          Top = 22
          Width = 97
          Height = 17
          Caption = 'Input Type 1'
          TabOrder = 4
        end
        object btnGroupPosToMeasurePos: TButton
          Left = 232
          Top = 461
          Width = 241
          Height = 27
          Caption = 'Group Position -> Measure Position'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          TabOrder = 5
          OnClick = btnGroupPosToMeasurePosClick
        end
        object Button2: TButton
          Left = 510
          Top = 576
          Width = 75
          Height = 25
          Caption = 'Button1'
          TabOrder = 6
          Visible = False
          OnClick = Button2Click
        end
        object Button3: TButton
          Left = 509
          Top = 607
          Width = 75
          Height = 25
          Caption = 'Button1'
          TabOrder = 7
          Visible = False
          OnClick = Button3Click
        end
        object Button4: TButton
          Left = 510
          Top = 638
          Width = 75
          Height = 25
          Caption = 'Button1'
          TabOrder = 8
          Visible = False
          OnClick = Button4Click
        end
      end
      object tbBLTemp: TTabSheet
        Caption = 'Toplight/Temp'
        ImageIndex = 4
        object PageControl3: TPageControl
          Left = 24
          Top = 24
          Width = 497
          Height = 617
          ActivePage = pgLBTSTopLight
          TabOrder = 0
          object pgLBTSTopLight: TTabSheet
            Caption = 'Top Light'
            ImageIndex = 3
            object gridTopLightValue: TAdvStringGrid
              Left = 0
              Top = 32
              Width = 489
              Height = 557
              Cursor = crDefault
              Align = alBottom
              ColCount = 3
              DefaultRowHeight = 20
              DrawingStyle = gdsClassic
              FixedCols = 0
              RowCount = 2
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goEditing]
              ParentFont = False
              ScrollBars = ssBoth
              TabOrder = 0
              ActiveRowShow = True
              HoverRowCells = [hcNormal, hcSelected]
              OnGetAlignment = gridTopLightValueGetAlignment
              OnCanInsertRow = gridTopLightValueCanInsertRow
              OnCanDeleteRow = gridTopLightValueCanDeleteRow
              OnGetEditorType = gridTopLightValueGetEditorType
              OnEditCellDone = gridTopLightValueEditCellDone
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
              FixedRowHeight = 20
              FixedFont.Charset = DEFAULT_CHARSET
              FixedFont.Color = clWindowText
              FixedFont.Height = -11
              FixedFont.Name = 'Tahoma'
              FixedFont.Style = [fsBold]
              FloatFormat = '%.2f'
              Navigation.AllowInsertRow = True
              Navigation.AllowDeleteRow = True
              Navigation.AdvanceInsert = True
              Navigation.HomeEndKey = heFirstLastRow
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
              ColWidths = (
                64
                64
                64)
              object Panel38: TPanel
                Left = 349
                Top = 3
                Width = 130
                Height = 51
                BevelInner = bvLowered
                Color = clGradientInactiveCaption
                ParentBackground = False
                TabOrder = 2
                object Panel39: TPanel
                  Left = 5
                  Top = 149
                  Width = 120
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
                object Panel42: TPanel
                  Left = 5
                  Top = 52
                  Width = 120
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
                object Panel43: TPanel
                  Left = 5
                  Top = 99
                  Width = 120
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
                object Panel44: TPanel
                  Left = 5
                  Top = 4
                  Width = 120
                  Height = 19
                  BevelOuter = bvNone
                  Caption = 'WHITE'
                  Color = clWhite
                  Font.Charset = ANSI_CHARSET
                  Font.Color = clBlack
                  Font.Height = -11
                  Font.Name = 'Arial'
                  Font.Style = [fsBold]
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 3
                end
                object pnl_WHITERange: TPanel
                  Left = 5
                  Top = 25
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Caption = '30~10000'
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 4
                end
              end
              object Panel18: TPanel
                Left = 349
                Top = 59
                Width = 130
                Height = 51
                BevelInner = bvLowered
                Color = clGradientInactiveCaption
                ParentBackground = False
                TabOrder = 5
                Visible = False
                object Panel31: TPanel
                  Left = 5
                  Top = 149
                  Width = 120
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
                object Panel32: TPanel
                  Left = 5
                  Top = 52
                  Width = 120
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
                object Panel33: TPanel
                  Left = 5
                  Top = 99
                  Width = 120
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
                object Panel40: TPanel
                  Left = 5
                  Top = 169
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 3
                end
                object Panel45: TPanel
                  Left = 5
                  Top = 72
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 4
                end
                object Panel46: TPanel
                  Left = 5
                  Top = 119
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 5
                end
                object Panel47: TPanel
                  Left = 5
                  Top = 1
                  Width = 120
                  Height = 19
                  BevelOuter = bvNone
                  Caption = 'RED'
                  Color = clRed
                  Font.Charset = ANSI_CHARSET
                  Font.Color = clBlack
                  Font.Height = -11
                  Font.Name = 'Arial'
                  Font.Style = [fsBold]
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 6
                end
                object pnl_REDRange: TPanel
                  Left = 5
                  Top = 24
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 7
                end
              end
              object Panel48: TPanel
                Left = 349
                Top = 116
                Width = 130
                Height = 51
                BevelInner = bvLowered
                Color = clGradientInactiveCaption
                ParentBackground = False
                TabOrder = 3
                Visible = False
                object Panel49: TPanel
                  Left = 5
                  Top = 149
                  Width = 120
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
                object Panel50: TPanel
                  Left = 5
                  Top = 52
                  Width = 120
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
                object Panel51: TPanel
                  Left = 5
                  Top = 99
                  Width = 120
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
                object Panel52: TPanel
                  Left = 5
                  Top = 169
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 3
                end
                object Panel53: TPanel
                  Left = 5
                  Top = 72
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 4
                end
                object Panel54: TPanel
                  Left = 5
                  Top = 119
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 5
                end
                object Panel55: TPanel
                  Left = 5
                  Top = 4
                  Width = 120
                  Height = 19
                  BevelOuter = bvNone
                  Caption = 'GREEN'
                  Color = clGreen
                  Font.Charset = ANSI_CHARSET
                  Font.Color = clBlack
                  Font.Height = -11
                  Font.Name = 'Arial'
                  Font.Style = [fsBold]
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 6
                end
                object pnl_GREENRange: TPanel
                  Left = 5
                  Top = 24
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 7
                end
              end
              object Panel56: TPanel
                Left = 349
                Top = 173
                Width = 130
                Height = 51
                BevelInner = bvLowered
                Color = clGradientInactiveCaption
                ParentBackground = False
                TabOrder = 4
                Visible = False
                object Panel57: TPanel
                  Left = 5
                  Top = 149
                  Width = 120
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
                object Panel58: TPanel
                  Left = 5
                  Top = 52
                  Width = 120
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
                object Panel59: TPanel
                  Left = 5
                  Top = 99
                  Width = 120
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
                object Panel60: TPanel
                  Left = 5
                  Top = 169
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 3
                end
                object Panel61: TPanel
                  Left = 5
                  Top = 72
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 4
                end
                object Panel62: TPanel
                  Left = 5
                  Top = 119
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 5
                end
                object Panel63: TPanel
                  Left = 5
                  Top = 4
                  Width = 120
                  Height = 19
                  BevelOuter = bvNone
                  Caption = 'BLUE'
                  Color = clBlue
                  Font.Charset = ANSI_CHARSET
                  Font.Color = clBlack
                  Font.Height = -11
                  Font.Name = 'Arial'
                  Font.Style = [fsBold]
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 6
                end
                object pnl_BLUERange: TPanel
                  Left = 5
                  Top = 24
                  Width = 120
                  Height = 25
                  BevelInner = bvLowered
                  Color = clBlack
                  Font.Charset = DEFAULT_CHARSET
                  Font.Color = clYellow
                  Font.Height = -11
                  Font.Name = 'Tahoma'
                  Font.Style = []
                  ParentBackground = False
                  ParentFont = False
                  TabOrder = 7
                end
              end
            end
            object chkTLEnable: TCheckBox
              Left = 192
              Top = 9
              Width = 105
              Height = 17
              Caption = 'Check All'
              TabOrder = 1
            end
          end
          object Temperature: TTabSheet
            Caption = 'Temperature'
            ImageIndex = 1
            object gridTempValue: TAdvStringGrid
              Left = 0
              Top = 32
              Width = 489
              Height = 557
              Cursor = crDefault
              Align = alBottom
              ColCount = 3
              DefaultRowHeight = 20
              DrawingStyle = gdsClassic
              FixedCols = 0
              RowCount = 2
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goEditing]
              ParentFont = False
              ScrollBars = ssBoth
              TabOrder = 0
              ActiveRowShow = True
              HoverRowCells = [hcNormal, hcSelected]
              OnGetAlignment = gridTempValueGetAlignment
              OnCanInsertRow = gridTempValueCanInsertRow
              OnCanDeleteRow = gridTempValueCanDeleteRow
              OnEditCellDone = gridTempValueEditCellDone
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
              FixedRowHeight = 20
              FixedFont.Charset = DEFAULT_CHARSET
              FixedFont.Color = clWindowText
              FixedFont.Height = -11
              FixedFont.Name = 'Tahoma'
              FixedFont.Style = [fsBold]
              FloatFormat = '%.2f'
              Navigation.AllowInsertRow = True
              Navigation.AllowDeleteRow = True
              Navigation.AdvanceInsert = True
              Navigation.HomeEndKey = heFirstLastRow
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
            object chkTempEnable: TCheckBox
              Left = 184
              Top = 9
              Width = 105
              Height = 17
              Caption = 'Check All'
              TabOrder = 1
              OnClick = chkTempEnableClick
            end
          end
          object Multi: TTabSheet
            Caption = 'Multi'
            ImageIndex = 2
            object gridMultiValue: TAdvStringGrid
              Left = 0
              Top = 32
              Width = 489
              Height = 557
              Cursor = crDefault
              Align = alBottom
              ColCount = 4
              DefaultRowHeight = 20
              DrawingStyle = gdsClassic
              FixedCols = 0
              RowCount = 2
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goEditing]
              ParentFont = False
              ScrollBars = ssBoth
              TabOrder = 0
              ActiveRowShow = True
              HoverRowCells = [hcNormal, hcSelected]
              OnGetAlignment = gridMultiValueGetAlignment
              OnCanInsertRow = gridMultiValueCanInsertRow
              OnCanDeleteRow = gridMultiValueCanDeleteRow
              OnEditCellDone = gridMultiValueEditCellDone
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
              FixedRowHeight = 20
              FixedFont.Charset = DEFAULT_CHARSET
              FixedFont.Color = clWindowText
              FixedFont.Height = -11
              FixedFont.Name = 'Tahoma'
              FixedFont.Style = [fsBold]
              FloatFormat = '%.2f'
              Navigation.AllowInsertRow = True
              Navigation.AllowDeleteRow = True
              Navigation.AdvanceInsert = True
              Navigation.HomeEndKey = heFirstLastRow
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
            object chkMultiEnable: TCheckBox
              Left = 184
              Top = 9
              Width = 105
              Height = 17
              Caption = 'Check All'
              TabOrder = 1
              OnClick = chkMultiEnableClick
            end
          end
          object pgLBTSBackLight: TTabSheet
            Caption = 'Back Light'
            TabVisible = False
            object gridBackLightValue: TAdvStringGrid
              Left = 0
              Top = 32
              Width = 489
              Height = 557
              Cursor = crDefault
              Align = alBottom
              ColCount = 3
              DefaultRowHeight = 20
              DrawingStyle = gdsClassic
              FixedCols = 0
              RowCount = 2
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = []
              Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goEditing]
              ParentFont = False
              ScrollBars = ssBoth
              TabOrder = 0
              ActiveRowShow = True
              HoverRowCells = [hcNormal, hcSelected]
              OnGetAlignment = gridBackLightValueGetAlignment
              OnCanInsertRow = gridBackLightValueCanInsertRow
              OnCanDeleteRow = gridBackLightValueCanDeleteRow
              OnEditCellDone = gridBackLightValueEditCellDone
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
              FixedRowHeight = 20
              FixedFont.Charset = DEFAULT_CHARSET
              FixedFont.Color = clWindowText
              FixedFont.Height = -11
              FixedFont.Name = 'Tahoma'
              FixedFont.Style = [fsBold]
              FloatFormat = '%.2f'
              Navigation.AllowInsertRow = True
              Navigation.AllowDeleteRow = True
              Navigation.AdvanceInsert = True
              Navigation.HomeEndKey = heFirstLastRow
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
            object chkBLEnable: TCheckBox
              Left = 184
              Top = 9
              Width = 105
              Height = 17
              Caption = 'Check All'
              TabOrder = 1
              OnClick = chkBLEnableClick
            end
          end
        end
      end
    end
    object pnlView: TPanel
      Left = 4
      Top = 0
      Width = 560
      Height = 634
      TabOrder = 2
      OnClick = pnlViewClick
      OnMouseEnter = pnlViewMouseEnter
      OnMouseLeave = pnlViewMouseLeave
      OnMouseMove = pnlViewMouseMove
    end
    object Panel41: TPanel
      Left = 112
      Top = 657
      Width = 137
      Height = 41
      Caption = 'Panel name :'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -16
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 3
    end
    object pnlTegName: TPanel
      Left = 263
      Top = 657
      Width = 185
      Height = 41
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -16
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentFont = False
      TabOrder = 4
    end
    object Button1: TButton
      Left = 1089
      Top = 289
      Width = 75
      Height = 25
      Caption = 'Button1'
      TabOrder = 5
      Visible = False
      OnClick = Button1Click
    end
  end
  object tmrView: TTimer
    Enabled = False
    Interval = 500
    OnTimer = tmrViewTimer
    Left = 504
    Top = 616
  end
  object tmrBtnView: TTimer
    Enabled = False
    Interval = 200
    OnTimer = tmrBtnViewTimer
    Left = 1056
    Top = 240
  end
end
