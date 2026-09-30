#include "ctx.h"

typedef struct SourceEntry {
    u16 offset;
    u8 type, pad;
} SourceEntry;

typedef struct Archive {
    u8 count;
    char pad[3];
    SourceEntry entries[1];
} Archive;

typedef struct Model {
    char data[32];
} Model;

typedef struct Context {
    char pad0[0x1C];
    s32 flag;
    char pad20[4];
    s32 x, y, z;
} Context;

extern Model *D_8013B234;
extern Context D_800EC060;
extern char D_800E7980_viewMatrix[];
extern s32 D_8013AF98, D_8013AF9C;
extern s16 D_8013AF92, D_8013AF8E, D_8013AF90;
extern void Mem_Init_8008C0FC(void);
extern u8 *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(Model *, void *);
extern void func_8002FB10(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Room_ApplyFog_80032418(void);
extern void Matrix_Identity_8004639C(void *);

s32 MemCard_Init_80136D90(void) {
    Archive *archive = (Archive *)0x80154000;
    s16 count;
    s32 i;

    Mem_Init_8008C0FC();
    count = archive->count;
    D_8013B234 = (Model *)Mem_Smalloc_8008C17C(count * 32);
    for (i = 1; i <= count; i++) {
        if (((SourceEntry *)archive)[i].type == 2) {
            RoomModel_Bind_80015C54(&D_8013B234[i - 1],
                         (u32 *)archive + ((SourceEntry *)archive)[i].offset);
        }
    }
    func_8002FB10(0xA4);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060.x = 0;
    D_800EC060.y = 4096;
    D_800EC060.z = 4096;
    D_800EC060.flag = 0;
    Room_ApplyFog_80032418();
    Matrix_Identity_8004639C(D_800E7980_viewMatrix);
    D_8013AF98 = 0;
    D_8013AF9C = 16;
    D_8013AF92 = -1;
    D_8013AF8E = 0;
    D_8013AF90 = 30;
    return 0;
}
