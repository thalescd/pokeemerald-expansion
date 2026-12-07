# Plano: GROTTOS

- **Branch:** `plan/grottos`
- **Status:** concluído
- **Criado em:** 2026-11-17
- **Escopo (pode alterar):** o sistema de secret base inteiro (código, scripts, mapas interiores e tudo que o consome:
  TV, record mixing, batalhas, PC etc.); o sistema de decoração, reduzido ao quarto do jogador; o layout do
  `SaveBlock1`; as tabelas de encontro e a ferramenta que as gera; o código novo das grottos e os ganchos de passos e
  reset diário; as decorações que o Trader de Mauville oferece (fase 5, incluída em 2026-11-18).
- **Fora de escopo:** trocar o conteúdo das lojas e fontes de decoração (só listar); mover as entradas ou redesenhar os
  mapas interiores (eles podem ganhar objetos e scripts); DexNav; outras partes do save que não sejam secret base e
  decoração.

Este plano só pode ser trabalhado na branch acima. As regras de trabalho (levantamento antes de executar, anotar o
progresso aqui, uma decisão por vez) estão no `CLAUDE.md`.

Valores de **Status**: `planejado`, `em andamento`, `concluído`, `abandonado`.

---

## Objetivo

Trocar as secret bases por algo no estilo das Hidden Grottos de Black 2 / White 2. As passagens abertas com Secret Power
continuam onde estão e levam aos mesmos mapas, mas lá dentro, em vez da opção de montar uma base, há um Pokémon selvagem
com hidden ability que se renova com o tempo.

O sistema de secret base em si não interessa. O ganho maior é o espaço que ele ocupa no `SaveBlock1` (cerca de 3,2 KB só
em `secretBases[20]`), que pode ir para conteúdo mais importante. As grottos custam cerca de 41 bytes.

## Decisões

- 2026-11-16: reaproveitar só a abertura de passagem com Secret Power, as passagens e os mapas interiores. O resto do
  sistema de secret base sai.
- 2026-11-16: as 75 entradas de secret base viram grottos, uma grotto por entrada.
- 2026-11-16: o interior fica como está; no lugar da opção de secret base aparece um Pokémon. Só Pokémon, sem itens.
- 2026-11-16: hidden ability em 100% dos Pokémon de grotto.
- 2026-11-17: a passagem exige Secret Power toda vez. Não se guarda no save quais passagens foram abertas.
- 2026-11-17: decorações continuam existindo só no quarto do jogador, e só com as categorias que ele já aceita
  (bonecos e almofadas). As outras categorias saem.
- 2026-11-17: as lojas e fontes de decoração só são listadas no plano; o usuário decide o que colocar no lugar.
- 2026-11-17: regeneração híbrida. Todas as grottos enchem no reset diário e, além disso, a cada 256 passos cada grotto
  vazia tem 5% de chance de encher (valores do BW2). Os 5% valem direto, sem o fator de 20% de Pokémon do BW2, porque aqui
  só existe Pokémon.
- 2026-11-17: espécie e nível vêm de uma tabela própria por rota (opção C), com 5 slots e pesos 60/30/5/4/1 como a do
  surf. Uma grotto específica pode ganhar tabela própria se precisar.
- 2026-11-17: o slot sorteado é escolhido quando a grotto regenera e fica salvo, para que entrar e sair não troque o
  Pokémon.
- 2026-11-17: o Pokémon de grotto pode vir shiny pelas regras normais (sem shiny lock).
- 2026-11-17: a grotto esvazia quando o jogador foge, derrota ou captura o Pokémon.
- 2026-11-17: um plano único cobre tudo: grottos, remoção da secret base, redução das decorações e encolhimento do
  `SaveBlock1`. Para o usuário, as grottos só estão prontas quando a secret base sair do save; o espaço liberado é o
  objetivo principal, por causa da gen 10 (espécies, golpes e habilidades novas).
- 2026-11-17: whiteout na batalha da grotto também esvazia a grotto (esvaziar antes de começar a batalha).
- 2026-11-17: sem popup de nome ao entrar na grotto. Hoje o popup não aparece na primeira entrada numa base
  (`SecretBaseMapPopupEnabled`, `secret_base.c:452-458`), e toda entrada em grotto é desse tipo. Os 24 interiores
  passam a ter `show_map_name: false`.
- 2026-11-17: decoração de categoria removida, comprada ou ganha, cai no caminho de "sem espaço" que já existe
  (inventário de tamanho 0). Nenhum script de loja ou prêmio muda neste plano.
- 2026-11-17: o código de colocação de móveis que não são sprite é apagado (não funciona no quarto).
- 2026-11-17: diálogos de NPC que mencionam secret base ficam anotados em Pendências para o usuário revisar depois.
- 2026-11-17: aceito o fim do record mixing com Ruby/Sapphire/Emerald originais.
- 2026-11-17: tabelas das grottos num campo novo `grotto_mons` do `src/data/wild_encounters.json`.
- 2026-11-17: o local de encontro na ficha do Pokémon é o nome da rota da entrada, não "SECRET BASE". O local é gravado
  quando o Pokémon é criado (`pokemon.c:1010-1011`, mapsec do mapa atual, que seria o interior); o special da grotto
  sobrescreve com o mapsec da rota guardada no `dynamicWarp`.
- 2026-11-17: o NPC do Route 111 que dá a TM do Secret Power (`data/scripts/secret_power_tm.inc`) passa a explicar as
  hidden grottos, com o mesmo papel de antes. Só o texto muda; script e movimentos ficam. Texto aprovado no mesmo dia.
- 2026-11-17: levantamento aprovado; começar pela fase 1.
- 2026-11-17: estado das grottos (38 bytes) recortado do `filler1` do `SaveBlock1`, não no lugar de `secretBases` como
  o levantamento previa. A fase 1 não muda tamanho nem offsets do save; o `test/save.c` continua valendo.
- 2026-11-17: vars livres 0x40F7 (`VAR_HIDDEN_GROTTO_ID`) e 0x40F8 (`VAR_HIDDEN_GROTTO_STEP_COUNTER`), não a 0x4054
  como o levantamento propunha: na fase 1 o código da secret base ainda lê a 0x4054 como índice de `secretBases[]`.
- 2026-11-17: conteúdo provisório das 13 tabelas `grotto_mons` derivado da rota (grama; surf nas rotas 125 e 127). O
  usuário edita depois no Porymap.
- 2026-11-17: o reset diário sorteia um Pokémon novo também para as grottos que ainda estavam cheias (aprovado).
- 2026-11-17: fundo de batalha (`MAP_BATTLE_SCENE_FRONTIER`) e música (`MUS_FORTREE`) dos interiores ficam como estão
  por enquanto.
- 2026-11-18: fase 4 aprovada como proposta, inclusive mover `hiddenGrottoStates` para o lugar de `secretBases` e
  devolver o `filler1` ao tamanho do upstream.
- 2026-11-18: o texto do NPC do Route 111 fica como está (testado).
- 2026-11-18: nova fase 5 neste plano, antes do merge: sai o Trader de Mauville, e entra um NPC ligado às grottos. Ele diz
  que sempre quis ver um Pokémon com hidden ability; se o jogador mostrar um, ele agradece e dá uma Ability Capsule (que
  troca a habilidade entre as duas normais e nunca dá a hidden).
- 2026-11-18: o NPC novo aparece sempre, como NPC comum, no Pokémon Center de Mauville onde o Trader podia aparecer. Não é
  uma 5ª versão do velho de Mauville.
- 2026-11-18: a Ability Capsule é dada uma vez só.
- 2026-11-18: o Trader sai por inteiro (código, scripts, textos, specials e a struct dele no save).
- 2026-11-18: **as 4 decisões acima sobre o Trader e o NPC novo foram canceladas pelo usuário no mesmo dia.** Motivo: o
  usuário só quer NPCs que estão sempre lá, e o velho de Mauville continuaria sorteado entre as versões restantes (e
  trocado pelo record mixing). O velho fica como está. A fase 5 passa a ser só: o Trader deixa de oferecer decorações de
  categorias que não são mais aceitas. A ideia do NPC da hidden ability foi para Pendências.
- 2026-11-18: levantamento da fase 5 aprovado: TIRE → LOTAD DOLL e PRETTY FLOWERS → SEEDOT DOLL nos padrões do Trader.
- 2026-11-18: o Pokémon da grotto fica olhando em volta (`MOVEMENT_TYPE_LOOK_AROUND`) em vez de parado virado para
  baixo. Pedido do usuário; entra junto com a fase 5.
- 2026-11-19: nova fase 6: o menu de decoração mostra só DOLL e CUSHION, sem as 6 categorias vazias. A intenção do
  usuário é que essas categorias deixem de existir para o jogador. Depois da fase 6, o usuário revisa todas as formas de
  conseguir decoração dessas categorias (ver Pendências).
- 2026-11-19: fase 6 aprovada com a opção A (a janela das categorias continua do tamanho atual). O usuário vai ver como
  fica; a opção B (janela baixa) fica como alternativa.
- 2026-11-19: pesos dos 5 slots das grottos mudam de 60/30/5/4/1 para 32/32/16/16/4 (soma 100). As tabelas por rota não
  mudam; Pokémon repetidos em dois slots somam os pesos novos.
- 2026-11-26: nova fase 7: o vendedor de decoração do mercado de Slateport passa a vender as berries Kee, Maranga, Enigma,
  Jaboca e Rowap. Feita nesta branch porque envolve diretamente as secret bases (a Pretty Petal foi feita na `master` por
  outros motivos). A Enigma é a `ITEM_ENIGMA_BERRY` (cura 1/4 do HP ao levar golpe super efetivo), não a do e-Reader.
- 2026-11-26: as 5 berries custam 500 cada.
- 2026-11-26: o vendedor de berries de Slateport não exige mais o Secret Power; vende normalmente desde o início. Com
  isso, a fala dele sobre o grupo do Secret Power (`gText_ComeBackWithSecretPower`) fica sem uso e sai.
- 2026-11-26: a menina de Slateport, depois do Secret Power, diz só "If you put DOLLS or CUSHIONS on the floor, they'll
  get dirty…" (corta a parte de comprar BRICKS; fica pensativa em vez de dar dica de compra). Ideia do usuário.
- 2026-11-27: nova fase 8: a Glass Workshop (Route 113) cobra 1/5 da cinza em todas as trocas, e as duas decorações
  (PRETTY CHAIR e PRETTY DESK) viram TOXIC ORB e FLAME ORB.
- 2026-11-27: as tendas da Trick House (RED_TENT / BLUE_TENT) saem da revisão deste plano: o usuário vai editar todas
  as recompensas da Trick House de uma vez, em outro momento.
- 2026-11-27: as fontes de decoração do Battle Frontier (KISS_POSTER do Exchange Service Corner e os escudos da casa do
  Scott) saem da revisão deste plano: o foco agora é o jogo até a Elite Four, e o Battle Frontier é pós-jogo.
- 2026-11-27: nova fase 9: o prêmio do curador do museu de Lilycove (5 quadros de concurso rank Master) deixa de ser o
  GLASS ORNAMENT e passa a ser o SHINY CHARM, que hoje não existe em nenhum mapa. Ideia sugerida e aceita pelo usuário.
- 2026-11-27: levantamento da fase 9 aprovado como estava, inclusive a renomeação da flag 0xEC.
- 2026-11-27: nova fase 10: os encontros das grottos passam a depender do tipo da entrada (caverna, árvore, arbusto), para
  evitar Pokémon estranhos em árvores ou cavernas. As 4 cores de caverna contam como um tipo só.
- 2026-11-27: cada tipo tem 3 slots (em vez de 5), com pesos 55/35/10, para que rotas com vários tipos não fiquem com
  espécies demais.
- 2026-11-27: as tabelas novas começam com os 3 primeiros slots da tabela atual de cada rota, copiados para todos os tipos
  que a rota tem. O usuário vai reorganizar as espécies aos poucos.
