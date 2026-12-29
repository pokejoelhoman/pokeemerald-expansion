// Packed by tools/run_scenes.py from the regional layouts and object graphics.
enum { SCENE_JANINE = JG_END, SCENE_BLUE_GYM };
struct RunScene
{
    const u32 *data;
    u16 size;
};

static const u32 sScene_BROCK[] = INCBIN_U32("graphics/run/scenes/brock.bin");
static const u32 sScene_MISTY[] = INCBIN_U32("graphics/run/scenes/misty.bin");
static const u32 sScene_SURGE[] = INCBIN_U32("graphics/run/scenes/surge.bin");
static const u32 sScene_ERIKA[] = INCBIN_U32("graphics/run/scenes/erika.bin");
static const u32 sScene_KOGA[] = INCBIN_U32("graphics/run/scenes/koga.bin");
static const u32 sScene_SABRINA[] = INCBIN_U32("graphics/run/scenes/sabrina.bin");
static const u32 sScene_BLAINE[] = INCBIN_U32("graphics/run/scenes/blaine.bin");
static const u32 sScene_VIRIDIAN[] = INCBIN_U32("graphics/run/scenes/viridian.bin");
static const u32 sScene_HIDEOUT[] = INCBIN_U32("graphics/run/scenes/hideout.bin");
static const u32 sScene_SILPH[] = INCBIN_U32("graphics/run/scenes/silph.bin");
static const u32 sScene_ANNE[] = INCBIN_U32("graphics/run/scenes/anne.bin");
static const u32 sScene_BLUE_SILPH[] = INCBIN_U32("graphics/run/scenes/blue_silph.bin");
static const u32 sScene_LORELEI[] = INCBIN_U32("graphics/run/scenes/lorelei.bin");
static const u32 sScene_BRUNO[] = INCBIN_U32("graphics/run/scenes/bruno.bin");
static const u32 sScene_AGATHA[] = INCBIN_U32("graphics/run/scenes/agatha.bin");
static const u32 sScene_LANCE[] = INCBIN_U32("graphics/run/scenes/lance.bin");
static const u32 sScene_KOICHI[] = INCBIN_U32("graphics/run/scenes/koichi.bin");
static const u32 sScene_SLEEPER[] = INCBIN_U32("graphics/run/scenes/sleeper.bin");
static const u32 sScene_GHOST_BOSS[] = INCBIN_U32("graphics/run/scenes/ghost_boss.bin");
static const u32 sScene_PROF_OAK[] = INCBIN_U32("graphics/run/scenes/prof_oak.bin");
static const u32 sScene_ACE_M[] = INCBIN_U32("graphics/run/scenes/ace_m.bin");
static const u32 sScene_ACE_F[] = INCBIN_U32("graphics/run/scenes/ace_f.bin");
static const u32 sScene_BIRDS[] = INCBIN_U32("graphics/run/scenes/birds.bin");
static const u32 sScene_CHAMPION[] = INCBIN_U32("graphics/run/scenes/champion.bin");
static const u32 sScene_FINAL_BOSS[] = INCBIN_U32("graphics/run/scenes/final_boss.bin");
static const u32 sScene_JB_FALKNER[] = INCBIN_U32("graphics/run/scenes/jb_falkner.bin");
static const u32 sScene_JB_BUGSY[] = INCBIN_U32("graphics/run/scenes/jb_bugsy.bin");
static const u32 sScene_JB_WHITNEY[] = INCBIN_U32("graphics/run/scenes/jb_whitney.bin");
static const u32 sScene_JB_MORTY[] = INCBIN_U32("graphics/run/scenes/jb_morty.bin");
static const u32 sScene_JB_CHUCK[] = INCBIN_U32("graphics/run/scenes/jb_chuck.bin");
static const u32 sScene_JB_JASMINE[] = INCBIN_U32("graphics/run/scenes/jb_jasmine.bin");
static const u32 sScene_JB_PRYCE[] = INCBIN_U32("graphics/run/scenes/jb_pryce.bin");
static const u32 sScene_JB_CLAIR[] = INCBIN_U32("graphics/run/scenes/jb_clair.bin");
static const u32 sScene_JB_WILL[] = INCBIN_U32("graphics/run/scenes/jb_will.bin");
static const u32 sScene_JB_KOGA[] = INCBIN_U32("graphics/run/scenes/jb_koga.bin");
static const u32 sScene_JB_BRUNO[] = INCBIN_U32("graphics/run/scenes/jb_bruno.bin");
static const u32 sScene_JB_KAREN[] = INCBIN_U32("graphics/run/scenes/jb_karen.bin");
static const u32 sScene_JB_ARCHER[] = INCBIN_U32("graphics/run/scenes/jb_archer.bin");
static const u32 sScene_JB_ARIANA[] = INCBIN_U32("graphics/run/scenes/jb_ariana.bin");
static const u32 sScene_JB_PROTON[] = INCBIN_U32("graphics/run/scenes/jb_proton.bin");
static const u32 sScene_JB_PETREL[] = INCBIN_U32("graphics/run/scenes/jb_petrel.bin");
static const u32 sScene_JB_EUSINE[] = INCBIN_U32("graphics/run/scenes/jb_eusine.bin");
static const u32 sScene_JB_KIMONO_GIRLS[] = INCBIN_U32("graphics/run/scenes/jb_kimono_girls.bin");
static const u32 sScene_JB_SUDOWOODO[] = INCBIN_U32("graphics/run/scenes/jb_sudowoodo.bin");
static const u32 sScene_JB_RED_GYARADOS[] = INCBIN_U32("graphics/run/scenes/jb_red_gyarados.bin");
static const u32 sScene_JB_SILVER[] = INCBIN_U32("graphics/run/scenes/jb_silver.bin");
static const u32 sScene_JG_LANCE[] = INCBIN_U32("graphics/run/scenes/jg_lance.bin");
static const u32 sScene_JG_TOWERS[] = INCBIN_U32("graphics/run/scenes/jg_towers.bin");
static const u32 sScene_JG_RED[] = INCBIN_U32("graphics/run/scenes/jg_red.bin");
static const u32 sScene_JANINE[] = INCBIN_U32("graphics/run/scenes/janine.bin");
static const u32 sScene_BLUE_GYM[] = INCBIN_U32("graphics/run/scenes/blue_gym.bin");

