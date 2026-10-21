#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern u8 *D_800B4E24_roomModels;

extern void Mechanism_Trigger_8008FD10(s16, Mechanism *);
extern void Mechanism_SwapModel_80090F34(s16, s16, s16, s32);
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);

s32 TouchSwitch_Init_80090450(Mechanism *e) {
    s32 initState;
    s16 model;
    s32 cur;
    u16 id;
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    id = e->unk8;
    // sub-types 0x2A-0x2D (unk8): unkA != 0 starts it hit (triggers unkC); meshes unkE unhit / unk10 hit. Sub-types 0x2E-0x31: unkA is the start state 0/1/2, meshes unkE/unk10/unk12
    if ((u32) (id - 0x2A) < 4U) {
        if (e->unkA == 0) {
            cur = e->unkE;
            e->state = 0;
        } else {
            cur = e->unk10;
            Mechanism_Trigger_8008FD10(e->unkC, e);
            e->state = 1;
            obj->flags |= 0x8000;
        }

        Mechanism_SwapModel_80090F34(obj->model, cur, e->unkE, e->unk10);
    } else if ((u16) (id - 0x2E) < 4U) {
        initState = e->unkA;
        if (initState == 0) {
            cur = e->unkE;
            e->state = 0;
        } else if (initState == 1) {
            cur = e->unk10;
            Mechanism_Trigger_8008FD10(e->unkC, e);
            e->state = initState;
            obj->flags |= 0x8000;
        } else {
            cur = e->unk12;
            e->state = 2;
        }

        if (e->unkE >= 0 && e->unk10 >= 0 && e->unk12 >= 0) {
            model = obj->model;
            if (model >= 0) {
                RoomModel_BindFromTable_80015CE8(D_800B4E24_roomModels + (model << 5), cur);
            }
        }
    }

    return 0;
}
