#include "DSP.h"

#include "RtAudio.h"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <thread>
#include <vector>

namespace
{
constexpr unsigned int kChannels     = 2;
constexpr unsigned int kBufferFrames = 512;

DSP                 g_dsp;
std::atomic<bool>   g_running{true};

void onSignal(int)
{
    g_running = false;
}

int audioCallback(void* outputBuffer,
                  void* /*inputBuffer*/,
                  unsigned int nBufferFrames,
                  double /*streamTime*/,
                  RtAudioStreamStatus status,
                  void* /*userData*/)
{
    if(status)
    {
        std::fprintf(stderr, "RtAudio stream status flags: %d\n", status);
    }

    thread_local std::vector<float> left;
    thread_local std::vector<float> right;
    if(left.size() < nBufferFrames)
    {
        left.resize(nBufferFrames);
        right.resize(nBufferFrames);
    }

    float* planar[kChannels] = {left.data(), right.data()};
    g_dsp.process(planar, nBufferFrames);

    auto* out = static_cast<float*>(outputBuffer);
    for(unsigned int i = 0; i < nBufferFrames; ++i)
    {
        out[i * kChannels]     = left[i];
        out[i * kChannels + 1] = right[i];
    }

    return 0;
}
} // namespace

int main()
{
    std::signal(SIGINT, onSignal);
#ifndef _WIN32
    std::signal(SIGTERM, onSignal);
#endif

    RtAudio audio;
    if(audio.getDeviceCount() < 1)
    {
        std::fprintf(stderr, "No audio output devices found.\n");
        return 1;
    }

    unsigned int device = audio.getDefaultOutputDevice();
    const double sampleRate = audio.getDeviceInfo(device).preferredSampleRate;

    RtAudio::StreamParameters params;
    params.deviceId     = device;
    params.nChannels    = kChannels;
    params.firstChannel = 0;

    unsigned int bufferFrames = kBufferFrames;
    if(audio.openStream(&params, nullptr, RTAUDIO_FLOAT32, sampleRate, &bufferFrames, &audioCallback) !=
       RTAUDIO_NO_ERROR)
    {
        std::fprintf(stderr, "RtAudio open error: %s\n", audio.getErrorText().c_str());
        return 1;
    }

    g_dsp.init(static_cast<float>(sampleRate));

    if(audio.startStream() != RTAUDIO_NO_ERROR)
    {
        std::fprintf(stderr, "RtAudio start error: %s\n", audio.getErrorText().c_str());
        return 1;
    }

    std::printf("DaisyBasic simulation — %.0f Hz, device %u (%s)\n",
                sampleRate,
                device,
                audio.getDeviceInfo(device).name.c_str());
    std::printf("Playing DSP output. Press Ctrl+C to stop.\n");

    while(g_running && audio.isStreamRunning())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    if(audio.isStreamRunning())
    {
        audio.stopStream();
    }
    audio.closeStream();

    return 0;
}