#include "ctx.h"

extern short D_801391A8_page;
extern int MonkeyBook_ListPage_801374DC(void);
extern void MonkeyBook_DetailPage_801378C4(void);

int MonkeyBook_Update_80137470(void) {
    switch (D_801391A8_page) {
    case 0:
        break;
    case 1:
        if (MonkeyBook_ListPage_801374DC() < 0) {
            return -1;
        }
        break;
    case 2:
        MonkeyBook_DetailPage_801378C4();
        break;
    }

    return 0;
}
