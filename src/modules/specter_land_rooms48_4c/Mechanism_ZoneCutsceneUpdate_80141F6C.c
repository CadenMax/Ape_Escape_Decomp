#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct Unk80141F6C {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
} Unk80141F6C;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Cutscene_Request_8009B890(s32);

s32 Mechanism_ZoneCutsceneUpdate_80141F6C(Unk80141F6C *self) {
    s32 state;

    if (D_800EC410_game.gameMode != 0x13) {
        state = self->state;
        if (state != 4) {
            if (state >= 5) {
                return 0;
            }

            if (state >= 0) {
                if (D_800EC2A0_player.posX < -0xEFF) {
                    return 0;
                }

                if (D_800EC2A0_player.posY >= -0x5DC) {
                    return 0;
                }

                if (D_800EC2A0_player.posZ < -0x13FF) {
                    return 0;
                }

                self->state = 4;
                self->unk6 = 0;
                Sound_SetBGMVolume_80086488(2, 0x28);
                Cutscene_Request_8009B890(4);
                return 0;
            }
        } else {
            if (Cutscene_IsActive_8009B880() != 0) {
                return 0;
            }

            self->state = 5;
            Sound_SetBGMVolume_80086488(0, 0);
        }
    }

    return 0;
}
