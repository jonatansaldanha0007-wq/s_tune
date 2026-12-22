#include "KeyDetector.h"
#include <array>
#include <cstdio>

using namespace mixaura;

static constexpr std::array<int, 16> majorSeq { 0,7,4,2,9,7,0,4,5,9,7,0,2,4,7,0 };
static constexpr std::array<int, 16> minorSeq { 0,7,3,10,5,7,0,3,8,10,7,0,5,3,7,0 };

int main() {
    int failures = 0;
    for (int key = 0; key < 12; ++key) {
        for (int minor = 0; minor < 2; ++minor) {
            KeyDetector detector;
            const auto& seq = minor ? minorSeq : majorSeq;
            for (int repeat = 0; repeat < 3; ++repeat) {
                for (int pc : seq) {
                    const float midi = 48.0f + (float) ((pc + key) % 12);
                    for (int i = 0; i < 30; ++i) detector.push(true, midi, 0.95f, 0.005);
                    for (int i = 0; i < 4; ++i) detector.push(false, midi, 0.0f, 0.005);
                }
            }
            const auto state = detector.getState();
            if (!state.confirmed || state.key != key || state.minor != (minor != 0)) {
                std::printf("FAIL key=%d minor=%d -> detected=%d minor=%d confidence=%.3f\n",
                    key, minor, state.key, state.minor ? 1 : 0, state.confidence);
                ++failures;
            }
        }
    }

    KeyDetector silence;
    for (int i = 0; i < 4000; ++i) silence.push(false, 60.0f, 0.0f, 0.005);
    if (silence.getState().confirmed) {
        std::puts("FAIL silence produced a confirmed key");
        ++failures;
    }

    // Uma tonalidade confirmada nao pode permanecer stale apos uma pausa longa.
    KeyDetector stale;
    for (int repeat = 0; repeat < 4; ++repeat) {
        for (int pc : majorSeq) {
            const float midi = 60.0f + (float) pc;
            for (int i = 0; i < 30; ++i) stale.push(true, midi, 0.95f, 0.005);
            for (int i = 0; i < 4; ++i) stale.push(false, midi, 0.0f, 0.005);
        }
    }
    if (!stale.getState().confirmed) { std::puts("FAIL setup did not confirm a key"); ++failures; }
    for (int i = 0; i < 500; ++i) stale.push(false, 60.0f, 0.0f, 0.005);
    if (stale.getState().confirmed || stale.getState().key != -1) {
        std::puts("FAIL stale key remained confirmed after 2.5 s silence"); ++failures;
    }

    // Uma nota isolada sustentada nao deve ser confundida com tonalidade.
    KeyDetector single;
    for (int i = 0; i < 2000; ++i) single.push(true, 60.0f, 0.98f, 0.005);
    if (single.getState().confirmed) { std::puts("FAIL single sustained note produced a key"); ++failures; }

    std::printf("KeyDetector: 24 tonalities + silence + stale-reset + single-note; failures=%d\n", failures);
    return failures == 0 ? 0 : 1;
}
