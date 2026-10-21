#include "ctx.h"
#include "game.h"

typedef struct Arg {
    u8 pad0[0x2];
    s16 state;                          // Mechanism.state: 0 waits for Spike z >= -0x7FF, 1 plays cutscene 2 (Cutscene_Request_8009B890 sets D_800F5B60_cutsceneReq.scene), 2 waits for z, 3 waits for signaled, 4 plays cutscene 3, 5 done
    u8 pad4[0x2];
    s16 unk6;
    u8 pad8[0x6];
    s16 signaled;                       // set to 1 by Mechanism_Signal_8005B8A0 cmd 6 (ZakoAI_Type39_SignalFightEnd_8013E7A0, called as the type 0x39 zako is killed); state 3 waits for it
} Arg;

extern Game D_800EC410_game;
extern s32 D_800EC2CC_playerPosZ;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Sound_StartBGM_80087534(void);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Cutscene_Request_8009B890(s32);

s32 Mechanism_FightCutscenesUpdate_80140278(Arg *e) {
    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    switch (e->state) {
    case 0:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            e->state = 1;
            e->unk6 = 0;
            Sound_SetBGMVolume_80086488(2, 0x28);
            Cutscene_Request_8009B890(2);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            Sound_SetBGMVolume_80086488(0, 0);
            e->state = 3;
            e->signaled = 0;
        }
        break;
    case 2:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            e->state = 3;
            e->signaled = 0;
        }
        break;
    case 3:
        if (e->signaled != 0) {
            e->state = 4;
            Sound_StopAndUnload_800870A8(2);
            Cutscene_Request_8009B890(3);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            e->state = 5;
            Sound_StartBGM_80087534();
        }
        break;
    case 5:
        break;
    }

    return 0;
}
