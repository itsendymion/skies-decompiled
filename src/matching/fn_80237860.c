typedef int s32;

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

struct OSMutex {
    OSThread *thread;
    char pad_4[0xC];
    OSMutex *next;
};

struct OSThread {
    char pad_0[0x2D0];
    s32 priority;
    s32 basePriority;
    char pad_2D8[0x1C];
    OSMutex *mutexQueue;
};

s32 fn_80237860(OSThread *thread) {
    s32 priority = thread->basePriority;
    OSMutex *mutex = thread->mutexQueue;

    while (mutex != 0) {
        OSThread *owner = mutex->thread;

        if (owner != 0 && owner->priority < priority) {
            priority = owner->priority;
        }

        mutex = mutex->next;
    }

    return priority;
}
