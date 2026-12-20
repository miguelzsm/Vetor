# Vetor 1.1

Aplicação independente para Windows x64, em português. Compara sensibilidades de mira sem zoom para VALORANT usando o teu próprio rato. Funciona offline e não lê nem altera o jogo.

## Como fazer uma sessão

1. Abre o Vetor.exe. Usa o mesmo rato, perfil, DPI e tapete do jogo. Se o software do rato muda de perfil quando abres o VALORANT, escolhe esse perfil também para o Vetor.
2. No campo **Sens atual**, escreve a sensibilidade de mira do VALORANT, por exemplo **0,35** ou **0.350**. A app aceita de 0,010 a 5,000 com até três casas decimais. Clica em **Iniciar calibração** e acerta nos oito alvos de aquecimento com a tua sens. Se preferires o modo automático, limpa o campo com o ×. Nesse modo, a imagem fica fixa nos primeiros oito movimentos. Imagina que estás a jogar, aponta de uma só vez na direção do círculo e clica.
3. Nas rondas seguintes, o rato roda a câmara. Coloca o alvo coral no centro da mira verde e dá um único clique esquerdo, tão depressa quanto consigas sem sacrificar a precisão. Um alvo pequeno pode exigir apenas um movimento de milímetros.
4. Prime **Espaço** para iniciar cada ronda. Volta a centrar o rato no tapete durante as pausas. **Esc** interrompe a ronda e liberta o rato. Podes sair para o menu e continuar a partir da última ronda terminada. A tecla **M** nos menus alterna o som.
5. Quando terminares, usa **Copiar valor** e aplica-o manualmente na sensibilidade de mira nas definições gerais do VALORANT. Confirma a sensação no campo de treino com o mesmo DPI.

O Vetor guarda o valor atual para o próximo teste. Se já tiveres uma sessão em curso, escolhe **Novo teste** para aplicar outra sens. **Retomar** mantém os valores da sessão original. No resultado, a percentagem ao lado da sens inicial mede a alteração do valor da sensibilidade. A tua pontaria é avaliada à parte.

Se a vantagem for pequena ou irregular, podes comparar os mesmos finalistas durante mais oito rondas. Se o valor ficar no limite do intervalo ou o teu desempenho variar muito, repete a calibração noutro dia. Se só usares um touchpad, um dispositivo de posição absoluta ou uma sessão remota, o teste pode não captar movimentos relativos. Usa um rato local.

## O que significam os números

Uma sessão normal tem 30 rondas. Os primeiros dois alvos de cada ronda servem de adaptação. Os restantes 12 incluem quatro microajustes, quatro flicks longos e quatro alvos com movimento lateral. São 360 disparos pontuados e 60 de adaptação. Os oito movimentos iniciais não recebem pontos.

- Quando indicas a sens, os oito alvos iniciais usam esse valor. A exploração inclui duas rondas com a tua sens e oito com quatro alternativas. O espaçamento inicial usa um fator de 1,24. Perto dos limites da app pode haver mais alternativas num dos lados.
- Em modo automático, a leitura inicial estima uma escala a partir da mediana de oito razões entre o ângulo pedido e o deslocamento horizontal. É uma maneira de escolher onde começar. O programa não tenta adivinhar o DPI.
- Na exploração, cinco valores diferentes são usados duas vezes, por ordem aleatória e depois pela ordem inversa. O espaçamento é multiplicativo.
- Seguem-se duas etapas de seis rondas. Cada uma compara três valores em torno do melhor da etapa anterior. Os passos normais são de aproximadamente 17% e 8%. Quando vence um extremo global, o intervalo pode ser alargado. Os valores testados usam três casas decimais.
- A confirmação compara os dois melhores da última afinação em quatro pares de rondas novas. Cada par usa alvos de dificuldade equivalente em ordem baralhada. As duas sensibilidades aparecem o mesmo número de vezes em primeiro e segundo lugar. A recomendação usa a média de pontos nesta fase, com 48 tentativas por finalista na sessão normal.
- O tempo mostrado é a mediana dos disparos certeiros. A percentagem de acertos inclui falhas e tempos esgotados. A distância ao centro é calculada em graus entre a direção da mira e o centro do alvo.

Cada disparo recebe até 100 pontos. Um acerto vale 62 pontos e a proximidade ao centro vale até 38. O fator de tempo diminui a pontuação a partir de 180 ms. Para erro angular dividido pelo raio do alvo igual a d e tempo em milissegundos igual a t, a fórmula é

    (62 × acerto + 38 × exp(−0,65 × d²)) × exp(−max(0, t − 180) / 950)

Um disparo antes de 100 ms ou a partir de 2200 ms vale zero. O valor de acerto é 1 quando o centro da mira está dentro do alvo e 0 nos restantes casos.

O Vetor só assinala uma vantagem consistente quando o vencedor supera o outro em pelo menos três quartos dos pares, a diferença média ultrapassa 1,5 pontos e supera uma margem baseada na variação entre pares. A recomendação fica indisponível com menos de 10 acertos ou menos de 20% de acertos do vencedor. Um resultado no limite da pesquisa é assinalado em separado.

A pontuação, a duração e os critérios de consistência são escolhas de desenho da app. A estimativa depende dos valores testados, da tua forma no dia e do equipamento. Não garante um ótimo universal. Não reproduz recuo, movimento do agente, latência do servidor, miras com zoom nem imagem esticada.

## Referências técnicas

O Vetor usa movimentos relativos de rato via Raw Input. A Riot descreve o uso desta tecnologia nas [notas da versão 3.07](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-3-07/). A câmara usa a referência de [0,07 graus por contagem a sensibilidade 1 e campo horizontal de 103° em 16∶9](https://boacall.com.br/ferramentas/conversor-sensibilidade/). A projeção mantém uma área central de 16∶9 em ecrãs com outras proporções.

## Dados e compilação

O progresso, a sens inicial e a preferência de som ficam em %LOCALAPPDATA%\VetorAim. Cada sessão concluída cria um ficheiro .vtr no mesmo local. O botão **Exportar CSV** guarda as tentativas pontuadas onde escolheres, com separador de ponto e vírgula e vírgula decimal. A app não precisa de ligação à Internet nem de uma conta.

Para compilar a partir desta pasta, usa o Visual Studio Build Tools 2022 com C++ para ambiente de trabalho, MSVC x64 e Windows SDK. Executa compilar.cmd para gerar Vetor.exe. O ícone já está incluído. O ficheiro icone.js só serve para o regenerar, opcionalmente, com o Node.js.

Para os testes automáticos, executa compilar.cmd test e depois TesteVetor.exe numa pasta com permissão de escrita. O programa de testes usa movimentos simulados e produz imagens PNG da interface nessa pasta. Não gera dados no histórico pessoal. As simulações verificam a implementação e não medem a qualidade da tua pontaria.
