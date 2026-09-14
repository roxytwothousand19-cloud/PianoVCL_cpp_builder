//---------------------------------------------------------------------------

#include <vcl.h>
#include <math.h>
#include <System.IOUtils.hpp>

#pragma hdrstop

#include "mainvcl.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------

__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
// Forceer COM initialisatie voor WebView2
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	BuildUI();

	pBridge = new ScopeBridge();


	FScopeBridge = new ScopeBridge;

}

void __fastcall TForm1::BuildUI()
{
	TPianoKeyboard *piano = new TPianoKeyboard(Owner);

	piano->Parent = ScrollBox1;
	piano->Height = round(Height/2);
	piano->Octaves = 5;
	piano->StartOctave = 1;
	piano->WhiteKeyWidth = 30;
	piano->WhiteKeyHeight = 130;
	piano->Align = alClient;
	piano->BuildPiano();

	// Bouw de mapnaam netjes en uniek op
	//String folderName = L"EdgeData_" + IntToStr((NativeInt)GetCurrentProcessId());

    // TPath::Combine voegt zelf de schuine streep toe, gebruik GEEN backslash in folderName!
	//String appData = TPath::Combine(TPath::GetCachePath(), folderName);

	// Wijs het toe aan de browser
    //ebOscilloscope->UserDataFolder = appData;

	// Start de WebView
	ebOscilloscope->CreateWebView();

}

void __fastcall TForm1::LoadOscilloscoop()
{
	//hieronder moeten we opruimen
	//TResourceStream *svgstream = new TResourceStream((NativeInt)HInstance, "SvgOscilloscoop", RT_RCDATA);
	//TStringList *svgcontent = new TStringList();
	//svgcontent->LoadFromStream(svgstream);

	{  /* 2 verschillende methoden voor compound met automatisch opruimen
		  auto mag ook en vervangt: std::unique_ptr<TResourceStream>
		  gebruik auto voor kleine objecten die op de stack passen
	   */
		auto svgstream = std::make_unique<TResourceStream>((NativeInt)HInstance, "SvgOscilloscoop", RT_RCDATA);
		auto svgcontent = std::make_unique<TStringList>();
		//Let op! "auto" geeft objecten ipv de pointers. We moeten er nog even een pointer van maken
		//svgstream.get() DIT IS .get() ipv ...->get()
		svgcontent->LoadFromStream(svgstream.get());
		ebOscilloscope->NavigateToString(svgcontent->Text);

		IDispatch* disp = dynamic_cast<IDispatch*>(pBridge);
		//ebOscilloscope->DefaultInterface->AddHostObjectToScript(L"bridge", disp);
		ebOscilloscope->DefaultInterface->AddHostObjectToScript(L"bridge", (IDispatch*)FScopeBridge);

	   // objecten worden binnen dit compound netjes opgeruimd
	}

	//ebOscilloscope->NavigateToString("<>");

	//ebOscilloscope->NavigateToString(L"https://www.google.com");
}

//---------------------------------------------------------------------------
void __fastcall TForm1::ebOscilloscopeCreateWebViewCompleted(TCustomEdgeBrowser *Sender,
		  HRESULT AResult)
{
	if (SUCCEEDED(AResult)) {
		// De browser is nu pas écht klaar voor gebruik!
		//ebOscilloscope->Navigate(L"https://www.google.com");
		LoadOscilloscoop();
		//

	} else {
		// Mocht het toch misgaan, zie je hier de exacte Windows-foutcode
		ShowMessage(L"WebView2 kon niet starten. HRESULT: 0x" + IntToHex((int)AResult, 8));
	}
}
//---------------------------------------------------------------------------


