# Vetor

**Encontra a tua sensibilidade de mira para VALORANT.** O Vetor compara a rapidez e a precisão dos teus disparos em três tipos de exercício. Funciona offline no Windows x64, em português, sem instalação nem questionários.

**[Descarregar Vetor.exe · Última versão](https://github.com/smiguelmonas-wq/Vetor/releases/latest/download/Vetor.exe)** &nbsp;·&nbsp; [Notas de atualização](CHANGELOG.md) &nbsp;·&nbsp; [Manual](LEIA-ME.md) &nbsp;·&nbsp; [Todas as versões](https://github.com/smiguelmonas-wq/Vetor/releases)

![Ecrã de calibração do Vetor com a sens atual opcional e a escolha do modo de teste](docs/inicio.png)

## Sens dos pros

Na aba **Pros**, pesquisa entre **546 perfis** por nome ou equipa. Compara o DPI, a sensibilidade e o eDPI de jogadores como aspas, TenZ, Demon1 e Zekken. Indica o teu DPI para converter a sens do jogador e escolhe **Usar na calibração** para a experimentar no próximo teste.

![Lista de perfis e conversão para o DPI do teu rato](docs/pros.png)

A lista funciona offline e inclui também antigos profissionais. Os dados de [ProSettings](https://prosettings.net/lists/valorant/) e [ValDB](https://valdb.gg/pro-settings/) foram consultados a 20/12/2026 e podem mudar. Cada perfil tem uma ligação para consultar a fonte dos valores.

## Escolhe o teste

| Modo | Tempo estimado | Rondas | Disparos pontuados | Quando usar |
| --- | --- | ---: | ---: | --- |
| **Completo** | 7 a 10 min | 30 | 360 | Para afinar e confirmar a escolha |
| **Rápido** | 2 a 3 min | 10 | 120 | Para uma primeira estimativa, com **menor precisão** |

Cada modo guarda o seu próprio progresso. Podes experimentar o rápido sem perder a sessão completa.

## Começar a jogar

1. Abre o `Vetor.exe` e usa o mesmo rato, perfil e DPI que usas no jogo.
2. Em **Sens atual**, introduz a sensibilidade de mira sem zoom, por exemplo `0,350`. Podes deixar o campo em branco para o Vetor estimar um valor inicial.
3. Em **Definições**, ajusta a mira, os contornos e o formato do ecrã antes de começar. A arena permite 16∶9, 16∶10 esticado e 4∶3 esticado.
4. Seleciona **Iniciar calibração**. Se deixaste a sens em branco, a imagem fica fixa nos primeiros oito movimentos. Aponta na direção do alvo e clica. Nas rondas seguintes, centra a mira no alvo.
5. Usa **Espaço** para começar cada ronda e **Esc** para fazer uma pausa. No fim, escolhe **Copiar valor** e experimenta a recomendação no campo de treino do jogo.

## Como o Vetor escolhe a sensibilidade

Cada ronda mistura microajustes, flicks longos e alvos móveis. O Vetor mede o tempo, os acertos e a distância ao centro. Um modelo estatístico local usa esses resultados e a incerteza das medições para escolher que valores testar a seguir.

Na confirmação, os dois finalistas enfrentam alvos de dificuldade equivalente. Só contam os disparos dessa fase. Se a vantagem for pequena, podes repetir a comparação. A recomendação é uma estimativa para o equipamento e o desempenho dessa sessão.

| Contornos personalizáveis | Comparação dos finalistas |
| --- | --- |
| [![Pré-visualização dos contornos e da mira](docs/contornos.png)](docs/contornos.png) | [![Comparação de sensibilidades com resultados simulados](docs/analise.png)](docs/analise.png) |

As imagens usam dados simulados. Os quatro perfis de contorno são aproximações visuais. Usa **Definições → Contornos → Usar captura** para selecionar o RGB exato de um píxel da tua imagem.

## Versões para Windows x64

| Versão | Alteração principal | Aplicação |
| --- | --- | --- |
| [**2.1.0**](https://github.com/smiguelmonas-wq/Vetor/releases/tag/v2.1.0) | 546 perfis de jogadores e conversão de DPI | [Descarregar 2.1.0](https://github.com/smiguelmonas-wq/Vetor/releases/download/v2.1.0/Vetor.exe) |
| [2.0.0](https://github.com/smiguelmonas-wq/Vetor/releases/tag/v2.0.0) | Teste rápido, afinação adaptativa, análise e personalização | [Descarregar 2.0.0](https://github.com/smiguelmonas-wq/Vetor/releases/download/v2.0.0/Vetor.exe) |
| [1.1.0](https://github.com/smiguelmonas-wq/Vetor/releases/tag/v1.1.0) | Sensibilidade de partida opcional | [Descarregar 1.1.0](https://github.com/smiguelmonas-wq/Vetor/releases/download/v1.1.0/Vetor.exe) |
| [1.0.0](https://github.com/smiguelmonas-wq/Vetor/releases/tag/v1.0.0) | Primeira calibração com 30 rondas | [Descarregar 1.0.0](https://github.com/smiguelmonas-wq/Vetor/releases/download/v1.0.0/Vetor.exe) |

Cada lançamento inclui `SHA256SUMS.txt`. Para confirmar a transferência, executa `Get-FileHash .\Vetor.exe -Algorithm SHA256` no PowerShell e compara o resultado com a linha de `Vetor.exe` da mesma versão. O código-fonte está disponível a partir da 1.1.0.

## Compilação e testes

Usa o Visual Studio Build Tools 2022 com C++ para ambiente de trabalho, MSVC x64 e Windows SDK. Na pasta do projeto, executa `.\compilar.cmd` para gerar o executável. Para correr os testes no PowerShell, usa

```powershell
.\compilar.cmd test
.\TesteVetor.exe
.\TesteVetor.exe --simulation
```

O ensaio compara três métodos com os mesmos 720 perfis simulados. O [manual](LEIA-ME.md) descreve a pontuação, o método de seleção e os limites das simulações.

## Privacidade e compatibilidade

O Vetor guarda definições e sessões em `%LOCALAPPDATA%\VetorAim`. A escolha de cores processa a captura localmente. A exportação CSV só ocorre quando a pedes. Para atualizar, fecha a versão anterior entre rondas e abre o novo executável. Uma sessão antiga mantém o método original até terminar.

Projeto independente, sem afiliação à Riot Games. O Vetor não lê nem altera o VALORANT. Aplica manualmente a sensibilidade sugerida no jogo.
