# Vetor · Notas de atualização

## [1.1.0 · Começa com a tua sens atual](https://github.com/smiguelmonas-wq/Vetor/releases/tag/v1.1.0)

Já podes usar a sensibilidade que tens no VALORANT como ponto de partida.

- O novo campo **Sens atual** aceita valores de 0,010 a 5,000, com ponto ou vírgula e até três casas decimais. O Vetor guarda o valor para a próxima sessão.
- Os oito alvos de aquecimento usam a sens indicada. A fase inicial inclui duas rondas com esse valor para o comparar com outras opções.
- Se deixares o campo vazio, manténs a estimativa automática da versão 1.0.
- O resultado mostra a diferença percentual entre a sens de partida e a recomendada. Essa percentagem mede a alteração da sensibilidade.
- Podes retomar uma sessão da versão anterior. Para aplicar outro valor de partida, escolhe **Novo teste**.

---

## [1.0.0 · Primeira calibração de pontaria](https://github.com/smiguelmonas-wq/Vetor/releases/tag/v1.0.0)

A primeira versão do Vetor compara sensibilidades de mira sem zoom com o teu próprio rato. Funciona offline no Windows x64.

- Oito movimentos iniciais estimam uma sensibilidade de partida. Nesta fase a imagem fica fixa.
- O teste combina microajustes, flicks longos e alvos em movimento. São 30 rondas e 360 disparos pontuados.
- A pontuação considera o acerto, a distância ao centro e o tempo de resposta. Os dois finalistas enfrentam alvos de dificuldade equivalente.
- Se o resultado for renhido, podes jogar mais oito rondas de confirmação.
- Podes interromper e retomar a sessão, consultar o histórico local, exportar os disparos para CSV e copiar a sens sugerida.

**Arquivo histórico** — Preservámos o executável da versão 1.0.0. O código-fonte original desta versão não está disponível. O arquivo automático do GitHub contém os ficheiros preservados.

---

**Ficheiros de distribuição** — Em cada lançamento, `Vetor.exe` é a aplicação para Windows x64 e `SHA256SUMS.txt` contém os valores de verificação. Os caminhos locais nas mensagens de diagnóstico foram abreviados nas cópias públicas. O código executável manteve-se igual. A partir da versão 1.1.0 também está disponível o arquivo original `Vetor-Codigo.zip`.
