typedef void (*OSExceptionHandler)(unsigned char exception, void *context);

extern OSExceptionHandler *OSExceptionTable_803478F4;

OSExceptionHandler __OSGetExceptionHandler(unsigned char exception) {
    return OSExceptionTable_803478F4[exception];
}
