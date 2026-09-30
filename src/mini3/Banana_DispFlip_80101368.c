#include "ctx.h"

typedef struct SubA {
    u8 pad[0x5C];
} SubA;

typedef struct SubB {
    u8 pad[0x14];
} SubB;

typedef struct Struct80101368 {
    u8 unk0[0x80];
    void *unk80;
    u8 unk84;
    u8 pad85[7];
    SubA unk8C[2];
    SubB unk144[2];
} Struct80101368;

extern void func_80110F90(s32);
extern void DrawSync_8010886C(s32);
extern void PutDrawEnv_80108ED0(SubA *);
extern void func_8010909C(SubB *);
extern void DrawOTag_80108E60(void *);
extern void ClearOTag_80108C90(void *, s32);

void Banana_DispFlip_80101368(Struct80101368 *arg0) {
    void *ptr;

    func_80110F90(0);
    DrawSync_8010886C(0);
    PutDrawEnv_80108ED0(&arg0->unk8C[arg0->unk84]);
    func_8010909C(&arg0->unk144[arg0->unk84 ^ 1]);
    DrawOTag_80108E60(arg0->unk80);
    arg0->unk84 = (arg0->unk84 == 0);
    ptr = (u8 *)arg0 + (*(volatile u8 *)&arg0->unk84 << 6);
    arg0->unk80 = ptr;
    ClearOTag_80108C90(ptr, 0x10);
}
