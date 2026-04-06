object FrmFDCList: TFrmFDCList
  Left = 0
  Top = 0
  Caption = 'FDC List'
  ClientHeight = 647
  ClientWidth = 1026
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
  object Label1: TLabel
    Left = 24
    Top = 11
    Width = 122
    Height = 19
    Caption = 'FDC List Viewer'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -16
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object gridFDCList: TAdvStringGrid
    Left = 16
    Top = 40
    Width = 641
    Height = 551
    Cursor = crDefault
    DrawingStyle = gdsClassic
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Tahoma'
    Font.Style = []
    Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goEditing]
    ParentFont = False
    ScrollBars = ssBoth
    TabOrder = 0
    HoverRowCells = [hcNormal, hcSelected]
    OnCheckBoxClick = gridFDCListCheckBoxClick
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
  end
  object btnSave: TButton
    Left = 16
    Top = 597
    Width = 97
    Height = 42
    Caption = 'Save'
    TabOrder = 1
    OnClick = btnSaveClick
  end
  object btnLoad: TButton
    Left = 119
    Top = 597
    Width = 97
    Height = 42
    Caption = 'Load'
    TabOrder = 2
    OnClick = btnLoadClick
  end
  object btnClsoe: TButton
    Left = 790
    Top = 597
    Width = 97
    Height = 42
    Caption = 'Close'
    TabOrder = 3
    OnClick = btnClsoeClick
  end
  object btnAdd: TButton
    Left = 222
    Top = 597
    Width = 97
    Height = 42
    Caption = 'Add'
    TabOrder = 4
    OnClick = btnAddClick
  end
  object btnInsert: TButton
    Left = 325
    Top = 597
    Width = 97
    Height = 42
    Caption = 'Insert'
    TabOrder = 5
    OnClick = btnInsertClick
  end
  object btnDelete: TButton
    Left = 428
    Top = 597
    Width = 97
    Height = 42
    Caption = 'Delete'
    TabOrder = 6
    OnClick = btnDeleteClick
  end
  object GroupBox1: TGroupBox
    Left = 663
    Top = 8
    Width = 242
    Height = 169
    Caption = 'Option'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Arial'
    Font.Style = [fsBold]
    Font.Quality = fqDraft
    ParentFont = False
    TabOrder = 7
    object Label4: TLabel
      Left = 21
      Top = 88
      Width = 179
      Height = 19
      Caption = 'Color Monitoring Count'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -16
      Font.Name = 'Arial'
      Font.Style = [fsBold]
      Font.Quality = fqDraft
      ParentFont = False
    end
    object Label3: TLabel
      Left = 96
      Top = 49
      Width = 94
      Height = 16
      Caption = 'ex ) 24 -> 24:00'
    end
    object Label2: TLabel
      Left = 18
      Top = 24
      Width = 136
      Height = 19
      Caption = 'Count Reset Time'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -16
      Font.Name = 'Arial'
      Font.Style = [fsBold]
      Font.Quality = fqDraft
      ParentFont = False
    end
    object Label5: TLabel
      Left = 96
      Top = 116
      Width = 126
      Height = 16
      Caption = 'ex ) 3 : 3 '#51060#54616' Yellow'
    end
    object Label6: TLabel
      Left = 96
      Top = 132
      Width = 110
      Height = 16
      Caption = '            3 '#51060#49345' Red'
    end
    object edtColorMonitoringCount: TEdit
      Left = 16
      Top = 113
      Width = 58
      Height = 24
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -13
      Font.Name = 'Arial'
      Font.Style = []
      Font.Quality = fqDraft
      ParentFont = False
      TabOrder = 0
    end
    object edtCountResetTime: TEdit
      Left = 17
      Top = 49
      Width = 57
      Height = 24
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -13
      Font.Name = 'Arial'
      Font.Style = []
      Font.Quality = fqDraft
      ParentFont = False
      TabOrder = 1
    end
  end
end
