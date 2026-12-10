typedef unsigned int u32;

typedef struct OSResetFunctionInfo OSResetFunctionInfo;
struct OSResetFunctionInfo {
    int (*func)(int final);
    u32 priority;
    OSResetFunctionInfo *next;
    OSResetFunctionInfo *prev;
};

typedef struct OSResetFunctionQueue {
    OSResetFunctionInfo *head;
    OSResetFunctionInfo *tail;
} OSResetFunctionQueue;

extern OSResetFunctionQueue ResetFunctionQueue_80347958;

void OSRegisterResetFunction(OSResetFunctionInfo *info)
{
    OSResetFunctionInfo *prev;
    OSResetFunctionInfo *next;

    for (next = ResetFunctionQueue_80347958.head;
         next != 0 && next->priority <= info->priority;
         next = next->next) {
    }

    if (next == 0) {
        prev = ResetFunctionQueue_80347958.tail;
        if (prev == 0) {
            ResetFunctionQueue_80347958.head = info;
        } else {
            prev->next = info;
        }
        info->prev = prev;
        info->next = 0;
        ResetFunctionQueue_80347958.tail = info;
    } else {
        info->next = next;
        prev = next->prev;
        next->prev = info;
        info->prev = prev;
        if (prev == 0) {
            ResetFunctionQueue_80347958.head = info;
        } else {
            prev->next = info;
        }
    }
}
