#include "global.h"
#include "test/battle.h"
#include "constants/item_effects.h"

DOUBLE_BATTLE_TEST("Poke Flute heals all battlers from being asleep")
{
    GIVEN {
        ASSUME(gItemsInfo[ITEM_POKE_FLUTE].battleUsage == EFFECT_ITEM_USE_POKE_FLUTE);
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP); }
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP); }
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP); }
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP); }
    } WHEN {
        TURN { USE_ITEM(playerLeft, ITEM_POKE_FLUTE, partyIndex: 0); }
    } SCENE {
        MESSAGE("The Pokémon hearing the flute awoke!");
    } THEN {
        EXPECT_EQ(playerLeft->status1, STATUS1_NONE);
        EXPECT_EQ(playerRight->status1, STATUS1_NONE);
        EXPECT_EQ(opponentLeft->status1, STATUS1_NONE);
        EXPECT_EQ(opponentRight->status1, STATUS1_NONE);
    }
}

DOUBLE_BATTLE_TEST("Poke Flute does not heal battlers with Soundproof from being asleep")
{
    GIVEN {
        ASSUME(gItemsInfo[ITEM_POKE_FLUTE].battleUsage == EFFECT_ITEM_USE_POKE_FLUTE);
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP); }
        PLAYER(SPECIES_EXPLOUD) { Ability(ABILITY_SOUNDPROOF); Status1(STATUS1_SLEEP); }
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP); }
        OPPONENT(SPECIES_EXPLOUD) { Ability(ABILITY_SOUNDPROOF); Status1(STATUS1_SLEEP); }
    } WHEN {
        TURN { USE_ITEM(playerLeft, ITEM_POKE_FLUTE, partyIndex: 0); }
    } SCENE {
        MESSAGE("The Pokémon hearing the flute awoke!");
    } THEN {
        EXPECT_EQ(playerLeft->status1, STATUS1_NONE);
        EXPECT_NE(playerRight->status1, STATUS1_NONE);
        EXPECT_EQ(opponentLeft->status1, STATUS1_NONE);
        EXPECT_NE(opponentRight->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Poke Flute wakes the active and benched party in singles and allows the next turn")
{
    GIVEN {
        PLAYER(SPECIES_PIKACHU) { Status1(STATUS1_SLEEP); }
        PLAYER(SPECIES_EEVEE) { Status1(STATUS1_SLEEP); }
        OPPONENT(SPECIES_CLEFAIRY) { Status1(STATUS1_SLEEP); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_POKE_FLUTE, partyIndex: 0); }
        TURN { MOVE(player, MOVE_GROWL); }
    } SCENE {
        MESSAGE("The Pokémon hearing the flute awoke!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, player);
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_STATUS), STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Poke Flute resolves in singles when no Pokemon is asleep")
{
    GIVEN {
        PLAYER(SPECIES_PIKACHU);
        OPPONENT(SPECIES_CLEFAIRY);
    } WHEN {
        TURN { USE_ITEM(player, ITEM_POKE_FLUTE, partyIndex: 0); }
        TURN { MOVE(player, MOVE_GROWL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, player);
    }
}