- 2026-11-27: levantamento da fase 10 aprovado como estava.
- 2026-11-27: os dois orbs custam 500 de cinza cada (não 1200/1600). O resto do levantamento da fase 8 foi aprovado como
  estava: TOXIC no lugar da CHAIR, FLAME no da DESK, o ramo de decoração sai e nenhuma fala muda.
- 2026-12-06: as tabelas de grotto das rotas que faltam (118, 119, 120, 121, 123, 125, 127) o usuário vai organizando
  com o tempo, por conta própria.
- 2026-12-07: o teste do Trader de Mauville fica pendente e sai deste plano: o usuário vai mudar os velhos de Mauville
  num plano próprio (ideia em discussão: os 5 velhos fixos, cada um num NPC). Não bloqueia o merge.
- 2026-12-07: a ideia do NPC da hidden ability que dá uma Ability Capsule (Pendências desde 2026-11-18) foi descartada
  pelo usuário. O levantamento antigo continua no histórico do plano (commit `3ed8ae1282`).

## Levantamento

**Obrigatório antes de executar. Aprovado pelo usuário em:** 2026-11-17

Feito em 2026-11-17, só leitura, sem compilar. Os números de linha valem para o commit `543d86b799`.

### Números

- `struct SecretBase` = 160 bytes (os enums `Move`/`Species`/`Item` são `packed` e ocupam 2 bytes). `secretBases[20]` =
  3200 bytes (`include/global.h:1145`).
- Inventários de decoração que saem (desk, chair, plant, ornament, mat, poster): 100 bytes (`global.h:1148-1153`).
  Ficam `decorationDolls[40]`, `decorationCushions[10]` e o quarto (24 bytes).
- Estado das grottos: 75 × 4 bits (1 de "tem Pokémon" + 3 do slot) ≈ 38 bytes, mais 1 var de contador de passos.
- Saldo: cerca de 3,26 KB livres no `SaveBlock1`. Saves existentes deixam de ser compatíveis (permitido pela decisão de
  não congelar o layout).

### Fase 1 — grottos

**Entrada (reaproveitada).** Entrar e sair de um interior não depende de `secretBases[]`: só do ID da entrada e do
`gSaveBlock1Ptr->dynamicWarp`, que é genérico.
- Botão A na entrada: `src/field_control_avatar.c:466-473`. Hoje só abre se `TrySetCurSecretBase()` disser que o ID
  não está em `secretBases[]`; passa a abrir sempre.
- Secret Power pelo menu: `SetUpFieldMove_SecretPower` (`src/fldeff_misc.c:532-569`) recusa se o jogador já tem base
  (`:536`); esse bloqueio sai.
- Script: `SecretBase_EventScript_CheckEntrance` e os blocos Cave/Tree/Shrub (`data/scripts/secret_base.inc:27-130`)
  ficam, sem o desvio `AlreadyHasSecretBase` (`:187-216`). `InitSecretBase` (`:132-144`) fica reduzido a fechar a
  mensagem, tocar `SE_EXIT` e entrar.
- Animações `FldEff_SecretPower*` e `ToggleSecretBaseEntranceMetatile` (`secret_base.c:320-350`) ficam como estão.
- Warp de entrada: `EnterSecretBase`/`Task_EnterSecretBase`/`SetSecretBaseWarpDestination` (`secret_base.c:411-450`),
  sem as linhas de `numTimesEntered` (`:430-432`). Saída pelo warp `MAP_DYNAMIC` de sempre.
- `SetOccupiedSecretBaseEntranceMetatiles` (`secret_base.c:380-409`, chamada em `fieldmap.c:138,146`) sai: com Secret
  Power toda vez, nenhuma entrada fica aberta.
- O ID da entrada hoje vive só em EWRAM (`sCurSecretBaseId`, `secret_base.c:77`). Ele passa a ser gravado numa var
  persistente (proposta: reaproveitar `VAR_CURRENT_SECRET_BASE` 0x4054), senão salvar e recarregar dentro da grotto
  perde qual grotto é. Os IDs são esparsos (1..233), então precisa de uma tabela ID → índice 0..74.

**Interior.** Os 24 mapas compartilham os scripts de `data/scripts/shared_secret_base.inc` (`"shared_scripts_map":
"SecretBase"`), que serão reescritos para a grotto.
- Cada mapa já tem um objeto com sprite dinâmico (`OBJ_EVENT_GFX_VAR_F`, flag `FLAG_HIDE_SECRET_BASE_TRAINER`, script
  do treinador de record mixing). Ele vira o Pokémon: no `ON_TRANSITION`, um special põe
  `VAR_OBJ_GFX_ID_F = espécie | OBJ_EVENT_MON` e liga/desliga a flag conforme a grotto esteja cheia. Precedente:
  `data/maps/SouthernIsland_Interior/scripts.inc:16-29`.
- Os objetos 2-15 (slots de decoração) e o PC saem dos 24 `map.json`.
- O jogador chega no tile da seta de saída; o `walk_up` ×2 do primeiro acesso pode continuar.
- Nome no popup: hoje `GetMapName` (`region_map.c:1896-1898`) monta "<dono>'s BASE" a partir de `secretBases[]`. Esse
  ramo sai e o nome vem da tabela de map sections.

**Encontro.** Precedente completo em `data/maps/AquaHideout_B1F/scripts.inc:6-52`.
- Criar o Pokémon com um special novo copiando `CreateDexNavWildMon` (`src/dexnav.c:1180-1199`): `CreateWildMon` +
  `MON_DATA_ABILITY_NUM = 2`. Synchronize/Cute Charm valem; shiny pelas rolagens normais
  (`ComputePlayerShinyOdds`, `pokemon.c:871`). Espécie sem HA cai na habilidade normal, sem assert.
- `dowildbattle` e depois `GetBattleOutcome`. Qualquer resultado esvazia a grotto. Exceção: no whiteout o script não
  volta (`battle_setup.c:724-729`) — ver Pendências.

**Tabelas.** Campo novo `grotto_mons` no `src/data/wild_encounters.json`, com pesos 60/30/5/4/1, nas 13 rotas.
- O gerador (`tools/wild_encounters/wild_encounters_to_header.py`) é genérico: gera as tabelas e os macros
  `ENCOUNTER_CHANCE_GROTTO_MONS_*` sem mudança. Só falta um membro `grottoMonsInfo` em `WildEncounterTypes`
  (`include/wild_encounter.h:31-38`), como o tutorial `docs/tutorials/how_to_time_of_day_encounters.md:107-121` mostra.
- O Porymap lê os `fields` do json, então as tabelas ficam editáveis lá.
- A tabela é lida pela rota da entrada (não pelo mapa atual, que é o interior).
- A substituição por grotto fica numa tabela C pequena, no estilo de `src/mass_outbreak.c:11-40`.
- Rolagens com `RandomWeighted` e `RandomPercentage` (`include/random.h`), com tags novas `RNG_GROTTO_*`.

**Regeneração.**
- Diária: chamada nova em `DoDailyEvents` (`src/clock.c:47-66`). Ela só roda com o relógio acertado, então o
  enchimento inicial vai em `NewGameInitData` (`src/new_game.c:189`, no lugar de `ClearSecretBases()`).
- Passos: função nova ao lado de `UpdateFriendshipStepCounter` em `TryStartStepCountScript`
  (`field_control_avatar.c:755-759`), contador módulo 256 numa var livre (22 `VAR_UNUSED_*`, ex.: 0x40F7).
- Estado: campo novo no `SaveBlock1`, no lugar de `secretBases`. Daily flags não servem (só 64, e o enchimento precisa
  sortear o slot).

### Fase 2 — remoção da secret base

- **Some inteiro:** `src/secret_base.c` (2076 linhas) exceto o que a fase 1 reaproveita; `include/secret_base.h`;
  `data/scripts/secret_base.inc` exceto a entrada; `data/text/secret_base_trainers.inc`; os programas de TV Secret Base
  Visit e Secret Base Secrets (`src/tv.c` e `data/text/tv.inc`, ~57 textos); os helpers de batalha em `pokemon.c:601-616`
  e `:3114-3156`; `PopSecretBaseBalloon` e `ShatterSecretBaseBreakableDoor` (`fldeff_misc.c:835-935`); 
  `OverrideSecretBaseDecorationSpriteScript` (`event_object_movement.c:3785-3800`); strings do registro
  (`strings.c:352-356`).
- **Edições pequenas (~45 pontos em ~25 arquivos):**
  - Batalha (~18): `battle.h:313`, `battle_util2.c`, `battle_message.c`, `battle_controller_opponent.c`,
    `battle_script_commands.c`, `battle_util.c`, `battle_ai_*.c`, `battle_setup.c`, `battle_special.c`, `data.h:251`,
    `data/battle_scripts_1.s:2918`.
  - Record mixing (8): `src/record_mixing.c`.
  - TV (6 cases do switch).
  - Campo: `overworld.c:950,987,2102,2355`, `fieldmap.c`, `field_tasks.c:34,68`, `field_control_avatar.c:298-301,608-634`,
    `fldeff_misc.c:1106-1169`, `item.c:387-391`, `region_map.c`, `new_game.c`.
  - Scripts: `data/specials.inc`, `data/event_scripts.s`, `src/data/script_menu.h` (menus do PC da base).
  - NPC `data/maps/MossdeepCity_House4/scripts.inc:7-28` (pergunta se você tem base e onde): precisa de outro diálogo.
- **Constantes:** IDs de enum que outros números seguem (`TVSHOW_*`, `STEP_CB_SECRET_BASE`, `SPECIAL_BATTLE_*`,
  `GAME_STAT_MOVED_SECRET_BASE`) ficam como slot vazio, sem renumerar.
- **Ficam livres:** vars 0x4026, 0x4089, 0x4097, 0x40EC-0x40F0; flags 0xAE-0xBB (decoração 1-14 só se o quarto não
  usar), 0x10C, `FLAG_DAILY_SECRET_BASE`.

### Fase 3 — decorações só no quarto

- Saem os 6 arrays de inventário (`global.h:1148-1153`) e as linhas `SET_DECOR_INV` correspondentes
  (`src/decoration_inventory.c:8-22`).
- O menu de categorias assume 8 categorias (`decoration.c:788,796,864,872`), e `DECOR_NONE` está na categoria DESK
  (`src/data/decoration/header.h:3-16`).
- Saem os ramos da base em `decoration.c` (`:110`, `:598-602`, `:659-667`, `:759-763`, `:1124-1212`, `:1700`, `:2317`) e,
  opcionalmente, o código de colocação de móveis que não são sprite (só servia para a base).
- Os IDs de decoração (`include/constants/decorations.h`) não são renumerados.

### Fase 4 — save

- Remover `secretBases`, `struct SecretBase`/`SecretBaseParty` e `SECRET_BASES_COUNT`. O `STATIC_ASSERT` de tamanho
  (`src/save.c:82`) continua valendo. Medir os offsets com sonda de `offsetof` (os comentários de `global.h` mentem).

Detalhado em 2026-11-17, depois da fase 3. Aprovado pelo usuário em 2026-11-18, inclusive mover `hiddenGrottoStates`:

- **O que sai do `SaveBlock1`** (`include/global.h`):
  - `secretBases[SECRET_BASES_COUNT]` (`:1146`), 20 × 160 = 3.200 bytes;
  - os 6 inventários sem uso desde a fase 3, `decorationDesks` a `decorationPosters` (`:1149-1154`), 100 bytes;
  - as definições `struct SecretBaseParty` e `struct SecretBase` (`:632-659`).
- **Constantes** (`include/constants/global.h:97,103`): saem `SECRET_BASES_COUNT` e `DECOR_MAX_SECRET_BASE`. Nenhum
  outro arquivo as usa (conferido por grep em `src`, `include`, `test`, `tools` e `data`).
