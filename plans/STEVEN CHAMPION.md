# Plano: STEVEN CHAMPION

- **Branch:** `plan/steven-champion`
- **Status:** planejado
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

## Como o Legacy resolveu

| Momento | Ginásio de Sootopolis | Campeão |
|---|---|---|
| Primeira passagem | Wallace | Steven |
| Depois de vencer a Liga | Juan (com revanches) | Wallace, como desafiante ao título do jogador |

- Steven continua em Meteor Falls depois da Liga, com um time mais forte.
- Wallace não diz mais que largou o ginásio. Depois da crise ele convida o jogador e entra no ginásio.
- A troca é controlada por `FLAG_IS_CHAMPION`.

## Decisões pendentes

1. **Quem ocupa cada lugar depois da Liga?** Com Lance em Meteor Falls, Steven não tem mais outra luta no pós-game.
   - **A: igual ao Legacy.** Wallace desafia o jogador na Liga e Juan assume o ginásio. Aproveita as revanches do Juan,
     mas Steven é enfrentado uma única vez no jogo inteiro e a Liga volta a terminar em água.
   - **B (recomendada): fixo.** Steven sempre campeão e Wallace sempre líder, com as revanches. Os quatro espaços de
     revanche do Juan passam para o Wallace. Juan deixa de ser líder e só é citado como mestre dele, ou vira um
     personagem da cidade. A sala do campeão não precisa trocar de personagem nem de cor, e a carta na casa do Steven
     precisa de ajuste, porque diz que ele não volta tão cedo.
2. **Como Wallace descobre o Sky Pillar?**
   - **Hoje:** Wallace não sabe onde está Rayquaza e pergunta ao jogador, que escolhe em uma lista.
   - **Legacy:** não há pergunta. Wallace se apresenta como líder, conta que estudou as inscrições da caverna e que elas
     falam de um "Dragon Lord" que acalma os outros dois. Ele mesmo conclui que é o Sky Pillar, na Route 131, diz que
     sabe abrir a porta e vai na frente.
   - Recomendação: manter a pergunta e trocar só a apresentação dele.

## Levantamento

**Obrigatório antes de executar. Aprovado pelo usuário em:** _(ainda não)_

Este é um levantamento preliminar, feito por leitura. As partes de pós-game com Juan e Wallace na Liga valem só para a
opção A.

### O que muda: fluxo

| Lugar | Mudança |
|---|---|
| `EverGrandeCity_ChampionsRoom` | Steven na primeira vez, Wallace nas revanches. Falas de Steven, do rival e de Birch |
| `EverGrandeCity_HallOfFame` | Quem acompanha o jogador segue a mesma regra |
| `SootopolisCity_Gym_1F` | Wallace entrega insígnia e TM. Depois da Liga, Juan |
| `SootopolisCity` | Wallace convida e entra no ginásio, em vez de dar passagem. Placa do ginásio |

### O que muda: só falas

| Lugar | Hoje |
|---|---|
| `CaveOfOrigin_B1F` | Wallace diz que deixou o ginásio com Juan |
| `SootopolisCity_Gym_B1F` | As treinadoras citam Juan como líder |
| `SootopolisCity_PokemonCenter_1F` | O ginásio é "do mestre do Wallace" |
| `SootopolisCity_House3` | "SOOTOPOLIS's JUAN has many fans" (o Legacy não ajustou) |
| `MossdeepCity` | Boato do líder novo que treinou Wallace (rever também no Legacy) |
| `data/text/match_call.inc` | Wallace pergunta se o jogador conhece Steven e diz que ele raramente luta. Juan fala da "nossa batalha" antes de ela existir. Steven dá parabéns pelo Hall da Fama como quem não estava lá |

Já combinam com a ideia: a carta e o Beldum na casa do Steven, e as falas dele em Granite Cave.
O tutor de Double-Edge fala do líder de Sootopolis sem citar nome.

### O que muda: dados e C

- **Treinadores:** na opção B não há ID novo: `TRAINER_WALLACE` vira a luta do ginásio, `TRAINER_STEVEN` a da Liga e o
  Lance fica com o ID do Juan que sobrar (`TRAINER_JUAN_1`). Na opção A entram dois IDs novos.
- **Classe:** Steven campeão usa `Champion`, o que já traz a arena e a música de vitória da Liga. A arena usa a paleta
  `wallace.pal`. Precisa também de `Mugshot`.
- **Match call:** Juan só deve ser registrado depois da primeira luta com ele. A luta com Wallace no ginásio usa um ID
  fora da tabela de revanche, então o contato dele só deve aparecer depois da luta na Liga (a confirmar).
