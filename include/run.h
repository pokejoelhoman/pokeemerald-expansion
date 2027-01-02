#ifndef GUARD_RUN_H
#define GUARD_RUN_H

#define RUN (gSaveBlock1Ptr->run)
#define RUN_VERSION 0x4B410004
#define RUN_GAUNTLET 25
#define RUN_END 30
#define RUN_STAGE_SIZE 3
#define TEAM gParties[B_TRAINER_PLAYER]
#define TEAM_SIZE gPartiesCount[B_TRAINER_PLAYER]
_Static_assert(!P_MEGA_EVOLUTIONS && !P_GIGANTAMAX_FORMS && !P_TERA_FORMS && !P_ULTRA_BURST_FORMS, "Later forms enabled");
// Checkpoints for the 30-battle circuit.
enum RunPhase {
    RUN_DRAFT = 1, RUN_READY, RUN_WON, RUN_LOST, RUN_PREP, RUN_REWARD,
    RUN_RECRUIT, RUN_ITEM, RUN_TUTOR, RUN_MART, RUN_WILD, RUN_WILD_RECRUIT, RUN_TUTORED, RUN_PHASE_COUNT
};
enum Opponent {
    BUG_CATCHER, HIKER, LASS, SCIENTIST, TEAM_ROCKET, COOLTRAINER, BIKER,
    SWIMMER, PSYCHIC, BIRD_KEEPER, BLACK_BELT, FISHERMAN,
    BROCK, MISTY, SURGE, ERIKA, KOGA, SABRINA, BLAINE, VIRIDIAN,
    HIDEOUT, SILPH, ANNE, BLUE_SILPH, LORELEI, BRUNO, AGATHA, LANCE,
    KOICHI, SLEEPER, GHOST_BOSS, PROF_OAK, ACE_M, ACE_F, BIRDS, CHAMPION, FINAL_BOSS
};
struct Encounter
{
    const u8 *name;
    u16 trainer, item;
    u8 stat;
    u16 pool[10];
};
extern const struct Encounter gRunOpponents[];
extern u16 gRunTrainer;
extern u8 gRunOpponent;
extern struct Pokemon gRunOffers[3];
extern u16 gRunItems[3];
extern u16 gRunBerry;
enum RunRegion {
    RUN_REGION_KANTO = 0, RUN_REGION_JOHTO, RUN_REGION_HOENN, RUN_REGION_COUNT
};
bool32 RunRegionEnabled(u32 region);
u32 RunRegionWins(u32 region);
bool32 RunStartRegion(u32 region);
bool32 RunCanContinue(void);
void RunChooseRegion(void);
void RunContinue(void);
void RunField(void);
void RunLoadFieldScene(void);
bool32 RunRedirectCheckpoint(void);
void RunBattleReturn(void);
struct RunBonuses {
    u8 amuletCoins, expShares, machoBraces;
    u8 luckyEggMask;
    u8 payDayMultiplier; // Highest Pay Day multiplier used by either side this battle.
    bool8 pickup;
    u16 dupeItem;
};
struct RunRewards {
    u32 baseXp, xp, baseMoney, money;
    u8 xpPercent, moneyPercent, evGain, stat;
};
struct RunBonuses RunHeldBonuses(void);
#define RUN_TUTOR_CAPACITY 96
enum TutorSource { TUTOR_LEVEL, TUTOR_EGG, TUTOR_NPC, TUTOR_SPECIAL };
struct RunTutorList
{
    u16 moves[RUN_TUTOR_CAPACITY];
    u8 sources[RUN_TUTOR_CAPACITY];
    u8 count;
};
void RunTutorMoves(struct Pokemon *mon, struct RunTutorList *list);
bool32 RunTeachMove(u32 slot, u32 move, u32 moveSlot);
u32 RunSantaDelivery(void);
u32 RunPickupItem(void);
u16 RunDuplicateItem(u16 item);
u32 RunSlotXp(const struct RunRewards *rewards, struct RunBonuses bonuses, u32 slot);
void RunRecordPayDay(u32 ability);
struct RunRewards RunCalculateRewards(struct RunBonuses bonuses);
u16 RunSetupMusic(void);
u16 RunMenuMusic(void);
u16 RunBattleMusic(u32 opponent);
void RunLaunch(void);
u8 RunPortrait(u32 opponent, u32 trainer);
void RunGenerateEnemy(void);
u32 RunSpeciesPower(u32 species, u32 level);
u32 RunFavorableNature(u32 species, u32 personality);
u32 RunStageAtLevel(u32 species, u32 level);
u32 RunBossStageAtLevel(u32 species, u32 level);
void RunGenerateOffers(void);
void RunRecordDeclined(u32 chosen);
bool32 RunReplacePartner(u32 slot, const struct Pokemon *recruit);
void RunShuffle(void);
enum RunSpecial {
    SPECIAL_NONE, SPECIAL_PIKA, SPECIAL_GOLDIE, SPECIAL_DOODLES, SPECIAL_PINKY,
    SPECIAL_SHADES, SPECIAL_PUKA, SPECIAL_JOKESTER, SPECIAL_CHAMP, SPECIAL_COLOSSUS,
    SPECIAL_PRIMORDIAL, SPECIAL_BUBBLES, SPECIAL_HOTHEAD,
    SPECIAL_SMILEY, SPECIAL_ROCKET, SPECIAL_CLONES, SPECIAL_MISSINGNO,
    SPECIAL_KANTO_END,
    SPECIAL_QUAGGY = SPECIAL_KANTO_END, SPECIAL_PICASSO, SPECIAL_SAPLING, SPECIAL_HOUDINI,
    SPECIAL_RUDOLPH, SPECIAL_MILKSHAKE, SPECIAL_SHUCKIE, SPECIAL_SANTA, SPECIAL_WOBBA, SPECIAL_JOEY,
    SPECIAL_AMPHY, SPECIAL_KENYA, SPECIAL_PEBBLES, SPECIAL_ONE_PUNCH, SPECIAL_ALPH, SPECIAL_OMELETTE,
    SPECIAL_JOHTO_END,
    SPECIAL_TIPSY = SPECIAL_JOHTO_END,
    SPECIAL_INCOGNITO,
    SPECIAL_PEEKO,
    SPECIAL_MUDKIPZ,
    SPECIAL_RATING,
    SPECIAL_BRAILLE,
    SPECIAL_SECRET,
    SPECIAL_SMOKEY,
    SPECIAL_TWIG,
    SPECIAL_DREAMER,
    SPECIAL_VOLTAGE,
    SPECIAL_TILES,
    SPECIAL_MENACE,
    SPECIAL_SURPRISE,
    SPECIAL_CLIMATE,
    SPECIAL_DOUBLE_A,
    SPECIAL_COUNT
};
struct RunSpecialData
{
    u16 species, item, moves[4], support[PARTY_SIZE - 1];
    u8 nature, shiny, portrait, extraLevels, floor, fixedLevel;
    const u8 *nickname, *trainer;
};
extern const struct RunSpecialData gRunSpecials[SPECIAL_COUNT];
u32 RunSpecialFloor(u32 id);
u32 RunCurrentSpecial(void);
static inline bool32 RunLockedMove(u32 species, u32 move)
{
    return move == MOVE_SURF && (species == SPECIES_PIKACHU_PUKA || species == SPECIES_RAICHU_PUKA);
}
void RunSeedWild(void);
void RunUpdateWildSchedule(void);
bool32 RunHasWildEncounter(u32 nextFloor);
void RunGenerateWild(void);
u32 RunNextPhase(u32 nextFloor, bool32 recruited);
void RunAwardMilestone(u32 floor);
void RunApplyBank(struct Pokemon *mon);
u32 RunXP(u32 floor);
// Joey keeps his real level for the UI, growth and learnset. Combat
// uses the same 21:8 ratio as his species-specific experience thresholds.
static inline u32 RunCombatLevel(u32 species, u32 level)
{
    if (species != SPECIES_RATTATA_JOEY)
        return level;
    u32 scaled = (level * 21 + 4) / 8;
    return scaled > MAX_LEVEL ? MAX_LEVEL : scaled;
}

u32 RunLevel(u32 floor);
u32 RunBoss(u32 floor);
u32 RunPrice(u32 item);
void RunRecordBossWin(void);
u32 RunFriendshipPower(struct Pokemon *mon, u32 move);
void RunShopClosed(void);
#endif
