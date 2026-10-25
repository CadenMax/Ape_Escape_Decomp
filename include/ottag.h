// ottag.h: the 4-byte ordering-table tag, the word that links the game's primitives (not a Sony type).
// Layout facts only: it is the first word of Sony's P_TAG (libgpu.h), the next primitive's address in the
// low 24 bits and the packet's length in words in the top 8, accessed as bitfields (and/or masks, not the
// lwl/swl link of tag24.h). An ordering-table entry is this word alone, so an OT is an array of them and
// the game block's u32 ot[] reads as one through a pointer; a primitive starts with one, as its `tag`.
// libgpu.h's P_TAG also carries the code word (8 bytes), so it cannot be an OT element.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef OTTAG_H
#define OTTAG_H

typedef struct OtTag {
    u32 addr : 24;                      // the next primitive's address (low 24 bits); 0xFFFFFF ends the list
    u32 len : 8;                        // the primitive's length in words, after this one
} OtTag;

#endif // OTTAG_H
