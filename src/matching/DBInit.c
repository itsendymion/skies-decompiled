extern unsigned int *__DBInterface;
extern unsigned int DBVerbose;
extern void __DBExceptionDestination(void);

void DBInit(void) {
    volatile unsigned int *lowMemory = (volatile unsigned int *)0x80000000;

    __DBInterface = (unsigned int *)0x80000040;
    lowMemory[0x48 / sizeof(unsigned int)] =
        (unsigned int)__DBExceptionDestination - 0x80000000;
    DBVerbose = 1;
}
