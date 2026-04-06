object FrmPMCodeSelect: TFrmPMCodeSelect
  Left = 0
  Top = 0
  Caption = 'Select PM Code'
  ClientHeight = 426
  ClientWidth = 410
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object rgPMCode: TRadioGroup
    Left = 8
    Top = 8
    Width = 394
    Height = 353
    Caption = 'Select PM Code'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -15
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ItemIndex = 8
    Items.Strings = (
      '0300 - DOWN_BM ('#44256#51109')'
      '1200 - PM_TBM ('#51221#44592'PM)'
      '1300 - PM_NSP('#48708#51221#44592'PM)'
      '1510 - ENGR_DOWN('#49444#48708')'
      '1520 - ENGR_DOWN('#44277#51221')'
      '4110 - CHANGE_SAME('#46041#51333#48320#44221')'
      '4120 - CHANGE_DIFF('#51060#51333#48320#44221')'
      '3500 - CHANGE_MATERIAL('#51088#51116#44368#52404')'
      '0900 - ETC('#44592#53440#50976#49892')')
    ParentFont = False
    TabOrder = 0
  end
  object btnCancel: TButton
    Left = 208
    Top = 367
    Width = 194
    Height = 50
    Caption = 'Cancel'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 1
    OnClick = btnCancelClick
  end
  object btnOK: TButton
    Left = 8
    Top = 367
    Width = 194
    Height = 50
    Caption = 'OK'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Tahoma'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 2
    OnClick = btnOKClick
  end
end
