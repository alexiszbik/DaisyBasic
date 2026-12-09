#pragma once

#include "daisysp.h"

#include <cstddef>

class DSP
{
public:
    void init(float sampleRate);
    void process(float** output, size_t size);

private:
    daisysp::Oscillator oscillator;
    
};
