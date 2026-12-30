// Measures what the delay actually does. Prints one line per check and fails if any is wrong.
#include "../Source/DSP/DelayEngine.h"
#include <cstdio>
#include <functional>

static int failures = 0;
static void check (bool ok, const char* what, double a, double b = 0) { std::printf ("%s  %s (%.4g, %.4g)\n", ok ? "PASS" : "FAIL", what, a, b); failures += ! ok; }

using Audio = juce::AudioBuffer<float>;
static Audio run (Audio a, DelayEngine::Settings s, double rate = 48000, std::function<void (int, DelayEngine::Settings&)> move = {})
{
    DelayEngine e; e.prepare (rate);
    for (int at = 0; at < a.getNumSamples(); at += 256)
    {
        if (move) move (at, s);
        Audio part (a.getArrayOfWritePointers(), a.getNumChannels(), at, juce::jmin (256, a.getNumSamples() - at));
        e.process (part, s);
    }
    return a;
}
static Audio click (int channels, int length) { Audio a (channels, length); a.clear(); for (int c = 0; c < channels; ++c) a.setSample (c, 0, 1.0f); return a; }
static float peak (const Audio& a, int c, int from, int n) { return a.getMagnitude (c, from, juce::jmin (n, a.getNumSamples() - from)); }
static int where (const Audio& a, int c, int from, int n) { int best = from; for (int i = from; i < from + n; ++i) if (std::abs (a.getSample (c, i)) > std::abs (a.getSample (c, best))) best = i; return best; }

int main()
{
    DelayEngine::Settings clean; clean.timeMs = 250; clean.feedback = 0.5f; clean.mix = 1.0f;

    for (double rate : { 44100.0, 48000.0, 96000.0 })
    {
        const auto a = run (click (2, (int) rate), clean, rate);
        const int gap = (int) (rate / 4);
        check (where (a, 0, gap / 2, gap) == gap && where (a, 0, gap * 3 / 2, gap) == gap * 2, "repeats land on the exact sample", where (a, 0, gap / 2, gap), gap);
        check (std::abs (peak (a, 0, gap * 2 - 5, 10) / peak (a, 0, gap - 5, 10) - 0.5f) < 0.02f, "each repeat is half the last at 50% feedback", peak (a, 0, gap * 2 - 5, 10) / peak (a, 0, gap - 5, 10));
    }
    {
        auto s = clean; s.pingPong = true;
        const auto a = run (click (2, 48000), s);
        check (peak (a, 0, 11900, 200) > 0.9f && peak (a, 1, 11900, 200) < 0.01f, "ping pong: first repeat on the left only", peak (a, 0, 11900, 200), peak (a, 1, 11900, 200));
        check (peak (a, 1, 23900, 200) > 0.4f && peak (a, 0, 23900, 200) < 0.01f, "ping pong: second repeat on the right only", peak (a, 1, 23900, 200), peak (a, 0, 23900, 200));
    }
    {
        Audio a (2, 96000);
        for (int i = 0; i < 96000; ++i) for (int c = 0; c < 2; ++c) a.setSample (c, i, 0.5f * std::sin ((float) i * 0.05f));
        auto moving = run (a, clean, 48000, [] (int at, DelayEngine::Settings& s) { s.timeMs = 250.0f + 150.0f * std::sin ((float) at * 0.0002f); });
        float apart = 0; for (int i = 0; i < 96000; ++i) apart = juce::jmax (apart, std::abs (moving.getSample (0, i) - moving.getSample (1, i)));
        check (apart == 0.0f, "left and right stay together while Time moves", apart);

        auto s = clean; s.feedback = 0;
        const auto jump = run (a, s, 48000, [] (int at, DelayEngine::Settings& v) { v.timeMs = at < 48000 ? 250.0f : 700.0f; });
        float step = 0; for (int i = 40000; i < 60000; ++i) step = juce::jmax (step, std::abs (jump.getSample (0, i) - jump.getSample (0, i - 1)));
        check (step < 0.05f, "no click when Time jumps (largest step, loudest normal step 0.025)", step);
    }
    {
        auto s = clean; s.timeMs = 6000;
        const auto a = run (click (2, 48000 * 7), s);
        check (where (a, 0, 48000, 48000 * 6 - 1) == 288000, "a six second gap is really six seconds", where (a, 0, 48000, 48000 * 6 - 1) / 48000.0);
    }
    {
        auto s = clean; s.dark = 0.6f; s.feedback = 0.9f;
        const auto a = run (click (2, 96000), s);
        const auto brightness = [&] (int from) { float d = 0, e = 0; for (int i = from; i < from + 600; ++i) { const float x = a.getSample (0, i), y = a.getSample (0, i - 1); d += (x - y) * (x - y); e += x * x; } return d / e; };
        check (brightness (11990) > 2.0f * brightness (47990), "Dark: the fourth repeat is duller than the first", brightness (11990), brightness (47990));
    }
    {
        Audio a (2, 48000 * 20); juce::Random r (3);
        for (int i = 0; i < a.getNumSamples(); ++i) for (int c = 0; c < 2; ++c) a.setSample (c, i, i < 48000 * 4 ? r.nextFloat() * 2 - 1 : 0.0f);
        for (float wear : { 0.0f, 1.0f })
        {
            auto s = clean; s.feedback = 0.95f; s.wear = wear; s.timeMs = 90;
            const auto b = run (a, s);
            check (std::isfinite (b.getMagnitude (0, b.getNumSamples())) && b.getMagnitude (48000 * 19, 48000) < 0.05f * b.getMagnitude (0, 48000 * 4), "highest feedback dies away and never runs off", b.getMagnitude (0, 48000 * 4), b.getMagnitude (48000 * 19, 48000));
        }
    }
    {
        Audio a (2, 48000 * 4); for (int i = 0; i < a.getNumSamples(); ++i) for (int c = 0; c < 2; ++c) a.setSample (c, i, 0.2f * std::sin ((float) i * 0.1308997f));
        auto s = clean; s.feedback = 0;
        const auto drift = [&] (float wear) { s.wear = wear; const auto b = run (a, s); int low = 1 << 20, high = 0, lastUp = 0; for (int i = 48000; i < b.getNumSamples(); ++i) if (b.getSample (0, i - 1) < 0 && b.getSample (0, i) >= 0) { if (lastUp > 0) { low = juce::jmin (low, i - lastUp); high = juce::jmax (high, i - lastUp); } lastUp = i; } return high - low; };
        check (drift (0) <= 1 && drift (1) > drift (0), "Wear wobbles the pitch, and none leaves it alone", drift (1), drift (0));
    }
    {
        const auto a = run (click (1, 48000), clean);
        check (where (a, 0, 6000, 12000) == 12000, "works on a mono track", where (a, 0, 6000, 12000));
        auto s = clean; s.mix = 0; const auto b = run (click (2, 4800), s);
        check (std::abs (b.getSample (0, 0) - 1.0f) < 1e-5f && peak (b, 0, 1, 4700) < 1e-5f, "Mix at zero leaves the sound untouched", b.getSample (0, 0));
    }
    std::printf ("%d failed\n", failures);
    return failures;
}
