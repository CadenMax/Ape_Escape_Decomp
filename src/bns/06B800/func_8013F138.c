#include "ctx.h"

typedef struct Entity {
    u8 pad00[0x74];
    void *unk74;
    u8 pad78[0x7E - 0x78];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[0xB4 - 0x82];
    void *unkB4;
    u8 padB8[0xCA - 0xB8];
    s8 unkCA;
    u8 padCB[0xE4 - 0xCB];
} Entity;

extern Entity D_800E6A20_zako[];

extern void func_80072078(void *);
extern void func_8007CE24(void *);

void func_8013F138(Entity *arg0) {
    Entity *other;
    u8 temp;

    other = &D_800E6A20_zako[arg0->unkCA];
    temp = arg0->unk7E;
    if (((temp == 0x70) && (other->unk81 == 0)) || ((temp == 0x2C) && (arg0->unk81 == 0))) {
        func_80072078(arg0->unkB4);
        func_8007CE24(arg0->unk74);
    }
}
