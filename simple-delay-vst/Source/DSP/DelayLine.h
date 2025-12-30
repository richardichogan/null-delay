class DelayLine
{
public:
    DelayLine(int maxDelayTime, double sampleRate);
    ~DelayLine();

    void setDelayTime(float delayTime);
    void setFeedback(float feedback);
    void setMix(float mix);
    void setOutputGain(float gain);

    void processBlock(float* input, float* output, int numSamples);

private:
    void updateDelayBufferSize();

    int maxDelayTimeInSamples;
    double sampleRate;
    float* delayBuffer;
    int writeIndex;
    int delayTimeInSamples;
    float feedback;
    float mix;
    float outputGain;

    // Prevent denormal numbers
    struct ScopedNoDenormals
    {
        ScopedNoDenormals();
        ~ScopedNoDenormals();
    };
};