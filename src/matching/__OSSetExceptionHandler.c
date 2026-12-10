typedef void (*OSExceptionHandler)(unsigned char exception, void *context);

extern OSExceptionHandler *OSExceptionTable_803478F4;

OSExceptionHandler __OSSetExceptionHandler(unsigned char exception,
                                           OSExceptionHandler handler) {
    OSExceptionHandler previous;

    previous = OSExceptionTable_803478F4[exception];
    OSExceptionTable_803478F4[exception] = handler;
    return previous;
}
