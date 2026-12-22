# SONIVEX MixAura AT 007 — auditoria de pré-compilação

Data: 20/12/2026. Fonte: ZIP enviado nesta conversa.

## Escopo e estrutura

- Um único produto/plugin JUCE: `MixAuraAutoTune007`, formato VST3 e Standalone.
- Um botão de qualidade: AO VIVO / QUALIDADE MÁXIMA.
- 48 presets de fábrica, controles de correção, escalas, Auto-Key, bypass, cliente de licença e interface preservados.
- O pacote de fonte inclui CMake, código C++ do motor, código JUCE do plugin, testes e workflow Windows x64.
- JUCE 8.0.4 é uma dependência externa fixada no CMake; não está vendorizada neste ZIP.

## Correções desta revisão

- O modo solicitado e o modo efetivamente ativo agora são publicados por atomics separados, evitando leitura concorrente da latência/qualidade pela interface.
- A troca de perfil fica pendente durante a reprodução. Ela só é aplicada após 100 ms de silêncio na entrada e com o transporte parado, quando o host informa esse estado. Se o host não disponibilizar o estado do transporte, a troca permanece pendente por segurança; a alternância foi pensada para o VST3 em DAWs que reportam o transporte.
- A interface diferencia modo solicitado de modo ativo e exibe estado pendente.
- Biblioteca ampliada de 35 para 48 presets, com referências etiquetadas por gênero: Funk, Trap, Rap e Drill.
- Quatro pares de presets que tinham exatamente os mesmos parâmetros foram diferenciados. Os 48 nomes são únicos e nenhum perfil numérico completo se repete.
- Os nomes de artistas são referências estéticas não oficiais; não representam presets oficiais ou configurações exatas usadas por esses artistas.

## Latência reportada pelo motor DSP

| Taxa | AO VIVO | QUALIDADE MÁXIMA |
|---:|---:|---:|
| 44,1 kHz | 24,943 ms | 34,875 ms |
| 48 kHz | 24,958 ms | 34,875 ms |
| 88,2 kHz | 24,898 ms | 34,830 ms |
| 96 kHz | 24,896 ms | 34,833 ms |

AO VIVO deixa frequências abaixo de 80,5 Hz sem correção. QUALIDADE MÁXIMA detecta até 57,5 Hz. A latência do SONIVEX continua acima dos modos de baixa latência anunciados pelos produtos de referência; não se deve anunciar equivalência de latência com Waves ou Antares.

## Testes executados nesta revisão

- Configuração e compilação Release do motor DSP em Linux x86_64: PASS.
- CTest rápido: 4/4 PASS (`robotic_regression`, `psola_boundary`, `dsp_stress_20000_blocks`, `latency_mode_tests`). A regressão percorreu 48 presets em quatro taxas e dois modos.
- Fuzz estendido: PASS — 120.000 blocos aleatórios, 4.787.235 amostras, pico 0,884394; nomes e domínios dos 48 presets validados.
- Auditoria estática: 48 nomes únicos, 48 perfis de parâmetros distintos, oito categorias/grupos de preset.
- `engine_tests` exaustivo: não concluído nesta revisão; não declarar aprovado.

## Áudio enviado — renders Hard Tune

Entrada: `voz crua.wav`, estéreo, 44,1 kHz, PCM16, 125,790 s. Foram criados dois renders PCM24, com escala cromática para não presumir a tonalidade da música: Hard Tune, Amount 100%, Flex Tune 0%, Humanize 0%, Natural Vibrato 0%, Tracking 100%, Retune 0,1 ms.

| Medida | Entrada | AO VIVO | QUALIDADE |
|---|---:|---:|---:|
| Pico absoluto | 0,635712 | 0,635712 | 0,635712 |
| RMS | 0,05539 | 0,05539 | 0,05524 |
| Maior degrau entre amostras | 0,595306 | 0,595306 | 0,595306 |
| NaN/Inf | 0 | 0 | 0 |
| Amostras clipadas | 0 | 0 | 0 |

Tempo de processamento medido neste ambiente Linux: 4,23 s para 125,79 s de áudio no modo AO VIVO (0,034× tempo real) e 11,16 s no modo QUALIDADE (0,089× tempo real). Isso não substitui medição de CPU no Windows/FL Studio.

