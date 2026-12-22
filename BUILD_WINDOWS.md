# Compilação Windows x64 — SONIVEX MixAura AT 007

Este repositório gera **um único VST3**. O botão da interface alterna entre AO VIVO e QUALIDADE MÁXIMA; não há dois plugins/produtos separados.

## Dependências

- Windows 10/11 x64.
- Visual Studio 2022 com Desktop development with C++.
- CMake 3.22 ou superior.
- JUCE 8.0.4. O CMake baixa essa versão automaticamente. Para usar uma cópia local, configure `-DJUCE_DIR=C:/caminho/JUCE`.

## Build VST3 Release

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DMIXAURA_BUILD_PLUGIN=ON
cmake --build build --config Release --parallel
```

O VST3 é gerado em:

```text
build/MixAuraAutoTune007_artefacts/Release/VST3/SONIVEX MixAura AT 007.vst3
```

## Testes DSP sem JUCE

```powershell
cmake -S . -B build-dsp -G Ninja -DCMAKE_BUILD_TYPE=Release -DMIXAURA_BUILD_PLUGIN=OFF -DMIXAURA_ENABLE_SLOW_TESTS=OFF
cmake --build build-dsp --parallel 2
ctest --test-dir build-dsp --output-on-failure
```

A suíte extensa `engine_tests` é separada porque pode levar vários minutos. A workflow Windows executa o CTest rápido, incluindo o teste de latência, e executa o fuzz determinístico separadamente para manter o CTest rápido previsível.

## Modos e latência

- AO VIVO: aproximadamente 24,9 ms em 44,1/48 kHz; notas abaixo de 80,5 Hz passam sem correção para preservar a integridade do áudio.
- QUALIDADE MÁXIMA: aproximadamente 34,9 ms; mantém detecção até 57,5 Hz e é recomendado para vozes graves e renderização.
- Alterne antes de iniciar a reprodução para que o host atualize a compensação de latência.

Veja `LATENCY_MODE_AND_VOICE_RENDER_REPORT.md` para medições e limitações.
