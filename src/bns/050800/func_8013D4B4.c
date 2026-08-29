#include "ctx.h"

typedef struct Unk88 {
    char pad0[0x14];
    u16 unk14;
} Unk88;

typedef struct Entity {
    char pad0[0x50];
    /* 0x50 */ u32 unk50;
    char pad54[0x80 - 0x54];
    /* 0x80 */ u8 unk80;
    char pad81[0x88 - 0x81];
    /* 0x88 */ Unk88 *unk88;
} Entity;

extern void func_80052600(void);
extern void func_80052884(Entity *);

void func_8013D4B4(Entity *arg0) {
    if (arg0->unk80 != 1 && (arg0->unk50 >> 28) == 0xB) {
        *(u8 *)((u8 *)arg0 + 0xCE) = 3;
        *(u8 *)((u8 *)arg0 + 0x7F) = 5;
        *(u16 *)((u8 *)arg0 + 0x5C) = arg0->unk88->unk14;
        func_80052600();
        func_80052884(arg0);
    }
}
