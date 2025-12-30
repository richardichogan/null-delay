#include "DelayLine.h"

DelayLine::DelayLine(int maxDelayTime, double sampleRate)
    : maxDelayTimeInSamples(maxDelayTime * sampleRate / 1000.0),
      sampleRate(sampleRate),
      writeIndex(0)
{
    delayBuffer.resize(maxDelayTimeInSamples);
}

void DelayLine::setDelayTime(double delayTimeInMs)
{
    delayTimeInSamples = static_cast<int>(delayTimeInMs * sampleRate / 1000.0);
    if (delayTimeInSamples > maxDelayTimeInSamples)
        delayTimeInSamples = maxDelayTimeInSamples;
}

void DelayLine::process(const float* input, float* output, int numSamples, float feedback, float mix)
{
    for (int i = 0; i < numSamples; ++i)
    {
        float delayedSample = delayBuffer[readIndex];
        float currentSample = input[i];

        // Apply feedback
        delayBuffer[writeIndex] = currentSample + (delayedSample * feedback);

        // Mix dry and wet signals
        output[i] = (currentSample * (1.0f - mix)) + (delayedSample * mix);

        // Update read and write indices
        writeIndex = (writeIndex + 1) % maxDelayTimeInSamples;
        readIndex = (writeIndex - delayTimeInSamples + maxDelayTimeInSamples) % maxDelayTimeInSamples;
    }
}

void DelayLine::reset()
{
    std::fill(delayBuffer.begin(), delayBuffer.end(), 0.0f);
    writeIndex = 0;
    readIndex = 0;
}