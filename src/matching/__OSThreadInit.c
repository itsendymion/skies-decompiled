typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

typedef struct OSThread OSThread;

typedef struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
} OSThreadQueue;

struct OSThread {
    char context[0x2C8];
    u16 state;
    u16 attr;
    s32 suspend;
    s32 priority;
    s32 base;
    void *value;
    OSThreadQueue *queue;
    OSThread *next;
    OSThread *prev;
    OSThreadQueue queueJoin;
    void *mutex;
    OSThreadQueue queueMutex;
    OSThread *nextActive;
    OSThread *prevActive;
    void *stackBase;
    u32 *stackEnd;
};

extern OSThreadQueue RunQueue_803175D8[32];
extern void (*SwitchThreadCallback_80346890)(OSThread *, OSThread *);
extern volatile u32 RunQueueBits_80347980;
extern volatile u32 RunQueueHint_80347984;
extern u32 Reschedule_80347988;
extern char _stack_addr[];
extern char _stack_end[];

extern void OSInitThreadQueue(OSThreadQueue *queue);
extern void OSClearContext(void *context);
extern void OSSetCurrentContext(void *context);
extern void OSClearStack(u32 value);

void __OSThreadInit(void) {
    char *base = (char *)RunQueue_803175D8;
    OSThread *thread = (OSThread *)(base + 0x418);
    s32 prio;

    thread->state = 2;
    thread->attr = 1;
    thread->priority = thread->base = 16;
    thread->suspend = 0;
    thread->value = (void *)-1;
    thread->mutex = 0;
    OSInitThreadQueue(&thread->queueJoin);
    *(OSThread **)(base + 0x710) = 0;
    *(OSThread **)(base + 0x70C) = 0;

    *(OSThread **)0x800000D8 = thread;
    OSClearContext(thread->context);
    OSSetCurrentContext(thread->context);
    *(void **)(base + 0x71C) = _stack_addr;
    *(u32 **)(base + 0x720) = (u32 *)_stack_end;
    **(u32 **)(base + 0x720) = 0xDEADBABE;
    SwitchThreadCallback_80346890(*(OSThread **)0x800000E4, thread);
    *(OSThread **)0x800000E4 = thread;
    OSClearStack(0);

    RunQueueBits_80347980 = 0;
    RunQueueHint_80347984 = 0;
    for (prio = 0; prio <= 31; prio++) {
        OSInitThreadQueue((OSThreadQueue *)(base + prio * 8));
    }

    OSInitThreadQueue((OSThreadQueue *)0x800000DC);
    {
        OSThread **link = (OSThread **)0x800000DC;
        OSThread *tail = *++link;
        if (tail == 0) {
            *(OSThread **)0x800000DC = thread;
        } else {
            tail->nextActive = thread;
        }
        thread->prevActive = tail;
        thread->nextActive = 0;
        *link = thread;
    }
    OSClearContext(base + 0x730);
    Reschedule_80347988 = 0;
}
