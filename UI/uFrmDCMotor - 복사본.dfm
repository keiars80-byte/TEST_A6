object FrmDCMotor: TFrmDCMotor
  Left = 0
  Top = 0
  Caption = 'Pin Control'
  ClientHeight = 672
  ClientWidth = 321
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
  object pgctrlPinDetect: TPageControl
    Left = 0
    Top = 0
    Width = 321
    Height = 672
    ActivePage = tbsetPinCtrl
    Align = alClient
    TabOrder = 0
    object tbsetPinCtrl: TTabSheet
      Caption = 'Pin-Detect Control'
      object pnlPinDetectCtrl: TPanel
        Left = 0
        Top = 0
        Width = 313
        Height = 644
        Align = alClient
        BevelOuter = bvLowered
        Color = 15717318
        ParentBackground = False
        TabOrder = 0
        object sbtnStop: TSpeedButton
          Left = 108
          Top = 112
          Width = 102
          Height = 34
          Caption = 'Stop'
          Glyph.Data = {
            36030000424D3603000000000000360000002800000010000000100000000100
            1800000000000003000000000000000000000000000000000000ECE9D898968B
            7271696F6E666F6E666F6E666F6E666F6E666F6E666F6E666F6E666F6E666F6E
            66706F67848279ECE9D87271882E2EC23131C33434C43636C53838C63939C639
            39C63939C63838C63636C63535C53232C32F2FC33737758482792D2DC13636C6
            3F3FCA4646CD4E4ED05353D15656D25858D25757D25454D14E4ED04949CE4040
            CB3838C62E2EC2706F672D2DC33636C93F3FCC6364D29797D89A9AD88181D658
            58D57676D59B9BD99797D87C7CD44040CD3838C92E2EC46F6E662C2CC33434C9
            3C3CCE4747D1CECEDDDFDFDFD4D4DE6060D7CACADEDFDFDFD9D9DE6A6BD33E3E
            CE3535CA2D2DC46F6E662D2DC52F2FCC3737D03E3ED49191DBE2E2E2E2E2E2B2
            B2DDDFDFE1E2E2E2B7B7DE4646D43939D13030CC2C2CC66F6E662C2CC92727D0
            2F2FD43434D74848DBD5D5E5E6E6E6E6E6E6E6E6E6E2E2E65E5EDC3535D72F2F
            D52828D02B2BCA6F6E662F2FCE2E2ED53131DA3636DD3B3BDF7E7EE4E9E9EBEC
            ECECECECECB3B3E83C3CDF3737DE3232DA2E2ED62E2ECF6F6E663131D33E3EDD
            4242E14444E34646E65D5DE9DFDFF2F3F3F3F0F0F38080EB4646E64444E44242
            E13F3FDE3333D56F6E663535D95454E45555E85757EA5959ED9B9BF1F8F8F8F9
            F9F9F9F9F9C1C1F55959ED5858EB5656E85454E53C3CDB6F6E663838DC6B6CE9
            6C6DEC6C6DEE7878F0F0F0F9FCFCFCFCFCFCFCFCFCF8F8FB8989F16D6EEF6C6D
            EC6C6DEA4343DF6F6E663B3BDF8989EE8888F08989F2BEBEF8FEFEFEFEFEFEE0
            E0FBF8F8FEFEFEFEDBDBFA8E8EF28989F18989EE4C4CE26F6E663F3FE0A7A7F1
            A6A6F3ABABF5F4F4FDFFFFFFFCFCFEB3B3F7E2E2FBFFFFFFFCFCFEBEBEF6A7A7
            F4A7A7F25656E36F6E664242E1C3C3F5C2C2F6C6C6F7D9D9F9D8D8FAD4D4F9C2
            C2F8CBCBF8D8D8FAD9D9F9CFCFF8C2C2F6C3C3F55E5EE57271694646E1E1E1F9
            E1E1F9E0E0FAE1E1FAE1E1FAE1E1FBE1E1FBE1E1FBE1E1FAE1E1FAE0E0FAE1E1
            F9E1E1F96768E699978CECE9D84747E14747E14747E14747E14747E14747E147
            47E14747E14747E14747E14747E14747E14747E177768FECE9D8}
          OnClick = sbtnStopClick
        end
        object pnlPDJogCtrl: TPanel
          Left = 108
          Top = 7
          Width = 102
          Height = 102
          Caption = 'Panel1'
          TabOrder = 0
          object sbtnXNYN: TSpeedButton
            Tag = 2
            Left = 3
            Top = 3
            Width = 32
            Height = 32
            Glyph.Data = {
              76010000424D7601000000000000760000002800000020000000100000000100
              04000000000000010000120B0000120B00001000000000000000000000000000
              800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
              FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
              333333333333333FFF3333333333333707333333333333F777F3333333333370
              9033333333F33F7737F33333373337090733333337F3F7737733333330037090
              73333333377F7737733333333090090733333333373773773333333309999073
              333333337F333773333333330999903333333333733337F33333333099999903
              33333337F3333F7FF33333309999900733333337333FF7773333330999900333
              3333337F3FF7733333333309900333333333337FF77333333333309003333333
              333337F773333333333330033333333333333773333333333333333333333333
              3333333333333333333333333333333333333333333333333333}
            NumGlyphs = 2
            OnMouseDown = sbtnXNYNMouseDown
            OnMouseUp = sbtnXNYNMouseUp
          end
          object sbtnYN: TSpeedButton
            Tag = 3
            Left = 35
            Top = 3
            Width = 32
            Height = 32
            Glyph.Data = {
              76010000424D7601000000000000760000002800000020000000100000000100
              04000000000000010000120B0000120B00001000000000000000000000000000
              800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
              FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333000333
              3333333333777F33333333333309033333333333337F7F333333333333090333
              33333333337F7F33333333333309033333333333337F7F333333333333090333
              33333333337F7F33333333333309033333333333FF7F7FFFF333333000090000
              3333333777737777F333333099999990333333373F3333373333333309999903
              333333337F33337F33333333099999033333333373F333733333333330999033
              3333333337F337F3333333333099903333333333373F37333333333333090333
              33333333337F7F33333333333309033333333333337373333333333333303333
              333333333337F333333333333330333333333333333733333333}
            NumGlyphs = 2
            OnMouseDown = sbtnXNYNMouseDown
            OnMouseUp = sbtnXNYNMouseUp
          end
          object sbtnXPYN: TSpeedButton
            Tag = 4
            Left = 67
            Top = 3
            Width = 32
            Height = 32
            Glyph.Data = {
              76010000424D7601000000000000760000002800000020000000100000000100
              04000000000000010000120B0000120B00001000000000000000000000000000
              800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
              FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
              33333333333333333333333333333333333333FF333333333333370733333333
              33333777F33333333333309073333333333337F77F3333F33333370907333733
              3333377F77F337F3333333709073003333333377F77F77F33333333709009033
              333333377F77373F33333333709999033333333377F3337F3333333330999903
              3333333337333373F333333309999990333333337FF33337F333333700999990
              33333337773FF3373F333333330099990333333333773FF37F33333333330099
              033333333333773F73F3333333333300903333333333337737F3333333333333
              0033333333333333773333333333333333333333333333333333}
            NumGlyphs = 2
            OnMouseDown = sbtnXNYNMouseDown
            OnMouseUp = sbtnXNYNMouseUp
          end
          object sbtnXP: TSpeedButton
            Tag = 5
            Left = 67
            Top = 35
            Width = 32
            Height = 32
            Glyph.Data = {
              76010000424D7601000000000000760000002800000020000000100000000100
              04000000000000010000120B0000120B00001000000000000000000000000000
              800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
              FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
              3333333333333333333333333333333333333333333333333333333333333333
              3333333333333333333333333333333333333333333FF3333333333333003333
              3333333333773FF3333333333309003333333333337F773FF333333333099900
              33333FFFFF7F33773FF30000000999990033777777733333773F099999999999
              99007FFFFFFF33333F7700000009999900337777777F333F7733333333099900
              33333333337F3F77333333333309003333333333337F77333333333333003333
              3333333333773333333333333333333333333333333333333333333333333333
              3333333333333333333333333333333333333333333333333333}
            NumGlyphs = 2
            OnMouseDown = sbtnXNYNMouseDown
            OnMouseUp = sbtnXNYNMouseUp
          end
          object sbtnXYSpeed: TSpeedButton
            Left = 35
            Top = 35
            Width = 32
            Height = 32
            Caption = 'V'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentFont = False
            OnClick = sbtnXYSpeedClick
          end
          object sbtnXN: TSpeedButton
            Tag = 1
            Left = 3
            Top = 35
            Width = 32
            Height = 32
            Glyph.Data = {
              76010000424D7601000000000000760000002800000020000000100000000100
              04000000000000010000120B0000120B00001000000000000000000000000000
              800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
              FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
              3333333333333333333333333333333333333333333333333333333333333333
              3333333333333FF3333333333333003333333333333F77F33333333333009033
              333333333F7737F333333333009990333333333F773337FFFFFF330099999000
              00003F773333377777770099999999999990773FF33333FFFFF7330099999000
              000033773FF33777777733330099903333333333773FF7F33333333333009033
              33333333337737F3333333333333003333333333333377333333333333333333
              3333333333333333333333333333333333333333333333333333333333333333
              3333333333333333333333333333333333333333333333333333}
            NumGlyphs = 2
            OnMouseDown = sbtnXNYNMouseDown
            OnMouseUp = sbtnXNYNMouseUp
          end
          object sbtnXNYP: TSpeedButton
            Tag = 8
            Left = 3
            Top = 67
            Width = 32
            Height = 32
            Glyph.Data = {
              76010000424D7601000000000000760000002800000020000000100000000100
              04000000000000010000120B0000120B00001000000000000000000000000000
              800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
              FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
              33333333333333333333333333333333333333FF333333333333300333333333
              33333773FF33333333333090033333333333373773FF33333333330990033333
              3333337F3773FF33333333099990033333333373F33773FFF333333099999007
              33333337F33337773333333099999903333333373F3333733333333309999033
              333333337F3337F333333333099990733333333373F3F77F3333333330900907
              3333333337F77F77F33333333003709073333333377377F77F33333337333709
              073333333733377F77F33333333333709033333333333377F7F3333333333337
              0733333333333337773333333333333333333333333333333333}
            NumGlyphs = 2
            OnMouseDown = sbtnXNYNMouseDown
            OnMouseUp = sbtnXNYNMouseUp
          end
          object sbtnYP: TSpeedButton
            Tag = 7
            Left = 35
            Top = 67
            Width = 32
            Height = 32
            Glyph.Data = {
              76010000424D7601000000000000760000002800000020000000100000000100
              04000000000000010000120B0000120B00001000000000000000000000000000
              800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
              FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333303333
              333333333337F33333333333333033333333333333373F333333333333090333
              33333333337F7F33333333333309033333333333337373F33333333330999033
              3333333337F337F33333333330999033333333333733373F3333333309999903
              333333337F33337F33333333099999033333333373333373F333333099999990
              33333337FFFF3FF7F33333300009000033333337777F77773333333333090333
              33333333337F7F33333333333309033333333333337F7F333333333333090333
              33333333337F7F33333333333309033333333333337F7F333333333333090333
              33333333337F7F33333333333300033333333333337773333333}
            NumGlyphs = 2
            OnMouseDown = sbtnXNYNMouseDown
            OnMouseUp = sbtnXNYNMouseUp
          end
          object sbtnXPYP: TSpeedButton
            Tag = 6
            Left = 67
            Top = 67
            Width = 32
            Height = 32
            Glyph.Data = {
              76010000424D7601000000000000760000002800000020000000100000000100
              04000000000000010000120B0000120B00001000000000000000000000000000
              800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
              FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
              333333333333333333333333333333333333333333333333FFF3333333333333
              00333333333333FF77F3333333333300903333333333FF773733333333330099
              0333333333FF77337F3333333300999903333333FF7733337333333700999990
              3333333777333337F3333333099999903333333373F333373333333330999903
              33333333F7F3337F33333333709999033333333F773FF3733333333709009033
              333333F7737737F3333333709073003333333F77377377F33333370907333733
              33333773773337333333309073333333333337F7733333333333370733333333
              3333377733333333333333333333333333333333333333333333}
            NumGlyphs = 2
            OnMouseDown = sbtnXNYNMouseDown
            OnMouseUp = sbtnXNYNMouseUp
          end
        end
        object rgpPinSelect: TRadioGroup
          Left = 4
          Top = 2
          Width = 101
          Height = 144
          Caption = 'Pin Select'
          Ctl3D = False
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ItemIndex = 0
          Items.Strings = (
            'Front Left'
            'Front Right'
            'Rear Left'
            'Rear Right')
          ParentCtl3D = False
          ParentFont = False
          TabOrder = 1
          OnClick = rgpPinSelectClick
        end
        object pnlSpeed: TPanel
          Left = 213
          Top = 7
          Width = 38
          Height = 122
          BevelInner = bvLowered
          TabOrder = 2
          object tbarPDSpeed: TTrackBar
            Tag = 1
            Left = 2
            Top = 2
            Width = 34
            Height = 118
            Align = alClient
            Max = 65535
            Min = 1
            Orientation = trVertical
            PageSize = 10
            Frequency = 3000
            Position = 65535
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarPDSpeedChange
          end
        end
        object pnlPDSpeed: TPanel
          Left = 213
          Top = 129
          Width = 38
          Height = 17
          BevelInner = bvLowered
          Caption = '0.0'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = [fsBold]
          ParentFont = False
          TabOrder = 3
        end
        inline fmPinMotorRR: TfmPinMotor
          Left = 161
          Top = 398
          Width = 152
          Height = 242
          TabOrder = 4
          ExplicitLeft = 161
          ExplicitTop = 398
        end
        inline fmPinMotorFR: TfmPinMotor
          Left = 161
          Top = 157
          Width = 152
          Height = 242
          TabOrder = 5
          ExplicitLeft = 161
          ExplicitTop = 157
        end
        inline fmPinMotorFL: TfmPinMotor
          Left = 4
          Top = 156
          Width = 152
          Height = 242
          TabOrder = 6
          ExplicitLeft = 4
          ExplicitTop = 156
        end
        inline fmPinMotorRL: TfmPinMotor
          Left = 1
          Top = 398
          Width = 152
          Height = 242
          TabOrder = 7
          ExplicitLeft = 1
          ExplicitTop = 398
        end
      end
    end
    object tbsetSpeed: TTabSheet
      Caption = 'Speed'
      ImageIndex = 1
      object pnlJogSpeed: TPanel
        Left = 0
        Top = 0
        Width = 313
        Height = 644
        Align = alClient
        BevelInner = bvLowered
        BevelOuter = bvNone
        TabOrder = 0
        object pnlVeryLowtbar: TPanel
          Left = 64
          Top = 6
          Width = 124
          Height = 34
          BevelInner = bvLowered
          TabOrder = 0
          object tbarVeryLow: TTrackBar
            Tag = 1
            Left = 2
            Top = 2
            Width = 120
            Height = 30
            Align = alClient
            Max = 65535
            PageSize = 10
            Frequency = 3000
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarVeryLowChange
          end
        end
        object pnlVeryLow: TPanel
          Left = 3
          Top = 6
          Width = 61
          Height = 34
          Caption = 'Very Low'
          TabOrder = 1
        end
        object pnlVeryLowValue: TPanel
          Left = 188
          Top = 6
          Width = 61
          Height = 34
          Caption = '0'
          Color = 12757153
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 2
        end
        object pnlLow: TPanel
          Left = 3
          Top = 41
          Width = 61
          Height = 34
          Caption = 'Low'
          TabOrder = 3
        end
        object pnlLowValue: TPanel
          Left = 188
          Top = 41
          Width = 61
          Height = 34
          Caption = '0'
          Color = 12757153
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 4
        end
        object pnlLowtbar: TPanel
          Left = 64
          Top = 41
          Width = 124
          Height = 34
          BevelInner = bvLowered
          TabOrder = 5
          object tbarLow: TTrackBar
            Tag = 2
            Left = 2
            Top = 2
            Width = 120
            Height = 30
            Align = alClient
            Max = 65535
            PageSize = 10
            Frequency = 3000
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarVeryLowChange
          end
        end
        object pnlMid: TPanel
          Left = 3
          Top = 75
          Width = 61
          Height = 34
          Caption = 'Mid'
          TabOrder = 6
        end
        object pnlMidValue: TPanel
          Left = 188
          Top = 75
          Width = 61
          Height = 34
          Caption = '0'
          Color = 12757153
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 7
        end
        object pnlMidtbar: TPanel
          Left = 64
          Top = 75
          Width = 124
          Height = 34
          BevelInner = bvLowered
          TabOrder = 8
          object tbarMid: TTrackBar
            Tag = 3
            Left = 2
            Top = 2
            Width = 120
            Height = 30
            Align = alClient
            Max = 65535
            PageSize = 10
            Frequency = 3000
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarVeryLowChange
          end
        end
        object pnlHigh: TPanel
          Left = 3
          Top = 109
          Width = 61
          Height = 34
          Caption = 'High'
          TabOrder = 9
        end
        object pnlHighValue: TPanel
          Left = 188
          Top = 109
          Width = 61
          Height = 34
          Caption = '0'
          Color = 12757153
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 10
        end
        object pnlHightbar: TPanel
          Left = 64
          Top = 109
          Width = 124
          Height = 34
          BevelInner = bvLowered
          TabOrder = 11
          object tbarHigh: TTrackBar
            Tag = 4
            Left = 2
            Top = 2
            Width = 120
            Height = 30
            Align = alClient
            Max = 65535
            PageSize = 10
            Frequency = 3000
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarVeryLowChange
          end
        end
      end
    end
    object tbsetDirection: TTabSheet
      Caption = 'Direction'
      ImageIndex = 2
      object pnlDirection: TPanel
        Left = 0
        Top = 0
        Width = 313
        Height = 644
        Align = alClient
        BevelInner = bvLowered
        BevelOuter = bvNone
        TabOrder = 0
        object pnlFLXP: TPanel
          Left = 2
          Top = 4
          Width = 47
          Height = 21
          BevelKind = bkFlat
          Caption = 'FL-XP'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object cboxFLXP: TComboBox
          Left = 49
          Top = 4
          Width = 40
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 1
          Text = '+'
          Items.Strings = (
            '+'
            '-')
        end
        object cboxFLNO: TComboBox
          Left = 178
          Top = 4
          Width = 53
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 2
          Text = '1'
          Items.Strings = (
            '1'
            '2'
            '3'
            '4'
            '5'
            '6'
            '7'
            '8'
            '9'
            '10')
        end
        object pnlFLYP: TPanel
          Left = 89
          Top = 4
          Width = 47
          Height = 21
          BevelKind = bkFlat
          Caption = 'FL-YP'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 3
        end
        object cboxFLYP: TComboBox
          Left = 136
          Top = 4
          Width = 40
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 4
          Text = '+'
          Items.Strings = (
            '+'
            '-')
        end
        object pnlFRXP: TPanel
          Left = 2
          Top = 50
          Width = 47
          Height = 21
          BevelKind = bkFlat
          Caption = 'FR-XP'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 5
        end
        object cboxFRXP: TComboBox
          Left = 49
          Top = 50
          Width = 40
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 6
          Text = '+'
          Items.Strings = (
            '+'
            '-')
        end
        object pnlFRYP: TPanel
          Left = 89
          Top = 50
          Width = 47
          Height = 21
          BevelKind = bkFlat
          Caption = 'FR-YP'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 7
        end
        object cboxFRYP: TComboBox
          Left = 136
          Top = 50
          Width = 40
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 8
          Text = '+'
          Items.Strings = (
            '+'
            '-')
        end
        object cboxFRNO: TComboBox
          Left = 178
          Top = 50
          Width = 53
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 9
          Text = '1'
          Items.Strings = (
            '1'
            '2'
            '3'
            '4'
            '5'
            '6'
            '7'
            '8'
            '9'
            '10')
        end
        object pnlRLXP: TPanel
          Left = 2
          Top = 73
          Width = 47
          Height = 21
          BevelKind = bkFlat
          Caption = 'RL-XP'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 10
        end
        object cboxRLXP: TComboBox
          Left = 49
          Top = 73
          Width = 40
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 11
          Text = '+'
          Items.Strings = (
            '+'
            '-')
        end
        object pnlRLYP: TPanel
          Left = 89
          Top = 73
          Width = 47
          Height = 21
          BevelKind = bkFlat
          Caption = 'RL-YP'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 12
        end
        object cboxRLYP: TComboBox
          Left = 136
          Top = 73
          Width = 40
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 13
          Text = '+'
          Items.Strings = (
            '+'
            '-')
        end
        object cboxRLNO: TComboBox
          Left = 178
          Top = 73
          Width = 53
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 14
          Text = '1'
          Items.Strings = (
            '1'
            '2'
            '3'
            '4'
            '5'
            '6'
            '7'
            '8'
            '9'
            '10')
        end
        object pnlRRXP: TPanel
          Left = 2
          Top = 119
          Width = 47
          Height = 21
          BevelKind = bkFlat
          Caption = 'RR-XP'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 15
        end
        object cboxRRXP: TComboBox
          Left = 49
          Top = 119
          Width = 40
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 16
          Text = '+'
          Items.Strings = (
            '+'
            '-')
        end
        object pnlRRYP: TPanel
          Left = 89
          Top = 119
          Width = 47
          Height = 21
          BevelKind = bkFlat
          Caption = 'RR-YP'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 17
        end
        object cboxRRYP: TComboBox
          Left = 136
          Top = 119
          Width = 40
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 18
          Text = '+'
          Items.Strings = (
            '+'
            '-')
        end
        object cboxRRNO: TComboBox
          Left = 178
          Top = 119
          Width = 53
          Height = 21
          Style = csDropDownList
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2003'
          ItemIndex = 0
          ParentFont = False
          TabOrder = 19
          Text = '1'
          Items.Strings = (
            '1'
            '2'
            '3'
            '4'
            '5'
            '6'
            '7'
            '8'
            '9'
            '10')
        end
        object pnlMenuBar: TPanel
          Left = 1
          Top = 602
          Width = 311
          Height = 41
          Align = alBottom
          TabOrder = 20
          object sbtnSave: TSpeedButton
            Left = 3
            Top = 3
            Width = 101
            Height = 35
            Caption = 'Save'
            Flat = True
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clBlack
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            Glyph.Data = {
              360C0000424D360C000000000000360000002800000020000000200000000100
              180000000000000C000000000000000000000000000000000000ECE9D8ECE9D8
              EBE8D7E6E3D3DAD6C8CAC5B9C1BBB1BEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8
              AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBE
              B8AEBEB8AEBEB8AEBEB8AFC1BBB1CBC5BADBD6C8E6E3D3EBE8D7ECE9D8EBE8D7
              E8E5D4DCD8CAC6C0B5AEA8A0A29B949F98929F98929F98929F98929F98929F98
              929F98929F98929F98929F98929F98929F98929F98929F98929F98929F98929F
              98929F98929F9892A09893A39B95AFA8A1C6C0B6DCD7C9E6E3D3ECE9D8EAE7D6
              DFDCCDC8C3B7A7461BA9481AAA491AAB4919AB4919AC4A19AC4A19AC4A19AC4A
              19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AB
              4919AA491AA9481AA6461BA2431D968D89ACA49EC6C0B6DAD5C8ECE9D8E6E3D3
              D4D0C2AB491AD27C3DD6803ED8823FD8833FD9843FB34F179E969E9E969EA49D
              A4B0A8B0BFB7BFCEC6CEDCD4DCE2DAE2E5DEE5E8E1E8E8E1E8E8E1E8B34F17D8
              833FD7813FD47F3FD07B3ECA753DA3441C968D8AAFA8A1CBC5BAECE9D8E5E2D2
              AD4B19D7803CDC843CDE883DE1893EE18A3FE18B3FB95315A39EA34E4A4E4D49
              4D4E4A4EC5C1C5D5D1D5E4DFE4EBE6EBEEEAEEF1EDF1F1EDF1F1EDF1B95315E1
              8A3FE0893FDD863ED8823DD27C3DCB763CA2431DA39B95C1BBB1ECE9D8E4E1D1
              B34F17DE863BE38A3CE58D3DE78F3EE78F3FE7903FBE5613A7A4A73F3C3F3F3C
              3F3F3C3FCAC8CADBD9DBEAE8EAF1EFF1F5F3F5F8F6F8F8F6F8F8F6F8BE5613E7
              8F3EE68E3EE38C3DDF873CD8823CD07A3BA6461BA09893BEB8AFECE9D8E4E1D1
              B75215E48A3AE78D3BE9903CEB913DEB923EEB923EC05812A9A8A94140414241
              42414041CDCCCDDEDDDEEEEDEEF5F4F5F9F8F9FCFBFCFCFBFCFCFBFCC05812EB
              923EEA913DE78E3CE38A3BDC843BD47D3AA9481A9F9892BEB8AEECE9D8E4E1D1
              B95315E68C39EA903AEB913BEC923CED933DED943EC25912AAAAAA3F3E3F3F3E
              3F3F3E3FCFCFCFE0E0E0F0F0F0F7F7F7FBFBFBFEFEFEFEFEFEFEFEFEC25912ED
              933DEB923CE9903BE68C3ADE863AD67F39AA491A9F9892BEB8AEECE9D8E4E1D1
              BB5414E78D38EA8F39EB913AEE933BEE943BEE943CC35A12ABABAB5050504F4F
              4F505050D0D0D0E1E1E1F1F1F1F8F8F8FCFCFCFFFFFFFFFFFFFFFFFFC35A12EE
              943CEC923BEA903AE68D39E08739D78038AB49199F9892BEB8AEECE9D8E4E1D1
              BB5514E88D37EA9038EC9138ED9339EE933AEE933BC35A12ABABABABABABB2B2
              B2BFBFBFD0D0D0E1E1E1F1F1F1F8F8F8FCFCFCFFFFFFFFFFFFFFFFFFC35A12EE
              933AED9239EA8F39E68C38E08737D87F37AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E88C36EA8F36EC9037ED9238ED9238ED9239C35A12C35A12C35A12C35A
              12C35A12C35A12C35A12C35A12C35A12C35A12C35A12C35A12C35A12C35A12ED
              9238EC9038EA8E37E68B36E08636D87F37AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E88C34EA8E34EC8F35ED9136ED9137ED9137ED8E31ED8F33ED8F33ED90
              34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
              9036EC8F36EA8D35E68A35E08534D87F35AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E88A32EA8D33EC8E33ED8F34ED9034ED9035ED8E31ED8F33ED8F33ED90
              34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
              8F34EC8E34EA8C33E68832E08332D87D33AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E88930EA8C31EC8D32ED8E32ED8F32ED8F33ED8E31ED8F33ED8F33ED90
              34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
              8E32EC8D32EA8B31E68831E08331D87D32AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E8892FEA8C30EC8D31ED8E31ED8E31ED8E31ED8E31ED8F33ED8F33ED90
              34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
              8E31EC8D31EA8A30E68830E08331D87C31AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E88A31EA8B30EC8C30ED8D30ED8D30ED8D30ED8E31ED8F33ED8F33ED90
              34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
              8D30EC8C30EA8A2FE68831E08331D87D32AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E88C35EA8E35EC8F35FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFEFEFEFCFBFCE68832E08332D87D33AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E88D3AEA903AEC913AFFFFFFD4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D3D3D3FCFBFCE68A36E08536D87F37AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E99140EB9440ED9540FEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFE
              FEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFE
              FEFEFDFDFDFBFAFBE68C3AE0873AD8803AAC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514E99445EB9745ED9845FEFEFED4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D3D3D3FBFAFBE79040E18B40D98440AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514EA974AEC9A4AEE9B4AFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFEFEFEFCFBFCE79345E18E45D98745AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514EA9A4FEC9D4FEE9E4FFFFFFFD4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D3D3D3FCFBFCE8974CE2914CDA8A4BAC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514EA9D54ECA054EEA154FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFEFEFEFCFBFCE89A52E29451DA8D50AC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514EBA25FEDA55FEFA65FFFFFFFD4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D3D3D3FCFBFCE9A15EE39B5CDB935BAC4A199F9892BEB8AEECE9D8E4E1D1
              BB5514ECA96BEEAB6CF0AD6CFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFEFEFEFCFBFCEAA76BE3A169DB9867AB49199F9892BEB8AEECE9D8E5E2D2
              BB5414EDB27DF0B57EF1B67EFEFEFED4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
              D4D4D2D2D2FBFAFBEBB07CE4A97ADCA077AA491AA29B94C1BBB1ECE9D8E6E3D3
              B95315ECB889F0BB8AF1BD8BFCFCFCFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFD
              FDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFC
              FCFCFBFBFBF9F8F9EBB688E4AE85DBA581A9481AAEA8A0CAC5B9ECE9D8EAE7D6
              B75215EBBA92EEBE93F0C094FBFAFBD2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1
              D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D1
              D0D1D0CFD0F7F5F7E9B891E1B08DD8A689A7461BC6C0B5DAD5C7ECE9D8EBE8D7
              E8E5D4B85215ECBC95EEBF96F9F7F9F9F7F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8
              F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F7F9F9
              F7F9F7F5F7F3F0F3E6B592DEAD8EAB491AC8C3B7DCD8CAE6E3D3ECE9D8ECE9D8
              ECE9D8E8E5D4B75215B95315BB5414BB5514BB5514BB5514BB5514BB5514BB55
              14BB5514BB5514BB5514BB5514BB5514BB5514BB5514BB5514BB5514BB5514BB
              5414BA5315B75215B34F17AD4B19D4D0C2DFDCCDE8E5D4EBE8D7ECE9D8ECE9D8
              ECE9D8ECE9D8EAE7D6E7E4D3E5E2D2E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1
              D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4
              E1D1E4E1D1E4E1D1E4E1D1E5E2D2E7E4D4EAE7D6EBE8D7ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9
              D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8EC
              E9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8}
            ParentFont = False
            OnClick = sbtnSaveClick
          end
          object sbtnLoad: TSpeedButton
            Left = 109
            Top = 3
            Width = 101
            Height = 35
            Caption = 'Load'
            Flat = True
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clBlack
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            Glyph.Data = {
              360C0000424D360C000000000000360000002800000020000000200000000100
              180000000000000C000000000000000000000000000000000000ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8D1CEBF8A897F5150
              4A2727240C0C0B0104000103000D0D0C29292654534D8D8B81D3D1C1ECE9D8EC
              E9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ADAB9F41403C040D060D3C131866
              1D2182222892232B951F2C931A2B8A1527760E1E5708113103060C03464540B2
              B0A3ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8CECBBC43423D051A0A156D2A22A53C25A83926A5
              3428A22F299F2A2A9C252C99202D961B2F9316309012318D0D3185081F520207
              1300494842D2CFC0ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8A19F940E130F0F602B1FB04B21B14822AE4324AB3E28A7
              302EA41F32A21534A10F34A00D349E0E329B10309613309011318D0D338A0833
              84031B440011130FA5A397ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D88A897F04160C1595481DBA571EB75220B34C29AC3033A71437A5
              0A37A50A37A50A37A50A37A50A37A50A37A50A37A50A35A20C32980F318E0D33
              8A083487032968000810038F8D83ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D896948A03180D15A9591AC0621BBD5C21B64A30AB1E33A91333A91333A9
              1333A91333A81333A81333A91333A91333A91333A91333A91333A91333A41332
              920E338A083487032E73000811029A988DECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              BFBDAF09120D12A75E17C66C19C26721B94B30AD1F30AC1D30AC1D30AC1D31A4
              17449E2278B1596BAD4D31A71A30AC1D30AC1D30AC1D30AC1D30AC1D30AC1D30
              AB1D319712338A083487032C6E000C0F08C2BFB1ECE9D8ECE9D8ECE9D8E8E5D4
              2C2B280C834D15CC7616C9711DC0572DB0272DB0262DB0262DAF263FA62DB1D4
              A4FAFCF9FFFFFFFEFEFE71C4692DB0262DB0262DB0262DB0262DB0262DB0262D
              B0262DAF26309714338A083487032153002E2D2AE9E6D5ECE9D8ECE9D88F8D83
              03352112D28013CF7B17CA6F29B4342AB3302AB3302AB3304BB145E6F2E4FFFF
              FFFFFFFFFFFFFFFFFFFF7FD1832AB3302AB3302AB3302AB3302AB3302AB3302A
              B3302AB3302BB02D319111338A083487030C2100908E84ECE9D8EAE7D6232220
              0CA56911D58512D28020BF5028B63828B63828B63832B33EDFF0DFFFFFFFFFFF
              FFFEFEFECFEFD48FD9992CB73D28B63828B63828B63828B63828B63828B63828
              B63828B63828B6382BA82A318D0D338A08276803242321EAE7D6B3B1A4012719
              0FDA8E10D88A14D17C25B94225B94125B94125B94193D69DFFFFFFFFFFFFF6FC
              F768CF7D25B94125B94125B94125B94125B94125B94126B43E4DB95A32B34525
              B84125B94125B94125B8402F9518318D0D328A08081800B3B1A46D6B6305704B
              0DDE940FDB8F19CB6C22BC4922BA4922BB4925BB4BE8F6EBFFFFFFFFFFFF78D6
              9022BA4822BB4922BC4922BC4922BC4922BC4925B849ADE0B8FFFFFFE8F6EB46
              BE6222BB4922BC4922BC4929A62E309012318D0D1945046C6A6339383407A874
              0CE1990DDE941BC66328BE5789D6A077D19240C56BFFFFFFFFFFFFECF9F039C1
              648FD8A55CCA7F20BE5120BE5120BE5122BC52ADE3BDFFFFFFFFFFFFFFFFFFE9
              F7ED40C26920BE5120BE5124B3422F9316309012246A0A37363216151408CF92
              0BE49E0CE1991BC46190DFADFFFFFFFFFFFFC8EED6FFFFFFFFFFFFDDF4E6DEF4
              E6FFFFFFFBFDFC36C76C1DC15920C05BACE5C1FFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFE6F7EC3DC7711DC1591FBC522D961B2F93162B831014141203070507E1A1
              09E7A30BE49E1AC56486DFABFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFFFFF8FDFA31C9701CC362A9E7C4FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFFFFFFFFE5F8ED38CA771CC15C2C99202D961B2D8F1502040100040207E6A7
              08EAA809E7A318CA6D1EC86BB2ECCDFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
              FFFAFDFB63D99919C7673ED080FEFEFEFFFFFFFFFFFFFDFEFDFFFFFFFFFFFFFE
              FEFEFFFFFFFFFFFF9BE6BD1BC2612A9C252C99202C931B00030000020008E3A4
              06EDAD08EAA814D07B17C96E1BCA71B2EDCFFFFFFFFFFFFFFFFFFFFFFFFFF9FD
              FB61DA9D17C96E17C96E22CB75E0F7ECFEFEFEA3EAC6D1F5E4FFFFFFFFFFFF87
              E3B4F4FCF8FDFEFD65DB9F1BC05F299F2A2A9C252A95210002010203010CD390
              05F0B206EDAD0FDA8D15CB7415CB741ACC77B6EFD4FFFFFFFFFFFFF9FDFB60DC
              A115CB7415CB7415CB7415CB7420CD7A38D38928D487F8FDFBFFFFFFFDFEFD29
              CF7F29D08033D28615CB741DB95528A22F299F2A298F1E04050414141212AF6A
              04F3B705F0B209E7A313CD7A13CD7913CD7919CE7DA2EBCBD7F6E95BDCA313CD
              7913CD7913CD7913CD7913CD7913CD7912D383A5F2D6FFFFFFFFFFFFCBF4E113
              CD7A13CD7913CD7913CD7921AF4626A53428A22F277F1A171615373632177633
              02F6BC04F3B705F0B20FD78B12CF7F12CF7F12CF7F12CF7F12CF7F12CF7F12CF
              7F12CF7F12CF7F12CF800EDA902CE4A6ABF6DDFFFFFFFFFFFFFEFEFE5BDEA712
              CF7F12CF7F12CF7F16C77023AB3E25A83926A534205F0F3938346C6A63173703
              07E6A802F6BC04F3B707EAA911D18411D08311D08311D08311D08311D08311D0
              8311D08311D0832CDE9ED4FBF0FDFEFEFFFFFFFFFFFFFFFFFFA6EDD111D08311
              D08311D08311D0821EB75322AE4324AB3E26A2341637026E6C64B2B0A3071300
              1CA65101F9C102F6BC04F3B70AE3A010D28810D28810D28810D28810D28810D2
              8810D28810D2887DE6BEFFFFFFFFFFFFFFFFFFFEFEFEA2EDD015D38A10D28810
              D28810D28718C36A1FB44D21B14822AE43298A20071300B4B2A5EAE7D6232220
              22570809DF9F01F9C102F6BC04F3B70AE29F0FD38B0FD38B0FD38B0FD38B0FD3
              8B0FD38B0FD38B36DA9EEAFBF5F6FDFABAF2DE4FDFAB0FD38B0FD38B0FD38B0F
              D38B15C8751DBA571EB7521FB44D23A63E225809242321EAE7D6ECE9D88F8D83
              0B1C01258A2C02F4BC01F9C102F6BC04F3B708E6A50DD6900ED48E0ED48E0ED4
              8E0ED48E0ED48E0ED48E12D59013D5910ED48E0ED48E0ED48E0ED48E0ED38C14
              C9761AC0621BBD5C1DBA571FB44F29831D0A1D028F8D83ECE9D8ECE9D8E9E6D5
              2D2C291B4A0A1E9F4801F8C101F9C102F6BC04F3B706EDAF0ADF9D0DD6920DD5
              910DD5910DD5910DD5910DD5910DD5910DD5910DD5910DD59010D18615CB7417
              C66C19C2671AC0621CBB5B25912E1A4C0D2D2C29E9E6D5ECE9D8ECE9D8ECE9D8
              C1BEB10A0E082268151CA55002F5BD01F9C102F6BC04F3B705F0B207ECAB09E3
              A10BDD990CD9950CD7930DD7930DD7920ED78F0FD58A11D38113CF7B15CC7616
              C97117C66C19C064229939216B190A0E08C0BEB0ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D898968B050F042174201E9F4707E6A801F9C102F6BC04F3B705F0B206ED
              AD08EAA809E7A30BE49E0CE1990DDE940FDB8F10D88A11D58512D28013CF7B15
              CC7618C067219A3E20782405100597958AECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D88E8C82050F061B712720994011C57C04EFB302F6BC04F3B705F0
              B206EDAD08EAA809E7A30BE49E0CE1990DDE940FDB8F10D88A11D58513CE7C18
              B7621F9C441B742B0510068B897FECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8A3A1950F130F104F201C9F4B18AF5E0FCB8408E3A405EF
              B205F0B206EDAD08EAA809E7A30BE49E0CE1990DDD9310D48813C47718B1611B
              A24F0F52230F120EA2A095ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8D0CDBE47464104170B0F6B3814B26712C47B0ED1
              8B09DF9E06EBAE03F3BA03F4BA06EAAD09E09F0DD38F11C77F13B56C0E6E3B04
              190C464540CFCCBDECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8B1AFA245443F040F0A05462C0882
              5608B47F05DAA301F1BC00F3BE04DDA607B78208845905482E04100A43423DAF
              ADA0ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8D3D0C18D8B815453
              4D2929260D0E0D0006050006050C0D0C28282553524C8B897FD2CFC0ECE9D8EC
              E9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8}
            ParentFont = False
            OnClick = sbtnLoadClick
          end
          object sbtnClose: TSpeedButton
            Left = 216
            Top = 3
            Width = 101
            Height = 35
            Caption = 'Close'
            Flat = True
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clBlack
            Font.Height = -11
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            Glyph.Data = {
              360C0000424D360C000000000000360000002800000020000000200000000100
              180000000000000C000000000000000000000000000000000000ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8EBE8D7E9E6D5E5E2D2DFDD
              CCDAD7C7D5D3C3D4D2C2D4D2C2D6D3C4DAD7C7DFDDCCE5E2D2E9E6D5EBE8D7EC
              E9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8EBE8D7E7E4D3DDDACAD1CEBFC6C3B5BAB7
              AAADAB9FA6A498A3A195A3A195A6A498AEACA0BAB8ABC6C3B5D2CFC0DEDBCBE7
              E4D3EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8E9E6D5DFDDCCCAC9BBA5A9A9828890515F742A41
              6F1230890D2D960C2C95122F862B42734C5A72777C818B8C8FA3A297BAB8ABD0
              CDBEDFDDCCE9E6D5ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8E6E3D2D7D4C5A6ABA55C7087063BA80028C10028C40028
              C20028BF0028BD0028BD0028BE0028C00028C10027BC0829A2546187828589A6
              A498C0BEB0D8D5C6E6E3D2ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8E6E3D2C7C7BC728BA80F43A50029CD0029C20029BE0029BD0029
              BC0028BC0028BC0028BC0028BC0028BC0029BD0029BE002BC2002BC010329861
              6A8292928DB5B3A6D3D0C1E5E2D2ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8E7E4D3C3C6BD4865930038CD002CCE002EC4002BC2002AC1002ABF0029
              BE0029BE0029BD0029BD0029BD0029BE0029BE002AC0002BC0002DC5002FC901
              2DB93C5090898B89B1AFA2D2CFC0E6E3D2ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              E9E6D5CCCDC0406DB30038D90031D20031CC002EC8002DC4002DC4002BC2002A
              C0002AC0002ABF002ABF002ABF002AC0002AC0002BC1002CC2002EC70030CD00
              32D10131BE314B90898B89B4B2A5D7D4C5E9E6D5ECE9D8ECE9D8ECE9D8EBE8D7
              DDDACA4A6EA5003EEA0037DB0034D40032CE002BC7001BBD001FB8002CC1002C
              C3002BC2002BC1002BC1002BC1002BC2002CC2002AC0001FBE001BBA002DC500
              34D40037D90136C139528F92938DBFBDAFDFDDCCEBE8D7ECE9D8ECE9D8E1DFD0
              6789BD0043E6003BE30039DC0035D50025CA0328C1445BC5121AA20012AB002F
              C5002DC5002DC5002DC5002CC5002CC30028C1001DBB2F4BC2323CB20008A000
              33CF0039DD003BE20236BC5D6E83A7A599CFCCBDE7E4D3ECE9D8EBE8D7B7C0BF
              0144D6003DED003DE5003BDE0029D1001EC07484D7EAEBF49392CF0403980015
              AE0030CA002FCA002FC9002EC7002AC20016B93D50C4D2D6EDC9C7E3211EA000
              07A30035D3003CE5003ADF1C479F838888BAB8ABDDDACAEBE8D7E2E1D33F6FB3
              003DEF003EEB003DE70036DD0F37D17A8AD3EFEDE7FFFFFDFBFEFF888ACF0202
              980018B10031CD0030CC002DC70018BD394CC2D6DAF0FFFFFFFFFFFFBDBDE236
              34A7001BBE003DE60039EA0135CD536C8AA4A398D0CDBEE8E5D4D8D8CB0344D3
              0039EC003EEB003EE90032DE1E4DD6D2D5E2FFFBE0DFE0E3FFFDFBFCFDFF888A
              CF000198001BB20030CB0019C1364AC4D8DCF1FFFFFFFFFFFFFFFFFFFFFFFD6E
              80D3001CCF0039E40037E70031E1194AA1848C8CC3C0B2E3E0D08CA3BA0138DE
              0036E8003CEB003EEA003AE3072FD64E68D3DDDCE0F0ECDEE1E1E3FEFDFBFAFC
              FE888BCF0001960003AA3448C2DBDFF3FFFFFFFFFFFFFFFFFFFFFFFC919ADE1A
              31D20034DF0037E40033E3002CE40533BA6D7E8BB8B5A8DFDCCC3369B6002CDD
              0031E40036E7003AE9003CE80033E00021D0485FD2DDDDE1EEEADEE1E1E3FFFE
              FCF9FBFE8589CE3039B4D8DCF1FFFFFFFFFFFFFFFFFFFFFFFD8F98DE0D1ECC00
              29D90037E30034E3002FE00028DD0327C54A6D92ADAB9FD9D6C70E4EB60025D7
              002CDD0030E10036E60039E7003AE80032DF001FD1475ED2DDDEE1EBE8DEE2E2
              E3FEFDFCF8F9FDE3E6F5FFFFFFFFFFFFFFFFFFFEFEFD919ADD0C1CCD002ADA00
              35E10032E2002FDE0029DA0024D50015CB2F5F9BA5A397D5D3C30B3FBD011FD0
              0025D4002ADA002FE10033E50035E70036E80030E1001CD2465CD2DBDDE1E9E7
              DEE2E2E3FEFDFCFFFFFFFFFFFFFFFFFFFCFDFE8F99DE0A18CD0029DB0032E200
              31E2002DDE0028DA0023D4011ECE0011C8174FABA19F94D3D1C10B3DBA011AC8
              011FCD0023D30027DA002CE0002FE50031E80032E8002CDE0012CA4052CBCFD1
              DFE3E2DEE8E8E8FDFDFDFFFFFFFAFBFD9095D50607AD0027DB002EE3002CE500
              2AE10026DB0121D4011CCE0119C90010C21043B1A19F94D3D1C10C3EB60116C1
              0119C8011DCF0022D60025DC0028E2002AE6002AE70027DF000BCA4C58C9CED0
              DBE6E6E2F9F9F9FFFFFFFFFFFFFAFBFD8C92D2020294001BBE0029E40028E400
              25DF0021D9011DD2011ACC0116C5000FBF1046B2A3A195D4D2C20D3EB70113C0
              0116C50019CD001DD40020DB0024E10025E40023DF010FD14A58CED4D4DBE7E6
              DEF8F8F8FFFFFFFFFFFFFFFFFFFFFFFFF9F9FD888BCF0607960018BF0024E400
              21E1001FDA001BD40118CD0115C5000BC01350B5AAA89BD7D4C51250B90111BE
              0012C4061DCF0D27D80623DD0020E0001FDD0110D24B57CFD5D6DBEAE8DFF3F4
              F4FFFFFFF9FAFCEBEDF9FFFFFFFFFFFFFFFFFFFAFBFE888BCF0908960015BD00
              21E2001EE0011BD90118D10116C90006BC296DB2B4B2A5DDDACA3572C2010EC2
              1225CF4556E06476E9314AE5001ADD0118D44D5ED0D9D7DBECEAE0F3F3F5FFFF
              FFF9F9FB8D98DC3A4DCADFE2F6FFFFFFFFFFFFFFFFFFFCFEFF878BCE0A099600
              14BD0222E2001EDF001AD60318CF0213C14679AAC0BEB0E2DFCF81AFCD0A1ECD
              707DE58A97EF8998F16477EB1734DB4E63D3D9D8DAECEADFF2F2F3FFFFFFF9F9
              FB969FDE132ECC0F2ACB4E61D2E3E6F7FFFFFFFFFFFFFFFFFFFEFFFF898CCD14
              139A021ACA0121E70421DE0F25D90A2EC47190A4CCC9BBE7E4D3D3DCD50D38D6
              7C84EAB8C0F6A8B4F68B98ED7483E1CFD1E3FAF6E2EBEBEEFFFFFFF9F9FA98A1
              E02942D4435BE34A60E52B44D75568D5E1E4F6FFFFFFFFFFFFFFFFFFFFFFFD6E
              7BCE0012CE0727EC203CE82130E01758C999A9AADAD7C7EAE7D6E5E5D73171D8
              4150E8DCE0FBDCE0FBA8B3F17988E29DA5DFF4F3F2FFFFFFF8F8F997A0DF3048
              D64E66E76279F26077F3556DEB3149D9586BD7DEE1F5FFFFFFFFFFFDC3C8EB45
              5CDF1135EA2946EF4860F21F33DA4F86B7C0C4BAE5E2D2ECE9D8EBE8D8B0C8D7
              102FE89CA8F7FBF9FEC7CDF78895E95064D895A1E5ECECF89FA8E4354CD6536A
              E76E83F47289F97288F96B81F55C71EB354DDA6071DADCDFF4CDD1F0314AD50F
              30E33F5BF16E82F7515AF01F5AD498ACB1DBD8C8EAE7D6ECE9D8ECE9D8E8E7D8
              5587DE4453F4C7D0FCD4D8FBA9B4F57083E8586CDF7989E45067E1566DE97488
              F47C90F88093FA7F92FA7A8EF97187F45F75EC4359E06779E05A6EE31E3DE35A
              73F08899F88E95FD3655E65B92BDCCCDC1E7E4D3ECE9D8ECE9D8ECE9D8ECE9D8
              DAE1D82F61EA818AFAC9D2FCC0CBFAA4AFF7647AEF4B66EB8999F08E9EF78093
              F9889AFB8A9CFB899BFB8699FB8194F9778AF6657BF04963EB4A65EC8193F5A9
              B4FAC1C3FE5F77F1307ED1BAC4BEE3E0D0EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8B0C8DC476FF0B1B1FCDADEFDC9D2FDACB9FAAFBBFACDD4FBC1CBFCA7B4
              FB93A3FB8FA0FB90A1FB8B9DFB8698FB7B90FB899AF999A8F9B4BFFACBD2FCDD
              DAFF8C8DF43977D6AEC1C1E3E0D0EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ACC3DE5485F1B7B0FBF2F1FFE5E9FEEBEEFEEEF1FFEFF1FFE5EA
              FED7DCFDCAD1FCB8C3FCBFC9FCBEC9FCCCD3FDD2D9FEDBE1FEF2F2FEE8E3FF7E
              96F53B81DCB5C5C4E3E0D0EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8C6D8DC76ABEB8A98FAF7F1FEFFFFFFF8F9FFF8F9FEFAFB
              FFFCFBFFF8F9FFF0F2FFEFF2FFF0F3FEF9FAFEFFFEFFFFFFFFCBC0FB6889F273
              ACDAC1D0CBE5E2D2EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8DAE1DA9FB5E15594F78492F8D7D2FCFFFFFFFFFF
              FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEEE6FEB1B0FA5672F256AAED99BFD2D9
              DBD0E9E6D5ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
              ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8EBE8D8CFD7DBC3D2DD85C9EB478BF33C73
              EE3967E73966E63966E63865E63C7EEF4DA3F48DC5DFB8CCD2D4DBD5E9E6D5EB
              E8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8}
            ParentFont = False
            OnClick = sbtnCloseClick
          end
        end
      end
    end
    object TabSheet1: TTabSheet
      Caption = 'LRA && Light'
      ImageIndex = 4
      TabVisible = False
      object Button1: TButton
        Left = 184
        Top = 24
        Width = 105
        Height = 25
        Caption = 'FL LRA'
        TabOrder = 0
        OnClick = Button1Click
      end
      object Button2: TButton
        Left = 184
        Top = 55
        Width = 105
        Height = 25
        Caption = 'FR LRA'
        TabOrder = 1
        OnClick = Button2Click
      end
      object Button3: TButton
        Left = 184
        Top = 86
        Width = 105
        Height = 25
        Caption = 'RL LRA'
        TabOrder = 2
        OnClick = Button3Click
      end
      object Button4: TButton
        Left = 184
        Top = 117
        Width = 105
        Height = 25
        Caption = 'RR LRA'
        TabOrder = 3
        OnClick = Button4Click
      end
      object Panel5: TPanel
        Left = 16
        Top = 56
        Width = 73
        Height = 28
        Caption = 'Time(sec)'
        TabOrder = 4
      end
      object Panel6: TPanel
        Left = 95
        Top = 56
        Width = 73
        Height = 28
        Caption = 'Intensity'
        TabOrder = 5
      end
      object cboxLRA_Time: TComboBox
        Left = 16
        Top = 97
        Width = 73
        Height = 21
        ImeName = 'Microsoft Office IME 2007'
        ItemIndex = 0
        TabOrder = 6
        Text = '1'
        Items.Strings = (
          '1'
          '2'
          '3'
          '4'
          '5'
          '6'
          '7'
          '8'
          '9')
      end
      object cboxLRA_Intensity: TComboBox
        Left = 95
        Top = 97
        Width = 73
        Height = 21
        ImeName = 'Microsoft Office IME 2007'
        ItemIndex = 0
        TabOrder = 7
        Text = '1'
        Items.Strings = (
          '1'
          '2'
          '3'
          '4'
          '5')
      end
    end
    object tabPinAdjust: TTabSheet
      Caption = 'Pin auto adjust'
      ImageIndex = 5
      object Panel7: TPanel
        Left = 0
        Top = 603
        Width = 313
        Height = 41
        Align = alBottom
        TabOrder = 0
        object sbtnPinAdjustSave: TSpeedButton
          Left = 3
          Top = 3
          Width = 101
          Height = 35
          Caption = 'Save'
          Flat = True
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          Glyph.Data = {
            360C0000424D360C000000000000360000002800000020000000200000000100
            180000000000000C000000000000000000000000000000000000ECE9D8ECE9D8
            EBE8D7E6E3D3DAD6C8CAC5B9C1BBB1BEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8
            AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBEB8AEBE
            B8AEBEB8AEBEB8AEBEB8AFC1BBB1CBC5BADBD6C8E6E3D3EBE8D7ECE9D8EBE8D7
            E8E5D4DCD8CAC6C0B5AEA8A0A29B949F98929F98929F98929F98929F98929F98
            929F98929F98929F98929F98929F98929F98929F98929F98929F98929F98929F
            98929F98929F9892A09893A39B95AFA8A1C6C0B6DCD7C9E6E3D3ECE9D8EAE7D6
            DFDCCDC8C3B7A7461BA9481AAA491AAB4919AB4919AC4A19AC4A19AC4A19AC4A
            19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AC4A19AB
            4919AA491AA9481AA6461BA2431D968D89ACA49EC6C0B6DAD5C8ECE9D8E6E3D3
            D4D0C2AB491AD27C3DD6803ED8823FD8833FD9843FB34F179E969E9E969EA49D
            A4B0A8B0BFB7BFCEC6CEDCD4DCE2DAE2E5DEE5E8E1E8E8E1E8E8E1E8B34F17D8
            833FD7813FD47F3FD07B3ECA753DA3441C968D8AAFA8A1CBC5BAECE9D8E5E2D2
            AD4B19D7803CDC843CDE883DE1893EE18A3FE18B3FB95315A39EA34E4A4E4D49
            4D4E4A4EC5C1C5D5D1D5E4DFE4EBE6EBEEEAEEF1EDF1F1EDF1F1EDF1B95315E1
            8A3FE0893FDD863ED8823DD27C3DCB763CA2431DA39B95C1BBB1ECE9D8E4E1D1
            B34F17DE863BE38A3CE58D3DE78F3EE78F3FE7903FBE5613A7A4A73F3C3F3F3C
            3F3F3C3FCAC8CADBD9DBEAE8EAF1EFF1F5F3F5F8F6F8F8F6F8F8F6F8BE5613E7
            8F3EE68E3EE38C3DDF873CD8823CD07A3BA6461BA09893BEB8AFECE9D8E4E1D1
            B75215E48A3AE78D3BE9903CEB913DEB923EEB923EC05812A9A8A94140414241
            42414041CDCCCDDEDDDEEEEDEEF5F4F5F9F8F9FCFBFCFCFBFCFCFBFCC05812EB
            923EEA913DE78E3CE38A3BDC843BD47D3AA9481A9F9892BEB8AEECE9D8E4E1D1
            B95315E68C39EA903AEB913BEC923CED933DED943EC25912AAAAAA3F3E3F3F3E
            3F3F3E3FCFCFCFE0E0E0F0F0F0F7F7F7FBFBFBFEFEFEFEFEFEFEFEFEC25912ED
            933DEB923CE9903BE68C3ADE863AD67F39AA491A9F9892BEB8AEECE9D8E4E1D1
            BB5414E78D38EA8F39EB913AEE933BEE943BEE943CC35A12ABABAB5050504F4F
            4F505050D0D0D0E1E1E1F1F1F1F8F8F8FCFCFCFFFFFFFFFFFFFFFFFFC35A12EE
            943CEC923BEA903AE68D39E08739D78038AB49199F9892BEB8AEECE9D8E4E1D1
            BB5514E88D37EA9038EC9138ED9339EE933AEE933BC35A12ABABABABABABB2B2
            B2BFBFBFD0D0D0E1E1E1F1F1F1F8F8F8FCFCFCFFFFFFFFFFFFFFFFFFC35A12EE
            933AED9239EA8F39E68C38E08737D87F37AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E88C36EA8F36EC9037ED9238ED9238ED9239C35A12C35A12C35A12C35A
            12C35A12C35A12C35A12C35A12C35A12C35A12C35A12C35A12C35A12C35A12ED
            9238EC9038EA8E37E68B36E08636D87F37AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E88C34EA8E34EC8F35ED9136ED9137ED9137ED8E31ED8F33ED8F33ED90
            34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
            9036EC8F36EA8D35E68A35E08534D87F35AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E88A32EA8D33EC8E33ED8F34ED9034ED9035ED8E31ED8F33ED8F33ED90
            34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
            8F34EC8E34EA8C33E68832E08332D87D33AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E88930EA8C31EC8D32ED8E32ED8F32ED8F33ED8E31ED8F33ED8F33ED90
            34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
            8E32EC8D32EA8B31E68831E08331D87D32AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E8892FEA8C30EC8D31ED8E31ED8E31ED8E31ED8E31ED8F33ED8F33ED90
            34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
            8E31EC8D31EA8A30E68830E08331D87C31AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E88A31EA8B30EC8C30ED8D30ED8D30ED8D30ED8E31ED8F33ED8F33ED90
            34ED9034ED9035ED9035ED9136ED9136ED9136ED9136ED8F33ED8F33ED8E31ED
            8D30EC8C30EA8A2FE68831E08331D87D32AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E88C35EA8E35EC8F35FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFEFEFEFCFBFCE68832E08332D87D33AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E88D3AEA903AEC913AFFFFFFD4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D3D3D3FCFBFCE68A36E08536D87F37AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E99140EB9440ED9540FEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFE
            FEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFE
            FEFEFDFDFDFBFAFBE68C3AE0873AD8803AAC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514E99445EB9745ED9845FEFEFED4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D3D3D3FBFAFBE79040E18B40D98440AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514EA974AEC9A4AEE9B4AFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFEFEFEFCFBFCE79345E18E45D98745AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514EA9A4FEC9D4FEE9E4FFFFFFFD4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D3D3D3FCFBFCE8974CE2914CDA8A4BAC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514EA9D54ECA054EEA154FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFEFEFEFCFBFCE89A52E29451DA8D50AC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514EBA25FEDA55FEFA65FFFFFFFD4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D3D3D3FCFBFCE9A15EE39B5CDB935BAC4A199F9892BEB8AEECE9D8E4E1D1
            BB5514ECA96BEEAB6CF0AD6CFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFEFEFEFCFBFCEAA76BE3A169DB9867AB49199F9892BEB8AEECE9D8E5E2D2
            BB5414EDB27DF0B57EF1B67EFEFEFED4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4D4
            D4D4D2D2D2FBFAFBEBB07CE4A97ADCA077AA491AA29B94C1BBB1ECE9D8E6E3D3
            B95315ECB889F0BB8AF1BD8BFCFCFCFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFD
            FDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFDFC
            FCFCFBFBFBF9F8F9EBB688E4AE85DBA581A9481AAEA8A0CAC5B9ECE9D8EAE7D6
            B75215EBBA92EEBE93F0C094FBFAFBD2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1
            D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D2D1D2D1
            D0D1D0CFD0F7F5F7E9B891E1B08DD8A689A7461BC6C0B5DAD5C7ECE9D8EBE8D7
            E8E5D4B85215ECBC95EEBF96F9F7F9F9F7F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8
            F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F8F9F9F7F9F9
            F7F9F7F5F7F3F0F3E6B592DEAD8EAB491AC8C3B7DCD8CAE6E3D3ECE9D8ECE9D8
            ECE9D8E8E5D4B75215B95315BB5414BB5514BB5514BB5514BB5514BB5514BB55
            14BB5514BB5514BB5514BB5514BB5514BB5514BB5514BB5514BB5514BB5514BB
            5414BA5315B75215B34F17AD4B19D4D0C2DFDCCDE8E5D4EBE8D7ECE9D8ECE9D8
            ECE9D8ECE9D8EAE7D6E7E4D3E5E2D2E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1
            D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4E1D1E4
            E1D1E4E1D1E4E1D1E4E1D1E5E2D2E7E4D4EAE7D6EBE8D7ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9
            D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8EC
            E9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8}
          ParentFont = False
          OnClick = sbtnPinAdjustSaveClick
        end
        object sbtnPinAdjustLoad: TSpeedButton
          Left = 109
          Top = 3
          Width = 101
          Height = 35
          Caption = 'Load'
          Flat = True
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          Glyph.Data = {
            360C0000424D360C000000000000360000002800000020000000200000000100
            180000000000000C000000000000000000000000000000000000ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8D1CEBF8A897F5150
            4A2727240C0C0B0104000103000D0D0C29292654534D8D8B81D3D1C1ECE9D8EC
            E9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ADAB9F41403C040D060D3C131866
            1D2182222892232B951F2C931A2B8A1527760E1E5708113103060C03464540B2
            B0A3ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8CECBBC43423D051A0A156D2A22A53C25A83926A5
            3428A22F299F2A2A9C252C99202D961B2F9316309012318D0D3185081F520207
            1300494842D2CFC0ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8A19F940E130F0F602B1FB04B21B14822AE4324AB3E28A7
            302EA41F32A21534A10F34A00D349E0E329B10309613309011318D0D338A0833
            84031B440011130FA5A397ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D88A897F04160C1595481DBA571EB75220B34C29AC3033A71437A5
            0A37A50A37A50A37A50A37A50A37A50A37A50A37A50A35A20C32980F318E0D33
            8A083487032968000810038F8D83ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D896948A03180D15A9591AC0621BBD5C21B64A30AB1E33A91333A91333A9
            1333A91333A81333A81333A91333A91333A91333A91333A91333A91333A41332
            920E338A083487032E73000811029A988DECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            BFBDAF09120D12A75E17C66C19C26721B94B30AD1F30AC1D30AC1D30AC1D31A4
            17449E2278B1596BAD4D31A71A30AC1D30AC1D30AC1D30AC1D30AC1D30AC1D30
            AB1D319712338A083487032C6E000C0F08C2BFB1ECE9D8ECE9D8ECE9D8E8E5D4
            2C2B280C834D15CC7616C9711DC0572DB0272DB0262DB0262DAF263FA62DB1D4
            A4FAFCF9FFFFFFFEFEFE71C4692DB0262DB0262DB0262DB0262DB0262DB0262D
            B0262DAF26309714338A083487032153002E2D2AE9E6D5ECE9D8ECE9D88F8D83
            03352112D28013CF7B17CA6F29B4342AB3302AB3302AB3304BB145E6F2E4FFFF
            FFFFFFFFFFFFFFFFFFFF7FD1832AB3302AB3302AB3302AB3302AB3302AB3302A
            B3302AB3302BB02D319111338A083487030C2100908E84ECE9D8EAE7D6232220
            0CA56911D58512D28020BF5028B63828B63828B63832B33EDFF0DFFFFFFFFFFF
            FFFEFEFECFEFD48FD9992CB73D28B63828B63828B63828B63828B63828B63828
            B63828B63828B6382BA82A318D0D338A08276803242321EAE7D6B3B1A4012719
            0FDA8E10D88A14D17C25B94225B94125B94125B94193D69DFFFFFFFFFFFFF6FC
            F768CF7D25B94125B94125B94125B94125B94125B94126B43E4DB95A32B34525
            B84125B94125B94125B8402F9518318D0D328A08081800B3B1A46D6B6305704B
            0DDE940FDB8F19CB6C22BC4922BA4922BB4925BB4BE8F6EBFFFFFFFFFFFF78D6
            9022BA4822BB4922BC4922BC4922BC4922BC4925B849ADE0B8FFFFFFE8F6EB46
            BE6222BB4922BC4922BC4929A62E309012318D0D1945046C6A6339383407A874
            0CE1990DDE941BC66328BE5789D6A077D19240C56BFFFFFFFFFFFFECF9F039C1
            648FD8A55CCA7F20BE5120BE5120BE5122BC52ADE3BDFFFFFFFFFFFFFFFFFFE9
            F7ED40C26920BE5120BE5124B3422F9316309012246A0A37363216151408CF92
            0BE49E0CE1991BC46190DFADFFFFFFFFFFFFC8EED6FFFFFFFFFFFFDDF4E6DEF4
            E6FFFFFFFBFDFC36C76C1DC15920C05BACE5C1FFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFE6F7EC3DC7711DC1591FBC522D961B2F93162B831014141203070507E1A1
            09E7A30BE49E1AC56486DFABFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFFFFF8FDFA31C9701CC362A9E7C4FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFFFFFFFFE5F8ED38CA771CC15C2C99202D961B2D8F1502040100040207E6A7
            08EAA809E7A318CA6D1EC86BB2ECCDFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
            FFFAFDFB63D99919C7673ED080FEFEFEFFFFFFFFFFFFFDFEFDFFFFFFFFFFFFFE
            FEFEFFFFFFFFFFFF9BE6BD1BC2612A9C252C99202C931B00030000020008E3A4
            06EDAD08EAA814D07B17C96E1BCA71B2EDCFFFFFFFFFFFFFFFFFFFFFFFFFF9FD
            FB61DA9D17C96E17C96E22CB75E0F7ECFEFEFEA3EAC6D1F5E4FFFFFFFFFFFF87
            E3B4F4FCF8FDFEFD65DB9F1BC05F299F2A2A9C252A95210002010203010CD390
            05F0B206EDAD0FDA8D15CB7415CB741ACC77B6EFD4FFFFFFFFFFFFF9FDFB60DC
            A115CB7415CB7415CB7415CB7420CD7A38D38928D487F8FDFBFFFFFFFDFEFD29
            CF7F29D08033D28615CB741DB95528A22F299F2A298F1E04050414141212AF6A
            04F3B705F0B209E7A313CD7A13CD7913CD7919CE7DA2EBCBD7F6E95BDCA313CD
            7913CD7913CD7913CD7913CD7913CD7912D383A5F2D6FFFFFFFFFFFFCBF4E113
            CD7A13CD7913CD7913CD7921AF4626A53428A22F277F1A171615373632177633
            02F6BC04F3B705F0B20FD78B12CF7F12CF7F12CF7F12CF7F12CF7F12CF7F12CF
            7F12CF7F12CF7F12CF800EDA902CE4A6ABF6DDFFFFFFFFFFFFFEFEFE5BDEA712
            CF7F12CF7F12CF7F16C77023AB3E25A83926A534205F0F3938346C6A63173703
            07E6A802F6BC04F3B707EAA911D18411D08311D08311D08311D08311D08311D0
            8311D08311D0832CDE9ED4FBF0FDFEFEFFFFFFFFFFFFFFFFFFA6EDD111D08311
            D08311D08311D0821EB75322AE4324AB3E26A2341637026E6C64B2B0A3071300
            1CA65101F9C102F6BC04F3B70AE3A010D28810D28810D28810D28810D28810D2
            8810D28810D2887DE6BEFFFFFFFFFFFFFFFFFFFEFEFEA2EDD015D38A10D28810
            D28810D28718C36A1FB44D21B14822AE43298A20071300B4B2A5EAE7D6232220
            22570809DF9F01F9C102F6BC04F3B70AE29F0FD38B0FD38B0FD38B0FD38B0FD3
            8B0FD38B0FD38B36DA9EEAFBF5F6FDFABAF2DE4FDFAB0FD38B0FD38B0FD38B0F
            D38B15C8751DBA571EB7521FB44D23A63E225809242321EAE7D6ECE9D88F8D83
            0B1C01258A2C02F4BC01F9C102F6BC04F3B708E6A50DD6900ED48E0ED48E0ED4
            8E0ED48E0ED48E0ED48E12D59013D5910ED48E0ED48E0ED48E0ED48E0ED38C14
            C9761AC0621BBD5C1DBA571FB44F29831D0A1D028F8D83ECE9D8ECE9D8E9E6D5
            2D2C291B4A0A1E9F4801F8C101F9C102F6BC04F3B706EDAF0ADF9D0DD6920DD5
            910DD5910DD5910DD5910DD5910DD5910DD5910DD5910DD59010D18615CB7417
            C66C19C2671AC0621CBB5B25912E1A4C0D2D2C29E9E6D5ECE9D8ECE9D8ECE9D8
            C1BEB10A0E082268151CA55002F5BD01F9C102F6BC04F3B705F0B207ECAB09E3
            A10BDD990CD9950CD7930DD7930DD7920ED78F0FD58A11D38113CF7B15CC7616
            C97117C66C19C064229939216B190A0E08C0BEB0ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D898968B050F042174201E9F4707E6A801F9C102F6BC04F3B705F0B206ED
            AD08EAA809E7A30BE49E0CE1990DDE940FDB8F10D88A11D58512D28013CF7B15
            CC7618C067219A3E20782405100597958AECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D88E8C82050F061B712720994011C57C04EFB302F6BC04F3B705F0
            B206EDAD08EAA809E7A30BE49E0CE1990DDE940FDB8F10D88A11D58513CE7C18
            B7621F9C441B742B0510068B897FECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8A3A1950F130F104F201C9F4B18AF5E0FCB8408E3A405EF
            B205F0B206EDAD08EAA809E7A30BE49E0CE1990DDD9310D48813C47718B1611B
            A24F0F52230F120EA2A095ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8D0CDBE47464104170B0F6B3814B26712C47B0ED1
            8B09DF9E06EBAE03F3BA03F4BA06EAAD09E09F0DD38F11C77F13B56C0E6E3B04
            190C464540CFCCBDECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8B1AFA245443F040F0A05462C0882
            5608B47F05DAA301F1BC00F3BE04DDA607B78208845905482E04100A43423DAF
            ADA0ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8D3D0C18D8B815453
            4D2929260D0E0D0006050006050C0D0C28282553524C8B897FD2CFC0ECE9D8EC
            E9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8}
          ParentFont = False
          OnClick = sbtnPinAdjustLoadClick
        end
        object sbtnPinAdjustClose: TSpeedButton
          Left = 216
          Top = 3
          Width = 101
          Height = 35
          Caption = 'Close'
          Flat = True
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          Glyph.Data = {
            360C0000424D360C000000000000360000002800000020000000200000000100
            180000000000000C000000000000000000000000000000000000ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8EBE8D7E9E6D5E5E2D2DFDD
            CCDAD7C7D5D3C3D4D2C2D4D2C2D6D3C4DAD7C7DFDDCCE5E2D2E9E6D5EBE8D7EC
            E9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8EBE8D7E7E4D3DDDACAD1CEBFC6C3B5BAB7
            AAADAB9FA6A498A3A195A3A195A6A498AEACA0BAB8ABC6C3B5D2CFC0DEDBCBE7
            E4D3EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8E9E6D5DFDDCCCAC9BBA5A9A9828890515F742A41
            6F1230890D2D960C2C95122F862B42734C5A72777C818B8C8FA3A297BAB8ABD0
            CDBEDFDDCCE9E6D5ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8E6E3D2D7D4C5A6ABA55C7087063BA80028C10028C40028
            C20028BF0028BD0028BD0028BE0028C00028C10027BC0829A2546187828589A6
            A498C0BEB0D8D5C6E6E3D2ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8E6E3D2C7C7BC728BA80F43A50029CD0029C20029BE0029BD0029
            BC0028BC0028BC0028BC0028BC0028BC0029BD0029BE002BC2002BC010329861
            6A8292928DB5B3A6D3D0C1E5E2D2ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8E7E4D3C3C6BD4865930038CD002CCE002EC4002BC2002AC1002ABF0029
            BE0029BE0029BD0029BD0029BD0029BE0029BE002AC0002BC0002DC5002FC901
            2DB93C5090898B89B1AFA2D2CFC0E6E3D2ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            E9E6D5CCCDC0406DB30038D90031D20031CC002EC8002DC4002DC4002BC2002A
            C0002AC0002ABF002ABF002ABF002AC0002AC0002BC1002CC2002EC70030CD00
            32D10131BE314B90898B89B4B2A5D7D4C5E9E6D5ECE9D8ECE9D8ECE9D8EBE8D7
            DDDACA4A6EA5003EEA0037DB0034D40032CE002BC7001BBD001FB8002CC1002C
            C3002BC2002BC1002BC1002BC1002BC2002CC2002AC0001FBE001BBA002DC500
            34D40037D90136C139528F92938DBFBDAFDFDDCCEBE8D7ECE9D8ECE9D8E1DFD0
            6789BD0043E6003BE30039DC0035D50025CA0328C1445BC5121AA20012AB002F
            C5002DC5002DC5002DC5002CC5002CC30028C1001DBB2F4BC2323CB20008A000
            33CF0039DD003BE20236BC5D6E83A7A599CFCCBDE7E4D3ECE9D8EBE8D7B7C0BF
            0144D6003DED003DE5003BDE0029D1001EC07484D7EAEBF49392CF0403980015
            AE0030CA002FCA002FC9002EC7002AC20016B93D50C4D2D6EDC9C7E3211EA000
            07A30035D3003CE5003ADF1C479F838888BAB8ABDDDACAEBE8D7E2E1D33F6FB3
            003DEF003EEB003DE70036DD0F37D17A8AD3EFEDE7FFFFFDFBFEFF888ACF0202
            980018B10031CD0030CC002DC70018BD394CC2D6DAF0FFFFFFFFFFFFBDBDE236
            34A7001BBE003DE60039EA0135CD536C8AA4A398D0CDBEE8E5D4D8D8CB0344D3
            0039EC003EEB003EE90032DE1E4DD6D2D5E2FFFBE0DFE0E3FFFDFBFCFDFF888A
            CF000198001BB20030CB0019C1364AC4D8DCF1FFFFFFFFFFFFFFFFFFFFFFFD6E
            80D3001CCF0039E40037E70031E1194AA1848C8CC3C0B2E3E0D08CA3BA0138DE
            0036E8003CEB003EEA003AE3072FD64E68D3DDDCE0F0ECDEE1E1E3FEFDFBFAFC
            FE888BCF0001960003AA3448C2DBDFF3FFFFFFFFFFFFFFFFFFFFFFFC919ADE1A
            31D20034DF0037E40033E3002CE40533BA6D7E8BB8B5A8DFDCCC3369B6002CDD
            0031E40036E7003AE9003CE80033E00021D0485FD2DDDDE1EEEADEE1E1E3FFFE
            FCF9FBFE8589CE3039B4D8DCF1FFFFFFFFFFFFFFFFFFFFFFFD8F98DE0D1ECC00
            29D90037E30034E3002FE00028DD0327C54A6D92ADAB9FD9D6C70E4EB60025D7
            002CDD0030E10036E60039E7003AE80032DF001FD1475ED2DDDEE1EBE8DEE2E2
            E3FEFDFCF8F9FDE3E6F5FFFFFFFFFFFFFFFFFFFEFEFD919ADD0C1CCD002ADA00
            35E10032E2002FDE0029DA0024D50015CB2F5F9BA5A397D5D3C30B3FBD011FD0
            0025D4002ADA002FE10033E50035E70036E80030E1001CD2465CD2DBDDE1E9E7
            DEE2E2E3FEFDFCFFFFFFFFFFFFFFFFFFFCFDFE8F99DE0A18CD0029DB0032E200
            31E2002DDE0028DA0023D4011ECE0011C8174FABA19F94D3D1C10B3DBA011AC8
            011FCD0023D30027DA002CE0002FE50031E80032E8002CDE0012CA4052CBCFD1
            DFE3E2DEE8E8E8FDFDFDFFFFFFFAFBFD9095D50607AD0027DB002EE3002CE500
            2AE10026DB0121D4011CCE0119C90010C21043B1A19F94D3D1C10C3EB60116C1
            0119C8011DCF0022D60025DC0028E2002AE6002AE70027DF000BCA4C58C9CED0
            DBE6E6E2F9F9F9FFFFFFFFFFFFFAFBFD8C92D2020294001BBE0029E40028E400
            25DF0021D9011DD2011ACC0116C5000FBF1046B2A3A195D4D2C20D3EB70113C0
            0116C50019CD001DD40020DB0024E10025E40023DF010FD14A58CED4D4DBE7E6
            DEF8F8F8FFFFFFFFFFFFFFFFFFFFFFFFF9F9FD888BCF0607960018BF0024E400
            21E1001FDA001BD40118CD0115C5000BC01350B5AAA89BD7D4C51250B90111BE
            0012C4061DCF0D27D80623DD0020E0001FDD0110D24B57CFD5D6DBEAE8DFF3F4
            F4FFFFFFF9FAFCEBEDF9FFFFFFFFFFFFFFFFFFFAFBFE888BCF0908960015BD00
            21E2001EE0011BD90118D10116C90006BC296DB2B4B2A5DDDACA3572C2010EC2
            1225CF4556E06476E9314AE5001ADD0118D44D5ED0D9D7DBECEAE0F3F3F5FFFF
            FFF9F9FB8D98DC3A4DCADFE2F6FFFFFFFFFFFFFFFFFFFCFEFF878BCE0A099600
            14BD0222E2001EDF001AD60318CF0213C14679AAC0BEB0E2DFCF81AFCD0A1ECD
            707DE58A97EF8998F16477EB1734DB4E63D3D9D8DAECEADFF2F2F3FFFFFFF9F9
            FB969FDE132ECC0F2ACB4E61D2E3E6F7FFFFFFFFFFFFFFFFFFFEFFFF898CCD14
            139A021ACA0121E70421DE0F25D90A2EC47190A4CCC9BBE7E4D3D3DCD50D38D6
            7C84EAB8C0F6A8B4F68B98ED7483E1CFD1E3FAF6E2EBEBEEFFFFFFF9F9FA98A1
            E02942D4435BE34A60E52B44D75568D5E1E4F6FFFFFFFFFFFFFFFFFFFFFFFD6E
            7BCE0012CE0727EC203CE82130E01758C999A9AADAD7C7EAE7D6E5E5D73171D8
            4150E8DCE0FBDCE0FBA8B3F17988E29DA5DFF4F3F2FFFFFFF8F8F997A0DF3048
            D64E66E76279F26077F3556DEB3149D9586BD7DEE1F5FFFFFFFFFFFDC3C8EB45
            5CDF1135EA2946EF4860F21F33DA4F86B7C0C4BAE5E2D2ECE9D8EBE8D8B0C8D7
            102FE89CA8F7FBF9FEC7CDF78895E95064D895A1E5ECECF89FA8E4354CD6536A
            E76E83F47289F97288F96B81F55C71EB354DDA6071DADCDFF4CDD1F0314AD50F
            30E33F5BF16E82F7515AF01F5AD498ACB1DBD8C8EAE7D6ECE9D8ECE9D8E8E7D8
            5587DE4453F4C7D0FCD4D8FBA9B4F57083E8586CDF7989E45067E1566DE97488
            F47C90F88093FA7F92FA7A8EF97187F45F75EC4359E06779E05A6EE31E3DE35A
            73F08899F88E95FD3655E65B92BDCCCDC1E7E4D3ECE9D8ECE9D8ECE9D8ECE9D8
            DAE1D82F61EA818AFAC9D2FCC0CBFAA4AFF7647AEF4B66EB8999F08E9EF78093
            F9889AFB8A9CFB899BFB8699FB8194F9778AF6657BF04963EB4A65EC8193F5A9
            B4FAC1C3FE5F77F1307ED1BAC4BEE3E0D0EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8B0C8DC476FF0B1B1FCDADEFDC9D2FDACB9FAAFBBFACDD4FBC1CBFCA7B4
            FB93A3FB8FA0FB90A1FB8B9DFB8698FB7B90FB899AF999A8F9B4BFFACBD2FCDD
            DAFF8C8DF43977D6AEC1C1E3E0D0EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ACC3DE5485F1B7B0FBF2F1FFE5E9FEEBEEFEEEF1FFEFF1FFE5EA
            FED7DCFDCAD1FCB8C3FCBFC9FCBEC9FCCCD3FDD2D9FEDBE1FEF2F2FEE8E3FF7E
            96F53B81DCB5C5C4E3E0D0EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8C6D8DC76ABEB8A98FAF7F1FEFFFFFFF8F9FFF8F9FEFAFB
            FFFCFBFFF8F9FFF0F2FFEFF2FFF0F3FEF9FAFEFFFEFFFFFFFFCBC0FB6889F273
            ACDAC1D0CBE5E2D2EBE8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8DAE1DA9FB5E15594F78492F8D7D2FCFFFFFFFFFF
            FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEEE6FEB1B0FA5672F256AAED99BFD2D9
            DBD0E9E6D5ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8
            ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8EBE8D8CFD7DBC3D2DD85C9EB478BF33C73
            EE3967E73966E63966E63865E63C7EEF4DA3F48DC5DFB8CCD2D4DBD5E9E6D5EB
            E8D7ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8ECE9D8}
          ParentFont = False
          OnClick = sbtnCloseClick
        end
      end
      object rgrpPinAdjustHead: TRadioGroup
        Left = 12
        Top = 2
        Width = 290
        Height = 95
        Caption = 'Head Select'
        Columns = 2
        Ctl3D = False
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = [fsBold]
        ItemIndex = 0
        Items.Strings = (
          'Front Left'
          'Front Right'
          'Rear Left'
          'Rear Right')
        ParentCtl3D = False
        ParentFont = False
        TabOrder = 1
        OnClick = rgrpPinAdjustHeadClick
      end
      object GroupBox1: TGroupBox
        Left = 12
        Top = 101
        Width = 290
        Height = 499
        TabOrder = 2
        object sbtnSetCameraReady: TSpeedButton
          Left = 181
          Top = 8
          Width = 44
          Height = 24
          Caption = 'Set'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -15
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          OnClick = sbtnSetCameraReadyClick
        end
        object sbtnMoveCameraReady: TSpeedButton
          Left = 227
          Top = 8
          Width = 60
          Height = 24
          Caption = 'Move'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -15
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          OnClick = sbtnMoveCameraReadyClick
        end
        object sbtnMoveProbeReady: TSpeedButton
          Left = 227
          Top = 66
          Width = 60
          Height = 24
          Caption = 'Move'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -15
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          OnClick = sbtnMoveProbeReadyClick
        end
        object sbtnSetProbeReady: TSpeedButton
          Left = 181
          Top = 66
          Width = 44
          Height = 24
          Caption = 'Set'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -15
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          OnClick = sbtnSetProbeReadyClick
        end
        object sbtnSetDefaultPos: TSpeedButton
          Left = 145
          Top = 430
          Width = 118
          Height = 32
          Caption = 'Set pin position'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnSetDefaultPosClick
        end
        object sbtnStartAutoAdjust: TSpeedButton
          Left = 26
          Top = 430
          Width = 118
          Height = 32
          Caption = 'Start pin adjust'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnStartAutoAdjustClick
        end
        object sbtnPinLightOff: TSpeedButton
          Left = 145
          Top = 398
          Width = 118
          Height = 32
          Caption = 'Pin light off'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnPinLightOffClick
        end
        object sbtnPinLightOn: TSpeedButton
          Left = 26
          Top = 398
          Width = 118
          Height = 32
          Caption = 'Pin light on'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnPinLightOnClick
        end
        object sbtnPinAdjustStop: TSpeedButton
          Left = 26
          Top = 462
          Width = 237
          Height = 32
          Caption = 'Stop'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -12
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentFont = False
          OnClick = sbtnPinAdjustStopClick
        end
        object pnlFLCReady: TPanel
          Left = 4
          Top = 6
          Width = 101
          Height = 27
          Alignment = taRightJustify
          Caption = 'Camera Ready'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -12
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object Panel8: TPanel
          Left = 4
          Top = 64
          Width = 101
          Height = 27
          Alignment = taRightJustify
          Caption = 'Probe Ready'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -12
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 1
        end
        object edtCameraReady: TEdit
          Left = 108
          Top = 8
          Width = 69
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
        object edtProbeReady: TEdit
          Left = 108
          Top = 66
          Width = 69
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
        object edtIlluminatorValue: TEdit
          Left = 108
          Top = 95
          Width = 69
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
        object Panel9: TPanel
          Left = 4
          Top = 93
          Width = 101
          Height = 27
          Alignment = taRightJustify
          Caption = 'Illuminator Value'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -12
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 5
        end
        object GroupBox18: TGroupBox
          Left = 108
          Top = 122
          Width = 179
          Height = 27
          TabOrder = 6
          object chkFocusEnabled: TCheckBox
            Left = 64
            Top = 6
            Width = 33
            Height = 17
            TabOrder = 0
          end
        end
        object Panel10: TPanel
          Left = 4
          Top = 122
          Width = 101
          Height = 27
          Alignment = taRightJustify
          Caption = 'Focus Enabled'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -12
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 7
        end
        object Panel11: TPanel
          Left = 4
          Top = 151
          Width = 101
          Height = 27
          Alignment = taRightJustify
          Caption = 'Search Fail Retry'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -12
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 8
        end
        object edtSearchFailRetry: TEdit
          Left = 108
          Top = 153
          Width = 69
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
          Left = 4
          Top = 180
          Width = 101
          Height = 27
          Alignment = taRightJustify
          Caption = 'Vision Recipe'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -12
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 10
        end
        object edtVisionRecipe: TEdit
          Left = 108
          Top = 182
          Width = 179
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
        object edtFocusStep: TEdit
          Left = 108
          Top = 37
          Width = 69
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
        object Panel13: TPanel
          Left = 4
          Top = 35
          Width = 101
          Height = 27
          Alignment = taRightJustify
          Caption = 'Focus Step'
          Color = clBlack
          Font.Charset = ANSI_CHARSET
          Font.Color = clYellow
          Font.Height = -12
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 13
        end
        object GroupBox2: TGroupBox
          Left = 4
          Top = 219
          Width = 283
          Height = 81
          Caption = 'Search Range'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Tahoma'
          Font.Style = []
          ParentFont = False
          TabOrder = 14
          object edtSearchRangeStartX: TEdit
            Left = 66
            Top = 32
            Width = 96
            Height = 21
            ImeName = 'Microsoft IME 2010'
            TabOrder = 0
            Text = '0'
          end
          object edtSearchRangeEndX: TEdit
            Left = 169
            Top = 32
            Width = 96
            Height = 21
            ImeName = 'Microsoft IME 2010'
            TabOrder = 1
            Text = '500'
          end
          object edtSearchRangeStartY: TEdit
            Left = 66
            Top = 56
            Width = 96
            Height = 21
            ImeName = 'Microsoft IME 2010'
            TabOrder = 2
            Text = '0'
          end
          object edtSearchRangeEndY: TEdit
            Left = 169
            Top = 56
            Width = 96
            Height = 21
            ImeName = 'Microsoft IME 2010'
            TabOrder = 3
            Text = '100'
          end
          object Panel14: TPanel
            Left = 30
            Top = 32
            Width = 27
            Height = 21
            Caption = 'X'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -12
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 4
          end
          object Panel15: TPanel
            Left = 30
            Top = 56
            Width = 27
            Height = 21
            Caption = 'Y'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -12
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 5
          end
          object Panel16: TPanel
            Left = 78
            Top = 9
            Width = 70
            Height = 21
            Caption = 'Start'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -12
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 6
          end
          object Panel17: TPanel
            Left = 182
            Top = 9
            Width = 70
            Height = 21
            Caption = 'End'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -12
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 7
          end
        end
        object GroupBox3: TGroupBox
          Left = 4
          Top = 302
          Width = 283
          Height = 81
          Caption = 'Model Range'
          TabOrder = 15
          object edtModelRangeStartX: TEdit
            Left = 66
            Top = 32
            Width = 96
            Height = 21
            ImeName = 'Microsoft IME 2010'
            TabOrder = 0
            Text = '0'
          end
          object edtModelRangeEndX: TEdit
            Left = 169
            Top = 32
            Width = 96
            Height = 21
            ImeName = 'Microsoft IME 2010'
            TabOrder = 1
            Text = '500'
          end
          object edtModelRangeStartY: TEdit
            Left = 66
            Top = 56
            Width = 96
            Height = 21
            ImeName = 'Microsoft IME 2010'
            TabOrder = 2
            Text = '0'
          end
          object edtModelRangeEndY: TEdit
            Left = 169
            Top = 56
            Width = 96
            Height = 21
            ImeName = 'Microsoft IME 2010'
            TabOrder = 3
            Text = '100'
          end
          object Panel18: TPanel
            Left = 30
            Top = 32
            Width = 27
            Height = 21
            Caption = 'X'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -12
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 4
          end
          object Panel19: TPanel
            Left = 30
            Top = 56
            Width = 27
            Height = 21
            Caption = 'Y'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -12
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 5
          end
          object Panel20: TPanel
            Left = 78
            Top = 9
            Width = 70
            Height = 21
            Caption = 'Start'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -12
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 6
          end
          object Panel21: TPanel
            Left = 182
            Top = 9
            Width = 70
            Height = 21
            Caption = 'End'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -12
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 7
          end
        end
      end
    end
  end
  object tmrdpy: TTimer
    Enabled = False
    Interval = 100
    OnTimer = tmrdpyTimer
    Left = 288
    Top = 40
  end
end