A gravação tem trechos longos de silêncio; por isso a cobertura de detecção não equivale a 100% da duração. As métricas numéricas não provam ausência auditiva de artefatos, cortes ou erros de oitava. Os dois WAVs devem ser ouvidos e avaliados no DAW.

## Bloqueios antes de declarar pronto para compilar

- O ZIP contém o código do plugin, mas não contém JUCE 8.0.4. O CMake tenta baixá-lo automaticamente. Nesta sessão o download falhou três vezes com `Could not resolve host: github.com`; não há JUCE instalado nos caminhos padrão verificados.
- Portanto, o plugin VST3/Standalone não foi compilado. Não houve pluginval, build Windows x64 ou teste no FL Studio.
- A workflow Windows está preparada para buscar JUCE, compilar Release x64, executar CTest/fuzz e pluginval em runner com acesso à internet, mas ainda não foi executada.
- Os WAVs processados são entregues separadamente. O ZIP de fonte não inclui WAVs nem previews MP3; manifests antigos que apontavam para renders ausentes foram removidos.

## Comparação técnica — referência pública

Waves anuncia correção em tempo real, preservação de formantes e latência dinâmica de 0–4 ms no guia do Tune Real-Time. A documentação da Antares descreve Live/Low Latency em torno de 2,3 ms no Modern e 0,77 ms no Classic em 48 kHz, além de modos HQ e recursos de formantes/vibrato. O SONIVEX atual mede aproximadamente 25 ms / 35 ms e ainda não oferece edição gráfica nota a nota, MIDI pitch control ou um motor dedicado de formantes equivalente. O objetivo de qualidade é válido, mas equivalência com esses produtos ainda não foi demonstrada.

Referências: https://www.waves.com/plugins/waves-tune-real-time ; https://assets.wavescdn.com/pdf/plugins/tune-real-time.pdf ; https://help.antarestech.com/hc/en-us/articles/42858099043092-AutoTune-Best-Practices


### Refinamento robótico adicional

- Adicionada a categoria Robótico com cinco presets Hard Tune dedicados.
- Hard Tune agora respeita Retune Speed: 0,1 ms oferece quantização extremamente rápida; valores de 0,3 a 2,0 ms suavizam a transição sem abandonar a afinação quantizada.
- Flex Tune, Humanize e Natural Vibrato permanecem desativados nesses perfis. Tracking varia para acomodar diferentes qualidades de voz.
- O caráter robótico é intencional. Estalos, cortes, glitches e saltos de oitava continuam sendo defeitos e precisam de validação auditiva/DAW; não há como garantir ausência absoluta apenas por testes numéricos.


## Novo render — Robótico Extremo

- Entrada: `voz crua.wav`, estéreo, 44,1 kHz, 125,790 s.
- Perfil: Hard Tune, Retune 0,1 ms, Amount 100%, Flex Tune 0%, Humanize 0%, Natural Vibrato 0%, Tracking 58%, escala cromática.
- Saída: WAV PCM24 estéreo, 44,1 kHz.
- Pico absoluto: 0,635712; RMS: 0,055716; NaN/Inf: 0; amostras clipadas: 0.
- Maior degrau entre amostras: 0,595306 na entrada e 0,595306 na saída (diferença abaixo de 0,000001).
- A escala cromática é provisória porque a tonalidade da música não foi confirmada. Uma escala tonal incorreta pode causar notas-alvo inadequadas; o teste auditivo do usuário continua necessário.

## Complemento da auditoria — Auto-Key e efeito robótico (20/12/2026)

Ver `AUDITORIA_AUTOKEY_ROBOTICO_2026-12-20.md` e `TEST_RESULTS_AUTOKEY_ROBOTIC_2026-12-20.txt`. A revisão posterior alterou o Auto-Key padrão para Off, adicionou testes de 24 tonalidades sintéticas, 156 máscaras de escala e convergência robótica. O Auto-Key atual é monofônico e não confirmou a voz isolada enviada; não deve ser descrito como detector polifônico ou perfeito. CTest rápido atualizado: 6/6 PASS; fuzz 120.000 blocos PASS. A build VST3/Windows e validação FL Studio continuam pendentes.
