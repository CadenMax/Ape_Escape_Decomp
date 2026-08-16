#include "ctx.h"

typedef struct {
    u8 pad0[0x46];
    u8 unk46;
    u8 pad47[0x19];
    s32 unk60;
    s32 unk64;
    u16 unk68;
    u16 unk6A;
} Struct800E6990;

typedef struct {
    u8 pad0[0x26];
    s8 unk26;
    u8 pad27[2];
    u8 unk29;
} Struct800B8D80;

extern Struct800E6990 D_800E6990;
extern Struct800B8D80 D_800B8D80;
extern u8 D_800A4E90[];

extern void func_800A3800(u8 *);
extern void func_8004D154(s32);
extern void func_8005DD58(void);

void func_8004D3BC(s32 arg0) {
    if (arg0 >= (s32)D_800E6990.unk68) {
        func_800A3800(D_800A4E90);
        return;
    }
    D_800E6990.unk46 = 0;
    func_8004D154(D_800E6990.unk60 + (arg0 * 32));
    D_800B8D80.unk29 = 0;
    D_800B8D80.unk26 = arg0;
    func_8005DD58();
}
