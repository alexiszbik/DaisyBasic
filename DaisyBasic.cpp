#include "daisy_seed.h"

#include "DSP.h"

using namespace daisy;

DaisySeed hw;
DSP dsp;

void AudioCallback(AudioHandle::InputBuffer,
                   AudioHandle::OutputBuffer out,
                   size_t size)
{
    dsp.process(out, size);
}

int main(void)
{
    hw.Init();
    float sampleRate = hw.AudioSampleRate();

    dsp.init(sampleRate);
    
    hw.StartAudio(AudioCallback);

    bool led_on = false;
    while(1)
    {
        led_on = !led_on;
        hw.SetLed(led_on);
        System::Delay(500);
    }
}
