#include "ctx.h"

typedef struct Arg80140714 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg80140714;

typedef struct Entity80140714 {
    u8 unk0[0x32];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Entity80140714;

typedef struct Blk80140714 {
    u8 unk0[0x8214];
    Entity80140714 *unk8214;
} Blk80140714;

extern Blk80140714 D_800EC410;
extern void Sound_PlaySEAt_80087AF8(s32, Entity80140714 *);
extern void func_80094C4C(s32, Entity80140714 *, void *);

s32 func_80140714(Arg80140714 *arg0) {
    Entity80140714 *ent;
    s16 type;
    s16 kind;

    ent = &D_800EC410.unk8214[arg0->unk4];
    type = arg0->unk2;
    if (type != 0) {
        if (type == 1) {
            kind = ent->unk32;
            if (kind == 0x55 || kind == 0xBD) {
                Sound_PlaySEAt_80087AF8(0x9C, ent);
            }
            func_80094C4C(arg0->unkA, ent, &arg0->unkE);
        }
    }
    return 0;
}
