#include "GSAPI/GSsysdolphin_baselib/baselib/debug.h"

#include <stdio.h>

#include <dolphin/os.h>

OSContext debug_context;

static ReportCallback reportCallback;
static PanicCallback panic_func;
static __io_proc logFunc;

static int report_func(__file_handle arg0, unsigned char* arg1, size_t* arg2,
                       __idle_proc arg3)
{
    if (reportCallback != NULL) {
        reportCallback(arg1, *arg2);
    }
    logFunc(arg0, arg1, arg2, arg3);
    return 0;
}

void HSD_LogInit(void)
{
    if (logFunc == NULL) {
        logFunc = stdout->write_fn;
    }
    stdout->write_fn = report_func;
    stdout->file_state.error = 0;
}

void __assert(const char* str, u32 arg1, const char* arg2)
{
    OSReport("assertion \"%s\" failed", arg2);
    HSD_Panic(str, arg1, "");
}

void HSD_Panic(const char* arg0, u32 line, const char* arg2)
{
    if (panic_func != NULL) {
        HSD_SaveContext();
        OSReport("%s in %s on line %d.\n", arg2, arg0, line);
        panic_func(&debug_context);
    }
    OSPanic(arg0, line, arg2);
}

void HSD_SetReportCallback(ReportCallback cb)
{
    reportCallback = cb;
}

void HSD_SetPanicCallback(PanicCallback cb)
{
    panic_func = cb;
}

asm void HSD_SaveContext(void)
{
    nofralloc

    mtsprg 0, r3
    lis r3, debug_context@ha
    addi r3, r3, debug_context@l
    stmw r0, 0x0(r3)
    mfsprg r4, 0
    stw r4, OS_CONTEXT_R3(r3)
    mfspr r4, GQR0
    stw r4, OS_CONTEXT_GQR0(r3)
    mfspr r4, GQR1
    stw r4, OS_CONTEXT_GQR1(r3)
    mfspr r4, GQR2
    stw r4, OS_CONTEXT_GQR2(r3)
    mfspr r4, GQR3
    stw r4, OS_CONTEXT_GQR3(r3)
    mfspr r4, GQR4
    stw r4, OS_CONTEXT_GQR4(r3)
    mfspr r4, GQR5
    stw r4, OS_CONTEXT_GQR5(r3)
    mfspr r4, GQR6
    stw r4, OS_CONTEXT_GQR6(r3)
    mfspr r4, GQR7
    stw r4, OS_CONTEXT_GQR7(r3)
    mfcr r4
    stw r4, OS_CONTEXT_CR(r3)
    mflr r4
    stw r4, OS_CONTEXT_LR(r3)
    mfctr r4
    stw r4, OS_CONTEXT_CTR(r3)
    mfxer r4
    stw r4, OS_CONTEXT_XER(r3)
    mfsrr0 r4
    stw r4, OS_CONTEXT_SRR0(r3)
    mfsrr1 r4
    stw r4, OS_CONTEXT_SRR1(r3)
    lhz r4, OS_CONTEXT_STATE(r3)
    ori r4, r4, 0x1
    sth r4, OS_CONTEXT_STATE(r3)
    b OSFillFPUContext
}
