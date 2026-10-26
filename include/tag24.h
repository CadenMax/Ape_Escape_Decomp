// tag24.h — the game's own 24-bit primitive-tag accessors (NOT from Sony's SDK).
//
// Every ordering-table insertion in this game is the same four instructions:
//
//     lwl  t, 2(ot)         t   = ot->addr, three bytes, left-justified in the register
//     sll  u, prim, 8
//     swl  u, 2(ot)         ot->addr   = prim
//     swl  t, 2(prim)       prim->addr = t
//
// Most sites on the disc are exactly that (a recount of asm/ finds 359 of 377 `lwl _, 2(_)`
// followed by sll/swl/swl, some of which may not be OT links); the rest interleave an
// unrelated load between the lwl and the sll, so these are separate asm
// statements the compiler schedules around, not one block. No compiler in the
// toolchain (native GCC 2.7.2 / 2.8.1, original PsyQ 4.1 / 4.3 / 4.4 CC1PSX) emits
// lwl/swl for the SDK's `addr:24` bitfield -- that compiles to and/or masks, which
// is what Screen_Darken_800469B0 (src/game/camera/camera.c) matches -- so the original code used some
// hand-written form (a macro is assumed), and this is the form that reproduces it. Added 2026-09-15.
//
// The operand kinds are fixed by two functions and cannot be changed freely:
//   - getaddr24 takes the pointer in a REGISTER. With a memory operand GCC folds
//     the +2 into the surrounding address arithmetic and the separate
//     `addiu v0, v0, 0x407C` of bns.000000:Cutscene_CmdSetStp_80138B48 disappears.
//   - setaddr24 exposes the byte at +2 as a MEMORY operand: in the sprite loop of
//     bns.0D8000:NoticeScreen_DrawGlyphText_80136BF8 the strength-reduced base register is prim+2, which
//     only a visible offset-2 access produces (with a register operand the base
//     becomes prim+14, the last field written). It also carries the pointer as an
//     extra register input; without it the register roles of the OT address in
//     Cutscene_CmdSetStp_80138B48 flip.
// Byte-identical on 000000:80138B48, 01D800:80137CA4, 02D000:80137CD0 and
// 0D8000:80136BF8. `ot` is the OT entry (or any P_TAG-headed primitive), `prim` the
// primitive being linked in front of it; getaddr24 returns the address left-shifted
// by 8, which is the representation setaddr24 stores.
//
// All three are `__asm__ volatile`. The stores were plain `__asm__` until
// 2026-09-24, and that let sched2 move the NEXT statement's arithmetic (a call's
// argument setup) up above the swl pair: bns.00E000 CardMenu_DrawSlotInfo_80138DD8 (202 words off)
// and CardMenu_DrawSlotCursor_80139588 (200+) match only with volatile stores, and every function
// already matched with this header rebuilt byte-identical with them (all images).
//
#define getaddr24(p) ({ u32 _v; __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_v) : "r"(p)); _v; })
#define setaddr24(p, addr) __asm__ volatile ("swl %1, %0" : "=m"(((u8 *)(p))[2]) : "r"(addr), "r"(p))
#define addPrim24(ot, prim) do { u32 _t = getaddr24(ot); setaddr24(ot, (u32)(prim) << 8); setaddr24(prim, _t); } while (0)

//  The same store WITHOUT the pointer as an extra register input. Some of the main
// EXE's packet builders (Radar_DrawFrame_80060354) keep the OT address in the register the
// plain memory operand gives it, and flip it with the extra input -- the opposite
// of Cutscene_CmdSetStp_80138B48 above. Two call sites, two source spellings of one macro; use
// this form only where it is what the target's register roles say.
//
#define setaddr24m(p, addr) __asm__ volatile ("swl %1, %0" : "=m"(((u8 *)(p))[2]) : "r"(addr))
#define addPrim24m(ot, prim) do { u32 _t = getaddr24(ot); setaddr24m(ot, (u32)(prim) << 8); setaddr24(prim, _t); } while (0)