#define SCENE(id) { sScene_##id, sizeof(sScene_##id) }
static const struct RunScene sScenes[] = {
    [BROCK] = SCENE(BROCK),
    [MISTY] = SCENE(MISTY),
    [SURGE] = SCENE(SURGE),
    [ERIKA] = SCENE(ERIKA),
    [KOGA] = SCENE(KOGA),
    [SABRINA] = SCENE(SABRINA),
    [BLAINE] = SCENE(BLAINE),
    [VIRIDIAN] = SCENE(VIRIDIAN),
    [HIDEOUT] = SCENE(HIDEOUT),
    [SILPH] = SCENE(SILPH),
    [ANNE] = SCENE(ANNE),
    [BLUE_SILPH] = SCENE(BLUE_SILPH),
    [LORELEI] = SCENE(LORELEI),
    [BRUNO] = SCENE(BRUNO),
    [AGATHA] = SCENE(AGATHA),
    [LANCE] = SCENE(LANCE),
    [KOICHI] = SCENE(KOICHI),
    [SLEEPER] = SCENE(SLEEPER),
    [GHOST_BOSS] = SCENE(GHOST_BOSS),
    [PROF_OAK] = SCENE(PROF_OAK),
    [ACE_M] = SCENE(ACE_M),
    [ACE_F] = SCENE(ACE_F),
    [BIRDS] = SCENE(BIRDS),
    [CHAMPION] = SCENE(CHAMPION),
    [FINAL_BOSS] = SCENE(FINAL_BOSS),
    [JB_FALKNER] = SCENE(JB_FALKNER),
    [JB_BUGSY] = SCENE(JB_BUGSY),
    [JB_WHITNEY] = SCENE(JB_WHITNEY),
    [JB_MORTY] = SCENE(JB_MORTY),
    [JB_CHUCK] = SCENE(JB_CHUCK),
    [JB_JASMINE] = SCENE(JB_JASMINE),
    [JB_PRYCE] = SCENE(JB_PRYCE),
    [JB_CLAIR] = SCENE(JB_CLAIR),
    [JB_WILL] = SCENE(JB_WILL),
    [JB_KOGA] = SCENE(JB_KOGA),
    [JB_BRUNO] = SCENE(JB_BRUNO),
    [JB_KAREN] = SCENE(JB_KAREN),
    [JB_ARCHER] = SCENE(JB_ARCHER),
    [JB_ARIANA] = SCENE(JB_ARIANA),
    [JB_PROTON] = SCENE(JB_PROTON),
    [JB_PETREL] = SCENE(JB_PETREL),
    [JB_EUSINE] = SCENE(JB_EUSINE),
    [JB_KIMONO_GIRLS] = SCENE(JB_KIMONO_GIRLS),
    [JB_SUDOWOODO] = SCENE(JB_SUDOWOODO),
    [JB_RED_GYARADOS] = SCENE(JB_RED_GYARADOS),
    [JB_SILVER] = SCENE(JB_SILVER),
    [JG_LANCE] = SCENE(JG_LANCE),
    [JG_TOWERS] = SCENE(JG_TOWERS),
    [JG_RED] = SCENE(JG_RED),
    [SCENE_JANINE] = SCENE(JANINE),
    [SCENE_BLUE_GYM] = SCENE(BLUE_GYM),
    [JG_OAK] = SCENE(PROF_OAK),
    [JG_SILVER] = SCENE(JB_SILVER),
};
#undef SCENE
