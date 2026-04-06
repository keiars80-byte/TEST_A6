object frmStageNavigator: TfrmStageNavigator
  Left = 0
  Top = 0
  Caption = 'frmStageNavigator'
  ClientHeight = 664
  ClientWidth = 601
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
  object pnlView: TPanel
    Left = -1
    Top = 0
    Width = 602
    Height = 664
    TabOrder = 0
    object Edit1: TEdit
      Left = 502
      Top = 8
      Width = 98
      Height = 21
      ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
      TabOrder = 0
      Visible = False
    end
    object Edit2: TEdit
      Left = 502
      Top = 35
      Width = 98
      Height = 21
      ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
      TabOrder = 1
      Visible = False
    end
    object Edit3: TEdit
      Left = 502
      Top = 72
      Width = 98
      Height = 21
      ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
      TabOrder = 2
      Visible = False
    end
    object Edit4: TEdit
      Left = 502
      Top = 99
      Width = 98
      Height = 21
      ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
      TabOrder = 3
      Visible = False
    end
    object Edit5: TEdit
      Left = 502
      Top = 144
      Width = 98
      Height = 21
      ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
      TabOrder = 4
      Visible = False
    end
    object Edit6: TEdit
      Left = 502
      Top = 171
      Width = 98
      Height = 21
      ImeName = #54620#44397#50612' '#51077#47141' '#49884#49828#53596' (IME 2000)'
      TabOrder = 5
      Visible = False
    end
  end
  object Timer1: TTimer
    Enabled = False
    Interval = 50
    OnTimer = Timer1Timer
    Left = 472
  end
end
