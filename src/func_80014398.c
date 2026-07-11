/* func_80014398 - verified byte-identical */
typedef struct {
    unsigned short unk0; /* cleared by func_80014398 */
    unsigned short unk2;
    unsigned short unk4; /* mode flags, set by func_80014260 */
    unsigned short unk6;
    unsigned short unk8;
    unsigned short unkA;
    unsigned short unkC;
    unsigned short unkE;
} UnkPad16; /* 16 bytes; D_800B4D04 points to 3 of these (pad/controller slots) */

extern UnkPad16 *D_800B4D04;

int func_80014398(int arg) {
    int idx = arg & 0xFFFF;

    if (idx >= 3) {
        return 0;
    }
    D_800B4D04[idx].unk0 = 0;
    return 1;
}
