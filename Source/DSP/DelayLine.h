/*
  ==============================================================================
    DelayLine.h
    
    Circular buffer delay line implementation for audio DSP.
    Features:
    - Per-channel delay buffers (stereo support)
    - Linear interpolation for fractional delays
    - No allocations during processing
    - Thread-safe for audio callback
  ==============================================================================
*/

#pragma once
#include <vector>
#include <cmath>

class DelayLine
{
public:
    DelayLine();
    ~DelayLine() = default;

    /**
     * Prepare the delay line for playback.
     * Must be called before processing.
     * 
     * @param sampleRate    The sample rate in Hz
     * @param maxDelayMs    Maximum delay time in milliseconds
     * @param numChannels   Number of audio channels (typically 2 for stereo)
     */
    void prepare(double sampleRate, float maxDelayMs, int numChannels);

    /**
     * Set the delay time in samples.
     * Supports fractional delay using linear interpolation.
     * 
     * @param delaySamples  Delay time in samples (can be fractional)
     */
    void setDelaySamples(float delaySamples);

    /**
     * Read a delayed sample from the specified channel.
     * Uses linear interpolation for fractional delays.
     * 
     * @param channel   Channel index (0 = left, 1 = right)
     * @return          Delayed sample value
     */
    float readSample(int channel);

    /**
     * Write a sample to the delay buffer for the specified channel.
     * 
     * @param channel   Channel index
     * @param sample    Sample value to write
     */
    void writeSample(int channel, float sample);

    /**
     * Clear all delay buffers (reset to silence).
     */
    void reset();

private:
    std::vector<std::vector<float>> delayBuffers; // One buffer per channel
    std::vector<int> writePositions;              // Write pointer per channel
    
    float delaySamples;     // Current delay time in samples (fractional)
    int maxDelaySamples;    // Maximum buffer size in samples
    double currentSampleRate;
    int numChannels;

    // Helper to wrap buffer indices
    inline int wrapIndex(int index, int bufferSize) const
    {
        while (index < 0)
            index += bufferSize;
        return index % bufferSize;
    }
};