#include "DSP.h"


void DSP::init(float sampleRate) {
    const float kFrequencyHz = 440.0f;
    const float kAmplitude = 0.5f;

    oscillator.Init(sampleRate);
    oscillator.SetWaveform(daisysp::Oscillator::WAVE_SIN);
    oscillator.SetFreq(kFrequencyHz);
    oscillator.SetAmp(kAmplitude);
}

void DSP::process(float** output, size_t size)
{
    for (size_t i = 0; i < size; ++i)
    {
        const float sample = oscillator.Process();
        output[0][i] = sample;
        output[1][i] = sample;
    }
}
