object frmPosData: TfrmPosData
  Left = 0
  Top = 0
  Caption = 'Position'
  ClientHeight = 687
  ClientWidth = 948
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
  object CoolBar1: TCoolBar
    Left = 0
    Top = 0
    Width = 948
    Height = 54
    AutoSize = True
    Bands = <
      item
        Control = Panel1
        ImageIndex = -1
        MinHeight = 50
        Width = 942
      end>
    object Panel1: TPanel
      Left = 11
      Top = 0
      Width = 933
      Height = 50
      Align = alTop
      Alignment = taLeftJustify
      BevelOuter = bvNone
      TabOrder = 0
      object btnLoadData: TSpeedButton
        Left = 0
        Top = 0
        Width = 50
        Height = 50
        Align = alLeft
        Caption = 'LOAD'
        OnClick = btnLoadDataClick
      end
      object btnSaveData: TSpeedButton
        Left = 50
        Top = 0
        Width = 50
        Height = 50
        Align = alLeft
        Caption = 'SAVE'
        OnClick = btnSaveDataClick
        ExplicitTop = -4
      end
      object Splitter1: TSplitter
        Left = 100
        Top = 0
        Height = 50
        ExplicitLeft = 104
        ExplicitTop = 8
        ExplicitHeight = 100
      end
      object Splitter2: TSplitter
        Left = 106
        Top = 0
        Height = 50
        ExplicitLeft = 198
        ExplicitTop = -2
        ExplicitHeight = 32
      end
      object btnClose: TSpeedButton
        Left = 109
        Top = 0
        Width = 50
        Height = 50
        Align = alLeft
        Glyph.Data = {
          360C0000424D360C000000000000360000002800000020000000200000000100
          180000000000000C0000120B0000120B00000000000000000000FF00FFFF00FF
          FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF0000
          7E00007500006F000067000063000060000060000067FF00FFFF00FFFF00FFFF
          00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF000082000182000182010F
          9001118901158201127701126F011169010D5F010A58000556000055000060FF
          00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FFFF00FFFF00FFFF00FF00008200028A010FAF011ABF0118AB0116
          9A01169001168B01158801158201137B011270011166010F5C010E5701075400
          0152000063FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FFFF00FFFF00FF000082000CAC011DD4011CD0011BC2011ABA011A
          B5011AB5011BB2011BB2021BB0021BAA0119A101179301158201126F010F5E01
          0E57010754000058FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FFFF00FF0001880014C6011EDC011ED8011DD4011CD0011CCC011C
          CA011DCA011DC7011DC7011DC4021DC1021CBB021CB5021BAA02189901158201
          1168010F59010A58000058FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FF0001880016D1011EE2011EE0011EDC011ED9011DD7011DD4011D
          D3011DD0011DCC011DCA011DC7011DC4021DC1021DBF021DBC021CB5021BA902
          1892011374010F5C010C5900005BFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FF0000820014CF001EE7001EE5011EE2011EE0011EDC011EDC011ED8011D
          D4011DD3011DD0011DCC011DCA011DC7011DC4011DC1021DBF021DBC021DB702
          1CAF021899011378010F5F010C5D000064FF00FFFF00FFFF00FFFF00FFFF00FF
          000082000CB5001EEE001EEB001EE9001EE7001EE52A4BE76781EF0828DD011E
          D8011DD4011DD3011DD0011DCC011DCA011DC7011DC5011DC43957D34865D402
          1DBA021CB1021899011378010F5F01076300006FFF00FFFF00FFFF00FFFF00FF
          000082001EF4001EF2001EEE001EEB001EE94665EFFEFEFEFEFEFEC1CCF70828
          DD011ED8011DD4011DD3011DD0011DCC011DCA011DC74765DDFEFEFEFEFEFE8A
          9EE7021DBA021CB102189601126F011169000168FF00FFFF00FFFF00FF000189
          0011CC001EF7001EF4001EF2001EEE1133EEFEFEFEFEFEFEFEFEFEFEFEFEC1CC
          F70828DD011ED9011DD7011DD3011DD0011DCC4765DDFEFEFEFEFEFEFEFEFEFE
          FEFE5872DA021DBA021BAD01168B01126F010B6F000075FF00FFFF00FF000189
          001EFE001EFB001EF8001EF7001EF21133F3E9EDFCFEFEFEFEFEFEFEFEFEFEFE
          FEC1CCF70828DE011ED9011DD7011DD44765E3FEFEFEFEFEFEFEFEFEFEFEFEFE
          FEFE5872DA021DBF021CB70119A1011480011378000075FF00FFFF00FF000189
          001EFF001EFE001EFB001EF8001EF7001EF41C3FF3E9EDFCFEFEFEFEFEFEFEFE
          FEFEFEFEC1CCF70828DE011ED94765E3FEFEFEFEFEFEFEFEFEFEFEFEFEFEFE8A
          9EE7011DC4021DC1021DBF021BB101179301148001077DFF00FF0000820012D5
          001EFF001EFF001EFF001EFE001EF8001EF7001EF41C3FF3E9EDFCFEFEFEFEFE
          FEFEFEFEFEFEFEC1CCF75673EBFEFEFEFEFEFEFEFEFEFEFEFEFEFEFE899EEE01
          1DCA011DC7011DC5011DC1021CBB0119A1011690010F900000800000820016E6
          001FFF001FFF001FFF001EFF001EFE001EFB001EF7001EF41C3FF3E9EDFCFEFE
          FEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFE899EEE011DD001
          1DCC011DCA011DC7011DC5011DC1021BB101189E01139C000080000082001FFF
          0425FF0526FF0121FF001EFF001EFF001EFE001EFB001EF7001EF41C3FF3E9ED
          FCFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFE899EEE011DD4011DD301
          1DD0011DCC011DCA011DCA011DC5011CBC021BAD021BB00000800000820121FF
          0D30FF1235FF0527FF001EFF001EFF001EFF001EFE001EFB001EF7001EF41C3F
          F3E9EDFCFEFEFEFEFEFEFEFEFEFEFEFEFEFEFE899EF2011EDC011ED9011DD701
          1DD3011DD0011DCC011DCA011DCA011CC4011CBC021CBA0000820000820324FF
          193DFF294CFF0F32FF001FFF001EFF001EFF001EFF001EFE001EFB001EF84565
          FBFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEC1CCF80828E1011EDC011ED901
          1DD7011DD4011DD3011DD0011DCA011DC7011DC5011DC40000820000820324FF
          2346FF4263FF1E41FF0223FF001EFF001EFF001EFF001EFF001EFE4565FBFEFE
          FEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEC1CCF80828E1011EDC01
          1ED9011DD7011DD4011DD3011DD0011DCC011DCA011DC7000082000082031FEE
          2548FF5B79FF395BFF092CFF001FFF001EFF001EFF001EFF4465FFFEFEFEFEFE
          FEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEFEC1CCF80828E101
          1EDC011EDC011ED8011DD4011DD3011DD0011DCC011ABF0000820000820114D7
          2043FF6883FF5B79FF1C40FF0223FF001EFF001EFF4465FFFEFEFEFEFEFEFEFE
          FEFEFEFEFEFEFE889EFB1C3FF7E9EDFEFEFEFEFEFEFEFEFEFEFEFEFEC1CCF808
          28E1011EDC011EDC011ED8011DD4011DD3011DD00111B6000082FF00FF000189
          1437FF5B79FF8299FF4465FF0C2EFC001FFF4465FFFEFEFEFEFEFEFEFEFEFEFE
          FEFEFEFE889EFE001EFB001EF71C3FF7E9EDFEFEFEFEFEFEFEFEFEFEFEFEFEC1
          CCF80828E1011EE0011EDC011ED8011DD4011DD3000082FF00FFFF00FF000189
          092CFF4162FF8EA3FF7D96FF2C4EFF2447FFFEFEFEFEFEFEFEFEFEFEFEFEFEFE
          FE889EFE001EFF001EFE001EFB001EF71C3FF7E9EDFEFEFEFEFEFEFEFEFEFEFE
          FEFE6781EF011EE2011EE0011EDC011ED9011DD7000082FF00FFFF00FF000082
          0315CF2043FF7891FFACBCFF6B87FF2C4EFFC4D0FEFEFEFEFEFEFEFEFEFE889E
          FE001EFF001EFF001EFF001EFE001EFB001EF81C3FF7E9EDFEFEFEFEFEFEFEE9
          EDFC1C3FEB001EE5011EE2011EE0011EDC0111B6000082FF00FFFF00FFFF00FF
          0003920A2DFF4465FF9EB0FFACBCFF6B87FF3153FFC4D0FEFEFEFE889EFE001E
          FF001EFF001EFF001EFF001EFF001EFE001EFB001EF81C3FF7E9EDFEE9EDFC1C
          3FF0001EEB001EE7001EE5011EE2011EE0000082FF00FFFF00FFFF00FFFF00FF
          000082010DBF1A3EFF627EFFB1C0FFB6C4FF708BFF395BFF3C5CFF0223FF001F
          FF001EFF001EFF001EFF001EFF001EFF001EFF001EFE001EF81133F71133F300
          1EF2001EEE001EEB001EE9001EE5000CB5000082FF00FFFF00FFFF00FFFF00FF
          FF00FF000082051CE02043FF6B87FFB7C5FFC0CCFF95A9FF5372FF2548FF0F32
          FF0526FF0121FF001FFF001FFF001EFF001FFF001FFF0121FC0323FB0323F701
          1FF4001FF3001EEE001EEB0014CF000082FF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FF00018A0620E7274AFF6883FFA7B8FFC5D0FFADBDFF8299FF5372
          FF3556FF2245FF163AFF1134FF1134FF1134FF1437FF163AFF1437FF0C2EFC03
          23F7001FF3001EF20016D9000188FF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FFFF00FF000189051CE01A3EFF4B6BFF889EFEB5C4FFC5D0FFB7C5
          FF9EB0FF849CFF708BFF627EFF5B79FF5372FF4D6CFF3E5EFF2548FF0E31FF03
          23FB001FF80014D7000189FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FFFF00FFFF00FF0000820311C10E31FF294CFF5372FF7891FF95A9
          FFA1B4FFA0B2FF95A9FF8EA3FF7891FF6480FF4767FF294CFF1134FF0526FF00
          1FFF010DBF000082FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FFFF00FFFF00FFFF00FF0000820003920316CF0D30FF1C40FF3153
          FF4162FF4B6BFF4B6BFF4465FF3658FF2447FF1336FF0729FF0121FF0011CC00
          0189000189FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF0000820001890001890318
          D70620E70729FF092BFF0729FF0526FF021EEE0114D7000189000189000082FF
          00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF
          FF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF0000
          82000082000082000082000082000082000082000082FF00FFFF00FFFF00FFFF
          00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FFFF00FF}
        OnClick = btnCloseClick
        ExplicitLeft = 309
      end
      object Splitter3: TSplitter
        Left = 103
        Top = 0
        Height = 50
        ExplicitLeft = 184
        ExplicitTop = -2
        ExplicitHeight = 32
      end
    end
  end
  object pgcPositionData: TPageControl
    Left = 0
    Top = 54
    Width = 948
    Height = 633
    ActivePage = TabSheet11
    Align = alClient
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = []
    ParentFont = False
    TabOrder = 1
    object TabSheet1: TTabSheet
      Caption = 'Front left'
      object GroupBox1: TGroupBox
        Left = 5
        Top = 20
        Width = 500
        Height = 510
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -16
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        object gbFLCamera: TGroupBox
          Left = 19
          Top = 16
          Width = 462
          Height = 185
          Caption = ' Camera'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Arial'
          Font.Style = []
          ParentFont = False
          TabOrder = 0
          object btnFLCmrReadySet: TSpeedButton
            Left = 304
            Top = 41
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLCmrReadySetClick
          end
          object btnFLCmrFocusMoveSet: TSpeedButton
            Left = 304
            Top = 68
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLCmrFocusMoveSetClick
          end
          object btnFLCmrReadyMove: TSpeedButton
            Left = 365
            Top = 41
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLCmrReadyMoveClick
          end
          object btnFLCmFocusrMoveMove: TSpeedButton
            Left = 365
            Top = 68
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLCmFocusrMoveMoveClick
          end
          object pnlFLCReady: TPanel
            Left = 24
            Top = 39
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Camera focus ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object pnlFLCMove: TPanel
            Left = 24
            Top = 67
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Camera focus move   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 1
          end
          object edtFLCmrReady: TEdit
            Left = 185
            Top = 41
            Width = 115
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
          object edtFLCmrFocusMove: TEdit
            Left = 185
            Top = 68
            Width = 115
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
          object Panel26: TPanel
            Left = 24
            Top = 137
            Width = 155
            Height = 27
            Caption = 'Illuminator Value'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 4
          end
          object edtFLIlluminatorValue: TEdit
            Left = 185
            Top = 138
            Width = 115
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
          object edtFLFocusStep: TEdit
            Left = 185
            Top = 96
            Width = 115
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
          object Panel80: TPanel
            Left = 24
            Top = 95
            Width = 155
            Height = 27
            Caption = 'Camera focus step'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 7
          end
        end
        object GroupBox2: TGroupBox
          Left = 19
          Top = 207
          Width = 462
          Height = 290
          Caption = ' Probe Card'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Arial'
          Font.Style = []
          ParentFont = False
          TabOrder = 1
          object btnFLPinReadySet: TSpeedButton
            Left = 304
            Top = 29
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinReadySetClick
          end
          object btnFLPinReadyMove: TSpeedButton
            Left = 365
            Top = 29
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinReadyMoveClick
          end
          object btnFLPinCReadyMove: TSpeedButton
            Left = 365
            Top = 85
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinCReadyMoveClick
          end
          object btnFLPinCReadySet: TSpeedButton
            Left = 304
            Top = 85
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinCReadySetClick
          end
          object btnFLPinSeparateSet: TSpeedButton
            Left = 304
            Top = 57
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinSeparateSetClick
          end
          object btnFLPinSeparateMove: TSpeedButton
            Left = 365
            Top = 57
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinSeparateMoveClick
          end
          object sbtn_FLPRB_PLimitSet: TSpeedButton
            Left = 304
            Top = 137
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = sbtn_FLPRB_PLimitSetClick
          end
          object btnFLPinPReadyMove: TSpeedButton
            Left = 365
            Top = 167
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinPReadyMoveClick
          end
          object btnFLPinPReady: TSpeedButton
            Left = 303
            Top = 167
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinPReadyClick
          end
          object btnFLPinPAvoid: TSpeedButton
            Left = 304
            Top = 195
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinPAvoidClick
          end
          object btnFLPinPAvoidMove: TSpeedButton
            Left = 365
            Top = 196
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFLPinPAvoidMoveClick
          end
          object sbtnFLPinPosSet: TSpeedButton
            Left = 24
            Top = 111
            Width = 401
            Height = 24
            Caption = 'Pin Position Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = sbtnFLPinPosSetClick
          end
          object pnlFLPinReady: TPanel
            Left = 24
            Top = 29
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object pnlFLPinCReady: TPanel
            Left = 24
            Top = 85
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin contact ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 1
          end
          object pnlFLPinSeparate: TPanel
            Left = 24
            Top = 57
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin separate   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 2
          end
          object pnlFLPinSubSite: TPanel
            Left = 24
            Top = 257
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin subsite   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 3
            Visible = False
          end
          object edtFLPinSubSite: TEdit
            Left = 185
            Top = 257
            Width = 115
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
            Visible = False
          end
          object edtFLPinSeparate: TEdit
            Left = 185
            Top = 57
            Width = 115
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
          object edtFLPinCReady: TEdit
            Left = 185
            Top = 85
            Width = 115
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
          object edtFLPinReady: TEdit
            Left = 185
            Top = 29
            Width = 115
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
          object Panel12: TPanel
            Left = 24
            Top = 139
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Positive Limit   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 8
          end
          object edt_FLPRB_PLimit: TEdit
            Left = 185
            Top = 137
            Width = 115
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
          object edtFLPinPReady: TEdit
            Left = 185
            Top = 164
            Width = 115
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
          object Panel78: TPanel
            Left = 24
            Top = 165
            Width = 155
            Height = 27
            Caption = 'Pin Push/Pull Ready'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 11
          end
          object Panel81: TPanel
            Left = 24
            Top = 227
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Offset   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 12
          end
          object edtFLPinOffset: TEdit
            Left = 185
            Top = 227
            Width = 115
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
          object Panel90: TPanel
            Left = 24
            Top = 194
            Width = 155
            Height = 27
            Caption = 'Pin Push/Pull Avoid'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 14
          end
          object edtFLPinPAvoid: TEdit
            Left = 185
            Top = 194
            Width = 115
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 15
            Text = '0'
          end
        end
      end
    end
    object TabSheet2: TTabSheet
      Caption = 'Front right'
      ImageIndex = 1
      object GroupBox3: TGroupBox
        Left = 5
        Top = 20
        Width = 500
        Height = 510
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -16
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        object GroupBox4: TGroupBox
          Left = 19
          Top = 16
          Width = 462
          Height = 185
          Caption = ' Camera'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Arial'
          Font.Style = []
          ParentFont = False
          TabOrder = 0
          object btnFRCmrReadySet: TSpeedButton
            Left = 303
            Top = 41
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRCmrReadySetClick
          end
          object btnFRCmrFocusMoveSet: TSpeedButton
            Left = 303
            Top = 68
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRCmrFocusMoveSetClick
          end
          object btnFRCmrReadyMove: TSpeedButton
            Left = 365
            Top = 41
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRCmrReadyMoveClick
          end
          object btnFRCmFocusrMoveMove: TSpeedButton
            Left = 365
            Top = 68
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRCmFocusrMoveMoveClick
          end
          object pnlFRCReady: TPanel
            Left = 24
            Top = 39
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Camera focus ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object pnlFRCMove: TPanel
            Left = 24
            Top = 67
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Camera focus move   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 1
          end
          object edtFRCmrReady: TEdit
            Left = 185
            Top = 41
            Width = 115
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
          object edtFRCmrFocusMove: TEdit
            Left = 185
            Top = 68
            Width = 115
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
          object edtFRIlluminatorValue: TEdit
            Left = 185
            Top = 138
            Width = 115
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
          object Panel74: TPanel
            Left = 24
            Top = 137
            Width = 155
            Height = 27
            Caption = 'Illuminator Value'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 5
          end
          object edtFRFocusStep: TEdit
            Left = 185
            Top = 96
            Width = 115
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
          object Panel82: TPanel
            Left = 24
            Top = 95
            Width = 155
            Height = 27
            Caption = 'Camera focus step'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 7
          end
        end
        object GroupBox5: TGroupBox
          Left = 19
          Top = 207
          Width = 462
          Height = 290
          Caption = ' Probe Card'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Arial'
          Font.Style = []
          ParentFont = False
          TabOrder = 1
          object btnFRPinReadySet: TSpeedButton
            Left = 303
            Top = 29
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinReadySetClick
          end
          object btnFRPinReadyMove: TSpeedButton
            Left = 365
            Top = 29
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinReadyMoveClick
          end
          object btnFRPinCReadyMove: TSpeedButton
            Left = 365
            Top = 85
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinCReadyMoveClick
          end
          object btnFRPinCReadySet: TSpeedButton
            Left = 303
            Top = 85
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinCReadySetClick
          end
          object btnFRPinSeparateSet: TSpeedButton
            Left = 303
            Top = 57
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinSeparateSetClick
          end
          object btnFRPinSeparateMove: TSpeedButton
            Left = 365
            Top = 57
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinSeparateMoveClick
          end
          object btnFRPinPReady: TSpeedButton
            Left = 303
            Top = 168
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinPReadyClick
          end
          object btnFRPinPReadyMove: TSpeedButton
            Left = 365
            Top = 168
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinPReadyMoveClick
          end
          object sbtn_FRPRB_PLimitSet: TSpeedButton
            Left = 304
            Top = 136
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = sbtn_FRPRB_PLimitSetClick
          end
          object btnFRPinPAvoid: TSpeedButton
            Left = 303
            Top = 201
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinPAvoidClick
          end
          object btnFRPinPAvoidMove: TSpeedButton
            Left = 365
            Top = 201
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnFRPinPAvoidMoveClick
          end
          object sbtnFRPinPosSet: TSpeedButton
            Left = 24
            Top = 111
            Width = 401
            Height = 24
            Caption = 'Pin Position Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = sbtnFRPinPosSetClick
          end
          object pnlFRPinReady: TPanel
            Left = 24
            Top = 29
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object pnlPinFRCReady: TPanel
            Left = 24
            Top = 85
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin contact ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 1
          end
          object pnlPinFRSeparate: TPanel
            Left = 24
            Top = 57
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin separate   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 2
          end
          object pnlFRPinSubSite: TPanel
            Left = 24
            Top = 261
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin subsite   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 3
            Visible = False
          end
          object edtFRPinSubSite: TEdit
            Left = 185
            Top = 261
            Width = 115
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
            Visible = False
          end
          object edtFRPinSeparate: TEdit
            Left = 185
            Top = 57
            Width = 115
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
          object edtFRPinCReady: TEdit
            Left = 185
            Top = 85
            Width = 115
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
          object edtFRPinReady: TEdit
            Left = 185
            Top = 29
            Width = 115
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
          object pnlFRPinPReady: TPanel
            Left = 24
            Top = 166
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Push/Pull Ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 8
          end
          object edtFRPinPReady: TEdit
            Left = 183
            Top = 168
            Width = 117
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
          object pnlFRPinOffset: TPanel
            Left = 24
            Top = 231
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Offset   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 10
          end
          object edtFRPinOffset: TEdit
            Left = 185
            Top = 231
            Width = 115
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
          object Panel13: TPanel
            Left = 24
            Top = 136
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Positive Limit   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 12
          end
          object edt_FRPRB_PLimit: TEdit
            Left = 185
            Top = 136
            Width = 115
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
          object Panel91: TPanel
            Left = 24
            Top = 199
            Width = 155
            Height = 27
            Caption = 'Pin Push/Pull Avoid'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 14
          end
          object edtFRPinPAvoid: TEdit
            Left = 185
            Top = 199
            Width = 115
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 15
            Text = '0'
          end
        end
      end
    end
    object TabSheet3: TTabSheet
      Caption = 'Rear left'
      ImageIndex = 2
      object GroupBox6: TGroupBox
        Left = 5
        Top = 20
        Width = 500
        Height = 510
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -16
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        object GroupBox7: TGroupBox
          Left = 19
          Top = 16
          Width = 462
          Height = 177
          Caption = ' Camera'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Arial'
          Font.Style = []
          ParentFont = False
          TabOrder = 0
          object btnRLCmrReadySet: TSpeedButton
            Left = 303
            Top = 41
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLCmrReadySetClick
          end
          object btnRLCmrFocusMoveSet: TSpeedButton
            Left = 303
            Top = 68
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLCmrFocusMoveSetClick
          end
          object btnRLCmrReadyMove: TSpeedButton
            Left = 365
            Top = 41
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLCmrReadyMoveClick
          end
          object btnRLCmFocusrMoveMove: TSpeedButton
            Left = 365
            Top = 68
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLCmFocusrMoveMoveClick
          end
          object pnlRLCReady: TPanel
            Left = 24
            Top = 39
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Camera focus ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object pnlRLCMove: TPanel
            Left = 24
            Top = 67
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Camera focus move   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 1
          end
          object edtRLCmrReady: TEdit
            Left = 185
            Top = 41
            Width = 115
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
          object edtRLCmrFocusMove: TEdit
            Left = 185
            Top = 68
            Width = 115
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
          object edtRLIlluminatorValue: TEdit
            Left = 185
            Top = 135
            Width = 115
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
          object Panel75: TPanel
            Left = 24
            Top = 134
            Width = 155
            Height = 27
            Caption = 'Illuminator Value'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 5
          end
          object edtRLFocusStep: TEdit
            Left = 185
            Top = 96
            Width = 115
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
          object Panel83: TPanel
            Left = 24
            Top = 95
            Width = 155
            Height = 27
            Caption = 'Camera focus step'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 7
          end
        end
        object GroupBox8: TGroupBox
          Left = 19
          Top = 199
          Width = 462
          Height = 290
          Caption = ' Probe Card'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Arial'
          Font.Style = []
          ParentFont = False
          TabOrder = 1
          object btnRLPinReadySet: TSpeedButton
            Left = 303
            Top = 29
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinReadySetClick
          end
          object btnRLPinReadyMove: TSpeedButton
            Left = 365
            Top = 29
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinReadyMoveClick
          end
          object btnRLPinCReadyMove: TSpeedButton
            Left = 365
            Top = 85
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinCReadyMoveClick
          end
          object btnRLPinCReadySet: TSpeedButton
            Left = 303
            Top = 85
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinCReadySetClick
          end
          object btnRLPinSeparateSet: TSpeedButton
            Left = 303
            Top = 57
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinSeparateSetClick
          end
          object btnRLPinSeparateMove: TSpeedButton
            Left = 365
            Top = 57
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinSeparateMoveClick
          end
          object sbtn_RLPRB_PLimitSet: TSpeedButton
            Left = 304
            Top = 138
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = sbtn_RLPRB_PLimitSetClick
          end
          object btnRLPinPReady: TSpeedButton
            Left = 303
            Top = 167
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinPReadyClick
          end
          object btnRLPinPReadyMove: TSpeedButton
            Left = 365
            Top = 168
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinPReadyMoveClick
          end
          object btnRLPinPAvoid: TSpeedButton
            Left = 303
            Top = 198
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinPAvoidClick
          end
          object btnRLPinPAvoidMove: TSpeedButton
            Left = 365
            Top = 198
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRLPinPAvoidMoveClick
          end
          object sbtnRLPinPosSet: TSpeedButton
            Left = 24
            Top = 111
            Width = 401
            Height = 24
            Caption = 'Pin Position Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = sbtnRLPinPosSetClick
          end
          object pnlRLPinReady: TPanel
            Left = 24
            Top = 29
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object pnlRLPinCReady: TPanel
            Left = 24
            Top = 85
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin contact ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 1
          end
          object pnlRLPinSeparate: TPanel
            Left = 24
            Top = 57
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin separate   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 2
          end
          object pnlRLPinSubSite: TPanel
            Left = 24
            Top = 255
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin subsite   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 3
            Visible = False
          end
          object edtRLPinSubSite: TEdit
            Left = 185
            Top = 256
            Width = 115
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
            Visible = False
          end
          object edtRLPinSeparate: TEdit
            Left = 185
            Top = 57
            Width = 115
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
          object edtRLPinCReady: TEdit
            Left = 185
            Top = 85
            Width = 115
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
          object edtRLPinReady: TEdit
            Left = 185
            Top = 29
            Width = 115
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
          object Panel14: TPanel
            Left = 24
            Top = 138
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Positive Limit   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 8
          end
          object edt_RLPRB_PLimit: TEdit
            Left = 185
            Top = 138
            Width = 115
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
          object Panel84: TPanel
            Left = 24
            Top = 167
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Push/Pull Ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 10
          end
          object edtRLPinPReady: TEdit
            Left = 185
            Top = 167
            Width = 115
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
          object edtRLPinOffset: TEdit
            Left = 185
            Top = 226
            Width = 115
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
          object Panel88: TPanel
            Left = 24
            Top = 225
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Offset   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 13
          end
          object Panel92: TPanel
            Left = 24
            Top = 196
            Width = 155
            Height = 27
            Caption = 'Pin Push/Pull Avoid'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 14
          end
          object edtRLPinPAvoid: TEdit
            Left = 185
            Top = 196
            Width = 115
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 15
            Text = '0'
          end
        end
      end
    end
    object TabSheet4: TTabSheet
      Caption = 'Rear right'
      ImageIndex = 3
      object GroupBox9: TGroupBox
        Left = 5
        Top = 20
        Width = 500
        Height = 510
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -16
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        object GroupBox10: TGroupBox
          Left = 19
          Top = 16
          Width = 462
          Height = 185
          Caption = ' Camera'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Arial'
          Font.Style = []
          ParentFont = False
          TabOrder = 0
          object btnRRCmrReadySet: TSpeedButton
            Left = 303
            Top = 41
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRCmrReadySetClick
          end
          object btnRRCmrFocusMoveSet: TSpeedButton
            Left = 303
            Top = 68
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRCmrFocusMoveSetClick
          end
          object btnRRCmrReadyMove: TSpeedButton
            Left = 365
            Top = 41
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRCmrReadyMoveClick
          end
          object btnRRCmFocusrMoveMove: TSpeedButton
            Left = 365
            Top = 68
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRCmFocusrMoveMoveClick
          end
          object pnlRRCReady: TPanel
            Left = 24
            Top = 39
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Camera focus ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object pnlRRCMove: TPanel
            Left = 24
            Top = 67
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Camera focus move   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 1
          end
          object edtRRCmrReady: TEdit
            Left = 185
            Top = 41
            Width = 115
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
          object edtRRCmrFocusMove: TEdit
            Left = 185
            Top = 70
            Width = 115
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
          object edtRRIlluminatorValue: TEdit
            Left = 185
            Top = 140
            Width = 115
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
          object Panel79: TPanel
            Left = 24
            Top = 139
            Width = 155
            Height = 27
            Caption = 'Illuminator Value'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 5
          end
          object edtRRFocusStep: TEdit
            Left = 185
            Top = 96
            Width = 115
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
          object Panel85: TPanel
            Left = 24
            Top = 95
            Width = 155
            Height = 27
            Caption = 'Camera focus step'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Arial'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 7
          end
        end
        object GroupBox11: TGroupBox
          Left = 19
          Top = 207
          Width = 462
          Height = 290
          Caption = ' Probe Card'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -16
          Font.Name = 'Arial'
          Font.Style = []
          ParentFont = False
          TabOrder = 1
          object btnRRPinReadySet: TSpeedButton
            Left = 303
            Top = 29
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinReadySetClick
          end
          object btnRRPinReadyMove: TSpeedButton
            Left = 365
            Top = 29
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinReadyMoveClick
          end
          object btnRRPinCReadyMove: TSpeedButton
            Left = 365
            Top = 85
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinCReadyMoveClick
          end
          object btnRRPinCReadySet: TSpeedButton
            Left = 303
            Top = 85
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinCReadySetClick
          end
          object btnRRPinSeparateSet: TSpeedButton
            Left = 303
            Top = 57
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinSeparateSetClick
          end
          object btnRRPinSeparateMove: TSpeedButton
            Left = 365
            Top = 57
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinSeparateMoveClick
          end
          object btnRRPinPReady: TSpeedButton
            Left = 303
            Top = 167
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinPReadyClick
          end
          object btnRRPinPReadyMove: TSpeedButton
            Left = 365
            Top = 168
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinPReadyMoveClick
          end
          object sbtn_RRPRB_PLimitSet: TSpeedButton
            Left = 303
            Top = 137
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = sbtn_RRPRB_PLimitSetClick
          end
          object btnRRPinPAvoid: TSpeedButton
            Left = 303
            Top = 201
            Width = 60
            Height = 24
            Caption = 'Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinPAvoidClick
          end
          object btnRRPinPAvoidMove: TSpeedButton
            Left = 365
            Top = 201
            Width = 60
            Height = 24
            Caption = 'Move'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = btnRRPinPAvoidMoveClick
          end
          object sbtnRRPinPosSet: TSpeedButton
            Left = 24
            Top = 111
            Width = 401
            Height = 24
            Caption = 'Pin Position Set'
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -15
            Font.Name = 'Tahoma'
            Font.Style = []
            ParentFont = False
            OnClick = sbtnRRPinPosSetClick
          end
          object pnlRRPinReady: TPanel
            Left = 24
            Top = 29
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 0
          end
          object pnlRRPinCReady: TPanel
            Left = 24
            Top = 85
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin contact ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 1
          end
          object pnlRRPinSeparate: TPanel
            Left = 24
            Top = 57
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin separate   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 2
          end
          object pnlRRPinSubSite: TPanel
            Left = 24
            Top = 259
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin subsite   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 3
            Visible = False
          end
          object edtRRPinSubSite: TEdit
            Left = 185
            Top = 259
            Width = 115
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
            Visible = False
          end
          object edtRRPinSeparate: TEdit
            Left = 185
            Top = 57
            Width = 115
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
          object edtRRPinCReady: TEdit
            Left = 185
            Top = 85
            Width = 115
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
          object edtRRPinReady: TEdit
            Left = 185
            Top = 29
            Width = 115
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
          object pnlRRPinPReady: TPanel
            Left = 24
            Top = 168
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Push/Pull Ready   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 8
          end
          object edtRRPinPReady: TEdit
            Left = 185
            Top = 168
            Width = 115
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
          object pnlRRPinOffset: TPanel
            Left = 24
            Top = 230
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Pin Offset   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 10
          end
          object edtRRPinOffset: TEdit
            Left = 185
            Top = 232
            Width = 115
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
          object Panel15: TPanel
            Left = 24
            Top = 137
            Width = 155
            Height = 27
            Alignment = taRightJustify
            Caption = 'Positive Limit   '
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 12
          end
          object edt_RRPRB_PLimit: TEdit
            Left = 185
            Top = 137
            Width = 115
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
          object Panel93: TPanel
            Left = 24
            Top = 199
            Width = 155
            Height = 27
            Caption = 'Pin Push/Pull Avoid'
            Color = clBlack
            Font.Charset = ANSI_CHARSET
            Font.Color = clYellow
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = [fsBold]
            ParentBackground = False
            ParentFont = False
            TabOrder = 14
          end
          object edtRRPinPAvoid: TEdit
            Left = 185
            Top = 199
            Width = 115
            Height = 24
            Font.Charset = DEFAULT_CHARSET
            Font.Color = clWindowText
            Font.Height = -13
            Font.Name = 'Tahoma'
            Font.Style = []
            ImeName = 'Microsoft IME 2003'
            ParentFont = False
            TabOrder = 15
            Text = '0'
          end
        end
      end
    end
    object TabSheet5: TTabSheet
      Caption = 'Stage'
      ImageIndex = 4
      object btnStageAngle0Set: TSpeedButton
        Left = 404
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngle0SetClick
      end
      object btnStageAngle0Move: TSpeedButton
        Left = 486
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngle0MoveClick
      end
      object btnStageAngle90Set: TSpeedButton
        Left = 404
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngle90SetClick
      end
      object btnStageAngle90Move: TSpeedButton
        Left = 486
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngle90MoveClick
      end
      object btnStageAngle180Set: TSpeedButton
        Left = 404
        Top = 80
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngle180SetClick
      end
      object btnStageAngle180Move: TSpeedButton
        Left = 486
        Top = 80
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngle180MoveClick
      end
      object btnStageAngle270Set: TSpeedButton
        Left = 404
        Top = 107
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngle270SetClick
      end
      object btnStageAngle270Move: TSpeedButton
        Left = 486
        Top = 107
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngle270MoveClick
      end
      object btnStageAngleLoadingSet: TSpeedButton
        Left = 404
        Top = 135
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngleLoadingSetClick
      end
      object btnStageAngleLoadingMove: TSpeedButton
        Left = 486
        Top = 135
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnStageAngleLoadingMoveClick
      end
      object edtStageAngle0: TEdit
        Left = 208
        Top = 24
        Width = 190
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
      object edtStageAngle90: TEdit
        Left = 208
        Top = 51
        Width = 190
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
      object Panel30: TPanel
        Left = 11
        Top = 23
        Width = 194
        Height = 27
        Caption = 'Angle 0'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 2
      end
      object Panel31: TPanel
        Left = 11
        Top = 51
        Width = 194
        Height = 27
        Caption = 'Angle 90'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 3
      end
      object Panel32: TPanel
        Left = 11
        Top = 107
        Width = 194
        Height = 27
        Caption = 'Angle -90'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 4
      end
      object Panel33: TPanel
        Left = 11
        Top = 79
        Width = 194
        Height = 27
        Caption = 'Angle 180'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 5
      end
      object edtStageAngle180: TEdit
        Left = 208
        Top = 80
        Width = 190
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
      object edtStageAngle270: TEdit
        Left = 208
        Top = 107
        Width = 190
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
      object Panel34: TPanel
        Left = 11
        Top = 135
        Width = 194
        Height = 27
        Caption = 'Angle Load/Unload'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 8
      end
      object edtStageAngleLoad: TEdit
        Left = 208
        Top = 135
        Width = 190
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
      object Panel132: TPanel
        Left = 11
        Top = 164
        Width = 194
        Height = 27
        Caption = 'Align Offset'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 10
      end
      object edtAlignOffset: TEdit
        Left = 208
        Top = 164
        Width = 190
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
    object TabSheet6: TTabSheet
      Caption = 'Theta'
      ImageIndex = 5
      object sbtnSetTheta0: TSpeedButton
        Left = 404
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnSetTheta0Click
      end
      object sbtnMoveTheta0: TSpeedButton
        Left = 486
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnMoveTheta0Click
      end
      object sbtnSetTheta90: TSpeedButton
        Left = 404
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnSetTheta90Click
      end
      object sbtnMoveTheta90: TSpeedButton
        Left = 486
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnMoveTheta90Click
      end
      object sbtnSetTheta180: TSpeedButton
        Left = 404
        Top = 80
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnSetTheta180Click
      end
      object sbtnMoveTheta180: TSpeedButton
        Left = 486
        Top = 80
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnMoveTheta180Click
      end
      object sbtnSetTheta270: TSpeedButton
        Left = 404
        Top = 107
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnSetTheta270Click
      end
      object sbtnMoveTheta270: TSpeedButton
        Left = 486
        Top = 107
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnMoveTheta270Click
      end
      object sbtnSetThetaLU: TSpeedButton
        Left = 404
        Top = 135
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnSetThetaLUClick
      end
      object sbtnMoveThetaLU: TSpeedButton
        Left = 486
        Top = 135
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnMoveThetaLUClick
      end
      object edtTheta0: TEdit
        Left = 208
        Top = 24
        Width = 190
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
      object edtTheta90: TEdit
        Left = 208
        Top = 51
        Width = 190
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
      object Panel35: TPanel
        Left = 11
        Top = 23
        Width = 194
        Height = 27
        Caption = 'Theta 0'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 2
      end
      object Panel36: TPanel
        Left = 11
        Top = 51
        Width = 194
        Height = 27
        Caption = 'Theta 90'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 3
      end
      object Panel37: TPanel
        Left = 11
        Top = 107
        Width = 194
        Height = 27
        Caption = 'Theta -90'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 4
      end
      object Panel38: TPanel
        Left = 11
        Top = 79
        Width = 194
        Height = 27
        Caption = 'Theta 180'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 5
      end
      object edtTheta180: TEdit
        Left = 208
        Top = 80
        Width = 190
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
      object edtTheta270: TEdit
        Left = 208
        Top = 107
        Width = 190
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
      object Panel39: TPanel
        Left = 11
        Top = 135
        Width = 194
        Height = 27
        Caption = 'Theta Load/Unload'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 8
      end
      object edtThetaLoad: TEdit
        Left = 208
        Top = 135
        Width = 190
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
      object edtThetaValue0: TEdit
        Left = 208
        Top = 169
        Width = 190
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
      object edtThetaValue90: TEdit
        Left = 208
        Top = 196
        Width = 190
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
      object Panel54: TPanel
        Left = 11
        Top = 168
        Width = 194
        Height = 27
        Caption = 'Align Value 0'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 12
      end
      object Panel55: TPanel
        Left = 11
        Top = 196
        Width = 194
        Height = 27
        Caption = 'Align Value 90'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 13
      end
      object Panel56: TPanel
        Left = 11
        Top = 252
        Width = 194
        Height = 27
        Caption = 'Align Value -90'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 14
      end
      object Panel57: TPanel
        Left = 11
        Top = 224
        Width = 194
        Height = 27
        Caption = 'Align Value 180'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 15
      end
      object edtThetaValue180: TEdit
        Left = 208
        Top = 225
        Width = 190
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
      object edtThetaValue270: TEdit
        Left = 208
        Top = 252
        Width = 190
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
    end
    object TabSheet7: TTabSheet
      Caption = 'VCR'
      ImageIndex = 6
      TabVisible = False
      object btnGlassIDSet: TSpeedButton
        Left = 491
        Top = 24
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnGlassIDSetClick
      end
      object btnGlassIDMove: TSpeedButton
        Left = 578
        Top = 24
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnGlassIDMoveClick
      end
      object sbtnVCRRead: TSpeedButton
        Left = 220
        Top = 188
        Width = 100
        Height = 56
        Caption = 'VCR Read'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnVCRReadClick
      end
      object btnVCRIOOn: TSpeedButton
        Left = 8
        Top = 188
        Width = 100
        Height = 57
        Caption = 'VCR IO On'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnVCRIOOnClick
      end
      object btnVCRIOOff: TSpeedButton
        Left = 114
        Top = 188
        Width = 100
        Height = 57
        Caption = 'VCR IO Off'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnVCRIOOffClick
      end
      object sbtnVCRIndexSet: TSpeedButton
        Left = 490
        Top = 86
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnVCRIndexSetClick
      end
      object sbtnVCRIndexMove: TSpeedButton
        Left = 577
        Top = 86
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnVCRIndexMoveClick
      end
      object sbtnVCRThetaSet: TSpeedButton
        Left = 490
        Top = 113
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnVCRThetaSetClick
      end
      object sbtnVCRThetaMove: TSpeedButton
        Left = 577
        Top = 113
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnVCRThetaMoveClick
      end
      object sbtnVCRRun: TSpeedButton
        Left = 326
        Top = 188
        Width = 100
        Height = 56
        Caption = 'VCR Run'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnVCRRunClick
      end
      object btnVCRZSet: TSpeedButton
        Left = 490
        Top = 53
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnVCRZSetClick
      end
      object btcVCRZMove: TSpeedButton
        Left = 577
        Top = 53
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btcVCRZMoveClick
      end
      object edtVCRX: TEdit
        Left = 208
        Top = 24
        Width = 137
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
      object Panel40: TPanel
        Left = 8
        Top = 22
        Width = 194
        Height = 27
        Caption = 'X,Y Position'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 1
      end
      object Panel41: TPanel
        Left = 8
        Top = 139
        Width = 194
        Height = 27
        Caption = 'Retry'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 2
      end
      object edtVCRY: TEdit
        Left = 348
        Top = 24
        Width = 137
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
      object rgVCROption: TRadioGroup
        Left = 2
        Top = 271
        Width = 166
        Height = 185
        Caption = 'VCR Enable Option'
        Items.Strings = (
          'ENABLE  = VCR On'
          'DISABLE = VCR Off')
        TabOrder = 4
      end
      object Panel76: TPanel
        Left = 8
        Top = 83
        Width = 194
        Height = 27
        Caption = 'Index Position'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 5
      end
      object edtVCRIndex: TEdit
        Left = 208
        Top = 85
        Width = 137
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
      object Panel77: TPanel
        Left = 8
        Top = 111
        Width = 194
        Height = 27
        Caption = 'Theta Position'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 7
      end
      object edtVCRTheta: TEdit
        Left = 208
        Top = 113
        Width = 137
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
      object edtVCRRetry: TEdit
        Left = 208
        Top = 141
        Width = 137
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
      object Panel2: TPanel
        Left = 8
        Top = 50
        Width = 194
        Height = 27
        Caption = 'Z Position'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 10
      end
      object edtVCRZ: TEdit
        Left = 208
        Top = 52
        Width = 137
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
      object rgrpVCRReadFailOption: TRadioGroup
        Left = 194
        Top = 271
        Width = 166
        Height = 185
        Caption = 'VCR Read Fail Option'
        Items.Strings = (
          'Key-In Mode'
          'Skip Mode')
        TabOrder = 12
      end
    end
    object tbLiftPin: TTabSheet
      Caption = 'Lift Pin'
      ImageIndex = 13
      object btnLiftDownSet: TSpeedButton
        Left = 404
        Top = 135
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnLiftDownSetClick
      end
      object btnLiftDownMove: TSpeedButton
        Left = 486
        Top = 135
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnLiftDownMoveClick
      end
      object btnLiftUpMove: TSpeedButton
        Left = 486
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnLiftUpMoveClick
      end
      object btnLiftUpSet: TSpeedButton
        Left = 404
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnLiftUpSetClick
      end
      object btnLiftMid1Set: TSpeedButton
        Left = 404
        Top = 108
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnLiftMid1SetClick
      end
      object btnLiftMid1Move: TSpeedButton
        Left = 486
        Top = 108
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnLiftMid1MoveClick
      end
      object btnLiftMid2Set: TSpeedButton
        Left = 404
        Top = 80
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnLiftMid2SetClick
      end
      object btnLiftMid2Move: TSpeedButton
        Left = 486
        Top = 80
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnLiftMid2MoveClick
      end
      object Panel104: TPanel
        Left = 11
        Top = 135
        Width = 194
        Height = 27
        Caption = 'Down'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object Panel105: TPanel
        Left = 11
        Top = 51
        Width = 194
        Height = 27
        Caption = 'Up'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 1
      end
      object Panel106: TPanel
        Left = 11
        Top = 107
        Width = 194
        Height = 27
        Caption = 'Middle1'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 2
      end
      object edtLiftMidPos1: TEdit
        Left = 208
        Top = 108
        Width = 190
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
      object edtLiftUpPos: TEdit
        Left = 208
        Top = 51
        Width = 190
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
      object edtLiftDownPos: TEdit
        Left = 208
        Top = 136
        Width = 190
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
        Left = 11
        Top = 79
        Width = 194
        Height = 27
        Caption = 'Middle2'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 6
      end
      object edtLiftMidPos2: TEdit
        Left = 208
        Top = 80
        Width = 190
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
    end
    object TabSheet8: TTabSheet
      Caption = 'Linear'
      ImageIndex = 7
      object btnFLNegativeSet: TSpeedButton
        Left = 282
        Top = 23
        Width = 80
        Height = 25
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFLNegativeSetClick
      end
      object sbtnFLMoveN: TSpeedButton
        Left = 364
        Top = 23
        Width = 81
        Height = 25
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnFLMoveNClick
      end
      object btnFLPositiveSet: TSpeedButton
        Left = 282
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFLPositiveSetClick
      end
      object sbtnFLMoveP: TSpeedButton
        Left = 364
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnFLMovePClick
      end
      object btnFRNegativeSet: TSpeedButton
        Left = 282
        Top = 143
        Width = 81
        Height = 25
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFRNegativeSetClick
      end
      object sbtnFRMoveN: TSpeedButton
        Left = 364
        Top = 144
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnFRMoveNClick
      end
      object btnFRPositiveSet: TSpeedButton
        Left = 282
        Top = 171
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFRPositiveSetClick
      end
      object sbtnFRMoveP: TSpeedButton
        Left = 364
        Top = 171
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnFRMovePClick
      end
      object btnGantryOffset: TSpeedButton
        Left = 282
        Top = 322
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnGantryOffsetClick
      end
      object btnRGNegativeSet: TSpeedButton
        Left = 738
        Top = 199
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRGNegativeSetClick
      end
      object sbtnRGMoveN: TSpeedButton
        Left = 820
        Top = 199
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnRGMoveNClick
      end
      object btnRGPositiveSet: TSpeedButton
        Left = 738
        Top = 227
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRGPositiveSetClick
      end
      object sbtnRGMoveP: TSpeedButton
        Left = 820
        Top = 227
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnRGMovePClick
      end
      object btnFGPositiveSet: TSpeedButton
        Left = 282
        Top = 227
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFGPositiveSetClick
      end
      object btnFGNegativeSet: TSpeedButton
        Left = 282
        Top = 199
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFGNegativeSetClick
      end
      object btnRRPositiveSet: TSpeedButton
        Left = 738
        Top = 171
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRRPositiveSetClick
      end
      object btnRRNegativeSet: TSpeedButton
        Left = 738
        Top = 144
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRRNegativeSetClick
      end
      object btnRLPositiveSet: TSpeedButton
        Left = 738
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRLPositiveSetClick
      end
      object btnRLNegativeSet: TSpeedButton
        Left = 738
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRLNegativeSetClick
      end
      object sbtnRLMoveN: TSpeedButton
        Left = 820
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnRLMoveNClick
      end
      object sbtnRLMoveP: TSpeedButton
        Left = 820
        Top = 51
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnRLMovePClick
      end
      object sbtnRRMoveN: TSpeedButton
        Left = 820
        Top = 144
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnRRMoveNClick
      end
      object sbtnRRMoveP: TSpeedButton
        Left = 820
        Top = 171
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnRRMovePClick
      end
      object sbtnFGMoveN: TSpeedButton
        Left = 364
        Top = 199
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnFGMoveNClick
      end
      object sbtnFGMoveP: TSpeedButton
        Left = 364
        Top = 227
        Width = 81
        Height = 25
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnFGMovePClick
      end
      object btnFLFRCOffset: TSpeedButton
        Left = 282
        Top = 295
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFLFRCOffsetClick
      end
      object btnRLRROffset: TSpeedButton
        Left = 738
        Top = 295
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRLRROffsetClick
      end
      object Panel42: TPanel
        Left = 7
        Top = 23
        Width = 160
        Height = 27
        Caption = 'Front left negative'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object Panel43: TPanel
        Left = 7
        Top = 51
        Width = 160
        Height = 27
        Caption = 'Front left positive'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 1
      end
      object Panel44: TPanel
        Left = 7
        Top = 171
        Width = 160
        Height = 27
        Caption = 'Front right positive'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 2
      end
      object Panel45: TPanel
        Left = 7
        Top = 143
        Width = 160
        Height = 27
        Caption = 'Front right negative'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 3
      end
      object edtFLNegative: TEdit
        Left = 174
        Top = 24
        Width = 102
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
      object edtFLPositive: TEdit
        Left = 174
        Top = 51
        Width = 102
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
      object edtFRNegative: TEdit
        Left = 174
        Top = 144
        Width = 102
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
      object edtFRPositive: TEdit
        Left = 174
        Top = 171
        Width = 102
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
        Left = 6
        Top = 323
        Width = 160
        Height = 27
        Caption = 'Gantry-Gantry'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 8
      end
      object edtGantryOffset: TEdit
        Left = 174
        Top = 323
        Width = 102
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
      object Panel27: TPanel
        Left = 7
        Top = 199
        Width = 160
        Height = 27
        Caption = 'Front Gantry Negative'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 10
      end
      object Panel28: TPanel
        Left = 7
        Top = 227
        Width = 160
        Height = 27
        Caption = 'Front Gantry Positive'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 11
      end
      object Panel29: TPanel
        Left = 463
        Top = 199
        Width = 160
        Height = 27
        Caption = 'Rear Gantry Negative'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 12
      end
      object Panel53: TPanel
        Left = 463
        Top = 227
        Width = 160
        Height = 27
        Caption = 'Rear Gantry Positive'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 13
      end
      object edtRGNegative: TEdit
        Left = 630
        Top = 199
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 14
        Text = '0'
      end
      object edtRGPositive: TEdit
        Left = 630
        Top = 227
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 15
        Text = '0'
      end
      object Panel46: TPanel
        Left = 464
        Top = 23
        Width = 160
        Height = 27
        Caption = 'Rear left negative'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 16
      end
      object Panel48: TPanel
        Left = 463
        Top = 51
        Width = 160
        Height = 27
        Caption = 'Rear left positive'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 17
      end
      object Panel47: TPanel
        Left = 463
        Top = 143
        Width = 160
        Height = 27
        Caption = 'Rear right negative'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 18
      end
      object Panel23: TPanel
        Left = 463
        Top = 171
        Width = 160
        Height = 27
        Caption = 'Rear right positive'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 19
      end
      object edtRLNegative: TEdit
        Left = 630
        Top = 23
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 20
        Text = '0'
      end
      object edtRLPositive: TEdit
        Left = 630
        Top = 51
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 21
        Text = '0'
      end
      object edtRRNegative: TEdit
        Left = 630
        Top = 144
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 22
        Text = '0'
      end
      object edtRRPositive: TEdit
        Left = 630
        Top = 171
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 23
        Text = '0'
      end
      object edtFGNegative: TEdit
        Left = 174
        Top = 199
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 24
        Text = '0'
      end
      object edtFGPositive: TEdit
        Left = 174
        Top = 227
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 25
        Text = '0'
      end
      object Panel94: TPanel
        Left = 6
        Top = 295
        Width = 160
        Height = 27
        Caption = 'Front Left - Right'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 26
      end
      object edtFLFROffset: TEdit
        Left = 174
        Top = 295
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 27
        Text = '0'
      end
      object Panel89: TPanel
        Left = 463
        Top = 295
        Width = 160
        Height = 27
        Caption = 'Rear Left-Right'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 28
      end
      object edtRLRROffset: TEdit
        Left = 630
        Top = 295
        Width = 102
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 29
        Text = '0'
      end
    end
    object TabSheet13: TTabSheet
      Caption = 'Avoid'
      ImageIndex = 12
      object btnFLAvoidSet: TSpeedButton
        Left = 285
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFLAvoidSetClick
      end
      object sbtnAvoidFL: TSpeedButton
        Left = 367
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoidFLClick
      end
      object btnFRAvoidSet: TSpeedButton
        Left = 286
        Top = 84
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFRAvoidSetClick
      end
      object btnFGAvoidSet: TSpeedButton
        Left = 286
        Top = 112
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFGAvoidSetClick
      end
      object sbtnAvoidFR: TSpeedButton
        Left = 368
        Top = 84
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoidFRClick
      end
      object sbtnAvoidFG: TSpeedButton
        Left = 368
        Top = 112
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoidFGClick
      end
      object btnRLAvoidSet: TSpeedButton
        Left = 285
        Top = 143
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRLAvoidSetClick
      end
      object sbtnAvoidRL: TSpeedButton
        Left = 367
        Top = 143
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoidRLClick
      end
      object btnRRAvoidSet: TSpeedButton
        Left = 285
        Top = 203
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRRAvoidSetClick
      end
      object sbtnAvoidRR: TSpeedButton
        Left = 367
        Top = 203
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoidRRClick
      end
      object sbtnAvoidRG: TSpeedButton
        Left = 367
        Top = 231
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoidRGClick
      end
      object btnRGAvoidSet: TSpeedButton
        Left = 285
        Top = 231
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRGAvoidSetClick
      end
      object btnFLAvoidSet2: TSpeedButton
        Left = 749
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFLAvoidSet2Click
      end
      object btnFRAvoidSet2: TSpeedButton
        Left = 749
        Top = 85
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFRAvoidSet2Click
      end
      object btnFGAvoidSet2: TSpeedButton
        Left = 749
        Top = 113
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnFGAvoidSet2Click
      end
      object sbtnAvoid_LU_FG: TSpeedButton
        Left = 831
        Top = 113
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoid_LU_FGClick
      end
      object sbtnAvoid_LU_FR: TSpeedButton
        Left = 831
        Top = 85
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoid_LU_FRClick
      end
      object sbtnAvoid_LU_FL: TSpeedButton
        Left = 831
        Top = 23
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoid_LU_FLClick
      end
      object btnRLAvoidSet2: TSpeedButton
        Left = 749
        Top = 142
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRLAvoidSet2Click
      end
      object btnRRAvoidSet2: TSpeedButton
        Left = 749
        Top = 200
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRRAvoidSet2Click
      end
      object btnRGAvoidSet2: TSpeedButton
        Left = 749
        Top = 227
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnRGAvoidSet2Click
      end
      object sbtnAvoid_LU_RG: TSpeedButton
        Left = 831
        Top = 227
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoid_LU_RGClick
      end
      object sbtnAvoid_LU_RR: TSpeedButton
        Left = 831
        Top = 200
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoid_LU_RRClick
      end
      object sbtnAvoid_LU_RL: TSpeedButton
        Left = 831
        Top = 142
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnAvoid_LU_RLClick
      end
      object sbtnMoveToAvoidLU: TSpeedButton
        Left = 475
        Top = 335
        Width = 437
        Height = 65
        Caption = 'Move To Loading/Unloading Position'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clBlue
        Font.Height = -21
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentFont = False
        OnClick = sbtnMoveToAvoidLUClick
      end
      object SpeedButton3: TSpeedButton
        Left = -299
        Top = 424
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
      end
      object Panel96: TPanel
        Left = 11
        Top = 23
        Width = 170
        Height = 27
        Caption = 'Front left Avoid'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object edtFLAvoid: TEdit
        Left = 188
        Top = 24
        Width = 91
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
      object Panel98: TPanel
        Left = 12
        Top = 83
        Width = 170
        Height = 27
        Caption = 'Front Right Avoid'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 2
      end
      object Panel99: TPanel
        Left = 12
        Top = 112
        Width = 170
        Height = 27
        Caption = 'Front Gantry Avoid'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 3
      end
      object edtFRAvoid: TEdit
        Left = 189
        Top = 84
        Width = 91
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
      object edtFGAvoid: TEdit
        Left = 189
        Top = 112
        Width = 91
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
      object Panel100: TPanel
        Left = 11
        Top = 143
        Width = 170
        Height = 27
        Caption = 'Rear left Avoid'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 6
      end
      object Panel102: TPanel
        Left = 12
        Top = 199
        Width = 170
        Height = 27
        Caption = 'Rear Right Avoid'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 7
      end
      object Panel103: TPanel
        Left = 12
        Top = 228
        Width = 170
        Height = 27
        Caption = 'Rear Gantry Avoid'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 8
      end
      object edtRGAvoid: TEdit
        Left = 188
        Top = 231
        Width = 91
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
      object edtRRAvoid: TEdit
        Left = 188
        Top = 203
        Width = 91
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
      object edtRLAvoid: TEdit
        Left = 188
        Top = 144
        Width = 91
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
      object Panel110: TPanel
        Left = 475
        Top = 23
        Width = 170
        Height = 27
        Caption = 'Front left Avoid - L/U'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 12
      end
      object Panel112: TPanel
        Left = 475
        Top = 84
        Width = 170
        Height = 27
        Caption = 'Front Right Avoid - L/U'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 13
      end
      object Panel113: TPanel
        Left = 475
        Top = 113
        Width = 170
        Height = 27
        Caption = 'Front Gantry Avoid - L/U'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 14
      end
      object edtFGAvoid2: TEdit
        Left = 652
        Top = 113
        Width = 91
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 15
        Text = '0'
      end
      object edtFRAvoid2: TEdit
        Left = 652
        Top = 85
        Width = 91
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
      object edtFLAvoid2: TEdit
        Left = 652
        Top = 24
        Width = 91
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
      object Panel114: TPanel
        Left = 475
        Top = 142
        Width = 170
        Height = 27
        Caption = 'Rear left Avoid - L/U'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 18
      end
      object Panel116: TPanel
        Left = 475
        Top = 199
        Width = 170
        Height = 27
        Caption = 'Rear Right Avoid - L/U'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 19
      end
      object Panel117: TPanel
        Left = 475
        Top = 228
        Width = 170
        Height = 27
        Caption = 'Rear Gantry Avoid - L/U'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 20
      end
      object edtRGAvoid2: TEdit
        Left = 652
        Top = 227
        Width = 91
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 21
        Text = '0'
      end
      object edtRRAvoid2: TEdit
        Left = 652
        Top = 200
        Width = 91
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 22
        Text = '0'
      end
      object edtRLAvoid2: TEdit
        Left = 652
        Top = 143
        Width = 91
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 23
        Text = '0'
      end
    end
    object tabBL: TTabSheet
      Caption = 'BacK Light'
      ImageIndex = 12
      object btnBLPPosSet: TSpeedButton
        Left = 499
        Top = 32
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLPPosSetClick
      end
      object btnBLPPosMove: TSpeedButton
        Left = 586
        Top = 32
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLPPosMoveClick
      end
      object btnBLSPosSet_L: TSpeedButton
        Left = 499
        Top = 121
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLSPosSet_LClick
      end
      object btnBLSPosMove_L: TSpeedButton
        Left = 586
        Top = 121
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLSPosMove_LClick
      end
      object btnBLZPosSet: TSpeedButton
        Left = 498
        Top = 277
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLZPosSetClick
      end
      object btnBLZPosMove: TSpeedButton
        Left = 585
        Top = 277
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLZPosMoveClick
      end
      object btnBLThetaSet: TSpeedButton
        Left = 499
        Top = 340
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLThetaSetClick
      end
      object btnBLIndexSet: TSpeedButton
        Left = 498
        Top = 310
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLIndexSetClick
      end
      object btnBLIndexMove: TSpeedButton
        Left = 585
        Top = 310
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLIndexMoveClick
      end
      object btnBLThetaMove: TSpeedButton
        Left = 585
        Top = 340
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLThetaMoveClick
      end
      object sbtnD3298FZPosSet: TSpeedButton
        Left = 498
        Top = 373
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnD3298FZPosSetClick
      end
      object sbtnD3298FZPosMove: TSpeedButton
        Left = 585
        Top = 373
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnD3298FZPosMoveClick
      end
      object btnBLSPosSet_R: TSpeedButton
        Left = 499
        Top = 151
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLSPosSet_RClick
      end
      object btnBLSPosMove_R: TSpeedButton
        Left = 586
        Top = 151
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLSPosMove_RClick
      end
      object btnBLPPosSet_R: TSpeedButton
        Left = 499
        Top = 62
        Width = 81
        Height = 24
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLPPosSet_RClick
      end
      object btnBLPPosMove_R: TSpeedButton
        Left = 586
        Top = 62
        Width = 81
        Height = 24
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = btnBLPPosMove_RClick
      end
      object Panel3: TPanel
        Left = 16
        Top = 30
        Width = 194
        Height = 27
        Caption = 'Probe X,Y Position - Left'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object edtBLPPosX: TEdit
        Left = 216
        Top = 32
        Width = 137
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
      object edtBLPPosY: TEdit
        Left = 356
        Top = 32
        Width = 137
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
        Left = 16
        Top = 119
        Width = 194
        Height = 27
        Caption = 'Sensor X,Y Position - Left'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 3
      end
      object edtBLSPosX_L: TEdit
        Left = 216
        Top = 121
        Width = 137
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
      object edtBLSPosY_L: TEdit
        Left = 356
        Top = 121
        Width = 137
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
      object Panel5: TPanel
        Left = 16
        Top = 198
        Width = 194
        Height = 27
        Caption = 'X,Y Offset - Left'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 6
      end
      object edtBLOffsetX_L: TEdit
        Left = 216
        Top = 200
        Width = 137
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
      object edtBLOffsetY_L: TEdit
        Left = 356
        Top = 200
        Width = 137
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
      object Panel8: TPanel
        Left = 16
        Top = 274
        Width = 194
        Height = 27
        Caption = 'Z Position'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 9
      end
      object edtBLZPos: TEdit
        Left = 216
        Top = 276
        Width = 137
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
      object Panel9: TPanel
        Left = 16
        Top = 339
        Width = 194
        Height = 27
        Caption = 'Theta Position'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 11
      end
      object Panel10: TPanel
        Left = 16
        Top = 307
        Width = 194
        Height = 27
        Caption = 'Index Position'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 12
      end
      object edtBLIndex: TEdit
        Left = 216
        Top = 309
        Width = 137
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
      object edtBLTheta: TEdit
        Left = 216
        Top = 341
        Width = 137
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 14
        Text = '0'
      end
      object Panel6: TPanel
        Left = 16
        Top = 370
        Width = 194
        Height = 27
        Caption = 'D3298F Z Position'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 15
      end
      object edtD3298FZPos: TEdit
        Left = 216
        Top = 372
        Width = 137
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
      object btnBLOffsetMove: TButton
        Left = 585
        Top = 200
        Width = 81
        Height = 25
        Caption = 'Move'
        TabOrder = 17
        OnClick = btnBLOffsetMoveClick
      end
      object Panel86: TPanel
        Left = 16
        Top = 149
        Width = 194
        Height = 27
        Caption = 'Sensor X,Y Position - Right'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 18
      end
      object edtBLSPosX_R: TEdit
        Left = 216
        Top = 151
        Width = 137
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 19
        Text = '0'
      end
      object edtBLSPosY_R: TEdit
        Left = 356
        Top = 151
        Width = 137
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 20
        Text = '0'
      end
      object Panel87: TPanel
        Left = 16
        Top = 229
        Width = 194
        Height = 27
        Caption = 'X,Y Offset - Right'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 21
      end
      object edtBLOffsetX_R: TEdit
        Left = 216
        Top = 231
        Width = 137
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 22
        Text = '0'
      end
      object edtBLOffsetY_R: TEdit
        Left = 356
        Top = 231
        Width = 137
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 23
        Text = '0'
      end
      object Button1: TButton
        Left = 585
        Top = 231
        Width = 81
        Height = 25
        Caption = 'Move'
        TabOrder = 24
        OnClick = Button1Click
      end
      object Panel58: TPanel
        Left = 16
        Top = 59
        Width = 194
        Height = 27
        Caption = 'Probe X,Y Position - Right'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 25
      end
      object edtBLPPosX_R: TEdit
        Left = 216
        Top = 62
        Width = 137
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 26
        Text = '0'
      end
      object edtBLPPosY_R: TEdit
        Left = 356
        Top = 62
        Width = 137
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 27
        Text = '0'
      end
    end
    object tabPMPosition: TTabSheet
      Caption = 'PM Position'
      ImageIndex = 12
      object sbtnPMPosSet: TSpeedButton
        Left = 507
        Top = 40
        Width = 81
        Height = 121
        Caption = 'Set'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnPMPosSetClick
      end
      object sbtnPMPosMove: TSpeedButton
        Left = 594
        Top = 40
        Width = 81
        Height = 121
        Caption = 'Move'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -15
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        OnClick = sbtnPMPosMoveClick
      end
      object Panel18: TPanel
        Left = 24
        Top = 38
        Width = 194
        Height = 27
        Caption = 'Front Left Head (FL)'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 0
      end
      object edt_PMPosFLX: TEdit
        Left = 224
        Top = 40
        Width = 137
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
      object edt_PMPosFrontY: TEdit
        Left = 364
        Top = 40
        Width = 137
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
      object Panel19: TPanel
        Left = 24
        Top = 70
        Width = 194
        Height = 27
        Caption = 'Front Right Head (FR)'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 3
      end
      object edt_PMPosFRX: TEdit
        Left = 224
        Top = 72
        Width = 137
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
      object Panel20: TPanel
        Left = 24
        Top = 103
        Width = 194
        Height = 27
        Caption = 'Rear Left Head (RL)'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 5
      end
      object edt_PMPosRLX: TEdit
        Left = 224
        Top = 105
        Width = 137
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
      object Panel21: TPanel
        Left = 24
        Top = 135
        Width = 194
        Height = 27
        Caption = 'Rear Right Head (RR)'
        Color = clBlack
        Font.Charset = ANSI_CHARSET
        Font.Color = clYellow
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 7
      end
      object edt_PMPosRRX: TEdit
        Left = 224
        Top = 137
        Width = 137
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
      object edt_PMPosRearY: TEdit
        Left = 364
        Top = 105
        Width = 137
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
    object TabSheet11: TTabSheet
      Caption = 'ETC'
      ImageIndex = 13
      object PageControl1: TPageControl
        Left = 3
        Top = 3
        Width = 928
        Height = 596
        ActivePage = TabSheet10
        TabOrder = 0
        object TabSheet9: TTabSheet
          Caption = 'OPTION 1'
          object GroupBox12: TGroupBox
            Left = 7
            Top = 8
            Width = 476
            Height = 225
            TabOrder = 0
            object Panel11: TPanel
              Left = 32
              Top = 22
              Width = 233
              Height = 27
              Caption = 'Air Blow Enabled(Contact)'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 0
            end
            object GroupBox13: TGroupBox
              Left = 275
              Top = 22
              Width = 185
              Height = 27
              TabOrder = 1
              object chkContactAirBlow: TCheckBox
                Left = 24
                Top = 7
                Width = 65
                Height = 17
                Caption = 'Enabled'
                TabOrder = 0
              end
            end
            object pnlAlignCompensation: TPanel
              Left = 32
              Top = 150
              Width = 233
              Height = 27
              Caption = 'Align Compensation Enabled'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 2
            end
            object GroupBox18: TGroupBox
              Left = 275
              Top = 150
              Width = 185
              Height = 27
              TabOrder = 3
              object chkAlignCompensation: TCheckBox
                Left = 24
                Top = 7
                Width = 73
                Height = 17
                Caption = 'Enabled'
                TabOrder = 0
              end
            end
            object rgrpGlassAlignType: TRadioGroup
              Left = 32
              Top = 55
              Width = 428
              Height = 85
              Caption = 'Glass Align Type'
              Columns = 2
              Font.Charset = DEFAULT_CHARSET
              Font.Color = clWindowText
              Font.Height = -13
              Font.Name = 'Tahoma'
              Font.Style = [fsBold]
              ItemIndex = 0
              Items.Strings = (
                'Two Head Align'
                'One Head Align')
              ParentFont = False
              TabOrder = 4
            end
          end
          object GroupBox16: TGroupBox
            Left = 488
            Top = 8
            Width = 426
            Height = 140
            TabOrder = 1
            object Panel67: TPanel
              Left = 7
              Top = 4
              Width = 233
              Height = 27
              Caption = 'Glass crack check Enabled'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 0
            end
            object GroupBox17: TGroupBox
              Left = 37
              Top = 37
              Width = 350
              Height = 93
              TabOrder = 1
              object cboxGlassCheck5: TCheckBox
                Left = 103
                Top = 27
                Width = 76
                Height = 17
                Caption = 'Crack 5'
                TabOrder = 0
              end
              object cboxGlassCheck2: TCheckBox
                Left = 9
                Top = 73
                Width = 76
                Height = 17
                Caption = 'Crack 2'
                TabOrder = 1
              end
              object cboxGlassCheck3: TCheckBox
                Left = 9
                Top = 3
                Width = 76
                Height = 17
                Caption = 'Crack 3'
                TabOrder = 2
              end
              object cboxGlassCheck4: TCheckBox
                Left = 263
                Top = 3
                Width = 76
                Height = 17
                Caption = 'Crack 4'
                TabOrder = 3
              end
              object cboxGlassCheck1: TCheckBox
                Left = 263
                Top = 72
                Width = 76
                Height = 17
                Caption = 'Crack 1'
                TabOrder = 4
              end
              object cboxGlassCheck6: TCheckBox
                Left = 103
                Top = 49
                Width = 76
                Height = 17
                Caption = 'Crack 6'
                TabOrder = 5
              end
              object cboxGlassCheck9: TCheckBox
                Left = 91
                Top = 64
                Width = 76
                Height = 17
                Caption = 'Lift Pin 9'
                TabOrder = 6
              end
              object cboxGlassCheck7: TCheckBox
                Left = 167
                Top = 27
                Width = 76
                Height = 17
                Caption = 'Crack 7'
                TabOrder = 7
              end
              object cboxGlassCheck8: TCheckBox
                Left = 167
                Top = 49
                Width = 76
                Height = 17
                Caption = 'Crack 8'
                TabOrder = 8
              end
              object cboxGlassCheck10: TCheckBox
                Left = 181
                Top = 64
                Width = 76
                Height = 17
                Caption = 'Lift Pin 10'
                TabOrder = 9
              end
              object cboxGlassCheck11: TCheckBox
                Left = 91
                Top = 9
                Width = 76
                Height = 17
                Caption = 'Lift Pin 11'
                TabOrder = 10
              end
              object cboxGlassCheck12: TCheckBox
                Left = 181
                Top = 9
                Width = 76
                Height = 17
                Caption = 'Lift Pin 12'
                TabOrder = 11
              end
            end
            object chkAfterLiftDownCheck: TCheckBox
              Left = 249
              Top = 9
              Width = 120
              Height = 17
              Caption = 'Lift Down Check'
              TabOrder = 2
            end
          end
          object GroupBox14: TGroupBox
            Left = 4
            Top = 243
            Width = 910
            Height = 316
            Caption = 'Function '
            TabOrder = 2
            object Panel16: TPanel
              Left = 32
              Top = 22
              Width = 150
              Height = 27
              Caption = 'FTP Used'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 0
            end
            object GroupBox15: TGroupBox
              Left = 188
              Top = 22
              Width = 90
              Height = 27
              TabOrder = 1
              object cboxFTPUsed: TCheckBox
                Left = 7
                Top = 4
                Width = 58
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object Panel17: TPanel
              Left = 32
              Top = 55
              Width = 150
              Height = 27
              Caption = 'Pin Adjust  Used'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 2
            end
            object GroupBox19: TGroupBox
              Left = 188
              Top = 55
              Width = 90
              Height = 27
              TabOrder = 3
              object cboxPinAdjustUsed: TCheckBox
                Left = 7
                Top = 5
                Width = 50
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object Panel22: TPanel
              Left = 32
              Top = 104
              Width = 150
              Height = 27
              Caption = 'VIS Alarm Skip'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 4
            end
            object Panel24: TPanel
              Left = 32
              Top = 137
              Width = 150
              Height = 27
              Caption = 'VAC Alarm Skip'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 5
            end
            object Panel49: TPanel
              Left = 32
              Top = 170
              Width = 150
              Height = 27
              Caption = 'CDA Alarm Skip'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 6
            end
            object GroupBox22: TGroupBox
              Left = 188
              Top = 170
              Width = 90
              Height = 27
              TabOrder = 7
              object cboxCDAAlarmSkip: TCheckBox
                Left = 7
                Top = 5
                Width = 50
                Height = 17
                Caption = 'Skip'
                TabOrder = 0
              end
            end
            object GroupBox21: TGroupBox
              Left = 188
              Top = 137
              Width = 90
              Height = 27
              TabOrder = 8
              object cboxVACAlarmSkip: TCheckBox
                Left = 7
                Top = 5
                Width = 50
                Height = 17
                Caption = 'Skip'
                TabOrder = 0
              end
            end
            object GroupBox20: TGroupBox
              Left = 188
              Top = 104
              Width = 90
              Height = 27
              TabOrder = 9
              object cboxVISAlarmSkip: TCheckBox
                Left = 7
                Top = 5
                Width = 50
                Height = 17
                Caption = 'Skip'
                TabOrder = 0
              end
            end
            object Panel50: TPanel
              Left = 32
              Top = 203
              Width = 150
              Height = 27
              Caption = 'IONIZER Alarm Skip'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 10
            end
            object GroupBox23: TGroupBox
              Left = 188
              Top = 203
              Width = 90
              Height = 27
              TabOrder = 11
              object cboxIONAlarmSkip: TCheckBox
                Left = 7
                Top = 5
                Width = 50
                Height = 17
                Caption = 'Skip'
                Checked = True
                State = cbChecked
                TabOrder = 0
              end
            end
            object Panel51: TPanel
              Left = 326
              Top = 22
              Width = 150
              Height = 27
              Caption = 'FTP Alarm Skip'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 12
            end
            object GroupBox24: TGroupBox
              Left = 482
              Top = 22
              Width = 117
              Height = 27
              TabOrder = 13
              object cboxFtpAlmSkip: TCheckBox
                Left = 19
                Top = 4
                Width = 62
                Height = 17
                Caption = 'Skip'
                TabOrder = 0
              end
            end
            object Panel52: TPanel
              Left = 326
              Top = 55
              Width = 150
              Height = 90
              Caption = 'Head Pin Air Blow'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 14
            end
            object GroupBox25: TGroupBox
              Left = 482
              Top = 55
              Width = 399
              Height = 98
              TabOrder = 15
              object Label1: TLabel
                Left = 102
                Top = 10
                Width = 77
                Height = 16
                Caption = 'Repeat Count'
                Layout = tlCenter
              end
              object Label2: TLabel
                Left = 102
                Top = 39
                Width = 67
                Height = 16
                Caption = 'Glass Count'
                Layout = tlCenter
              end
              object Label4: TLabel
                Left = 102
                Top = 68
                Width = 55
                Height = 16
                Caption = 'Run Time'
                Layout = tlCenter
              end
              object cboxHeadPinAirBlow: TCheckBox
                Left = 19
                Top = 18
                Width = 70
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
              object edHeadPinAirBlowRepCnt: TEdit
                Left = 195
                Top = 7
                Width = 62
                Height = 24
                Color = clMenu
                ImeName = 'Microsoft Office IME 2007'
                TabOrder = 1
              end
              object edHeadPinAirBlowGlsCnt: TEdit
                Left = 195
                Top = 36
                Width = 62
                Height = 24
                Color = clMenu
                ImeName = 'Microsoft Office IME 2007'
                TabOrder = 2
              end
              object btnHeadPinAirBlowOn: TButton
                Left = 280
                Top = 11
                Width = 97
                Height = 33
                Caption = 'AIR BLOW ON'
                TabOrder = 3
                OnClick = btnHeadPinAirBlowOnClick
              end
              object btnHeadPinAirBlowOff: TButton
                Left = 280
                Top = 50
                Width = 97
                Height = 34
                Caption = 'AIR BLOW OFF'
                TabOrder = 4
                OnClick = btnHeadPinAirBlowOffClick
              end
              object edtHeadPinBlowRunTime: TEdit
                Left = 195
                Top = 65
                Width = 62
                Height = 24
                Color = clMenu
                ImeName = 'Microsoft Office IME 2007'
                TabOrder = 5
              end
            end
            object Panel59: TPanel
              Left = 653
              Top = 286
              Width = 150
              Height = 27
              Caption = 'BL/TS Used'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 16
            end
            object GroupBox26: TGroupBox
              Left = 809
              Top = 286
              Width = 90
              Height = 27
              TabOrder = 17
              object cboxBLTSUsed: TCheckBox
                Left = 7
                Top = 4
                Width = 58
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object edtIonRunTime: TEdit
              Left = 188
              Top = 238
              Width = 90
              Height = 24
              ImeName = 'Microsoft IME 2010'
              TabOrder = 18
              Text = '1000'
            end
            object edtIonOverTime: TEdit
              Left = 188
              Top = 268
              Width = 90
              Height = 24
              ImeName = 'Microsoft IME 2010'
              TabOrder = 19
              Text = '1000'
            end
            object Panel68: TPanel
              Left = 32
              Top = 235
              Width = 150
              Height = 27
              Caption = 'Ionizer RunTime'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 20
            end
            object Panel60: TPanel
              Left = 32
              Top = 265
              Width = 150
              Height = 27
              Caption = 'Ionizer OverTime'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 21
            end
            object edtMeaRetryCount: TEdit
              Left = 809
              Top = 167
              Width = 90
              Height = 24
              ImeName = 'Microsoft IME 2010'
              TabOrder = 22
              Text = '0'
            end
            object Panel62: TPanel
              Left = 653
              Top = 165
              Width = 150
              Height = 27
              Caption = 'MEA Retry Count'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 23
            end
            object GroupBox28: TGroupBox
              Left = 482
              Top = 172
              Width = 90
              Height = 27
              TabOrder = 24
              object chkImgSaveG_Use: TCheckBox
                Left = 3
                Top = 7
                Width = 50
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object Panel63: TPanel
              Left = 326
              Top = 172
              Width = 150
              Height = 27
              Caption = 'IMG SAVE "G"'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 25
            end
            object Panel64: TPanel
              Left = 326
              Top = 198
              Width = 150
              Height = 27
              Caption = 'IMG SAVE "B"'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 26
            end
            object GroupBox29: TGroupBox
              Left = 482
              Top = 198
              Width = 90
              Height = 27
              TabOrder = 27
              object chkImgSaveB_Use: TCheckBox
                Left = 3
                Top = 7
                Width = 50
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object Panel65: TPanel
              Left = 326
              Top = 224
              Width = 150
              Height = 27
              Caption = 'IMG SAVE "C"'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 28
            end
            object GroupBox30: TGroupBox
              Left = 482
              Top = 224
              Width = 90
              Height = 27
              TabOrder = 29
              object chkImgSaveC_Use: TCheckBox
                Left = 3
                Top = 7
                Width = 50
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object Panel66: TPanel
              Left = 326
              Top = 250
              Width = 150
              Height = 27
              Caption = 'IMG SAVE "S"'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 30
            end
            object GroupBox31: TGroupBox
              Left = 482
              Top = 250
              Width = 90
              Height = 27
              TabOrder = 31
              object chkImgSaveS_Use: TCheckBox
                Left = 3
                Top = 7
                Width = 50
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object Panel72: TPanel
              Left = 326
              Top = 276
              Width = 150
              Height = 27
              Caption = 'IMG SAVE "P"'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 32
            end
            object GroupBox35: TGroupBox
              Left = 482
              Top = 276
              Width = 90
              Height = 27
              TabOrder = 33
              object chkImgSaveP_Use: TCheckBox
                Left = 3
                Top = 7
                Width = 50
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object Panel73: TPanel
              Left = 653
              Top = 198
              Width = 150
              Height = 27
              Caption = 'D-Coll Fail Alarm'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 34
            end
            object GroupBox36: TGroupBox
              Left = 809
              Top = 198
              Width = 90
              Height = 27
              TabOrder = 35
              object chkDCollFailHeavyAlarm: TCheckBox
                Left = 3
                Top = 7
                Width = 50
                Height = 17
                Caption = 'Heavy'
                TabOrder = 0
              end
            end
          end
          object GroupBox27: TGroupBox
            Left = 488
            Top = 154
            Width = 426
            Height = 79
            Caption = 'CONVERT OFFSET'
            TabOrder = 3
            object edtConvertOffsetX: TEdit
              Left = 103
              Top = 31
              Width = 90
              Height = 24
              ImeName = 'Microsoft IME 2010'
              TabOrder = 0
              Text = '0'
            end
            object pnlConvertOffsetX: TPanel
              Left = 19
              Top = 28
              Width = 78
              Height = 27
              Caption = 'X'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 1
            end
            object edtConvertOffsetY: TEdit
              Left = 311
              Top = 31
              Width = 90
              Height = 24
              ImeName = 'Microsoft IME 2010'
              TabOrder = 2
              Text = '0'
            end
            object Panel61: TPanel
              Left = 227
              Top = 28
              Width = 78
              Height = 27
              Caption = 'Y'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 3
            end
          end
        end
        object TabSheet10: TTabSheet
          Caption = 'OPTION 2'
          ImageIndex = 1
          object GroupBox32: TGroupBox
            Left = 3
            Top = 16
            Width = 198
            Height = 89
            Caption = 'TESTER FDC OPTION'
            TabOrder = 0
            object Label3: TLabel
              Left = 9
              Top = 51
              Width = 67
              Height = 16
              Caption = 'Glass Count'
              Layout = tlCenter
            end
            object cboxTesterFDC: TCheckBox
              Left = 14
              Top = 25
              Width = 70
              Height = 17
              Caption = 'Used'
              TabOrder = 0
            end
            object edTesterFDCGlsCnt: TEdit
              Left = 82
              Top = 48
              Width = 76
              Height = 24
              Color = clMenu
              ImeName = 'Microsoft Office IME 2007'
              TabOrder = 1
            end
          end
          object GroupBox33: TGroupBox
            Left = 3
            Top = 131
            Width = 495
            Height = 246
            Caption = 'BLOB'
            TabOrder = 1
            object Label5: TLabel
              Left = 13
              Top = 150
              Width = 110
              Height = 16
              Caption = 'FRONT CX OFFSET'
              Layout = tlCenter
            end
            object Label6: TLabel
              Left = 220
              Top = 150
              Width = 109
              Height = 16
              Caption = 'FRONT CY OFFSET'
              Layout = tlCenter
            end
            object Label7: TLabel
              Left = 13
              Top = 180
              Width = 101
              Height = 16
              Caption = 'REAR CX OFFSET'
              Layout = tlCenter
            end
            object Label8: TLabel
              Left = 220
              Top = 180
              Width = 100
              Height = 16
              Caption = 'REAR CY OFFSET'
              Layout = tlCenter
            end
            object Panel69: TPanel
              Left = 14
              Top = 83
              Width = 185
              Height = 27
              Caption = 'BLOB CONTACT COUNT'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 0
            end
            object Panel70: TPanel
              Left = 14
              Top = 26
              Width = 185
              Height = 27
              Caption = 'PIN BLOB USE'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 1
            end
            object edtPinBlobCount: TEdit
              Left = 205
              Top = 84
              Width = 76
              Height = 24
              Color = clMenu
              ImeName = 'Microsoft Office IME 2007'
              TabOrder = 2
            end
            object GroupBox34: TGroupBox
              Left = 205
              Top = 26
              Width = 90
              Height = 27
              TabOrder = 3
              object cboxPinBlobUse: TCheckBox
                Left = 3
                Top = 7
                Width = 50
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object edtPinBlobPath: TEdit
              Left = 205
              Top = 115
              Width = 260
              Height = 24
              Color = clMenu
              ImeName = 'Microsoft Office IME 2007'
              TabOrder = 4
            end
            object Panel71: TPanel
              Left = 14
              Top = 114
              Width = 185
              Height = 27
              Caption = 'BLOB RESULT PATH'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 5
            end
            object GroupBox37: TGroupBox
              Left = 205
              Top = 55
              Width = 90
              Height = 27
              TabOrder = 6
              object cboxPinCorrectionUse: TCheckBox
                Left = 3
                Top = 6
                Width = 50
                Height = 17
                Caption = 'Used'
                TabOrder = 0
              end
            end
            object Panel95: TPanel
              Left = 14
              Top = 55
              Width = 185
              Height = 27
              Caption = 'PROBE CORRECTION'
              Color = clBlack
              Font.Charset = ANSI_CHARSET
              Font.Color = clYellow
              Font.Height = -13
              Font.Name = 'Arial'
              Font.Style = [fsBold]
              ParentBackground = False
              ParentFont = False
              TabOrder = 7
            end
            object edtPinBlobCXOffset_Front: TEdit
              Left = 129
              Top = 147
              Width = 76
              Height = 24
              Color = clMenu
              ImeName = 'Microsoft Office IME 2007'
              TabOrder = 8
            end
            object edtPinBlobCYOffset_Front: TEdit
              Left = 335
              Top = 147
              Width = 76
              Height = 24
              Color = clMenu
              ImeName = 'Microsoft Office IME 2007'
              TabOrder = 9
            end
            object edtPinBlobCXOffset_Rear: TEdit
              Left = 129
              Top = 177
              Width = 76
              Height = 24
              Color = clMenu
              ImeName = 'Microsoft Office IME 2007'
              TabOrder = 10
            end
            object edtPinBlobCYOffset_Rear: TEdit
              Left = 335
              Top = 177
              Width = 76
              Height = 24
              Color = clMenu
              ImeName = 'Microsoft Office IME 2007'
              TabOrder = 11
            end
            object btnPinOffsetInit: TButton
              Left = 326
              Top = 26
              Width = 148
              Height = 25
              Caption = 'PIN OFFSET INIT'
              TabOrder = 12
            end
          end
          object rgrpTesterCommType: TRadioGroup
            Left = 224
            Top = 16
            Width = 169
            Height = 89
            Caption = 'COMMUNICATION OPTION'
            Ctl3D = False
            ItemIndex = 0
            Items.Strings = (
              'TCP/IP'
              'GPIB')
            ParentCtl3D = False
            TabOrder = 2
          end
          object rgrpEFUOption: TRadioGroup
            Left = 416
            Top = 16
            Width = 169
            Height = 89
            Caption = 'EFU OPTION'
            Ctl3D = False
            ItemIndex = 0
            Items.Strings = (
              'Always'
              'On/Off')
            ParentCtl3D = False
            TabOrder = 3
          end
        end
      end
    end
  end
end
