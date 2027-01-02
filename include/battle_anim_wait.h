#ifndef GUARD_BATTLE_ANIM_WAIT_H
#define GUARD_BATTLE_ANIM_WAIT_H

// Shared callbacks can play many sequences. Allow three seconds of active
// waiting for those, with shorter limits for effects of known duration.
#define BATTLE_ANIM_WAIT_LIMIT 180

bool32 BattleFrameAnimFinished(struct Sprite *sprite);
bool32 BattleAffineAnimFinished(struct Sprite *sprite, u8 limit);

#endif
