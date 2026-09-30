typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    short unk4;
    short unk6;
} UnkBAE38;

extern UnkBAE38 D_800BAE38_waterFx;
extern int D_800EC398_playerColourTarget;

// // Starts the hurt effect of kind n (D_800BAE38_waterFx.unk2 = n, unk6 = 50 frames); kind 1 sets colourTarget D_800EC398_playerColourTarget to 0xFF0000, kinds 2/3 to 0. From Player_HandleContact (0x300 -> 1, 0x200 -> 2, 0x400 -> 3) and Player_Update's hazard surfaces 1-3.
void Player_StartHurtEffect_8006C348(int arg0) {
    UnkBAE38 *p = &D_800BAE38_waterFx;

    p->unk2 = arg0;
    p->unk6 = 0x32;
    switch (arg0) {
    case 2:
    case 3:
        D_800EC398_playerColourTarget = 0;
        break;
    case 1:
        D_800EC398_playerColourTarget = 0xFF0000;
        break;
    default:
        arg0 = 0;
        break;
    }
}
