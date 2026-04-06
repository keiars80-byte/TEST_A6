object frmVisionControl: TfrmVisionControl
  Left = 0
  Top = 0
  Caption = 'Vision Control'
  ClientHeight = 616
  ClientWidth = 469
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
  object PageControl1: TPageControl
    Left = 0
    Top = 0
    Width = 469
    Height = 616
    ActivePage = TabSheet1
    Align = alClient
    TabOrder = 0
    object TabSheet1: TTabSheet
      Caption = 'Control'
      object btnStart: TSpeedButton
        Left = 158
        Top = 535
        Width = 129
        Height = 41
        Caption = 'Start'
        OnClick = btnStartClick
      end
      object btnClose: TSpeedButton
        Left = 293
        Top = 535
        Width = 129
        Height = 41
        Caption = 'Close'
        OnClick = btnCloseClick
      end
      object rgrpAction: TRadioGroup
        Left = 13
        Top = 19
        Width = 156
        Height = 370
        Caption = 'Action'
        Ctl3D = False
        Items.Strings = (
          'Recipe Load'
          'Auto Focus'
          'Glass Align Mark Search'
          'Group Mark Search'
          'Pad Search'
          'Save Image'
          'UM'
          'Model Range'
          'Search Range'
          'Model Save'
          'Screen Clear'
          'Blob Img Save - Target'
          'Blob Img Save - Soruce'
          'Blob')
        ParentCtl3D = False
        TabOrder = 0
        OnClick = rgrpActionClick
      end
      object rgrpCamera: TRadioGroup
        Left = 172
        Top = 19
        Width = 109
        Height = 370
        Caption = 'Camera'
        Ctl3D = False
        Items.Strings = (
          'Front left'
          'Front right'
          'Rear left'
          'Rear right')
        ParentCtl3D = False
        TabOrder = 1
      end
      object rgrpMotion: TRadioGroup
        Left = 284
        Top = 19
        Width = 151
        Height = 174
        Caption = ' Search Item '
        Ctl3D = False
        ItemIndex = 0
        Items.Strings = (
          'Search and not move'
          'Search and move')
        ParentCtl3D = False
        TabOrder = 2
      end
      object pnlRecipe: TPanel
        Left = 13
        Top = 390
        Width = 422
        Height = 40
        BevelOuter = bvNone
        TabOrder = 3
        Visible = False
        object pnlRunCount: TPanel
          Left = 2
          Top = 6
          Width = 116
          Height = 24
          BevelKind = bkFlat
          Caption = 'Recipe Name'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object cboxVisionRecipe: TComboBox
          Left = 124
          Top = 7
          Width = 155
          Height = 24
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -13
          Font.Name = 'Tahoma'
          Font.Style = []
          ImeName = 'Microsoft IME 2010'
          ParentFont = False
          TabOrder = 1
        end
        object edtEditName: TEdit
          Left = 124
          Top = 8
          Width = 154
          Height = 21
          TabOrder = 2
        end
      end
      object rgrpSaveType: TRadioGroup
        Left = 13
        Top = 433
        Width = 422
        Height = 48
        Caption = 'Save Type'
        Columns = 9
        Ctl3D = False
        ItemIndex = 0
        Items.Strings = (
          'TAG'
          'TAP'
          'TAE'
          'RAG'
          'RAP'
          'RAE'
          'TEG'
          'PAD'
          'ETC')
        ParentCtl3D = False
        TabOrder = 4
        Visible = False
      end
      object pnlFileName: TPanel
        Left = 13
        Top = 487
        Width = 422
        Height = 35
        BevelOuter = bvNone
        TabOrder = 5
        Visible = False
        object Panel24: TPanel
          Left = 2
          Top = 6
          Width = 116
          Height = 24
          BevelKind = bkFlat
          Caption = 'File Name'
          Color = clNavy
          Font.Charset = ANSI_CHARSET
          Font.Color = clWhite
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = [fsBold]
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object edtFileName: TEdit
          Left = 124
          Top = 6
          Width = 240
          Height = 21
          ImeName = 'Microsoft IME 2010'
          TabOrder = 1
        end
      end
    end
    object TabSheet2: TTabSheet
      Caption = 'Illuminator '
      ImageIndex = 1
      object Panel1: TPanel
        Left = 24
        Top = 16
        Width = 417
        Height = 43
        TabOrder = 0
        object sbtnFLTegBright: TSpeedButton
          Tag = 2
          Left = 303
          Top = 21
          Width = 58
          Height = 19
          Caption = 'Set'
          NumGlyphs = 2
          OnClick = sbtnFLTegBrightClick
        end
        object pnlFLTegBright: TPanel
          Left = 1
          Top = 0
          Width = 84
          Height = 40
          BevelKind = bkFlat
          Caption = 'Front Left'
          Color = 14851196
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object pnl2: TPanel
          Left = 89
          Top = 0
          Width = 208
          Height = 40
          BevelInner = bvLowered
          TabOrder = 1
          object tbarDataIlluminator: TTrackBar
            Tag = 2
            Left = 2
            Top = 2
            Width = 204
            Height = 36
            Align = alClient
            Max = 255
            PageSize = 10
            Frequency = 20
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarDataIlluminatorChange
          end
        end
        object edtFL: TEdit
          Left = 303
          Top = 1
          Width = 58
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 2
          Text = '0'
        end
      end
      object Panel2: TPanel
        Left = 24
        Top = 65
        Width = 417
        Height = 43
        TabOrder = 1
        object SpeedButton1: TSpeedButton
          Tag = 2
          Left = 303
          Top = 21
          Width = 58
          Height = 19
          Caption = 'Set'
          NumGlyphs = 2
          OnClick = SpeedButton1Click
        end
        object Panel3: TPanel
          Left = 1
          Top = 0
          Width = 84
          Height = 40
          BevelKind = bkFlat
          Caption = '4'
          Color = 14851196
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object Panel4: TPanel
          Left = 89
          Top = 0
          Width = 208
          Height = 40
          BevelInner = bvLowered
          TabOrder = 1
          object tbarGateIlluminator: TTrackBar
            Tag = 2
            Left = 2
            Top = 2
            Width = 204
            Height = 36
            Align = alClient
            Max = 255
            PageSize = 10
            Frequency = 20
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarGateIlluminatorChange
          end
        end
        object edtFC: TEdit
          Left = 303
          Top = 1
          Width = 58
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 2
          Text = '0'
        end
      end
      object Panel5: TPanel
        Left = 24
        Top = 114
        Width = 417
        Height = 43
        TabOrder = 2
        object SpeedButton2: TSpeedButton
          Tag = 2
          Left = 303
          Top = 21
          Width = 58
          Height = 19
          Caption = 'Set'
          NumGlyphs = 2
          OnClick = SpeedButton2Click
        end
        object Panel6: TPanel
          Left = 1
          Top = 0
          Width = 84
          Height = 40
          BevelKind = bkFlat
          Caption = 'Front Right'
          Color = 14851196
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object Panel7: TPanel
          Left = 89
          Top = 0
          Width = 208
          Height = 40
          BevelInner = bvLowered
          TabOrder = 1
          object tbarPixelIlluminator: TTrackBar
            Tag = 2
            Left = 2
            Top = 2
            Width = 204
            Height = 36
            Align = alClient
            Max = 255
            PageSize = 10
            Frequency = 20
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarPixelIlluminatorChange
          end
        end
        object edtFR: TEdit
          Left = 303
          Top = 1
          Width = 58
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 2
          Text = '0'
        end
      end
      object Panel8: TPanel
        Left = 25
        Top = 163
        Width = 417
        Height = 43
        TabOrder = 3
        object SpeedButton3: TSpeedButton
          Tag = 2
          Left = 303
          Top = 21
          Width = 58
          Height = 19
          Caption = 'Set'
          NumGlyphs = 2
          OnClick = SpeedButton3Click
        end
        object Panel9: TPanel
          Left = 1
          Top = 0
          Width = 84
          Height = 40
          BevelKind = bkFlat
          Caption = 'Rear Left'
          Color = 14851196
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object Panel10: TPanel
          Left = 89
          Top = 0
          Width = 208
          Height = 40
          BevelInner = bvLowered
          TabOrder = 1
          object tbarTEGIlluminator: TTrackBar
            Tag = 2
            Left = 2
            Top = 2
            Width = 204
            Height = 36
            Align = alClient
            Max = 255
            PageSize = 10
            Frequency = 20
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarTEGIlluminatorChange
          end
        end
        object edtRL: TEdit
          Left = 303
          Top = 1
          Width = 58
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 2
          Text = '0'
        end
      end
      object Panel11: TPanel
        Left = 26
        Top = 359
        Width = 417
        Height = 43
        TabOrder = 4
        object SpeedButton4: TSpeedButton
          Tag = 2
          Left = 303
          Top = 21
          Width = 58
          Height = 19
          Caption = 'Set'
          NumGlyphs = 2
          OnClick = SpeedButton4Click
        end
        object Panel12: TPanel
          Left = 1
          Top = 0
          Width = 84
          Height = 40
          BevelKind = bkFlat
          Caption = '7'
          Color = 14851196
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object Panel13: TPanel
          Left = 89
          Top = 0
          Width = 208
          Height = 40
          BevelInner = bvLowered
          TabOrder = 1
          object tbarC8Illuminator: TTrackBar
            Tag = 2
            Left = 2
            Top = 2
            Width = 204
            Height = 36
            Align = alClient
            Max = 255
            PageSize = 10
            Frequency = 20
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarC8IlluminatorChange
          end
        end
        object edtC8: TEdit
          Left = 303
          Top = 1
          Width = 58
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 2
          Text = '0'
        end
      end
      object Panel14: TPanel
        Left = 25
        Top = 310
        Width = 417
        Height = 43
        TabOrder = 5
        object SpeedButton5: TSpeedButton
          Tag = 2
          Left = 303
          Top = 21
          Width = 58
          Height = 19
          Caption = 'Set'
          NumGlyphs = 2
          OnClick = SpeedButton5Click
        end
        object Panel15: TPanel
          Left = 1
          Top = 0
          Width = 84
          Height = 40
          BevelKind = bkFlat
          Caption = '6'
          Color = 14851196
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object Panel16: TPanel
          Left = 89
          Top = 0
          Width = 208
          Height = 40
          BevelInner = bvLowered
          TabOrder = 1
          object tbarC7Illuminator: TTrackBar
            Tag = 2
            Left = 2
            Top = 2
            Width = 204
            Height = 36
            Align = alClient
            Max = 255
            PageSize = 10
            Frequency = 20
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarC7IlluminatorChange
          end
        end
        object edtC7: TEdit
          Left = 303
          Top = 0
          Width = 58
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 2
          Text = '0'
        end
      end
      object Panel17: TPanel
        Left = 25
        Top = 261
        Width = 417
        Height = 43
        TabOrder = 6
        object SpeedButton6: TSpeedButton
          Tag = 2
          Left = 303
          Top = 21
          Width = 58
          Height = 19
          Caption = 'Set'
          NumGlyphs = 2
          OnClick = SpeedButton6Click
        end
        object Panel18: TPanel
          Left = 1
          Top = 0
          Width = 84
          Height = 40
          BevelKind = bkFlat
          Caption = 'Rear Right'
          Color = 14851196
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object Panel19: TPanel
          Left = 89
          Top = 0
          Width = 208
          Height = 40
          BevelInner = bvLowered
          TabOrder = 1
          object tbarC6Illuminator: TTrackBar
            Tag = 2
            Left = 2
            Top = 2
            Width = 204
            Height = 36
            Align = alClient
            Max = 255
            PageSize = 10
            Frequency = 20
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarC6IlluminatorChange
          end
        end
        object edtRR: TEdit
          Left = 303
          Top = 1
          Width = 58
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 2
          Text = '0'
        end
      end
      object Panel20: TPanel
        Left = 25
        Top = 212
        Width = 417
        Height = 43
        TabOrder = 7
        object SpeedButton7: TSpeedButton
          Tag = 2
          Left = 303
          Top = 21
          Width = 58
          Height = 19
          Caption = 'Set'
          NumGlyphs = 2
          OnClick = SpeedButton7Click
        end
        object Panel21: TPanel
          Left = 1
          Top = 0
          Width = 84
          Height = 40
          BevelKind = bkFlat
          Caption = '5'
          Color = 14851196
          Font.Charset = ANSI_CHARSET
          Font.Color = clBlack
          Font.Height = -11
          Font.Name = 'Arial'
          Font.Style = []
          ParentBackground = False
          ParentFont = False
          TabOrder = 0
        end
        object Panel22: TPanel
          Left = 89
          Top = 0
          Width = 208
          Height = 40
          BevelInner = bvLowered
          TabOrder = 1
          object tbarC5Illuminator: TTrackBar
            Tag = 2
            Left = 2
            Top = 2
            Width = 204
            Height = 36
            Align = alClient
            Max = 255
            PageSize = 10
            Frequency = 20
            TabOrder = 0
            TabStop = False
            ThumbLength = 14
            TickMarks = tmBoth
            OnChange = tbarC5IlluminatorChange
          end
        end
        object edtRC: TEdit
          Left = 303
          Top = 1
          Width = 58
          Height = 21
          ImeName = 'Microsoft IME 2003'
          TabOrder = 2
          Text = '0'
        end
      end
    end
  end
  object tmrMove: TTimer
    Enabled = False
    OnTimer = tmrMoveTimer
    Left = 336
    Top = 216
  end
end
