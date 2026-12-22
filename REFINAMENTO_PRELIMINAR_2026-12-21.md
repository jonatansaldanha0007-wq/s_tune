# SONIVEX MixAura AT 007 — refinamento preliminar

Data: 21/12/2026

## Alterações aplicadas

- Banco ampliado de 48 para 50 presets.
- Adicionado `Vocal Studio Polido`: correção natural mais lenta, com maior flexibilidade e preservação de vibrato.
- Adicionado `Trap Melódico Moderno`: correção rápida, mas não Hard Tune, com parâmetros distintos.
- Atualizada a contagem no teste de regressão, README, CMake e status da entrega.
- Não foram alterados controles, layout, licença, nem a arquitetura principal do DSP.

## Verificação executada nesta revisão

- Compilação Release do motor e dos executáveis de teste: PASS.
- Fuzz determinístico: PASS — 120.000 blocos aleatórios, 4.787.235 amostras; zero falhas reportadas; pico 0,884394.
- CTest selecionado: 6/6 PASS (`psola_boundary`, `dsp_stress_20000_blocks`, `latency_mode_tests`, `key_detector_tests`, `scale_tests`, `engine_fuzz_100k`).
- A regressão completa de presets (`robotic_regression_tests`) excedeu o limite de execução desta sessão após a ampliação para 50 perfis; não é declarada aprovada nesta rodada.
- A suíte exaustiva `engine_tests` também não foi concluída.

## Limitações que permanecem

- A origem ZIP não contém WAV de voz para análise A/B nesta sessão. Sem esse áudio, não é possível validar auditivamente o ruído de “tecido rasgando” nas trocas de notas.
- O PSOLA continua usando marcas de período estimadas, sem um pitch-mark tracker glotal robusto validado. Não foi feita uma alteração arriscada no algoritmo sem áudio de referência e regressão específica suficiente.
- As latências reportadas pela base permanecem aproximadamente 24,9 ms AO VIVO e 34,9 ms QUALIDADE MÁXIMA; não foram alteradas.
- Não foi medida CPU em Windows/FL Studio, nem compilado VST3 Windows, executado pluginval ou testado em interface de áudio.
- Não foi feita melhoria visual nesta revisão: a interface foi preservada e não há evidência de que uma alteração gráfica reduza CPU ou latência.
- Não foi executado A/B nivelado com Waves Tune ou Antares Auto-Tune. Não há base para afirmar superioridade.

## Próxima etapa técnica necessária

Para atacar o artefato auditivo com segurança, é necessário validar o motor com a gravação vocal original e instrumental/tonalidade confirmada, medir transições de F0 e comparar renders antes/depois. A prioridade de engenharia é melhorar a marcação/sincronização de períodos e o tratamento de transientes sem sacrificar o modo AO VIVO.
