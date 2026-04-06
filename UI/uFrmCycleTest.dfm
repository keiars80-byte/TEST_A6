object frmCycleTest: TfrmCycleTest
  Left = 0
  Top = 0
  Caption = 'Cycle test'
  ClientHeight = 376
  ClientWidth = 400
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
    Width = 400
    Height = 376
    ActivePage = TabSheet1
    Align = alClient
    TabOrder = 0
    object TabSheet1: TTabSheet
      Caption = 'Cylinder'
      ExplicitLeft = 0
      ExplicitTop = 0
      ExplicitWidth = 0
      ExplicitHeight = 0
      object Label1: TLabel
        Left = 66
        Top = 219
        Width = 41
        Height = 13
        Caption = 'Repeate'
      end
      object Label2: TLabel
        Left = 66
        Top = 246
        Width = 37
        Height = 13
        Caption = 'Current'
      end
      object Label3: TLabel
        Left = 116
        Top = 162
        Width = 61
        Height = 13
        Caption = 'Now Position'
      end
      object Label4: TLabel
        Left = 265
        Top = 219
        Width = 27
        Height = 13
        Caption = 'Delay'
      end
      object Button1: TButton
        Left = 66
        Top = 280
        Width = 121
        Height = 41
        Caption = 'Start'
        TabOrder = 0
        OnClick = Button1Click
      end
      object Button2: TButton
        Left = 193
        Top = 280
        Width = 121
        Height = 41
        Caption = 'Stop'
        TabOrder = 1
        OnClick = Button2Click
      end
      object chkShutterOpen: TCheckBox
        Left = 10
        Top = 3
        Width = 97
        Height = 17
        Caption = 'Shutter Open'
        TabOrder = 2
      end
      object chkStagePush: TCheckBox
        Left = 10
        Top = 26
        Width = 97
        Height = 17
        Caption = 'Stage Push'
        TabOrder = 3
      end
      object chkLiftUp: TCheckBox
        Left = 10
        Top = 49
        Width = 97
        Height = 17
        Caption = 'Lift Up'
        TabOrder = 4
      end
      object chkLiftDown: TCheckBox
        Left = 10
        Top = 72
        Width = 97
        Height = 17
        Caption = 'Lift Down'
        TabOrder = 5
      end
      object chkStagePull: TCheckBox
        Left = 10
        Top = 95
        Width = 97
        Height = 17
        Caption = 'Stage Pull'
        TabOrder = 6
      end
      object chkShutterClose: TCheckBox
        Left = 10
        Top = 118
        Width = 97
        Height = 17
        Caption = 'Shutter Close'
        TabOrder = 7
      end
      object edtMax: TEdit
        Left = 120
        Top = 216
        Width = 121
        Height = 21
        ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
        TabOrder = 8
      end
      object edtCount: TEdit
        Left = 120
        Top = 243
        Width = 121
        Height = 21
        ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
        TabOrder = 9
      end
      object chkPreAlign: TCheckBox
        Left = 10
        Top = 143
        Width = 97
        Height = 17
        Caption = 'PreAlign'
        TabOrder = 10
      end
      object chkVisionTest: TCheckBox
        Left = 120
        Top = 79
        Width = 97
        Height = 17
        Caption = 'Vision Test'
        TabOrder = 11
      end
      object Edit1: TEdit
        Left = 116
        Top = 105
        Width = 73
        Height = 21
        ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
        TabOrder = 12
      end
      object Edit2: TEdit
        Left = 195
        Top = 105
        Width = 73
        Height = 21
        ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
        TabOrder = 13
      end
      object Button3: TButton
        Left = 274
        Top = 95
        Width = 31
        Height = 31
        Caption = 'SET'
        TabOrder = 14
        OnClick = Button3Click
      end
      object Button4: TButton
        Left = 274
        Top = 132
        Width = 31
        Height = 31
        Caption = 'SET'
        TabOrder = 15
        OnClick = Button4Click
      end
      object Edit5: TEdit
        Left = 116
        Top = 181
        Width = 73
        Height = 21
        ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
        TabOrder = 16
      end
      object Edit6: TEdit
        Left = 195
        Top = 181
        Width = 73
        Height = 21
        ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
        TabOrder = 17
      end
      object Edit7: TEdit
        Left = 298
        Top = 216
        Width = 59
        Height = 21
        ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
        TabOrder = 18
      end
      object rgHead: TRadioGroup
        Left = 113
        Top = 17
        Width = 264
        Height = 49
        Caption = 'HEAD '
        Columns = 6
        ItemIndex = 4
        Items.Strings = (
          'FL'
          'FC'
          'FR'
          'RL'
          'RC'
          'RR')
        TabOrder = 19
      end
    end
  end
  object Edit3: TEdit
    Left = 120
    Top = 154
    Width = 73
    Height = 21
    ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
    TabOrder = 1
  end
  object Edit4: TEdit
    Left = 199
    Top = 154
    Width = 73
    Height = 21
    ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
    TabOrder = 2
  end
  object tmrRun: TTimer
    Enabled = False
    Interval = 100
    OnTimer = tmrRunTimer
    Left = 72
    Top = 192
  end
end
