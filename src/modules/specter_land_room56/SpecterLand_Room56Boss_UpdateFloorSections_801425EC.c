#include "ctx.h"
#include "room56boss.h"

extern Room56BossFloorSection D_80145430_floorSections[];
extern u16 D_800AE9D0_rand1;

extern void Mechanism_Signal_8005B8A0(s32, s32, s32);
extern void SpecterLand_Room56Boss_DropFloorPiece_80142924(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void SpecterLand_Room56Boss_UpdateFloorSections_801425EC(void) {
    SVECTOR v;
    Room56BossFloorSection *e;
    s32 i;
    s32 k;

    for (i = 0, e = D_80145430_floorSections; i < 3; i++, e++) {
        switch (e->state) {
        case 0:
            if (--e->brokenTimer == 0) {
                e->state = 3;
                e->blink = 0x1E;
            }
            break;
        case 1:
            break;
        case 2:
            if (--e->blink == 0) {
                Mechanism_Signal_8005B8A0(9, i + 1, 3);
                e->state = 0;
                e->brokenTimer = 0xB4;

                switch (i) {
                case 0:
                    for (k = 6; k < 12; k++) {
                        SpecterLand_Room56Boss_DropFloorPiece_80142924(k);
                    }
                    break;
                case 1:
                    for (k = 0; k < 3; k++) {
                        SpecterLand_Room56Boss_DropFloorPiece_80142924(k);
                    }
                    break;
                case 2:
                    for (k = 3; k < 6; k++) {
                        SpecterLand_Room56Boss_DropFloorPiece_80142924(k);
                    }
                    break;
                }

                Sound_PlaySE_800878D0(0x6C);
            } else {
                Mechanism_Signal_8005B8A0(9, i + 1, e->blink & 1);

                for (k = 0; k < 4; k++) {
                    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                    v.vx = e->x + ((D_800AE9D0_rand1 >> 8) - 0x80) * 12;
                    v.vy = e->y;
                    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                    v.vz = e->z + ((D_800AE9D0_rand1 >> 8) - 0x80) * 12;
                    Effect_Spawn_80069918(6, &v);
                }
            }
            break;
        case 3:
            if (--e->blink == 0) {
                Mechanism_Signal_8005B8A0(9, i + 1, 0);
                e->state = 1;
            } else {
                Mechanism_Signal_8005B8A0(9, i + 1, (e->blink & 1) | 2);
            }
            break;
        }
    }
}
