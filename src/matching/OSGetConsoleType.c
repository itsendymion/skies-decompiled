typedef struct OSBootInfo {
    unsigned char reserved[0x2C];
    unsigned int consoleType;
} OSBootInfo;

extern OSBootInfo *BootInfo_803478E0;

unsigned int OSGetConsoleType(void) {
    if (BootInfo_803478E0 == 0 || BootInfo_803478E0->consoleType == 0) {
        return 0x10000002;
    }

    return BootInfo_803478E0->consoleType;
}
