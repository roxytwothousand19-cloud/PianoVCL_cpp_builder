//---------------------------------------------------------------------------

#ifndef PianoKeyboardH
#define PianoKeyboardH
//---------------------------------------------------------------------------
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.Graphics.hpp>
#include <vector>
//---------------------------------------------------------------------------
class TPianoKeyboard : public TPanel
{
private:
	std::vector<TPanel*> FWhiteKeys;
	std::vector<TPanel*> FBlackKeys;

	int FOctaves;
	int FStartOctave;
	int FWhiteKeyWidth;
	int FWhiteKeyHeight;
	int FBlackKeyWidth;
	int FBlackKeyHeight;
	int FKeyboardMargin;


	void __fastcall KeyMouseDown(TObject *Sender, TMouseButton Button,
		TShiftState Shift, int X, int Y);
	void __fastcall KeyMouseUp(TObject *Sender, TMouseButton Button,
		TShiftState Shift, int X, int Y);

protected:
	void __fastcall Loaded();

public:
	__fastcall TPianoKeyboard(TComponent *Owner);
	__fastcall ~TPianoKeyboard();

	__property int Octaves           = { read = FOctaves,        write = FOctaves };
	__property int StartOctave       = { read = FStartOctave,    write = FStartOctave };
	__property int WhiteKeyWidth     = { read = FWhiteKeyWidth,  write = FWhiteKeyWidth };
	__property int WhiteKeyHeight    = { read = FWhiteKeyHeight, write = FWhiteKeyHeight };
	__property int KeyboardMargin    = { read = FKeyboardMargin, write = FKeyboardMargin };
	void __fastcall BuildPiano();
};
//---------------------------------------------------------------------------
#endif
