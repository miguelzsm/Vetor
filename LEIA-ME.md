# Vetor 2.1

Aplicação independente para Windows x64, em português. Compara sensibilidades de mira sem zoom para VALORANT usando o teu próprio rato. Funciona offline e não lê nem altera o jogo.

## Sens dos pros

1. Abre **Pros** e escreve o nome do jogador ou da equipa na pesquisa. Podes usar **Ctrl+F**, filtrar por DPI ou clicar nos títulos das colunas para alternar entre ordem crescente, decrescente e inicial. A roda do rato muda de página e as setas para cima e para baixo mudam de perfil.
2. Seleciona um perfil para consultar os valores originais. O eDPI é o produto do DPI pela sensibilidade de mira sem zoom. A distância em cm/360° é calculada a partir do eDPI original.
3. Introduz **O teu DPI** ou usa os atalhos de 400, 800 e 1600. Se o campo ficar vazio, o Vetor assume o DPI do perfil selecionado. O valor que indicares fica guardado em `dpi.txt` na pasta local do Vetor. A app não altera as definições do rato.
4. A sens equivalente é o eDPI do jogador dividido pelo teu DPI. Por exemplo, 0,200 a 1600 DPI equivale a 0,400 a 800 DPI. O Vetor arredonda a três casas decimais. Se a sens exata sair do intervalo de 0,010 a 5,000, a aplicação bloqueia a cópia e a utilização desse valor.
5. Escolhe **Copiar** ou **Usar na calibração**. Esta segunda opção preenche o campo **Sens atual**. Se já tens uma sessão em curso, **Retomar** mantém o plano anterior. Para começar com o novo valor, usa **Novo teste**.

Os 546 perfis abrangem jogadores e antigos profissionais. Uma equipa indica a associação publicada na altura da consulta. Um traço indica que não foi incluída uma equipa. Os primeiros nomes são sugestões e a ordem não indica o nível de jogo. Experimentar a sens de outra pessoa é apenas um ponto de partida.