- **TV** (`include/global.tv.h:350-364, 447-460`): saem os membros `secretBaseVisit` e `secretBaseSecrets` da union
  `TVShow`. Nenhum código os lê desde a fase 2. A union continua com 0x24 bytes (o membro `common` fixa o tamanho), mas
  o alinhamento pode cair de 4 para 2, porque o `u32 flags` do `secretBaseSecrets` é o único campo de 4 bytes. As
  constantes `TVSHOW_SECRET_BASE_VISIT` e `TVSHOW_SECRET_BASE_SECRETS` ficam: são números de tipo de programa, e
  renumerar mexeria nas faixas que o `tv.c` usa.
- **`hiddenGrottoStates`:** proposta de mover para onde estava `secretBases` (depois de `berryTrees`) e devolver o
  `filler1` ao tamanho original `0x2C`. O recorte do `filler1` só existia para não deslocar offsets, e eles vão
  deslocar de qualquer jeito. De quebra, o bloco do `filler1` volta a ser igual ao do upstream, o que evita conflito
  nos merges.
- **Teste** `test/save.c`: o `T_SAVEBLOCK1_SIZE` (15092) muda. Em vez de sonda de `offsetof`, o próprio `make check`
  mostra o número novo quando o teste falha; o valor esperado é cerca de 3.300 bytes a menos (~11.790), com uns bytes
  de diferença por alinhamento. Se o número fugir muito disso, paro e olho antes de abençoar.
- **Comentários de offset** em `global.h`: as linhas removidas levam os seus; os outros já estão defasados (ver
  memória do save) e ficam como estão.

Espaço: o `SaveBlock1` ocupa 4 setores de 3.968 bytes (15.872). Hoje sobram cerca de 780 bytes; depois da fase 4,
cerca de 4.080.

O que é compartilhado e pode quebrar:

- **Saves existentes ficam inválidos:** tudo depois de `berryTrees` desloca (vars e flags vêm antes e não mudam, mas
  TV, correio, creche, dex etc. vêm depois). Precisa de jogo novo. Segue a decisão em vigor de abençoar o tamanho
  conforme o save muda, enquanto não houver save de jogador para preservar.
- **Record mixing** entre cópias deste ROM: os programas de TV trocados usam a mesma union dos dois lados, continua
  consistente. Com os jogos originais já tinha deixado de funcionar na fase 2.
- **`FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1`:** `hiddenGrottoStates` fica fora do `#if`, então ligar a flag continua
  funcionando.

O que não será tocado: `playerRoomDecorations`/`Positions`, `decorationDolls`, `decorationCushions`,
`DECOR_MAX_PLAYERS_HOUSE`, `include/constants/secret_bases.h`, os mapas, os tipos de batalha de secret base e o resto do
save.

### Fase 5 — o Trader só oferece bonecos e almofadas

Feito em 2026-11-18, só leitura e grep, sem compilar. Aprovado em 2026-11-18. (Substitui a proposta anterior desta fase,
que removia o Trader; ver Decisões.)

- **O que o jogador dá** ao Trader só pode ser decoração que ele tem; desde a fase 3, só bonecos e almofadas. Nada a
  mudar.
- **O que o Trader oferece:** 4 decorações gravadas em `oldMan.trader.decorations`. Começam com os padrões de
  `sDefaultTraderDecorations` (`src/trader.c:26-32`): DUSKULL_DOLL, BALL_CUSHION, TIRE (ornamento) e PRETTY_FLOWERS
  (planta). Depois de cada troca, o slot escolhido passa a ter a decoração que o jogador deu, ou seja, boneco ou
  almofada. Só os 2 padrões de categoria removida são problema: hoje aparecem na lista e terminam em "sem espaço".
- **Mudança proposta:** TIRE → `DECOR_LOTAD_DOLL` e PRETTY_FLOWERS → `DECOR_SEEDOT_DOLL`. Esses 2 bonecos (e os 3 dos
  Regis) não são obtidos em nenhum outro lugar do jogo; o Trader vira a única fonte deles. Uma linha cada.
- **Alcance:** os padrões são gravados no jogo novo (`TraderSetup`, chamado por `SetMauvilleOldMan`). Saves existentes
  com o Trader continuam oferecendo TIRE e PRETTY_FLOWERS; pela decisão de jogo novo da fase 4, não há save a preservar.
- **Record mixing** com outra cópia deste ROM só traz Trader com bonecos e almofadas, ou com os padrões novos.
- **O que não será tocado:** o resto do Trader (scripts, textos, specials, o cheque de "sem espaço"), as outras versões
  do velho de Mauville e o sorteio entre elas.

### Fase 6 — menu de decoração só com DOLL e CUSHION

Feito em 2026-11-19, só leitura e grep, sem compilar. Aprovado em 2026-11-19 com a opção A.

**Onde o menu aparece:** o mesmo menu de categorias serve o PC do quarto (DECORATE e TOSS) e a troca com o Trader
(`ShowDecorationCategoriesWindow`). A mudança vale para os dois. O PUT AWAY não passa por ele.

**O que muda, só em `src/decoration.c`:**

- Tabela nova com as categorias que aparecem, `{ DECORCAT_DOLL, DECORCAT_CUSHION }`. A posição no menu passa a ser o
  índice nessa tabela, não mais o número da categoria; o CANCEL (EXIT no Trader) fica logo depois dela.
- `PrintDecorationCategoryMenuItems` (`:730-748`): percorre a tabela. Sai a cor de desabilitado: as 2 categorias que
  sobram sempre podem ser postas no quarto.
- `HandleDecorationCategoriesMenuInput` (`:785-805`): o CANCEL deixa de ser o índice `DECORCAT_COUNT`; a escolha vira a
  categoria da tabela.
- Cursor: `InitDecorationCategoriesWindow` e `ReinitDecorationCategoriesWindow` (`:714-728`) passam a posição na
  tabela. A categoria inicial vira DOLL em vez de DESK (`:111`, `:657`, `:689`, `:856`).
- **Tamanho da janela:** a janela das categorias (13×18, 9 linhas) é a mesma que depois mostra a lista de itens da
  categoria. Duas opções:
  - **A, só a lista:** a janela fica do tamanho atual, com DOLL, CUSHION e CANCEL no topo e o resto vazio. Menos código.
  - **B, janela baixa (recomendada):** as categorias abrem numa janela de 3 linhas. Ao escolher a categoria, ela é
    trocada pela janela alta da lista (o código já tem `Task_ShowDecorationItemsWindow`, que faz isso); ao voltar da
    lista, a alta é trocada pela baixa. Umas 10 linhas a mais que a A.

**O que é compartilhado e pode quebrar:**

- **Trader:** o menu dele também fica só com DOLL e CUSHION. Ele só aceita o que o jogador tem, e desde a fase 3 isso já
  é boneco ou almofada; o texto "sem espaço" do Trader continua usando o nome da categoria
  (`CopyDecorationCategoryName`), por isso `sDecorationCategoryNames` e os textos DESK, CHAIR etc. ficam.
- **Lista de itens, colocar e jogar fora:** não mudam. Os cheques de "não pode pôr no quarto" (`:896`, `:1200`) ficam
  sem caminho até eles, mas continuam como guarda; não mexo.

**O que não será tocado:** os 6 inventários de tamanho 0 (`decoration_inventory.c`), as constantes `DECORCAT_*`, o
`header.h` das decorações, as lojas e os prêmios (ver Pendências), o PUT AWAY.

**Fontes dessas categorias hoje:** nenhuma entrega de fato. A loja deixa escolher, mas como o inventário da categoria
tem tamanho 0, `DecorationAdd` falha e ela mostra "a lista de X está cheia" sem cobrar (`src/shop.c:1163-1173`). Os
prêmios por script usam a mesma checagem de espaço. Ou seja, depois da fase 6 o jogador não vê essas categorias em lugar
nenhum, mas ainda vê os itens à venda nas lojas, e é isso que fica para a revisão.

### Fase 7 — vendedor de Slateport vende berries

Feito em 2026-11-26, só leitura e grep, sem compilar. Aprovado em 2026-11-26 com mudanças do usuário: preço 500, sem a
trava do Secret Power e fala mais curta para a menina (ver Decisões). As propostas de texto abaixo ficaram superadas.

**Como é hoje:** no mercado de Slateport, o vendedor `SlateportCity_EventScript_DecorClerk`
(`data/maps/SlateportCity/scripts.inc:497-523`) só vende depois do Secret Power (`FLAG_RECEIVED_SECRET_POWER`). Antes
disso ele diz `gText_ComeBackWithSecretPower` (`data/event_scripts.s:1456`), que só ele usa. Vende 6 tijolos/balões e 8
tapetes de nota, e a compra hoje falha com "a lista está cheia".

**O que muda:**

- `pokemartdecoration` → `pokemart`, com a lista `ITEM_KEE_BERRY`, `ITEM_MARANGA_BERRY`, `ITEM_ENIGMA_BERRY`,
  `ITEM_JABOCA_BERRY`, `ITEM_ROWAP_BERRY`. É o mesmo formato da loja de berries da Pretty Petal na `master`.
- A trava do Secret Power continua.
- Nomes: `SlateportCity_EventScript_DecorClerk` → `SlateportCity_EventScript_BerryClerk` e `SlateportCity_PokemartDecor`
  → `SlateportCity_Pokemart_Berries`, com o `"script"` do objeto em `data/maps/SlateportCity/map.json:303`.
- **Enigma:** `ITEM_ENIGMA_BERRY` tem `HOLD_EFFECT_ENIGMA_BERRY` (cura 25% do HP máximo,
  `battle_hold_effects.c:357`). A `ITEM_ENIGMA_BERRY_E_READER` não tem efeito de batalha segurada; é a berry
  configurável do e-Reader.
- **Preços:** hoje as 5 custam 20 (`I_BERRY_PRICE` é GEN_7). Na `master`, as 10 berries da Pretty Petal ganharam preço
  fixo em `src/data/items.h` (de Oran 100 a Lum 2000). As 5 daqui são outras entradas do mesmo arquivo, então não devem
  conflitar no merge. Falta o usuário decidir os preços.

**Textos:**

1. `gText_ComeBackWithSecretPower` não fala de secret base: fala de um grupo que gosta do Secret Power e vende "good
   stuff in secrecy". Proposta mínima: trocar só o fim, "sell you good stuff in secrecy" → "sell you rare BERRIES in
   secrecy".
2. A menina de Slateport (`SlateportCity_EventScript_GirlSecretBase`, `:201-204`, texto
   `SlateportCity_Text_BuyBricksSoDecorWontGetDirty`, `:1008`), depois do Secret Power, fala de comprar BRICKS para os
   bonecos não sujarem. Precisa de fala nova. Proposta, com os rótulos renomeados para `..._GirlSecretBerries` e
   `SlateportCity_Text_ManSellsRareBerries`:
   "There's a man at the market who sells\nrare BERRIES.\pBut he only sells them to people who\nknow the TM SECRET
   POWER.\pI wonder where he finds them…"

**O que não muda:** o vendedor de bonecos ao lado (Azurill, Marill, Skitty), o vendedor de TMs que aparece com o Secret
Power (`FLAG_HIDE_SLATEPORT_CITY_TM_SALESMAN`), as outras falas da menina.

### Fase 8 — Glass Workshop: preços / 5 e orbs no lugar das decorações

Feito em 2026-11-27, só leitura e grep, sem compilar. Aprovado em 2026-11-27 com os orbs a 500 (ver Decisões).

**Como é hoje:** `data/maps/Route113_GlassWorkshop/scripts.inc` troca cinza da SOOT SACK (1 por passo em grama com cinza,
teto 9999, `src/field_tasks.c:775-790`) por 5 flautas (itens) e 2 decorações. A cinza é descontada antes da entrega; as
decorações vão por `givedecoration`, que hoje falha sempre (CHAIR e DESK têm 0 espaços desde a fase 3), então o
vidreiro guarda a peça (estado 15/16 em `VAR_GLASS_WORKSHOP_STATE`) e nunca consegue entregar.

**O que muda:**

