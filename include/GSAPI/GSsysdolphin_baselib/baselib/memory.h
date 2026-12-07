#ifndef _memory_h_
#define _memory_h_

#include <GSAPI/GSsysdolphin_baselib/platform.h>

typedef struct _HSD_MemCallbacks { // 0x14 bytes
    void *(*alloc_func)(u32, u32, u32); // 0x0
    void (*free_func)(void *); // 0x4
    void (*clear_func)(); // 0x8
    u32 (*remain_func)(); // 0xC
    int (*own_func)(void *); // 0x10
} HSD_MemCallbacks;

typedef void *(*HSD_MemAllocFunc)(unsigned long, unsigned long, unsigned long);

void HSD_Free(void* ptr);
void* HSD_Alloc(u32);

#endif
