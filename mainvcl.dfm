object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'PianoVCL - piano (4 octaven, C2 - B5)'
  ClientHeight = 419
  ClientWidth = 769
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poScreenCenter
  TextHeight = 15
  object ScrollBox1: TScrollBox
    Left = 0
    Top = 247
    Width = 769
    Height = 172
    HorzScrollBar.Style = ssFlat
    VertScrollBar.Visible = False
    Align = alBottom
    TabOrder = 0
  end
  object rgWaveform: TRadioGroup
    Left = 0
    Top = 0
    Width = 344
    Height = 247
    Align = alClient
    Caption = 'Wave'
    Items.Strings = (
      'Block'
      'Saw'
      'Sinus')
    TabOrder = 1
  end
  object Panel1: TPanel
    Left = 344
    Top = 0
    Width = 425
    Height = 247
    Align = alRight
    Caption = 'Panel1'
    TabOrder = 2
    object ebOscilloscope: TEdgeBrowser
      Left = 1
      Top = 1
      Width = 423
      Height = 245
      Align = alClient
      TabOrder = 0
      AllowSingleSignOnUsingOSPrimaryAccount = False
      TargetCompatibleBrowserVersion = '137.0.3296.44'
      UserDataFolder = '%LOCALAPPDATA%\bds.exe.WebView2'
      OnCreateWebViewCompleted = ebOscilloscopeCreateWebViewCompleted
      ExplicitLeft = 6
      ExplicitTop = -4
    end
  end
end