| Opção | Hoje | Depois |
|---|---|---|
| 0 | BLUE FLUTE 250 | BLUE FLUTE 50 |
| 1 | YELLOW FLUTE 500 | YELLOW FLUTE 100 |
| 2 | RED FLUTE 500 | RED FLUTE 100 |
| 3 | WHITE FLUTE 1000 | WHITE FLUTE 200 |
| 4 | BLACK FLUTE 1000 | BLACK FLUTE 200 |
| 5 | PRETTY CHAIR 6000 | TOXIC ORB 500 |
| 6 | PRETTY DESK 8000 | FLAME ORB 500 |

A ordem segue a do pedido (TOXIC no lugar da CHAIR, FLAME no da DESK). A proposta era cada orb herdar o preço / 5 da
peça que substitui (1200 e 1600); o usuário fixou 500 para os dois.

- `scripts.inc:5-12`: os `.set` dos preços. `PRETTY_CHAIR_PRICE`/`PRETTY_DESK_PRICE` → `TOXIC_ORB_PRICE`/`FLAME_ORB_PRICE`.
  `LOWEST_ASH_PRICE` continua sendo o da BLUE FLUTE (passa a 50).
- `scripts.inc:133-157`: `..._EventScript_PrettyChair`/`PrettyDesk` → `..._ToxicOrb`/`FlameOrb`, com `VAR_0x8009` = 0,
  `ITEM_TOXIC_ORB`/`ITEM_FLAME_ORB` e `bufferitemname` (mesmo formato das flautas). Os `case 5`/`case 6` do menu e do
  `GiveItemAfterNoRoom` apontam para os nomes novos; os estados 15 e 16 continuam os mesmos.
- `scripts.inc:268-281`: `..._GivePrettyChair`/`GivePrettyDesk` → `..._GiveToxicOrb`/`GiveFlameOrb`, como as flautas.
- Ramo de decoração sem uso, sai: `..._EventScript_GiveGlassDecor`, `..._EventScript_NoRoomForDecor`,
  `..._Text_NoRoomInPC` e as duas linhas `call_if_eq VAR_0x8009, 1, ...GiveGlassDecor`. Com isso `VAR_0x8009` fica
  sempre 0; proposta: tirar também os `setvar VAR_0x8009` e trocar os `call_if_eq VAR_0x8009, 0, ...GiveGlassFlute` por
  `call` direto. `Common_EventScript_NoRoomForDecor` fica (é de uso comum).
- `src/field_specials.c:2497-2498`: os textos do menu, "PRETTY CHAIR"/"PRETTY DESK" → "TOXIC ORB"/"FLAME ORB". Cabem na
  largura 9 do menu (`:2349`), já que "YELLOW FLUTE" é maior.

**Saves existentes:** quem está com o estado 15 ou 16 (peça presa) recebe o orb na próxima conversa. A cinza já gasta
(6000 ou 8000) não volta; isso só existe em save de teste.

**Fontes:** nenhum mapa dá TOXIC ORB ou FLAME ORB hoje (grep em `data/`); a Glass Workshop vira a única fonte.

**Textos:** nenhum muda. As falas usam `{STR_VAR_1}` para o nome do item ("A TOXIC ORB, huff-puff?") e a da cinza
insuficiente cita a BLUE FLUTE, que continua a mais barata. A placa diz "Turning Volcanic Ash into Glass Items"; os orbs
não são de vidro no original, mas fica como está a menos que o usuário queira mudar.

**O que não muda:** a SOOT SACK e a contagem de cinza, os estados 1, 2 e 10-14, as falas, o ajudante (NinjaBoy).

### Fase 9 — curador do museu dá o SHINY CHARM

Feito em 2026-11-27, só leitura e grep, sem compilar. Aprovado em 2026-11-27 sem mudanças.

**Como é hoje:** depois que o jogador aceita ver a ala do 2º andar (o curador do 1º andar some,
`FLAG_HIDE_LILYCOVE_MUSEUM_CURATOR`), cada vitória em concurso rank Master com 1º lugar e 800+ pontos
(`ShouldReadyContestArtist`, `src/contest_util.c:2255-2267`) faz o artista aparecer no saguão e, se o jogador aceitar, o
quadro vai para o museu (um por categoria). Com os 5 quadros, o curador do 2º andar
(`data/maps/LilycoveCity_LilycoveMuseum_2F/scripts.inc:96-142`) agradece e faz `givedecoration DECOR_GLASS_ORNAMENT`.
Como ORNAMENT tem 0 espaços desde a fase 3, a entrega falha sempre: ele diz "I will keep this for you until we meet
again", a `FLAG_RECEIVED_GLASS_ORNAMENT` (0xEC) nunca é marcada e a cena se repete a cada conversa.

**O que muda:**

- `scripts.inc:122-135`: `..._EventScript_GiveGlassOrnament` → `..._EventScript_GiveShinyCharm`, com
  `giveitem ITEM_SHINY_CHARM` no lugar do `givedecoration`. Se a bolsa estiver cheia (o SHINY CHARM vai para KEY ITEMS),
  `..._EventScript_NoRoomForGlassOrnament` → `..._EventScript_NoRoomForShinyCharm`, com `Common_EventScript_BagIsFull`
  no lugar de `Common_EventScript_NoRoomForDecor`; a fala "I will keep this for you until we meet again" continua e
  serve igual.
- `..._EventScript_ReceivedGlassOrnament` → `..._EventScript_ReceivedShinyCharm` (a fala "so good to see you" não muda).
- Flag: renomear `FLAG_RECEIVED_GLASS_ORNAMENT` → `FLAG_RECEIVED_SHINY_CHARM`, mesmo valor 0xEC, em
  `include/constants/flags.h:270` e `include/constants/flags_frlg.h:1666` (lá vale 0, é só o nome). Só o script do
  museu usa a flag.
- Textos: nenhum muda. "This is merely a token of my gratitude." serve para qualquer item, e o `giveitem` já mostra
  "Obtained the SHINY CHARM" com a fanfarra.

**Efeito do SHINY CHARM:** basta estar na bolsa. `ComputePlayerShinyOdds` (`src/pokemon.c:852-885`) dá
`I_SHINY_CHARM_ADDITIONAL_ROLLS` = 2 sorteios extras a todo Pokémon cujo OT é o jogador (selvagens, grottos, ovos,
presentes) e aos Pokémon que aparecem no overworld (`src/wild_encounter_ow.c:860`). A chance base é 8/65536 (1/8192);
com o charm, cerca de 1/2731.

**Saves existentes:** a flag 0xEC só estaria marcada num save que recebeu o GLASS ORNAMENT antes da fase 3; esse save
não ganharia o SHINY CHARM. Nos demais, quem já tem os 5 quadros recebe o charm na próxima conversa.

**O que não muda:** os concursos, o artista, os quadros, a estrela do Trainer Card, os visitantes do museu, as falas.

### Fase 10 — encontros das grottos por tipo de entrada

Feito em 2026-11-27, só leitura e grep, sem compilar. Aprovado em 2026-11-27 sem mudanças.

**Como é hoje:** um campo `grotto_mons` em `src/data/wild_encounters.json` (5 slots, 32/32/16/16/4), uma tabela por rota.
Toda grotto da rota sorteia dessa tabela, seja qual for a entrada. O gerador
(`tools/wild_encounters/wild_encounters_to_header.py`) cria, para cada `type` em `fields`, o membro `<tipo>Info`, as
constantes `ENCOUNTER_CHANCE_<TIPO>_SLOT_n` e `NUM_<TIPO>_ENCOUNTER_SLOTS`; só a struct `WildEncounterTypes`
(`include/wild_encounter.h:32-40`) é escrita à mão. `grottoMonsInfo` só é usado em `src/wild_encounter.c` e
`src/hidden_grotto.c` (DexNav, área da Pokédex e Match Call não leem).

**Tipo de cada grotto:** sai do id da secret base da entrada (`sHiddenGrottoSecretBaseIds`): `id / 10` de 0 a 15 é
caverna (vermelha, marrom, azul, amarela), 16 a 19 é árvore, 20 a 23 é arbusto (`include/constants/secret_bases.h`).

**Tipos por rota** (contados nos `map.json`):

| Rota | Caverna | Árvore | Arbusto |
|---|---|---|---|
| 110 | | 2 | |
| 111 | 6 | 2 | |
| 113 | 1 | | |
| 114 | 5 | 2 | |
| 115 | 9 | 2 | |
| 116 | 4 | | |
| 118 | 3 | 2 | |
| 119 | 3 | 2 | 8 |
| 120 | 3 | | 5 |
| 121 | 2 | 2 | |
| 123 | 3 | | |
| 125 | 4 | | |
| 127 | 5 | | |

**O que muda:**

- `src/data/wild_encounters.json`: o campo `grotto_mons` sai e entram `grotto_cave_mons`, `grotto_tree_mons` e
  `grotto_shrub_mons`, cada um com `encounter_rates` `[55, 35, 10]`. Em cada uma das 13 rotas, o bloco `grotto_mons`
  vira um bloco por tipo que a rota tem (tabela acima), todos com os 3 primeiros slots de hoje (espécie e níveis) e
  `encounter_rate` 0 como hoje. Edição por texto, sem reformatar o resto do arquivo.
- `include/wild_encounter.h`: na struct, `grottoMonsInfo` → `grottoCaveMonsInfo`, `grottoTreeMonsInfo`,
  `grottoShrubMonsInfo` (os nomes que o gerador produz). `GetGrottoMonsInfo` e `ChooseWildMonIndex_Grotto` passam a
  receber o tipo.
- `include/hidden_grotto.h`: enum novo `GROTTO_TYPE_CAVE`, `GROTTO_TYPE_TREE`, `GROTTO_TYPE_SHRUB`.
- `src/wild_encounter.c:321-343`: o sorteio usa os pesos do tipo (`ENCOUNTER_CHANCE_GROTTO_<TIPO>_MONS_SLOT_n`) e a busca
  devolve o membro do tipo. `STATIC_ASSERT` de 3 slots para cada um dos três campos.
- `src/hidden_grotto.c`: função nova que dá o tipo de uma grotto pelo id da entrada; `RefillHiddenGrotto` e
  `GetHiddenGrottoWildMon` passam o tipo. Comentários do topo (`:27-30`) atualizados. O `STATIC_ASSERT` do slot em 3 bits
  continua valendo.

**Espécies que saem por enquanto** (slots 4 e 5 de hoje, que não entram nas tabelas novas): Route 110 CHATOT; 111
GIBLE; 113 SKARMORY; 114 SLOWPOKE de Galar; 115 TANGELA; 116 SMOOCHUM e KLINK; 118 DURANT; 119 SINISTEA;
120 ABSOL e KECLEON; 121 TINKATUFF; 123 ABOMASNOW e SNORLAX; 125 e 127 PELIPPER. O 3º slot de hoje vira o raro (10%).
Com os 3 primeiros slots, a Route 120 fica com só 2 espécies (TRUMBEAK nos slots 1 e 2) e as rotas 125 e 127 também
(TENTACOOL, WINGULL, WINGULL); essas duas têm hoje a mesma tabela, com cara de provisória.

**Save:** não muda. Uma grotto que estiver cheia com o slot 3 ou 4 (de antes da fase) aparece vazia até o próximo
enchimento (por passos ou pelo dia), porque o slot passa do tamanho da tabela; não trava nada.

**Armadilha:** uma grotto cujo tipo não tem tabela na rota fica sempre vazia, sem erro no build. Conferir por script, antes
do commit, que toda rota tem tabela para cada tipo de entrada que possui.

**O que não muda:** o enchimento (diário e 5% a cada 256 passos), hidden ability, shiny, esvaziar ao fugir, as entradas,
os mapas interiores, os outros tipos de encontro.

### O que é compartilhado e pode quebrar

