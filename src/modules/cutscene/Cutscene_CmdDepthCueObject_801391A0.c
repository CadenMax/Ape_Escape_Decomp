#include "ctx.h"

typedef struct SubA {
    u8 pad0[8];
    u16 count;
} SubA;

typedef struct Ent {
    SubA *model;                        // model header (colour count at +8)
    s32 *colours;                       // the CVECTOR colours drawn; DpqColor writes the cued colours here
    u8 pad8[0x10];
    s32 *srcColours;                    // DpqColor input colours (Cutscene_CmdDepthCueObject: DpqColor(srcColours -> colours)); Cutscene_BindModel/BindRoomModel set it equal to colours, and Cutscene_BindObjects gives flag-0x10 copies (CutObjEntry.flags bit 4) private colours and srcColours buffers
} Ent;

typedef struct Arg0 {
    u8 pad0[3];
    u8 object;                          // packet byte 3: object index (Cutscene_GetObject_80139950)
} Arg0;

typedef struct Arg1 {
    u8 r;                               // far colour red (SetFarColor)
    u8 g;                               // far colour green (SetFarColor)
    u8 b;                               // far colour blue (SetFarColor)
    u8 pad3;
    s32 p;                              // DpqColor interpolation value p
} Arg1;

extern Ent *Cutscene_GetObject_80139950(s32);
extern void SetFarColor(s32, s32, s32);
extern void DpqColor(s32 *, s32, s32 *);

void Cutscene_CmdDepthCueObject_801391A0(Arg0 *cmd, Arg1 *args) {
    Ent *ent;
    s32 *a;
    s32 *b;
    s32 i;
    s32 count;
    s32 d;

    ent = Cutscene_GetObject_80139950(cmd->object);
    count = ent->model->count;
    SetFarColor(args->r, args->g, args->b);
    a = ent->srcColours;
    b = ent->colours;
    d = args->p;

    for (i = 0; i < count; i++) {
        DpqColor(a++, d, b++);
    }
}
