#include "ctx.h"
#include "player.h"

typedef struct UnkHeader {
    u16 unk0;
    u16 unk2;
    u16 framesOfs;                      // 0x04 word offset of the frame data
    u16 unk6;
    u16 statesOfs;                      // 0x08 word offset of the state table
    u16 unkA;
    u16 transitionsOfs;                 // 0x0C word offset of the transition list
    u16 unkE;
    u16 scriptOfs;                      // 0x10 word offset of the state script
    u16 unk12;
    u16 modelOfs;                       // 0x14 word offset of the model data
    u16 unk16;
    u16 animDataOfs;                    // 0x18 word offset of the object's animation data
} UnkHeader;

typedef struct UnkB4E30 {
    void *frames;                       // 0x00 animation frame data (PlayerAnimSet.frames; copied to Player.animData)
    void *states;                       // 0x04 state table (PlayerAnimSet.states)
    void *transitions;                  // 0x08 transition list (PlayerAnimSet.transitions)
    void *script;                       // 0x0C state script (PlayerAnimSet.script)
    u8 obj[0x18];                       // 0x10 start of the idle model's object header (model at +0x10, boneMats +0x24, animData +0x28, pos +0x34, animFrame +0x6C)
    void *animData;                     // 0x28 object +0x18: animation data
} UnkB4E30;

extern UnkB4E30 *D_800B4E30_idleAnim;
extern Player D_800EC2A0_player;
extern PlayerAnimSet D_800F4EA0_playerAnimSets[];

extern void Model_Bind_80015AE0(void *, void *);

// Installs the CD-loaded idle-animation file (Player_SetMode(10) passes D_800B4E30_idleAnim->unk80): section offsets +4..+0x18 into D_800B4E30_idleAnim and D_800F4EA0_playerAnimSets[10]; NULL clears D_800B4E30_idleAnim, idleAnimQueued, idleAnimReady and idleTimer.
void Player_SetIdleAnim_80032AFC(UnkHeader *file) {
    void *temp;

    if (file == 0) {
        D_800B4E30_idleAnim = 0;
        D_800EC2A0_player.idleAnimQueued = 0;
        D_800EC2A0_player.idleAnimReady = 0;
        D_800EC2A0_player.idleTimer = 0;
        return;
    }

    temp = (u32 *)file + file->framesOfs;
    D_800B4E30_idleAnim->frames = temp;
    D_800F4EA0_playerAnimSets[10].frames = (s32)temp;
    temp = (u32 *)file + file->statesOfs;
    D_800B4E30_idleAnim->states = temp;
    D_800F4EA0_playerAnimSets[10].states = temp;
    temp = (u32 *)file + file->transitionsOfs;
    D_800B4E30_idleAnim->transitions = temp;
    D_800F4EA0_playerAnimSets[10].transitions = (s32)temp;
    temp = (u32 *)file + file->scriptOfs;
    D_800B4E30_idleAnim->script = temp;
    D_800F4EA0_playerAnimSets[10].script = (s32)temp;
    Model_Bind_80015AE0(D_800B4E30_idleAnim->obj, (u32 *)file + file->modelOfs);
    D_800B4E30_idleAnim->animData = (u32 *)file + file->animDataOfs;
}