- **Revanches do Juan:** dependem de `TRAINER_JUAN_1` constar como vencido. O Legacy marca isso com `settrainerflag` ao
  vencer Wallace. O primeiro encontro com Juan precisa de fala própria, porque a atual diz "returned" e "again".

### Lance em Meteor Falls

- **Sprites:** já existem o de mapa (`OBJ_EVENT_GFX_LANCE`) e o de batalha (`TRAINER_PIC_ELITE_FOUR_LANCE_FRLG`), e
  nenhum dos dois está restrito à versão FireRed. Só o time precisa ser criado.
- **Acesso:** a entrada é aberta por `MeteorFalls_1F_1R_OnLoad` quando `FLAG_SYS_GAME_CLEAR` está ligada. Basta abrir
  sempre. Ela fica acima de uma cachoeira, então pelo caminho principal o jogador só chega com Waterfall, ou seja,
  depois do 8º ginásio. O teto de nível nesse ponto é 75.
- **Draco Meteor:** usa a macro `move_tutor`, sem flag, para poder ensinar quantas vezes quiser. A lista de quem pode
  aprender é gerada no build a partir de `all_learnables.json`. Hoje 78 entradas têm o golpe, todas de dragões, menos
  Mew. **Ampharos**, que é dragão neste hack, não está na lista e precisa ser incluído.
- **Fala que já combina:** Nicolas, na sala ao lado, diz que os usuários de dragão treinam ali e que "the CHAMPION even
  visits".
- **Nomes internos:** manter `MeteorFalls_StevensCave` no mapa, para não mexer em layout e encontros à toa. Renomear a
  flag de derrota para `FLAG_DEFEATED_METEOR_FALLS_LANCE`. Ela também aparece em `src/vs_seeker.c`, que está desligado.

### Cores do Steven

O Legacy usa os mesmos desenhos da sala e troca só as paletas, com um tileset novo e uma cópia do layout. Para a arena
usa outra paleta. Na opção B basta apontar o layout da sala para o tileset novo e trocar a paleta da arena de campeão,
sem código. Na opção A é preciso escolher layout e arena conforme o adversário. As paletas podem ser próprias ou as do
Legacy, com crédito.

### Proposta técnica (só na opção A): menos flags que o Legacy

O Legacy colocou dois personagens em cada mapa e criou seis flags para esconder um deles. Aqui dá para usar **um só
personagem com gráfico variável** (`OBJ_EVENT_GFX_VAR_1`), escolhido na entrada do mapa conforme `FLAG_IS_CHAMPION`.
Os movimentos continuam os mesmos, não há flag nova e saves existentes não mostram os dois sobrepostos.
Na sala do campeão o `VAR_0` já é do rival, por isso o `VAR_1`.

### O que é compartilhado e pode quebrar

- **IDs de treinador (só na opção A):** há 8 livres (856 a 863). A branch `tate-liza-multi-battle`, ainda fora da master, usa 856 e 857.
  Usar 858 e 859 se ela for entrar.
- **`FLAG_IS_CHAMPION`** é ligada dentro do Hall da Fama. Nada depois desse ponto na mesma cena pode depender dela para
  saber quem está ali.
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
6. **Pós-game:** match call, carta do Steven e o que depender da decisão 1.

## Progresso

- [x] 2026-12-28: levantamento preliminar por leitura, comparando com o Emerald Legacy. Nada foi compilado nem testado
- [ ] Decisões pendentes respondidas
- [ ] Levantamento aprovado
- [ ] Implementação
- [ ] Build e `make check`
- [ ] Teste no emulador
- [ ] Commits
- [ ] Merge na `master`

## Como testar

1. Chegar a Sootopolis durante a crise e falar com Wallace na Cave of Origin: ele se apresenta como líder.
2. Depois do Rayquaza, falar com Wallace na frente do ginásio, vindo de cada lado possível: ele entrega Waterfall e
   entra. Sair e voltar ao mapa: ele não reaparece do lado de fora.
3. Vencer Wallace: insígnia, TM, estátua e guia corretos. Repetir com a mochila cheia.
4. Vencer a Liga: Steven é o campeão e acompanha o jogador até o Hall da Fama.
5. Antes da Liga, com Waterfall: entrar na sala de Meteor Falls, vencer Lance e ensinar Draco Meteor a um dragão. Tentar
   com um Pokémon que não é dragão e com Ampharos. Falar de novo e ensinar a um segundo dragão.
6. Depois da Liga: conferir campeão, líder, contatos e revanches conforme a decisão 1.
7. Fazer os passos 4 e 6 com um personagem masculino e um feminino, porque as falas do rival mudam.
8. Carregar um save que já venceu a Liga: só um personagem em cada sala.
