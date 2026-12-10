typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct OSMutex OSMutex;
typedef struct OSMutexQueue OSMutexQueue;

typedef struct OSContextStorage {
    u8 registers[0x2C8];
} OSContextStorage;

struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
};

struct OSMutex {
    OSThreadQueue queue;
    OSThread *thread;
    s32 count;
    OSMutex *next;
    OSMutex *prev;
};

struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
};

struct OSThread {
    OSContextStorage context;
    u16 state;
    u16 attributes;
    s32 suspend;
    s32 priority;
    s32 base_priority;
    void *exit_value;
    OSThreadQueue *current_queue;
    OSThread *next;
    OSThread *previous;
    OSThreadQueue join_queue;
    OSMutex *waiting_mutex;
    OSMutexQueue owned_mutexes;
};

extern void fn_80238354(OSThreadQueue *queue);

void fn_802360F0(OSThread *thread) {
    OSMutex *mutex;

    while (thread->owned_mutexes.head != 0) {
        OSMutex *next;

        mutex = thread->owned_mutexes.head;
        next = mutex->next;
        if (next == 0) {
            thread->owned_mutexes.tail = 0;
        } else {
            next->prev = 0;
        }
        thread->owned_mutexes.head = next;
        mutex->count = 0;
        mutex->thread = 0;
        fn_80238354(&mutex->queue);
    }
}
