# Auditoria focada — Auto-Key, escalas e efeito robótico

Data: 20/12/2026  
Base: `SONIVEX_MIXAURA_AT_007_ROBOTICO_REFINADO_2026-12-20.zip` recebido nesta conversa.

## Achados confirmados

1. O Auto-Key existente recebe a frequência fundamental estimada pelo detector monofônico e constrói um histograma de classes de nota. Ele não analisa acordes/polifonia por espectro. Só estima tonalidades maiores e menores; não escolhe automaticamente Dorian, Blues, Pentatônica etc.
2. No WAV `voz crua.wav` (125,79 s), a execução do motor em modo Auto-Key não confirmou tonalidade. A evidência ponderada ao fim foi de aproximadamente 0,20 s em Low Latency e 0,19 s em High Quality. Portanto, não é tecnicamente correto afirmar que o Auto-Key detectou a tonalidade desse arquivo.
3. A estimativa externa de chroma/CQT da voz isolada também foi ambígua: melhor correlação de perfil ficou próxima de 0,20, sem margem suficiente para escolher tonalidade. Não foi selecionada uma tonalidade por adivinhação.
4. A documentação Antares Auto-Key 2 recomenda material polifônico e sugere master/mix bus, em vez de voz isolada ou instrumento monofônico. O detector atual do SONIVEX ainda não implementa esse tipo de análise polifônica; isso é uma diferença funcional conhecida.
5. A UI já contém seletores de Key e Scale e 12 botões de notas habilitáveis. As escalas incluem cromática, maior, menor natural, menor harmônica/melódica, modos, pentatônicas e blues. Auto-Key só retorna maior/menor.
6. O Auto-Key estava ligado por padrão enquanto `scaleConfirmed` começava falso. Nesse estado, o motor mantém o sinal seco até confirmação. Isso poderia parecer ausência de efeito em uma instalação nova. O padrão foi alterado para Auto-Key desligado, deixando Key/Scale manual ativos imediatamente; o usuário ainda pode ligar Auto-Key quando quiser.
7. O teste anterior de presets robóticos verificava estabilidade/nível, mas não media convergência do pitch até a nota-alvo. Foi adicionado um teste explícito de uma voz sintética A3 +35 cents: Hard Tune 0,1 ms deve deslocar o pitch e convergir para a nota-alvo.

## Teste de áudio real enviado

- O render robótico anterior foi feito em escala cromática, porque não havia tonalidade confirmada.
- Estimativa YIN de pitch: desvio absoluto mediano em relação ao semitom mais próximo passou de 25,52 cents na entrada para 23,86 cents na saída. A melhoria foi pequena (~1,66 cents), compatível com a percepção do usuário de que o efeito não ficou claramente robótico nesse arquivo.
- O motor registrou poucos frames de pitch válido na voz real e a mudança média de controle de pitch foi pequena. O arquivo não deve ser usado como prova de efeito robótico forte.
- Não foi inventada uma tonalidade. Para um render musical com escala, é necessário fornecer o instrumental/mix como referência e confirmar a tonalidade, ou informar manualmente a nota fundamental e escala corretas.

## Alterações nesta revisão

- Auto-Key passa a iniciar desligado por padrão, evitando o estado seco até confirmação em novas instâncias.
- Tooltip/status deixam explícito que o detector atual é monofônico e requer uma linha melódica limpa; não afirmar que é polifônico.
- Adicionado `KeyDetectorTests.cpp`: 24 tonalidades (12 maiores + 12 menores) em sequências sintéticas, além de silêncio sem confirmação.
- `RoboticRegressionTests.cpp` agora verifica correção mensurável de A3 +35 cents para a nota-alvo, além dos testes de presets.

## Testes desta revisão

- Build Release do motor DSP: PASS.
- CTest rápido: 5/5 PASS (`robotic_regression`, `psola_boundary`, `dsp_stress_20000_blocks`, `latency_mode_tests`, `key_detector_tests`).
- Teste KeyDetector: 24 tonalidades sintéticas + silêncio, 0 falhas.
- Teste robótico: deslocamento mensurável e convergência para a nota-alvo, 0 falhas.
- Fuzz: 120.000 blocos aleatórios, 4.787.235 amostras, PASS.
- A suíte extensa `engine_tests` não foi concluída nesta revisão.
- Não houve build do VST3/Windows, pluginval ou teste no FL Studio nesta revisão.

## Pendências para qualidade comercial

- Implementar detector polifônico de tonalidade por análise espectral/chroma e validar em stems/mixes reais.
- Melhorar cobertura/robustez do detector de F0 em voz real; o render atual mostrou correção pouco audível.
- Validar Hard Tune em vozes reais com escalas corretas e escuta A/B, não apenas em sinal sintético.
- Build Windows x64, pluginval e teste no FL Studio continuam obrigatórios.
