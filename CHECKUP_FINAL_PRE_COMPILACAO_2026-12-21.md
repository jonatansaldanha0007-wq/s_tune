# SONIVEX MixAura AT 007 — check-up final pré-compilação

Data: 21/12/2026

## Correções aplicadas

1. **Auto-Key após silêncio:** corrigido estado obsoleto. Antes, uma tonalidade confirmada podia continuar marcada como confirmada depois de uma pausa longa. Agora, após 2 segundos sem voz, o histórico, a confirmação e a evidência são reiniciados; pausas curtas preservam o histórico.
2. **Teste de Auto-Key ampliado:** adicionados casos para uma única nota sustentada (não deve inferir tonalidade) e para expiração de tonalidade confirmada após silêncio longo.
3. **Armazenamento de licença no Windows:** tokens passam a ser protegidos com Windows DPAPI (CryptProtectData/CryptUnprotectData), vinculados ao perfil de usuário; dependência `crypt32` adicionada ao link. Tokens antigos em texto puro são aceitos apenas para validação e migram para armazenamento protegido depois de uma validação online bem-sucedida.
4. **Falha segura no armazenamento:** ativação não declara sucesso se o token não puder ser protegido e gravado localmente.
5. **Interface de ativação:** texto ajustado para “código de ativação fornecido pelo painel”, evitando confundir o código de ativação com senha da conta.
6. **Preset fora dos limites de regressão:** `Vocal Studio Polido` estava com Retune 10 ms, Flex 15% e Humanize 8%, acima dos limites aceitos pela suíte de presets. Ajustado para Retune 8 ms, Flex 12% e Humanize 5%.
7. **Regressão de presets otimizada:** smoke test reduzido para 150 ms por cenário e mono, mantendo 50 presets × 4 taxas × 2 modos, sem reduzir a bateria de fuzz de 120.000 blocos. Isso remove custo excessivo de um teste que verificava finitude/pico, não qualidade de render longa.
8. Documentação do Auto-Key corrigida para refletir a regra real de sustentação por classe de semitom.

## Validação executada

Ambiente: Linux x86_64, GCC 14.2.0, CMake/Ninja, Release, `MIXAURA_BUILD_PLUGIN=OFF`.

- Configuração CMake e compilação do motor e executáveis de teste: PASS.
- CTest: **8/8 PASS** (`robotic_regression`, `psola_boundary`, `psola_deep`, `dsp_stress_20000_blocks`, `latency_mode_tests`, `key_detector_tests`, `scale_tests`, `engine_fuzz_100k`).
- Regressão: 50 presets × 4 taxas de amostragem × 2 modos; 1.000 trocas LIVE/STUDIO; zero falhas.
- Fuzz determinístico: 120.000 blocos, 4.787.235 amostras; zero amostras não finitas; pico 0,884394.
- PSOLA: reconstrução em razão 1 com null RMS 0,0000000100; independência de partição de bloco com diferença RMS 0; silêncio estável.
- Auto-Key: 24 tonalidades (12 maiores + 12 menores), silêncio, nota única sustentada e expiração após silêncio; zero falhas.
- Escalas: 156/156 combinações aprovadas.

## Limites que permanecem — não ocultar

- `engine_tests` exaustivo não terminou dentro do limite de execução (mais de 300 s); não é contado entre os 8 testes aprovados.
- O plugin JUCE/VST3 não foi compilado nesta máquina: JUCE não está incluído no pacote e o build desta auditoria usou `MIXAURA_BUILD_PLUGIN=OFF`. Portanto, não há validação de Windows x64, pluginval ou FL Studio nesta entrega.
- A alteração DPAPI foi revisada estaticamente, mas não pôde ser compilada/executada no Windows neste ambiente. Deve ser validada pelo workflow Windows.
- O pacote não contém o código-fonte do backend `/api/license.json`; portanto, não é possível confirmar que a API está publicada, que o proprietário está cadastrado com papel `owner`, nem que a chave universal está ativa. Nenhuma senha ou chave secreta foi embutida no plugin. A arquitetura mantém a credencial privilegiada no servidor; o plugin recebe um token de licença emitido pelo painel.
- Não há WAV de voz no pacote atual para validação auditiva dos artefatos. Os testes DSP são sintéticos e não garantem ausência de estalos em voz real/FL Studio.
- O PSOLA ainda usa marcas de período estimadas, sem detector glotal dedicado validado. Este permanece como risco sonoro importante em consoantes, sopros, falsete e transições rápidas.

## Recomendação de estado

O motor DSP e a bateria automatizada Release estão aprovados nos 8 testes listados. O pacote está preparado como fonte para a próxima compilação Windows, mas não deve ser anunciado como VST3 final validado até o workflow Windows/pluginval e o teste no FL Studio passarem. A licença do proprietário depende da API de vendas e não pode ser confirmada somente pelo código do plugin.