Os registos de `players.inc` incluem o nome, a equipa de referência, o identificador do perfil, o DPI, a sensibilidade em unidades de 0,0001 e a fonte dos valores. A lista combina a tabela de [ValDB](https://valdb.gg/pro-settings/) de 15/12/2026 e os dados da [lista e dos perfis de ProSettings](https://prosettings.net/lists/valorant/) consultados a 20/12/2026. Nos valores revistos em mais de uma fonte, demos prioridade ao perfil individual de VALORANT. A app lê os registos incluídos no executável. Só abre o navegador se clicares no nome da fonte. Os jogadores podem ter alterado os valores desde a consulta.

## Escolhe o teste

| Modo | Tempo aproximado | Rondas | Disparos pontuados | Quando usar |
|---|---|---|---|---|
| Completo | 7 a 10 min | 30 | 360 | Para afinar e confirmar uma sensibilidade |
| Rápido | 2 a 3 min | 10 | 120 | Para uma primeira estimativa com **menor precisão** |

O rápido compara menos valores e repete menos vezes cada um. Trata o resultado como provisório. Os dois modos guardam o progresso separadamente. Podes fazer um rápido sem perder a sessão completa. Se uma versão anterior do Vetor ainda estiver aberta, fecha-a entre rondas e abre o Vetor 2.1. As sessões anteriores mantêm o método original até ao fim. Para usar o modelo novo escolhe uma nova calibração.

## Personalização

Na barra de cima, abre **Definições**. A pré-visualização mostra a mira e o alvo com as cores escolhidas.

- **Mira** permite usar cruz, ponto, T ou círculo. Ajusta a cor, o tamanho, a espessura, a abertura, o contorno e o ponto central. Os controlos dependem da forma escolhida.
- **Contornos** permite escolher o perfil de destaque dos alvos, a cor interior e o brilho. A cor da linha exterior da mira é independente. Para a veres, deixa a espessura do contorno acima de zero em **Mira**.
- **Ecrã e interface** inclui a apresentação normal em 16∶9 e as imagens esticadas em 16∶10 e 4∶3. Muda também a cor da interface, a quantidade de informação, a grelha, os marcadores e o som.

A imagem esticada usa a altura de referência e estica a largura da arena para preencher o ecrã. O movimento angular do rato fica igual. A simulação aplica-se à arena do Vetor, sem alterar a resolução do Windows nem do jogo. O formato mantém-se durante a sessão. Escolhe-o antes de iniciares um novo teste.

### Obter uma cor exata a partir de uma captura

Os [quatro perfis de contorno do VALORANT](https://esports.gg/news/valorant/how-to-change-enemy-color-in-valorant/) correspondem a vermelho, roxo, amarelo para deuteranopia e amarelo para protanopia. Os tons incluídos são aproximações visuais. A [Riot explica como o brilho varia com o ângulo e a distância](https://www.riotgames.com/en/news/valorant-shaders-and-gameplay-clarity). Um só código de cor não reproduz toda a iluminação do jogo.

1. Guarda uma captura do jogo de preferência em PNG. Abre **Definições → Contornos** e seleciona o perfil a ajustar.
2. Clica em **Usar captura** e escolhe a imagem. Clica na linha de cor e usa as setas para afinar a seleção, um píxel de cada vez. A lupa mostra a zona original da imagem.
3. Confirma o RGB e clica em **Usar esta cor** ou prime Enter. O Vetor guarda exatamente o RGB do píxel escolhido como cor base desse perfil. A imagem fica apenas em memória durante a escolha. Podes ainda escrever os valores em **RGB** ou usar **Repor este tom**.

Usa o mesmo processo em **Mira → Captura** ou na secção **Contorno da mira**. A mistura nas margens dos alvos, o brilho e a compressão de uma imagem JPEG podem mudar o aspeto final.

## Como fazer uma sessão

1. Abre o Vetor.exe. Usa o mesmo rato, perfil, DPI e tapete do jogo. Se o software do rato muda de perfil quando abres o VALORANT, escolhe esse perfil também para o Vetor.
2. No campo **Sens atual**, escreve a sensibilidade de mira do VALORANT, por exemplo **0,35** ou **0.350**. A app aceita de 0,010 a 5,000 com até três casas decimais. Clica em **Iniciar calibração** e acerta nos oito alvos de aquecimento com a tua sens. Se preferires o modo automático, limpa o campo com o ×. Nesse modo, a imagem fica fixa nos primeiros oito movimentos. Imagina que estás a jogar, aponta de uma só vez na direção do círculo e clica.
3. Nas rondas seguintes, o rato roda a câmara. Coloca o alvo no centro da mira e dá um único clique esquerdo, tão depressa quanto consigas sem sacrificar a precisão. Um alvo pequeno pode exigir apenas um movimento de milímetros.
4. Prime **Espaço** para iniciar cada ronda. Volta a centrar o rato no tapete durante as pausas. **Esc** interrompe a ronda e liberta o rato. Podes sair para o menu e continuar a partir da última ronda terminada. A tecla **M** nos menus alterna o som.
5. Quando terminares, usa **Copiar valor** e aplica-o manualmente na sensibilidade de mira nas definições gerais do VALORANT. Confirma a sensação no campo de treino com o mesmo DPI.

O Vetor guarda o valor atual para o próximo teste. Se já tiveres uma sessão em curso, escolhe **Novo teste** para aplicar outra sens. **Retomar** mantém os valores da sessão original. No resultado, a percentagem ao lado da sens inicial mede a alteração do valor da sensibilidade. A tua pontaria é avaliada à parte.

Se a vantagem for pequena ou irregular, podes comparar os mesmos finalistas durante mais oito rondas. Se o valor ficar no limite do intervalo ou o teu desempenho variar muito, repete a calibração noutro dia. Se só usares um touchpad, um dispositivo de posição absoluta ou uma sessão remota, o teste pode não captar movimentos relativos. Usa um rato local.

## O que significam os números

Os primeiros dois alvos de cada ronda servem de adaptação. Os restantes 12 incluem quatro microajustes, quatro flicks longos e quatro alvos com movimento lateral. Os oito movimentos iniciais não recebem pontos.

- Quando indicas a sens, os oito alvos iniciais usam esse valor e ele entra na exploração. Perto dos limites da app pode haver mais alternativas num dos lados.
- Em modo automático, a leitura inicial estima uma escala a partir da mediana de oito razões entre o ângulo pedido e o deslocamento horizontal. É uma maneira de escolher onde começar. O programa não tenta adivinhar o DPI.
- Na exploração completa, cinco valores diferentes são usados duas vezes, por ordem aleatória e depois pela ordem inversa. O modo rápido começa com três valores e uma ronda por valor.
- A afinação completa tem duas etapas de seis rondas. A rápida tem uma etapa de três rondas. Uma regressão por processo gaussiano ajustada localmente usa a pontuação das rondas, a dispersão dos disparos e os padrões de alvos comuns. Estima a relação entre o logaritmo da sensibilidade e a pontuação. Considera o desempenho estimado e a incerteza para escolher novos valores. Se dois valores próximos forem plausíveis, pode repetir ambos e testar um valor intermédio. Se vencer um extremo, pode ampliar o intervalo.
- A confirmação compara dois valores já testados, escolhidos pelo modelo. Há quatro pares de rondas novas no completo e dois no rápido. Cada par usa alvos de dificuldade equivalente em ordem baralhada. As duas sensibilidades aparecem o mesmo número de vezes em primeiro e segundo lugar. Só a média observada na confirmação decide o resultado. São 48 tentativas por finalista no completo e 24 no rápido, antes das rondas extra.
- Em **Ver análise**, passa o rato pelos pontos para consultar os valores medidos antes da confirmação. A linha mostra a previsão e a faixa representa um desvio-padrão do modelo. Não é uma garantia estatística de acerto. Os pares da confirmação aparecem à direita.
- O tempo mostrado é a mediana dos disparos certeiros. A percentagem de acertos inclui falhas e tempos esgotados. A distância ao centro é calculada em graus entre a direção da mira e o centro do alvo.

Cada disparo recebe até 100 pontos. Um acerto vale 62 pontos e a proximidade ao centro vale até 38. O fator de tempo diminui a pontuação a partir de 180 ms. Para erro angular dividido pelo raio do alvo igual a d e tempo em milissegundos igual a t, a fórmula é

    (62 × acerto + 38 × exp(−0,65 × d²)) × exp(−max(0, t − 180) / 950)

Um disparo antes de 100 ms ou a partir de 2200 ms vale zero. O valor de acerto é 1 quando o centro da mira está dentro do alvo e 0 nos restantes casos.

O Vetor só assinala uma vantagem consistente no teste completo quando o vencedor supera o outro em pelo menos três quartos dos pares, a diferença média ultrapassa 1,5 pontos e supera uma margem baseada na variação entre pares. A recomendação fica indisponível se o vencedor acertar menos de 20% dos disparos, menos de 10 no completo ou menos de 6 no rápido. Um resultado no limite da pesquisa é assinalado em separado.

A pontuação, a duração e os critérios de consistência são escolhas de desenho da app. A estimativa depende dos valores testados, da tua forma no dia e do equipamento. Não garante um ótimo universal. Não reproduz recuo, movimento do agente, latência do servidor nem miras com zoom.

## Referências técnicas

O Vetor usa movimentos relativos de rato via Raw Input. A Riot descreve o uso desta tecnologia nas [notas da versão 3.07](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-3-07/). A câmara usa a referência de [0,07 graus por contagem a sensibilidade 1 e campo horizontal de 103° em 16∶9](https://boacall.com.br/ferramentas/conversor-sensibilidade/).

## Dados e compilação

O progresso, a sens inicial e a preferência de som ficam em %LOCALAPPDATA%\VetorAim. Cada sessão concluída cria um ficheiro .vtr no mesmo local. O botão **Exportar CSV** guarda as tentativas pontuadas onde escolheres, com separador de ponto e vírgula e vírgula decimal. A app não precisa de ligação à Internet nem de uma conta.

Para compilar a partir desta pasta, usa o Visual Studio Build Tools 2022 com C++ para ambiente de trabalho, MSVC x64 e Windows SDK. Executa compilar.cmd para gerar Vetor.exe. O ícone já está incluído. O ficheiro icone.js só serve para o regenerar, opcionalmente, com o Node.js.

Para os testes automáticos, executa compilar.cmd test e depois TesteVetor.exe numa pasta com permissão de escrita. O programa de testes usa movimentos simulados e produz imagens PNG da interface nessa pasta. Não gera dados no histórico pessoal. As simulações verificam a implementação e não medem a qualidade da tua pontaria.

Para repetir o ensaio sintético, executa `TesteVetor.exe --simulation`. As linhas 0, 1 e 2 correspondem ao método anterior, ao completo adaptativo e ao rápido. Cada método recebe os mesmos 720 perfis simulados, com sens de referência conhecida, ruído, fadiga e falhas ocasionais. O erro é a diferença absoluta entre a sens recomendada e a referência, dividida pela referência. Este ensaio não inclui jogadores reais.
