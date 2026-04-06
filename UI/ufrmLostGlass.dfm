object frmLostGlass: TfrmLostGlass
  Left = 0
  Top = 0
  ClientHeight = 198
  ClientWidth = 572
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object btnRequest: TSpeedButton
    Left = 425
    Top = 99
    Width = 140
    Height = 40
    Caption = 'Request'
    OnClick = btnRequestClick
  end
  object btnClose: TSpeedButton
    Left = 425
    Top = 145
    Width = 140
    Height = 40
    Caption = 'Close'
    OnClick = btnCloseClick
  end
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 573
    Height = 41
    Caption = 'JOB DATA REQUEST'
    Color = clBackground
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clYellow
    Font.Height = -20
    Font.Name = 'Arial'
    Font.Style = []
    ParentBackground = False
    ParentFont = False
    TabOrder = 0
  end
  object Panel3: TPanel
    Left = -2
    Top = 91
    Width = 420
    Height = 29
    TabOrder = 1
    object Panel4: TPanel
      Left = 1
      Top = 1
      Width = 160
      Height = 27
      Align = alLeft
      Caption = 'Glass Code Lot No'
      Color = clBlack
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWhite
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 0
    end
    object edtGlassCodeLotNo: TAdvEdit
      Left = 161
      Top = 1
      Width = 258
      Height = 27
      EditAlign = eaCenter
      EmptyTextStyle = []
      FocusColor = clBtnFace
      LabelFont.Charset = DEFAULT_CHARSET
      LabelFont.Color = clWindowText
      LabelFont.Height = -11
      LabelFont.Name = 'Tahoma'
      LabelFont.Style = []
      Lookup.Separator = ';'
      Align = alClient
      Color = clWindow
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -13
      Font.Name = 'Tahoma'
      Font.Style = []
      ImeName = 'Microsoft IME 2010'
      ParentFont = False
      TabOrder = 1
      Text = ''
      Visible = True
      Version = '2.9.4.2'
      ExplicitHeight = 24
    end
  end
  object Panel6: TPanel
    Left = -2
    Top = 162
    Width = 420
    Height = 30
    TabOrder = 2
    object Panel7: TPanel
      Left = 1
      Top = 1
      Width = 160
      Height = 28
      Align = alLeft
      Caption = 'Glass ID'
      Color = clBlack
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWhite
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 0
    end
    object edtGlassID: TAdvEdit
      Left = 161
      Top = 1
      Width = 258
      Height = 28
      EditAlign = eaCenter
      EmptyTextStyle = []
      FocusColor = clBtnFace
      LabelFont.Charset = DEFAULT_CHARSET
      LabelFont.Color = clWindowText
      LabelFont.Height = -11
      LabelFont.Name = 'Tahoma'
      LabelFont.Style = []
      Lookup.Separator = ';'
      Align = alClient
      Color = clWindow
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -13
      Font.Name = 'Tahoma'
      Font.Style = []
      ImeName = 'Microsoft IME 2010'
      ParentFont = False
      TabOrder = 1
      Text = ''
      Visible = True
      Version = '2.9.4.2'
      ExplicitHeight = 24
    end
  end
  object rgrpRequestType: TRadioGroup
    Left = 0
    Top = 47
    Width = 417
    Height = 38
    Caption = 'Lost Glass Request Type'
    Columns = 2
    ItemIndex = 0
    Items.Strings = (
      'by Glass Code'
      'by Glass ID')
    TabOrder = 3
    OnClick = rgrpRequestTypeClick
  end
  object Panel2: TPanel
    Left = -2
    Top = 120
    Width = 420
    Height = 29
    TabOrder = 4
    object Panel5: TPanel
      Left = 1
      Top = 1
      Width = 160
      Height = 27
      Align = alLeft
      Caption = 'Glass Code Slot No'
      Color = clBlack
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWhite
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 0
    end
    object edtGlassCodeSlotNo: TAdvEdit
      Left = 161
      Top = 1
      Width = 258
      Height = 27
      EditAlign = eaCenter
      EmptyTextStyle = []
      FocusColor = clBtnFace
      LabelFont.Charset = DEFAULT_CHARSET
      LabelFont.Color = clWindowText
      LabelFont.Height = -11
      LabelFont.Name = 'Tahoma'
      LabelFont.Style = []
      Lookup.Separator = ';'
      Align = alClient
      Color = clWindow
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -13
      Font.Name = 'Tahoma'
      Font.Style = []
      ImeName = 'Microsoft IME 2010'
      ParentFont = False
      TabOrder = 1
      Text = ''
      Visible = True
      Version = '2.9.4.2'
      ExplicitHeight = 24
    end
  end
end
