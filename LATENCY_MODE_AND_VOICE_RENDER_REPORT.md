# Relatório de latência e áudio — revisão de pré-compilação 20/12/2026

A revisão atual está documentada em `AUDITORIA_PRE_COMPILACAO_2026-12-20.md`.

## Modos do motor

| Taxa | AO VIVO | QUALIDADE MÁXIMA |
|---:|---:|---:|
| 44,1 kHz | 24,943 ms | 34,875 ms |
| 48 kHz | 24,958 ms | 34,875 ms |
| 88,2 kHz | 24,898 ms | 34,830 ms |
| 96 kHz | 24,896 ms | 34,833 ms |

AO VIVO não corrige frequências abaixo de 80,5 Hz. QUALIDADE MÁXIMA detecta até 57,5 Hz. A mudança permanece pendente durante a reprodução e só é aplicada após 100 ms de silêncio na entrada e com o transporte parado (o host precisa informar que o transporte está parado). Isso evita reinicializar o PSOLA no meio de uma frase.

## Áudio entregue separadamente

A gravação enviada `voz crua.wav` foi processada em Hard Tune com escala cromática, Amount 100%, Flex Tune 0%, Humanize 0%, Natural Vibrato 0%, Tracking 100% e Retune 0,1 ms. Os dois WAVs PCM24 completos estão fora deste ZIP:

- `SONIVEX_VOZ_CRUA_HARD_LIVE_PREFLIGHT.wav`
- `SONIVEX_VOZ_CRUA_HARD_QUALIDADE_PREFLIGHT.wav`

Pico absoluto: 0,635712 em ambas as saídas. RMS: 0,05539 LIVE / 0,05524 QUALIDADE. NaN/Inf: zero. Amostras clipadas: zero. O maior degrau de amostra de saída não excedeu o da entrada. Essas métricas não substituem avaliação auditiva de artefatos ou erros de oitava.

## Limites da validação

O motor DSP foi compilado e testado em Linux. O plugin JUCE VST3 ainda não foi compilado porque JUCE 8.0.4 não pôde ser baixado nesta sessão. Não houve build Windows x64, pluginval ou teste FL Studio. Consulte o relatório de pré-compilação para a lista completa de testes e bloqueios.
