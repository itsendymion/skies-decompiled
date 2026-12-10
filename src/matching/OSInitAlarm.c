typedef void (*OSExceptionHandler)(void);

typedef struct AlarmQueue {
    unsigned int head;
    unsigned int tail;
} AlarmQueue;

extern AlarmQueue AlarmQueue_80347910;

extern OSExceptionHandler __OSGetExceptionHandler(unsigned int exception);
extern void __OSSetExceptionHandler(unsigned int exception, OSExceptionHandler handler);
extern void DecrementerExceptionHandler_80232AF4(void);

void OSInitAlarm(void) {
    if (__OSGetExceptionHandler(8) != DecrementerExceptionHandler_80232AF4) {
        AlarmQueue_80347910.tail = 0;
        AlarmQueue_80347910.head = 0;
        __OSSetExceptionHandler(8, DecrementerExceptionHandler_80232AF4);
    }
}