- **Quarto do jogador:** usa funções e scripts com nome de secret base que **não podem ser apagados**:
  `InitSecretBaseDecorationSprites` (ramo `!CurMapIsSecretBase()`, `secret_base.c:563-568`),
  `HideSecretBaseDecorationSprites` (`:634-651`), `SecretBase_EventScript_SetDecorationFlags`/`InitDecorations`/
  `SetDecoration`/`PutAwayDecoration` (`secret_base.inc:233-282`), `VAR_SECRET_BASE_INITIALIZED`, os specials
  `specials.inc:38,39,43` e as flags `FLAG_DECORATION_*`. Chamados de `LittlerootTown_BrendansHouse_2F` (editar o
  `scripts.pory`) e `LittlerootTown_MaysHouse_2F`. Serão movidos para arquivos de decoração.
- **TM do Secret Power:** `data/scripts/secret_base.inc:663` inclui `data/scripts/secret_power_tm.inc` (NPC do Route 111).
  Apagar o arquivo sem mover o include quebra a obtenção do golpe.
- **Easy Chat:** `EC_WORD_SECRET_BASE` fica (tabelas sensíveis a índice, usada no Battle Tent e no bardo).
- **`MAP_TYPE_SECRET_BASE` e `MAPSEC_SECRET_BASE`** ficam: dão ambiente de batalha "building" (`battle_setup.c:791`),
  cursor do mapa regional pelo `dynamicWarp` (`region_map.c:1275-1283`), transições de flash e o programa de TV do rival
  (`tv.c:5295`).
- **Record mixing com Ruby/Sapphire/Emerald originais** deixa de funcionar (o pacote muda de formato). Entre cópias deste
  ROM continua consistente.
- **`gDecorations`** é exportado no header da ROM (`rom_header_gf.c:33,112`); manter a numeração evita surpresas.

### O que não será tocado

- Posição das 75 entradas, os bg events, `include/constants/secret_bases.h` e o suporte em `tools/mapjson`.
- Layouts e tilesets dos 24 interiores e o tileset de secret base (os interiores usam).
- Conteúdo das lojas e prêmios de decoração (só listados abaixo).
- DexNav, Easy Chat, o restante do save.

### Fontes de decoração (para o usuário trocar)

Decoração que continua útil (boneco ou almofada) não precisa mudar. As que viram inúteis:

| Onde | O quê | Categoria |
|---|---|---|
| `LilycoveCity_DepartmentStore_5F/scripts.inc:72-87` | 9 pôsteres (balconista do meio à direita) | Poster |
| `LilycoveCity_DepartmentStore_5F/scripts.inc:95-111` | 10 tapetes (balconista da direita) | Mat |
| `LilycoveCity_DepartmentStoreRooftop/scripts.inc:31-42` | 12 ornamentos da liquidação (os 2 bonecos `:43-44` ficam) | Ornament |
| `FortreeCity_DecorationShop/scripts.inc:24-31, 46-53` | loja inteira: 8 mesas e 8 cadeiras | Desk, Chair |
| ~~`SlateportCity/scripts.inc:509-522`~~ | ~~6 tijolos/balões e 8 tapetes de nota~~ — fase 7: vende berries | Ornament, Mat |
| ~~`Route104_PrettyPetalFlowerShop/scripts.inc:54-59`~~ | ~~6 plantas~~ — resolvido na `master` pelo usuário (`3713cd0829`, a loja virou loja de berries; anotado em 2026-11-26) | Plant |
| ~~`BattleFrontier_ExchangeServiceCorner/scripts.inc:110`~~ | ~~KISS_POSTER (o resto da loja é boneco/almofada)~~ — fora deste plano: Battle Frontier é pós-jogo, fica para depois | Poster |
| ~~`BattleFrontier_ScottsHouse/scripts.inc:99, 129`~~ | ~~escudos de prata e ouro (sequências de 50 e 100 vitórias)~~ — fora deste plano: Battle Frontier é pós-jogo, fica para depois | Ornament |
| ~~`LilycoveCity_LilycoveMuseum_2F/scripts.inc:125`~~ | ~~GLASS_ORNAMENT~~ — fase 9: SHINY CHARM | Ornament |
| ~~`Route113_GlassWorkshop/scripts.inc:133-157, 206, 268-281`~~ | ~~PRETTY_CHAIR e PRETTY_DESK (troca de cinzas)~~ — fase 8: TOXIC ORB e FLAME ORB | Chair, Desk |
| ~~`Route110_TrickHouseEnd/scripts.inc:172-176` e `Route110_TrickHouseEntrance/scripts.inc:422-426`~~ | ~~RED_TENT / BLUE_TENT~~ — fora deste plano: o usuário vai refazer todas as recompensas da Trick House depois | Ornament |
| `data/scripts/mauville_man.inc:148-215` + `src/trader.c:26-32` | Trader de Mauville: troca qualquer decoração; padrões incluem TIRE e PRETTY_FLOWERS | vários |

Menus que acompanham esses prêmios: `field_specials.c:2495-2543`, `src/data/battle_frontier/battle_frontier_exchange_corner.h`,
`MULTI_TENT` em `src/data/script_menu.h:473-476`. Texto que só menciona decoração: placa de dicas em
`Route119/scripts.inc:465-466,603-605`, NPC da loja de Fortree.

## Pontos de código

### Fase 1 (escrita em 2026-11-17)

- **Novo:** `src/hidden_grotto.c`, `include/hidden_grotto.h`, `data/scripts/hidden_grotto.inc` (map scripts
  `HiddenGrotto_MapScripts` e o script do Pokémon).
- **Save:** `include/global.h` — `hiddenGrottoStates[38]` recortado do `filler1`; `include/constants/global.h` —
  `HIDDEN_GROTTO_COUNT`, `HIDDEN_GROTTO_STATE_BYTES`.
- **Vars:** `VAR_HIDDEN_GROTTO_ID` (0x40F7), `VAR_HIDDEN_GROTTO_STEP_COUNTER` (0x40F8).
- **Tabelas:** campo `grotto_mons` em `src/data/wild_encounters.json` (13 rotas); membro `grottoMonsInfo` em
  `include/wild_encounter.h`; `ChooseWildMonIndex_Grotto` e `GetGrottoMonsInfo` em `src/wild_encounter.c`.
- **RNG:** `RNG_HIDDEN_GROTTO_SLOT`, `_REFILL`, `_LEVEL` em `include/random.h`.
- **Ganchos:** `DoDailyEvents` (`src/clock.c`), `NewGameInitData` (`src/new_game.c`), `TryStartStepCountScript`
  (`src/field_control_avatar.c`).
- **Entrada:** botão A sempre abre (`field_control_avatar.c`); Secret Power pelo menu sem o bloqueio de "já tem base"
  (`fldeff_misc.c`); `CheckEntrance` sem o desvio de mudança de base e `InitSecretBase` reduzido
  (`data/scripts/secret_base.inc`); `EnterSecretBase` grava a grotto e `Task_EnterSecretBase` não conta mais visitas
  (`secret_base.c`); `InitSecretBaseAppearance` só troca o PC por chão; `SetOccupiedSecretBaseEntranceMetatiles` não é
  mais chamada (`fieldmap.c`).
- **Interiores:** os 24 `map.json` — `shared_scripts_map: HiddenGrotto`, `show_map_name: false`, objeto 1 com
  `HiddenGrotto_EventScript_Pokemon`, objetos de decoração 2-15 removidos.
- **Specials:** `SetupHiddenGrottoInterior`, `CreateHiddenGrottoMon`, `ClearHiddenGrottoMon` no fim de
  `data/specials.inc`.
- **Texto:** NPC do Route 111 (`data/scripts/secret_power_tm.inc`).

Nomes herdados que a fase 2 renomeia: `FLAG_HIDE_SECRET_BASE_TRAINER` (esconde o Pokémon), `VAR_INIT_SECRET_BASE`
(controla os 2 passos de entrada), `SecretBase_EventScript_CheckEntrance` e os blocos Cave/Tree/Shrub.

### Fase 2 (escrita em 2026-11-17)

- **Apagados:** `src/secret_base.c`, `include/secret_base.h`, `data/scripts/secret_base.inc`,
  `data/scripts/shared_secret_base.inc`, `data/text/secret_base_trainers.inc`.
- **Movido para `hidden_grotto.c`** (com nomes novos): tabela de metatiles da entrada, mapa interior por grupo,
  `SetCurrentHiddenGrottoFromPosition`, `GetHiddenGrottoEntranceType` (special), `ToggleHiddenGrottoEntranceMetatile`,
  `EnterHiddenGrotto` (special), `CurMapIsHiddenGrotto`, `InitHiddenGrottoMetatiles`. O ID da entrada não vive mais em
  EWRAM: vai direto para `VAR_HIDDEN_GROTTO_ID` quando o jogador encara a entrada.
- **Scripts da entrada** em `data/scripts/hidden_grotto.inc` como `HiddenGrotto_EventScript_*` e `HiddenGrotto_Text_*`
  (mesmos textos de antes).
- **Quarto:** `InitPlayerRoomDecorationSprites` (special) e `HidePlayerRoomDecorationSprites` em `src/decoration.c`;
  scripts `PlayerRoom_EventScript_*` em `data/scripts/player_room_decoration.inc`; os 2 quartos chamam os nomes novos
  (`BrendansHouse_2F` `.pory` e `.inc`, `MaysHouse_2F`). `DoSecretBaseDecorationMenu` saiu; o cancelar do menu de
  decoração sempre volta ao PC do quarto.
- **`secret_power_tm.inc`** agora é incluído direto em `data/event_scripts.s`.
- **Campo:** `field_control_avatar.c` (PC da base, móveis e pôster de amigo, tapetes de nota e de brilho, porta aberta de
  base), `fldeff_misc.c` (desligar PC, balão, porta quebrável, tapetes, escudo/TV, decoração quebrável),
  `fieldmap.c` (o pulo de decoração quebrável ao restaurar o mapa salvo), `field_tasks.c` (o slot
  `STEP_CB_SECRET_BASE` aponta para o callback vazio), `event_object_movement.c` (script de boneco/almofada de amigo),
  `overworld.c` (popup e saída de base de amigo), `region_map.c` (nome "<dono>'s BASE"), `item.c`, `new_game.c`,
  `field_specials.c` (`GetSecretBaseNearbyMapName`), `strings.c` (textos do registro).
- **Batalha:** saiu `gBattleResources->secretBase` e o que o lia (`battle_util2.c`, `battle_message.c`,
  `battle_controller_opponent.c`, `battle_script_commands.c`, `battle_setup.c`) e o time/foto/classe do dono em
  `pokemon.c`.
- **Record mixing:** `secretBases` saiu dos pacotes RS e Emerald (`record_mixing.c`).
- **TV:** saíram os programas Secret Base Visit e Secret Base Secrets (`tv.c`, 57 textos de `data/text/tv.inc`,
  constantes `SBSECRETS_*` e `SECRET_BASE_USED_*` de `constants/tv.h`).
- **NPC:** `MossdeepCity_House4` fica sempre na fala "faça uma secret base" (TODO no script).
- **Specials:** 31 removidos; `EnterSecretBase` → `EnterHiddenGrotto`, `GetSecretBaseTypeInFrontOfPlayer` →
  `GetHiddenGrottoEntranceType`, `InitSecretBaseDecorationSprites` → `InitPlayerRoomDecorationSprites`.
- **Constantes:** `FLAG_HIDE_HIDDEN_GROTTO_POKEMON` (0xAD), `VAR_HIDDEN_GROTTO_WALKED_IN` (0x4097),
  `VAR_PLAYER_ROOM_DECOR_INITIALIZED` (0x4089), também em `flags_frlg.h` e nos 24 `map.json`. Ficaram livres:
  `FLAG_UNUSED_0x10C`, `FLAG_UNUSED_0x922` (era a daily da base), vars 0x4026, 0x4054, 0x40EC-0x40F0.

Escolhas de implementação da fase 2 (fora do levantamento):

