typedef signed short s16;
typedef void (*OSInterruptHandler)(s16 interrupt, void *context);

extern OSInterruptHandler *InterruptHandlerTable_80347930;

OSInterruptHandler __OSSetInterruptHandler(s16 interrupt,
                                           OSInterruptHandler handler) {
    OSInterruptHandler *slot;
    OSInterruptHandler previous;

    slot = &InterruptHandlerTable_80347930[interrupt];
    previous = *slot;
    *slot = handler;
    return previous;
}
