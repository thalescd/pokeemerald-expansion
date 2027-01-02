# Plano: STEVEN CHAMPION

- **Branch:** `plan/steven-champion`
- **Status:** concluído (2027-01-02; restam testes de pós-game em "Como testar")
- **Criado em:** 2026-12-28
- **Escopo (pode alterar):** descrito em "Objetivo"
- **Fora de escopo:** descrito em "Objetivo"

Este plano só pode ser trabalhado na branch acima. As regras de trabalho (levantamento antes de executar, anotar o
progresso aqui, uma decisão por vez) estão no `CLAUDE.md`.

Valores de **Status**: `planejado`, `em andamento`, `concluído`, `abandonado`.

## Objetivo

Voltar à estrutura de Ruby/Sapphire: **Wallace é o líder do 8º ginásio (Sootopolis)** e **Steven é o campeão da Liga**.

O motivo é a variedade. No Emerald o jogador enfrenta quase em sequência Archie, Juan e Wallace, todos com foco em
água. Steven é o único treinador de aço de destaque e participa da história inteira, então faz mais sentido como
desafio final.

Falas e eventos que dependem de quem é líder ou campeão mudam junto.

**Referência:** [Pokémon Emerald Legacy](https://github.com/cRz-Shadows/Pokemon_Emerald_Legacy) (commit `6465639`,
2026-07-20). Serve de comparação de fluxo e de tom. Ele parte do pokeemerald original, então o código não é copiado
direto.

**Escopo:** mapas e falas ligados a Steven, Wallace, Juan e Lance, entradas de treinador (sem balancear times), match call e os poucos pontos em C listados
abaixo.

**Fora de escopo:** as outras mudanças do Legacy (rival virando professor, Eon Ticket com o Steven, Zinnia, revanches da
Elite Four, recompensa do Juan, reescrita de Maxie e Archie).

## Decisões

- 2026-12-28: Steven volta a ser o campeão e Wallace o líder do 8º ginásio. Conversas e eventos são ajustados a isso.
- 2026-12-28: o Emerald Legacy é a base de comparação.
- 2026-12-28: em Meteor Falls o adversário passa a ser o **Lance**, no lugar do Steven. A sala deixa de ficar trancada
  até o fim do jogo. Vencido, Lance ensina **Draco Meteor** aos Pokémon dragão do jogador.
- 2026-12-28: os times ficam com o usuário, que os edita conforme avança no jogo. O plano só cria as entradas, com times
  provisórios.
- 2026-12-28: a sala e a arena com as cores do Steven entram no plano.
- 2026-12-28: **Steven é sempre o campeão e Wallace sempre o líder**, inclusive depois da Liga e nas revanches. Juan sai
  do jogo como líder.
- 2026-12-28: no Sky Pillar vale a versão do Legacy: Wallace deduz sozinho pelas inscrições da caverna, sem a pergunta ao
  jogador.
- 2026-12-28: o Sceptile Mega e o Charizard Mega X, que neste hack são versões regionais dragão, também devem aprender
  Draco Meteor.

