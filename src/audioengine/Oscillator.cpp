//---------------------------------------------------------------------------

#pragma hdrstop

#include "Oscillator.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

#include <vector>
#include <cmath>

// Constructor (geen default argumenten herhalen hier!)
Oscillator::Oscillator(float sr)
    : sampleRate(sr), phase(0.0f), frequency(440.0f), waveType(WaveformType::Sine) {
}

void Oscillator::setFrequency(float freq) {
    frequency = freq;
}

void Oscillator::setWaveform(WaveformType type) {
    waveType = type;
}

void Oscillator::setSampleRate(float sr) {
    sampleRate = sr;
}

// Genereert 1 losse sample voor de audio stream
float Oscillator::getNextSample() {
    float sample = 0.0f;
    const float PI = 3.14159265f;

    switch (waveType) {
        case WaveformType::Sine:
            sample = std::sin(phase);
            break;
        case WaveformType::Sawtooth:
            sample = (2.0f * phase / (2.0f * PI)) - 1.0f;
            break;
        case WaveformType::Square:
            sample = (phase < PI) ? 1.0f : -1.0f;
            break;
        case WaveformType::Triangle:
            sample = 1.0f - 2.0f * std::abs((phase / PI) - 1.0f);
            break;
    }

    // Fase verhogen voor de volgende sample
    phase += (2.0f * PI * frequency) / sampleRate;
    if (phase >= 2.0f * PI) {
        phase -= 2.0f * PI;
    }

    return sample;
}

// AFTAPPUT (SCOPE TAP) voor de SVG Oscilloscope
std::vector<float> Oscillator::generateScopeBuffer(size_t pointCount) {
    std::vector<float> points(pointCount);
    float tempPhase = 0.0f;
    const float PI = 3.14159265f;
    float phaseStep = (2.0f * PI) / static_cast<float>(pointCount);

    for (size_t i = 0; i < pointCount; ++i) {
        switch (waveType) {
            case WaveformType::Sine:
                points[i] = std::sin(tempPhase);
                break;
            case WaveformType::Sawtooth:
                points[i] = (2.0f * tempPhase / (2.0f * PI)) - 1.0f;
                break;
            case WaveformType::Square:
                points[i] = (tempPhase < PI) ? 1.0f : -1.0f;
                break;
            case WaveformType::Triangle:
                points[i] = 1.0f - 2.0f * std::abs((tempPhase / PI) - 1.0f);
                break;
        }
        tempPhase += phaseStep;
    }

    return points;
}
