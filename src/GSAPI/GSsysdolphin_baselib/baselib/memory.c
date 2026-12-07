#include "GSAPI/GSsysdolphin_baselib/baselib/memory.h"

#include <GSAPI/GSsysdolphin_baselib/platform.h>

#include "GSAPI/GSsysdolphin_baselib/baselib/debug.h"
#include <dolphin/os/OSAlloc.h>

HSD_MemCallbacks __mem_cb;

void _HSD_MemSetCallbacks(HSD_MemCallbacks* callbacks, int size)
{
    HSD_ASSERT(19, size == sizeof(__mem_cb));
    __mem_cb.alloc_func = callbacks->alloc_func;
    __mem_cb.free_func = callbacks->free_func;
}

int _HSD_MemCheckOwn(void* ptr)
{
    return __mem_cb.own_func(ptr);
}

void HSD_Free(void* ptr)
{
    __mem_cb.free_func(ptr);
}

void* HSD_Alloc(u32 size)
{
    return __mem_cb.alloc_func(size, 32, 0);
}
