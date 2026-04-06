object frmECSSimul: TfrmECSSimul
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  Caption = 'CIM INTERFACE TEST'
  ClientHeight = 691
  ClientWidth = 727
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label2: TLabel
    Left = 459
    Top = 62
    Width = 28
    Height = 13
    Caption = 'NAME'
  end
  object Label4: TLabel
    Left = 459
    Top = 119
    Width = 33
    Height = 13
    Caption = 'DATA1'
  end
  object Label5: TLabel
    Left = 459
    Top = 146
    Width = 33
    Height = 13
    Caption = 'DATA2'
  end
  object Label1: TLabel
    Left = 459
    Top = 89
    Width = 24
    Height = 13
    Caption = 'TIME'
  end
  object treeEcsMsg: TTreeList
    Left = 8
    Top = 30
    Width = 425
    Height = 659
    Indent = 19
    TabOrder = 0
    Visible = True
    OnChange = treeEcsMsgChange
    Columns = <
      item
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        Image = True
        Width = 50
      end>
    ColumnLines = True
    Separator = ';'
    ItemHeight = 16
    HeaderSettings.Color = clBtnFace
    HeaderSettings.Font.Charset = DEFAULT_CHARSET
    HeaderSettings.Font.Color = clWindowText
    HeaderSettings.Font.Height = -11
    HeaderSettings.Font.Name = 'Tahoma'
    HeaderSettings.Font.Style = []
    HeaderSettings.Height = 18
    Version = '1.1.0.2'
  end
  object btnConnect: TButton
    Left = 523
    Top = 27
    Width = 75
    Height = 25
    Caption = 'Connect'
    TabOrder = 2
  end
  object btnDisconnect: TButton
    Left = 604
    Top = 27
    Width = 75
    Height = 25
    Caption = 'Disconnect'
    TabOrder = 3
  end
  object edtName: TEdit
    Left = 496
    Top = 58
    Width = 219
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 4
  end
  object edtData1: TEdit
    Left = 496
    Top = 115
    Width = 219
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 5
  end
  object edtData2: TEdit
    Left = 496
    Top = 141
    Width = 219
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 6
  end
  object btnSend: TButton
    Left = 496
    Top = 165
    Width = 219
    Height = 25
    Caption = 'Send'
    TabOrder = 7
    OnClick = btnSendClick
  end
  object edtTime: TEdit
    Left = 496
    Top = 85
    Width = 219
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 8
  end
  object rgrpEQPStatus: TRadioGroup
    Left = 472
    Top = 224
    Width = 105
    Height = 161
    Caption = 'EQP Status'
    Items.Strings = (
      'PM'
      'BM'
      'Pause'
      'Idle'
      'Run')
    TabOrder = 9
  end
  object Button1: TButton
    Left = 604
    Top = 224
    Width = 75
    Height = 161
    Caption = 'SET'
    TabOrder = 10
    OnClick = Button1Click
  end
  object btnSetAlarm: TButton
    Left = 604
    Top = 591
    Width = 75
    Height = 35
    Caption = 'Set Alarm'
    TabOrder = 11
    OnClick = btnSetAlarmClick
  end
  object Button2: TButton
    Left = 622
    Top = 489
    Width = 75
    Height = 49
    Caption = 'Set DV Path'
    TabOrder = 12
    OnClick = Button2Click
  end
  object edtAlarmTxt: TEdit
    Left = 496
    Top = 598
    Width = 90
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 13
    Text = '2331'
  end
  object edtSetDvPath: TEdit
    Left = 448
    Top = 462
    Width = 249
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 14
  end
end
