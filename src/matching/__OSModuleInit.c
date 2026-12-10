typedef struct OSModuleQueue {
    void *head;
    void *tail;
} OSModuleQueue;

OSModuleQueue OSModuleInfoList_800030C8 : 0x800030C8;
const void *OSStringTable_800030D0 : 0x800030D0;

void __OSModuleInit(void) {
    OSModuleInfoList_800030C8.tail = 0;
    OSModuleInfoList_800030C8.head = 0;
    OSStringTable_800030D0 = 0;
}