- Batalha mexida o mínimo, por causa dos merges do upstream: `BATTLE_TYPE_SECRET_BASE`, `TRAINER_SECRET_BASE`,
  `SPECIAL_BATTLE_SECRET_BASE` e os testes que os usam continuam no código, só nunca acontecem.
- `secretBaseVisit` e `secretBaseSecrets` continuam na union `TVShow` até a fase 4: o `secretBaseSecrets` é o único
  membro com `u32`, e tirá-lo muda o alinhamento da union e o layout do `SaveBlock1`.
- Ficam sem uso, mas no código: os efeitos de campo `FLDEFF_SAND_PILLAR` e `FLDEFF_PCTURN_ON` (tirar renumeraria a tabela),
  os menus `MULTI_BASE_PC_*`/`MULTI_REGISTER_MENU`, as falas do Giddy e do Storyteller.
- `VAR_SECRET_BASE_INITIALIZED` também foi renomeada (`VAR_PLAYER_ROOM_DECOR_INITIALIZED`), porque só o quarto usa.
- Os ramos de base de `decoration.c` que leem `secretBases[0]` ficam para a fase 3.

### Fase 3 (escrita em 2026-11-17)

- **Inventários** (`src/decoration_inventory.c`): só boneco e almofada apontam para o save; as outras 6 categorias ficam
  com tamanho 0. Comprar, ganhar ou trocar com o Trader uma decoração dessas cai no "sem espaço" que já existe.
- **`src/decoration.c`, ramos de base:** saíram `isPlayerRoom`, `sSecretBaseItemsIndicesBuffer`,
  `IsDecorationIndexInSecretBase` e todo acesso a `secretBases[0]`; o buffer de rearranjo usa `DECOR_MAX_PLAYERS_HOUSE`.
  Nomes `SecretBasePC_*` do menu trocados por nomes neutros.
- **`src/decoration.c`, móveis de metatile** (não cabem no quarto): saíram `ShowDecorationOnMap` (também do header),
  as tabelas de elevação do STAND e do SLIDE, os casos de chão/parede de `CanPlaceDecoration` e seus helpers, o cursor
  de colocação feito de metatiles, `ClearRearrangementNonSprites` e a retirada de móvel com bonecos em cima.

Escolhas de implementação da fase 3 (fora do levantamento):

- Os 6 arrays de inventário continuam no `SaveBlock1` (sem uso) e saem na fase 4, junto com `secretBases`, para que toda
  mudança de layout do save fique num lugar só.
- Fica o código que monta o ícone de um móvel a partir dos metatiles (`AddDecorationIconObjectFromObjectEvent`): as lojas
  e o Trader ainda mostram esses móveis enquanto o usuário não trocar o conteúdo deles.
- O menu de categorias continua com as 8 categorias; as 6 sem espaço aparecem como `0/0` (e desabilitadas ao decorar).

### Fase 4 (escrita em 2026-11-18)

- **`include/global.h`:** saíram `struct SecretBaseParty`, `struct SecretBase`, `secretBases[]` e os 6 inventários
  `decorationDesks` a `decorationPosters`. `hiddenGrottoStates` foi para logo depois de `berryTrees` (onde estava
  `secretBases`), e o `filler1` voltou a `0x2C`, igual ao upstream.
- **`include/constants/global.h`:** saíram `SECRET_BASES_COUNT` e `DECOR_MAX_SECRET_BASE`.
- **`include/global.tv.h`:** saíram os membros `secretBaseVisit` e `secretBaseSecrets` da union `TVShow`.
- **`test/save.c`:** `T_SAVEBLOCK1_SIZE` de 15092 para 11828 (3.264 bytes a menos). A conta: −3.200 (`secretBases`)
  −100 (inventários) +38 (o `filler1` recuperou os bytes que as grottos ocupavam) = −3.262; os 2 bytes restantes são
  alinhamento (a union `TVShow` perdeu o único campo de 4 bytes). Número lido do cabeçalho da ROM compilada pelo
  usuário (`saveBlock1Size` em `sGFRomHeader`, 0x0800018C), que também confirmou o `SaveBlock2` em 3884.
- Conferido: nenhum outro arquivo usa os nomes removidos; o cabeçalho da ROM (`rom_header_gf.c`) calcula offsets e
  tamanho com `offsetof`/`sizeof` e se ajusta sozinho; nenhuma cópia de 32 bits (`CpuFastCopy`, DMA) depende do
  alinhamento dos programas de TV.

### Fase 6 (escrita em 2026-11-19)

Só `src/decoration.c`:

- `sShownDecorationCategories` (DOLL, CUSHION), logo depois de `sDecorationCategoryNames`.
- `GetDecorationCategoryMenuPos`: posição da categoria atual nessa tabela (0 se não está nela).
- `InitDecorationCategoriesWindow` e `ReinitDecorationCategoriesWindow`: menu com `ARRAY_COUNT + 1` linhas e cursor
  pela posição na tabela.
- `PrintDecorationCategoryMenuItems`: percorre a tabela; sem a cor de desabilitado.
- `HandleDecorationCategoriesMenuInput`: CANCEL é a linha depois da tabela; a escolha vira a categoria da tabela.
- DECORATE, TOSS e o menu do Trader começam em DOLL.

### Fase 7 (escrita em 2026-11-26)

- `data/maps/SlateportCity/scripts.inc`: `SlateportCity_EventScript_DecorClerk` → `SlateportCity_EventScript_BerryClerk`,
  sem o `goto_if_unset FLAG_RECEIVED_SECRET_POWER` e com `pokemart SlateportCity_Pokemart_Berries` (Kee, Maranga,
  Enigma, Jaboca, Rowap). Sai `SlateportCity_EventScript_ComeBackWithSecretPower`.
- Mesmo arquivo: `SlateportCity_EventScript_GirlSecretBase` → `SlateportCity_EventScript_GirlDirtyDolls` e
  `SlateportCity_Text_BuyBricksSoDecorWontGetDirty` → `SlateportCity_Text_DollsAndCushionsGetDirty`, com o texto curto.
  A condição continua a mesma (depois do Secret Power).
- `data/maps/SlateportCity/map.json`: o `"script"` do objeto aponta para `SlateportCity_EventScript_BerryClerk`.
- `data/event_scripts.s`: sai `gText_ComeBackWithSecretPower` (só o vendedor usava).
- `src/data/items.h`: `.price = 500` em `ITEM_KEE_BERRY`, `ITEM_MARANGA_BERRY`, `ITEM_ENIGMA_BERRY`, `ITEM_JABOCA_BERRY`
  e `ITEM_ROWAP_BERRY` (eram 20 pela config GEN_7).

### Fase 8 (escrita em 2026-11-27)

- `data/maps/Route113_GlassWorkshop/scripts.inc`: preços das flautas / 5 (50, 100, 100, 200, 200);
  `PRETTY_CHAIR_PRICE`/`PRETTY_DESK_PRICE` → `TOXIC_ORB_PRICE`/`FLAME_ORB_PRICE`, 500 cada.
- Mesmo arquivo: `..._EventScript_PrettyChair`/`PrettyDesk` → `..._ToxicOrb`/`FlameOrb` e
  `..._GivePrettyChair`/`GivePrettyDesk` → `..._GiveToxicOrb`/`GiveFlameOrb`, no formato das flautas (`ITEM_*` e
  `bufferitemname`). Estados 15 e 16 mantidos.
- Saem `..._GiveGlassDecor`, `..._NoRoomForDecor`, `..._Text_NoRoomInPC` e todo uso de `VAR_0x8009`. Os dois pontos de
  entrega fazem `call` direto. `..._GiveGlassFlute` → `..._GiveGlassItem` e `..._NoRoomForFlute` → `..._NoRoomForItem`,
  porque agora entregam também os orbs (renomeação não prevista no levantamento; só rótulos internos do arquivo).
- `src/field_specials.c:2497-2498`: menu com "TOXIC ORB" e "FLAME ORB".

### Fase 9 (escrita em 2026-11-27)

- `data/maps/LilycoveCity_LilycoveMuseum_2F/scripts.inc`: `givedecoration DECOR_GLASS_ORNAMENT` →
  `giveitem ITEM_SHINY_CHARM`; `Common_EventScript_NoRoomForDecor` → `Common_EventScript_BagIsFull`; rótulos
  `..._GiveGlassOrnament`/`NoRoomForGlassOrnament`/`ReceivedGlassOrnament` → `..._GiveShinyCharm`/`NoRoomForShinyCharm`/
  `ReceivedShinyCharm`.
- `include/constants/flags.h:270` e `include/constants/flags_frlg.h:1666`: `FLAG_RECEIVED_GLASS_ORNAMENT` →
  `FLAG_RECEIVED_SHINY_CHARM` (valores mantidos).

### Fase 10 (escrita em 2026-11-27)

- `src/data/wild_encounters.json`: campo `grotto_mons` → `grotto_cave_mons`, `grotto_tree_mons`, `grotto_shrub_mons`
  (`[55, 35, 10]`). Nas 13 rotas, um bloco por tipo de entrada da rota, com os 3 primeiros slots de antes. Feito por
  script: os tipos saem dos `secret_base_id` dos `map.json`; conferido que nada fora das grottos mudou no JSON e que toda
  rota tem tabela de 3 slots para cada tipo de entrada que possui.
- `include/hidden_grotto.h`: `enum GrottoType` (`GROTTO_TYPE_CAVE`, `GROTTO_TYPE_TREE`, `GROTTO_TYPE_SHRUB`).
- `include/wild_encounter.h`: struct com `grottoCaveMonsInfo`, `grottoTreeMonsInfo`, `grottoShrubMonsInfo`;
  `ChooseWildMonIndex_Grotto(u32 grottoType)` e `GetGrottoMonsInfo(mapGroup, mapNum, u32 grottoType)`. O parâmetro é
  `u32` e não o enum porque `wild_encounter.h` é incluído em arquivos que não veem `hidden_grotto.h`.
- `src/wild_encounter.c`: inclui `hidden_grotto.h`; sorteio e busca por tipo; `STATIC_ASSERT` de 3 slots por tipo.
- `src/hidden_grotto.c`: `GetHiddenGrottoType` (pelo grupo da secret base: `>= SECRET_BASE_SHRUB1 / 4` arbusto,
  `>= SECRET_BASE_TREE1 / 4` árvore, senão caverna) e `GetHiddenGrottoSlotCount`; `RefillHiddenGrotto` e
  `GetHiddenGrottoWildMon` usam o tipo; comentário do topo e `STATIC_ASSERT` do slot por tipo.

## Progresso

- [x] Levantamento aprovado (2026-11-17)
- [x] Fase 1: implementação, build, `make check`, teste no emulador, commit
- [x] Fase 2: remoção da secret base (build, `make check`, teste no emulador, commit)
- [x] Fase 3: decorações só no quarto (build, `make check`, teste no emulador, commit)
- [x] Fase 4: encolher o `SaveBlock1` (build, testes de tamanho do save, teste no emulador, commit)
- [x] Fase 5: o Trader só oferece bonecos e almofadas (build, `make check`, commit; Trader não testado no emulador)
- [x] Fase 6: menu de decoração só com DOLL e CUSHION (build, teste no emulador, commit; falta o passo 7, do Trader)
- [x] Fase 7: vendedor de Slateport vende berries (commit, testado pelo usuário)
- [x] Fase 8: Glass Workshop com preços / 5 e orbs (commit, testado pelo usuário)
- [x] Fase 9: curador do museu dá o SHINY CHARM (commit, evento testado no emulador com atalho de debug)
- [x] Fase 10: encontros das grottos por tipo de entrada (build, `make check`, commit, teste no emulador)
- [x] Merge na `master` (2026-12-07, build e `make check` passaram antes)

- 2026-11-17: levantamento escrito (4 frentes: entrada, dependentes, encontro, decoração). Só leitura de código, nada
  compilado. Aguardando aprovação e as decisões em Pendências.
