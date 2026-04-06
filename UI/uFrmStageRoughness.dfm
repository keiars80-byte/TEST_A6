object FrmStageRough: TFrmStageRough
  Left = 0
  Top = 0
  Caption = 'Stage Roughness'
  ClientHeight = 490
  ClientWidth = 600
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
  object adsPositionList: TAdvStringGrid
    Left = 0
    Top = 1
    Width = 404
    Height = 488
    Cursor = crDefault
    ColCount = 3
    DefaultColWidth = 110
    DrawingStyle = gdsClassic
    RowCount = 22
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = []
    Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goEditing]
    ParentFont = False
    ScrollBars = ssVertical
    TabOrder = 0
    OnSelectCell = adsPositionListSelectCell
    HoverRowCells = [hcNormal, hcSelected]
    OnClickCell = adsPositionListClickCell
    ActiveCellFont.Charset = DEFAULT_CHARSET
    ActiveCellFont.Color = clWindowText
    ActiveCellFont.Height = -11
    ActiveCellFont.Name = 'Tahoma'
    ActiveCellFont.Style = [fsBold]
    ControlLook.FixedGradientHoverFrom = clGray
    ControlLook.FixedGradientHoverTo = clWhite
    ControlLook.FixedGradientDownFrom = clGray
    ControlLook.FixedGradientDownTo = clSilver
    ControlLook.DropDownHeader.Font.Charset = DEFAULT_CHARSET
    ControlLook.DropDownHeader.Font.Color = clWindowText
    ControlLook.DropDownHeader.Font.Height = -11
    ControlLook.DropDownHeader.Font.Name = 'Tahoma'
    ControlLook.DropDownHeader.Font.Style = []
    ControlLook.DropDownHeader.Visible = True
    ControlLook.DropDownHeader.Buttons = <>
    ControlLook.DropDownFooter.Font.Charset = DEFAULT_CHARSET
    ControlLook.DropDownFooter.Font.Color = clWindowText
    ControlLook.DropDownFooter.Font.Height = -11
    ControlLook.DropDownFooter.Font.Name = 'Tahoma'
    ControlLook.DropDownFooter.Font.Style = []
    ControlLook.DropDownFooter.Visible = True
    ControlLook.DropDownFooter.Buttons = <>
    Filter = <>
    FilterDropDown.Font.Charset = DEFAULT_CHARSET
    FilterDropDown.Font.Color = clWindowText
    FilterDropDown.Font.Height = -11
    FilterDropDown.Font.Name = 'Tahoma'
    FilterDropDown.Font.Style = []
    FilterDropDownClear = '(All)'
    FixedColWidth = 110
    FixedRowHeight = 22
    FixedFont.Charset = DEFAULT_CHARSET
    FixedFont.Color = clWindowText
    FixedFont.Height = -11
    FixedFont.Name = 'Tahoma'
    FixedFont.Style = [fsBold]
    FloatFormat = '%.2f'
    PrintSettings.DateFormat = 'dd/mm/yyyy'
    PrintSettings.Font.Charset = DEFAULT_CHARSET
    PrintSettings.Font.Color = clWindowText
    PrintSettings.Font.Height = -11
    PrintSettings.Font.Name = 'Tahoma'
    PrintSettings.Font.Style = []
    PrintSettings.FixedFont.Charset = DEFAULT_CHARSET
    PrintSettings.FixedFont.Color = clWindowText
    PrintSettings.FixedFont.Height = -11
    PrintSettings.FixedFont.Name = 'Tahoma'
    PrintSettings.FixedFont.Style = []
    PrintSettings.HeaderFont.Charset = DEFAULT_CHARSET
    PrintSettings.HeaderFont.Color = clWindowText
    PrintSettings.HeaderFont.Height = -11
    PrintSettings.HeaderFont.Name = 'Tahoma'
    PrintSettings.HeaderFont.Style = []
    PrintSettings.FooterFont.Charset = DEFAULT_CHARSET
    PrintSettings.FooterFont.Color = clWindowText
    PrintSettings.FooterFont.Height = -11
    PrintSettings.FooterFont.Name = 'Tahoma'
    PrintSettings.FooterFont.Style = []
    PrintSettings.PageNumSep = '/'
    ScrollBarAlways = saVert
    SearchFooter.FindNextCaption = 'Find &next'
    SearchFooter.FindPrevCaption = 'Find &previous'
    SearchFooter.Font.Charset = DEFAULT_CHARSET
    SearchFooter.Font.Color = clWindowText
    SearchFooter.Font.Height = -11
    SearchFooter.Font.Name = 'Tahoma'
    SearchFooter.Font.Style = []
    SearchFooter.HighLightCaption = 'Highlight'
    SearchFooter.HintClose = 'Close'
    SearchFooter.HintFindNext = 'Find next occurrence'
    SearchFooter.HintFindPrev = 'Find previous occurrence'
    SearchFooter.HintHighlight = 'Highlight occurrences'
    SearchFooter.MatchCaseCaption = 'Match case'
    Version = '6.2.1.1'
    ColWidths = (
      110
      110
      110)
  end
  object btnRoughCheck: TButton
    Left = 407
    Top = 389
    Width = 185
    Height = 41
    Caption = 'Start Check'
    TabOrder = 1
    OnClick = btnRoughCheckClick
  end
  object rgUseHead: TRadioGroup
    Left = 407
    Top = 1
    Width = 185
    Height = 65
    Caption = 'Use Head'
    Columns = 2
    ItemIndex = 0
    Items.Strings = (
      'FL'
      'FR'
      'RL'
      'RR')
    TabOrder = 2
    Visible = False
    OnClick = rgUseHeadClick
  end
  object GroupBox1: TGroupBox
    Left = 407
    Top = 72
    Width = 185
    Height = 146
    Caption = 'Camera Setting'
    TabOrder = 3
    object X: TPanel
      Left = 3
      Top = 16
      Width = 179
      Height = 26
      Caption = 'Camera ready Pos'
      Color = clHotLight
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clHighlightText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 0
    end
    object edtCameraStep: TEdit
      Left = 3
      Top = 102
      Width = 126
      Height = 26
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -15
      Font.Name = 'Tahoma'
      Font.Style = []
      NumbersOnly = True
      ParentFont = False
      TabOrder = 1
      Text = '0'
    end
    object Panel1: TPanel
      Left = 3
      Top = 75
      Width = 179
      Height = 26
      Caption = 'Focus Step'
      Color = clHotLight
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clHighlightText
      Font.Height = -11
      Font.Name = 'Tahoma'
      Font.Style = [fsBold]
      ParentBackground = False
      ParentFont = False
      TabOrder = 2
    end
    object edtCameraPos: TEdit
      Left = 3
      Top = 43
      Width = 127
      Height = 26
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -15
      Font.Name = 'Tahoma'
      Font.Style = []
      NumbersOnly = True
      ParentFont = False
      TabOrder = 3
      Text = '0'
    end
    object btnSetCameraPosition: TButton
      Left = 130
      Top = 42
      Width = 52
      Height = 27
      Caption = 'Set'
      TabOrder = 4
      OnClick = btnSetCameraPositionClick
    end
    object btnClear: TButton
      Left = 130
      Top = 102
      Width = 52
      Height = 27
      Caption = 'Clear'
      TabOrder = 5
      OnClick = btnClearClick
    end
  end
  object btnSetLinearPosition: TButton
    Left = 407
    Top = 317
    Width = 185
    Height = 36
    Caption = 'Set '
    TabOrder = 4
    OnClick = btnSetLinearPositionClick
  end
  object btnSaveList: TButton
    Left = 407
    Top = 353
    Width = 185
    Height = 36
    Caption = 'Save'
    TabOrder = 5
    OnClick = btnSaveListClick
  end
  object btnAdd: TButton
    Left = 586
    Top = 337
    Width = 46
    Height = 26
    Caption = 'Add'
    TabOrder = 6
    Visible = False
    OnClick = btnAddClick
  end
  object btnClose: TButton
    Left = 407
    Top = 442
    Width = 185
    Height = 41
    Caption = 'Close'
    TabOrder = 7
    OnClick = btnCloseClick
  end
  object tmrStageRoughness: TTimer
    Enabled = False
    Interval = 500
    OnTimer = tmrStageRoughnessTimer
    Left = 485
    Top = 241
  end
end
