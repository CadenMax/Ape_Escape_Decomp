#include "ctx.h"

typedef struct {
    s16 x;                              // window x
    s16 y;                              // window y
    void *items;                        // item array (0x24-byte rows, flags 0 ends)
} Struct8005C9D4;

typedef struct {
    u16 flags;                          // 0 ends the list, 0x8000 selectable, 0x6000 has a value column
    s16 unk2;
    void *name;                         // row label
    s32 unk8[7];
} Struct7D338Item;

typedef struct {
    Struct8005C9D4 hdr;
    s16 w;                              // window width
    s16 h;                              // window height
    s8 mode;                            // 0 skipped, 1 has a selectable row and takes input, 2 no selectable row (display only)
    s8 drawState;                       // 2 = draw the background and border next pass, then 1; while nonzero the window rect (openH rows) is copied in VRAM from the drawing area to the display area (SetDrawMove) and the row names redrawn; 0 once openH reaches h; an item callback returning 1 sets it back to 1
    s8 itemCount;                       // rows up to the 0-flag terminator
    s8 cursor;                          // selected row index, -1 if none is selectable
    s16 frame;                          // counts up every pass, drives the animations
    s16 age;                            // frames since the window was added, saturates at 0xFFFE; while < 0x15 the window is drawn even when unfocused and the corner sprite animates
    s16 openH;                          // height revealed so far; grows by openSpeed up to h
    s16 openSpeed;                      // opening step: starts h/4 (min 16), decays *9/10 to min 2
    s16 textX;                          // row text x offset from the window x (0x11, +0x12 when a row is selectable)
    s16 textY;                          // first row y offset from the window y (0xF); rows are 10 px apart
    s16 cursorScale;                    // ScaleMatrix scale of the cursor model (0x5C2)
    s8 linkedWindow;                    // index of the extra window opened over D_800B22B0_linkedWindowItems (one 0x2006 row) for a 0x8003 sub-window, -1 = none; when opened it gets redraw = 1 and shownValue = items[0].initValue, on each d-pad repeat tick redraw = 1 and shownValue = items[cursor].initValue
    s8 redraw;                          // 1 = draw the rows this pass even when the window is not focused; cleared after a pass with drawState 0
    s16 unk20;
    s16 cursorX;                        // screen x of the cursor model
    s16 cursorY;                        // screen y of the cursor row
    s16 unk26;
    s32 shownValue;                     // the number a 0x2006 row prints; copied from items[0].initValue (on open) or items[cursor].initValue (d-pad repeat) of the window whose linkedWindow is this one
} Struct800F5330;

extern u16 D_800BF020_debugWindowCount;
extern u16 D_800BF022_debugFocusWindow;
extern Struct800F5330 D_800F5330_debugWindows[];
extern s32 DebugMenu_TextLen_8007D30C(void *);

// Opens a debug-menu window {x, y, items} and returns its index (-1 when 6 windows are already open).
s32 DebugMenu_AddWindow_8007D338(Struct8005C9D4 *def) {
    Struct800F5330 *win;
    Struct7D338Item *item;
    s32 max;
    s32 w;
    s16 h;
    s32 q;

    item = def->items;
    max = 0;

    if (D_800BF020_debugWindowCount >= 6) {
        return -1;
    }

    win = &D_800F5330_debugWindows[D_800BF020_debugWindowCount];
    win->hdr = *def;
    win->mode = 1;
    win->drawState = 2;
    win->textX = 0x11;
    win->textY = 0xF;
    win->linkedWindow = -1;
    win->cursor = -1;
    win->age = 0;
    win->frame = 0;
    win->redraw = 0;
    win->cursorScale = 0x5C2;
    win->itemCount = 0;

    while (item->flags != 0) {
        w = DebugMenu_TextLen_8007D30C(item->name);

        if (item->flags & 0x6000) {
            w += 5;
        }

        if (max < w) {
            max = w;
        }

        if (win->cursor == -1 && (item->flags & 0x8000)) {
            win->cursor = win->itemCount;
        }

        item++;
        win->itemCount++;
    }

    if (win->cursor == -1) {
        win->mode = 2;
    } else {
        win->textX += 0x12;
        D_800BF022_debugFocusWindow = D_800BF020_debugWindowCount;
    }

    win->cursorX = win->hdr.x + win->textX;
    win->cursorY = win->hdr.y + win->textY;
    win->w = win->textX + (max + 1) * 8;
    h = (win->textY + win->itemCount * 5) * 2 - 5;
    win->h = h;
    if (win->hdr.y + h >= 0xF0) {
        win->hdr.y -= (win->hdr.y + h) - 0xE8;
    }

    win->openH = 0;
    q = win->h / 4;
    win->openSpeed = q;

    if (q < 0x10) {
        win->openSpeed = 0x10;
    }

    D_800BF020_debugWindowCount++;
    return D_800BF020_debugWindowCount - 1;
}
