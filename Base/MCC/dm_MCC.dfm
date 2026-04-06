object dmMCC: TdmMCC
  OldCreateOrder = False
  OnDestroy = DataModuleDestroy
  Height = 150
  Width = 208
  object tmrMCC: TTimer
    Enabled = False
    Interval = 10
    OnTimer = tmrMCCTimer
    Left = 16
    Top = 16
  end
end
