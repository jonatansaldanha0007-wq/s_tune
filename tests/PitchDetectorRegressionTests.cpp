#include "PitchDetector.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>

namespace {
constexpr double kSampleRate = 48000.0;
constexpr double kPi = 3.14159265358979323846;

struct DetectionStats {
    int voiced = 0;
    int octaveErrors = 0;
    double worstCents = 0.0;
    double minConfidence = 1.0;
};

template <typename Frequency, typename Harmonics>
DetectionStats analyseSignal(Frequency frequencyAt, Harmonics harmonicsAt, double seconds,
                             double noiseAmplitude = 0.0, double transitionPeriod = 0.0,
                             float threshold = 0.172f) {
    const int count = (int) (seconds * kSampleRate);
    std::vector<float> signal((size_t) count);
    double phase = 0.0;
    uint32_t random = 0x71a9u;
    for (int i = 0; i < count; ++i) {
        const double f0 = frequencyAt((double) i / kSampleRate);
        phase += f0 / kSampleRate;
        const auto amplitudes = harmonicsAt((double) i / kSampleRate);
        double sample = 0.0;
        for (size_t h = 0; h < amplitudes.size(); ++h)
            sample += amplitudes[h] * std::sin(2.0 * kPi * (double) (h + 1) * phase);
        random ^= random << 13;
        random ^= random >> 17;
        random ^= random << 5;
        const float noise = ((float) (random & 0xffffu) / 32767.5f - 1.0f) * (float) noiseAmplitude;
        signal[(size_t) i] = (float) sample + noise;
    }

    mixaura::PitchDetector detector;
    detector.allocate(kSampleRate, 50.0f);
    detector.configure(kSampleRate, 50.0f, 1100.0f);
    DetectionStats stats;
    const size_t frameSize = (size_t) detector.frameSize();
    int octaveDiagnostics = 0;
    for (size_t start = frameSize; start + frameSize < signal.size(); start += 240) {
        const auto result = detector.analyse(signal.data() + start - frameSize, threshold);
        if (!result.voiced) continue;
        const double frameCentre = (double) start - 0.5 * (double) frameSize;
        if (transitionPeriod > 0.0) {
            double sinceTransition = std::fmod(frameCentre / kSampleRate, transitionPeriod);
            if (sinceTransition < 0.0) sinceTransition += transitionPeriod;
            if (sinceTransition < 0.045) continue;
        }
        ++stats.voiced;
        stats.minConfidence = std::min(stats.minConfidence, (double) result.confidence);
        const double expected = frequencyAt(frameCentre / kSampleRate);
        const double cents = std::abs(1200.0 * std::log2(result.frequency / expected));
        stats.worstCents = std::max(stats.worstCents, cents);
        if (cents > 600.0) {
            ++stats.octaveErrors;
            if (octaveDiagnostics++ < 10)
                std::printf("  octave at %.3fs expected=%.2fHz detected=%.2fHz conf=%.3f\n",
                            frameCentre / kSampleRate, expected, result.frequency, result.confidence);
        }
    }
    return stats;
}

void report(const char* label, const DetectionStats& stats) {
    std::printf("%-28s voiced=%4d octave=%3d worst=%7.2f cents minConf=%.3f\n",
                label, stats.voiced, stats.octaveErrors, stats.worstCents, stats.minConfidence);
}
}

int main() {
    const auto sustained = analyseSignal(
        [](double) { return 146.832; },
        [](double) { return std::array<double, 6> { 0.06, 0.32, 0.50, 0.25, 0.12, 0.06 }; }, 1.5);
    const auto vibratoAndTimbre = analyseSignal(
        [](double t) { return 196.0 * std::exp2(0.35 * std::sin(2.0 * kPi * 5.2 * t) / 12.0); },
        [](double t) {
            const double mix = 0.5 + 0.5 * std::sin(2.0 * kPi * 0.7 * t);
            return std::array<double, 6> { 0.12 - 0.08 * mix, 0.18 + 0.28 * mix,
                                           0.48 - 0.12 * mix, 0.18, 0.08, 0.04 };
        }, 3.0);
    const auto fastTransitions = analyseSignal(
        [](double t) {
            const int note = (int) (t / 0.16) % 8;
            constexpr double frequencies[] { 110.0, 164.814, 220.0, 293.665,
                                               196.0, 329.628, 146.832, 261.626 };
            return frequencies[note];
        },
        [](double t) {
            const double mix = (int) (t / 0.16) % 2 ? 0.82 : 0.18;
            return std::array<double, 6> { 0.18 * (1.0 - mix), 0.08 + 0.38 * mix,
                                           0.32 + 0.15 * mix, 0.28, 0.13, 0.07 };
        }, 3.0, 0.0, 0.16);
    const auto hardTuneThresholdTransitions = analyseSignal(
        [](double t) {
            const int note = (int) (t / 0.16) % 8;
            constexpr double frequencies[] { 110.0, 164.814, 220.0, 293.665,
                                               196.0, 329.628, 146.832, 261.626 };
            return frequencies[note];
        },
        [](double t) {
            const double mix = (int) (t / 0.16) % 2 ? 0.82 : 0.18;
            return std::array<double, 6> { 0.18 * (1.0 - mix), 0.08 + 0.38 * mix,
                                           0.32 + 0.15 * mix, 0.28, 0.13, 0.07 };
        }, 3.0, 0.0, 0.16, 0.132f);
    const auto lowConfidence = analyseSignal(
        [](double) { return 220.0; },
        [](double) { return std::array<double, 6> { 0.07, 0.12, 0.10, 0.08, 0.05, 0.03 }; },
        1.5, 0.15);
    const auto noiseOnly = analyseSignal(
        [](double) { return 220.0; },
        [](double) { return std::array<double, 6> {}; },
        1.0, 0.15);

    report("Sustained harmonic-rich F3", sustained);
    report("Vibrato + moving timbre", vibratoAndTimbre);
    report("Fast notes, natural tracking", fastTransitions);
    report("Fast notes, hard tracking", hardTuneThresholdTransitions);
    report("Low-confidence noisy A3", lowConfidence);
    report("Unpitched broadband noise", noiseOnly);

    const bool sustainedOk = sustained.voiced > 100 && sustained.octaveErrors == 0
        && sustained.worstCents < 35.0;
    const bool vibratoOk = vibratoAndTimbre.voiced > 200 && vibratoAndTimbre.octaveErrors == 0
        && vibratoAndTimbre.worstCents < 50.0;
    const bool transitionsOk = fastTransitions.voiced > 100 && fastTransitions.octaveErrors == 0
        && hardTuneThresholdTransitions.voiced > 100 && hardTuneThresholdTransitions.octaveErrors == 0;
    const bool noiseOk = lowConfidence.octaveErrors == 0
        && (lowConfidence.voiced == 0 || lowConfidence.worstCents < 80.0)
        && noiseOnly.voiced == 0;
    std::printf("Pitch detector regression: %s\n",
                sustainedOk && vibratoOk && transitionsOk && noiseOk ? "PASS" : "FAIL");
    return sustainedOk && vibratoOk && transitionsOk && noiseOk ? 0 : 1;
}
