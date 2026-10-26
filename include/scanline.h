#ifndef SCANLINE_H
#define SCANLINE_H

// The scanline overlay of the scripted screens (*_DrawScanlines in the briefing, cutscene,
// new gadget and results overlays): every other screen line gets a two-colour line packet
// (GPU code 0x52, LINE_G2 semi-transparent) and then a draw-mode word. Each packet gets a
// fixed slot in the packet buffer, 0x78 and 0x30 bytes, more than the packet itself uses.
typedef struct ScanlineG2 {
    u8 tag[3];                  // 0x00 OT link (setaddr24)
    u8 len;                     // 0x03 packet length: 4
    union {
        u32 w;
        u8 b[4];                // b[3] the GPU code (0x52)
    } c0;                       // 0x04 colour of the left end

    s16 x0;                     // 0x08
    s16 y0;                     // 0x0A
    u32 c1;                     // 0x0C colour of the right end
    s16 x1;                     // 0x10
    s16 y1;                     // 0x12
    u8 pad14[0x64];             // 0x14 the rest of the packet's fixed buffer slot: never written, in retail or the 1999
                                //      prototype
} ScanlineG2;

typedef struct ScanlineMode {
    u8 tag[3];                  // 0x00 OT link (setaddr24)
    u8 len;                     // 0x03 packet length: 1
    u32 mode;                   // 0x04 draw-mode word (0xE1000240)
    u8 pad8[0x28];              // 0x08 the rest of the packet's fixed buffer slot: never written, in retail or the 1999
                                //      prototype
} ScanlineMode;

#endif
