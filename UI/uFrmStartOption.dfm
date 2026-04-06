object FrmStartOption: TFrmStartOption
  Left = 0
  Top = 0
  BorderIcons = []
  Caption = 'Start Option'
  ClientHeight = 428
  ClientWidth = 282
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object chkWithoutIOReset: TCheckBox
    Left = 53
    Top = 46
    Width = 169
    Height = 17
    Caption = 'Start without IO RESET'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 0
    OnClick = chkWithoutIOResetClick
  end
  object chkSimulationMode: TCheckBox
    Left = 53
    Top = 86
    Width = 169
    Height = 17
    Caption = 'Simulation Mode'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 1
    OnClick = chkSimulationModeClick
  end
  object chkVisionPass: TCheckBox
    Left = 53
    Top = 125
    Width = 201
    Height = 17
    Caption = 'Vision Pass'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 3
  end
  object chkGlassCheckPass: TCheckBox
    Left = 53
    Top = 165
    Width = 201
    Height = 17
    Caption = 'Glass Check Pass'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 4
    OnClick = chkGlassCheckPassClick
  end
  object chkFastSimulation: TCheckBox
    Left = 53
    Top = 269
    Width = 201
    Height = 17
    Caption = 'Fast Simulation'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 5
    OnClick = chkFastSimulationClick
  end
  object chkGlassSimulation: TCheckBox
    Left = 53
    Top = 309
    Width = 201
    Height = 17
    Caption = 'CIM Glass Simulation'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 6
    OnClick = chkGlassSimulationClick
  end
  object chkTesterPass: TCheckBox
    Left = 53
    Top = 349
    Width = 201
    Height = 17
    Caption = 'Tester Pass'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 7
    OnClick = chkTesterPassClick
  end
  object rdgGlassPassType: TRadioGroup
    Left = 53
    Top = 188
    Width = 177
    Height = 71
    Columns = 2
    Items.Strings = (
      'None'
      'One Half'
      'Two Half'
      'Full'
      'Two')
    TabOrder = 8
  end
  object chkInitializePass: TCheckBox
    Left = 53
    Top = 388
    Width = 201
    Height = 17
    Caption = 'Initialize Pass'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 9
    Visible = False
    OnClick = chkTesterPassClick
  end
  object btnStart: TButton
    Left = 53
    Top = 379
    Width = 169
    Height = 41
    Caption = 'Start'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 2
    OnClick = btnStartClick
  end
end
