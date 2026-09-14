//---------------------------------------------------------------------------

#ifndef oscillatorH
#define oscillatorH
//---------------------------------------------------------------------------


#include <vector>

// De beschikbare golfvormen
enum class WaveformType {
	Sine,
	Sawtooth,
	Square,
	Triangle
};

class Oscillator {
private:
	float sampleRate;
	float phase;
	float frequency;
	WaveformType waveType;

public:
	// Constructor met een standaard sample rate van 44.1 kHz
	Oscillator(float sr = 44100.0f);

	// Setters
	void setFrequency(float freq);
	void setWaveform(WaveformType type);
	void setSampleRate(float sr);

	// Getters
	float getFrequency() const { return frequency; }
	WaveformType getWaveform() const { return waveType; }

	// Berekent de volgende sample voor de audio-callback
	float getNextSample();

	// Aftappunt: genereert 1 cyclus van de golfvorm voor de SVG
	std::vector<float> generateScopeBuffer(size_t pointCount);
};
#endif
