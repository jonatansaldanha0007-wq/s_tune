# SONIVEX MIXAURA AT 007 — Auditoria incremental e bateria 120.000
Data: 20/12/2026

## Identificação da base

Este pacote foi reconstruído a partir do ZIP anexado `SONIVEX_MIXAURA_AT_007_AUDITORIA_CORRIGIDA_2026-12-17.zip`, cujo diretório-fonte é `SONIVEX_MIXAURA_AT_007_REFINADO_2026-12-17/`.

Os dois ZIPs enviados nesta conversa são cópias binariamente idênticas (SHA-256:
`4f7f3e2bb48e5c88...`; tamanho 161.136.928 bytes). Portanto, não representam duas versões distintas.

**Atenção sobre atualidade:** a auditoria também identificou um projeto GitHub separado, `pflestudio-spec/SONIVEX_AUTOTUNE_PRO-2027`, branch `audit/correct-build-2026-12-17`, seis commits à frente de `main`. Essa branch usa arquitetura CMake 2.1.0 com alvos VST3 LIVE e HEAVY e fontes em `Source/DSP`, `Source/PitchDetection` e `Source/PitchCorrection`. Ela é uma geração de projeto mais desenvolvida do que o ZIP anexado. Este pacote atualizado é uma auditoria/teste adicional da cópia anexada de 17/12; não deve ser confundido com um export integral da branch GitHub mais nova.

## Alterações desta rodada

1. Adicionado `tests/EngineFuzz100k.cpp`, teste determinístico com 120.000 blocos de áudio variáveis, totalizando 4.787.235 amostras.
2. O teste varia parâmetros do motor, tonalidade, escala, máscara de notas, modo Natural/Hard Tune, Auto-Key, bypass, LIVE/STUDIO e condições de sinal com silêncio, seno e ruído de baixo nível.
3. Incluída auditoria dos 35 presets: nomes não vazios e únicos, parâmetros finitos, limites numéricos e modo válido.
4. Integrado o novo teste ao CMake/CTest como `engine_fuzz_100k`.
5. Não foram renomeados nem reordenados presets; não foram alterados controles, interface ou algoritmo principal de áudio.

## Resultados reproduzidos nesta sessão

Ambiente: Linux x86_64, GCC 14.2.0, CMake 3.31/Ninja, Release, `MIXAURA_BUILD_PLUGIN=OFF`.

- Configuração CMake: PASS.
- Compilação do motor e de todos os executáveis de teste: PASS.
- `robotic_regression`: PASS — 35 presets × 4 sample rates × 2 qualidades e 1.000 trocas LIVE/STUDIO.
- `psola_boundary`: PASS.
- `dsp_stress_20000_blocks`: PASS — 20.000 blocos.
- `engine_fuzz_100k`: PASS — 120.000 blocos, 4.787.235 amostras, zero amostras não finitas; pico observado 0,884394.
- CTest com paralelismo 2: 4/4 aprovados.

O novo fuzz é determinístico (seed fixa), repetível e destinado a robustez numérica/estado do motor. Ele não equivale a 120.000 testes auditivos, nem comprova qualidade musical em todas as vozes.

## Auditoria dos 35 presets

- 35 nomes únicos, nenhum vazio ou duplicado.
- Todos os valores estão dentro dos limites declarados no código.
- Os 35 presets usam Correction Amount = 100%.
- Os presets de artista/estilo presentes incluem: Matue, Teto, WIU, Will, Veigh, KayBlack, Orochi, Oruam, MC Cabelinho, L7NNON, Filipe Ret, MC Poze, Sidoka, TZ da Coronel, Xamã, Alee e Hungria.
- Os tempos de retune dos perfis de artista variam aproximadamente de 0,5 a 6 ms; isso é uma escolha agressiva e tende a produzir correção audível.
- Dois presets estão em Hard Tune; os demais estão no modo Natural.
- O teste confirma consistência estrutural e limites, não que cada preset reproduza fielmente o timbre ou a estética de um artista. Isso exigiria comparação auditiva nivelada com gravações de referência e não deve ser anunciado como preset oficial de artista.

## Achados técnicos que permanecem

1. **Pitch marks glotais:** o PSOLA desta cópia ainda usa marcas de período estimadas; não há detector dedicado de pulsos glotais validado. Este é o principal risco de artefatos em consoantes, respirações, falsete e transientes.
2. **F0:** o detector é baseado em diferença/CMND e possui guarda temporal de oitava, mas ainda precisa de validação ampla com vozes reais, especialmente soprosas, graves, falsete e transições rápidas.
3. **Formantes:** a documentação afirma preservação inerente ao TD-PSOLA, mas não há evidência suficiente neste ZIP para garantir preservação consistente em grandes deslocamentos e em todos os registros vocais.
4. **Latência:** os valores históricos aproximados de 26,75 ms LIVE e 40,08 ms STUDIO a 48 kHz não foram medidos novamente nesta rodada. A meta de 5–10 ms não está comprovada.
5. **EngineTests extensos:** não foi possível concluir a suíte lenta nesta execução. Os quatro testes rápidos/robustez registrados acima passaram; não declarar toda a suíte histórica como aprovada.
6. **Comparação Antares/Waves:** nenhum A/B comercial nivelado foi executado nesta rodada. Não há base para declarar equivalência ou superioridade.
7. **Windows/FL Studio:** esta execução foi Linux e desligou o plugin JUCE. Não comprova build VST3 Windows x64, pluginval, instalação ou funcionamento no FL Studio.
8. **Licença:** a cópia anexada contém `LicenseClient`, mas o teste de DSP não valida servidor, token, ativação, revogação ou segurança do armazenamento.

## Conclusão

A cópia anexada compila como motor DSP offline e passa quatro testes CTest, incluindo o novo teste de 120.000 blocos. O pacote contém código-fonte real e não está vazio. Porém, ela não é a fonte mais atual identificada: a branch GitHub `audit/correct-build-2026-12-17` do repositório `pflestudio-spec/SONIVEX_AUTOTUNE_PRO-2027` contém a geração mais desenvolvida, com produtos LIVE/HEAVY separados e arquitetura DSP ampliada.

Este ZIP deve ser tratado como snapshot de auditoria da versão anexada, não como release final nem como prova de equivalência com Antares/Waves.
