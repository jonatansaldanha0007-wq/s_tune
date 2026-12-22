# Investigacao adicional de audio — 2026-12-21

## Objetivo
Investigar estalos e artefatos que podem aparecer no FL Studio, indo alem de testes de valores finitos e limites amplos de pico entre amostras.

## Novos testes adicionados
Foi criado `tests/PsolaDeepTests.cpp` e registrado no CMake/CTest. Ele verifica:

1. **Reconstrucao em ratio 1:** compara a saida com a entrada atrasada pela latencia configurada. Resultado: erro RMS `0.0000000100` para sinal de referencia RMS `0.218286`.
2. **Independencia de bloco:** compara o mesmo sinal processado em blocos de 1 e 127 amostras. Diferenca RMS `0.000000000000`.
3. **Silencio:** verifica saida finita e ausencia de residuos no silencio.

## Testes executados nesta rodada
Comando: `ctest --test-dir build_refine --output-on-failure -j2 -E 'robotic_regression|exhaustive_engine_tests'`.

Resultado: **7/7 aprovados**:
- psola_boundary
- psola_deep
- dsp_stress_20000_blocks
- latency_mode_tests
- key_detector_tests
- scale_tests
- engine_fuzz_100k (120.000 blocos aleatorios)

Latencia medida pelos testes: aproximadamente 24,9 ms em LIVE e 34,8–34,9 ms em QUALITY, em 44,1 / 48 / 88,2 / 96 kHz.

## Medicao exploratoria de custo de CPU
Benchmark local do motor em Release, sinal senoidal, processamento stereo, 1 segundo de audio:
- 48 kHz / LIVE: cerca de 0,064 s de CPU (15,7x tempo real), bloco 64.
- 48 kHz / QUALITY: cerca de 0,194 s de CPU (5,2x tempo real), bloco 64.
- 96 kHz / QUALITY: cerca de 0,898 s de CPU (1,11x tempo real), bloco 64.

Esses numeros sao especificos do ambiente de teste e nao representam o PC do usuario. Mesmo assim, o resultado de 96 kHz / QUALITY mostra pouca folga neste ambiente e justifica uma otimizacao do detector YIN antes de alegar estabilidade em projetos pesados do FL Studio.

## O que ainda nao foi validado
- A regressao `robotic_regression_tests` foi iniciada, mas excedeu o limite de execucao de 600 segundos; portanto nao esta aprovada.
- `exhaustive_engine_tests` nao foi concluido nesta rodada.
- Nao foi possivel executar o VST3 no Windows/FL Studio neste ambiente.
- Nao ha gravacao vocal de referencia no pacote para reproduzir o estalo/artefato descrito pelo usuario.
- Os testes sinteticos nao provam ausencia de clicks em voz real, nem substituem teste auditivo no host.

## Conclusao tecnica
A reconstrucao em ratio 1 e o comportamento em diferentes tamanhos de bloco estao consistentes nos novos testes. O risco mais claro encontrado nesta rodada e o custo elevado do detector em 96 kHz / QUALITY. O proximo trabalho de DSP deve otimizar a analise YIN mantendo precisao de pitch, e validar transicoes com gravacoes vocais reais antes de alterar o PSOLA. Nenhuma alteracao especulativa foi feita no algoritmo de mudanca de pitch nesta rodada.
