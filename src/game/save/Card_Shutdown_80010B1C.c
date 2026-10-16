#include "ctx.h"

void Card_Shutdown_80010B1C(void) {
    MemCardStop();
    MemCardEnd();
}
