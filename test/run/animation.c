#include "global.h"
#include "battle_anim_wait.h"
#include "sprite.h"
#include "test/test.h"

TEST("Battle animation waits: a stalled sprite finishes without ending a sibling or its other sequence")
{
    struct Sprite *a = &gSprites[0];
    struct Sprite *b = &gSprites[1];
    ResetSpriteData();
    for (u32 i = 1; i < 32; i++)
        EXPECT(!BattleAffineAnimFinished(a, 32));
    EXPECT(BattleAffineAnimFinished(a, 32));
    EXPECT(BattleAffineAnimFinished(a, 32));
    EXPECT(!BattleAffineAnimFinished(b, 32));
    EXPECT(!BattleFrameAnimFinished(a));
    StartSpriteAffineAnim(a, 0);
    EXPECT(!BattleAffineAnimFinished(a, 32));
}

TEST("Battle animation waits: normal completion is immediate and replay gets a fresh timeout")
{
    struct Sprite *sprite = &gSprites[0];
    ResetSpriteData();
    sprite->animEnded = TRUE;
    EXPECT(BattleFrameAnimFinished(sprite));
    StartSpriteAnim(sprite, 0);
    for (u32 i = 1; i < BATTLE_ANIM_WAIT_LIMIT; i++)
        EXPECT(!BattleFrameAnimFinished(sprite));
    EXPECT(BattleFrameAnimFinished(sprite));
    StartSpriteAnim(sprite, 0);
    EXPECT(!BattleFrameAnimFinished(sprite));
    ResetSpriteData();
    EXPECT(!BattleFrameAnimFinished(sprite));
}
