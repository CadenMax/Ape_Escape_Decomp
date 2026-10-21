#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s32 D_800EC310_playerStateFlags;

extern s32 Save_ProgressByte_8009648C(s32);
extern void Mechanism_Trigger_8008FD10(s16, Mechanism *);
extern void Sound_SetBGMVolume_80086488(s32, s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Cutscene_Request_8009B890(s32);

s32 Mechanism_ProgressCutsceneUpdate_8013D0FC(Mechanism *self) {
    s32 r;
    s32 r2;
    s32 f;
    RoomObj *obj;

    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    switch (self->state) {
    case 0:
        r = Save_ProgressByte_8009648C(5);
        if (r != 5) {
            return 0;
        }

        if (Save_ProgressByte_8009648C(4) != r) {
            return 0;
        }

        if (D_800EC410_game.transitionReq.b != 3) {
            return 0;
        }

        f = D_800EC310_playerStateFlags & 0xF0;
        if (f != 0x10 && f != 0x20 && f != 0x30) {
            return 0;
        }

        self->state = 1;
        self->unk6 = 0;
        obj = &D_800EC410_game.roomObjs[self->roomObj];
        obj->flags |= 0x8000;
        Sound_SetBGMVolume_80086488(2, 0x28);
        Cutscene_Request_8009B890(6);
        return 0;
    case 1:
        if (Cutscene_IsActive_8009B880() != 0) {
            return 0;
        }

        Sound_SetBGMVolume_80086488(0, 0);
        self->state = 3;
        break;
    case 2:
    case 3:
    case 4:
        r2 = Save_ProgressByte_8009648C(8);
        if (r2 != 5) {
            return 0;
        }

        self->state = r2;
        Mechanism_Trigger_8008FD10(self->unkE, self);
        Mechanism_Trigger_8008FD10(self->unk10, self);
        break;
    case 5:
        break;
    }

    return 0;
}
