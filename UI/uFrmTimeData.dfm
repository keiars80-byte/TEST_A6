object frmTimeData: TfrmTimeData
  Left = 0
  Top = 0
  Caption = 'Time & Delay '
  ClientHeight = 545
  ClientWidth = 704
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
  object CoolBar1: TCoolBar
    Left = 0
    Top = 0
    Width = 704
    Height = 54
    AutoSize = True
    Bands = <
      item
        Control = Panel1
        ImageIndex = -1
        MinHeight = 50
        Width = 698
      end>
    object Panel1: TPanel
      Left = 11
      Top = 0
      Width = 689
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
        Caption = 'Load'
        OnClick = btnLoadDataClick
      end
      object btnSaveData: TSpeedButton
        Left = 50
        Top = 0
        Width = 50
        Height = 50
        Align = alLeft
        Caption = 'Save'
        OnClick = btnSaveDataClick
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
  object PageControl1: TPageControl
    Left = 0
    Top = 54
    Width = 704
    Height = 491
    ActivePage = TabSheet2
    Align = alClient
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = []
    ParentFont = False
    TabOrder = 1
    object TabSheet1: TTabSheet
      Caption = 'Time out'
      object GroupBox1: TGroupBox
        Left = 0
        Top = 0
        Width = 696
        Height = 460
        Align = alClient
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -16
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentFont = False
        TabOrder = 0
        object edtTOGuideUpDown: TEdit
          Left = 208
          Top = 24
          Width = 113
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
        object edtTOGuidePushPull: TEdit
          Left = 208
          Top = 51
          Width = 113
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
        object Panel2: TPanel
          Left = 11
          Top = 23
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Clamp up/down  '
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
        object Panel3: TPanel
          Left = 11
          Top = 51
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Guide clamp push/pull  '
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
        object Panel4: TPanel
          Left = 11
          Top = 79
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Align clamp push/pull  '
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
        object edtTOAlignPushPull: TEdit
          Left = 208
          Top = 79
          Width = 113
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
        object Panel6: TPanel
          Left = 11
          Top = 107
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Lift pin up/down  '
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
        object Panel7: TPanel
          Left = 355
          Top = 22
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Tester comm.  '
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
        object edtTOTesterComm: TEdit
          Left = 552
          Top = 23
          Width = 113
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
        object edtTOLiftUpDown: TEdit
          Left = 208
          Top = 107
          Width = 113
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
        object Panel8: TPanel
          Left = 11
          Top = 136
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Shutter open/close  '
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
        object edtTOShutterOpenClose: TEdit
          Left = 211
          Top = 137
          Width = 113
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
        object Panel14: TPanel
          Left = 355
          Top = 50
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Tester measure comm.  '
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
        object edtTOTesterMEDComm: TEdit
          Left = 552
          Top = 51
          Width = 113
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
        object Panel16: TPanel
          Left = 11
          Top = 191
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Stage push/pull  '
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
        object edtTOStagePushPull: TEdit
          Left = 208
          Top = 192
          Width = 113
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
        object Panel17: TPanel
          Left = 355
          Top = 77
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Vision comm.  '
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
        object edtTOVisionComm: TEdit
          Left = 552
          Top = 78
          Width = 113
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
        object Panel18: TPanel
          Left = 355
          Top = 105
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'VCR comm.  '
          Color = 14520184
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 18
          Visible = False
        end
        object edtTOVCRComm: TEdit
          Left = 552
          Top = 107
          Width = 113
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
          Visible = False
        end
        object Panel5: TPanel
          Left = 355
          Top = 154
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'VCR Time Out(Key In)  '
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
        object edtVCRTimeOut: TEdit
          Left = 552
          Top = 156
          Width = 113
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
        object Panel28: TPanel
          Left = 355
          Top = 186
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'SemiAuto Pin Contact (ms)  '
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
        object edtSemiPinCont: TEdit
          Left = 552
          Top = 187
          Width = 113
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
        object Panel29: TPanel
          Left = 355
          Top = 215
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'Glass Unload Timeout (ms)  '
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
        object edtUnloadTimeout: TEdit
          Left = 552
          Top = 218
          Width = 113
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
        object Panel30: TPanel
          Left = 11
          Top = 255
          Width = 194
          Height = 27
          Alignment = taRightJustify
          Caption = 'AMP FAN (SEC)  '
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
        object edtTOAmpFan: TEdit
          Left = 208
          Top = 256
          Width = 113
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
    end
    object TabSheet2: TTabSheet
      Caption = 'Delay'
      ImageIndex = 1
      object edtDLServoOnOff: TEdit
        Left = 231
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
      object edtDLLiftUp: TEdit
        Left = 551
        Top = 108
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
      object Panel9: TPanel
        Left = 11
        Top = 23
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'Stage Servo On/Off  '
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
      object Panel10: TPanel
        Left = 408
        Top = 107
        Width = 137
        Height = 27
        Alignment = taRightJustify
        Caption = 'Lift up  '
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
      object Panel11: TPanel
        Left = 11
        Top = 135
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'Vacuum ON  '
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
      object Panel12: TPanel
        Left = 11
        Top = 107
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'Lift up airblow  '
        Color = 14520184
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 5
        Visible = False
      end
      object edtDLLiftUpAirBlow: TEdit
        Left = 231
        Top = 108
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
        Visible = False
      end
      object edtDLVacuumOn: TEdit
        Left = 231
        Top = 135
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
      object Panel13: TPanel
        Left = 11
        Top = 163
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'Align Pin Push  '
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
      object edtDLAlignPush: TEdit
        Left = 231
        Top = 163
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
      object Panel15: TPanel
        Left = 11
        Top = 191
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'PreAlign Push  '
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
      object edtDLPrealignPush: TEdit
        Left = 231
        Top = 191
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
      object edtDLPreAlignPushAfter: TEdit
        Left = 231
        Top = 220
        Width = 137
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
      object edtDLPreAlignVacuumOn: TEdit
        Left = 231
        Top = 247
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
      object Panel19: TPanel
        Left = 11
        Top = 219
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'PreAlign Push After  '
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
      object Panel20: TPanel
        Left = 11
        Top = 247
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'PreAlign Vacuum On  '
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
      object Panel21: TPanel
        Left = 11
        Top = 335
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'PreAlign Air Blow  '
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
      object Panel22: TPanel
        Left = 11
        Top = 307
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'PreAlign Pin Up After  '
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
      object edtDLPReAlignPinUpAfter: TEdit
        Left = 231
        Top = 308
        Width = 137
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 18
        Text = '0'
        Visible = False
      end
      object edtDLPreAlignAirBlow: TEdit
        Left = 231
        Top = 335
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
      object Panel23: TPanel
        Left = 11
        Top = 363
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'PreAlign Align Pin Push Before  '
        Color = 14520184
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 20
        Visible = False
      end
      object edtDLPreAlignPinPushBefore: TEdit
        Left = 231
        Top = 363
        Width = 137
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
        Visible = False
      end
      object Panel24: TPanel
        Left = 11
        Top = 391
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'Stage Push/Pull  '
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
      object edtDLStagePushPull: TEdit
        Left = 231
        Top = 391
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
      object Panel25: TPanel
        Left = 408
        Top = 23
        Width = 137
        Height = 27
        Alignment = taRightJustify
        Caption = 'Lift down  '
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
      object edtDLLiftDownBefore: TEdit
        Left = 551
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
        TabOrder = 25
        Text = '0'
      end
      object Panel26: TPanel
        Left = 11
        Top = 419
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'Illuminator off  '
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
      object edtIlluminatorOff: TEdit
        Left = 231
        Top = 419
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
      object Panel27: TPanel
        Left = 11
        Top = 276
        Width = 214
        Height = 27
        Alignment = taRightJustify
        Caption = 'Vacuum Destory  '
        Color = 14520184
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 28
      end
      object edtVacuumDestory: TEdit
        Left = 231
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
        TabOrder = 29
        Text = '0'
      end
      object Panel31: TPanel
        Left = 408
        Top = 51
        Width = 137
        Height = 27
        Alignment = taRightJustify
        Caption = 'Lift Middle1  '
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
      object edtDLLiftMid1: TEdit
        Left = 551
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
        TabOrder = 31
        Text = '0'
      end
      object Panel32: TPanel
        Left = 408
        Top = 79
        Width = 137
        Height = 27
        Alignment = taRightJustify
        Caption = 'Lift Middle2  '
        Color = 14520184
        Font.Charset = ANSI_CHARSET
        Font.Color = clWhite
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = [fsBold]
        ParentBackground = False
        ParentFont = False
        TabOrder = 32
      end
      object edtDLLiftMid2: TEdit
        Left = 551
        Top = 81
        Width = 137
        Height = 24
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Tahoma'
        Font.Style = []
        ImeName = 'Microsoft IME 2003'
        ParentFont = False
        TabOrder = 33
        Text = '0'
      end
    end
  end
end
