// minigame_pad.h: the pad actuator buffer MINI1.EXE (D_80179C28_padAct) and MINI2.EXE (D_8016A468_padAct) each carry,
// two per port, filled by twin code. Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef MINIGAME_PAD_H
#define MINIGAME_PAD_H

// A pad's actuator buffer (8 bytes): PadSetAct points at smallMotor (2 bytes) for a DualShock (PadGetState 6) pad and
// at unk1 (3 bytes) for a PadGetState 2 pad (Ski_UpdatePads_8011F930, Boxing_PollPads_80113448). The PadSetActAlign
// table (00 01 FF ..) puts actuator 0, the small motor, in the first byte and actuator 1, the large one, in the second.
typedef struct MinigamePadAct {
    u8 unk0;                // 0x0 1 at start
    u8 unk1;                // 0x1 0x40 at start
    u8 smallMotor;          // 0x2 on / off: 0 / 1 (Ski_UpdateRumble_8011F6B0's patterns, Boxing_UpdateVibration_80113188)
    u8 largeMotor;          // 0x3 a level (0x60..0xC0 in MINI1, up to 0xFF in MINI2)
    u8 unk4;                // 0x4 0 at start (MINI1 clears 4 and 5 as one halfword)
    u8 unk5;                // 0x5 0 at start
    u8 pad6[2];             // 0x06 the end of the actuator buffer PadSetAct gets; neither the game nor the 1999
                            //      prototype touches it by name
} MinigamePadAct;

#endif // MINIGAME_PAD_H
