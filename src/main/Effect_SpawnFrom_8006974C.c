#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16_80069944;

typedef struct {
    u8 unk0[0x54];
} Struct800B1CB4;

extern u16 D_800AE9D0_rand1;
extern Struct800B1CB4 D_800B1CB4[];

extern void Effect_SpawnOne_8006968C(s32 a0, void *a1, void *a2);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_SpawnGlow_8006EDD8(void *a0, s32 a1, s32 a2, s32 a3);

// Effect ids < 0x100 start one particle (Effect_SpawnOne); ids >= 0x100 are
// composites from arg3: a list of {particle, height offset, count + random count}.
void Effect_SpawnFrom_8006974C(s32 arg0, Vec3s16_80069944 *arg1, void *arg2, s16 **arg3) {
    Vec3s16_80069944 sp;
    s16 *p;
    u16 cmd;
    s32 count;
    s32 idx;
    s32 a;
    s32 b;
    s32 c;

    if (arg0 < 0x100) {
        Effect_SpawnOne_8006968C(arg0, arg1, arg2);
        return;
    }

    if (arg0 < 0x1C8) {
        p = arg3[arg0 - 0x100];
    } else {
        p = arg3[arg0 - 0x1C8];
    }

    cmd = *p++;
    while (cmd != 0) {
        sp.x = arg1->x;
        sp.y = arg1->y + *p;
        sp.z = arg1->z;
        p++;
        switch (cmd) {
        default:
            count = *p++;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            count += ((s32)(D_800AE9D0_rand1 >> 8) * *p++) >> 8;
            while (count > 0) {
                Effect_SpawnOne_8006968C(cmd, &sp, arg2);
                count--;
            }
            break;
        case 0x32:
            idx = *p++;
            b = *p++;
            c = *p++;
            Effect_SpawnRings_800702E4(&sp, &D_800B1CB4[idx], b, c, 0);
            break;
        case 0x33:
            a = *p++;
            b = *p++;
            c = *p++;
            Effect_SpawnGlow_8006EDD8(&sp, a, b, c);
            break;
        }
        cmd = *p++;
    }
}
