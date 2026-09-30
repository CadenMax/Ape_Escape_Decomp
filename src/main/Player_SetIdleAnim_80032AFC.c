#include "ctx.h"
#include "player.h"

typedef struct UnkHeader {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
} UnkHeader;

typedef struct UnkB4E30 {
    void *unk0;
    void *unk4;
    void *unk8;
    void *unkC;
    u8 unk10[0x18];
    void *unk28;
} UnkB4E30;

extern UnkB4E30 *D_800B4E30_idleAnim;
extern Player D_800EC2A0_player;
extern PlayerAnimSet D_800F4EA0_playerAnimSets[];

extern void Model_Bind_80015AE0(void *, void *);

// // Installs the CD-loaded idle-animation file (Player_SetMode(10) passes D_800B4E30_idleAnim->unk80): section offsets +4..+0x18 into D_800B4E30_idleAnim and D_800F4EA0_playerAnimSets[10]; NULL clears D_800B4E30_idleAnim, idleAnimQueued, idleAnimReady and idleTimer.
void Player_SetIdleAnim_80032AFC(UnkHeader *file) {
    void *temp;

    if (file == 0) {
        D_800B4E30_idleAnim = 0;
        D_800EC2A0_player.idleAnimQueued = 0;
        D_800EC2A0_player.idleAnimReady = 0;
        D_800EC2A0_player.idleTimer = 0;
        return;
    }

    temp = (u32 *)file + file->unk4;
    D_800B4E30_idleAnim->unk0 = temp;
    D_800F4EA0_playerAnimSets[10].frames = (s32)temp;
    temp = (u32 *)file + file->unk8;
    D_800B4E30_idleAnim->unk4 = temp;
    D_800F4EA0_playerAnimSets[10].states = temp;
    temp = (u32 *)file + file->unkC;
    D_800B4E30_idleAnim->unk8 = temp;
    D_800F4EA0_playerAnimSets[10].transitions = (s32)temp;
    temp = (u32 *)file + file->unk10;
    D_800B4E30_idleAnim->unkC = temp;
    D_800F4EA0_playerAnimSets[10].script = (s32)temp;
    Model_Bind_80015AE0(D_800B4E30_idleAnim->unk10, (u32 *)file + file->unk14);
    D_800B4E30_idleAnim->unk28 = (u32 *)file + file->unk18;
}