- 2026-11-17: fase 1 escrita (ver Pontos de código). **Não compilada e não testada.** Conferido só por leitura: o JSON
  só ganhou linhas (round-trip idêntico), os 24 `map.json` mantêm o formato, nenhum Pokémon fica no caminho dos 2 passos
  de entrada, e nenhum script do repo usa batalha selvagem dupla roteirizada (o `dowildbattle` da grotto sempre é
  simples). Escolha de implementação: o reset diário sorteia um Pokémon novo também para as grottos que ainda estavam
  cheias.
- 2026-11-17: fase 1 — build e `make check` passaram (rodados pelo usuário). Teste no emulador pendente.
- 2026-11-17: fase 1 testada no emulador pelo usuário, jogo novo. Passos 2 a 11 do roteiro funcionaram, inclusive
  hidden ability, local de encontro, esvaziar ao fugir, whiteout, save/load e o enchimento por passos. Testado sem som,
  então o grito e a música não foram ouvidos. **Não testados:** passo 1 (texto do NPC do Route 111) e o enchimento pelo
  reset diário (avançar o dia).
- 2026-11-17: fase 2 escrita (ver Pontos de código). **Não compilada e não testada.** Conferido só por leitura e por
  script: todo `def_special` tem função em C, nenhuma função do antigo `secret_base.c` é mais referenciada, nenhum rótulo
  de script usado ficou sem definição, e nenhuma função `static` nova ficou sem uso (o build usa `-Werror`).
- 2026-11-17: fase 2 — build e `make check` passaram, e os 7 passos do roteiro da fase 2 funcionaram no emulador
  (rodados pelo usuário).
- 2026-11-17: fase 3 escrita (ver Pontos de código). **Não compilada e não testada.** Conferido por script que nenhuma
  função `static` ficou sem uso e que todo acesso a `gCurDecorationItems` passa antes pela contagem da categoria
  (inventário de tamanho 0 nunca é indexado).
- 2026-11-17: fase 3 — build e `make check` passaram, e os passos 1 a 7 do roteiro da fase 3 funcionaram no emulador
  (rodados pelo usuário). **Não testado:** passo 8 (Trader de Mauville).
- 2026-11-17: levantamento da fase 4 detalhado (Levantamento → Fase 4). Só leitura e grep. Aguardando aprovação.
- 2026-11-18: usuário aprovou a fase 4 como proposta, inclusive mover `hiddenGrottoStates` e devolver o `filler1`.
- 2026-11-18: fase 4 escrita (ver Pontos de código). **Não compilada e não testada.** O `T_SAVEBLOCK1_SIZE` ainda está
  com o valor antigo, de propósito: o `make check` vai mostrar o tamanho novo.
- 2026-11-18: fase 4 — build passou; no `make check` só o teste de tamanho do `SaveBlock1` falhou, como esperado
  (rodados pelo usuário). Jogo novo no emulador: grottos e quarto do jogador funcionando. Tamanho novo (11828) lido do
  cabeçalho da ROM e gravado em `test/save.c`. **Não rodado:** `make check` com o número novo; passos 4 (TV) e 5 do
  roteiro não foram citados pelo usuário.
- 2026-11-18: `make check TESTS="SaveBlock"` com o número novo: os 3 testes de tamanho do `SaveBlock1`/`2`/`3`
  passaram (rodado pelo usuário). O `make check` completo e o teste do `PokemonStorage` não foram rodados de novo depois
  da troca do número; o `PokemonStorage` não mudou nesta fase.
- 2026-11-18: passo 1 da fase 1 testado pelo usuário: o texto do NPC do Route 111 ficou bom. Decisão: fica como está.
- 2026-11-18: fase 5 decidida (ver Decisões) e levantada (Levantamento → Fase 5). Só leitura e grep. Aguardando aprovação
  do levantamento e dos textos.
- 2026-11-18: fase 5 refeita depois que o usuário cancelou a remoção do Trader: agora só troca as 2 decorações padrão de
  categoria removida. Levantamento novo aguardando aprovação.
- 2026-11-18: fase 5 escrita: `sDefaultTraderDecorations` em `src/trader.c` com LOTAD DOLL e SEEDOT DOLL no lugar de
  TIRE e PRETTY FLOWERS. **Não compilada e não testada.**
- 2026-11-18: os 24 interiores (`data/maps/SecretBase_*/map.json`) com o objeto do Pokémon em
  `MOVEMENT_TYPE_LOOK_AROUND` (era `FACE_DOWN`; alcance continua 0). O script dele já faz `lock` e `faceplayer`, então
  ele para e encara o jogador ao conversar. **Não compilado e não testado.**
- 2026-11-19: usuário liberou o look-around para commit; commitado em `97059ea604`, separado da fase 5. A fase 5
  (`src/trader.c`) continua sem commit, esperando o teste do Trader.
- 2026-11-19: fase 6 pedida pelo usuário e levantada (Levantamento → Fase 6). Só leitura e grep. Aguardando aprovação e
  a escolha do tamanho da janela (A ou B).
- 2026-11-19: fase 6 escrita com a opção A (ver Pontos de código). **Não compilada e não testada.** A categoria inicial
  em `EWRAM_DATA` (`:111`) ficou DESK: valor inicial diferente de zero não vale em EWRAM, e os 3 caminhos que abrem o menu
  já põem DOLL antes.
- 2026-11-19: pesos das grottos em `src/data/wild_encounters.json` (`encounter_rates` do campo `grotto_mons`) trocados
  para 32/32/16/16/4. Só o JSON: o build regenera as constantes. **Não compilado e não testado.**
- 2026-11-19: testado pelo usuário no emulador: fase 6 passos 1 a 6, o look-around (passo 6 da fase 5) e os pesos novos
  das grottos (conferido que enchem com espécies variadas; a porcentagem não foi medida). Fase 4: passo 5 (dinheiro,
  mochila, Pokémon e posição depois de salvar e recarregar) ok; passo 4 (TV) só por cima, sem nada errado.
  Commitados: fase 6 em `a82513a498`, pesos em `ace7c953e7`. **Não testado:** passo 7 da fase 6 e passos 1 a 5 da
  fase 5 (Trader); `src/trader.c` continua sem commit.
- 2026-11-19: `make check -j20` completo passou (rodado pelo usuário), com a fase 6, os pesos novos e o `src/trader.c`
  ainda sem commit no build.
- 2026-11-26: fase 7 pedida pelo usuário e levantada (Levantamento → Fase 7). Só leitura e grep. Aguardando aprovação
  dos textos e dos preços.
- 2026-11-26: fase 7 escrita (ver Pontos de código). **Não compilada e não testada.** Conferido por grep que nenhum
  rótulo removido ou renomeado ficou referenciado (o `events.inc` é gerado pelo build a partir do `map.json`).
- 2026-11-26: usuário pediu o commit da fase 7; commitada em `815669732c`. O usuário não disse se buildou ou testou, então
  o roteiro "Como testar → Fase 7" continua em aberto.
- 2026-11-23: a pedido do usuário, fase 5 commitada em `51a5c2cfdd` sem o teste do Trader no emulador. Build e `make check`
  passaram com ela. O teste do Trader (passos 1 a 5 da fase 5 e passo 7 da fase 6) fica em Pendências.
- 2026-11-27: passo 10 da fase 1 testado pelo usuário no emulador: o enchimento pelo reset diário (avançar o dia)
  funcionou. Sai das Pendências.
- 2026-11-27: fase 8 pedida pelo usuário e levantada (Levantamento → Fase 8). Só leitura e grep. Aguardando aprovação.
- 2026-11-27: fase 9 pedida pelo usuário e levantada (Levantamento → Fase 9). Só leitura e grep. Aguardando aprovação.
- 2026-11-27: fase 10 pedida pelo usuário e levantada (Levantamento → Fase 10). Só leitura e grep. Aguardando aprovação.
- 2026-11-27: fase 10 aprovada e escrita (ver Pontos de código). **Não compilada e não testada.** `git grep` confirma que
  não sobrou uso de `grotto_mons`, `grottoMonsInfo` nem das constantes antigas; os headers gerados
  (`src/data/wild_encounters.h`, `include/constants/wild_encounter.h`) são refeitos pelo build.
- 2026-11-27: usuário confirmou que o build passou e pediu o commit; fase 10 commitada em `aa2837b32d`. **Ainda não
  testada no emulador** ("Como testar → Fase 10"); `make check` não confirmado.
- 2026-11-27: fase 9 aprovada e escrita (ver Pontos de código). **Não compilada e não testada.** `git grep` confirma que
  o nome antigo da flag não é usado em mais nenhum lugar.
- 2026-11-27: usuário respondeu "tudo certo" e pediu o commit; fase 9 commitada em `6c92a25800`. Não ficou claro quais
  passos de "Como testar → Fase 9" foram feitos (a entrega exige os 5 quadros rank Master).
- 2026-11-27: fase 8 aprovada com os orbs a 500 e escrita (ver Pontos de código). **Não compilada e não testada.**
  Conferido por grep que nenhum rótulo removido ou renomeado ficou referenciado e que o script não usa mais `DECOR_`
  nem `VAR_0x8009`.
- 2026-11-27: usuário pediu o commit da fase 8; commitada em `5093c2c7f3`. O usuário não disse se buildou ou testou, então
  o roteiro "Como testar → Fase 8" continua em aberto.
- 2026-11-28: usuário informou que testou a fase 7 (berries de Slateport) e a fase 8 (Glass Workshop). Os passos
  feitos não foram detalhados.
