//---------------------------------------------------------------------------

#include <vcl.h>
#include <System.Math.hpp>
#pragma hdrstop

#include "PianoKeyboard.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

// per toon (0=C .. 11=B): is het een zwarte toets?
static const bool NOTE_IS_BLACK[12] =
{
	false, true, false, true, false, false, true, false, true, false, true, false
};

// naam van elke toon
static const char* NOTE_NAMES[12] =
{
	"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};

//---------------------------------------------------------------------------
__fastcall TPianoKeyboard::TPianoKeyboard(TComponent *Owner): TPanel(Owner),
	  FOctaves(4),
	  FStartOctave(2),
	  FWhiteKeyWidth(40),
	  FWhiteKeyHeight(220),
	  FBlackKeyWidth(26),
	  FBlackKeyHeight(130),
	  FKeyboardMargin(12)
{
	Color = clGray;
	ParentBackground = false;
	BevelOuter = bvLowered;
}
//---------------------------------------------------------------------------
__fastcall TPianoKeyboard::~TPianoKeyboard()
{
	// TPanel's destructor räumt die Child-Panels auf
}
//---------------------------------------------------------------------------
void __fastcall TPianoKeyboard::Loaded()
{
	TPanel::Loaded();
	BuildPiano();
}
//---------------------------------------------------------------------------
struct TBlackKeyInfo
{
	int X;
};
//---------------------------------------------------------------------------
void __fastcall TPianoKeyboard::BuildPiano()
{
	// Alle oude toetsen verwijderen
	FWhiteKeys.clear();
	FBlackKeys.clear();

	for (int i = this->ControlCount - 1; i >= 0; --i)
		this->Controls[i]->Free();

	const int totalNotes = FOctaves * 12;
	std::vector<TBlackKeyInfo> blackInfos;

	// -- Fase 1: witte toetsen eerst --
	int whiteIndex = 0;
	for (int n = 0; n < totalNotes; n++)
	{
		const int noteInOctave = n % 12;
		const int octave       = FStartOctave + n / 12;

		if (!NOTE_IS_BLACK[noteInOctave])
		{
			TPanel *key = new TPanel(this);
			key->Parent = this;
			key->SetBounds(
				FKeyboardMargin + whiteIndex * FWhiteKeyWidth,
				FKeyboardMargin,
				FWhiteKeyWidth,
				FWhiteKeyHeight);
			key->Color = clWhite;
			key->ParentBackground = false;
			key->BevelOuter = bvRaised;
			key->BevelWidth = 1;
			key->Font->Color = clGray;
			key->Font->Size = 8;
			key->Alignment = taCenter;
			key->Tag = 0; // witte toets

			if (noteInOctave == 0)
				key->Caption = AnsiString(NOTE_NAMES[noteInOctave]) + AnsiString(octave);

			key->OnMouseDown = KeyMouseDown;
			key->OnMouseUp = KeyMouseUp;

			FWhiteKeys.push_back(key);
			whiteIndex++;
		}
		else
		{
			TBlackKeyInfo info;
			FBlackKeyWidth = Floor((double)FWhiteKeyWidth * 2/3);
            FBlackKeyHeight = Floor((double)FWhiteKeyHeight * 2/3);

			info.X = FKeyboardMargin + whiteIndex * FWhiteKeyWidth - FBlackKeyWidth / 2;
			blackInfos.push_back(info);
		}
	}

	// -- Fase 2: zwarte toetsen erbovenop --
	for (size_t i = 0; i < blackInfos.size(); i++)
	{
		TPanel *key = new TPanel(this);
		key->Parent = this;
		key->SetBounds(blackInfos[i].X, FKeyboardMargin, FBlackKeyWidth, FBlackKeyHeight);
		key->Color = clBlack;
		key->ParentBackground = false;
		key->BevelOuter = bvRaised;
		key->BevelWidth = 1;
		key->Font->Color = clWhite;
		key->Tag = 1; // zwarte toets

		key->OnMouseDown = KeyMouseDown;
		key->OnMouseUp = KeyMouseUp;

		FBlackKeys.push_back(key);
	}

	// -- Component zelf passendes formaat geven --
	const int totalWidth  = FKeyboardMargin * 2 + whiteIndex * FWhiteKeyWidth;
	const int totalHeight = FKeyboardMargin * 2 + FWhiteKeyHeight;

	this->SetBounds(this->Left, this->Top, totalWidth, totalHeight);
}
//---------------------------------------------------------------------------
void __fastcall TPianoKeyboard::KeyMouseDown(TObject *Sender, TMouseButton Button,
	TShiftState Shift, int X, int Y)
{
	TPanel *key = dynamic_cast<TPanel*>(Sender);
	if (!key)
		return;

	key->Color = (key->Tag == 1) ? (TColor)clNavy : (TColor)clSkyBlue;
}
//---------------------------------------------------------------------------
void __fastcall TPianoKeyboard::KeyMouseUp(TObject *Sender, TMouseButton Button,
	TShiftState Shift, int X, int Y)
{
	TPanel *key = dynamic_cast<TPanel*>(Sender);
	if (!key)
		return;

	key->Color = (key->Tag == 1) ? (TColor)clBlack : (TColor)clWhite;
}
//---------------------------------------------------------------------------
