typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    short unk4;
    short unk6;
} UnkBAE38;

extern UnkBAE38 D_800BAE38;
extern int D_800EC398;

// // Starts a hit flash of kind n (D_800BAE38.unk2 = n, unk6 = 50 frames); kind 1 sets colourTarget (D_800EC398) to 0xFF0000, kinds 2/3 to 0. Player_HandleContact: 0x300 -> 1 (SE 0x34), 0x200 -> 2 (SE 0x33), 0x400 -> 3 (SE 0x35).
void func_8006C348(int arg0) {
    UnkBAE38 *p = &D_800BAE38;

    p->unk2 = arg0;
    p->unk6 = 0x32;
    switch (arg0) {
    case 2:
    case 3:
        D_800EC398 = 0;
        break;
    case 1:
        D_800EC398 = 0xFF0000;
        break;
    default:
        arg0 = 0;
        break;
    }
}