- 2026-12-29: usar as falas originais de [pokeruby](https://github.com/pret/pokeruby) (commit `5784633`) sempre que
  existirem. Texto próprio só onde a história do Emerald é diferente (Cave of Origin, Sky Pillar, revanches, ligações,
  TM de Liquidation).
- 2026-12-29: o usuário não pode testar em emulador agora. A implementação segue e os testes ficam anotados em "Como
  testar".
- 2027-01-02: saves antigos não precisam ser testados neste plano.
- 2027-01-02: merge na `master` com os itens desmarcados em "Como testar" ainda sem teste no emulador.

## Como o Legacy resolveu

| Momento | Ginásio de Sootopolis | Campeão |
|---|---|---|
| Primeira passagem | Wallace | Steven |
| Depois de vencer a Liga | Juan (com revanches) | Wallace, como desafiante ao título do jogador |

- Steven continua em Meteor Falls depois da Liga, com um time mais forte.
- Wallace não diz mais que largou o ginásio. Depois da crise ele convida o jogador e entra no ginásio.
- A troca é controlada por `FLAG_IS_CHAMPION`.

## Levantamento

**Obrigatório antes de executar. Aprovado pelo usuário em:** 2026-12-29

Este é um levantamento preliminar, feito por leitura.

### O que muda: fluxo

| Lugar | Mudança |
|---|---|
| `EverGrandeCity_ChampionsRoom` | Steven no lugar do Wallace, com falas próprias. Rever as falas do rival e de Birch |
| `EverGrandeCity_HallOfFame` | Steven acompanha o jogador |
| `SootopolisCity_Gym_1F` | Wallace no lugar do Juan: luta, insígnia, TM, registro e revanches |
| `CaveOfOrigin_B1F` | Sai a pergunta sobre Rayquaza. Wallace se apresenta como líder e deduz o Sky Pillar |
| `SootopolisCity` | Wallace convida e entra no ginásio, em vez de dar passagem. Placa do ginásio |

### O que muda: só falas

| Lugar | Hoje |
|---|---|
| `SkyPillar_Outside` | Wallace diz que deixou o jogador para trás. Ajustar para o combinado de se encontrarem lá |
| `SootopolisCity` (Steven) | Falas sobre Wallace e o Sky Pillar, para combinar com a nova dedução |
| `SootopolisCity_Gym_B1F` | As treinadoras citam Juan como líder |
| `SootopolisCity_PokemonCenter_1F` | O ginásio é "do mestre do Wallace" |
| `SootopolisCity_House3` | "SOOTOPOLIS's JUAN has many fans" (o Legacy não ajustou) |
| `MossdeepCity` | Boato do líder novo que treinou Wallace  |
| `data/text/match_call.inc` | As quatro ligações do Juan passam a ser do Wallace. Sai a ligação do Wallace como campeão. Steven dá parabéns pelo Hall da Fama como quem não estava lá |

A carta na casa do Steven diz que ele não volta tão cedo e precisa combinar com ele estar na Liga. O Beldum continua.
As falas de Granite Cave já combinam.
O tutor de Double-Edge fala do líder de Sootopolis sem citar nome.

### O que muda: dados e C

- **Treinadores:** nenhum ID novo. Cada ID mantém a função que tem hoje e só muda de dono, o que também preserva os
  saves:

  | ID | Hoje | Passa a ser |
  |---|---|---|
  | 272 | `TRAINER_JUAN_1` | `TRAINER_WALLACE_1` (ginásio) |
  | 798 a 801 | `TRAINER_JUAN_2` a `5` | `TRAINER_WALLACE_2` a `5` (revanches) |
  | 335 | `TRAINER_WALLACE` | `TRAINER_STEVEN` (Liga) |
  | 804 | `TRAINER_STEVEN` | `TRAINER_LANCE` (Meteor Falls) |

- **Revanche e contatos:** `REMATCH_JUAN` vira `REMATCH_WALLACE`, com as flags e os textos correspondentes. A entrada da
  Liga (o atual `REMATCH_WALLACE`) sai da tabela junto com o contato `MC_HEADER_WALLACE`, porque Steven já tem contato
  próprio (`MC_HEADER_STEVEN`). Tirar só o contato não basta: o PokéNav mostraria um segundo Steven, como treinador
  comum, depois da luta. A entrada é a última da tabela e a Elite Four não tem revanche por ali, então nada se perde.
- **Classe:** Steven usa `Champion`, que já traz a arena e a música de vitória da Liga, mais `Mugshot`. Wallace usa
  `Leader`.
- **Menu:** `MULTI_WHERES_RAYQUAZA` fica sem uso e pode sair.

### Lance em Meteor Falls

- **Sprites:** já existem o de mapa (`OBJ_EVENT_GFX_LANCE`) e o de batalha (`TRAINER_PIC_ELITE_FOUR_LANCE_FRLG`), e
  nenhum dos dois está restrito à versão FireRed. Só o time precisa ser criado.
- **Acesso:** a entrada é aberta por `MeteorFalls_1F_1R_OnLoad` quando `FLAG_SYS_GAME_CLEAR` está ligada. Basta abrir
  sempre. Ela fica acima de uma cachoeira, então pelo caminho principal o jogador só chega com Waterfall, ou seja,
  depois do 8º ginásio. O teto de nível nesse ponto é 75.
- **Draco Meteor:** usa a macro `move_tutor`, sem flag, para poder ensinar quantas vezes quiser. Hoje 78 entradas de
  `all_learnables.json` têm o golpe, todas de dragões, menos Mew. Faltam estes dragões do hack:

  | Pokémon | Situação |
  |---|---|
  | Ampharos | Falta o golpe na lista dele |
  | Sceptile Mega | Usa a lista do Sceptile comum. Precisa de lista própria, senão o Sceptile de planta também aprende |
  | Charizard Mega X | Mesmo caso do Sceptile Mega (evolui com Dragon Fang) |

  As inclusões vão em `tools/learnset_helpers/porymoves_files/_custom.json`, porque `all_learnables.json` é gerado a
  partir dali. As listas próprias precisam repetir os golpes da forma comum. O gerador cria a lista nova sozinho quando
  `.teachableLearnset` da espécie aponta para um nome novo.
- **Fala que já combina:** Nicolas, na sala ao lado, diz que os usuários de dragão treinam ali e que "the CHAMPION even
  visits".
- **Nomes internos:** manter `MeteorFalls_StevensCave` no mapa, para não mexer em layout e encontros à toa. Renomear a
  flag de derrota para `FLAG_DEFEATED_METEOR_FALLS_LANCE`. Ela também aparece em `src/vs_seeker.c`, que está desligado.

### Cores do Steven

O Legacy usa os mesmos desenhos da sala e troca só as paletas. Aqui basta criar um tileset novo com outra paleta, apontar
o layout da sala do campeão para ele e trocar a paleta da arena de campeão. O tileset atual não pode ser alterado
direto, porque é o mesmo das salas da Elite Four. As paletas podem ser próprias ou as do Legacy, com crédito.

### O que é compartilhado e pode quebrar

- **Renomeação de IDs:** `TRAINER_WALLACE` e `TRAINER_STEVEN` passam a significar outra luta. Renomear na ordem certa,
  para um nome não cair no papel do outro.
- **Parceiro do Space Center:** `PARTNER_STEVEN` é separado e não muda.
- **Branch `tate-liza-multi-battle`:** também mexe em `opponents.h` e `trainers.party`. Pode dar conflito no merge.
- **`VAR_SOOTOPOLIS_WALLACE_STATE`** guarda para que lado Wallace deu passagem. Se ele entrar no ginásio, a variável
  perde o uso e o objeto precisa ficar escondido.
- **Texto de derrota do Juan** é longo e exigiu aumentar um buffer de batalha. O do Wallace deve ser mais curto.
- **Fã-clube de Lilycove** (`src/field_specials.c`) cita Wallace e Steven como famosos. Continua válido.

### O que não será tocado

Os encontros com Steven em Granite Cave, Route 118, 120 e 128 e Mossdeep, a luta em dupla no Space Center, a cena do
Rayquaza, o quebra-cabeça de gelo do ginásio e o Battle Frontier.

## Fases

1. **Dados:** entradas de treinador com times provisórios.
2. **Ginásio:** Wallace como líder, falas do guia, estátua, treinadoras e revanches.
3. **Sootopolis e arredores:** cena do Wallace, placa, Cave of Origin, Pokémon Center, House3 e Mossdeep.
4. **Liga:** sala do campeão e Hall da Fama com Steven, mais as cores da sala e da arena.
5. **Meteor Falls:** Lance, sala aberta e tutor de Draco Meteor.
6. **Pós-game:** match call e carta do Steven.

## Progresso

- [x] 2026-12-28: levantamento preliminar por leitura, comparando com o Emerald Legacy. Nada foi compilado nem testado
- [x] 2026-12-28: decisões de fluxo respondidas
- [x] 2026-12-29: levantamento aprovado
- [x] Implementação
  - [x] 2026-12-29: fase 1, entradas de treinador, tabela de revanche e contatos. Times provisórios: Wallace com os do
    Juan, Steven com o de Meteor Falls em níveis 55-58, Lance com o de FireRed. As ligações do Wallace, que eram da
    fase 6, entraram junto. Não compilado
  - [x] 2026-12-29: fase 2, ginásio com Wallace. A fala do TM dizia Water Pulse e agora diz Liquidation, que é o TM
    entregue. Não compilado
  - [x] 2026-12-29: fase 3, Sootopolis e arredores. Wallace entrega Waterfall e entra no ginásio pela porta. Na Cave of
    Origin ele deduz o Sky Pillar sozinho e marca o encontro lá. Saíram `MULTI_WHERES_RAYQUAZA` e
    `VAR_SOOTOPOLIS_WALLACE_STATE` (agora `VAR_UNUSED_0x40D8`; saves antigos podem ter 1 ou 2 nela). Saves em que
    Waterfall já foi entregue escondem o Wallace de fora ao recarregar o mapa. Não compilado
  - [x] 2026-12-29: build das fases 1 a 3 feito pelo usuário, sem erros. Nada testado em emulador
  - [x] 2026-12-29: falas do ginásio, da placa, do Pokémon Center e da House3 trocadas pelas do Ruby. Steven ganhou a
    fala "WALLACE is waiting for you inside" depois da entrega de Waterfall. Não compilado
  - [x] 2026-12-29: fase 4, sala do campeão e Hall da Fama com Steven, com as falas do Ruby. Cores originais do Ruby (as
    mesmas que o Legacy usa): `gTileset_EliteFourSteven` na sala e `steven.pal` na arena. Não compilado
  - [x] 2026-12-29: fase 5, Lance em Meteor Falls com a sala sempre aberta. Depois da luta ele ensina Draco Meteor
    quantas vezes o jogador quiser. Ampharos, Sceptile Mega e Charizard Mega X aprendem; as formas comuns não (conferido
    simulando o gerador de listas). Não compilado
  - [x] 2026-12-29: fase 6, ligação do Steven depois da Liga fala da luta entre os dois. A carta na casa dele ficou como
    está: o Ruby usa quase o mesmo texto, também com Steven campeão. Não compilado
  - [x] 2026-12-29: build das fases 4 a 6 feito pelo usuário, sem erros aparentes. Nada testado em emulador
  - [x] 2026-12-29: primeira rodada de testes do usuário no emulador, 12 itens passaram e nenhuma falha foi relatada. O
    que não está marcado em "Como testar" continua sem teste
  - [x] 2027-01-02: nova rodada de testes do usuário, sem falhas: Waterfall vindo de qualquer lado, placa, Pokémon
    Center, ginásio, página do Wallace no PokéNav e Meteor Falls. Falta confirmar a entrega do TM com a mochila cheia
- [x] 2027-01-02: `make check` rodado pelo usuário, sem falhas novas
- [x] 2027-01-02: itens ainda sem teste (fora a entrega do TM com a mochila cheia) conferidos só por leitura do código,
  nenhum problema encontrado. Continuam desmarcados em "Como testar"
- [ ] Teste no emulador: parcial, ver "Como testar"
- [x] Commits
- [x] 2027-01-02: merge na `master`

## Como testar

Marcado = testado pelo usuário no emulador, em 2026-12-29 ou, onde indicado, em 2027-01-02. O resto não foi testado ou não foi observado. Marcar conforme for testando.

**Sootopolis e Sky Pillar (fase 3)**
- [x] Steven leva até a Cave of Origin e apresenta Wallace como líder.
- [x] Wallace deduz o Sky Pillar sem fazer pergunta e some da caverna.
- [x] No Sky Pillar, a porta está aberta e a cena vai até o fim.
- [ ] De volta a Sootopolis durante a crise, a fala do Steven cita a Route 131.
- [x] Depois do Rayquaza, falar com Maxie e Archie e então com Wallace, vindo de baixo: ele entrega Waterfall, a porta
  abre e ele entra.
- [x] O mesmo, vindo da esquerda e da direita (2027-01-02).
- [x] Steven, do lado de fora, diz que Wallace espera lá dentro.
- [x] Entrar no Pokémon Center e sair: Wallace não reaparece do lado de fora.
- [x] Placa do ginásio e Pokémon Center falam de Wallace (2027-01-02).
- [ ] House3 e o boato em Mossdeep falam de Wallace.

**Ginásio (fase 2)**
- [x] Guia, treinadoras e estátua citam Wallace, antes e depois da vitória (2027-01-02).
- [x] Vencer Wallace: insígnia, TM03 e contato no PokéNav. O TM03 entregue é Liquidation (confirmado em
  2027-01-02).
- [x] Página de detalhes do Wallace no PokéNav (2027-01-02).
- [ ] Repetir a entrega do TM com a mochila cheia.

**Meteor Falls (fase 5)**
- [x] A entrada da sala está aberta antes da Liga, e só se chega a ela com Waterfall.
- [x] O sprite do Lance aparece com as cores certas, no mapa e na batalha.
- [x] Vencer Lance: ele oferece Draco Meteor logo em seguida.
- [x] Recusar, falar de novo e ensinar. Repetir com um segundo Pokémon.
- [x] Podem aprender: Ampharos, Sceptile Mega, Charizard Mega X e um dragão comum (2027-01-02).
- [x] Não podem: Sceptile e Charizard comuns, e um Pokémon que não é dragão (2027-01-02).
- [x] Sceptile Mega e Charizard Mega X continuam aprendendo os TMs de antes (2027-01-02).
- [x] A cena da Team Magma em Meteor Falls funciona como antes, com a entrada nova já aberta (2027-01-02).

**Liga (fase 4)**
- [x] A sala do campeão está nas cores do Steven, e as quatro salas da Elite Four não mudaram.
- [x] A arena da batalha contra Steven está nas cores dele.
- [x] Depois da vitória: rival, Birch, Steven e a caminhada até o Hall da Fama, sem ninguém preso no caminho.
- [ ] Repetir com personagem masculino e feminino, porque o rival muda.

**Pós-game (fases 1 e 6)**
- [ ] Steven é o campeão de novo na segunda passagem.
- [ ] O PokéNav mostra um só Steven, e a ligação dele fala da luta na Liga.
- [ ] Wallace liga, aceita revanche e a revanche em dupla funciona.
- [ ] Juan não aparece em lugar nenhum.

**Saves antigos** (dispensado pelo usuário em 2027-01-02, não testado)
- Save que já venceu a Liga: ginásio, Liga e contatos corretos.
- Save que já tinha vencido Steven em Meteor Falls: a flag é a mesma, então Lance conta como vencido e já ensina
  Draco Meteor sem lutar. Isso é esperado.

**Observação:** a lista das duas Megas é uma cópia da lista da forma comum. Golpe novo dado ao Sceptile ou ao Charizard
em `_custom.json` precisa ser repetido na entrada da Mega.
