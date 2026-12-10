typedef unsigned int u32;
typedef int s32;

typedef struct OSResetFunctionInfo OSResetFunctionInfo;
struct OSResetFunctionInfo {
    s32 (*func)(s32 final);
    u32 priority;
    OSResetFunctionInfo *next;
    OSResetFunctionInfo *prev;
};

typedef struct OSResetFunctionQueue {
    OSResetFunctionInfo *head;
    OSResetFunctionInfo *tail;
} OSResetFunctionQueue;

extern OSResetFunctionQueue ResetFunctionQueue_80347958;
extern s32 __OSSyncSram(void);

s32 fn_802363C8(s32 final)
{
    OSResetFunctionInfo *info;
    s32 error = 0;

    for (info = ResetFunctionQueue_80347958.head; info; info = info->next) {
        error |= !info->func(final);
    }
    error |= !__OSSyncSram();
    if (error) {
        return 0;
    }
    return 1;
}
