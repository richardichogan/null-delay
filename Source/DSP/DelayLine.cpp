/*
  ==============================================================================
    DelayLine.cpp
    
    Implementation of circular buffer delay line with linear interpolation.
  ==============================================================================
*/

#include "DelayLine.h"
#include <algorithm>

DelayLine::DelayLine()
    : delaySamples(0.0f)
    , maxDelaySamples(0)
    , currentSampleRate(44100.0)
    , numChannels(0)
{
}

void DelayLine::prepare(double sampleRate, float maxDelayMs, int channels)
{
    currentSampleRate = sampleRate;
    numChannels = channels;
    
    // Calculate buffer size with safety margin
    maxDelaySamples = static_cast<int>(std::ceil(maxDelayMs * 0.001f * sampleRate)) + 1;
    
    // Allocate delay buffers for each channel
    delayBuffers.clear();
    delayBuffers.resize(numChannels);
    
    writePositions.clear();
    writePositions.resize(numChannels, 0);
    
    for (int ch = 0; ch < numChannels; ++ch)
    {
        delayBuffers[ch].resize(maxDelaySamples, 0.0f);
    }
    
    // Initialize delay to a safe value
    delaySamples = 1.0f;
}

void DelayLine::setDelaySamples(float samples)
{
    // Clamp to valid range
    delaySamples = std::max(1.0f, std::min(samples, static_cast<float>(maxDelaySamples - 1)));
}

float DelayLine::readSample(int channel)
{
    if (channel >= numChannels || maxDelaySamples == 0)
        return 0.0f;
    
    const auto& buffer = delayBuffers[channel];
    const int writePos = writePositions[channel];
    
    // Calculate read position (fractional)
    float readPosFloat = writePos - delaySamples;
    
    // Wrap to buffer bounds
    while (readPosFloat < 0.0f)
        readPosFloat += maxDelaySamples;
    
    // Linear interpolation
    int readPos1 = static_cast<int>(std::floor(readPosFloat));
    int readPos2 = (readPos1 + 1) % maxDelaySamples;
    float fraction = readPosFloat - readPos1;
    
    readPos1 = readPos1 % maxDelaySamples;
    
    float sample1 = buffer[readPos1];
    float sample2 = buffer[readPos2];
    
    // Interpolate
    return sample1 + fraction * (sample2 - sample1);
}

void DelayLine::writeSample(int channel, float sample)
{
    if (channel >= numChannels || maxDelaySamples == 0)
        return;
    
    auto& buffer = delayBuffers[channel];
    int& writePos = writePositions[channel];
    
    // Write sample
    buffer[writePos] = sample;
    
    // Advance write pointer with wrap-around
    writePos = (writePos + 1) % maxDelaySamples;
}

void DelayLine::reset()
{
    for (auto& buffer : delayBuffers)
    {
        std::fill(buffer.begin(), buffer.end(), 0.0f);
    }
    
    std::fill(writePositions.begin(), writePositions.end(), 0);
}