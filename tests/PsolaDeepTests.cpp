#include "PsolaShifter.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

using mixaura::PsolaShifter;
static constexpr int kRate = 48000;
static constexpr int kLatency = 1924;
static constexpr int kMaxPeriod = 960;

static std::vector<float> render(const std::vector<float>& input, const std::vector<int>& blocks,
                                 float ratio, float period) {
    PsolaShifter shifter;
    shifter.allocate(16384, kMaxPeriod);
    shifter.setLatency(kLatency);
    shifter.reset();
    std::vector<float> output(input.size());
    size_t pos = 0, blockIndex = 0;
    while (pos < input.size()) {
        const int count = std::min<int>(blocks[blockIndex++ % blocks.size()],
                                        (int)(input.size() - pos));
        for (int i = 0; i < count; ++i)
            output[pos + (size_t)i] = shifter.process(input[pos + (size_t)i], period, ratio);
        pos += (size_t)count;
    }
    return output;
}

int main() {
    constexpr int count = kRate * 2;
    std::vector<float> input((size_t)count);
    double phase = 0.0;
    for (int i = 0; i < count; ++i) {
        phase += 2.0 * 3.141592653589793 * 220.0 / kRate;
        input[(size_t)i] = (float)(0.30 * std::sin(phase) + 0.07 * std::sin(2.0 * phase)
                                  + 0.02 * std::sin(3.0 * phase));
    }

    const auto unity = render(input, {256}, 1.0f, (float)kRate / 220.0f);
    double errorEnergy = 0.0, referenceEnergy = 0.0;
    for (int i = 3000; i < count; ++i) {
        const double error = unity[(size_t)i] - input[(size_t)(i - kLatency)];
        errorEnergy += error * error;
        const double reference = input[(size_t)(i - kLatency)];
        referenceEnergy += reference * reference;
    }
    const double nullRms = std::sqrt(errorEnergy / (count - 3000));
    const double referenceRms = std::sqrt(referenceEnergy / (count - 3000));
    const bool unityOk = nullRms < 1.0e-5 && referenceRms > 0.05;
    std::printf("%s unity reconstruction: null RMS=%.10f signal RMS=%.6f\n",
                unityOk ? "PASS" : "FAIL", nullRms, referenceRms);

    const auto blocksA = render(input, {1}, 1.35f, (float)kRate / 220.0f);
    const auto blocksB = render(input, {127}, 1.35f, (float)kRate / 220.0f);
    double partitionEnergy = 0.0;
    for (int i = 3000; i < count; ++i) {
        const double d = blocksA[(size_t)i] - blocksB[(size_t)i];
        partitionEnergy += d * d;
    }
    const double partitionRms = std::sqrt(partitionEnergy / (count - 3000));
    const bool partitionOk = partitionRms < 1.0e-7;
    std::printf("%s block partition invariance: RMS difference=%.12f\n",
                partitionOk ? "PASS" : "FAIL", partitionRms);

    PsolaShifter silence;
    silence.allocate(16384, kMaxPeriod);
    silence.setLatency(kLatency);
    silence.reset();
    bool silenceFinite = true;
    for (int i = 0; i < count; ++i) {
        const float y = silence.process(0.0f, 220.0f, 1.7f);
        silenceFinite = silenceFinite && std::isfinite(y) && std::abs(y) < 1.0e-8f;
    }
    std::printf("%s silence/noise-floor stability\n", silenceFinite ? "PASS" : "FAIL");
    return unityOk && partitionOk && silenceFinite ? 0 : 1;
}
