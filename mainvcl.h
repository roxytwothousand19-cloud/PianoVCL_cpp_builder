//---------------------------------------------------------------------------

#ifndef mainvclH
#define mainvclH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <SHDocVw.hpp>


#include <Vcl.ExtCtrls.hpp>
#include <Vcl.OleCtrls.hpp>
#include <Vcl.Edge.hpp>
#include <Winapi.ActiveX.hpp>
#include <Winapi.WebView2.hpp>/
#include <Winapi.WebView2.hpp>
#include <Winapi.ActiveX.hpp>

#include <Winapi.WebView2.hpp>
#include <Vcl.OleCtrls.hpp>/---------------------------------------------------------------------------

#include "PianoKeyboard.h"
#include "ScopeBridge.h"

class TForm1 : public TForm
{
__published:	// IDE-managed Components
	TScrollBox *ScrollBox1;
	TRadioGroup *rgWaveform;
	TEdgeBrowser *ebOscilloscope;
	TPanel *Panel1;


	void __fastcall ebOscilloscopeCreateWebViewCompleted(TCustomEdgeBrowser *Sender,
		  HRESULT AResult);
private:	// User declarations
	ScopeBridge* FScopeBridge;
	ScopeBridge* pBridge;
public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
	void __fastcall BuildUI();
	void __fastcall LoadOscilloscoop();
	void __fastcall Init();

};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
