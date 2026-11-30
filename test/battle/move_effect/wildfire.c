#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_WILDFIRE) == EFFECT_HIT);
    ASSUME(MoveHasAdditionalEffect(MOVE_WILDFIRE, MOVE_EFFECT_SUN));
    ASSUME(GetMoveType(MOVE_WILDFIRE) == TYPE_FIRE);
}

SINGLE_BATTLE_TEST("Wildfire sets up harsh sunlight when it hits")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WILDFIRE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WILDFIRE, player);
        HP_BAR(opponent);
        MESSAGE("The sunlight turned harsh!");
        MESSAGE("The opposing Wobbuffet used Celebrate!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SUN_CONTINUES);
    }
}

SINGLE_BATTLE_TEST("Wildfire does not set up harsh sunlight when it misses")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WILDFIRE, hit: FALSE); }
    } SCENE {
        MESSAGE("Wobbuffet used Wildfire!");
        NONE_OF {
            MESSAGE("The sunlight turned harsh!");
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SUN_CONTINUES);
        }
    }
}

SINGLE_BATTLE_TEST("Wildfire does not set up harsh sunlight if the user has Sheer Force")
{
    GIVEN {
        PLAYER(SPECIES_TAUROS) { Ability(ABILITY_SHEER_FORCE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_WILDFIRE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WILDFIRE, player);
        HP_BAR(opponent);
        NONE_OF {
            MESSAGE("The sunlight turned harsh!");
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SUN_CONTINUES);
        }
    }
}