- 2026-11-28: fase 10 — `make check` passou (rodado pelo usuário). **Ainda não testada no emulador** ("Como testar →
  Fase 10").
- 2026-11-28: usuário reorganizou no Porymap as tabelas de grotto das rotas 110, 111, 113, 114, 115 e 116 (caverna e
  árvore); commitado em `4c400c0e50`. Conferido por script: nenhuma tabela sumiu, todas continuam com 3 slots, níveis
  mínimos não passam dos máximos e todas as espécies existem. **Não compilado por mim.** Ficaram fora do commit as
  mudanças do Porymap em 11 `map.json` (só move o campo `"region"` para o fim do arquivo).
- 2026-12-06: usuário informou que a fase 10 foi testada inteira no emulador e que a TV de casa (passo 4 da fase 4)
  parece ok. As duas saem das Pendências.
- 2026-12-06: para testar a fase 9 sem concursos, `Debug_EventScript_Script_1` (`data/scripts/debug.inc`) passou a fazer
  `lockall` + `goto LilycoveCity_LilycoveMuseum_2F_EventScript_ThankPlayer`. Mudança temporária, fora de commit; o
  usuário pediu para desfazer depois do teste e antes do merge. **Não compilado e não testado.**
- 2026-12-06: usuário testou o evento do SHINY CHARM com o atalho (fase 9 confirmada no emulador). O
  `Debug_EventScript_Script_1` voltou ao original (`release`/`end`); `git diff` do `debug.inc` vazio.
- 2026-12-07: plano commitado em `c94f3882aa`; `master` mesclada na branch em `f979a84cba`, sem conflito (2 commits:
  "fidough changes" e "tabitha nerf", só `gen_x.h` e `trainers.party`).
- 2026-12-07: `make -j20` e `make check -j20` passaram com o merge (rodados pelo usuário). Usuário pediu o merge na
  `master`; plano concluído.

## Pendências

- Trader de Mauville, nunca testado no emulador: passo 8 da fase 3, passos 1 a 5 da fase 5 e passo 7 da fase 6. Código
  já commitado. Decisão de 2026-12-07: fica pendente; o usuário vai mudar os velhos de Mauville num outro plano, e o
  teste acontece lá. Não bloqueia o merge desta branch. Para testar sem jogo novo: a versão do velho é gravada só no
  jogo novo (`SetMauvilleOldMan`), então trocar o ID pelo debug não basta; um script de debug com
  `callnative SetMauvilleOldMan` refaz a escolha pelo ID atual.

Para o usuário revisar depois (fora deste plano):

- Depois da fase 6 (pedido do usuário em 2026-11-19): revisar todas as formas de conseguir decoração das 6
  categorias que saíram (DESK, CHAIR, PLANT, ORNAMENT, MAT, POSTER), para que nenhuma delas exista mais no jogo. A lista
  está na tabela "Fontes de decoração" no Levantamento; a maioria são lojas. Hoje elas aparecem à venda mas a compra
  falha com "a lista está cheia" sem cobrar. A linha do Trader já foi resolvida pela fase 5.
- Diálogos que mencionam secret base ou decoração de base:
  - `data/maps/MossdeepCity_House4/scripts.inc`: o menino agora sempre diz "faça uma secret base" (fase 2), e a irmã
    fala de visitar bases. Precisam de falas novas.
  - `data/maps/Route119/scripts.inc:462-466, 591-605`: placa de Trainer Tips e falas sobre decorar a base.
  - ~~`data/maps/SlateportCity/scripts.inc:191, 201`: menina que, depois do Secret Power, fala de comprar tijolos.~~
    Resolvido na fase 7.
  - `data/maps/FortreeCity_DecorationShop/scripts.inc`: falas dos NPCs da loja.
  - `data/text/mauville_man.inc:61` e `src/mauville_old_man.c:70`: pergunta do Giddy "SECRET BASES are so wonderful".
  - Storyteller de Mauville (`mauville_old_man.c:1060`, `data/scripts/mauville_man.inc:496-505`): a história de
    "mudou de base" fica inalcançável.

## Como testar

### Fase 1

Build: `make -j20`. O `test/save.c` deve continuar passando sem mudar o número (o `SaveBlock1` não muda de tamanho).

Precisa de um **jogo novo** (o enchimento inicial acontece no new game) ou de um save onde o reset diário já rodou.

1. Route 111: falar com o NPC do Secret Power. Conferir o texto novo (linhas cabem na caixa?) e que ele entrega a TM.
2. Numa entrada (árvore, parede com fenda ou arbusto) virado para o norte, apertar A: pergunta do Secret Power, animação,
   mensagem de descoberta, entra no interior e anda 2 passos para cima. Sem popup de nome.
3. Repetir pela opção Secret Power no menu do Pokémon, de frente para outra entrada.
4. Dentro: não há PC, não há decoração; o Pokémon da tabela da rota aparece com o sprite certo.
5. Falar com ele: grito, batalha simples. Conferir que a habilidade é a hidden ability da espécie.
6. Capturar: ficha mostra o nome da rota como local de encontro, não "SECRET BASE".
7. Fugir em outra grotto: o Pokémon some; sair e entrar de novo: continua vazia.
8. Perder a batalha numa grotto (whiteout): voltar lá, deve estar vazia.
9. Salvar dentro de uma grotto cheia, recarregar: o mesmo Pokémon continua lá.
10. Grotto vazia: andar uns milhares de passos fora (5% a cada 256 por grotto) e conferir que às vezes enche; ou avançar
    o dia pelo menu de debug e conferir que todas enchem.
11. Sair da grotto pela seta: volta para a rota, na frente da entrada, e a entrada aparece fechada.
12. Ambiente da batalha: fundo `MAP_BATTLE_SCENE_FRONTIER` e música `MUS_FORTREE` vêm do mapa antigo; avaliar se servem.

### Fase 2

Build: `make -j20`, depois `make check -j20`. O `SaveBlock1` ainda não muda de tamanho nesta fase.

Um save da fase 1 serve (nenhum offset do save mudou), mas um jogo novo testa o quarto do zero.

1. Repetir os passos 2, 3, 4, 7 e 11 da fase 1: entrada pelo botão A e pelo menu, nas 3 formas (fenda, árvore,
   arbusto), recusar o Secret Power (deve só fechar a mensagem), entrar, sair pela seta.
2. Salvar dentro de uma grotto, recarregar e sair: volta para a rota certa.
3. Quarto do jogador: colocar um boneco e uma almofada pelo PC, sair e voltar ao quarto (aparecem no lugar), guardar
   pelo PC (somem). Cancelar o menu de decoração volta ao menu do PC.
4. Batalha normal de treinador: nome, classe, foto e dinheiro do treinador continuam certos.
5. TV de casa e de outra cidade: liga e mostra programas normalmente.
6. Mossdeep, casa 4: o menino fala "make a SECRET BASE" sem travar.
7. Pisar nos tiles de árvore/arbusto/fenda de outras rotas e usar Cut na grama alta de Fortree (usa metatiles com nome
   de secret base) para ver que nada mudou.

### Fase 3

Build: `make -j20`, depois `make check -j20`. O `SaveBlock1` ainda não muda de tamanho.

1. PC do quarto → Decoração: as 8 categorias aparecem; DESK a POSTER mostram `0/0`; DOLL e CUSHION mostram o normal.
2. Colocar um boneco pequeno, um boneco grande e uma almofada; sair e voltar ao quarto (continuam lá).
3. Tentar colocar fora de uma mesa/tapete do quarto: "não pode ser colocado aqui".
4. Guardar (Put Away) um de cada; a lista mostra a bolinha azul de "em uso" antes de guardar e some depois.
5. Jogar fora (Toss) uma decoração que não está em uso.
6. Comprar numa loja de decoração algo de categoria removida (ex.: Fortree, uma mesa; ou Lilycove, um tapete): a loja
   deve dizer que não há espaço e não cobrar. O ícone do item na lista da loja continua aparecendo.
7. Comprar um boneco ou almofada: vai para o PC normalmente.
8. Se der para chegar ao Trader de Mauville: abrir o menu de troca (as categorias removidas aparecem `0/0`).

### Fase 4

Build: `make -j20`, depois `make check -j20`. Desta vez o teste `SaveBlock1 is backwards compatible` **deve falhar**:
o número que ele mostra (esperado perto de 11.830) vai para `T_SAVEBLOCK1_SIZE` em `test/save.c`. Os outros 3 testes de
tamanho devem passar sem mudança.

Precisa de **jogo novo**: saves anteriores não carregam direito (tudo depois de `berryTrees` deslocou).

1. Jogo novo, conferir que o quarto do jogador inicia normalmente e que o PC → Decoração abre.
2. Grottos: entrar numa grotto cheia, salvar, recarregar (Pokémon continua lá); fugir, salvar, recarregar (continua
   vazia).
3. Colocar um boneco no quarto, salvar, recarregar: continua no lugar.
4. TV de casa: liga e mostra programas.
5. Conferir que dinheiro, mochila, Pokémon e posição continuam certos depois de salvar e recarregar.

### Fase 5

Build: `make -j20`. O save não muda.

O Trader só aparece quando o ID No. do cartão de treinador termina em 4 ou 5, e isso é sorteado no jogo novo. Começar
jogos novos até cair num ID assim (1 em 5).

1. Pokémon Center de Mauville, 1º andar, o velho à esquerda: aceitar a troca. A lista dele mostra DUSKULL DOLL,
   BALL CUSHION, LOTAD DOLL e SEEDOT DOLL.
2. Sem nenhuma decoração: escolher uma, ele diz que você não tem decoração para trocar.
3. Com um boneco ou almofada no PC: escolher o LOTAD DOLL, dar o seu. A troca acontece e o LOTAD DOLL aparece no PC.
4. O menu das suas decorações mostra as 8 categorias, as 6 removidas como `0/0`.
5. Falar de novo: ele diz que vocês já trocaram (só uma troca por save; o record mixing libera outra).
6. Grottos (sem precisar do Trader): entrar numa grotto cheia e esperar uns segundos. O Pokémon vira para vários lados
   sem sair do lugar; ao falar com ele, ele encara o jogador antes do grito.

### Fase 6

Build: `make -j20`. O save não muda.

1. PC do quarto → DECORATION → DECORATE: o menu mostra só DOLL, CUSHION e CANCEL, com o cursor em DOLL e o resto da
   janela vazio (opção A).
2. Escolher DOLL com bonecos no PC: a lista abre normal; pôr um no quarto funciona.
3. Na lista, CANCEL: volta ao menu com o cursor na categoria de onde saiu (CUSHION, se saiu de CUSHION).
4. Categoria sem nada: a mensagem de que não há decoração e a volta ao menu.
5. TOSS: o mesmo menu; jogar fora uma almofada funciona.
6. CANCEL e o botão B no menu de categorias voltam ao menu DECORATE/PUT AWAY/TOSS.
7. Se der para chegar no Trader (ver Fase 5): o menu de troca também mostra só DOLL, CUSHION e EXIT.

### Fase 7

Build: `make -j20`. O save não muda.

1. Mercado de Slateport, antes de pegar o Secret Power: o vendedor (o que vendia tijolos, ao lado do de bonecos) já
   vende, sem pedir o TM.
2. A lista mostra KEE, MARANGA, ENIGMA, JABOCA e ROWAP BERRY, cada uma por 500. Comprar uma: vai para a bolsa de berries.
3. A ENIGMA BERRY comprada tem a descrição "Restores HP when hit by a super effective move".
4. Menina de Slateport antes do Secret Power: fala normal. Depois do Secret Power: "If you put DOLLS or CUSHIONS on the
   floor, they'll get dirty…" numa caixa só.
5. Opcional: segurar a ENIGMA numa batalha e levar um golpe super efetivo: cura 1/4 do HP.

### Fase 8

Build: `make -j20`. O save não muda. Para não andar 500 passos, dá para começar de um save que já tenha cinza.

1. Glass Workshop (Route 113), com cinza: o menu mostra BLUE, YELLOW, RED, WHITE, BLACK FLUTE, TOXIC ORB, FLAME ORB e
   EXIT.
2. Com menos de 50 de cinza: ele diz quantos passos faltam para a BLUE FLUTE (50 menos o que você tem).
3. Escolher um item caro demais: ele diz quanto falta e volta ao menu.
4. Trocar uma flauta: desconta o preço novo (50/100/100/200/200) e a flauta vai para a bolsa.
5. Trocar o TOXIC ORB e o FLAME ORB: cada um desconta 500 e o item vai para a bolsa, com o nome certo nas falas.
6. Opcional: com a bolsa cheia, trocar um orb: ele diz que guarda; liberar espaço e falar de novo: entrega o orb.

### Fase 9

Build: `make -j20`. O save não muda. Testar de verdade exige ganhar os 5 concursos rank Master com 800+ pontos; o atalho
é um save que já tenha os 5 quadros, ou dar `setflag`/quadros pelo menu de debug, se houver.

1. Museu de Lilycove, 2º andar, com 1 a 4 quadros: o curador só agradece, como antes.
2. Com os 5 quadros: a cena de agradecimento, "This is merely a token of my gratitude." e "Obtained the SHINY CHARM"
   com fanfarra. O SHINY CHARM aparece em KEY ITEMS.
3. Falar de novo: "so good to see you", sem repetir a entrega.
4. Opcional: com KEY ITEMS cheio, ele diz que a bolsa está cheia e "I will keep this for you until we meet again";
   liberar espaço e falar de novo: entrega.

### Fase 10

Build: `make -j20` e `make check -j20`. O save não muda. Para ver o efeito logo, avançar o dia (enche todas as grottos).

1. Route 110 (só árvores): as duas grottos dão só ELECTRIKE, PONYTA ou GULPIN.
2. Route 119 (caverna, árvore e arbusto): entrar em grottos dos três tipos; todas dão STEENEE, ZOROARK ou TREVENANT
   (mesma tabela copiada para os três tipos por enquanto), nenhuma fica sempre vazia.
3. Route 120 (caverna e arbusto) e Route 111 (caverna e árvore): idem, sem grotto sempre vazia.
4. Save de antes da fase: uma grotto que estava cheia com CHATOT, GIBLE etc. (slots 4 e 5) aparece vazia; depois de
   avançar o dia ela enche normalmente.
5. Depois, ao editar uma tabela de um tipo (por exemplo `grotto_tree_mons` da Route 119), só as grottos daquele tipo
   mudam.
