#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6; // 0x06
    s16 unk8; // 0x08
    s16 startState;                     // start state: 0 = state 0 (mesh0 bound); nonzero = state 1 (target triggered, mesh1 bound); it is the restored saved state (Mechanisms_RestoreStates_8005AF6C writes it on re-entry) (seen in PCSX-Redux, in-game tests round 14)
    s16 target;                         // entry triggered by the first touch
    s16 mesh0;                          // mesh bound in state 0 (RoomModel_BindFromTable index); no bind unless mesh0 and mesh1 are both >= 0
    s16 mesh1;                          // mesh bound in state 1 (RoomModel_BindFromTable index); no bind unless mesh0 and mesh1 are both >= 0
} Arg0;

extern Game D_800EC410_game;

extern void Mechanism_Trigger_8008FD10(s32, Arg0 *);
extern void Mechanism_SwitchSetModel_80140404(s32, s32, s32, s32);
extern void Mechanism_SwitchOffsetPos_80140454(Arg0 *, RoomObj *, s32);

s32 Mechanism_ShiftSwitchInit_801402A0(Arg0 *e) {
    RoomObj *obj;
    s32 idx;

    obj = D_800EC410_game.roomObjs + e->roomObj;

    if (e->startState == 0) {
        idx = e->mesh0;
        e->state = 0;
    } else {
        idx = e->mesh1;
        Mechanism_Trigger_8008FD10(e->target, e);
        e->state = 1;
    }

    Mechanism_SwitchSetModel_80140404(obj->model, idx, e->mesh0, e->mesh1);
    Mechanism_SwitchOffsetPos_80140454(e, obj, 0x80);
    return 0;
}
