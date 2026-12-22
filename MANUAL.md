# SONIVEX MixAura AT 007 — Manual rápido

## Instalação

1. Compile o projeto seguindo `BUILD_WINDOWS.md`.
2. Copie `SONIVEX MixAura AT 007.vst3` para a pasta VST3 do sistema ou para a pasta VST3 personalizada do FL Studio.
3. No FL Studio, abra **Options → Manage plugins → Find plugins**.
4. Carregue **SONIVEX MixAura AT 007** no Mixer.

## Botão único de latência

- **MODO AO VIVO • ATIVO:** reduz a latência para aproximadamente 24,9 ms. Notas abaixo de 80,5 Hz passam sem correção de pitch; o modo prioriza monitoramento em tempo real.
- **ATIVAR MODO AO VIVO** (botão desligado): o plugin está em **QUALIDADE MÁXIMA**, aproximadamente 34,9 ms, com cobertura de graves até 57,5 Hz.
- A troca só é aplicada após 100 ms de silêncio na entrada e com o transporte parado (o host precisa informar que o transporte está parado), evitando reinicializar o histórico PSOLA durante uma frase. Depois, inicie novamente para o host atualizar a compensação de latência.

## Hard Tune

Selecione `Hard Tune` no seletor de modo, defina a tonalidade/escala ou use a escala cromática quando quiser correção para o semitom mais próximo. Para correção máxima, use Amount em 100%, Flex Tune em 0%, Humanize em 0% e Natural Vibrato em 0%.

O plugin inicia com Auto-Key desligado para que a correção manual funcione imediatamente. Escolha Key (nota fundamental) e Scale (tipo de escala) antes de processar. Há escalas maior, menor natural, harmônica, melódica, modos, pentatônicas e blues; as 12 notas individuais também podem ser habilitadas/desabilitadas.

O Auto-Key desta versão estima tonalidade maior/menor a partir de uma linha melódica predominante; não é ainda um detector polifônico de acordes. Use uma melodia limpa, sem bateria ou acordes sobrepostos. Se não houver evidência suficiente, ele não confirma uma tonalidade. Ao ativá-lo, confirme o resultado antes de aplicar a correção. Para músicas com harmonia complexa, informe manualmente a tonalidade até que o detector polifônico seja implementado.

## Presets de referência

A biblioteca contém 48 pontos de partida, do ajuste suave ao hard tune, incluindo referências de Funk, Trap, Rap e Drill. Os nomes de artistas identificam apenas uma direção estética não oficial; não são presets aprovados pelos artistas nem cópias de sessões de estúdio. Ajuste Key/Scale e os controles conforme a música.


### Efeito robótico extremo

Escolha a categoria **Robótico** para uma afinação deliberadamente eletrônica e fortemente quantizada. Os cinco perfis variam Retune Speed e Tracking para acomodar diferentes vozes e intensidades. A regressão de software também verifica se o controle de pitch converge para a nota-alvo em um sinal sintético desafinado; isso não prova, por si só, que todas as vozes reais terão efeito robótico audível. O perfil EXTREMO usa 0,1 ms; valores maiores tornam as transições menos abruptas, mantendo a quantização. Para obter o resultado correto, selecione a tonalidade/escala da música antes de cantar; escala errada pode fazer a voz saltar para notas que não pertencem à harmonia. O efeito robótico é intencional, mas estalos, cortes, glitches e saltos de oitava não são.
