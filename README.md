# SONIVEX MIX AURA AT 007 — build experimental de refinamento

Esta pasta deriva exclusivamente do ZIP de continuação enviado em 17/12/2026.

- `engine/`: código-fonte C++ do motor e presets.
- `plugin/`: código-fonte JUCE do plugin.
- `tests/RoboticRegressionTests.cpp`: regressão focada nova.
- `demonstracoes_wav/`: métricas e relatórios históricos de renders. Os WAVs de demonstração processados são entregues separadamente; não estão embutidos neste ZIP.
- `RELATORIO_REFINAMENTO_ROBOTICO_2026-12-17.md`: alterações, resultados e limitações.

**Importante:** o build local `MIXAURA_BUILD_PLUGIN=OFF` gera somente os testes offline do motor DSP; ele não é um plugin instalável.

Para compilar e testar o motor DSP sem JUCE ou conexão com a internet:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DMIXAURA_BUILD_PLUGIN=OFF
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
```

Para compilar o plugin JUCE VST3/Standalone, mantenha `MIXAURA_BUILD_PLUGIN=ON` (padrão) e disponibilize JUCE 8.0.4 localmente por `-DJUCE_DIR=/caminho/JUCE` ou permita o download pelo CMake.

A bateria extensa `EngineTests` e o fuzz demorado podem ser registrados no CTest com `-DMIXAURA_ENABLE_SLOW_TESTS=ON`; eles não fazem parte do CTest rápido. `pitch_detector_regression` cobre sinais harmônicos sustentados, vibrato e mudança de timbre, transições rápidas sob os limiares de tracking Natural/Hard e ruído de baixa confiança. São sinais sintéticos reproduzíveis, não substituem a validação auditiva com voz real. O workflow Windows executa o fuzz separadamente. Veja `RELATORIO_AUDITORIA_FINAL_2026-12-17.md` e `tests/RESULTADOS_CTEST_2026-12-17.txt` para os resultados históricos e limitações.

O Auto-Key atual estima tonalidade maior/menor a partir de uma linha melodica predominante; nao e ainda um detector polifonico de acordes como o Antares Auto-Key 2. Para evitar que o plugin fique silenciosamente sem corrigir, Auto-Key inicia desligado: escolha Key/Scale manualmente ou ative a deteccao e confirme o resultado. O detector so confirma quando ha evidencia suficiente; voz isolada com notas curtas, ruído ou pouca variedade melodica pode nao produzir resultado.

A biblioteca atual contém 50 presets. As referências a artistas são pontos de partida não oficiais, não reproduções exatas de cadeias ou configurações usadas por eles. Os renders anteriores foram feitos em escala cromática porque a tonalidade do arquivo de voz nao foi confirmada. Nao usar esses renders como demonstracao de uma escala musical definida. O A/B com Waves/Antares e a validação no Windows/FL Studio ainda exigem esses plugins e ambiente externo.

## Modo único AO VIVO / QUALIDADE

A interface usa um único botão para alternar o mesmo VST3 entre AO VIVO (latência alvo inferior a 25 ms) e QUALIDADE MÁXIMA (maior cobertura de graves (até 57,5 Hz)). O motor informa a latência calculada ao host e à interface. No perfil AO VIVO, o limite de detecção é 80.5 Hz; notas abaixo desse limite passam sem correção de pitch para evitar artefatos de PSOLA. Use QUALIDADE MÁXIMA para vozes graves e renderização final. Consulte `LATENCY_MODE_AND_VOICE_RENDER_REPORT.md` para medições, testes e limites.


### Banco robótico

A versão inclui cinco presets dedicados ao efeito robótico extremo (Trap, Funk, Drill, Rap e voz limpa). Eles usam quantização Hard Tune com 100% de correção e Tracking ajustado para diferentes características vocais. O teste de regressao agora verifica tambem a convergencia do pitch de uma voz sintetica desafinada para a nota-alvo; isso valida o controle de correcao, mas nao substitui o teste auditivo em voz real. O efeito é intencionalmente eletrônico; “sem artificialidade” aqui significa evitar defeitos indesejados de processamento — estalos, cortes, glitches e saltos de oitava — sem retirar o caráter robótico da afinação. A ausência desses defeitos precisa ser confirmada também por escuta e teste no DAW.

## Investigacao adicional de audio (2026-12-21)
Consulte `INVESTIGACAO_ADICIONAL_AUDIO_2026-12-21.md` para os novos testes de reconstrucao PSOLA, independencia do tamanho de bloco, medicao exploratoria de CPU e limitacoes de validacao no FL Studio.
